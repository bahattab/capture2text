# Portable REA setup

Display name: 0 - REA. Canonical ID: 0-rea. Trigger: REA, rea, /rea.
Legacy alias: reverse-engineer-anything.

Any agent can read SKILL.md and its relative references. Agents without shell or
local MCP can interpret supplied Evidence but cannot run REA; report that limit.

The verified compatible runtime for this installation is rea-agents 6.7.0.
It supports Node ^22.19.0, ^24.11.0 or >=26.0.0. Runtime 6.8.0 requires
Node ^22.23.4, ^24.22.1 or >=26.12.1; do not use @latest on an older runtime.
Repository-main instructions may describe newer tools. Discover actual CLI help
and MCP schemas before using a capability.

For shell use: `npx --yes rea-agents@6.7.0 --help`.
For MCP use stdio command `npx` and arguments
`["-y", "rea-agents@6.7.0", "mcp"]`. On Windows use command `cmd.exe`, arguments
`["/d", "/c", "npx", "-y", "rea-agents@6.7.0", "mcp"]`.
For another supported client run `npx --yes rea-agents@6.7.0 setup --help`, then
use its client ID with `setup --client CLIENT --dry-run --json`. Review the exact
configuration paths, backups and skill replacement before applying authorized
setup with `--yes`. Configure only the requested client. Restart or reconnect,
then verify actual tools/list; configuration alone is not a live connection.

Static JavaScript inspection needs no disassembler. Native decompilation needs
a caller-supplied provider; Android and other specialized workflows have their
own prerequisites. Do not install every provider as a general setup requirement.

Setup manages its own reverse-engineer-anything copy. When refreshing this
portable distribution preserve the display name, trigger, compatibility note
and relative references, and refresh each installation's index.
