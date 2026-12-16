# Paired-axis acquisition skew: phase-error measurement uncertainty

## Engineering objective

A master/slave phase-error calculation is meaningful only when position samples represent a common acquisition instant. This note complements the [offline phase-error regression](offline-synchronization-phase-error-regression.md) with an explicit measurement uncertainty budget. It is an analytical validation method, not a report of measured hardware performance.

## Error bound

Let the master position be sampled at time t and the slave at t + dt. For a fixed, independently validated synchronization reference and signed ratio r, the measured residual is:

    e_measured = (S(t + dt) - S_ref) - r * (M(t) - M_ref)

If the absolute slave speed is bounded by V_s throughout the interval, the difference from the simultaneous residual at t is bounded by V_s * abs(dt). This follows by integrating the slave velocity over the sampling interval; it does not require constant velocity.

For independently timestamped samples aligned to a common target instant, a conservative combined bound is:

    U = V_s * delta_s + abs(r) * V_m * delta_m + q_s + abs(r) * q_m

Here delta_s and delta_m bound the respective time offsets, including clock uncertainty; q_s and q_m bound displacement measurement errors, including reference uncertainty. All position terms must use compatible engineering units. A speed bound must cover the entire uncertainty interval, not merely the last reported velocity.

## Acceptance decision

For a phase tolerance T and measured absolute residual E:

- Pass when E + U <= T.
- Fail when E - U > T.
- Otherwise classify the measurement as indeterminate and improve acquisition alignment or measurement resolution.

Reject invalid or stale feedback before applying this decision. Unknown clock alignment or an unavailable speed bound prevents a defensible finite uncertainty estimate.

## Analytical acceptance vectors

The following synthetic values use millimetres and seconds, with a 1:1 ratio, exact reference and zero quantization error for illustration.

| Slave speed bound (mm/s) | Slave skew bound (ms) | E (mm) | U (mm) | T (mm) | Expected |
| ---: | ---: | ---: | ---: | ---: | --- |
| 100 | 2 | 0.1 | 0.2 | 0.5 | Pass |
| 100 | 2 | 0.4 | 0.2 | 0.5 | Indeterminate |
| 100 | 2 | 0.8 | 0.2 | 0.5 | Fail |
| 100 | 2 | 0.3 | 0.2 | 0.5 | Pass (boundary) |
| 100 | 2 | 0.7 | 0.2 | 0.5 | Indeterminate (boundary) |
| 100 | 0 | 0.5 | 0 | 0.5 | Pass |

## Commissioning evidence

Record acquisition timestamps and their clock domain, process-image generation or sequence identifiers where available, timestamp uncertainty, speed bounds, ratio, reference capture procedure and position resolution. Distinguish acquisition time from host logging time. Do not assume that two values read during the same PLC scan necessarily originate from the same physical sampling instant.

Validate the measurement chain using controlled traces with known time offsets before interpreting phase deviations as tracking faults. Retain the raw residual and uncertainty separately; do not silently subtract the uncertainty from every reported error.

These vectors are calculated expectations. Hardware acquisition alignment and actual phase accuracy remain to be verified. This method is not a safety function.
