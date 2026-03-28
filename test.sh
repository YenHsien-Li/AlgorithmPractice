#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

TEST_PRESET="${CMAKE_TEST_PRESET:-default}"
REPORT_DIR="${TEST_REPORT_DIR:-$SCRIPT_DIR/build/test-results}"

mkdir -p "$REPORT_DIR"

ctest_status=0

cd "$SCRIPT_DIR"

ctest --preset "$TEST_PRESET" --output-on-failure || ctest_status=$?

SOURCE_DIR="$SCRIPT_DIR" REPORT_DIR="$REPORT_DIR" TEST_PRESET="$TEST_PRESET" python3 <<'PY'
import json
import os
import pathlib
import subprocess
import sys

source_dir = pathlib.Path(os.environ["SOURCE_DIR"])
report_dir = pathlib.Path(os.environ["REPORT_DIR"])
test_preset = os.environ["TEST_PRESET"]

report_dir.mkdir(parents=True, exist_ok=True)

result = subprocess.run(
    ["ctest", "--preset", test_preset, "--show-only=json-v1"],
    cwd=source_dir,
    check=True,
    capture_output=True,
    text=True,
)

tests = json.loads(result.stdout).get("tests", [])

executables = []
seen = set()

for test in tests:
    command = test.get("command", [])
    if not command:
        continue
    executable = command[0]
    if executable in seen:
        continue
    seen.add(executable)
    executables.append(executable)

for executable in executables:
    report_path = report_dir / f"{pathlib.Path(executable).name}.xml"
    completed = subprocess.run(
        [executable, f"--gtest_output=xml:{report_path}"],
        cwd=source_dir,
    )
    if completed.returncode != 0:
        sys.exit(completed.returncode)
PY

exit "$ctest_status"
