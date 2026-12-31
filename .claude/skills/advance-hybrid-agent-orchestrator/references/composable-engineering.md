# Composable Engineering Workflow

Use this reference for software delivery. It independently adapts general practices from Matt Pocock’s skills collection; it does not bundle or invoke that external package.

## Routing table

| Signal | Practice | Exit condition |
| --- | --- | --- |
| The correct workflow is unclear | Workflow routing | One smallest sufficient path is selected |
| Important choices remain unclear | Decision interview | Material branches are resolved and confirmed |
| Existing documents contain uncertain claims | Document grilling | Claims, contradictions, and unresolved decisions are surfaced |
| A technical question needs durable evidence | Research | A concise, cited finding answers the question |
| Terms are vague, overloaded, or inconsistent | Domain modeling | Canonical terms and boundaries are explicit |
| A risky design assumption can be tested cheaply | Prototype | A disposable experiment answers one named question |
| The desired outcome is understood but not specified | Specification | Behavior, boundaries, acceptance evidence, and exclusions are explicit |
| Work is too large for one bounded package | Vertical slicing | Each slice is independently verifiable and blockers are declared |
| Interface or module shape carries lasting cost | Design comparison | A testable seam and smallest sufficient interface are chosen |
| New behavior has a stable public seam | Test-first implementation | A behavioral test fails, the minimal change passes it, and the slice is verified |
| A bug is hard, flaky, or performance-related | Diagnosis loop | Exact symptom is reproducible, root cause is tested, and regression protection exists |
| Incoming work needs disposition | Triage | Priority, state, owner, and next action are explicit |
| Architecture is degrading | Architecture improvement | One evidence-backed improvement is scoped with a safe migration path |
| Implementation is ready to assess | Two-axis review | Standards/design findings and spec-coverage findings are reported separately |
| Work must cross a context or agent boundary | Hand-off | Another agent can continue from evidence without rediscovery |
| The user wants durable understanding | Teaching | A learner-calibrated explanation includes practice and a comprehension check |
| The task is to author an agent skill | Skill authoring | Triggers, workflow, boundaries, and validation are explicit |

## Select the smallest sufficient route

Treat the external skill names as conceptual routing labels, not commands that must all run:

- **Route:** use an `ask-matt`-style router when the request is ambiguous. Choose one primary workflow and only the supporting practices it needs.
- **Discover and challenge:** use `grill-me` or reusable `grilling` for consequential user-owned decisions; use `grill-with-docs` when existing documents and domain language must also be challenged; use `research` for source-backed facts; use `wayfinder` for a large unknown space.
- **Shape the work:** use `domain-modeling` for vocabulary and boundaries, `prototype` for cheap uncertainty reduction, `to-spec` for an agreed behavioral contract, `to-tickets` for dependency-aware vertical slices, and `codebase-design` for lasting module seams.
- **Deliver and recover:** use `implement` as the delivery controller, `tdd` for behavior-first slices, `diagnosing-bugs` for causal debugging, `triage` for work intake, and `improve-codebase-architecture` for targeted structural improvement.
- **Transfer knowledge:** use `handoff` across context boundaries, `teach` for learner-centered explanation, and `writing-great-skills` when creating or revising agent instructions.

Never invoke every route merely because it is available. Escalate from the lightest useful route only when risk, uncertainty, or task size justifies it.

## Alignment gate

Ask one consequential question at a time and include a recommended answer with its tradeoff. Resolve facts by inspecting available sources and reserve questions for user-owned decisions. Do not turn an exploratory interview into implementation until the user confirms sufficient shared understanding.

When documents already exist, interrogate their claims before treating them as requirements. Separate confirmed decisions, contradictions, assumptions, and open questions. Update durable project documentation only when the task authorizes file changes.

## Research and wayfinding gate

For a bounded technical question, prefer primary sources and capture the answer with citations, scope, date sensitivity, and remaining uncertainty. For work too large to understand in one session, create an investigation map: each node must answer one question, declare what it blocks, and leave evidence that another agent can reuse. Do not disguise implementation tickets as research.

## Domain gate

Prefer one canonical term per domain concept. Stress-test the vocabulary with concrete edge cases and compare stated rules with the actual code. Record a glossary only when durable terminology exists. Record an architectural decision only when it is costly to reverse, non-obvious without context, and chosen from real alternatives.

## Planning gate

Define slices that deliver a thin but complete behavior through all required layers. Each slice must fit a bounded work package, have acceptance evidence, and declare dependencies. If one mechanical change necessarily spans the codebase, use an expand–migrate–contract sequence that preserves a working intermediate state.

Before ticketing, produce a specification only when the behavior and boundaries are sufficiently agreed. Include the goal, non-goals, observable requirements, failure behavior, constraints, acceptance evidence, and unresolved decisions. Converting a conversation to a spec is synthesis, not permission to invent missing product choices.

## Design gate

Favor modules that provide substantial behavior through a small interface. Treat the interface as the public test surface and the seam as the place where behavior can vary. Avoid speculative seams; one concrete implementation alone rarely justifies abstraction. For costly design choices, obtain independent alternatives and compare interface size, hidden complexity, locality of change, testability, and migration cost.

When evidence is cheaper than debate, build a disposable prototype that answers exactly one named design question. Keep it isolated from production, define the observation that decides the question, and either discard it or write a fresh production implementation afterward.

For architecture improvement, identify a concrete change-pressure or failure mode first. Rank opportunities by benefit, migration risk, and reversibility. Improve one seam at a time and preserve working intermediate states; do not perform broad aesthetic rewrites.

## Test-first gate

Agree on the critical public seams before writing tests. Test externally observable behavior rather than private structure. Work one vertical slice at a time:

1. write one test that fails for the intended reason;
2. add only enough implementation to pass;
3. run focused type and test checks;
4. continue with the next behavior;
5. run broader verification at integration.

Avoid tests that duplicate the implementation’s calculation, over-mock internals, or lock in incidental structure.

## Diagnosis gate

Do not form a strong root-cause conclusion before obtaining a runnable pass/fail signal for the user’s exact symptom. Tighten that signal until it is reasonably fast, deterministic, and unattended. Then:

1. reproduce and minimize;
2. generate several ranked, falsifiable hypotheses;
3. test one variable at a time with targeted probes;
4. convert the minimal reproduction into regression protection at the correct seam when possible;
5. apply the smallest causal fix;
6. rerun both the original scenario and broader checks;
7. remove temporary instrumentation and artifacts.

If no adequate signal can be built, state what evidence or access is missing instead of guessing.

## Review gate

Use independent review streams when capacity permits:

- **Standards/design:** repository rules, interface quality, unnecessary complexity, duplication, coupling, and maintainability.
- **Specification:** missing or partial requirements, incorrect behavior, and unauthorized scope.

Keep the findings separate through reporting. Classify severity, cite the relevant source or diff location, and resolve critical and major findings before delivery.

## Intake, teaching, and continuity gate

Triage is a state transition, not a vague label. Record why the work matters, its evidence, priority, owner or next actor, blockers, and next action. Do not silently close, publish, or reassign external work without authorization.

For teaching, calibrate to the learner, explain one coherent concept at a time, use a concrete exercise, and check understanding before increasing difficulty. Preserve learning state only when the user wants a multi-session curriculum.

For hand-offs, capture the goal, current state, changed artifacts, commands and evidence, decisions with rationale, unresolved risks, and the single best next action. A hand-off must enable continuation without replaying the entire conversation.

When authoring a skill, optimize for predictable triggering and progressive disclosure. State what the skill does, when it applies, its ordered workflow, safety and authority boundaries, and verification. Keep reusable detail in references instead of inflating the main instruction file.

## Publication boundary

Drafting a spec, plan, or tickets does not authorize publishing issues, modifying a tracker, committing, pushing, or changing external state. Perform those actions only when the user’s request grants that authority and after resolving the exact destination.
