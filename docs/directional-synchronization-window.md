# Directional Synchronization Window — Preflight Diagnostics

## Engineering objective

A position-triggered master/follower synchronization request can be rejected even when both axes are within their individual position limits. This note defines an offline diagnostic pattern for a forward-only or reverse-only approach to a fixed synchronization coordinate. It complements the [static coordinated-axis envelope](coordinated-axis-position-envelope.md).

The model is deliberately generic; it does not describe a particular vendor's synchronization algorithm or report hardware test results.

## Directional distance

Let m be the current master position, s the requested synchronization coordinate, and d the intended travel direction (+1 or -1). All positions must share the same reference frame and units.

```text
remaining = d * (s - m)
```

A negative result means the synchronization coordinate is behind the master in the selected direction. Zero means the master is already at the coordinate. Neither establishes that the follower can complete its transition. For this non-wrapping, no-reversal model, reject a negative distance before evaluating trajectory feasibility.

For a positive distance, a constant nonzero master speed magnitude v gives an estimated time window:

```text
available_time = remaining / v
```

This estimate is not valid for arbitrary acceleration, reversal or modulo-axis motion. A stationary master requires separate handling rather than division by zero.

## Offline reference vectors

All values below are synthetic; position is in mm and speed magnitude in mm/s.

| Master position | Sync coordinate | Direction | Speed | Remaining | Expected preflight result |
| ---: | ---: | ---: | ---: | ---: | --- |
| 20 | 80 | +1 | 30 | 60 | Ahead; estimated 2 s |
| 100 | 80 | +1 | 30 | -20 | Behind; reject in this model |
| 100 | 80 | -1 | 30 | 20 | Ahead; estimated 0.667 s |
| 20 | 80 | -1 | 30 | -60 | Behind; reject in this model |
| 80 | 80 | +1 | 30 | 0 | At coordinate; transition feasibility unresolved |
| 20 | 80 | +1 | 0 | 60 | Stationary; no constant-speed time estimate |
| 20 | 80 | +1 | 60 | 60 | Ahead; estimated 1 s |

## Diagnostic evidence contract

Record a coherent snapshot at command acceptance or rejection:

- Master and follower actual positions, velocities, reference validity and feedback timestamp.
- Requested synchronization coordinate, direction, ratio, offset and command identifier.
- Configured velocity, acceleration, deceleration and jerk limits for the follower.
- Derived directional distance, applicable time estimate, and the specific failed predicate.

Distinguish a coordinate-behind-master rejection from an insufficient dynamic transition window, invalid reference, stale feedback or an unsupported operating mode. A generic synchronization error alone does not establish which predicate failed.

## Verification strategy

First evaluate the vectors offline. Compare a valid forward approach against a coordinate already passed, holding other inputs constant. Then vary speed while preserving the geometry to isolate dynamic feasibility from directional feasibility. Check reverse travel separately. For a real implementation, compare command-time feedback with the documented function-block semantics and record actual diagnostic output.

A positive remaining distance is necessary for an upcoming coordinate in this restricted model, not sufficient for successful coupling. Follower initial state, trajectory limits, intermediate positions and synchronization semantics must be checked independently. Modulo axes and permitted reversal require different geometry. Software preflight is not a safety-rated function.

## Evidence status

The arithmetic is analytically derived. The vectors are proposed regression inputs, not executed hardware tests. No vendor-specific rejection cause or successful corrective action is claimed.
