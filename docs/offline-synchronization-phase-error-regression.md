# Offline regression utility: synchronization phase-error measurement

## Purpose

This standalone Python 3 utility evaluates paired master/slave position samples against a fixed signed gear ratio and a reference position pair. It reports peak absolute phase error and the first out-of-tolerance sample. Unlike a velocity-only comparison, it detects a persistent position offset even when both axes move at the expected relative speed.

The calculation applies only after synchronization has been established. It is not a trajectory generator, a real-time control loop, or a safety function. No hardware validation is claimed.

## Input contract

- Positions must be expressed in compatible engineering units, with rollover already resolved.
- Each pair must originate from the same acquisition instant or a separately validated alignment procedure.
- Reference positions must be captured at the intended synchronization point, not inferred from the first arbitrary sample.
- The ratio is slave displacement divided by master displacement; a negative ratio reverses direction.
- The tolerance is an application-defined nonnegative value in slave position units.
- Missing, stale, or invalid feedback must be rejected upstream; this utility cannot establish feedback validity.

## Implementation and executable regression vectors

Save the following as `phase_error.py` and execute `python3 phase_error.py`. The assertions are proposed offline regression checks, not recorded commissioning results.

```python
from math import isfinite


def evaluate(samples, master_ref, slave_ref, numerator, denominator, tolerance):
    if not all(map(isfinite, (master_ref, slave_ref, numerator,
                              denominator, tolerance))):
        raise ValueError("Non-finite configuration")
    if denominator == 0 or tolerance < 0:
        raise ValueError("Invalid ratio or tolerance")
    ratio = numerator / denominator
    if not isfinite(ratio):
        raise ValueError("Non-finite ratio")

    peak = 0.0
    first_failure = None
    count = 0
    for i, (master, slave) in enumerate(samples):
        if not (isfinite(master) and isfinite(slave)):
            raise ValueError("Invalid position sample")
        error = (slave - slave_ref) - ratio * (master - master_ref)
        if not isfinite(error):
            raise ValueError("Non-finite phase error")
        peak = max(peak, abs(error))
        if abs(error) > tolerance and first_failure is None:
            first_failure = i
        count += 1
    if count == 0:
        raise ValueError("No samples")
    return peak, first_failure


if __name__ == "__main__":
    # Nonzero synchronization reference, positive ratio.
    assert evaluate([(10, 20), (12, 24)], 10, 20, 2, 1, 0) == (0, None)
    # Correct velocity ratio but persistent phase offset.
    assert evaluate([(11, 23), (12, 25)], 10, 20, 2, 1, 0.5) == (1, 0)
    # Reverse direction and fractional ratio.
    assert evaluate([(10, 20), (14, 18)], 10, 20, -1, 2, 0) == (0, None)
    # Inclusive tolerance boundary, followed by a violation.
    assert evaluate([(1, 1.5), (2, 3)], 0, 0, 1, 1, 0.5) == (1, 1)
    for args in [([], 0, 0, 1, 1, 0),
                 ([(0, 0)], 0, 0, 1, 0, 0),
                 ([(0, float("nan"))], 0, 0, 1, 1, 0)]:
        try:
            evaluate(*args)
        except ValueError:
            pass
        else:
            raise AssertionError("Invalid input accepted")
    print("Offline regression vectors passed")
```

## Commissioning interpretation

Retain the reference pair, signed ratio, tolerance, acquisition interval, sample count, peak error and first violating sample index with each trace. A passing result establishes only the phase-error criterion for the supplied samples. It does not establish synchronization acquisition behavior, communication integrity, stopping distance, or safety compliance. A failing result warrants investigation of reference capture, scaling, sign convention, time alignment and tracking performance before attributing the deviation to a drive fault.

Related engineering guidance: [directional synchronization window](directional-synchronization-window.md), [coordinated axis position envelope](coordinated-axis-position-envelope.md), and [cyclic feedback freshness](cyclic-feedback-freshness.md).
