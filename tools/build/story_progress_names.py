#!/usr/bin/env python3
"""Build the debug menu's story progress name table from the StoryProgress enum."""

import argparse
import json
import re
from pathlib import Path


def names(header: str) -> str:
    enum = re.search(r"enum StoryProgress\s*\{(.*?)\};", header, re.S)
    if enum is None:
        raise ValueError("enums.h has no StoryProgress enum")
    body = re.sub(r"//[^\n]*|/\*.*?\*/", "", enum[1], flags=re.S)
    lines = []
    for entry in body.split(","):
        entry = entry.strip()
        if not entry:
            continue
        if not re.fullmatch(r"STORY_\w+(\s*=\s*[^=]+)?", entry):
            raise ValueError(f"unexpected StoryProgress entry: {entry!r}")
        symbol = re.match(r"\w+", entry)[0]
        lines.append(f"    {{ {symbol}, {json.dumps(symbol.removeprefix('STORY_'))} }},\n")
    if not lines:
        raise ValueError("StoryProgress enum has no values")
    return "// Generated from the StoryProgress enum in enums.h. Do not edit.\n" + "".join(lines)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("input", type=Path)
    parser.add_argument("output", type=Path)
    args = parser.parse_args()
    text = names(args.input.read_text())
    args.output.parent.mkdir(parents=True, exist_ok=True)
    if not args.output.exists() or args.output.read_text() != text:
        args.output.write_text(text)


if __name__ == "__main__":
    main()
