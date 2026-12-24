# SPDX-FileCopyrightText: 2026 Donovan Worrell
# SPDX-License-Identifier: LicenseRef-RocketDemo-NonCommercial-1.0

"""Verify the native CLI and Java against the original default output hash."""

import argparse
import hashlib
import subprocess


def run(args):
    return subprocess.run(args, capture_output=True, timeout=10, check=False)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("cli")
    parser.add_argument("java_classpath")
    parser.add_argument("--java", default="java", help="Java launcher to run")
    args = parser.parse_args()
    golden = "2f48cc3a212691c0fb58a3974b7315258fce7f4c7827bbd2236c2a70323ba1ab"

    def output(*argv):
        result = run(argv)
        assert result.returncode == 0 and not result.stderr, result
        return result.stdout.replace(b"\r\n", b"\n")

    java = output(args.java, "-cp", args.java_classpath, "rocketdemo.RocketDemo")
    assert java == output(args.cli) == output(args.cli, "5") == output(args.cli, "6")
    assert len(java) == 345 and hashlib.sha256(java).hexdigest() == golden
    for height in range(1, 21):
        effective = height + (height % 2)
        text = output(args.cli, str(height))
        assert text.count(b"\n") == 4 * effective + 1, height
        assert text == output(args.cli, str(effective)), height
        core = text.splitlines()[effective - 1 : 3 * effective + 2]
        assert all(len(row) == 2 * effective + 2 for row in core), height
    for bad in ("", "0", "-1", "21", "5x", " 5", "+5", "5.0"):
        result = run((args.cli, bad))
        assert result.returncode == 1 and not result.stdout and result.stderr, bad
    result = run((args.cli, "5", "6"))
    assert result.returncode == 1 and not result.stdout and result.stderr
    print("Java/C parity, 20 sizes, row geometry, and 9 CLI rejections passed.")


if __name__ == "__main__":
    main()
