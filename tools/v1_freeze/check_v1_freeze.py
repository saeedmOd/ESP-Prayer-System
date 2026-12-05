#!/usr/bin/env python3
"""V1 freeze guard (freeze plan step F3).

Fails when the shared code that V1 builds against (common/lib) differs from the
frozen baseline recorded in tools/v1_freeze/baseline.json, or when baseline.json
itself was changed after the baseline tag by a commit without the change marker.

Usage:
    python tools/v1_freeze/check_v1_freeze.py            # check HEAD
    python tools/v1_freeze/check_v1_freeze.py --rev REV  # check another revision

Exit codes: 0 = pass, 1 = freeze violated, 2 = usage/repository error.
Standard library only; read-only (runs git plumbing commands, writes nothing).
"""
import argparse
import json
import subprocess
import sys
from pathlib import Path

BASELINE_PATH = "tools/v1_freeze/baseline.json"


def git(repo_root, *args):
    completed = subprocess.run(
        ["git", "-c", "safe.directory=*", "-C", str(repo_root), *args],
        capture_output=True,
        text=True,
    )
    if completed.returncode != 0:
        raise RuntimeError(f"git {' '.join(args)} failed: {completed.stderr.strip()}")
    return completed.stdout.strip()


def load_baseline(repo_root, rev):
    try:
        text = git(repo_root, "show", f"{rev}:{BASELINE_PATH}")
    except RuntimeError:
        # Revisions before the guard existed: fall back to the working-tree copy.
        text = (Path(repo_root) / BASELINE_PATH).read_text(encoding="utf-8")
    return json.loads(text)


def check(repo_root, rev):
    baseline = load_baseline(repo_root, rev)
    marker = baseline["change_marker"]
    failures = []

    for path, expected_tree in baseline["frozen_trees"].items():
        actual_tree = git(repo_root, "rev-parse", f"{rev}:{path}")
        if actual_tree == expected_tree:
            print(f"PASS  {path} tree {actual_tree} matches the frozen baseline")
        else:
            changed = git(repo_root, "log", "--format=%h %s", f"{baseline['baseline_commit']}..{rev}", "--", path)
            failures.append(
                f"FAIL  {path} tree is {actual_tree}, frozen baseline is {expected_tree}.\n"
                f"      Commits touching {path} since the baseline:\n"
                + "\n".join(f"        {line}" for line in changed.splitlines())
                + f"\n      An approved V1 change must update {BASELINE_PATH} in a commit marked '{marker}'."
            )

    try:
        baseline_commits = git(
            repo_root, "log", "--format=%H", f"{baseline['baseline_commit']}..{rev}", "--", BASELINE_PATH
        ).splitlines()
    except RuntimeError:
        baseline_commits = []
    first_guard_commit = git(repo_root, "log", "--reverse", "--format=%H", rev, "--", BASELINE_PATH).splitlines()
    first_guard_commit = first_guard_commit[0] if first_guard_commit else None
    for commit in baseline_commits:
        if commit == first_guard_commit:
            continue  # the commit that introduced the guard
        message = git(repo_root, "log", "-1", "--format=%B", commit)
        if marker not in message:
            failures.append(f"FAIL  {BASELINE_PATH} changed in {commit[:7]} without the '{marker}' marker")
        else:
            print(f"INFO  baseline updated by approved V1 change {commit[:7]}")

    for failure in failures:
        print(failure)
    print("RESULT:", "FREEZE VIOLATED" if failures else "V1 shared-code freeze intact")
    return 1 if failures else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--rev", default="HEAD", help="revision to check (default HEAD)")
    parser.add_argument("--repo", default=str(Path(__file__).resolve().parents[2]), help="repository root")
    args = parser.parse_args()
    try:
        return check(args.repo, args.rev)
    except (RuntimeError, KeyError, json.JSONDecodeError, OSError) as error:
        print(f"ERROR: {error}")
        return 2


if __name__ == "__main__":
    sys.exit(main())
