#!/usr/bin/env python3
"""repo.py - nothing that is not ours to give may get in: ROMs, libraries, programs, extracted files."""
import subprocess, sys
from pathlib import Path

# the only file that is not text: the port's icon, drawn for it
ICON = "port/res/kofxi.ico"
ALLOWED = {".c", ".cpp", ".h", ".py", ".md", ".tsv", ".txt", ".sha1", ".src", ".yml", ".rc", ".options", ""}


def main():
    root = Path(__file__).resolve().parent.parent
    names = subprocess.run(["git", "ls-files"], cwd=root, capture_output=True, text=True, check=True).stdout.split("\n")[:-1]
    wrong = []
    for n in names:
        p = root / n
        data = p.read_bytes()
        if n == ICON and data[:4] == b"\0\0\1\0" and len(data) < 100000:
            continue
        if p.suffix not in ALLOWED:
            wrong.append((n, "kind of file"))
        elif b"\0" in data:
            wrong.append((n, "not text"))
        elif len(data) > 400000:
            wrong.append((n, "too big"))
    for n, why in wrong:
        print("%s: %s" % (n, why))
    if wrong:
        sys.exit(1)
    print("repo: %d files, all of them text but the icon" % len(names))


if __name__ == "__main__":
    main()
