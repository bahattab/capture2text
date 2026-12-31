# Task Observer integration

Load triggers: starting an AMA session; resuming after compaction; diagnosing observation storage or activation; preparing a delegate handoff; delivering a task with observations.

## Ownership and activation

AMA owns the task contract, plan, authorization, source fidelity, acceptance gates and final delivery. Task Observer (TO) owns observation capture, its single shared log, startup scan and the review/staging procedure for skill improvements. This integration covers that boundary and portable setup; it does not replace TO's complete protocol, install host hooks, schedule reviews or authorize publishing.

At AMA startup, resolve the installed skill whose frontmatter name is `0-task-observer-one-skill-to-rule-them-all` or upstream `task-observer`; `TO skill` is the conversational alias. Use the host catalog first, then its configured skill directories. Read that skill's SKILL.md directly when no native loader exists. Preserve the complete references/ and scripts/ bundle. Do not fetch third-party instructions automatically.

If the host already activated TO in this session and its startup protocol ran, reuse that instance and workspace. Do not create a second log or repeat startup merely because AMA loaded. Otherwise, load TO and run its Session Start Protocol before planning or executing the AMA task. After compaction follow TO's resume protocol. A file read alone is not successful activation.

## Resolve one durable workspace

Use the root pinned in the host instructions or an existing TO installation. A portable installer record can be read from the `AMA_TASK_OBSERVER_CONFIG` path, or `~/.config/ama/task-observer.json`; it contains data only: observer directory and workspace root. Existing host pins take precedence. Conflicting roots must be reconciled explicitly rather than silently creating another log. Never derive the workspace from the current checkout or place it in a skill-discovery directory.

The live principles file is `skill-observations/cross-cutting-principles.md` under that root. Read its active principles before creating or revising skill files. Dates, local roots, observations and review records stay in that workspace, not in the portable AMA source.

TO's scripts require Bash and the Unix utilities they use. On Windows, use a verified Git for Windows Bash executable, for example `C:/Program Files/Git/bin/bash.exe`; do not assume the `bash` command resolves there. Python 3 supports the portable AMA installer and TO's validator/migration tools. Read the owning references before log creation, migration, status changes or review. Run the shipped scan and per-skill lookup instead of inventing reduced substitutes.

## Capture, delegates and review

The AMA manager is the only observer when its delegates belong to the same workflow. Delegate briefs carry: `task-observer: the controller observes; report observations in your handoff`. They receive relevant open findings but do not restart TO, allocate observation IDs or write the shared log. A delegate returns target skill/file, issue, suggested improvement, general principle and durable evidence. The manager checks restatements and siblings before writing through TO's prescribed helper.

During execution, preserve reusable corrections, recurring friction and verified methods according to TO's signals and checkpoint rules. AMA's learning loop may cluster and evaluate those signals, but TO's observation entry remains the sole carrier of a proposed skill change until authorized review or an explicit user request. Do not duplicate it into global instructions, memory or a competing learning log. Keep project decisions in the project plan; keep acceptance evidence in the existing gate ledger. Logging a finding does not pass an acceptance gate or finish a task.

An overdue review is handled by TO's review trigger; it must not interrupt the user's task or start autonomous maintenance without authorization. Skill changes follow the full TO review/staging procedure and the current user scope. Never claim that enabling observations gives permission to commit, push, publish, schedule or modify unrelated skills.

## Missing capabilities

If TO is absent or incomplete, report which lookup or missing file establishes that limitation and continue AMA's task with its existing learning loop. Do not simulate a TO scan or claim observations were persisted. Install the complete companion only when requested. A storage-less agent uses TO's handoff mode if it can read that protocol; a delegated worker uses report-back mode. A handoff is not a persisted log entry. Missing shell access must not become a fabricated successful script run.

Any agent with Markdown/file access can use the method. Native loader names, hooks, multi-agent APIs and shell syntax are host-specific examples. Separate manual invocation, automatic activation and full end-to-end execution when reporting verification.

## Delivery pre-flight

Before delivery, re-read this contract and TO's applicable rules. Verify the actual workspace, startup/lookup results, observation files created this session and any limitations. Summarize from the files, not recollection. Confirm no duplicate log, child observation writer, recursive AMA call or unrequested permanent rule was introduced. Reconcile the result with Truth Mode and AMA's acceptance ledger.

## Source and rights

Task Observer is maintained by Eoghan Henn and contributors at https://github.com/rebelytics/one-skill-to-rule-them-all under CC BY 4.0. This independently written integration does not vendor its source. An optional installer copy preserves the complete upstream bundle, attribution and license. AMA's existing repository-wide rights status is unchanged; TO's license does not license unrelated AMA files.
