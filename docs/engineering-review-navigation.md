# Engineering Review Navigation

This guide connects implementation architecture, observed troubleshooting cases and proposed verification methods. It is intended for technical reviewers assessing engineering reasoning rather than counting documentation pages.

## Review paths

| Engineering question | Implementation or methodology | Observed case |
| --- | --- | --- |
| How are drive commands and feedback coordinated? | [CiA 402 state machine](cia402-state-machine.md) | [Controlword enable sequence](../engineering-case-studies/15-controlword-stuck-enable-sequence.md) |
| How is a motion command distinguished from completion? | [Command lifecycle acceptance](plcopen-motion-command-lifecycle-acceptance-matrix.md) | [Target-reached gating](../engineering-case-studies/22-motion-command-target-reached-gating.md) |
| How are physical units translated into drive values? | [Motion scaling](motion-scaling-and-unit-conversion.md) | [Multi-axis scaling mismatch](../engineering-case-studies/08-multi-axis-scaling-mismatch.md) |
| How is fieldbus identity checked before motion? | [EtherCAT diagnostic playbook](ethercat-diagnostic-playbook.md) | [Vendor identity mismatch](../engineering-case-studies/10-ethercat-vendor-id-esi-mismatch.md) |
| How is real-time degradation investigated? | [Real-time test methodology](real-time-motion-test-methodology.md) | [CPU load and frame timeout](../engineering-case-studies/03-cpu-load-frame-timeout.md), [load-test correlation](../engineering-case-studies/16-ethercat-load-test-correlation.md) |
| How is a controller update accepted? | [Image activation and rollback](controller-image-activation-and-rollback.md), [initialization evidence matrix](fieldbus-initialization-evidence-matrix.md) | No closed update-related case is asserted here. |

## Evidence review contract

For each path, identify the intended behavior, observed deviation, diagnostic evidence, intervention and verification boundary. A design guide describes a proposed or reusable approach; it does not establish that every test has been executed. A case study records an investigation within its stated scope; it does not establish production qualification.

Use the following review questions:

- Which interface or state transition owns the behavior?
- What observation distinguishes the leading hypothesis from alternatives?
- Was the intervention isolated, and was the original failure condition reproduced?
- What evidence supports recovery, and what remains unverified?
- Which regression checks would detect recurrence?

## Suggested review sequence

1. Read the [architecture](architecture.md) to establish system boundaries.
2. Select one command-handling case and one communication or timing case from the table.
3. Compare their evidence and conclusions against the corresponding methodology.
4. Consult the [multi-axis validation matrix](multi-axis-validation-test-matrix.md) for prospective regression coverage.
5. Use the [case-study index](../engineering-case-studies/README.md) to explore additional investigations.

This navigation does not add new measured results or claim customer deployment, certification or production acceptance. It preserves the distinction between implementation patterns, reported observations and planned verification.
