# Drive Service Interface Isolation and Firmware Access Checks

## Scope

A commissioning diagnostic procedure for distinguishing USB enumeration, engineering-tool discovery, drive communication and firmware-storage access. It complements the [firmware identifier decoding case](../engineering-case-studies/20-ethercat-sdo-firmware-string-decoding.md).

This is a proposed validation procedure, not a report of a completed repair or firmware update.

## Interface boundaries

| Layer | Evidence | What it does not prove |
| --- | --- | --- |
| Physical USB connection | Device arrival/removal in the operating system | Successful drive protocol communication |
| USB driver | Expected device class and healthy driver status | Correct target selection in the engineering tool |
| Engineering tool | Fresh discovery and target identity | Access to every drive object |
| Drive protocol | Successful read of a documented identity object | Writable or healthy firmware storage |
| Firmware service | Successful documented read of firmware metadata | Safe eligibility for a firmware update |

Native USB does not require a shared IP subnet. A USB-to-Ethernet adapter or a USB interface exposing a virtual network adapter may require network configuration; identify the actual transport before changing IP settings.

## Controlled isolation sequence

1. Establish a safe commissioning state with motion inhibited according to the applicable safety procedure.
2. Record the selected interface, device identity and engineering-tool version.
3. Disconnect the service cable and compare operating-system device enumeration before and after reconnecting.
4. Refresh discovery in the engineering tool. Distinguish cached target entries from a live connection.
5. Read a documented, non-mutating identity parameter and compare it with the expected target.
6. Attempt a documented firmware-version read. Record the exact error and distinguish a transport timeout from an explicit storage-access rejection.
7. If supported, compare the result with an independent read-only communication path. Keep target identity and software version constant.

## Diagnostic decision matrix

| Observation | Next investigation |
| --- | --- |
| No enumeration change | Cable, port, device power, supported interface |
| Enumeration succeeds but discovery fails | Driver, interface selection, tool compatibility |
| Target remains listed after disconnect | Cached discovery or an alternative active transport |
| Identity read succeeds but firmware read fails | Object support, access permissions, firmware-service compatibility, storage diagnostics |
| Both independent paths fail | Shared target-side conditions; escalate with evidence |

An explicit flash-access error alone does not establish physical flash damage. Do not infer a confirmed root cause without additional evidence.

## Change-control boundary

A factory reset and a firmware update are different operations. Neither is a first-line diagnostic for an unresolved storage-access error. Before any destructive operation, establish the exact device variant, approved recovery procedure, configuration backup and restoration capability, and authorization to proceed. Follow the manufacturer's instructions; do not bypass access or safety restrictions.

## Acceptance criteria

- Device arrival and removal are reproducible at the operating-system layer.
- A fresh tool session identifies the intended target.
- A documented identity read succeeds over the selected transport.
- Firmware metadata is either read successfully or the remaining failure is explicitly recorded and escalated.
- No configuration or firmware change is required to complete the read-only diagnostic sequence.

## Engineering conclusion

Connection status, protocol reachability and firmware-storage accessibility are separate acceptance gates. Isolating these layers prevents unnecessary network changes and destructive recovery attempts while preserving evidence for root-cause analysis.
