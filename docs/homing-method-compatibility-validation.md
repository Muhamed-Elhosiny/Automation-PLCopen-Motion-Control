# Homing Method Compatibility and Acceptance

## Scope
Define a commissioning procedure for PLCopen-style homing commands mapped to CiA 402 drives. A method identifier is an interface contract, not proof that the controller and drive implement identical behavior.

## Interface checks
- Record the requested library method, the drive-supported method and the intended reference event separately.
- Consult the applicable drive manual and library version before translating method identifiers. Do not assume numerical equivalence across interfaces.
- Where supported, read back the configured homing method (0x6098) and verify the operating mode using 0x6061.
- Distinguish current-position referencing from index-pulse and switch-based homing. They have different movement and sensor requirements.

## Acceptance matrix

| Test | Expected evidence |
|---|---|
| Unsupported method | Explicit rejection or diagnostic; no unintended motion |
| Current-position reference | No commanded travel; resulting coordinate matches configured reference within tolerance |
| Index-pulse reference | Reference event detected and resulting coordinate verified |
| Interrupted homing | Completion not reported; reference validity assessed before subsequent motion |
| Repeatability | Reference deviation within application-defined tolerance over repeated trials |

## Commissioning sequence
1. Establish approved travel limits, guarding and stopping provisions. Confirm the selected method's possible movement before enabling the axis.
2. Record initial position, method selection, operating mode and reference validity.
3. Execute one approved homing command and capture command status, drive feedback and actual position.
4. Evaluate mode-specific homing status (including attained/error indications where supported), rather than relying solely on a function-block Done signal.
5. Verify the resulting coordinate against an independent reference appropriate to the method.
6. Repeat under the same conditions and record the spread. Treat an unsupported or ambiguous mapping as a configuration issue until resolved.

## Engineering conclusion
A successful index-based reference does not establish that current-position referencing is supported. Validate each method independently, including the mapping between library and drive. This matrix defines proposed acceptance tests; it does not claim measured results or certification.
