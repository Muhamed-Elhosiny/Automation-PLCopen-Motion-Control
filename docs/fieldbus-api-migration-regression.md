# Fieldbus API Migration — Regression Acceptance Contract

## Scope

A library upgrade can change function-block names, types and lifecycle semantics. Successful compilation after adapting call sites is necessary, but does not demonstrate equivalent runtime behavior. This vendor-neutral acceptance plan separates interface migration from fieldbus behavior verification. It complements [Case 13](../engineering-case-studies/13-ethercat-state-feedback-semantics.md).

## Interface review

Record the old and new library versions, public signatures, parameter directions, enumeration meanings, execution trigger, completion semantics and error reporting. Compare the documented contracts rather than assuming renamed blocks are interchangeable. Keep a versioned mapping of affected call sites and review any changed defaults.

## Regression architecture

Separate request generation, per-device command instances, actual-state observation and result aggregation. Give each outstanding request an identity and a bounded deadline. Associate feedback with the intended device and current test run; do not reuse a previous completion flag as evidence for a new request.

Run tests first with simulated feedback. Hardware state transitions require an authorized commissioning environment, independently verified motion inhibition and an appropriate risk assessment. Fieldbus state is not a safety-rated motion interlock.

## Acceptance matrix

| Test | Stimulus | Expected evidence |
| --- | --- | --- |
| Interface compatibility | Build against target library | No unresolved symbols or incompatible types |
| Single device | One documented state request | Command lifecycle and fresh actual-state feedback recorded |
| Repeated request | Complete one request, rearm, issue another | Independent result for each request |
| Multiple devices | Request transitions using supported concurrency | Result attributed to each device; aggregate pass only when all required devices pass |
| Partial completion | Simulate one device remaining in its initial state | Aggregate result not successful |
| Timeout | Withhold fresh feedback | Bounded failure with device identity and elapsed time |
| Command error | Inject a reported error | Preserve diagnostic code; no false success |
| Stale completion | Present a previous request's completion | Reject as evidence for the current request |

## Evidence record

For each run capture the library version, build result, topology identifier, request ID, device identifier, requested state, observed state, feedback timestamp, command result, elapsed time and diagnostic code. Retain the first failing observation before recovery changes the evidence.

An aggregate result must distinguish failed, pending and unverified devices. A missing observation is not a passing observation. Compare results with the pre-upgrade baseline under equivalent conditions; document intentional behavioral differences separately.

## Verification status

This is a proposed regression contract, not a report of completed hardware tests. The matrix defines expected outcomes; measured transition durations, supported concurrency and hardware acceptance remain to be established for the selected implementation.
