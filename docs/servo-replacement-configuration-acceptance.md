# Servo Drive Replacement — Configuration Compatibility and Acceptance

## Scope
A replacement drive can communicate correctly while its motor-control configuration remains incompatible with the installed motor or feedback device. This proposed commissioning acceptance procedure addresses configuration equivalence, rather than claiming a verified root cause or completed hardware test.

## Configuration comparison
Use approved equipment documentation and a known-good configuration export where available. Record differences before importing or changing parameters. A matching parameter number alone does not establish equivalent semantics across firmware or hardware variants.

| Configuration domain | Evidence required | Acceptance gate |
|---|---|---|
| Hardware and firmware | Approved drive/motor pairing and firmware compatibility | Supported combination documented |
| Motor model | Rated electrical data, motor technology and pole-pair definition | Matches approved motor data and units |
| Feedback | Encoder technology, resolution, interface and assignment | Compatible feedback configuration documented |
| Control configuration | Approved commutation and regulation configuration | Manufacturer commissioning requirements satisfied |
| Application interface | Operating modes, scaling and process-data mapping | Matches application contract |
| Protective functions | Approved safety configuration and validation records | Independent protective-function acceptance |

## Evidence and disposition
Classify every difference as equivalent, approved change, incompatible or unresolved. Preserve the source revision, target revision, parameter meaning, units and evidence reference. Do not copy an entire parameter set blindly: hardware-specific calibration and safety settings may require separate approved procedures.

A successful communication check is not evidence of motor compatibility. Likewise, a matching motor nameplate does not establish correct feedback assignment. Treat unresolved compatibility as a commissioning hold point, not a tuning problem.

## Release gates
1. Review the configuration comparison with the equipment safely isolated and resolve unsupported or unknown combinations.
2. Obtain the required electrical and protective-function checks from qualified personnel under the applicable manufacturer procedures.
3. Where authorized by the risk assessment, collect bounded commissioning evidence using approved procedures and compare it with the application acceptance criteria.
4. Record the final configuration revision, evidence references, outstanding deviations and release decision. Unexpected motion or protective events require stopping the test and reassessing the configuration.

No universal gain, current or motion threshold is assumed. This document does not authorize bypassing protective functions or modifying energized equipment.

## Related validation
- [Oscillation source isolation](servo-oscillation-source-isolation.md): distinguish command-path and local-control behavior after compatibility is established.
- [Parameter persistence](drive-parameter-persistence-validation.md): establish whether approved settings survive restart.

The engineering deliverable is a traceable compatibility decision and acceptance record, not merely a successful drive enable.
