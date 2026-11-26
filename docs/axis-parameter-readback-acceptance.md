# Axis Parameter Ownership and Read-back Acceptance Matrix

## Engineering objective

During servo commissioning, distinguish a configured engineering value from the value actually applied to the drive and from the cyclic feedback consumed by the controller. A configuration interface accepting a value does not establish that the runtime has applied it. This vendor-neutral acceptance matrix extends the [commissioning workflow](commissioning-workflow.md) with explicit evidence and ownership checks. It is a proposed verification procedure, not a report of completed hardware tests.

## Parameter contract

For each axis, record the parameter owner, units, data type, permitted range, write phase, read-back source and persistence requirements. Assign a single authoritative writer for each parameter during each operating phase. A commissioning tool and a PLC initialization sequence must not silently compete for ownership.

| Object (CiA 402, where supported) | Meaning | Acceptance evidence |
| --- | --- | --- |
| 0x6060 | Modes of operation | Requested mode matches the intended command interface |
| 0x6061 | Modes of operation display | Actual mode confirms the request |
| 0x6502 | Supported drive modes | Intended mode is supported according to the drive documentation and reported bit field |
| 0x6093:01 / :02 | Position factor numerator / denominator | Both values and their documented interpretation are checked; denominator is nonzero |
| 0x6064 | Position actual value | A valid feedback sample is available and its units are understood |

Object availability, access permissions, mapping and scaling semantics must be checked against the specific drive documentation. A factor of one does not by itself establish encoder resolution or physical position units.

## Acceptance sequence

Keep motion inhibited using the applicable validated safety measures throughout parameter inspection. Do not write parameters to an enabled drive unless the documented procedure explicitly permits it.

1. Capture the initial parameter values and identify the active configuration owner.
2. Apply the intended configuration through the authorized initialization path, checking each write result and any abort code.
3. Read back the actual values from the drive after initialization. Record discrepancies rather than retrying indefinitely.
4. Compare the acyclic object value with the corresponding cyclic process-image signal, where mapped. Use a stable observation window or timestamped samples; asynchronous reads are not necessarily simultaneous.
5. Repeat read-back after a controlled restart, with motion still inhibited, to distinguish persistent settings from values reapplied at startup.
6. Release the application readiness gate only after all required checks pass. This gate is not a substitute for a safety function.

## Diagnostic interpretation

| Observation | Supported conclusion | Next check |
| --- | --- | --- |
| Configuration accepted, drive read-back differs | End-to-end application not established | Writer, initialization phase, access rights, write result |
| Read-back matches, then changes after startup | Value is not stable across initialization | Startup writer and persistence policy |
| SDO and PDO position both equal zero | Values agree at that observation; feedback dynamics are unproven | Freshness, mapping, and safe independent feedback validation |
| SDO changes, PDO remains constant | Cyclic path requires investigation | Mapping, process-image update, data type and sample age |
| Mode request matches display | Mode selection is confirmed | Drive state, interlocks and command path remain separate checks |

## Verification record

Use one row per axis and parameter, including failed attempts:

```text
axis_id | object | expected | read_back | units | writer
write_result | sample_time | startup_phase | restart_read_back | verdict
```

Record PASS only for the specific property actually verified. A matching stationary sample cannot establish correct dynamic scaling, and a successful write cannot establish persistence. Missing or unsupported evidence is NOT VERIFIED, not PASS.

## Engineering judgment

Separate configuration ownership, drive acceptance, cyclic transport and physical behavior. This prevents a parameter-entry problem from being misclassified as a motor, fieldbus or motion-profile fault. Any subsequent powered motion test requires its own approved limits, interlocks and verification procedure.
