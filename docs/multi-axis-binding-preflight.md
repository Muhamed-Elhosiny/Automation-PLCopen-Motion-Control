# Multi-Axis Configuration Binding Preflight

## Scope

A motion application depends on a valid mapping between logical axis references, configured drive endpoints and cyclic feedback. A healthy fieldbus alone does not establish that this mapping is complete. This document defines a vendor-neutral commissioning acceptance procedure, not a report of completed hardware tests.

## Configuration contract

For each logical axis, record its unique identifier, intended drive endpoint, expected operating mode and feedback channel. Validate the entire mapping before enabling motion. Where the architecture permits shared endpoints, document that relationship explicitly; otherwise reject duplicate bindings.

| Check | Acceptance criterion |
| --- | --- |
| Reference resolution | Every required axis resolves to an existing configured endpoint |
| Uniqueness | No unintended duplicate axis identifiers or endpoint assignments |
| Feedback | Position and status originate from the intended endpoint and are fresh |
| Configuration revision | Application and fieldbus configurations belong to a compatible release |
| Group readiness | Every required group member passes preflight before synchronization is requested |

## Diagnostic sequence

1. Keep motion inhibited using the approved commissioning procedure.
2. Compare the configured axis inventory with the endpoint inventory. Report missing references individually rather than treating a matching count as proof of correctness.
3. Check endpoint identity and feedback mapping independently of the application startup result.
4. After correcting configuration, repeat reference acquisition and verify fresh feedback for every required axis.
5. Perform authorized, controlled motion validation only after all applicable safety and commissioning prerequisites are satisfied.

## Offline regression vectors

The following are proposed synthetic configuration tests; no hardware execution is claimed.

| Scenario | Expected result |
| --- | --- |
| Three logical axes mapped to three distinct valid endpoints | Binding preflight passes; other motion prerequisites remain separate |
| Third axis references an absent endpoint | Reject group readiness and identify the unresolved reference |
| Two axes unintentionally reference the same endpoint | Reject duplicate binding |
| Endpoint count matches but one identifier is incorrect | Reject unresolved reference despite matching counts |
| All references resolve but one feedback channel is stale | Reject operational readiness |
| Configuration changes after successful acquisition | Invalidate cached readiness and repeat validation |

## Evidence and engineering judgment

Record configuration revision, expected and resolved identifiers, feedback validity, per-axis diagnostic result and overall group readiness. Distinguish configuration validation failures from transport failures and drive-state failures. A resolved reference is necessary but not sufficient for motion readiness. Software preflight is not a substitute for safety-rated functions or physical commissioning checks.
