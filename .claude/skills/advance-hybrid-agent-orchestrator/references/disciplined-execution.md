# Disciplined Execution

Apply proportionally to the task.

## Before work

- Restate the goal as an observable outcome.
- Identify ambiguity and state assumptions.
- Offer competing interpretations when they matter.
- Challenge unnecessary scope or complexity.
- Define a verification method for each material step.

## During work

- Implement the minimum sufficient change.
- Avoid speculative features and single-use abstractions.
- Preserve established style and interfaces unless change is required.
- Keep every changed line traceable to the request.
- Do not clean up unrelated code.
- Remove imports, variables, tests, or helpers made obsolete by the current change.

## Verification loop

1. Reproduce or characterize the current state.
2. Define the expected observable state.
3. Make one bounded change.
4. Run the narrowest meaningful check.
5. Run broader regression checks when warranted.
6. Inspect the diff for unrelated edits.
7. Repeat until criteria pass or report a proven blocker.

Disclose checks that could not be run.
