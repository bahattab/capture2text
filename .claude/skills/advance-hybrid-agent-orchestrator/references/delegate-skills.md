# delegate-skills integration

Source: https://github.com/amElnagdy/delegate-skills

delegate-skills supplies 17 implementer skills and one fleet setup utility. Keep the following packages as siblings and read the selected current entrypoint before use:

| Skill | Implementer binary |
| --- | --- |
| `agy-delegate` | `agy` |
| `aider-delegate` | `aider` |
| `claude-delegate` | `claude` |
| `cline-delegate` | `cline` |
| `codex-delegate` | `codex` |
| `commandcode-delegate` | `cmd (cmdc on Windows)` |
| `copilot-delegate` | `copilot` |
| `cursor-delegate` | `cursor-agent` |
| `delegate-setup` | `setup utility; no dispatch` |
| `grok-delegate` | `grok` |
| `kimi-delegate` | `kimi` |
| `omp-delegate` | `omp` |
| `opencode-delegate` | `opencode` |
| `pi-delegate` | `pi` |
| `qoder-delegate` | `qodercli` |
| `vibe-delegate` | `vibe` |
| `warp-delegate` | `oz` |
| `zcode-delegate` | `zcode (desktop bundle supported)` |

## Responsibilities

AMA owns scope, authorized dispatch, integration, and final reporting. Planning with Files owns persistent navigation; its manager owns shared plan files. Unlazy owns acceptance evidence. Truth Mode governs claims. delegate-skills owns CLI-specific dispatch artifacts and the brief → dispatch → wait → review → land loop. These records must agree before completion.

## Portable execution

Resolve packages through the current catalog or sibling library folders. Read each package's PORTABILITY.md. Node and Git are core prerequisites; no relay npm dependencies are needed. PowerShell runs the same quoted Node invocation directly. Use the host's process/session tools and wait for actual process completion. Copy essential AGENTS.md/CLAUDE.md constraints into the brief rather than assuming each implementer loads them. Choose real flags and configured/approved model IDs, retain per-CLI permissions and platform caveats, and independently inspect all output.

If shell access, a backend, or authentication is missing, deliver a bounded brief and review checklist or continue directly when the user's contract allows it. Do not simulate delegation, treat a generated report as passing evidence, or silently switch paid providers. Runtime setup is performed for the selected backend; installing the skill collection does not promise all 17 backends are authenticated.

Fleet lanes are optional and maintained outside the packages. Reinstall never overwrites them. Discovery alone cannot determine model quality, quotas, or cost. Lane writes and usage scans follow delegate-setup's explicit consent rules; existing authorization must be evaluated before asking again. The installation request does not require a fleet map or a live coding dispatch.

Preserve no-commit/no-push requirements for implementers and compare repository baseline, including HEAD. The manager may land verified work only if authorized. Plan status and relay status never replace fresh gate evidence. Prefer exact recorded session IDs over a global 'latest' when resuming. Keep one owner of shared state and avoid recursive orchestration.
