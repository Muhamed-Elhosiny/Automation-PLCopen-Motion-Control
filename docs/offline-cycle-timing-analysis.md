# Offline Cycle Timing Analysis — Reference Implementation

## Engineering objective

Real-time multi-axis motion validation requires distinguishing task execution duration from start-to-start period and identifying missed timing intervals without hiding isolated outliers in an average. This reference complements the repository's real-time test methodology and debugger-attach case study. It is an independent, vendor-neutral analysis example, not controller runtime code.

## Measurement contract

Capture a monotonic timestamp at task entry and exit, using the same clock and units. Export ordered samples after the measurement window; avoid synchronous logging in the real-time task. Record the configured period, trigger mode, clock resolution, sample count and measurement window separately. A start-to-start interval is not equivalent to execution duration or EtherCAT wire latency.

## Executable Python reference

The following standard-library example uses synthetic nanosecond timestamps. It rejects invalid records, retains signed period error and reports deadline-budget exceedances separately from late start intervals. Thresholds are illustrative, not system acceptance limits.

```python
from statistics import mean


def analyze(samples, period_ns, tolerance_ns):
    if period_ns <= 0 or tolerance_ns < 0 or len(samples) < 2:
        raise ValueError('invalid measurement configuration')
    if any(end < start for start, end in samples):
        raise ValueError('negative execution duration')
    starts = [start for start, _ in samples]
    intervals = [b - a for a, b in zip(starts, starts[1:])]
    if any(dt <= 0 for dt in intervals):
        raise ValueError('timestamps must increase strictly')
    durations = [end - start for start, end in samples]
    errors = [dt - period_ns for dt in intervals]
    return {
        'interval_count': len(intervals),
        'mean_period_ns': mean(intervals),
        'min_period_ns': min(intervals),
        'max_period_ns': max(intervals),
        'peak_to_peak_jitter_ns': max(errors) - min(errors),
        'max_absolute_error_ns': max(map(abs, errors)),
        'late_interval_count': sum(e > tolerance_ns for e in errors),
        'execution_budget_exceedances': sum(d > period_ns for d in durations),
        'max_execution_ns': max(durations),
    }


samples = [(0, 100_000), (500_000, 600_000),
           (1_010_000, 1_110_000), (2_010_000, 2_110_000)]
r = analyze(samples, 500_000, 20_000)
assert r['interval_count'] == 3
assert r['min_period_ns'] == 500_000
assert r['max_period_ns'] == 1_000_000
assert r['peak_to_peak_jitter_ns'] == 500_000
assert r['late_interval_count'] == 1
assert r['execution_budget_exceedances'] == 0
assert r['max_execution_ns'] == 100_000
```

## Interpretation and verification

The synthetic trace contains a 1 ms start-to-start interval despite execution durations of only 100 microseconds. This demonstrates why low execution time alone cannot establish scheduling stability. A late interval does not prove a missed bus frame or identify its cause. Correlate the original timestamps with independent communication diagnostics and actual drive state before attributing a fault.

For measured traces, preserve the raw dataset, report the complete window and separately identify any explicitly excluded startup or debugger events. Compare like-for-like trigger modes and loads. Do not silently remove outliers or infer exact missed task activations from a long interval without scheduler evidence.

The assertions are proposed reproducible checks on synthetic input; no hardware execution or measured performance result is claimed by this example.
