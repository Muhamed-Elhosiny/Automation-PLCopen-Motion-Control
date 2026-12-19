# CiA 402 Mode Capability and Activation Acceptance

## Scope

A vendor-neutral commissioning reference for separating advertised drive capabilities from requested and active operating modes. This is a proposed validation procedure, not a claim of completed hardware testing.

## Evidence model

| Object | Type | Purpose |
|---|---|---|
| 0x6502:00 | UNSIGNED32 | Supported drive modes bitmap |
| 0x6060:00 | INTEGER8 | Requested operating mode |
| 0x6061:00 | INTEGER8 | Active operating mode display |
| 0x6040:00 | UNSIGNED16 | Controlword |
| 0x6041:00 | UNSIGNED16 | Statusword |

For CSP (8), CSV (9), and CST (10), capability masks are respectively 0x80, 0x100, and 0x200. A set capability bit does not establish that the mode has been activated. Decode the Statusword using the applicable CiA 402 state mask, rather than comparing the complete word to a constant.

## Offline acceptance vectors

The following synthetic values are test inputs, not measured results. They can be used to validate a diagnostic classifier without energizing a drive.

| Capability bitmap | Requested | Display | Expected classification |
|---|---:|---:|---|
| 0x180 | 8 | 8 | Mode confirmed; other readiness gates remain |
| 0x180 | 8 | 0 | Supported, not confirmed |
| 0x180 | 8 | 9 | Supported, active mode differs |
| 0x100 | 8 | 0 | Requested mode not advertised |
| unavailable | 8 | 8 | Mode confirmed by display; capability evidence unavailable |
| 0x180 | 8 | unavailable | Activation unverifiable |

Treat unavailable reads as unknown, never as numeric zero. A successful mailbox transaction does not establish cyclic process-data validity.

## Commissioning procedure

1. Secure the mechanism and inhibit motion through the applicable safety and application controls. Do not bypass interlocks.
2. Record device identity, EtherCAT state, configuration revision and feedback validity. Check the effective PDO mapping against the application contract.
3. Read the capability bitmap, requested mode, active mode and state feedback. Record timestamps and transport errors separately from returned values.
4. Observe the normal startup sequence against documented drive prerequisites. Use a bounded confirmation interval appropriate to the drive and application; do not assume that mode changes are instantaneous or permitted in every drive state.
5. If the mode is not confirmed, inspect state feedback, power and safety prerequisites, startup configuration and cyclic data exchange before attributing the symptom to the device description.
6. Repeat per axis. Require fresh confirmation from every required axis before releasing the application motion gate. A matching mode alone is not permission to move.

## Acceptance and evidence retention

Record expected mode, capability mask, observed display, decoded drive state, feedback freshness, timeout outcome and configuration identifier for each axis. A missing object or failed read must remain distinguishable from a valid zero response. Mark the result as confirmed, rejected or unverifiable; retain the first failing gate. Re-run after configuration changes and restart where applicable. Hardware verification remains a separate activity.

## Related engineering references

- [Commissioning workflow](commissioning-workflow.md)
- [CiA 402 state machine](cia402-state-machine.md)
- [Drive operating-mode initialization case study](../engineering-case-studies/05-operating-mode-initialization.md)
