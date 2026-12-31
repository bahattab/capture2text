# 0 - LeanREA installation

Source: https://github.com/aicodeking/leanrea
Revision: 09ba4aa0217f82cd880f855a60b877f59f39b22b
License: MIT. Upstream entrypoint preserved verbatim in UPSTREAM_SKILL.md.
Adaptations: display name, LREA trigger, valid machine identifier, cross-agent loading, Windows guidance, fresh extraction directories and host instruction precedence.

Required setup: read SKILL.md; no external dependencies for the instruction contract. Target-specific analysis tools remain optional and are checked when the target is known. No benchmark, debugger attachment, package-manager installation or live reverse-engineering task is part of this installation.

Usage: `LREA inspect <target> and show the evidence`.
Native loaders may require a new turn or session to rediscover files. Agents without a loader can read this file directly. Availability on every possible agent host is not runtime-tested.
