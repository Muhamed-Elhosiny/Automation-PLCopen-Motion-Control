# Controller Image Activation and Rollback Acceptance

## Engineering scope

An industrial Linux controller with redundant system-image slots requires separate evidence for image installation, boot selection, successful activation and application compatibility. This vendor-neutral acceptance procedure addresses the risk of treating a completed installer operation as proof that the intended software baseline is running. It is a proposed verification method, not a report of completed qualification.

## Activation model

| Stage | Required evidence | What it does not prove |
| --- | --- | --- |
| Package acceptance | Approved image identity, integrity and compatibility checks | Installation completed |
| Installation | Installer result and target slot identity | Target slot is running |
| Boot selection | Supported boot-management read-back | New image booted successfully |
| Activation | Running OS version, boot identity and active slot | Application compatibility |
| Acceptance | Boot-health confirmation and application regression evidence | Safety authorization |

A checksum comparison establishes integrity against a trusted reference; it does not replace signature or compatibility validation.

## Commissioning procedure

1. Record the running OS, application versions, active slot, configuration backup and supported recovery procedure.
2. Check available staging capacity and the approved package compatibility matrix. Distinguish temporary filesystem capacity from persistent storage capacity.
3. Inhibit motion using the applicable safety procedure and install through the supported update interface. Preserve the installer outcome and logs.
4. Read back boot selection before restarting. Do not manually alter boot priorities or mark an image healthy to bypass platform checks.
5. After an authorized restart, independently verify the running version, active slot and boot-health status. An installer success message alone is insufficient.
6. Verify application compatibility, configuration migration, expected fieldbus inventory and feedback validity before any separately authorized motion tests.
7. Record the release decision and retain the supported recovery image until the applicable acceptance policy is satisfied.

## Decision matrix

| Observation | Disposition |
| --- | --- |
| Installer fails or outcome is unknown | Preserve evidence; do not assume target slot is valid |
| Installer succeeds but old version is running | Investigate activation or fallback; do not report upgrade complete |
| New version runs but boot health is pending | Keep acceptance pending; follow supported health checks |
| New version runs but fieldbus inventory differs | Block motion acceptance; investigate compatibility and configuration |
| Previous version boots after fallback | Record rollback outcome separately from upgrade success |
| All defined checks pass | Accept software baseline within the tested scope |

## Verification record

Record expected and observed versions, active slot before and after restart, package verification outcome, installer status, boot-health status, application versions, configuration revision, fieldbus inventory, regression test references and final disposition. Mark unavailable evidence as BLOCKED and unexecuted tests as NOT RUN.

Rollback validation must use an authorized test environment and a documented recovery procedure. A successful rollback does not by itself establish that persistent configuration remains compatible with the older image. Verify that compatibility separately.

Related: [firmware baseline change control](firmware-baseline-change-control.md), [restart persistence validation](controller-restart-persistence-validation.md), and [multi-axis validation matrix](multi-axis-validation-test-matrix.md).
