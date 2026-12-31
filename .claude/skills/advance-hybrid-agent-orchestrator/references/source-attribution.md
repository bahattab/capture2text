# Source Attribution and Boundaries

This skill independently adapts high-level workflow concepts from the following open-source projects. It does not bundle their executables, source trees, branding, or agent packages.

## Karpathy-inspired guidelines

- Project: `multica-ai/andrej-karpathy-skills`
- Source: https://github.com/multica-ai/andrej-karpathy-skills
- Concepts adapted: think before coding, simplicity first, surgical changes, and goal-driven execution.
- Repository states MIT licensing in its README. Verify the current repository state before redistributing source material.
- Andrej Karpathy is the inspiration cited by that project; this skill is not authored or endorsed by him.

## Graphify

- Project: `Graphify-Labs/graphify`
- Source: https://github.com/Graphify-Labs/graphify
- Concepts adapted: local-first code graphing, extracted-versus-inferred relationships, graph query/path/explain workflows, and cross-file architecture context.
- Repository exposes Apache-2.0 and MIT license files. Actual package use remains governed by its current licenses and documentation.
- Graphify is optional external software and is not installed or embedded by this skill.

## BMad Method

- Project: `bmad-code-org/BMAD-METHOD`
- Source: https://github.com/bmad-code-org/BMAD-METHOD
- Concepts adapted: scale-adaptive planning, structured analysis-to-delivery lifecycle, specialist roles, and multi-persona decision sessions.
- Repository identifies its license as MIT. Actual framework use remains governed by its current license, documentation, and trademark policy.
- BMad Method names and marks belong to their respective project owners; no endorsement is implied.

## LLM Council

- Project: `karpathy/llm-council`
- Source: https://github.com/karpathy/llm-council
- Concepts adapted: independent first opinions, anonymized peer ranking, and chairman synthesis.
- No explicit license file was visible during the July 2026 review. This skill therefore adapts only the general workflow and does not copy or redistribute project source.

## Claude Skills LLM Council

- Project: `aiwithremy/claude-skills-llm-council`
- Source: https://github.com/aiwithremy/claude-skills-llm-council
- Concepts adapted: five-advisor decision review, peer critique, pressure testing, and a final verdict.
- No explicit license file was visible during the July 2026 review. This skill does not copy or redistribute its `SKILL.md`.

## Agent loop documentation

- Source: https://code.claude.com/docs/en/agent-sdk/agent-loop
- Concepts adapted: evaluate, call tools, process results, repeat, control permissions and limits, and return a result.
- These are platform documentation concepts; this skill does not bundle the Claude Agent SDK.

## Learning Loop

- Project: `melodykoh/learning-loop-skill`
- Source: https://github.com/melodykoh/learning-loop-skill
- Concepts adapted: mid-work signal capture, end-of-work consolidation, quality gates, adversarial review, and destination-aware routing.
- Repository identifies its license as MIT. This skill provides an independent, platform-neutral adaptation.

## Goal execution

- Official documentation: https://code.claude.com/docs/en/goal
- Related project: https://github.com/jthack/claude-goal
- Concepts adapted: measurable completion conditions, independent evaluation, continuation across turns, pause/clear controls, completion audits, and runaway limits.
- `jthack/claude-goal` identifies its license as MIT. This skill does not install hooks, persistent state, or the project package.

## Matt Pocock engineering skills

- Project: `mattpocock/skills`
- Source: https://github.com/mattpocock/skills
- Referenced routes: `ask-matt`, `grill-with-docs`, `to-spec`, `to-tickets`, `implement`, `tdd`, `wayfinder`, `prototype`, `research`, `improve-codebase-architecture`, `diagnosing-bugs`, `triage`, `grill-me`, `handoff`, `teach`, `writing-great-skills`, `codebase-design`, `domain-modeling`, and `grilling`.
- Concepts adapted: smallest-sufficient workflow routing; decision-by-decision and document-grounded alignment; primary-source research; investigation maps; shared domain language; disposable prototypes; behavioral specifications; vertical tracer-bullet planning with dependency edges; deep interfaces and test seams; red-green implementation; reproducible diagnosis; work triage; targeted architecture improvement; separate standards/spec review; learner-calibrated teaching; predictable skill authoring; and concise hand-offs.
- The repository identifies its license as MIT. This skill independently paraphrases selected workflow principles and does not bundle the external skill package, setup scripts, tracker configuration, or branding.

## GSD Pi

- Project: `open-gsd/gsd-pi`
- Source: https://github.com/open-gsd/gsd-pi
- Concepts adapted: milestone–slice–task decomposition, controlled step and bounded autonomous modes, resumable project state, work isolation, mechanical verification before advancement, adaptive replanning, observable progress, and bounded recovery.
- The repository identifies its license as MIT. This skill independently paraphrases workflow principles and does not install or bundle the CLI, source tree, `.gsd/` state, extensions, UI, or branding.

## AI-Text-Humanizer-Protocol

- Project: `Pythonation/AI-Text-Humanizer-Protocol`
- Source: https://github.com/Pythonation/AI-Text-Humanizer-Protocol
- Concepts adapted: voice calibration from an authorized sample, removal of filler and inflated language, concrete attribution, controlled rhythm, preservation of meaning, and a final editorial audit.
- The repository’s `LICENSE` file states MIT, while its README badge says “Copyrighted.” This skill relies on the license file but independently paraphrases only general editorial principles and does not copy or bundle the system prompt.
- This adaptation excludes instructions to expose private reasoning, fabricate personality, insert deliberate imperfections, or evade AI-detection and authorship controls.


## Moonlight domain skill collection

https://github.com/moonlight-lupin/agent-skills — installed separately under its MIT license, preserving complete packages and pinned provenance. AMA adds routing/authorization/portability guidance; no endorsement implied.

## Task Observer

- Project: Eoghan Henn and contributors, `rebelytics/one-skill-to-rule-them-all`.
- Source: https://github.com/rebelytics/one-skill-to-rule-them-all
- Companion license: CC BY 4.0. AMA provides an independently written integration contract, not a vendored TO source tree. An optional user-requested setup copy retains the companion license and attribution.
- Scope: session startup, one shared observation workspace, controller-only capture, delegate reporting and authorized review/staging. Installing the integration does not install global hooks, schedule maintenance or broaden permissions.

## Caveman response style

The optional standalone CM companion adapts [Julius Brussee’s Caveman skill](https://github.com/JuliusBrussee/caveman/blob/95227c7c981aa64e97c2398cb3d704e2612fe4b7/skills/caveman/SKILL.md). The distribution includes the upstream Apache 2.0 license and notices. AMA adds an explicit composition route and a Markdown fallback. The companion package contains the writing skill and its setup metadata.

## Blood programming language

- Project: anomalyco/blood; tested baseline v0.0.26. Official source: https://github.com/anomalyco/blood/tree/v0.0.26 and official skill: https://github.com/anomalyco/blood/blob/v0.0.26/skills/blood/SKILL.md. MIT license: https://github.com/anomalyco/blood/blob/v0.0.26/LICENSE.
- AMA bundles its own routing/reference only; the independent Blood skill and compiler are not redistributed by this repository. The offline installer can copy a user-supplied trusted skill bundle. No affiliation, endorsement or performance claim is implied.
