# Industrial Controller — Restart Persistence and Service Readiness Validation

## Scope

This vendor-neutral diagnostic specification addresses a commissioning risk: a motion system can appear operational after a runtime configuration change yet fail to reproduce that state after a restart. It complements functional motion validation by separating configuration durability, service initialization and fieldbus readiness. The procedure is proposed; no hardware test results or confirmed product defect are claimed.

## Configuration and readiness boundaries

| Layer | Evidence to capture | Failure interpretation |
| --- | --- | --- |
| Persistent configuration | Approved configuration revision and read-back | Missing or different saved values indicate a persistence or selection problem |
| Effective runtime configuration | Active values and configuration source | Correct saved values but different active values suggest loading, precedence or migration issues |
| Service lifecycle | Start result, dependency readiness, restart count | Running process alone does not establish application readiness |
| Fieldbus | Actual network state and expected device inventory | Discovery or state mismatch requires independent communication diagnosis |
| Motion interface | Axis availability, feedback validity and enable state | Communication readiness alone does not authorize motion |

## Controlled test sequence

Use an authorized test system with motion inhibited through the applicable safety procedure. Preserve the approved configuration and recovery method before changes. Do not edit vendor-managed startup files or bypass interlocks to obtain a passing result.

1. Record the controller software baseline, configuration revision, expected inventory and service readiness criteria.
2. Apply one approved configuration change and compare saved and effective values. Record whether an explicit save or activation is required.
3. Restart the affected application through its supported interface; collect readiness evidence without issuing motion commands.
4. Perform an approved controller restart and repeat the same read-back and readiness checks.
5. Where permitted, repeat after a controlled power cycle. Record boot identity and elapsed time to each readiness milestone.
6. If manual intervention is needed, preserve the pre-intervention evidence and repeat the original test after an approved correction.

## Acceptance matrix

| ID | Scenario | Expected evidence |
| --- | --- | --- |
| RP01 | Application restart | Saved and effective configuration agree; application reaches defined readiness |
| RP02 | Controller restart | Expected configuration revision and device inventory are restored without manual repair |
| RP03 | Controlled power cycle | Same baseline and readiness criteria as RP02 |
| RP04 | Dependency delayed in an offline test | Application reports not-ready until required dependencies are available |
| RP05 | Missing configuration in an offline test | Explicit diagnostic; no silent acceptance of an unintended default |
| RP06 | Repeated restart | Each trial meets the same requirements; no unplanned motion or stale command replay |

Define readiness timeouts and repeat counts from system requirements before execution. Mark unexecuted tests NOT RUN and unavailable prerequisites BLOCKED. Do not classify a manually recovered startup as a successful unattended restart.

## Fault isolation

- Saved value absent: investigate supported save/commit workflow and storage availability.
- Saved value correct, active value different: investigate configuration selection, overrides and compatibility.
- Values correct, service not ready: inspect dependency and initialization diagnostics.
- Service ready, devices absent: inspect actual fieldbus state and inventory independently.
- Manual restart restores readiness: record it as a mitigation; it does not prove a startup-order defect.

On Linux-based systems, boot-scoped service logs and monotonic timestamps can establish the order of initialization events. Correlate logs with configuration read-back and device-state evidence rather than inferring causation from timing alone.

## Evidence and release decision

For each trial retain baseline ID, restart type, boot identity, saved and active configuration comparison, service readiness, inventory, elapsed readiness time, intervention and disposition. Redact network addresses, identifiers and proprietary configuration before sharing.

A restart regression passes only when the required configuration and readiness are reproduced without unplanned intervention. Functional readiness is separate from machine safety authorization. A failed trial remains part of the evidence even after recovery.

Related: [multi-axis validation matrix](multi-axis-validation-test-matrix.md) and [firmware baseline change control](firmware-baseline-change-control.md).
