# Activation — 0 - Task Observer - One Skill to Rule Them All

Trigger phrase: **TO skill** (also "Task Observer", "One Skill to Rule Them All").
Skill folder / frontmatter name: `0-task-observer-one-skill-to-rule-them-all`.

Installing is not enough (upstream README): paste the block below into the
agent's always-loaded instruction file — `CLAUDE.md` (Claude Code),
`AGENTS.md` (Codex, Cursor, Copilot, OpenCode and other AGENTS.md readers),
`GEMINI.md` (Gemini CLI) — and replace `[ABSOLUTE PATH]` with ONE stable,
user-scope folder shared by all agents, e.g. `C:\Users\<you>\.claude`
on Windows or `~/.claude` on Linux/macOS. Do NOT point it inside a skills
folder or a synced Google Drive folder (upstream SKILL.md: a synced folder
makes every writer trusted). Bash is required; on Windows use Git for
Windows bash explicitly (references/environments.md, "Windows hosts").

Canonical source of this block: references/environments.md, "The activation block".

```text
When the user says "TO skill", invoke the 0-task-observer-one-skill-to-rule-them-all skill.
(task-observer activation block — template of v3.9.0)
Before the first tool call of any session — and before writing or
proposing a plan, not merely before executing one — invoke the
0-task-observer-one-skill-to-rule-them-all skill AND execute its Session Start Protocol (storage
check and workspace creation, the starter-set reconciliation when due,
frontmatter scan, review trigger). Loading the skill and running
the protocol are separate steps; a session that loads the file and stops
has activated nothing. Any turn that will involve a tool call counts; do
not classify the session as "too simple" from its opening message.
Copy the protocol's seven `- [ ]` items into your first reply and tick
each as it runs; an item you cannot tick is the step you report.
A step you did not run is reported before the answer, in one line — never
after it, where it reads as a suggestion. If the skill does not resolve on
this turn, say which probe told you so (the skill listing, or the skill
directory on disk), re-check the listing on every later turn that makes a
tool call, and run the protocol the first time it resolves — a "not
installed" verdict holds for one turn. Listed on disk but refused by the
Skill tool ("Unknown skill"): read its SKILL.md directly and run the
protocol; the lookup call rides with that read, never with the refused call.

Select skills on the DECISION the request is about, not on the artefact it
arrived as. Name what the user is deciding, then match the installed skill
descriptions against that — a request handed over as a file to review
still needs the skill whose description names its subject.

After completing each task, list the observation records written this
session in the same turn and report a one-line summary from that listing
(ids and titles, or "none logged" followed by one line per user correction
and per incident in the task, each with why it is not an observation —
one-off, already captured in <skill>; a "none" with no such line is a
claim nobody checked) — never from memory of writing them. This is the activation backstop: it forces a look at the log,
so a session that silently skipped the protocol is discovered at the
first task boundary instead of never.

Loading a skill is not complete until you have queried the observation
log for OPEN observations naming it and read their bodies:
  find "[ABSOLUTE PATH]/skill-observations/observation-log" -maxdepth 1 \
    -name '*.md' -exec grep -l -E "^(skill|target_file):.*<skill-name>" {} +
(<skill-name> is the bare name: drop a plugin: prefix, up to the last
colon. A qualified pattern misses every entry filed under the bare name
and reports a clean zero; the bare one matches both spellings. For an
agent definition or instructions file it is the file name, which the
target_file: field carries by any path.)
(Use find, not a bare *.md glob: under zsh an unmatched glob aborts the
whole block, and on an empty log it is unmatched in every session.)
Apply their insights to the current work — meaning: let them change what
you do in THIS task, with the user's consent at the point of use: when one
actually changes what you are about to do, surface it once per session,
at a natural break (never mid-task), in one line with accept / opt-out —
follow it in this task or not — and append the answer to the entry's
`use_evidence:` (SKILL.md, How to Log). An opt-out keeps the entry open;
an unattended run appends `used` without asking; an entry with no
evidence line 30 days after its `date:` is offered with that note.
Editing the skill file, or writing the rule into any
other file a later session reads, is acting on the observation and waits
for the review. See "Log, don't act" in SKILL.md: the test is whether the
action leaves a durable change outside the observation log. Run this at every skill load, however many skills load
in one session. The session-start scan does not cover it: that is a
frontmatter sweep over every observation at session start, this is a
body-level lookup for one skill at the moment its rules are applied.

The converse holds too: the grep, and any checkpoint line recording the
load, run only in the same batch as the Skill invocation, and take the
skill name from a load that has actually happened — never from a list of
skills you built to load. A checkpoint line written without the load is a
false record. Before writing to any file a skill reads at run time (a
state file), load that skill: a state file that describes itself is not a
substitute for the skill that owns it.

Where scripts run, the lookup and its checkpoint line are one command:
  bash "<skill directory>/scripts/skill-load.sh" "[ABSOLUTE PATH]" <skill-name>
The Skill invocation and that call are ONE batch — emit them together,
one call per skill loaded, never the call in a later batch. A skill whose
frontmatter sets `disable-model-invocation: true` cannot be loaded by the
Skill tool: emit neither call for it. A Skill call that is refused or
errors gets, in the next call, the same command with
`--correct "<refusal text>"` appended, which records `NOT loaded` under
the false `loaded` line and prints nothing. On a first
run the log does not exist yet (step 1 creates it): the call says so and
exits 0 with no checkpoint line; re-run it once per skill loaded in that
batch after the Workspace creation command.

The task-observer workspace for this project is:
  [ABSOLUTE PATH]
It does not exist until the first session creates it: a failed probe whose
parent resolves and is writable is a first run — run Workspace creation,
then re-run the lookup above once per skill loaded in that batch (on the
first batch it finds no log and writes no checkpoint line; that is expected).
Every path the skill uses derives from that root and nothing else:
  [ABSOLUTE PATH]/skill-observations/observation-log/   (the log)
  [ABSOLUTE PATH]/skill-observations/cross-cutting-principles.md
  [ABSOLUTE PATH]/skill-updates/                        (staging root)
  [ABSOLUTE PATH]/skill-updates/PENDING.md              (staging manifest)
Never resolve any of them from the current working
directory — a cwd inside an ephemeral checkout (a git worktree, a temporary
clone) is torn down and takes the log with it. Never place the workspace
inside a skills-discovery directory or any path linked into one. If this
environment mints a separate project identity per checkout, or more than
one agent works this project, the pinned path above is the single shared
location; do not derive one per session, tool or project.

The user's repositories live under:
  [PROJECTS ROOT]
[UPSTREAM CHECK: the line "the review may check upstream versions" lets the
review's Step 2 fetch a foreign-maintained skill's upstream version — the
one network use a review starts; delete this line to keep reviews local]
(the root the sibling check sweeps before declaring a skill absent;
observation-families.md, "Skill families and the sibling check").

A subagent dispatched by a session that already runs this protocol does
not run it again and does not write to the log. The controller observes,
because only it sees the whole task and its review; a subagent that
notices something worth logging says so in its final report, and the
controller writes it, running the id snippet per write. A start-up rule
in a project file reaches every agent whose working folder is inside the
project — a subagent, or a session started there. When this session starts
another session (not a subagent), pass it a working folder inside the
project, or the workspace root, so the block is in context from its first
turn; a folder named only in the brief does not load it.
Before briefing a delegate under an agent definition or instructions
file, run the lookup for that file's name with `--query-only` (no load
rides with it, so no `loaded` line); its open entries shape the brief.
A controller that dispatches a specialist outside its own harness puts
one line in the task context — `task-observer: the controller observes;
report observations in your handoff` — because the specialist cannot see
its caller.

A run of this block that cannot write here or get an approval answered —
a child run with no protocol-running caller, a job with a narrow tool
allowlist, a scheduled task in default permission mode — skips the write
steps, never stalls on them, and ends its final message with a
`## Task-observer notes` section (environments.md, "Sessions whose
output channel is owned by a caller"). Such runs write their output to:
  [RUN OUTPUT PATHS, one per line, or "none"]

An observation file comes into being only through
  bash "<skill directory>/scripts/new-observation.sh" <slug> "[ABSOLUTE PATH]"
which prints the path to write into. Never by copying another file's
header or counting a listing — including on the turn after a
compaction, when the skill body is out of context.
```
