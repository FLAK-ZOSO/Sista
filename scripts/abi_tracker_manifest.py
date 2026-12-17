#!/usr/bin/env python3
# SPDX-FileCopyrightText: 2026 FLAK-ZOSO <mattia.marchese.2006@gmail.com>
# SPDX-License-Identifier: GPL-3.0-only
"""Convert ABI Tracker profile entries to a shell-friendly build manifest."""

import json
import sys
from pathlib import Path


def main() -> int:
    if len(sys.argv) != 3:
        print("usage: abi_tracker_manifest.py PROFILE OUTPUT", file=sys.stderr)
        return 2

    profile_path, manifest_path = map(Path, sys.argv[1:])
    with profile_path.open(encoding="utf-8") as profile_file:
        profile = json.load(profile_file)

    versions = profile.get("Versions")
    if not isinstance(versions, list) or not versions:
        raise SystemExit("ABI Tracker profile must contain a non-empty Versions list")

    seen = set()
    with manifest_path.open("w", encoding="utf-8") as manifest:
        for entry in versions:
            if not isinstance(entry, dict):
                raise SystemExit("each ABI Tracker Versions entry must be an object")
            number = entry.get("Number")
            install = entry.get("Installed")
            if not isinstance(number, str) or not number:
                raise SystemExit("every ABI Tracker version needs a non-empty Number")
            if not isinstance(install, str) or not install:
                raise SystemExit(f"ABI Tracker version {number!r} needs an Installed path")
            if number in seen:
                raise SystemExit(f"duplicate ABI Tracker version: {number}")
            if any(char in value for value in (number, install) for char in "\t\r\n"):
                raise SystemExit("version numbers and install paths cannot contain tabs or newlines")
            seen.add(number)
            ref = entry.get("Ref")
            if ref is None:
                ref = "HEAD" if number == "HEAD" else (number if number.startswith("v") else "v" + number)
            if not isinstance(ref, str) or not ref or any(char in ref for char in "\t\r\n"):
                raise SystemExit(f"ABI Tracker version {number!r} has an invalid Ref")
            manifest.write(f"{number}\t{install}\t{ref}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
