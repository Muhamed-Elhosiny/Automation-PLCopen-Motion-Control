# Motion Control Loop Ownership — Architecture Review

## Objective

Distinguish drive-generated motion profiles from controller-generated trajectories and identify where each feedback loop closes. This architecture review supports selection and verification of a PLCopen-style motion interface over CiA 402. It is a reference analysis, not a claim of hardware qualification.

## Architecture alternatives

| Interface | Typical trajectory owner | Cyclic or profile command | Typical feedback-loop allocation |
| --- | --- | --- | --- |
| Profile position (PP, mode 1) | Drive | Target position and profile parameters | Drive position, velocity and current loops |
| Cyclic synchronous position (CSP, mode 8) | Controller | Successive position setpoints | Drive position, velocity and current loops |
| Cyclic synchronous velocity (CSV, mode 9) | Controller for an externally generated trajectory | Successive velocity setpoints | Drive velocity and current loops; any external position loop must be identified separately |
| Cyclic synchronous torque (CST, mode 10) | Controller for outer-loop commands | Successive torque setpoints | Drive torque/current regulation; external outer loops depend on implementation |

These are typical CiA 402 arrangements. Drive documentation and actual implementation determine the supported behavior. A PLCopen function block name alone does not identify trajectory or feedback-loop ownership.

## CSV position-move architecture

An implemented motion-control approach uses a controller-side velocity-profile generator with CSV drives. Mode request and mode display of 9 were observed during commissioning. The conceptual signal path is:

```text
Position request -> PLC trajectory logic -> velocity setpoint
                                            |
                                            v
                                      Drive velocity loop
                                            |
                                            v
                                           Motor
                                            |
                                            v
Position feedback <- cyclic process image <- encoder feedback
```

A controller-generated velocity profile does not by itself prove that a closed position-control loop exists in the PLC. Inspect whether measured position error actually influences the velocity command, rather than assuming that position monitoring or completion detection constitutes closed-loop regulation.

## Architecture verification

| Question | Evidence required |
| --- | --- |
| Who generates acceleration and deceleration? | Trace the profile calculation and identify the consumer of its output |
| Who owns the position loop? | Identify the position-error calculation and its effect on the command |
| Who owns the velocity loop? | Drive operating mode and documented regulator configuration |
| What crosses the fieldbus? | Actual PDO mapping, data type, units and time-aligned setpoint trace |
| What happens when cyclic commands stop? | Documented watchdog and independently validated stop/recovery behavior |

Use existing traces or approved bounded tests; do not interrupt live motion or change regulator settings merely to identify architecture. Missing evidence remains unverified.

## Engineering implications

- Controller-generated trajectories depend on deterministic setpoint delivery and consistent cycle-time assumptions.
- Drive-generated profiles can reduce cyclic trajectory-generation work but do not eliminate communication supervision or application interlocks.
- Position completion criteria, command arbitration and safety functions are separate from regulator ownership.
- Compare architectures using equivalent motion requirements and measured timing, tracking error and recovery behavior rather than assuming one is universally superior.

## Related documentation

- [CiA 402 PDO signal traceability](cia402-pdo-signal-traceability-and-commissioning-checklist.md)
- [Axis parameter read-back acceptance](axis-parameter-readback-acceptance.md)
- [Motion scaling and unit conversion](motion-scaling-and-unit-conversion.md)
