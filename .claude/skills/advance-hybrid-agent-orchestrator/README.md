# AMA — Advance Hybrid Agent Orchestrator

## Version 1.12.0 — Caveman response style (CM)

Use `AMA + CM` or `CM + AMA` to run AMA with concise chat responses. For a compound workflow, use a leading invocation such as `AMA + ECC + CM`. Commands, error strings, citations, numbers, units, conditions, and uncertainty stay intact. AMA continues governing scope, permissions, Truth Mode, and verification. Send `stop caveman` or `normal mode` to return to the usual style while AMA continues.

Install the AMA skill offline with `python scripts/setup.py --dest /path/to/agent/skills`. Add `--cm` to install the standalone `caveman` skill and activate it with `CM` alone. Use `--dry-run` to preview and `--force` for a backed-up update. Both skills require no API keys, hooks, or running service. Keep the installed folder structure intact and refresh the host’s skills catalog or open a fresh session. On a host without skill discovery, open AMA’s `SKILL.md` and the optional companion’s `SKILL.md` directly. AMA includes the CM rules for use when the companion is unavailable.

Source: [Caveman by Julius Brussee](https://github.com/JuliusBrussee/caveman/tree/95227c7c981aa64e97c2398cb3d704e2612fe4b7/skills/caveman), distributed with Apache 2.0 licensing and upstream notices. This release packages the writing skill.

## Version 1.11.0 — Blood programming integration (BL)

Use `AMA + BL` or `AMA + Blood` (also `BL + AMA` or `Blood + AMA`) for Blood programming. AMA automatically routes actual Blood work without changing other languages; bare explicit `BL` or `Blood` remains the standalone skill. `AMA + ECC + BL` and `AMA + 17C + Blood` compose existing workflows without duplicate managers. Follow the [Blood integration](references/blood-integration.md) for runtime preflight, tested baseline v0.0.26, test/check/lint/build gates and missing-runtime fallback. Blood is pre-alpha; no production crypto/TLS or speed claims are implied.

The core AMA upgrade contains the routing reference and works offline. To also copy a complete trusted local Blood skill, use `python scripts/setup.py --dest /path/to/agent/skills --blood-source /path/to/blood --dry-run`, then remove `--dry-run`. Use `--force` only for backed-up replacement. The installer does not install or download the compiler, Clang, or packages. Resolve the version-matched skill from the official Blood distribution separately. Existing non-Blood workflows are unaffected.

## Version 1.10.0 — ADHD ideation

Use `AMA + ADHD: Explore options for a public API that will evolve over time` or `ADHD + AMA`. ADHD widens the option pool across different frames, groups ideas by mechanism, screens traps, and develops the most promising options. AMA verifies factual premises and keeps ownership of the final decision.

Install or update from the repository root with `python scripts/setup.py --dest /path/to/agent/skills`. Use `--dry-run` to preview and `--force` for a backed-up update. Refresh the host’s skill catalog or open a new session. On a host without skill discovery, open the AMA `SKILL.md` and follow its ADHD reference directly. The core route requires no provider account, Node installation or separate skill. It uses parallel isolated agents when authorized and a single-agent procedure otherwise.

The optional upstream runtime is published as `adhd-agent@0.1.4` and requires Node.js 18+ and a configured provider. Its setup and usage are in the [upstream README](https://github.com/UditAkhourii/adhd/blob/2323530f91cf9e2a490ba6c77bf6c34fbdb402dc/README.md). AMA's offline installer validates and copies the bundled workflow and license.

## Version 1.8.1 — 17 Council (17C)

`AMA + 17C` and `17C + AMA` combine one AMA delivery workflow with 17C's seventeen-role council. The domain expert and engineer present the problem and a proposal, critics test it, and the group revises it. The Maestro signs off only after the decisive objections are resolved or the blocked scope has been excluded. AMA owns permitted execution, test evidence and delivery. The combined command does not start duplicate councils or imply independent delegation.

| Invocation | Result |
| --- | --- |
| `AMA + 17C راجع مقترح البحث واختبر منهجيته` | A short adversarial deliberation and a checked recommendation |
| `AMA + 17C مداولة فقط: قارن التصميمين` | Deliberation without the final decision or external changes |
| `17C + AMA القرار فقط: نفّذ التعديل المأذون وتحقّق منه` | Verified execution and decision, or the precise blocking evidence |
| `17C` | Standalone skill, if installed separately |

The bundled [17C protocol](references/17-council-integration.md) needs no new credentials, drivers, or network connection. Keep the `references/` directory with AMA, or provide these Markdown files to an agent without a loader. Installing AMA alone enables the combined command. From the repository root, add `--17c` to install the standalone companion too.

```sh
python scripts/verify.py
python scripts/setup.py --dest /path/to/agent/skills --17c --dry-run
python scripts/setup.py --dest /path/to/agent/skills --17c
```

Add `--force` to replace an existing installation with a backup outside the skill directory. If a newer standalone 17C is already installed, omit `--17c`. To migrate a verified older `aha` install to `17-council`, run with `--17c --force`. Setup backs up the old folder outside skill discovery. The former switch `--aha` remains accepted by the installer. Use the skill directory your host actually scans, then refresh its skill list or reopen the relevant session if its listing is stale. On Windows, use the same installer with e.g. `py -3 scripts/setup.py --dest "X:\path\to\skills" --17c --dry-run`. A loader-independent host can load `SKILL.md` and its linked references directly. Real delegation and external actions depend on host capability and user authorization.

## Model Selector — MS skill

AMA v1.4.0 bundles **0 - Model Selector v1.0.0**, exact ID `0-model-selector`, conversational trigger **MS skill**, legacy alias `adaptive-model-routing`. It combines intent-based routing, fast/balanced/deep task selection, and evaluated AI product model selection. Read its [complete README](../0-model-selector/README.md), [SKILL.md](../0-model-selector/SKILL.md), and [setup guide](../0-model-selector/SETUP.md).

AMA loads the selector before a materially distinct authorized model assignment. AMA retains scope, plan, Truth Mode, permissions, integration and acceptance; the selector provides a constrained recommendation and validation/fallback policy. It does not start agents or switch models by instructions alone. The portable core works in any Markdown-capable agent without provider setup. Actual switching, paid evaluation and automatic trigger discovery depend on host support and existing authorization.

Install alongside AMA with `python scripts/setup.py --dest /absolute/path/to/agent/skills --model-selector` (add `--force` for a backed-up update). Or install the selector independently from its own package root with `python scripts/setup.py --dest /absolute/path/to/agent/skills`; the standalone installer refreshes the target skills index. Keep references and optional host metadata with the skill. Existing installs and the shared Windows Drive folder are documented in its setup guide.

This release also retains the Drive library's existing AMA v1.3.0 SAW code/SAW general companion routing; it does not replace their triggers. Model selection and staged workflows remain separate responsibilities.

AMA is a portable AI-agent skill for carrying research, product, and software work from a clear request to a verified deliverable. It combines one accountable manager, task-sized planning, evidence checks, optional specialist delegation, and explicit completion criteria.

The skill is maintained in [bahattab/AMA](https://github.com/bahattab/AMA). Its exact machine-readable name is **`advance-hybrid-agent-orchestrator`**. **`AMA`** is the short conversational trigger.

## Contents

- [Quick start](#quick-start)
- [Installation](#installation)
- [Host compatibility](#host-compatibility)
- [How a task proceeds](#how-a-task-proceeds)
- [Task Observer](#task-observer-to-skill)
- [Truth Mode](#truth-mode)
- [Planning and resumption](#planning-completion-and-resumption)
- [Roles and delegation](#agent-roles-and-delegation)
- [Companion skills](#companion-skills-and-optional-tools)
- [Moonlight collection](#moonlight-agent-skills-companion-collection)
- [Usage examples](#usage-examples)
- [Reference guide](#reference-guide)
- [Updates and versioning](#updates-and-versioning)
- [Troubleshooting](#troubleshooting)

## Quick start

1. Install the complete `skills/advance-hybrid-agent-orchestrator` folder in your agent's supported skill directory.
2. Start a new session or refresh the host's skill catalog if needed.
3. Give the agent a concrete task, relevant files, constraints, and a definition of success.
4. Invoke AMA:

```text
AMA: Implement the approved feature in this repository. Preserve existing
behavior, run the relevant checks, and deliver the changes with evidence
and any remaining limitations.
```

For hosts that support named skill invocation:

```text
Use $advance-hybrid-agent-orchestrator to complete this task.
```

Plain-language triggers include `AMA`, `advance multi agents`, and `Advance Agents`, including case variations. Trigger matching and `$skill` syntax depend on the host. If a host does not recognize the trigger, explicitly load the installed `SKILL.md` and its relevant references.

## Task Observer (TO skill)

AMA v1.2.0 adds Task Observer startup and observation capture to the manager workflow. At the beginning of an AMA session the manager resolves the complete installed TO companion, runs its startup protocol unless the host already did so, and reuses the existing shared workspace. Delegates report findings to the manager; they do not create logs or restart the observer. AMA keeps ownership of the task, plan and acceptance gates. TO keeps ownership of the observation and skill-review process.

The integration supports native skill loaders and direct Markdown reads by any file-capable agent. Bash/Unix utilities are needed for TO scripts; on Windows select Git for Windows Bash explicitly. Python 3 runs this repository's setup and verification tools. There is no model, API key, daemon or scheduled review to configure for the instruction package. Without TO, AMA discloses that limitation and uses its existing learning loop; it does not claim TO ran.

Use the existing host pin or the data record at `AMA_TASK_OBSERVER_CONFIG` / `~/.config/ama/task-observer.json` to resolve the shared workspace. Keep it outside skills discovery and temporary checkouts. Core startup and manual operation are portable; automatic activation depends on the host's instruction or hook system and must be verified separately in a new session with an ordinary task that does not name TO.

### Portable setup file

Download the release archive, retain the repository layout, and run from its extracted root:

```sh
python scripts/setup.py --dest /absolute/path/to/agent/skills --dry-run
python scripts/setup.py --dest /absolute/path/to/agent/skills
```

For an update, add `--force`; existing installations move to a timestamped `ama-install-backups` directory outside skill discovery. Repeat `--dest` for multiple agents. The complete AMA folder is copied, not just SKILL.md. Existing catalog files and unrelated skills are preserved.

If you already have a complete trusted TO download, install it alongside AMA and record an existing initialized workspace:

```sh
python scripts/setup.py --dest /absolute/path/to/agent/skills --observer-source /absolute/path/to/task-observer --workspace /absolute/path/to/shared-workspace --dry-run
python scripts/setup.py --dest /absolute/path/to/agent/skills --observer-source /absolute/path/to/task-observer --workspace /absolute/path/to/shared-workspace
```

PowerShell uses the same Python arguments with quoted Windows paths. `--config` selects an alternate JSON record location. The setup is offline, requires an already downloaded companion, validates before copying, and never changes AGENTS.md, CLAUDE.md, hooks, credentials or scheduled jobs. It does not create or migrate observation logs. Read TO's workspace setup instructions if no initialized shared workspace exists. TO remains separately licensed CC BY 4.0; its source is not bundled in the AMA release.

Read [the full integration contract](references/task-observer.md) for startup, duplicate prevention, child reporting, missing-capability behavior and the delivery pre-flight. Verification covers source structure, installer behavior, bundle links and file integrity; it is not universal behavioral certification across agent platforms.

## What AMA does

AMA helps an agent:

- Establish the objective, deliverables, audience, scope, constraints, evidence requirements, and acceptance criteria.
- Choose the smallest workflow that fits the task's complexity and risk.
- Decompose substantial work into bounded packages with owners, inputs, dependencies, outputs, and review requirements.
- Use parallel work only when packages are independent and delegation is permitted.
- Persist the information needed to resume longer work without reconstructing the whole conversation.
- Distinguish facts, inferences, assumptions, recommendations, predictions, and unknowns.
- Verify implementation, research, and integration results before declaring completion.
- Deliver useful artifacts, verification evidence, important decisions, and unresolved limitations.

AMA is an instruction package. It does not include an AI model, agent runtime, browser, CLI fleet, scheduler, graph engine, or security sandbox. It uses the capabilities available in the host. Installing AMA does not automatically install its companion skills or authenticate external services.

## When to use it

| Task | How AMA scales |
| --- | --- |
| Small fix or short analysis | One owner and direct verification; minimal ceremony |
| Feature with several related tasks | Bounded work packages, targeted specialists when authorized, and review |
| Cross-domain project or substantial repository change | Phased planning, dependency management, integration, and independent review |
| High-risk or difficult-to-reverse decision | Explicit evidence, risks, acceptance gates, and proportionate independent proposals |
| Scientific or academic research | The stricter Truth Mode research profile activates automatically |
| Long or interrupted work | Persistent task state, resumable delivery units, and completion accounting |

For planning-only work, say so explicitly. Otherwise, the skill directs the agent to continue through execution and verification within the authorized scope.

## Installation

### Download a release

Open [Releases](https://github.com/bahattab/AMA/releases), select a version, and download its source archive. Extract the complete folder:

```text
skills/advance-hybrid-agent-orchestrator/
```

Copy that folder into the skill directory supported by your host. Keep `SKILL.md`, `agents/`, and `references/` together. Do not copy only the entrypoint; the references contain substantial parts of the workflow.

This repository is private. You must sign in with an account that has access to download, clone, or inspect it.

### Clone the repository

Using an authenticated GitHub CLI:

```sh
gh repo clone bahattab/AMA
```

Alternatively, use your configured Git authentication:

```sh
git clone https://github.com/bahattab/AMA.git
```

Examples of personal skill locations used by Codex are `~/.agents/skills/` and `~/.codex/skills/`. Other hosts use their own discovery locations. Follow your host's current instructions and avoid creating duplicate registrations unless the host needs them.

On Windows, one manual copy example is:

```powershell
# Run from the cloned repository. Pick the skill root your host uses.
$amaSource = Join-Path (Get-Location) 'skills\advance-hybrid-agent-orchestrator'
$amaTarget = Join-Path $env:USERPROFILE '.agents\skills\advance-hybrid-agent-orchestrator'

# Create the parent directory for a fresh installation.
New-Item -ItemType Directory -Path (Split-Path $amaTarget -Parent) -Force | Out-Null
if (Test-Path -LiteralPath $amaTarget) {
    throw 'AMA is already installed. Back it up and replace the complete package as described below.'
}
Copy-Item -LiteralPath $amaSource -Destination $amaTarget -Recurse
```

For an update, back up the existing installed folder, review the new release, then replace the complete package. Keep customizations in the backup for deliberate reapplication. Preserve unrelated skills and host configuration; overlaying only SKILL.md can leave stale references behind.

### Hosts without a skill loader

An API agent or other file-capable assistant can read `SKILL.md`, load only the references relevant to the task, and apply the contracts directly. For a host without filesystem access, provide the entrypoint and needed reference text in its supported instruction/context mechanism. Disclose any missing execution, persistence, browsing, or delegation capability.

No account or API key is required to read and apply AMA itself. External capabilities can require their own software, accounts, permissions, or credentials.

## Host compatibility

| Host capability | How to use AMA | What to verify |
| --- | --- | --- |
| Agent Skills loader | Install the complete package and invoke its exact name or AMA trigger | The host discovers the installed folder and reads its current entrypoint |
| File-capable Codex, Claude Code, or another coding agent | Use the host's supported skill root; map tool names to available tools | File access, shell/runtime, browsing and delegation actually available in this session |
| API agent with file tools | Load SKILL.md and the relevant reference files into the task context | Your harness supplies the tools, persistent state and permissions the workflow needs |
| Agent without a filesystem or loader | Provide the entrypoint and required reference text directly | Disclose that file persistence and unavailable execution cannot be supplied by AMA |

Companion names are routing instructions, not guaranteed tool availability. A host can use the manual workflow when supported; native Hermes middleware, Linux system services and CLI delegation still need their own runtime. Do not claim a companion is active merely because its files are installed.

## How a task proceeds

1. **Establish the contract.** Identify the expected outcome, scope, constraints, inputs, and evidence that will prove completion.
2. **Assess scale and risk.** Select only the planning, roles, and records that add value.
3. **Build the work graph.** Define bounded packages and their dependencies. The manager owns integration and delivery.
4. **Execute.** Use direct, sequential, parallel, or independent-proposal workflows as appropriate and permitted.
5. **Inspect actual results.** Review source material, artifacts, tool results, code changes, and acceptance evidence.
6. **Repair or replan.** Address demonstrated failures, update task state, and respect bounded retry and stop conditions.
7. **Deliver.** Present the artifact, relevant verification, key decisions, and remaining assumptions or limitations.

For substantial software work, the adaptive lifecycle is Discovery → Planning → Architecture → Implementation → Verification → Release/hand-off. For research and content work, architecture becomes framework/design and implementation becomes analysis or production. Small tasks use only the useful stages.

## Truth Mode

Truth Mode is active for every AMA invocation and applies to managers, specialists, reviewers, judges, and synthesis.

It requires agents to avoid invented facts, citations, quotations, tool outputs, tests, completed actions, or consensus. Material claims should match their sources, calculations should be checked when feasible, conflicts should remain visible, and confidence should follow evidence quality.

The scientific/academic profile adds checks for source identity, publication status, study methods, numbers, units, citation fidelity, causal claims, limitations, and missing information. It distinguishes peer-reviewed papers, preprints, reports, datasets, and other evidence. It does not convert unavailable information into a plausible answer.

See [Truth Mode](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/truth-mode.md).

## Planning, completion, and resumption

For multi-step work, AMA integrates **Planning with Files** using one selected task directory and three records:

- `task_plan.md`: phases, decisions, and navigation.
- `findings.md`: research and discovered facts.
- `progress.md`: actions, errors, and verification results.

The manager owns the shared plan. Workers use assigned task identities and separate work records. Plan status is not proof that acceptance tests passed.

For substantial work, **Unlazy** owns the acceptance ledger, normally `GATES.md`. Required gates must be freshly verified before completion. Inherited check commands are treated as untrusted code and follow Unlazy's approval requirements before execution.

For longer software delivery, AMA uses **milestone → slice → task** units. A milestone has a user-visible outcome; a slice is independently reviewable; a task has bounded inputs, changes, and checks. Persisted state records what is planned, active, blocked, verified, and complete.

Hooks, automatic context injection, persistent goals, and scheduling are host-specific integrations. AMA can use manual file operations when those integrations are unavailable; it must not claim they are active without verification.

## Agent roles and delegation

The **manager** owns scope, dependencies, decisions, integration, and delivery. Other roles are selected as needed: analyst/product, architect, developer/specialist, QA/reviewer, judge, synthesizer, and prompt/context/harness/loop engineers.

Delegation is optional and requires an authorized host/task contract. A request such as “do not delegate” takes precedence. If only one agent is available, it performs the disciplines sequentially and reports that limitation honestly.

For independent work, use disjoint paths or worktrees and explicit ownership. A specialist's success report is an artifact to review; the manager still inspects the output and independently verifies decisive claims and checks.

### CLI implementers

The `delegate-skills` integration uses `delegate-setup` and selected `*-delegate` skills. The chosen CLI must be installed, authenticated, and checked for the current host. Direct dispatch does not require a fleet map. Fleet creation follows the setup skill's proposed-map and approval contract.

Briefs should include scope, owned paths, project instructions, source constraints, acceptance checks, and the required report. Implementers do not commit or push under this integration. The manager reviews the full diff, relay results, and artifacts before integration.

### Independent proposals and councils

For decisions where the benefit justifies the cost, AMA can request 3–5 independent proposals, conduct anonymized peer review, and use a separate judge or chair. The final result preserves disagreement and minority insights.

Default criteria are accuracy 25%, requirement alignment 20%, evidence quality 15%, feasibility 15%, risk/safety 10%, scalability 5%, maintainability 5%, and cost/efficiency 5%. Criteria can change for the task, with material changes disclosed. Routine lookups do not need a council.

## Four-engineering fusion

| Discipline | Responsibility |
| --- | --- |
| Prompt engineering | Instructions, contracts, schemas, examples, guardrails, and prompt tests |
| Context engineering | Source authority, retrieval, provenance, freshness, privacy, and context budgets |
| Harness engineering | Tools, permissions, runtime, state, observability, retries, and reproducibility |
| Loop engineering | Decomposition, evaluators, retry ceilings, repair paths, and stop conditions |

Use only the disciplines that address material risk. For sufficiently complex work, the corresponding records are a Prompt Registry, Context Manifest, Harness Specification, and Loop/Evaluation Plan. Integration starts with a thin vertical slice and requires component and end-to-end evidence.

## Companion skills and optional tools

The repository contains **integration guidance**, not these third-party packages or their executables. Install only the companions needed by the task, using their official instructions. Tool installation is separate from capability validation.

| Companion/tool | Purpose | Setup and limits |
| --- | --- | --- |
| [Task Observer](https://github.com/rebelytics/one-skill-to-rule-them-all) | Shared observation capture and skill-review workflow | Complete companion; Bash for scripts; one pinned workspace |
| [Planning with Files](https://github.com/OthmanAdi/planning-with-files) | Persistent task navigation | Core workflow needs file access; hooks are optional |
| `unlazy` | Acceptance gates and completion accounting | Load its installed entrypoint and approval rules for inherited commands |
| [delegate-skills](https://github.com/amElnagdy/delegate-skills) | Delegation to coding CLIs | Node, Git, selected implementer, authentication, and optional approved fleet |
| [RTK](https://github.com/rtk-ai/rtk) | Concise developer command output | Verify `rtk --version` and `rtk gain`; use native output or `rtk proxy` for decisive evidence |
| [Mantis](https://github.com/google/mantis) | Security-stage contracts and review | Dynamic reproduction needs verified isolation; the reference Windows runtime requires WSL2 |
| [Agent-Reach](https://github.com/Panniantong/Agent-Reach) | Internet retrieval and backend routing | Run `agent-reach doctor --json`; logins, extensions, and platform dependencies vary |
| [Caveman](https://github.com/JuliusBrussee/caveman) | Optional terse response style | Activate explicitly; preserve technical meaning and evidence |
| `evidence-preserving-editor` | Final prose editing without claim drift | Use the installed skill when available, otherwise AMA's documented fallback |
| [Moonlight agent-skills](https://github.com/moonlight-lupin/agent-skills) | Research, creative, document and operations workflows | 38 separately installed entrypoints; preserve collection layout and check per-skill runtime needs |
| [Graphify](https://github.com/Graphify-Labs/graphify) | Optional architecture and relationship context | Use when it materially helps; validate inferred links against source |

RTK summaries cannot close an evidence gate by themselves. Mantis static-only work cannot claim dynamic reproduction or verified patch security. Agent-Reach health output is a snapshot and does not prove that every requested platform query succeeds. Caveman does not weaken factual, authorization, or methodological requirements.

## Moonlight agent-skills companion collection

The [Moonlight collection](https://github.com/moonlight-lupin/agent-skills) supplies 38 separately installed skill entrypoints. AMA routes to the relevant skill while retaining its own scope, Truth Mode, shared-plan ownership and acceptance checks. It does not invoke the entire collection at once.

Install the complete collection in a sibling `moonlight-agent-skills` directory. Preserve category folders and the full plugin structure, particularly Lumen's shared configuration. Read the selected SKILL.md plus the collection's PORTABILITY.md and SETUP-AUDIT.md. If another installed package has the same name, select the Moonlight source explicitly.

| Area | Entry points | Examples | Runtime boundary |
| --- | ---: | --- | --- |
| Research | 11 | deep-research, fact-checker, source-tracker, notebooklm-mode, library-rag | Live research needs search/fetch; embeddings and enrichment need provider keys |
| Creative | 3 | image-studio, clips-studio, pexels-stock-photos | fal.ai/Pexels accounts and keys; paid calls and uploads follow the selected workflow's approval contract |
| Productivity and documents | 10 | fill-template, pdf2epub, receipt-compiler, marp-deck, decision-log | Python document libraries, Tesseract for OCR, Node/Marp/Chrome for slide rendering; optional export tools vary |
| Agent operations | 7 | skill-maintainer, log-analyzer, operator-brain | Generic helpers can use mapped tools; Hermes telemetry and onboarding require Hermes or the documented target host |
| MLOps | 1 | model-compare | Provider/model setup; generated Python requires genuine isolation before untrusted tool execution |
| DevOps, skill review and scraping | 3 | disk-cleanup, skill-quality-review, website-scraping | Linux cleanup requires a real Linux target; browser scraping backends are optional |
| Plugin-associated skills | 3 | skill-retrieval, wiki, curator | Retrieval middleware requires Hermes; Lumen file workflows are portable when configuration and data sources are explicit |

See the [complete routing and setup reference](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/moonlight-agent-skills.md) for all exact names. The collection and its MIT license are separate from this AMA repository.

Installation does not activate middleware, read histories, ingest a private corpus, choose a wiki, create schedules, modify services, move user files or spend API credits. Those are task-time operations with their own scope and prerequisites. For another machine, recreate dependencies from the collection's requirements-portable.txt; do not copy a machine-specific virtual environment or credentials into the skill package.

## Usage examples

### Implement a feature

```text
AMA: Add CSV export to the existing reports screen. Inspect the project
instructions first. Preserve current filters and permissions. Define
acceptance criteria, implement the smallest complete change, run relevant
checks, and report what passed. Do not deploy or push.
```

### Fix a bug without delegation

```text
AMA: Diagnose the duplicate checkout request. Work as one agent; do not
delegate. Reproduce it if practical, identify the root cause, make a
surgical fix, and verify the behavior with a meaningful regression check.
```

### Research a topic

```text
AMA: Compare the supplied papers on this topic. Use the strict scientific
Truth Mode profile. Verify citations and numerical claims, distinguish
peer-reviewed findings from preprints, preserve disagreements, and produce
a source-linked comparison with explicit evidence gaps.
```

### Plan without implementing

```text
AMA: Produce an implementation plan only. Inspect the repository, identify
constraints and dependencies, and propose independently demoable slices
with acceptance criteria. Do not change application code.
```

### Resume work

```text
AMA: Resume from the selected planning directory. Read the existing plan,
findings, progress, and acceptance ledger. Verify current repository state,
then continue the next incomplete slice without repeating completed work.
```

### Request a decision review

```text
AMA: Compare three architecture options using independent proposals if
delegation is available and permitted. Fix the evaluation criteria before
review, preserve tradeoffs and disagreement, and recommend an option with
evidence. Do not implement it yet.
```

### Use a Moonlight research workflow

```text
AMA: Use the Moonlight deep-research skill to investigate <topic>. Start
with the supplied sources, verify material claims, preserve conflicting
evidence, and produce a cited report with explicit gaps and limitations.
```

### Generate documents from a template

```text
AMA: Use the Moonlight fill-template skill with this Word template and
spreadsheet. Validate the field mapping, preserve formatting, flag missing
data, and follow the skill's review gate before generating all documents.
Keep processing local and deliver the files for review.
```

### Analyze a supplied log

```text
AMA: Use the Moonlight log-analyzer skill on this log file only. Identify
error clusters and likely causes, distinguish evidence from hypotheses,
and propose the next diagnostic checks. Do not read session histories or
change services.
```

## Expected final delivery

A completed AMA task normally includes:

1. The deliverable or a link to its files.
2. Important decisions and the reasons needed to assess them.
3. Checks performed and actual results.
4. Assumptions, limitations, unresolved risks, and external blockers.
5. Sources for research-based claims.
6. Any required next action.

The skill does not require exposing private reasoning or agent dialogue. A truthful partial/blocked result is preferable to a fabricated completion claim.

## Reference guide

All links below point to the packaged reference documents:

| File | What it covers |
| --- | --- |
| [SKILL.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/SKILL.md) | Authoritative entrypoint and complete routing instructions |
| [truth-mode.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/truth-mode.md) | Evidence integrity and scientific/academic profile |
| [planning-with-files.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/planning-with-files.md) | Task-state ownership and persistent planning integration |
| [control-records.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/control-records.md) | Task, decision, risk, assumption, traceability, and review records |
| [adaptive-lifecycle.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/adaptive-lifecycle.md) | Phases, artifacts, and delivery gates |
| [council-protocol.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/council-protocol.md) | Independent proposals, anti-bias review, and synthesis |
| [disciplined-execution.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/disciplined-execution.md) | Surgical implementation and verification |
| [goal-agent-loop.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/goal-agent-loop.md) | Goal contracts and completion audits |
| [task-observer.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/task-observer.md) | TO startup, shared storage, controller capture and review boundaries |
| [learning-loop.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/learning-loop.md) | Verified lessons and destination-aware capture |
| [gsd-pi-delivery.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/gsd-pi-delivery.md) | Milestone/slice/task delivery and recovery |
| [composable-engineering.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/composable-engineering.md) | Risk-based selection of engineering practices |
| [four-engineering-fusion.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/four-engineering-fusion.md) | Prompt, context, harness, and loop interfaces |
| [graph-context.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/graph-context.md) | Optional graph context and relationship validation |
| [natural-writing-edit.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/natural-writing-edit.md) | Evidence-preserving editing and fallback |
| [delegate-skills.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/delegate-skills.md) | Coding-CLI dispatch and independent acceptance |
| [rtk.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/rtk.md) | Command-output compression with raw evidence |
| [mantis.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/mantis.md) | Security review boundaries and integration |
| [agent-reach.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/agent-reach.md) | Retrieval routing, source quality, and capability limits |
| [moonlight-agent-skills.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/moonlight-agent-skills.md) | All 38 Moonlight skills, portable setup and task boundaries |
| [source-attribution.md](https://github.com/bahattab/AMA/blob/main/skills/advance-hybrid-agent-orchestrator/references/source-attribution.md) | Adapted concepts and third-party source boundaries |

## Repository layout

```text
README.md                         Usage guide
VERSION                           Published package version
MANIFEST.json                     Version and package SHA-256 hashes
scripts/setup.py                  Portable offline installer
scripts/verify.py                 Release-file integrity checks
tests/test_setup.py               Installer behavior tests
skills/
  advance-hybrid-agent-orchestrator/
    SKILL.md                      Skill entrypoint
    README.md                     This guide, included in the package
    README.txt                    Earlier package notes
    agents/openai.yaml            Host-facing metadata
    references/                   Detailed workflows and integration contracts
```

Historical ZIP archives are excluded from the published skill package. Downloadable GitHub release archives contain the versioned repository.

## Updates and versioning

Check [VERSION](https://github.com/bahattab/AMA/blob/main/VERSION) for the current package version and [Releases](https://github.com/bahattab/AMA/releases) for published versions. `MANIFEST.json` records SHA-256 hashes of packaged files. A changed package receives an incremented semantic version, a Git tag, and a GitHub release. Unchanged package hashes do not create a new version.

The maintainer has an hourly local Codex automation that checks the canonical shared skill and publishes authorized changes. This is not an instant filesystem watcher or a GitHub-hosted synchronization service. It depends on the local app, source mount, GitHub connection, and required execution/browser capabilities being available. Installing this repository does not install that automation for another user.

For reproducible use, install a specific release. Updating the clone alone does not update a separately copied installation; refresh the complete installed folder after reviewing changes and backing up customizations.

## Troubleshooting

| Symptom | Action |
| --- | --- |
| `AMA` is not recognized | Refresh the host catalog or start a new session; load the exact skill name or installed SKILL.md directly |
| A reference cannot be loaded | Restore the complete package and preserve its folder structure |
| A companion skill is missing | Install only the needed companion or use the documented fallback and disclose it |
| The host cannot run multiple agents | Execute relevant disciplines sequentially; do not claim independent agents ran |
| The host lacks browsing or execution | Use accessible evidence and hand off unavailable operations; do not simulate results |
| Planning state conflicts | Select the task-owned directory and preserve its identity and existing records |
| A specialist reports success but checks fail | Keep the package unaccepted, inspect the evidence, and repair or report the blocker |
| A check needs approval or credentials | Follow the applicable contract; do not broaden access or expose secrets |
| A Moonlight skill name overlaps another package | Select the Moonlight source path explicitly and read its current entrypoint |
| A plugin skill loads but no runtime hook appears | Check the actual target runtime and explicit enable/restart steps; installation alone does not activate middleware |
| GitHub download returns 404 | Confirm sign-in and access to this private repository |

## Permissions, attribution, and licensing

The user's instructions and host policies remain authoritative. AMA does not grant permission to commit, push, deploy, publish, create monitoring jobs, read session histories, import cookies, change credentials, or modify production systems. Those actions require the applicable task authorization.

Workflow ideas and integrations are attributed in `references/source-attribution.md` and the integration references. Third-party names identify their respective projects; endorsement is not implied. Their executables and source trees are not bundled here, and their licenses apply to their own packages.

This repository currently does not declare a repository-wide license. Do not infer that another project's license grants redistribution rights to AMA itself.


## الإصدار 1.1.0: Storm للبحث والتحرير الطبيعي

يضيف هذا الإصدار منهجية Storm إلى البحث والتحليل الجوهري داخل AMA، ثم مرور التحرير الطبيعي مع حفظ المعنى والأدلة. يفحص الوكيل الموضوع من خمس زوايا: الممارسة الواقعية، جودة الأدلة، الثغرات، الحوافز، والسوابق التاريخية؛ ثم يقدم بحثًا متدفقًا يجمع النتائج في حجة واحدة، دون تقارير منفصلة للأدوار أو قوالب ثابتة.

يحافظ التحرير على الأسماء والأرقام والوحدات والاقتباسات والمراجع والنفي والشروط ودرجة اليقين. ينوّع الإيقاع والتركيب، ويقلل المفردات والروابط المتكلفة المحددة في العقد، وينظف آثار النسخ والمحارف العرضية في النثر القابل للتحرير. تبقى المصطلحات التقنية والاقتباسات والبنية الضرورية محمية. لا يقدم ضمانًا لتجاوز الكواشف أو إثبات هوية الكاتب.

مثال:

```text
AMA: طبّق منهجية Storm على السؤال البحثي المرفق، ثم حرّر الناتج بأسلوب
طبيعي واضح. حافظ على الأدلة والأرقام والاقتباسات وقدّم البحث في نص متدفق.
```

المحفزات المباشرة للمهارة المرافقة هي `5 Agents storm` و`5 Agents` و`storm` و`منهجية Storm` عند استخدامها كطلب تحليل. تعمل الزوايا داخل وكيل واحد افتراضيًا؛ التفويض الفعلي يحتاج طلبًا صريحًا ودعمًا من المضيف.

### المهارات المضمنة في هذا الإصدار

| المجلد | الوظيفة |
| --- | --- |
| `skills/advance-hybrid-agent-orchestrator` | AMA مع توجيه Storm والتحرير الطبيعي وبدائل محمولة مكتفية ذاتيًا |
| `skills/5-agents-storm` | منهجية الزوايا الخمس مع عقد البحث والتحرير بالعربية |
| `skills/evidence-preserving-editor` | التحرير الطبيعي ومراجعة حفظ المعنى والأدلة |

يمكن تثبيت المجلدات الثلاثة في دليل المهارات الذي يقرأه وكيلك. تُضمّن حزمتا Storm والمحرر هنا، أما بقية تكاملات AMA فتظل اختيارية وخاضعة لتوفرها وإذن المهمة. عند غياب محمّل المهارات، اقرأ `SKILL.md` والمراجع ذات الصلة مباشرةً. لا تحتاج هذه المنهجيات إلى مفاتيح أو حزم أو كواشف خارجية.

راجع [عقد Storm للبحث](references/storm-research.md) و[ملف التحرير الطبيعي](references/natural-voice-profile-ar.md). تُحفظ البنية المطلوبة صراحةً والعناوين والقوائم الضرورية في النص القائم، حتى عندما يكون النثر المتدفق هو الافتراضي للبحث الجديد.

حُدد نطاق التحقق بفحص بنية المهارات، وحل روابط المراجع، ومطابقة ملفات الحزم. هذا لا يمثل اختبارًا على جميع منصات الوكلاء أو ضمانًا لجودة الاستدلال.

## الإصدار 1.2.0: تكامل TO skill

يشغّل مدير AMA مهارة TO عند بدء العمل إذا لم يشغّلها المضيف بالفعل، ويستخدم مساحة الملاحظات المشتركة والمبادئ المعتمدة. يرسل الوكلاء الفرعيون ملاحظاتهم إلى المدير دون إنشاء سجلات مستقلة. تبقى إدارة المهمة والتحقق لدى AMA، وتبقى مراجعة تحسينات المهارات والتغييرات الدائمة خاضعة للإذن. يتضمن المستودع مُثبّت Python محمولًا مع المعاينة والنسخ الاحتياطي وفحوص سلامة الملفات. حُفظت إضافات Four Brains and Minds والبحث العلمي الموجودة في نسخة المصدر الأحدث.

AMA + HCO compresses captured tool outputs locally. See references/headroom.md for requirements, fallback and evidence checks.
