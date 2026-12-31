---
name: headroom-compress-outputs
description: "HCO. Compress large tool outputs, logs, JSON, search results, or LLM context with Headroom. Use when the user types HCO or asks to reduce LLM input tokens while retaining important details."
license: Apache-2.0
metadata:
  display_name: "0 - Headroom - Compress outputs"
  trigger: HCO
  version: "1.0.0"
  author: Headroom Labs and contributors
  source: https://github.com/headroomlabs-ai/headroom
  upstream_commit: 5bb695a68a4775f595914b26ad1a0971eb2939d6
---

# 0 - Headroom - Compress outputs

A prompt starting with `HCO` invokes this skill. Apply it to the supplied content or the requested command's output. If no input is identifiable, ask what to compress.

## Running HCO locally

Install the base runtime once with `uv tool install --python 3.13 headroom-ai`. No provider key is required for file compression. Use the Python interpreter in the uv tool's isolated runtime:

```powershell
$headroomPython = Join-Path (uv tool dir) 'headroom-ai/Scripts/python.exe'
& $headroomPython '<skill-folder>/scripts/compress_output.py' '<input-file>'
```

On macOS or Linux, use `"$(uv tool dir)/headroom-ai/bin/python" "<skill-folder>/scripts/compress_output.py" "<input-file>"`. Any Python environment with `headroom-ai` installed can run the same script.

For a shell command, save its output to a UTF-8 temporary file and pass that file to the helper. Capture stderr as well when errors matter. The helper writes the compressed text to stdout and Headroom's token counts (which may be estimated) to stderr. Inspect the result for identifiers, errors, and exact values needed for the task. Use the original file when exact reproduction is required. Use the application integration below for ongoing compression in an app.

## Application integration


### When this applies

The user asks to reduce LLM token cost, trim or compress tool outputs or tool
results, prune or summarize chat history, fit a prompt into a context window, or
stop large logs or JSON from blowing up the prompt. Prefer this over writing a
custom head/tail trimmer: it keeps error lines, stack traces, first and last
items and statistical outliers, it is reversible (originals are cached locally),
and the base package needs no torch and no model download.

### Python (in-process, no network)

```bash
pip install headroom-ai          # add to requirements.txt / pyproject
```

```python
from headroom import compress

result = compress(messages, model=MODEL_NAME)  # OpenAI or Anthropic message dicts
# call the provider with result.messages instead of messages
# log result.tokens_before, result.tokens_after, result.tokens_saved
```

Compression applies to `tool` (and assistant) messages. User messages are left
alone by default, so keep retrieved documents, logs and search results in tool
messages; if the app puts that data in user messages, pass
`compress_user_messages=True` and keep the actual instructions short.

Verify without a provider key:

```bash
HEADROOM_OFFLINE=1 python -c "from headroom import compress; log='\n'.join(f'INFO step {i} ok' for i in range(3000))+'\nFATAL disk full'; r=compress([{'role':'user','content':'What failed?'},{'role':'assistant','content':None,'tool_calls':[{'id':'c1','type':'function','function':{'name':'logs','arguments':'{}'}}]},{'role':'tool','tool_call_id':'c1','content':log}], model='gpt-4o'); print(r.tokens_before, '->', r.tokens_after, 'FATAL kept:', 'FATAL' in str(r.messages))"
```

Set `HEADROOM_OFFLINE=1` in CI and sandboxes: it blocks the update check,
model and pricing-table downloads and the beacon. `model_limit=N` tells Headroom
the model's window so it compresses harder as the prompt approaches it (it never
truncates history); `protect_recent=K` leaves source code in the last K messages
uncompressed.

### TypeScript

`npm install headroom-ai` gives `compress()` and `withHeadroom()` wrappers for
the OpenAI, Anthropic, Gemini and Vercel AI SDK clients, but compression runs in
the Python proxy: start it first with `pip install "headroom-ai[proxy]"` and
`headroom proxy --port 8787`. If a Python sidecar is not acceptable, say so and
stop.

### Do not

- Do not claim a savings percentage; print `tokens_before` and `tokens_after`.
- Do not use `headroom.integrations.asgi.CompressionMiddleware` for an app that
  calls a provider; it is for apps that serve `/v1/chat/completions`-style routes.
- Do not install `[all]` or `[ml]` unless asked; the base package is enough.

Docs index: https://docs.headroomlabs.ai/llms.txt · FastAPI example:
https://docs.headroomlabs.ai/docs/fastapi · Repo: https://github.com/headroomlabs-ai/headroom
