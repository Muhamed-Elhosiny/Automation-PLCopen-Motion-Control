# Servo Following Error and Position Scaling Validation

## Scope
A commissioning acceptance procedure for position-controlled axes. It complements the [oscillation investigation](servo-oscillation-source-isolation.md) by focusing on measurement validity rather than controller tuning. This is a proposed test method; no completed test results are claimed.

## Measurement contract
Record commanded position, drive-internal reference position, actual position, native following error (if supported), operating mode, timestamps and scaling configuration. Confirm the sign convention and whether positions are absolute, relative or modulo. Distinguish the controller trajectory from the drive's internal interpolated reference. For CiA 402 devices, objects 0x6064 and 0x60F4 may provide actual position and following error respectively; verify support and units in the device documentation.

For a linear coordinate system, convert both positions to the same engineering unit before calculating error: e = reference - actual. Include gear ratio, encoder resolution and mechanical travel per revolution in the conversion where applicable. Use sufficiently wide intermediate arithmetic and handle counter rollover explicitly. For modulo axes, use the configured coordinate and error convention rather than assuming shortest-path subtraction.

## Diagnostic matrix
| Observation | Investigation |
|---|---|
| Constant offset at standstill | Coordinate origin, homing offset and reference source |
| Error proportional to displacement | Scaling ratio and unit conversion |
| Error proportional to velocity | Timestamp alignment, interpolation and dynamic tracking |
| Discontinuity at coordinate boundary | Rollover, signed representation and modulo handling |
| Drive-native error differs from external calculation | Reference source, filtering, units and sample alignment |

## Illustrative calculation
For a synthetic linear axis with 10,000 counts/mm, a reference of 120,000 counts and actual position of 119,500 counts yield 12.00 mm and 11.95 mm respectively. The reference-minus-actual error is +0.05 mm. These values illustrate arithmetic only; they are not measured results or acceptance limits.

A timestamp mismatch of 2 ms at a constant 25 mm/s can introduce an apparent 0.05 mm position difference even with perfect tracking. Quantify this uncertainty before interpreting a dynamic trace.

## Acceptance procedure
1. Review existing stationary traces and verify coordinate conventions and scaling against approved documentation.
2. Compare the external calculation with the drive-native diagnostic using aligned samples and equivalent reference definitions.
3. Where authorized, collect bounded motion traces on a guarded setup with protective functions intact and approved travel, speed and stopping limits. Stop on unexpected motion or protective events.
4. Evaluate maximum absolute error, RMS error and steady-state offset over declared windows; retain acceleration and reversal intervals separately.
5. Compare against application-specific approved limits and record configuration revision, sample interval, timestamp uncertainty and trace identifiers.

## Engineering conclusion
A large computed error is not sufficient evidence of poor tuning until units, reference semantics and time alignment are validated. A successful arithmetic check does not establish physical positioning accuracy; independent measurement is required where the application demands it. Do not relax following-error protection to make a test pass.
