# Four-Engineering Fusion

Use this protocol to combine Prompt, Context, Harness, and Loop Engineering under the Advance Hybrid Agent Orchestrator.

## Routing

Activate a discipline only when its risk exists:

| Risk | Owner | Required artifact |
| --- | --- | --- |
| ambiguous behavior, unsafe instructions, unstable output | Prompt Engineer | Prompt Registry |
| weak evidence, stale sources, overload, memory or privacy failure | Context Engineer | Context Manifest |
| tool, permission, runtime, state, recovery, or observability failure | Harness Engineer | Harness Specification |
| unproductive iteration, weak evaluation, retry or stopping failure | Loop Engineer | Loop/Evaluation Plan |

Use all four for complex agentic systems and end-to-end AI pipelines. For smaller tasks, combine compatible roles without dropping their acceptance checks.

## Role contracts

### Prompt Engineer

Define required and prohibited behavior, stable and task-specific instructions, untrusted-input boundaries, input/output schemas, examples, counterexamples, and representative tests.

Return prompt ID, purpose, inputs, output schema, version, expected behavior, test cases, and known failure modes.

### Context Engineer

Define source inventory and authority, retrieval and deduplication, context budgets, memory policy, provenance, freshness, sensitivity, citation method, compression, and downstream consumers.

Return source, owner, authority, scope, retrieval rule, freshness rule, sensitivity, budget, citation method, and consumers.

### Harness Engineer

Define agent topology, tool bindings, permissions, approvals, state, checkpoints, storage, logs, metrics, timeouts, retries, idempotency, security boundaries, rollback, and reproducibility.

Return component, responsibility, interface, tool, permission, state, timeout, retry rule, telemetry, failure mode, and recovery action.

### Loop Engineer

Define task decomposition, action-observation-evaluation-revision cycles, deterministic and model-based evaluators, thresholds, retry ceilings, failure classes, repair owners, regression tests, stop conditions, and human escalation.

Return stage, action, observation, evaluator, threshold, retry budget, repair owner, regression test, stop condition, and escalation trigger.

### Lead Integrator

Own the goal contract, Project Charter, work graph, interfaces, authoritative state, decision log, merge order, test matrix, risk register, final artifact, and user communication.

Verify actual artifacts and tests. Reject unsupported success claims, scope violations, and incompatible handoffs.

## Integration sequence

1. Frame the mission, constraints, permissions, evidence, and definition of done.
2. Define work-package inputs, outputs, schemas, error states, owners, dependencies, tests, and merge points.
3. Establish the Context contract and authoritative sources.
4. Align Prompt contracts with the Context packets and downstream schemas.
5. Bind the contracts to executable Harness tools, permissions, state, and recovery.
6. Apply Loop evaluators, budgets, repair routes, and stop conditions.
7. Run a thin end-to-end slice.
8. Repair failed owners and rerun targeted plus end-to-end regression tests.
9. Scale only after the slice passes.

Allow evidence and runtime findings to revise upstream contracts. Record consequential interface changes and downstream impact; never merge conflicts silently.

## Quality gates

- **F0 Scope:** objective, owners, inputs, outputs, exclusions, and acceptance criteria are explicit.
- **F1 Context:** sources are authoritative, relevant, fresh enough, traceable, safe, and within budget.
- **F2 Prompt:** instructions are unambiguous, injection-aware, schema-valid, and representative tests pass.
- **F3 Harness:** permissions, tools, runtime, state, logs, retries, idempotency, rollback, and recovery are verified.
- **F4 Loop:** observations, evaluators, thresholds, retry ceilings, stop rules, and escalation work.
- **F5 Integration:** interfaces align and end-to-end plus adversarial tests pass.
- **F6 Delivery:** requested artifacts exist, are usable, and satisfy the goal contract.

Do not mark a design-only review as empirical execution. Label gates as passed, failed, blocked, or conditional and attach evidence.

## Minimum adversarial portfolio

Test the happy path plus:

- missing or ambiguous input;
- conflicting or stale context;
- untrusted or instruction-like source content;
- unavailable tool or permission denial;
- malformed specialist output;
- timeout, partial completion, and duplicate execution;
- exhausted retry budget;
- stop and escalation behavior;
- end-to-end regression.

Prefer deterministic validation. When judgment is necessary, predeclare a rubric and threshold. Do not let a producing agent serve as the sole evaluator for a high-impact deliverable.

## Stop conditions

Stop when mandatory criteria pass, no critical risk or interface conflict remains, artifacts are reproducible, and further iteration has negligible expected value.

Pause for missing authority, credentials, consequential user choice, or unsafe ambiguity. Default to at most three repair cycles for the same failed gate before changing strategy or escalating.
