# Multi-Axis EtherCAT Regression Test Matrix

## Scope and evidence boundary

This verification plan covers a PLCopen-style motion interface driving a multi-axis EtherCAT test system. The documented implementation expanded from five to twelve servo axes and uses CiA 402 cyclic synchronous velocity (CSV, mode 9), a shared process-image mapping layer, and per-axis function-block instances.

The matrix below is a **proposed repeatable regression protocol**, not a claim that every test has passed. Historical observations are distinguished from release criteria; no safety certification or production qualification is implied.

## Test configuration record

Capture for every run:

| Field | Record |
| --- | --- |
| Controller model and software revision | Exact tested revision |
| EtherCAT configuration revision | ESI/ENI identity or configuration checksum |
| Connected axis count and physical order | Expected versus enumerated topology |
| Task scheduling | Event-triggered or cyclic; configured period |
| EtherCAT/SIO cycle | Actual observed period and DC synchronization state |
| Drive mode | Commanded 0x6060 and read-back 0x6061 for each axis |
| Motion parameters | Encoder scaling, acceleration, deceleration, jerk, velocity limits |
| Test stimulus | Axis set, motion direction, command sequence, load-generator settings |
| Evidence | Timestamped state/PDO snapshots, controller diagnostics and event logs |
| Outcome | Pass, fail, blocked or not run; anomaly reference |

Do not publish raw diagnostic captures until identifiers, network details and proprietary information have been removed.

## Regression matrix

| ID | Test / stimulus | Observable evidence | Acceptance criterion |
| --- | --- | --- | --- |
| R01 | Cold-start the controller and enumerate all configured slaves | Discovered device count/order; identity and state read-back | All expected devices match the configuration; no silent topology substitution |
| R02 | Transition slaves through PREOP, SAFEOP and OP | State transitions, AL status, DC synchronization diagnostics | Required devices reach OP without unresolved transition errors |
| R03 | Enable one axis from a disabled state | 0x6040 commands, 0x6041 feedback, fault indication | Operation Enabled is confirmed by feedback before motion commands are admitted |
| R04 | Validate operating mode for each axis | 0x6060 command and 0x6061 display | Displayed mode matches the intended mode before cyclic motion |
| R05 | Issue a low-speed forward and reverse command on one axis | Actual velocity sign and position trend | Direction and scaling agree with the configured axis convention |
| R06 | Repeat the same motion independently on each axis | Per-axis command, feedback and error snapshots | No unintended motion or command leakage to neighboring axes |
| R07 | Run coordinated multi-axis velocity changes within configured limits | Target and actual velocity traces, task timing | All commanded axes follow within **project-defined** tolerances; no unexplained state loss |
| R08 | Exercise Execute rising-edge and repeated-command handling | Function-block Busy/Done/Error and drive feedback | Each accepted command has deterministic lifecycle semantics; no spurious re-trigger |
| R09 | Exercise absolute/relative move completion where supported | Target position, actual position, Target Reached and FB status | Done is not asserted solely because a command was sent; feedback confirms completion |
| R10 | Stop an active axis and inspect restart conditions | Stop command, velocity feedback, FB state | Stop completes according to defined limits; subsequent motion requires an explicit valid command |
| R11 | Inject an invalid or out-of-range trajectory parameter in a controlled setup | Parameter-validation result and drive/FB error | Invalid request is rejected or handled explicitly without uncontrolled motion |
| R12 | Interrupt communication in a controlled, safe test configuration | EtherCAT state, stale-PDO detection, fault logs | Motion is inhibited according to the documented fault policy; no automatic restart without requalification |
| R13 | Recover after a drive fault using the supported reset workflow | Fault state, reset response, mode and enable read-back | Reset completion alone does not authorize motion; all prerequisite states are revalidated |
| R14 | Compare 1 ms and 500 µs task settings, if supported | Task min/avg/max, EtherCAT CPU time, frame timeouts | Timing remains within **defined** budget for the specific controller/configuration |
| R15 | Run representative motion with separately recorded CPU-load conditions | Load level, timing, timeout sequence, slave states | No communication collapse within the chosen operating envelope; failures are logged and the envelope is not overstated |
| R16 | Attach an online debugger during a measurement run | Attach timestamp, outlier timing, measurement reset state | Outliers are attributed correctly; diagnostic interference is separated from baseline timing |

## Historical observations informing this plan

- A twelve-axis CSV test setup was exercised under controller-load scenarios. Under combined load-generation and motion activity, frame receive/busy timeouts preceded multiple slaves leaving OP; the underlying scheduling/resource cause was **not conclusively isolated**.
- A scheduling-priority adjustment was tested but did **not** eliminate the reproducible communication failure. It must not be presented as a verified fix.
- A debugger attachment produced a pronounced one-off cycle-time outlier in a measurement session. Instrumentation effects must be annotated rather than silently included in steady-state statistics.
- Motion-function-block completion handling required feedback gating; command acceptance and achieved target state are distinct conditions.

These are observations from engineering tests, not acceptance results for the matrix above.

## Execution order and stop conditions

1. Baseline configuration and topology (R01–R02).
2. Single-axis enable, mode, direction and scaling (R03–R05).
3. Axis isolation and multi-axis motion (R06–R07).
4. Command lifecycle and stopping behavior (R08–R10).
5. Negative-path and controlled fault handling (R11–R13).
6. Timing and load-envelope characterization (R14–R16).

Abort the test when an unexpected axis moves, an unqualified drive is enabled, a required slave leaves OP during motion, or a fault response is inconsistent with the documented safe-state procedure. Fault injection requires an independently validated safe test arrangement and supervision; this document does not define a safety function.

## Result and anomaly template

For each test ID record: configuration revision, timestamp, operator, initial state, exact stimulus, expected outcome, observed outcome, supporting evidence location, verdict, and linked issue. For failures record the first anomalous timestamp and distinguish **symptom**, **hypothesis**, **confirmed cause**, **mitigation** and **verified resolution**.

A regression run is complete only when every applicable row has a verdict, failures have traceable evidence, and any exclusions are explicitly justified. Performance thresholds must be defined for the tested controller and application before calling a run a pass.

## Engineering lessons

- Preserve the mapping between configured axis, physical device, PDO feedback and motion command throughout commissioning.
- Use actual CiA 402 state and mode read-back as release gates rather than trusting a function-block Done flag.
- Separate controller load, motion activity, scheduling policy and debugger attachment as test variables.
- A reproducible failure and an unsuccessful mitigation are valuable evidence, but neither proves a root cause.
- Maintain versioned regression evidence so scaling the system from one axis to twelve does not silently invalidate earlier assumptions.
