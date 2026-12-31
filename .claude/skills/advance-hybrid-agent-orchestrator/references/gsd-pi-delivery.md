# GSD Pi-Inspired Delivery

Use this reference for long-running or multi-session software work. It independently adapts workflow concepts from GSD Pi; it does not install, invoke, or emulate the external runtime.

## Select the operating mode

| Condition | Mode |
| --- | --- |
| Small, isolated, low-risk change | Quick bounded task |
| Review is needed between units | Step mode |
| Goal and checks are clear, state is safe, and stop controls exist | Bounded autonomous mode |
| Requirements or architecture remain materially uncertain | Discovery or discussion before execution |

Autonomy is earned by clarity and verification, not by task size alone.

## Define the hierarchy

### Milestone contract

Record the outcome, stakeholders, success criteria, exclusions, constraints, budget or resource ceiling, and completion evidence.

### Slice contract

Each slice must deliver a thin, reviewable capability. Declare:

- behavior and acceptance evidence;
- dependencies and blocking edges;
- affected interfaces and data;
- risks and rollback or recovery approach;
- required review or user gate.

### Task contract

Each task must identify its inputs, intended artifacts, key wiring between artifacts, permitted write scope, and verification commands. Parallelize only tasks whose dependencies and read/write surfaces do not conflict.

## Maintain resumable state

Keep a compact authoritative ledger containing:

- current milestone, slice, task, and status;
- confirmed requirements and decisions;
- completed artifacts and verification evidence;
- blockers, failures, retry count, and recovery action;
- remaining units and the next executable action.

Treat generated summaries as projections of actual state, not a competing source of truth. Reconcile discrepancies before dispatch. Do not write a durable project ledger unless the user authorized changes to the project.

## Verify before advancing

Use the strongest feasible rung:

1. structural checks: expected files, types, schemas, and static analysis;
2. command checks: build, lint, unit, integration, and policy commands;
3. behavioral checks: observable acceptance scenarios at public seams;
4. integration checks: key links, imports, events, data flows, and cross-component behavior;
5. independent or human review when judgment cannot be mechanized.

A task is not complete because code exists. Require real artifacts rather than stubs, observable truths rather than implementation claims, and verified wiring rather than isolated files. Pre-existing failures must be distinguished from regressions introduced by the task.

## Reassess and recover

After every slice:

1. compare evidence with milestone success criteria;
2. update estimates, dependencies, and risks;
3. reorder or refine remaining slices when evidence justifies it;
4. obtain approval for material goal, scope, cost, or risk changes;
5. continue only when the next unit is ready.

Cap verification and repair retries. Detect repeated no-progress patterns, change strategy, or pause with a precise blocker. Preserve durable evidence before timeout or interruption so execution can resume safely.

## Isolate concurrent work

Use worktrees, branches, sandboxes, or equivalent isolated boundaries when concurrent code changes could collide. Resolve ownership at file or interface level before dispatch. Integrate sequentially, rerun checks after integration, and keep the base checkout reviewable.

Isolation does not grant Git authority. Creating commits, pushing, merging, cleaning, or deleting worktrees remains subject to the user's request and repository rules.

## Interoperate with GSD Pi only when available

If the user explicitly requests actual GSD Pi operation and the `gsd` runtime is installed:

1. inspect its current version and official documentation;
2. inspect repository status and existing `.gsd/` state;
3. ask before initialization or migration when it would create or modify project state;
4. use its native commands and artifacts rather than maintaining a second ledger;
5. report actual status and verification output without implying orchestration that did not run.

If it is absent, continue with this platform-neutral workflow. Do not install it implicitly.
