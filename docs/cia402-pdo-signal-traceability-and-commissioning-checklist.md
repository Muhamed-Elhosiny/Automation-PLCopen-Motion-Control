# CiA 402 PDO Signal Traceability and Commissioning Checklist

## Scope

Engineering checklist for a multi-axis EtherCAT motion-control test system using CiA 402 servo drives in cyclic synchronous velocity (CSV, mode 9). The observed setup was expanded to 12 axes. This document maps the PLC motion interface to process-image signals and identifies commissioning evidence required before enabling motion.

This is a signal-level verification procedure, **not** a claim that every check below has already passed on every axis.

## Signal contract

| Direction | CiA 402 object | PLC-facing responsibility | Commissioning observation |
| --- | --- | --- | --- |
| Drive → PLC | 0x6041 Statusword | Decode drive state, fault, operation enabled and target-related flags | Compare raw word with decoded state |
| PLC → Drive | 0x6040 Controlword | Drive state-machine commands | Capture transitions alongside statusword |
| PLC → Drive | 0x6060 Modes of operation | Request CSV (9) | Read back displayed mode before motion |
| Drive → PLC | 0x6061 Modes of operation display | Confirm active mode | Confirm 9 rather than assuming requested mode took effect |
| Drive → PLC | 0x6064 Position actual value | Position feedback | Check sign and engineering-unit scaling |
| Drive → PLC | 0x606C Velocity actual value | Velocity feedback | Compare sign and magnitude with commanded direction |
| Drive → PLC | 0x6077 Torque actual value | Load / torque monitoring | Confirm plausible idle and motion behavior |
| PLC → Drive | 0x60FF Target velocity | CSV motion command | Confirm zero at idle and intended sign during jog |

**Mapping boundary:** Object names are CiA 402 references. Actual PDO assignment, supported objects, data widths, and engineering-unit conversion must be verified against the selected drive's ESI, mapping and documentation. Do not assume every drive uses an identical process image.

## Commissioning sequence and evidence

1. **Topology and identity:** Record expected versus detected axis count, slave identity and OP state. A mismatch blocks motion testing.
2. **Process-image binding:** Trace each mapped input/output from the EtherCAT process image through the access function block to its axis instance. Verify no axis is cross-wired to another axis's signal.
3. **Mode handshake:** Request mode 9 and verify the corresponding mode-display feedback equals 9. A successful write alone is not proof of active mode.
4. **Enable handshake:** Record time-aligned controlword and statusword samples through the CiA 402 transition sequence. Do not equate a PLC command with operation-enabled feedback.
5. **Stationary baseline:** Command zero velocity; capture actual velocity, position drift and torque. Confirm safe stationary behavior before nonzero motion.
6. **Directional test:** Apply a low, bounded velocity in each direction, with appropriate acceleration/deceleration configuration. Compare target velocity, actual velocity and position trend.
7. **Axis isolation:** Repeat with one selected axis while other axes remain at zero command. Verify axis-instance independence.
8. **Stop and fault path:** Confirm that loss of valid communication, drive fault or disabled operation inhibits new motion commands. Any automatic recovery requires a separately validated procedure.

## Evidence record

For each axis retain: axis identifier (non-confidential), tested mapping revision, test timestamp, EtherCAT state, mode request/display, raw controlword/statusword, target/actual velocity, position trend, pass/fail outcome and any deviations. Include PLC task period and EtherCAT cycle period; they are not automatically interchangeable.

## Known observations versus open validation

- **Observed:** Mode request and display of 9 were confirmed during CSV commissioning; a multi-axis process-image access block and per-axis motion interfaces were implemented.
- **Observed:** An invalid-velocity issue was resolved after configuring acceleration, deceleration and jerk inputs in the motion path.
- **Not established by these observations:** Universal mapping correctness, every-axis sign/scaling acceptance, safety-rated stop behavior or production readiness.
- **Engineering conclusion:** Motion readiness must be derived from live feedback and validated signal mapping, not merely successful command invocation.

## Engineering lessons

A scalable axis interface reduces repeated PLC logic but does not eliminate per-axis mapping, scaling and commissioning obligations. Treat the requested operating mode, the displayed mode, drive state and motion feedback as separate evidence channels. Preserve raw measurements alongside decoded flags so future failures can be reconstructed without relying on an application-level summary.
