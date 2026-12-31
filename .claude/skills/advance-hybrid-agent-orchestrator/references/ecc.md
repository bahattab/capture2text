# ECC software engineering practices

Use these practices for software tasks routed by AMA. The selected workflows were reviewed against [ECC 2.2.3](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53) at commit `4adeee6732a12d1540f49a4d50a38ce8c97f9a53`. These portable instructions are an AMA adaptation.

| Need | ECC workflow | Apply in AMA |
| --- | --- | --- |
| Find existing capabilities before coding | [search-first](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53/skills/search-first/SKILL.md) | Inspect the current entry points and repository utilities. Evaluate reuse, adaptation, and implementation against the actual requirements. |
| Improve implementation consistency | [coding-standards](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53/skills/coding-standards/SKILL.md) | Follow the project conventions. Use the JavaScript and TypeScript guidance where relevant. Review input validation, error handling, naming, and reuse. |
| Capture a concrete regression | [tdd-workflow](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53/skills/tdd-workflow/SKILL.md) | Use the repository test runner when a regression test is requested, required, or needed to expose a specific failure. Show the failing case, the fix, and the passing result. |
| Verify before delivery | [verification-loop](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53/skills/verification-loop/SKILL.md) | Run applicable build, lint, type, and test checks through documented commands. Inspect the diff and distinguish checked outcomes from checks that could not run. |

Reuse the host's existing tools. A file-capable host can read this page directly. If a corresponding ECC skill is available, read its instructions as additional guidance. AMA retains the task contract and verifies acceptance. Any broader ECC installation, hooks, MCP services, or deployment follow the host and the user's authorization.

Source attribution: ECC by Affaan Mustafa, [MIT license](https://github.com/affaan-m/ECC/tree/4adeee6732a12d1540f49a4d50a38ce8c97f9a53/LICENSE). The routes above summarize selected workflows and use local repository commands where applicable.
