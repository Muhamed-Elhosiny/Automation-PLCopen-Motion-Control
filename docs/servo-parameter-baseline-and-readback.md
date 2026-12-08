# Servo Parameter Baseline and Read-back Verification

## Scope

A vendor-neutral commissioning procedure for maintaining a traceable motor/drive parameter baseline across multiple servo axes, particularly after drive firmware changes. This extends the [commissioning workflow](commissioning-workflow.md) with configuration acceptance before powered motion. It is a proposed verification procedure, not a record of completed tests.

## Configuration ownership

Separate the motor manufacturer's rated data, drive-specific configuration, application scaling and runtime commands. A firmware version match alone does not establish that the motor configuration is correct.

| Parameter group | Authoritative reference | Verification |
| --- | --- | --- |
| Motor identity and ratings | Approved motor documentation and nameplate | Match installed motor to selected parameter set |
| Feedback type and resolution | Motor/feedback documentation | Confirm supported interface and configured resolution |
| Current, torque and speed limits | Approved drive/motor combination and application limits | Read back limits with units and compare against approved values |
| Gear ratio and engineering units | Mechanical design and application configuration | Independently calculate conversion and verify feedback |
| Control mode and PDO mapping | Fieldbus configuration | Compare configured mode and mapping with reported values |
| Firmware and parameter revision | Approved configuration baseline | Record actual revision and compatibility status |

## Commissioning sequence

1. Establish an approved configuration for each axis and identify the physical motor/drive pairing. Keep motion inhibited using the applicable safety procedure.
2. Export the existing parameter set before changes, if supported. Preserve a recoverable baseline and record firmware compatibility.
3. Apply only the approved parameter set using the supported commissioning interface. Do not copy motor-specific settings blindly between axes.
4. Read back the applied values from the drive rather than relying solely on a successful write acknowledgement. Normalize units before comparing values.
5. Save persistent settings according to the drive documentation. Where a restart is required, perform it under controlled conditions and repeat the read-back.
6. Verify communication, mode feedback and axis readiness before proceeding to an authorized low-speed motion check. Expand to additional axes only after individual acceptance.

## Evidence record

Use one record per axis. The following is an unpopulated template; actual serial numbers and parameter exports belong in the authorized engineering environment, not a public portfolio.

| Axis reference | Parameter / unit | Approved value | Applied read-back | After restart | Disposition |
| --- | --- | --- | --- | --- | --- |
| Axis A | Feedback resolution / counts per revolution | Pending | Pending | Pending | Not executed |
| Axis A | Speed limit / specified unit | Pending | Pending | Pending | Not executed |
| Axis B | Motor configuration identifier | Pending | Pending | Pending | Not executed |

Record the configuration revision, firmware revision, evidence location and reviewer alongside each record. Use exact comparisons for discrete identifiers and documented tolerances for numeric values where appropriate.

## Fault isolation and acceptance

- A write acknowledgement without matching read-back indicates an unresolved configuration discrepancy.
- A matching read-back before restart but a mismatch afterward requires investigation of persistence or startup configuration overrides.
- Correct motor parameters with incorrect physical velocity require separate checks of feedback scaling, gearing and command units; see [scaling mismatch case](../engineering-case-studies/08-multi-axis-scaling-mismatch.md).
- Correct parameter values do not prove stable motion or real-time performance. Apply the [multi-axis validation matrix](multi-axis-validation-test-matrix.md) after configuration acceptance.

Do not release an axis for automatic motion when its required parameter evidence is missing or inconsistent. Application-level readiness checks are not a substitute for safety-rated functions.

## Engineering conclusion

Treat motor parameterization as a controlled configuration change with an independently verifiable baseline. This makes firmware-related regressions easier to isolate and prevents configuration differences from being mistaken for motion-library defects.
