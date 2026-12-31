# Scale-Adaptive Lifecycle

Select artifacts according to project scale and risk.

| Phase | Core questions | Possible artifacts | Exit gate |
| --- | --- | --- | --- |
| Discovery | What problem, for whom, and why now? | brief, stakeholder map, evidence log | problem and success are explicit |
| Planning | What is in scope and how is value delivered? | requirements, backlog, acceptance matrix, roadmap | priorities and dependencies are agreed |
| Architecture | How will the solution work and remain safe? | context map, ADRs, interfaces, data and threat models | material tradeoffs are resolved |
| Implementation | What bounded increments can be built independently? | stories, tasks, code, analyses, drafts | increments meet local acceptance tests |
| Verification | Does the integrated result meet the contract? | test results, traceability, review log | critical and major defects are closed |
| Release | What is delivered and how is it used or operated? | final artifact, hand-off, runbook, limitations | owner can accept and use the result |

## Scale rules

- Quick: combine discovery, planning, and execution; retain explicit acceptance.
- Standard: separate planning from implementation and add independent review.
- Complex: use all phases with parallel workstreams and architecture decisions.
- Enterprise/high-risk: add formal approvals, risk and traceability registers, release readiness, and rollback or contingency planning.

## Party or mixture review

Use independent personas or agents for strategic alternatives, architecture choices, and contentious requirements. Do not use party-style debate for routine implementation details.
