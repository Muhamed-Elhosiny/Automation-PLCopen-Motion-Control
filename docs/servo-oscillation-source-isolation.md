# Servo Oscillation — Source Isolation and Trace Acceptance

## Scope
This commissioning procedure separates externally generated motion commands from drive-local control-loop behavior, feedback faults and mechanical resonance. It complements [case study 21](../engineering-case-studies/21-motion-profile-cycle-time-vibration.md), which addresses trajectory update timing. This is a proposed validation method, not a report of completed tests.

## Preconditions
Use an approved guarded test setup, verified protective functions, documented motor/encoder compatibility and manufacturer-approved commissioning procedures. Establish travel, speed, current and stopping limits through the risk assessment. Stop testing on unexpected motion, excessive current, feedback loss or protective-function activation. Do not bypass interlocks or change feedback polarity, commutation or motor wiring while energized. Preserve a known configuration baseline.

## Diagnostic boundaries
| Observation | Supported inference | Not established |
|---|---|---|
| Oscillation occurs with external cyclic commands | Command path and local drive remain candidates | Fieldbus is the root cause |
| Oscillation also occurs in verified drive-local command mode | External trajectory generation is not necessary to reproduce the symptom | Encoder or tuning is defective |
| Target is steady but actual velocity oscillates | Investigate local feedback, regulation and mechanics | A particular gain is incorrect |
| Feedback changes while independently observed shaft position is stationary | Investigate feedback integrity, scaling and acquisition | Encoder hardware failure |
| Oscillation frequency changes with mechanical configuration | Mechanical dynamics may contribute | Mechanical resonance is proven |

## Evidence acquisition
Capture active command source, requested and actual position/velocity, torque or current, drive status, following error and timestamps where available. Record configuration revision, operating mode, load, sample interval and any missing samples. Use synchronized traces or quantify timestamp uncertainty. Compare drive-native and external traces without assuming their sample clocks are identical.

For a steady reference, calculate peak-to-peak actual velocity and RMS velocity error over a declared observation window. For a periodic signal, estimate frequency from multiple complete periods; reject aliased or undersampled traces. Record peak current and protective events alongside motion quality.

## Investigation sequence
1. Review existing traces and verify the actual command source before attributing motion to the PLC or drive.
2. With the system safely isolated, review motor/encoder identity, feedback configuration, mechanical coupling and configuration history against approved documentation.
3. If authorized by the test risk assessment, compare equivalent bounded external and drive-local command conditions using the same motor, load and measurement window.
4. Review the reference, feedback and current traces together. Distinguish oscillation at standstill from reversal transients and sustained motion.
5. Only after feedback and motor compatibility are established, evaluate manufacturer-approved tuning procedures. Change one approved variable at a time; retain the baseline and record rollback criteria.

## Acceptance record
| Field | Required evidence |
|---|---|
| Reproduction | Command source, operating condition and trace ID |
| Feedback integrity | Independent position comparison and documented scaling |
| Motion quality | Peak-to-peak velocity, RMS error and observation duration |
| Electrical behavior | Peak current and fault/protection history |
| Repeatability | Equivalent repeated trials and configuration revision |
| Disposition | Confirmed cause, supported hypothesis or unresolved |

Acceptance thresholds must come from the application requirements and approved equipment limits; no universal gain or vibration threshold is assumed. A parameter change that fails to remove oscillation does not exclude tuning as a contributing factor. A stable trace under one condition does not establish stability over the complete operating envelope.
