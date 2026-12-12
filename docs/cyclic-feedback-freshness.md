# Cyclic Feedback Freshness — Acceptance Contract

## Scope

A motion controller must distinguish a valid position value from a recently acquired position value. A stationary axis can legitimately return identical position samples for many cycles; a frozen process image can produce the same observation. This design note defines an implementation-independent freshness contract for cyclic feedback used by motion supervision.

## Interface and architecture

Publish a coherent feedback snapshot containing position, velocity, status, communication validity, acquisition timestamp and, where available, a producer sequence counter. Timestamp the successful acquisition, not the consumer read. Transfer the snapshot atomically or through a synchronized buffer; otherwise fields may represent different cycles.

The producer must advance its freshness metadata only when a new valid acquisition is established. A counter incremented by the consumer or by a task that merely copies cached data is not evidence of fresh fieldbus feedback. Use a monotonic clock shared by the producer and consumer, or explicitly account for clock-domain differences.

## Acceptance logic

At the consumer, evaluate communication validity, snapshot coherence and age before using feedback for motion decisions:

    age = monotonic_now - acquisition_time
    usable = communication_valid AND coherent AND age >= 0 AND age <= max_age

The age budget must be derived from the configured acquisition period, scheduling latency, measurement uncertainty and application response requirements. A counter can help detect repeated or skipped acquisitions, but wraparound and producer restart must be handled explicitly. Counter gaps alone do not prove communication loss.

After a producer restart or clock discontinuity, invalidate cached feedback until a new coherent acquisition is established. Do not silently substitute zero for invalid position or velocity.

## Offline acceptance vectors

The following values are illustrative, not measured system performance. Assume a 1 ms acquisition period and an inclusive 3 ms maximum age solely for these vectors.

| Scenario | Age | Valid / coherent | Expected result |
|---|---:|---|---|
| Stationary axis, new acquisition | 1 ms | yes / yes | Accept unchanged position |
| Cached snapshot within budget | 2 ms | yes / yes | Accept within age policy; do not label as a new acquisition |
| Exact age boundary | 3 ms | yes / yes | Accept |
| Frozen producer | 4 ms | yes / yes | Reject as stale |
| Communication invalid | 1 ms | no / yes | Reject |
| Mixed-cycle fields | 1 ms | yes / no | Reject |
| Clock discontinuity | -1 ms | yes / yes | Reject and re-establish time baseline |

## Verification plan

Inject frozen producer updates, communication-invalid flags, delayed consumption, mixed snapshots and producer restarts in an isolated test environment. Record acquisition and consumption timestamps, sequence values, validity flags, rejection reason and application response. Verify that stationary valid feedback remains accepted and that stale feedback is never presented as current.

Define the application response to invalid feedback through the system's risk assessment and motion-state design. This diagnostic contract is not a certified safety function and does not replace independent safety mechanisms.

## Engineering conclusion

Value plausibility, communication health and temporal freshness are separate properties. Explicit acquisition metadata makes stale-data failures diagnosable without misclassifying normal standstill. The acceptance vectors above are proposed offline checks; no hardware execution or measured results are claimed.
