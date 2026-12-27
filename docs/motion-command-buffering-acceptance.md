# Motion Command Buffering and Handover Acceptance

## Scope

PLCopen-style multi-axis motion applications must distinguish command acceptance, execution ownership and physical completion. This validation specification addresses transitions between consecutive motion commands, including synchronized-axis applications. It is a proposed test procedure, not a record of completed hardware tests.

## Interface contract

Record the requested buffer mode, command identifier, Execute edge, Busy, Active, Done or InSync (as applicable), CommandAborted, Error and actual position/velocity on a common time base. Check the specific function block's supported buffer modes before testing; not every block or implementation supports every mode.

## Acceptance matrix

| Scenario | Expected evidence |
| --- | --- |
| Aborting command during active motion | Previous command reports interruption according to its interface contract; new command takes ownership without ambiguous simultaneous ownership. |
| Buffered command during active motion | New command waits for the documented handover condition; it does not prematurely replace the active setpoint. |
| Supported blending mode | Transition follows the documented boundary-velocity policy and configured dynamic limits. |
| Unsupported mode | Explicit rejection or documented fallback; no unreported change in behavior. |
| Repeated Execute without a new edge | No unintended duplicate command acceptance for edge-triggered interfaces. |
| Fault while a command is queued | Queue disposition and restart requirements are observable and consistent with the documented fault policy. |

## Measurement and verification

1. Establish a single-axis baseline with conservative, approved motion limits and an independently verified protective system.
2. Capture command edges, status outputs and feedback at the motion-task rate. Assign unique identifiers to successive requests.
3. Repeat with synchronized axes only after the baseline passes; verify each axis independently rather than relying solely on an aggregate status.
4. Evaluate handover latency as the difference between the recorded ownership transition and the documented eligibility event. Report sampling uncertainty.
5. Check position continuity and velocity/acceleration limits against the configured trajectory contract. Do not treat a Done flag as proof of physical settling.
6. Record pass, fail or not tested for every scenario, including firmware/library version and supported mode.

## Engineering conclusion

A buffer-mode enumeration alone does not establish runtime semantics. Acceptance requires observable command ownership, documented transition behavior and measured motion continuity. Stop testing on unexpected motion or loss of protective functionality; this procedure does not validate safety-rated functions.
