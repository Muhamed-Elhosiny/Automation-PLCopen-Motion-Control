# Encoder Rollover and Position Continuity

## Scope

A cyclic motion interface may expose position as a finite-width counter. Where the device explicitly specifies modulo counter behavior, a numerical wrap must not be interpreted as a physical position jump. This implementation note defines an offline validation approach for a 32-bit position counter; it does not assert that any particular drive uses this representation.

## Interface and arithmetic

Decode the raw position as an unsigned 32-bit bit pattern. Calculate the difference in a wider integer type before applying modulo correction:

```text
M = 4294967296
H = 2147483648
delta = int64(current_raw) - int64(previous_raw)
if delta == H or delta == -H:
    reject ambiguous displacement
else if delta > H:
    delta = delta - M
else if delta < -H:
    delta = delta + M
```

Accumulate accepted increments in a checked wide integer. Convert to engineering units only after resolving the counter discontinuity. Avoid signed 32-bit subtraction, which may overflow before correction.

The method assumes actual displacement between valid samples is strictly less than half the counter range. Establish a tighter application-specific bound using maximum credible speed, elapsed acquisition time, quantization and measurement tolerance. A missed acquisition or reset may invalidate this assumption; do not silently infer continuity.

## Offline acceptance vectors

All inputs below are synthetic unsigned decimal counts; expected values are derived analytically, not measured on hardware.

| Previous | Current | Expected increment | Interpretation |
|---:|---:|---:|---|
| 100 | 125 | +25 | Forward |
| 125 | 100 | -25 | Reverse |
| 4294967290 | 4 | +10 | Forward wrap |
| 4 | 4294967290 | -10 | Reverse wrap |
| 2147483647 | 2147483648 | +1 | Signed representation boundary |
| 100 | 100 | 0 | No displacement |
| 0 | 2147483648 | Reject | Ambiguous half-range |

For a hypothetical maximum credible increment of 100 counts, a transition from 100 to 500 must be rejected even though its modulo difference is mathematically valid.

## Commissioning and verification

1. Confirm counter width, signed representation, rollover semantics and scaling in the device documentation.
2. Run the offline vectors before integrating the conversion into the cyclic task.
3. On an authorized validation setup, compare increments against independent reference motion in both directions. Use simulated feedback for boundary tests where physical travel would be unsafe.
4. Invalidate continuity after a reset, homing discontinuity, communication loss or acquisition gap unless continuity can be independently established.
5. Record raw samples, corrected increments, acquisition timestamps, validity flags and reference changes. Re-establish the position reference through the approved commissioning procedure before enabling dependent motion.

## Engineering conclusion

A valid numeric difference is not necessarily a valid physical displacement. Counter representation, acquisition validity and reference continuity must be verified independently. This is a proposed implementation and acceptance method; hardware verification remains open. It is not a safety-rated position monitoring function.
