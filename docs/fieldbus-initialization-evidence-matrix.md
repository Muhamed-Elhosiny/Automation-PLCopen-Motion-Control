# Fieldbus Initialization — Evidence and Fault Isolation Matrix

## Scope

This vendor-neutral diagnostic reference separates controller startup, interface initialization, master readiness and slave discovery. It complements restart and image-activation acceptance with a fault-isolation method. It does not disclose a product defect or claim a verified repair.

## Diagnostic boundaries

| Boundary | Evidence | Interpretation |
| --- | --- | --- |
| Operating system | Running version and boot identity | Establishes which baseline generated the evidence |
| Network interface | Expected interface present, driver bound, initialization diagnostics | Missing binding requires investigation before master configuration changes |
| Configuration | Required configuration present, readable and selected through supported interfaces | Absence or selection mismatch is evidence of a configuration issue, not proof of its origin |
| Fieldbus master | Initialization result and actual readiness | A running service may still have failed initialization |
| Physical network | Link indication and expected versus discovered inventory | Link alone does not establish cyclic communication |
| Cyclic exchange | Actual slave states and valid process data | Discovery alone does not establish motion readiness |

## Controlled comparison

Keep motion inhibited under the applicable safety procedure. Preserve the failing state before attempting recovery. Compare a known-good baseline and the failing baseline using the same authorized hardware topology and configuration revision where compatible.

1. Record boot identity and software baseline for each observation.
2. Collect boot-scoped diagnostics and supported configuration read-back before restarting services.
3. Identify the earliest boundary with missing or contradictory evidence.
4. Compare interface binding, master readiness and inventory independently; do not infer one from another.
5. Apply only an approved correction to one variable at a time. Record any manual recovery as an intervention.
6. Repeat the original startup scenario and check all downstream boundaries.

## Hypothesis discrimination

| Observation | Next discriminating check |
| --- | --- |
| Required configuration absent | Check supported provisioning and migration records; distinguish missing input from failure to load existing input |
| Interface exists but driver initialization fails | Compare driver diagnostics and supported compatibility information |
| Driver ready but master initialization fails | Check master configuration selection and initialization diagnostics |
| Master ready but inventory differs | Inspect physical topology and device identity |
| Manual restart restores operation | Compare pre- and post-intervention evidence; startup ordering remains a hypothesis |
| Several boundaries fail together | Establish event order using boot-scoped monotonic timestamps; avoid assigning causation from correlation |

## Evidence record and disposition

For each boundary record expected state, observed state, evidence reference, baseline identifier and PASS / FAIL / BLOCKED / NOT RUN. Preserve the first failure and subsequent recovery as separate observations. Remove identifiers, internal paths, raw configuration and unpublished implementation details from shared reports.

A confirmed root cause requires evidence connecting the suspected condition to the failure and a controlled verification of the approved correction. If that evidence is unavailable, report the engineering conclusion and remaining uncertainty. Fieldbus readiness is not authorization to enable motion.

Related: [restart persistence validation](controller-restart-persistence-validation.md), [image activation and rollback](controller-image-activation-and-rollback.md), [EtherCAT diagnostic playbook](ethercat-diagnostic-playbook.md).
