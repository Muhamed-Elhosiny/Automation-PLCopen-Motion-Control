# Coordinated Axis Position Envelope

## Engineering objective

A coordinated motion request must be feasible for every participating axis, not only the reference axis. This design note derives a static position envelope for a linear master/follower relationship. It complements the [motion scaling reference](offline-motion-scaling-test-vectors.md) and [multi-axis validation matrix](multi-axis-validation-test-matrix.md).

The numerical examples are synthetic engineering test vectors, not measurements or actual machine limits. No hardware validation is claimed.

## Coordinate contract

Normalize position feedback and configured limits to consistent engineering units and reference frames before evaluating a group request. For follower i, define:

```text
q_i = a_i * m + b_i
L_i <= q_i <= U_i
```

Here m is the master coordinate, a_i is the signed transmission ratio, b_i is the offset, and L_i and U_i are the follower's approved software position bounds.

For a nonzero ratio, the permitted master interval is:

```text
x = (L_i - b_i) / a_i
y = (U_i - b_i) / a_i
I_i = [min(x,y), max(x,y)]
I_group = I_master intersect I_1 intersect ... intersect I_n
```

A zero ratio contributes no master restriction if its fixed offset is inside the follower bounds; otherwise the group configuration is infeasible. An empty intersection must be reported rather than silently clamping a coordinated command.

## Worked example

| Axis | Ratio | Offset | Position bounds | Master interval |
| --- | ---: | ---: | --- | --- |
| Master | 1 | 0 | [0, 100] | [0, 100] |
| Follower A | 2 | 10 | [10, 170] | [0, 80] |
| Follower B | -1 | 90 | [30, 90] | [0, 60] |

The static group envelope is [0, 60]. Follower B is the limiting axis at the upper boundary, even though the master alone permits a position of 100.

## Offline acceptance vectors

| Request or configuration | Expected static result |
| --- | --- |
| Master target 50 | Accept: follower targets 110 and 40 |
| Master target 60 | Boundary: follower B target 30 |
| Master target 61 | Reject: follower B target 29 |
| Master target -1 | Reject: outside group envelope |
| Add fixed follower with offset 5 and bounds [0, 10] | Envelope unchanged |
| Add fixed follower with offset 15 and bounds [0, 10] | Infeasible configuration |
| Add follower with ratio 1, offset 0, bounds [70, 90] | Empty intersection |

## Verification and limitations

- Check axis identity, homing/reference validity, feedback freshness, units and direction before interpreting actual position.
- Compare the observed follower position with its expected position at the same timestamp; sequential mailbox reads alone do not establish synchronization.
- Test both ratio signs, nonzero offsets, zero ratios, empty intersections and exact boundaries offline.
- Define numerical rounding and conservative margins before converting an engineering envelope to integer drive units.
- Static endpoint feasibility is not a dynamic trajectory guarantee. Velocity, acceleration, following error, stopping distance, coupling transients and intermediate path constraints require separate validation.
- Software position bounds are not a substitute for safety-rated functions or approved machine safety procedures. Do not use the example numbers to command hardware.

## Evidence status

The interval and vectors are analytically derived. Implementation execution and physical validation remain unverified. Record the actual configuration revision, expected and observed results, and limiting axis when executing a regression test.
