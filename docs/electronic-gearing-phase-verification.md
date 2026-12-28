# Electronic Gearing: Ratio and Phase Verification

## Scope

A vendor-neutral verification procedure for position-synchronized master/slave axes using PLCopen-style gearing. It complements command-buffering checks by evaluating the physical synchronization relationship rather than command ownership. This is a proposed test method; no hardware acceptance results are claimed.

## Reference model

Convert both axes into consistent engineering units and unwrap rotary positions where necessary. For a constant signed ratio R = numerator / denominator, the expected slave position after synchronization is:

`slave_expected = slave_sync + R * (master_actual - master_sync)`

`phase_error = slave_actual - slave_expected`

Use the configured ratio convention and reference positions documented by the implementation. Reject a zero denominator. Compare time-aligned samples; at master velocity v, a timestamp mismatch dt can introduce an apparent slave error of approximately R * v * dt. Evaluate phase error only after the specified synchronization point has been reached and the coupling is established.

Illustrative calculation: with master_sync = 100 degrees, slave_sync = 30 degrees and R = 2, master_actual = 120 degrees implies slave_expected = 70 degrees. A slave reading of 69.8 degrees yields a signed phase error of -0.2 degrees. These values are synthetic, not measured results.

## Verification matrix

| Test | Expected evidence |
| --- | --- |
| Positive unity ratio | Equal incremental displacement after coupling |
| Non-unity ratio | Incremental displacement follows the configured ratio |
| Negative ratio, if supported | Opposite signed incremental displacement |
| Nonzero synchronization offsets | Correct phase at the specified reference positions |
| Master acceleration and deceleration | Phase error remains within the application-defined dynamic tolerance |
| Multiple slaves | Independent error and synchronization status for every required axis |
| Loss of valid feedback | Group readiness becomes invalid; no stale sample is accepted as evidence |

## Measurement and acceptance

Record timestamp, master and slave actual positions, ratio, reference positions, command identifier, feedback validity, InSync, Active and error status. Record maximum absolute phase error and RMS error over a defined steady-state window; report acquisition transients separately. Specify tolerances, sample interval, permitted timestamp skew and observation duration before testing. An InSync flag alone does not establish positional accuracy. Require all mandatory slaves to satisfy their own acceptance criteria simultaneously; do not hide a failing axis behind a group average.

Begin with offline arithmetic and simulated feedback, then use an approved commissioning procedure with validated travel limits, protective functions and conservative motion limits. Stop the test on invalid feedback, unexpected motion or a protective trip. Do not treat this procedure as a safety-function validation.

## Reference

- [PLCopen Motion Control standards](https://www.plcopen.org/standards/motion-control/): function-block interfaces and motion state model. Exact gearing behavior and supported modes depend on the implementation.
