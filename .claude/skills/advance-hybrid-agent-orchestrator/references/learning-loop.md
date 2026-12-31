# Learning Loop

Preserve useful lessons without polluting durable context.

When TO is active, follow [task-observer.md](task-observer.md): its shared observation log is the sole carrier of proposed skill improvements. This learning loop evaluates signals; it does not bypass TO capture or its review/staging gates. Project decisions and acceptance evidence retain their own records. The manager writes observations, while delegates report them without restarting TO.

## Capture

During substantial work, record raw signals:

- failed approach and observed result
- hypothesis and whether it was confirmed
- user correction
- changed assumption
- reusable diagnostic or verification
- repeated process failure

Do not convert a single observation into a general rule prematurely.

## Consolidate

At a natural checkpoint or hand-off:

1. Group signals by root cause, not surface wording.
2. Separate confirmed evidence from hypotheses.
3. Identify recurrence and significance.
4. Submit candidate lessons to adversarial review.
5. Keep only lessons that pass the gates.

## Gates

- **Reusable:** helps in a future similar task.
- **Non-trivial:** required discovery rather than an obvious lookup.
- **Verified:** supported by an observed result or user confirmation.
- **Actionable:** changes a future decision or procedure.
- **Significant:** losing it could plausibly cause a future failure.
- **Scoped:** states where it applies and where it does not.

## Evaluate skill changes

At the existing review checkpoint, search the target skill and its linked references for an equivalent rule. Compare when it applies, what it changes, and the failure it addresses. Keep an equivalent rule if it already covers the case. When coverage is incomplete, propose the smallest edit to that rule.

For a proposed behavior change, compare the current and candidate instructions on the documented failure and one nearby case where the rule should stay inactive. Use the same inputs and acceptance criteria. Record the expected and observed outcomes through the existing review path. If either case cannot be run, record the check as pending. Advance a candidate through the existing authorization gates when it fixes the failure and preserves the nearby behavior.

Adapted from the [AutoSkill improvement workflow](https://github.com/David-Li0406/meta-skill-evloving/blob/ca3a335628981df10c36e00cb9850df2c247ab9a/AutoSkill/skills/autoskill/SKILL.md).

## Routing

- project-specific fix → project documentation or solution notes
- reusable process rule → TO observation for authorized review; update project/agent instructions only within explicit user authorization
- factual recall → user-approved memory or reference
- unresolved hypothesis → open question or risk register
- below threshold → session summary only

Never write durable memory, global rules, or unrelated files without user authorization. Never erase contradictory evidence.
