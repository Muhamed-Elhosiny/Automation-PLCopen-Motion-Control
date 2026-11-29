# Offline Axis Feedback Freshness and Coherence Test Vectors

## Engineering scope

Multi-axis cyclic motion depends on feedback that is not only numerically plausible but also current and coherent. A retained process-image value can appear valid after communication is interrupted. This reference defines an offline acceptance exercise for PLCopen-style axis interfaces using generic CiA 402 feedback. It is a proposed validation method, not a report of completed hardware tests.

## Input contract

For each axis, capture a coherent snapshot containing:

- Communication validity and a producer update counter or timestamp.
- Statusword (0x6041), actual position (0x6064), actual velocity (0x606C), and mode display (0x6061).
- The local monotonic time at which the snapshot was accepted.
- A configuration-specific maximum feedback age and expected operating mode.

An update counter must represent a successfully received process-data update, not merely a PLC task invocation. If the interface exposes no reliable freshness indicator, classify freshness as unknown rather than infer it from unchanged position.

## Reference acceptance logic

The following pseudocode is independent of any vendor runtime:

```text
if not communication_valid or not snapshot_coherent:
    feedback_valid = false
else if producer_update_is_new:
    last_update_time = monotonic_now
    have_sample = true

feedback_valid = communication_valid AND snapshot_coherent
                 AND have_sample AND age <= max_age
motion_ready = feedback_valid AND mode_matches AND drive_state_allows_motion
```

Initialize have_sample to false. Invalidate it on communication loss or producer restart; require a new coherent sample before accepting feedback again. Counter wrap must be handled according to the producer contract. A reset or ambiguous discontinuity requires reinitialization, not an assumed fresh sample.

## Synthetic test vectors

Illustrative maximum age: 3 ms, nominal cycle: 1 ms. These values are test inputs, not recommended machine settings. Each row is independent unless explicitly described as a sequence.

| Scenario | Input | Expected result |
|---|---|---|
| Startup | No accepted sample | Invalid; inhibit new motion |
| Stationary axis | New counter, identical position and velocity | Fresh; unchanged values are legitimate |
| Repeated sample | Last accepted update 2 ms ago, communication valid | Fresh within illustrative budget |
| Age boundary | Last accepted update 3 ms ago | Fresh under inclusive comparison |
| Expired sample | Last accepted update 4 ms ago | Invalid; inhibit new motion |
| Link loss | Communication invalid, retained enabled statusword | Invalid immediately |
| Mixed snapshot | Status and position from different update generations | Invalid until coherent snapshot |
| Mode mismatch | Fresh coherent feedback, unexpected mode display | Feedback valid; motion not ready |
| Recovery | Link restored, old retained sample only | Invalid until a new accepted sample |
| Independent axes | Axis A fresh, axis B expired | Axis B invalid; coordinated motion policy evaluated separately |

## Integration and verification

1. Feed synthetic snapshots into an offline test harness; do not energize a drive for these tests.
2. Assert both feedback validity and motion readiness independently for every vector.
3. Record input generation, age, validity, and reason for rejection. Confirm that stale feedback cannot produce a new command-completion indication.
4. For coordinated motion, define the group response to loss of any required axis before commissioning.
5. Validate the actual producer semantics and timing budget on the target system before using this logic in a controller.

The response to loss of feedback during active motion must be designed and validated separately using the machine risk assessment, drive behavior and applicable safety functions. This software diagnostic is not a safety-rated stop or a substitute for STO.

## Engineering conclusion

A stable numeric value is not evidence of fresh communication. Separating transport validity, snapshot coherence, feedback age and drive readiness makes failures diagnosable and prevents retained status from being mistaken for current axis state. The vectors provide explicit expected outcomes without claiming measured hardware performance.
