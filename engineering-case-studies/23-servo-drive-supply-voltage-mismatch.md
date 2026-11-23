# Case 23 — Servo Drive Damage Following a Mains-Voltage Connection Error

## Context
An industrial servo-drive test setup used mains-powered drives alongside controller, fieldbus, and motor wiring. Commissioning required verifying the voltage rating of each drive and the actual supply available at each connector.

## Symptom
A servo drive was damaged after a plug intended for a 230 V connection was inserted into an incorrectly identified 400 V supply point. The affected equipment was removed from normal test use.

## Evidence
- The incident record identifies a 230 V versus 400 V supply mismatch at the connection point.
- The socket was not clearly labeled for the voltage supplied.
- Electrical measurements were taken after the incident, and the event was reported through the engineering management chain.
- No component-level failure analysis or certified forensic report is available in the retained record.

## Investigation
The immediate investigation compared the intended equipment supply with the actual electrical supply and reviewed the connector identification. The discrepancy established an unsafe commissioning boundary: mechanical connection and apparent plug compatibility were not sufficient proof of electrical compatibility.

## Root Cause or Engineering Conclusion
**Confirmed incident-level cause:** equipment was connected to a supply voltage inconsistent with the intended 230 V connection; inadequate voltage identification contributed to the connection error.

**Not confirmed:** the specific failed internal semiconductor, protective component, or sequence of electrical damage. The record does not support a claim that a particular internal part was the root cause.

## Resolution
The affected drive was taken out of service and the incident documented and escalated. The record does not establish a completed repair, replacement validation, or verified site-wide connector redesign.

**Recommended preventive controls (not claimed as implemented):**
1. Permanently label supply outlets and drive feeds with voltage, phase configuration, and permitted equipment class.
2. Verify supply voltage using a suitable rated meter and approved safe working procedure before first energization or reconnection.
3. Use appropriately rated, keyed or otherwise non-interchangeable connectors where practical and required by applicable standards.
4. Include an independent supply-rating check in the pre-power commissioning checklist.
5. Require competent personnel to isolate, inspect, and assess damaged equipment before any return to service.

## Verification
**Observed:** the supply mismatch and drive damage were identified and the incident reported.

**Not demonstrated:** successful re-energization of the affected drive, a completed corrective-action audit, or quantitative reduction in recurrence. Preventive controls above require separate documented verification.

## Engineering Lessons
- Never infer supply compatibility from connector fit, location, or prior operation.
- Treat outlet labeling and voltage measurement as independent barriers against wrong-supply energization.
- Separate a confirmed external incident cause from unproven internal failure mechanisms.
- Preserve electrical measurements and incident chronology without publishing internal site details.
- Commissioning quality includes electrical safety controls, not only motion and fieldbus functionality.

> Safety boundary: This case is a retrospective engineering analysis, not an instruction to perform live electrical work. Follow applicable electrical safety procedures and qualified-person requirements.
