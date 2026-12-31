# Goal-Driven Agent Loop

## Goal schema

| Field | Requirement |
| --- | --- |
| Objective | Observable end state |
| Proof | Command, artifact, evidence, or acceptance check |
| Invariants | Constraints that must remain true |
| Limits | Time, turns, retries, cost, or scope |
| Stop conditions | Complete, interrupted, blocked, unsafe, or exhausted |
| Escalation | Information or authority required from the user |

## Loop

1. Receive the goal and current context.
2. Evaluate the goal gap.
3. Plan the smallest next action.
4. Request or execute authorized tools.
5. Read the actual tool result.
6. Update state, risks, and assumptions.
7. Run the narrowest meaningful verification.
8. Continue if the goal remains unmet and safe progress is possible.
9. Replan after a failed attempt.
10. Stop and report after repeated no-progress attempts, exhausted limits, or a boundary requiring user action.

## Completion audit

Before declaring success:

- evaluate each acceptance criterion separately
- cite the supporting test, artifact, or observation
- confirm invariants and exclusions remained intact
- disclose skipped or unavailable checks
- distinguish complete, partially complete, blocked, and failed

The worker must not be the sole authority for high-impact completion. Use an independent reviewer or evaluator when warranted.

## Persistence boundary

Do not create hooks, background processes, local databases, or persistent goal state unless the user requests it and the environment permits it. This skill provides the workflow even when a platform-specific `/goal` feature is unavailable.
