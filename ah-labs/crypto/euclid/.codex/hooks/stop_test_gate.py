#!/usr/bin/env python3
"""Run the project's full Go suite when the test gate cannot see exec_command."""

import json
from pathlib import Path
import subprocess
import sys


event = json.load(sys.stdin)
root = Path(event.get("cwd") or ".").resolve()
gate = Path(__file__).with_name("test_gate.py")
check = subprocess.run(
    [sys.executable, str(gate)],
    input=json.dumps(event),
    text=True,
    capture_output=True,
)

try:
    result = json.loads(check.stdout)
except json.JSONDecodeError:
    sys.stdout.write(check.stdout)
    sys.stderr.write(check.stderr)
    sys.exit(check.returncode)

if result.get("reason", "").startswith("Changed tests lack a successful full test run"):
    test = subprocess.run(["go", "test", "./..."], cwd=root, capture_output=True, text=True)
    if test.returncode != 0:
        print(json.dumps({"decision": "block", "reason": test.stdout + test.stderr}))
elif result:
    print(json.dumps(result))
