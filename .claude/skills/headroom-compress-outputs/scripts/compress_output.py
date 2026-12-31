"""Compress one UTF-8 tool output with Headroom and report actual token counts."""
import argparse
import os
from pathlib import Path
import sys

os.environ.setdefault("HEADROOM_OFFLINE", "1")
from headroom import compress


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path, help="UTF-8 input file")
    args = parser.parse_args()
    original = args.input.read_text(encoding="utf-8-sig")
    messages = [
        {"role": "user", "content": "Inspect the tool output."},
        {"role": "assistant", "content": None, "tool_calls": [
            {"id": "hco", "type": "function", "function": {
                "name": "read_output", "arguments": "{}"
            }}
        ]},
        {"role": "tool", "tool_call_id": "hco", "content": original},
    ]
    result = compress(messages, model="gpt-4o")
    output = next(message["content"] for message in result.messages
                  if message.get("tool_call_id") == "hco")
    sys.stdout.reconfigure(encoding="utf-8")
    sys.stdout.write(output)
    print(f"Context tokens: {result.tokens_before} -> {result.tokens_after}", file=sys.stderr)


if __name__ == "__main__":
    main()
