# Model Selector (MS skill)

Resolve exact ID `0-model-selector`, display name **0 - Model Selector**, legacy alias `adaptive-model-routing`. Read its installed SKILL.md and SETUP.md; keep the complete references together. Repository source is `skills/0-model-selector` in [bahattab/AMA](https://github.com/bahattab/AMA).

Run task routing after scope/requirements are known and before any already-authorized model assignment. Pass task ID, actual work, inputs, failure impact, required capabilities/context, explicit model choices, role pins, provider/data restrictions, budget/deadline and acceptance criteria. Receive model/tier, concise reason, recommendation/configuration/dispatch mode, validation step, eligible fallback policy and unresolved constraints. Reuse decisions until relevant inputs change.

AMA owns scope, plan, Truth Mode, permissions, dispatch, integration and acceptance. The selector owns only the routing recommendation/policy. It never starts another manager, changes model by text alone, authorizes delegation, bypasses role pins, or repeats completed side-effecting tool calls. Operational fallback and quality escalation have distinct triggers and bounded attempts. A provider fallback must retain the task's capability, data and quality requirements.

For AI product choices, use the selector's product evaluation workflow, label provisional choices, and do not invent measurements. The instruction core needs no account, key, download, service or paid call. Optional Python setup is for copying files/catalog refresh, not model serving. Any Markdown-capable agent can follow the contract; actual switching requires supported host tools.

If the selector is missing, keep a suitable current/configured model and apply this minimal fallback: bounded routine checks may use an eligible fast model; typical code/review uses balanced; difficult systemic reasoning may require deep. Filter modalities/context first, preserve constraints and protected assignments, validate the result, and disclose limitations. Do not pretend the missing skill or an unavailable dispatch tool ran. Do not call AMA recursively.
