# Offline Motion Scaling — Reference Test Vectors

## Scope

The motion-control architecture separates engineering-unit commands from drive-specific integer process data. This reference fixture makes conversion behavior independently reviewable before commissioning an axis. Values below are synthetic, not measured drive parameters or reported test results.

## Reference model

Assume 10,000 counts per motor revolution, a reduction of 5 motor revolutions per output revolution, and 20 mm travel per output revolution. The resulting scale is 2,500 counts/mm. For this fixture only, velocity is expressed in counts/s and acceleration in counts/s². Actual drive units must be verified independently; position scaling alone does not establish velocity scaling.

| Quantity | Engineering input | Expected raw output |
|---|---:|---:|
| Position | 12.5 mm | 31,250 counts |
| Position | -12.5 mm | -31,250 counts |
| Velocity | 40 mm/s | 100,000 counts/s |
| Velocity | -40 mm/s | -100,000 counts/s |
| Acceleration magnitude | 80 mm/s² | 200,000 counts/s² |
| Position feedback | 1 count | 0.0004 mm |

## Executable reference fixture

The following Python 3 code uses only the standard library. It defines a proposed rounding contract (nearest integer, ties away from zero) and rejects invalid scale and signed 32-bit overflow. It is independent of PLC runtime rounding behavior and must not be treated as deployed motion code.

```python
from fractions import Fraction as F

SCALE = F(10000 * 5, 20)

def encode(value, scale=SCALE):
    if scale <= 0:
        raise ValueError('invalid scale')
    raw = F(value) * scale
    magnitude = abs(raw) + F(1, 2)
    result = (magnitude.numerator // magnitude.denominator)
    if raw < 0:
        result = -result
    if not -(2**31) <= result <= 2**31 - 1:
        raise OverflowError('raw value outside signed 32-bit range')
    return result

def decode(raw, scale=SCALE):
    if scale <= 0:
        raise ValueError('invalid scale')
    return F(raw) / scale

for value, expected in [('12.5', 31250), ('-12.5', -31250),
                        ('40', 100000), ('-40', -100000),
                        ('80', 200000), ('0.0002', 1),
                        ('-0.0002', -1), ('0', 0)]:
    assert encode(value) == expected
    assert abs(decode(expected) - F(value)) <= F(1, 5000)

for raw in [-(2**31), 2**31 - 1]:
    assert encode(decode(raw)) == raw

for raw in [-(2**31)-1, 2**31]:
    try:
        encode(decode(raw))
    except OverflowError:
        pass
    else:
        raise AssertionError('overflow not rejected')

try:
    encode(1, F(0))
except ValueError:
    pass
else:
    raise AssertionError('zero scale not rejected')
```

## Integration and verification

- Run the same vectors against the PLC conversion layer without enabling drive motion. Record expected and actual integer values, including negative commands and boundary cases.
- Repeat with a second axis configuration to detect accidental sharing of scale parameters. Check that changing one axis does not alter another axis's output.
- Verify the drive-specific velocity and acceleration units, signedness, and data widths against its documented interface before mapping the fixture to PDOs.
- Reject invalid configuration and out-of-range commands before they reach the motion command path; do not silently wrap integer values.
- Treat successful offline conversion as a prerequisite, not evidence of physical travel accuracy or safe motion. Physical validation requires a separately controlled commissioning procedure.

## Evidence status

Expected values are analytically derived. No PLC execution, hardware validation, or physical measurement is claimed by this document. Record those results separately with the tested configuration and software revision.
