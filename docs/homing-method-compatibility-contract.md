# Homing Method Compatibility Contract

## Scope

A PLC motion interface and a CiA 402 drive may expose different homing-method enumerations. This design note defines an integration contract and offline acceptance vectors for that boundary. It is not a report of completed hardware tests.

## Interface boundaries

- Application intent: reference the current position, search an encoder index, or perform a switch-based reference procedure.
- Motion library: translates application intent into its documented homing enumeration.
- Drive: interprets the signed method value in object 0x6098 according to its supported profile and firmware.
- Execution: the selected operating mode, drive state, start command and homing feedback determine whether the procedure actually completes.

A matching numeric value is not proof of matching behavior. Conversely, different numeric values may represent equivalent intent. Some implementations document current-position referencing as method 35, method 37, or both. Do not assume universal support or silently substitute one for the other. Index-based homing is a distinct operation and may require physical movement.

## Compatibility record

For each supported drive/firmware combination, record the application intent, library enumeration, transmitted method, documented drive semantics, evidence source and verification status. Keep unsupported combinations explicit. Where readable, check the selected method by read-back; successful read-back alone does not establish correct execution.

## Offline acceptance vectors

The following capability sets are synthetic fixtures, not claims about particular products.

| Fixture | Requested intent | Documented drive capability | Expected mapping decision |
| --- | --- | --- | --- |
| A | Current position | 35 only | Select 35 through an explicitly approved mapping |
| B | Current position | 37 only | Select 37 through an explicitly approved mapping |
| C | Current position | 35 and 37 equivalent | Select the configured, verified preference |
| D | Current position | Index search only | Reject; do not substitute a moving procedure |
| E | Current position | Unknown | Block execution pending compatibility evidence |
| F | Current position | Approved method, read-back differs | Block execution and report configuration mismatch |

## Hardware verification plan

1. Confirm the applicable drive manual and firmware, including the method's motion behavior and reference-offset semantics.
2. Establish a controlled commissioning environment with appropriate machine safety measures and travel clearance.
3. Record the library request, actual method written, method read-back where supported, operating-mode feedback, statusword and position feedback.
4. Verify completion against the drive's documented homing-attained and error indications, with command-context gating to exclude stale completion flags.
5. For current-position referencing, independently verify the expected coordinate change and absence of unintended physical movement. For index search, verify the documented reference behavior separately.
6. Confirm subsequent absolute-position interpretation before releasing the axis for coordinated motion.

## Engineering decision

Prefer an explicit, versioned capability mapping over a global numeric alias. Reject unknown or incompatible methods before starting homing. Preserve the distinction between configuration acceptance, successful execution and valid position reference. The offline vectors above are expected outcomes; hardware acceptance remains pending until evidence is recorded.

Related protocol: [Homing and position-motion verification](cia402-homing-and-position-motion-verification.md).
