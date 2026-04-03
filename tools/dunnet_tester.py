#!/usr/bin/env python3
import argparse
import difflib
import os
import shlex
import subprocess
import sys


def load_case(path):
    commands = []
    with open(path, "r", encoding="utf-8") as f:
        for raw in f:
            line = raw.strip()
            if not line or line.startswith("#"):
                continue
            commands.append(line)
    return commands


def run(argv, commands, env=None):
    full_env = os.environ.copy()
    if env:
        full_env.update(env)
    stdin_data = "\n".join(commands) + "\n"
    proc = subprocess.Popen(
        argv,
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        env=full_env,
    )
    out, _ = proc.communicate(input=stdin_data.encode(), timeout=30)
    return out.decode("utf-8", errors="replace")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("case", help="Path to test case file.")
    ap.add_argument("impl_a", help="Command for implementation A.")
    ap.add_argument("impl_b", help="Command for implementation B.")
    ap.add_argument(
        "--show",
        action="store_true",
        help="Print transcripts for both implementations.",
    )
    args = ap.parse_args()

    commands = load_case(args.case)
    test_env = {"DUNNET_SEED": "1", "DUNNET_TIME": "12:00:00"}

    a_out = run(shlex.split(args.impl_a), commands, env=test_env)
    b_out = run(shlex.split(args.impl_b), commands, env=test_env)

    if args.show:
        sys.stdout.write("=== impl-a ===\n")
        sys.stdout.write(a_out)
        if not a_out.endswith("\n"):
            sys.stdout.write("\n")
        sys.stdout.write("=== impl-b ===\n")
        sys.stdout.write(b_out)
        if not b_out.endswith("\n"):
            sys.stdout.write("\n")

    if a_out == b_out:
        print("PASS")
        return 0

    diff = difflib.unified_diff(
        a_out.splitlines(),
        b_out.splitlines(),
        fromfile="impl-a",
        tofile="impl-b",
        lineterm="",
    )
    sys.stdout.write("\n".join(diff) + "\n")
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
