# Portable Task Observer

Display name: 0 - Task Observer - One Skill to Rule Them All
Trigger: TO skill

Requires Bash with standard Unix utilities. Python 3 is used for bundle validation and legacy migration. No API key is required for normal operation. On Windows use Git for Windows Bash explicitly, since System32/bash.exe may resolve to WSL. Read SKILL.md and preserve references/ and scripts/. Map tool names to equivalent agent capabilities; use the documented handoff mode when storage is unavailable.

The same bundle is usable by any agent that can read Markdown skills; automatic discovery depends on that agent's supported paths. Optional Claude-specific hook plugins are archived separately and not enabled. Persistent activation instructions were not changed during this installation.

Local changes: requested display name, portable discovery slug, and TO skill trigger. Upstream methodology and CC-BY-4.0 attribution are retained.
