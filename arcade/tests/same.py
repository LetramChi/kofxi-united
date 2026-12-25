#!/usr/bin/env python3
"""The same buttons must make the same fight: replays and the game over the net rest on it.

    python3 tests/same.py [SEEDS] [--frames N] [--wine]

Needs `make -C port` and the cartridge's files in build/port/data. For each seed, the same fight at random is played as it
is, with other rubbish in the stack, and with the sound at another pace; it is kept and seen as a replay, from end to end and
going back and forward; and one more time going back every 60 frames and playing them again. With --wine, build/port-windows/kofxi.exe too.
"""
import argparse, os, shutil, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
PORT = os.path.join(ROOT, "build", "port")

ap = argparse.ArgumentParser()
ap.add_argument("seeds", nargs="?", type=int, default=4)
ap.add_argument("--frames", type=int, default=12000)
ap.add_argument("--wine", action="store_true")
opt = ap.parse_args()

EVERYONE = "[game]\nfree_play = ON\nhidden_characters = ON\nboss_characters = ON\nps2_characters = ON\n"


def run(seed, args, program=(os.path.join(PORT, "kofxi"),)):
    """what each frame had, and what it said"""
    d = tempfile.mkdtemp()
    try:
        with open(os.path.join(d, "kofxi.ini"), "w") as f:
            f.write(EVERYONE)
        for name in ("data", "guest"):
            if os.path.isdir(os.path.join(PORT, name)):
                os.symlink(os.path.join(PORT, name), os.path.join(d, name))
        r = subprocess.run([*program, "--data", "data", "--no-window", "--fixed-clock", "--random", str(seed),
                            "--frames", str(opt.frames), "--same", "same.txt", *args],
                           cwd=d, stdin=subprocess.DEVNULL, capture_output=True, text=True, errors="replace")
        path = os.path.join(d, "same.txt")
        lines = open(path).read().split("\n") if os.path.exists(path) else []
        return r.returncode, lines, r.stdout
    finally:
        shutil.rmtree(d, ignore_errors=True)


def replays(n, alone):
    """keeps its fights, and sees them again"""
    d = tempfile.mkdtemp()
    try:
        open(os.path.join(d, "kofxi.ini"), "w").write(EVERYONE)
        for name in ("data", "guest"):
            if os.path.isdir(os.path.join(PORT, name)):
                os.symlink(os.path.join(PORT, name), os.path.join(d, name))
        quiet = dict(cwd=d, stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        exe = os.path.join(PORT, "kofxi")
        subprocess.run([exe, "--no-window", "--fixed-clock", "--random", str(n), "--frames", str(opt.frames), "--record", *alone], **quiet)
        kept = os.path.join(d, "replays")
        files = sorted(os.listdir(kept)) if os.path.isdir(kept) else []
        wrong = [f"seed {n}: it kept no fight; more --frames"] if not files else []
        for f in files:
            shutil.rmtree(os.path.join(d, "saves"), ignore_errors=True)
            if subprocess.run([exe, "--no-window", "--play", os.path.join("replays", f)], **quiet).returncode:
                wrong.append(f"seed {n}, replay {f}: not the same fight")
            shutil.rmtree(os.path.join(d, "saves"), ignore_errors=True)
            if subprocess.run([exe, "--no-window", "--play", os.path.join("replays", f), "--jumps"], **quiet).returncode:
                wrong.append(f"seed {n}, replay {f}: not the same fight after going back and forward")
        return wrong
    finally:
        shutil.rmtree(d, ignore_errors=True)


def seed(n):
    alone = ["--alone"] if n % 3 == 0 else []
    first = run(n, alone)
    ways = {"other rubbish": run(n, alone + ["--dirt", str(n * 77)]), "uneven sound": run(n, alone + ["--uneven"])}
    if opt.wine:
        ways["Windows"] = run(n, alone, ("wine", os.path.join(ROOT, "build", "port-windows", "kofxi.exe")))
    wrong = [] if first[0] == 0 and len(first[1]) > opt.frames // 2 else [f"seed {n}: it did not run"]
    for name, way in ways.items():
        if way[0] or way[1] != first[1]:
            at = next((i for i, (a, b) in enumerate(zip(first[1], way[1])) if a != b), min(len(first[1]), len(way[1])))
            wrong.append(f"seed {n}, {name}: not the same from frame {at + 1}")
    wrong += replays(n, alone)
    back = run(n, alone + ["--again", "60"])
    end = [l for l in back[2].split("\n") if "back and again" in l]
    if back[0] or not end or not end[0].endswith(" 0 not the same"):
        wrong.append(f"seed {n}, back and again: {end[0] if end else 'it did not run'}")
    return wrong, end[0] if end else ""


with ThreadPoolExecutor(os.cpu_count()) as pool:
    wrong = []
    for n, (w, end) in zip(range(1, opt.seeds + 1), pool.map(seed, range(1, opt.seeds + 1))):
        print(f"seed {n}: {'WRONG' if w else 'the same'}; {end}")
        wrong += w
print("\n".join(wrong) or "same: all of them")
sys.exit(bool(wrong))
