# Multi-Axis Firmware Baseline Change Control

## Engineering scope

A firmware update changes the configuration baseline against which motion-control behavior is validated. This reference defines a vendor-neutral change-control record and regression selection method for a multi-axis servo system. It is a proposed engineering procedure, not a report of completed qualification or measured results.

## Baseline record

Maintain a controlled inventory outside the public repository. Use stable axis identifiers rather than relying on discovery order.

| Record field | Purpose |
| --- | --- |
| Axis identifier and drive hardware revision | Bind evidence to the intended physical target |
| Motor type, motor serial number and feedback type | Establish the drive-to-motor association |
| Firmware before / after and approved package identifier | Trace the software change |
| Engineering tool and device-description revision | Establish compatibility context |
| Configuration export reference and checksum | Identify the parameter baseline |
| Update outcome and independent version read-back | Distinguish tool completion from verified installation |
| Regression evidence reference and disposition | Trace the release decision |

Serial numbers, actual configuration exports and internal package identifiers belong in the controlled engineering record, not the public portfolio.

## Change sequence

1. Establish an approved maintenance state and inhibit motion using the applicable machine safety procedure.
2. Capture the pre-change baseline, configuration backup and supported recovery procedure. Check compatibility for the exact hardware variant.
3. Apply only the approved firmware using the manufacturer's documented process. Do not retry an unresolved storage-access failure without escalation.
4. Reconnect and independently read the installed firmware identifier for each intended target. Record failures individually; a batch completion message is not sufficient.
5. Compare the active configuration with the approved baseline. Review motor identity, feedback configuration, scaling, limits and startup behavior; do not assume an update preserves parameters.
6. Where the manufacturer requires it, verify persistence after an approved restart. Keep motion inhibited until configuration discrepancies are resolved.
7. Execute the selected regression tests under the applicable commissioning and safety procedures.

## Regression selection

| Change or uncertainty | Evidence required before release |
| --- | --- |
| Firmware changed; interface unchanged by specification | Identity, startup, mode confirmation and representative command lifecycle |
| Device description or PDO layout changed | Mapping, data types, feedback coherence and communication-state transitions |
| Motor or feedback configuration changed | Approved parameter comparison, direction and scaling checks |
| Timing or synchronization behavior changed | Cycle-time distribution, communication diagnostics and representative multi-axis load |
| Mixed firmware revisions | Documented compatibility and tests covering each relevant revision combination |
| Configuration persistence unknown | Approved restart and read-back comparison |

Use the [commissioning workflow](commissioning-workflow.md) for staged execution and [feedback freshness vectors](offline-axis-feedback-freshness-test-vectors.md) for offline interface checks. Define tolerances and test conditions before execution.

## Example disposition logic

The following records are synthetic; they do not represent actual equipment or test results.

| Axis | Installed revision verified | Configuration verified | Regression | Disposition |
| --- | --- | --- | --- | --- |
| A | Yes | Yes | Pass | Eligible for engineering release review |
| B | Yes | No | Not run | Hold: configuration discrepancy |
| C | No | Unknown | Not run | Hold: installation unverified |

A coordinated group remains on hold if any required axis is on hold. Eligibility for engineering release review is not authorization to energize machinery or a safety certification.

## Engineering conclusion

Treat firmware installation, parameter acceptance and functional validation as separate evidence gates. A version read-back establishes the installed revision, not correct motion behavior. Preserve the baseline and regression evidence together so that later failures can be correlated with a specific change rather than attributed to firmware without proof.
