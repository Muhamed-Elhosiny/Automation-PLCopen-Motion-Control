# EtherCAT PDO Layout Readback and Process-Image Acceptance

## Scope

A device identity match establishes which description is applicable; it does not establish that the deployed cyclic process image matches the drive. This commissioning procedure separates identity, configured mapping, active mapping and application offsets. It uses standard CoE objects and synthetic test vectors, not hardware-specific measurements.

## Evidence chain

| Layer | Evidence | Acceptance |
|---|---|---|
| Device description | Selected ESI device and PDO entries | Correct identity and intended profile |
| Master configuration | Deployed ENI, assigned PDOs and process-image offsets | Matches intended layout |
| Drive configuration | Read back assignment and mapping objects where supported | Matches deployed configuration |
| Application | Typed channel bindings, offsets and direction | Matches master process image |
| Runtime | EtherCAT state, working counter and valid feedback | Expected cyclic exchange; no unexplained discrepancies |

## Read-only mapping reconstruction

With motion inhibited and the system in an appropriate diagnostic state, inspect 0x1C12 (RxPDO assignment) and 0x1C13 (TxPDO assignment), where implemented. Subindex 0 gives the number of assigned PDOs; subsequent subindices identify the mapping objects. Read each referenced mapping object's subindex 0 and its entries in order. A standard 32-bit mapping entry encodes index in bits 31–16, subindex in bits 15–8 and length in bits 7–0. Preserve padding entries and direction. An SDO abort is unavailable evidence, not a zero-length mapping. Fixed or vendor-specific mappings may require the device documentation instead.

Compute each cumulative bit offset by summing preceding entry lengths. Compare the resulting layout with the ENI and application bindings, including explicit padding and alignment. Do not infer the active size from an ESI Sync Manager default size alone.

## Synthetic acceptance vectors

| Mapping entry | Decoded object | Length | Expected bit offset in example RxPDO |
|---|---|---:|---:|
| 0x60400010 | Controlword, subindex 0 | 16 | 0 |
| 0x607A0020 | Target position, subindex 0 | 32 | 16 |

The example contains 48 bits (6 bytes) before any explicit padding. An application expecting the position at byte 4 instead of byte 2 fails layout acceptance even if the device reaches OP. A second synthetic layout inserts a 32-bit target velocity entry (0x60FF0020) between these entries: position moves to byte 6 and the total becomes 10 bytes. These are illustrative layouts, not a claim about a particular drive.

## Verification matrix

| Injected discrepancy (offline) | Expected result |
|---|---|
| Correct identity, different PDO order | Reject layout |
| Same total size, swapped 32-bit entries | Reject semantic mapping |
| Explicit padding omitted from offset calculation | Reject offset calculation |
| Mapping read returns an SDO abort | Mark readback unavailable; require alternative evidence |
| Correct mapping but invalid cyclic feedback | Reject runtime acceptance |
| All layers agree and valid cyclic feedback is observed | Pass layout acceptance only |

## Engineering conclusion

A matching byte count is necessary but insufficient: object identity, order, width, signedness at the application layer, direction and offsets must agree. OP and a valid working counter do not prove semantic correctness. Layout acceptance does not authorize motion or replace drive-state, interlock and safety validation. Preserve the baseline configuration and compare one change at a time; do not write mapping objects on an active motion system as a diagnostic shortcut.
