# Multi-Axis Motion Control — Verification and Validation Matrix

## Scope and evidence status

This is a proposed, vendor-neutral test specification for a PLCopen-style motion implementation with cyclic drive feedback. It converts commissioning and regression objectives into individually traceable tests. No hardware execution, qualification or measured results are claimed.

## Test prerequisites

Record the software revision, drive configuration baseline, axis count, operating modes, task period, test equipment and approved operating envelope. Define position, velocity, timing and timeout tolerances from the system requirements before testing. Powered tests require the applicable machine safety procedures and authorized personnel; offline tests should precede hardware execution.

## Requirements and test cases

| ID | Requirement / stimulus | Observable acceptance criterion | Evidence |
| --- | --- | --- | --- |
| V01 | Enable a configured axis with valid feedback | Actual drive state confirms enable; command completion alone is insufficient | State and FB trace |
| V02 | Request an unsupported or unconfirmed operating mode | Motion request is rejected or held according to the interface contract | Requested and reported mode, error |
| V03 | Issue a bounded velocity command | Direction and steady-state velocity meet approved tolerances | Setpoint and actual velocity |
| V04 | Execute absolute and relative position commands separately | Final position meets tolerance; completion follows the specified feedback condition | Initial, target and actual position |
| V05 | Issue a normal stop during motion | Command lifecycle and deceleration satisfy the defined stop behavior | Velocity and FB state trace |
| V06 | Submit competing commands to one axis | Arbitration, rejection or abort follows the documented buffering policy | Both FB instances and active command |
| V07 | Run independent commands on multiple axes | Each axis retains its own command state and feedback association | Per-axis synchronized trace |
| V08 | Exercise a coordinated group with one required axis unavailable | Group behavior follows the defined readiness and fault policy | Group and individual axis states |
| V09 | Simulate invalid or stale feedback offline | Stale values cannot satisfy readiness or completion conditions | Validity flags and command state |
| V10 | Simulate fault and recovery offline | Error is observable; reset does not implicitly restart an old command | Error, reset and command history |
| V11 | Repeat representative workloads at increasing axis counts | Communication and task timing remain within approved limits | Timing distribution and bus diagnostics |
| V12 | Repeat a previously passing test after a baseline change | Same acceptance criteria are met or the deviation is documented | Before/after evidence and baseline IDs |

## Execution strategy

1. Run interface and command-state tests with simulated feedback first.
2. Execute approved single-axis hardware tests before expanding to independent multi-axis workloads.
3. Exercise coordinated behavior only where the implementation explicitly supports it.
4. Use the same workload and measurement method for baseline and regression comparisons.
5. Stop execution on unexpected behavior according to the approved test procedure; preserve evidence before resetting or changing configuration.

## Evidence record

For each test record the test ID, requirement reference, baseline ID, preconditions, stimulus, expected result, observed result, trace reference and disposition. Use PASS, FAIL, BLOCKED or NOT RUN; missing evidence is not a pass. A blocked test must identify the missing prerequisite. Retests retain the original failed record and link to the corrective change.

Example (synthetic, not executed):

| Test | Baseline | Expected | Observed | Disposition |
| --- | --- | --- | --- | --- |
| V04 | Example-A | Final error within approved tolerance | Not measured | NOT RUN |
| V09 | Example-A | Stale feedback cannot complete command | Not measured | NOT RUN |

## Release review

Map every mandatory requirement to at least one executed test. Review failures, blocked tests and configuration changes before accepting a baseline. Functional acceptance does not establish safety certification or authorize machine operation.

Related engineering references: [commissioning workflow](commissioning-workflow.md), [real-time test methodology](real-time-motion-test-methodology.md), [firmware baseline change control](firmware-baseline-change-control.md), and [feedback freshness vectors](offline-axis-feedback-freshness-test-vectors.md).
