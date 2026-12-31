# Graph Context

Use Graphify only when a relationship graph materially improves repository or corpus understanding.

## Good candidates

- architecture mapping across many files
- dependency and call-path tracing
- locating highly connected concepts
- discovering subsystem communities
- connecting code, documentation, schemas, and design rationale
- repeated questions over a stable large corpus

## Avoid it when

- the answer is available through a narrow file or symbol search
- the repository is small
- setup cost exceeds expected benefit
- the user prohibits installing or running external tools

## If Graphify is already available

1. Confirm the target path.
2. Build or refresh the graph using current official commands.
3. Review its report and graph data.
4. Use explain, query, or path operations for the exact question.
5. Mark graph relations as extracted or inferred.
6. Verify consequential inferred relations against source files.
7. Record graph freshness and scope.

Expected outputs may include `graph.html`, `GRAPH_REPORT.md`, and `graph.json`; verify actual output rather than assuming it.

## If unavailable

Continue with repository-native inspection. Do not install Graphify unless installation is within the user's authorization and environment policy. Do not fabricate graph results.
