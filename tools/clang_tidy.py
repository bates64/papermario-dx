#!/usr/bin/env python3
"""
Runs clang-tidy on every file in compile_commands.json, failing on any
warning. This includes the compiler warnings clangd shows.

A file that passed is skipped until something its result depends on changes.
That relies on the build to record which files each source includes, so if the
build isn't up to date, every file is checked.
"""

import functools
import hashlib
import json
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor, as_completed
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
COMMAND = ["clang-tidy", "-p", ".", "--quiet", "--warnings-as-errors=*"]

# The fingerprint of each file that passed, one per line.
PASSED = Path(".dx/clang-tidy-passed")


@functools.cache
def file_hash(path: str) -> str:
    try:
        return hashlib.sha256(Path(path).read_bytes()).hexdigest()
    except FileNotFoundError:
        return "missing"


@functools.cache
def settings_hashes(directory: Path) -> list[str]:
    """The hashes of the .clang-tidy files that can apply to a directory's files."""
    return [file_hash(str(parent / ".clang-tidy")) for parent in (directory, *directory.parents)]


def recorded_includes() -> dict[str, list[str]]:
    """The files each build output was compiled from, or nothing if the build isn't up to date."""
    pending = subprocess.run(["ninja", "-n"], capture_output=True, text=True)
    if "no work to do" not in pending.stdout:
        return {}
    includes = {}
    for line in subprocess.run(["ninja", "-t", "deps"], capture_output=True, text=True).stdout.splitlines():
        if line.startswith(" "):
            includes[output].append(line.strip())
        elif line:
            output = line.split(": #deps", 1)[0]
            includes[output] = []
    return includes


def fingerprints(units: list[dict]) -> dict[str, str]:
    """Each file whose includes are known, mapped to a hash of everything its result depends on."""
    clang_tidy = os.path.realpath(shutil.which("clang-tidy"))
    version = subprocess.run(["clang-tidy", "--version"], capture_output=True, text=True).stdout
    shared = [clang_tidy, version, COMMAND]
    includes = recorded_includes()
    result = {}
    for unit in units:
        if unit["output"] in includes:
            inputs = [(path, file_hash(path)) for path in sorted({unit["file"], *includes[unit["output"]]})]
            settings = settings_hashes(Path(unit["file"]).parent)
            contents = json.dumps([shared, unit["arguments"], settings, inputs])
            result[unit["file"]] = hashlib.sha256(contents.encode()).hexdigest()
    return result


def check(file: str) -> subprocess.CompletedProcess:
    return subprocess.run([*COMMAND, file], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)


def main() -> int:
    os.chdir(ROOT)
    units = json.loads(Path("compile_commands.json").read_text())
    fingerprint = fingerprints(units)
    passed = set(PASSED.read_text().split()) if PASSED.exists() else set()
    # With no fingerprints, nothing shows which entries are out of date.
    if fingerprint:
        passed.intersection_update(fingerprint.values())
    pending = [unit["file"] for unit in units if fingerprint.get(unit["file"]) not in passed]
    print(f"Checking {len(pending)} of {len(units)} files. The rest passed before and haven't changed.", flush=True)

    failed = 0
    PASSED.parent.mkdir(exist_ok=True)
    with PASSED.open("w") as record, ThreadPoolExecutor(os.cpu_count()) as pool:
        record.writelines(f"{entry}\n" for entry in sorted(passed))
        checks = {pool.submit(check, file): file for file in pending}
        for done in as_completed(checks):
            file, result = checks[done], done.result()
            if result.returncode != 0:
                failed += 1
                print(result.stdout, flush=True)
            elif file in fingerprint:
                # Flushed so that a run that's stopped early keeps its progress.
                print(fingerprint[file], file=record, flush=True)

    if failed:
        print(f"Files with warnings: {failed}")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
