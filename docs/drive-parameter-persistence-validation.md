# Drive Parameter Persistence Validation

## Scope

Distinguish successful runtime parameter writes from durable configuration changes and startup overrides in a servo commissioning workflow. This is a proposed validation procedure, not a report of completed hardware tests.

## Configuration ownership

A parameter may be held in volatile drive memory, nonvolatile storage, a controller startup configuration, or an engineering-tool project. A successful write and immediate readback establish only the current value. They do not establish which configuration source will win after restart.

Use a documented, non-safety-related parameter on an isolated test system with motion inhibited. Preserve the original configuration and use only manufacturer-supported storage and restart procedures. Do not change protective limits or safety functions for this test.

## Validation matrix

| Checkpoint | Observation | Interpretation |
|---|---|---|
| Baseline | Read original value and record configuration revision | Establish reference |
| Runtime write | Read back requested value | Confirms current value, not persistence |
| Supported save operation | Record completion or error | Save acknowledgement is not proof of retention |
| Drive restart without controller startup writes | Read value before application initialization, if supported | Isolates drive-side retention |
| Normal controller startup | Read value after initialization | Detects possible startup overwrite |
| Engineering-tool reconnect | Read value without downloading a project | Checks observation consistency |

## Example decision vectors

The following symbolic values are synthetic: A is the original value and B is the requested value.

| Immediate | After isolated restart | After normal startup | Conclusion |
|---|---|---|---|
| B | B | B | Retention and startup consistency observed |
| B | A | A | Retention not demonstrated; investigate storage or reset behavior |
| B | B | A | Startup overwrite suspected; inspect initialization configuration |
| A | — | — | Runtime write not verified; investigate access and response |

If isolated restart is unavailable, do not claim to distinguish storage failure from startup overwrite. Capture startup traffic or configuration logs where supported. Repeat the test with unchanged configuration to check reproducibility.

## Acceptance and evidence

Record parameter identity, data type, original and requested values, write/read responses, save status, restart type, configuration revision, and timestamps for each checkpoint. Treat communication errors as missing evidence, not as zero values. Accept persistence only when the intended value survives the required restart sequence and normal initialization. Restore the baseline using the approved procedure and verify it by readback. Avoid repeated nonvolatile writes beyond manufacturer guidance.

## Engineering lesson

Parameter persistence is an end-to-end configuration ownership problem. Runtime readback, storage acknowledgement, and post-startup readback are distinct acceptance gates.
