#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""modrom.py - builds a changed program for the board, and the cartridge's first ROM with it.

  modrom.py PROG AWSDK OUTDIR ROM OUT "DEFINES" FILE...     (environment: SHC_DIR, SHC_SYSINC, WIBO)

Run it after `make link-sdk`, whose objects and link order it takes. Each FILE (src/game/NAME.c) is
compiled again with DEFINES (SIGNATURE, for one) and takes the place of its object; the
rest is as in the original. The addresses are the linker's: what follows a file that grows moves.
The variables stay where they are, so there are 224 bytes for what is added; past that the area
has to be moved too, and this says so.
"""
import csv, re, struct, subprocess, sys, os
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cmatch, gameobjs


def main():
    prog, awsdk, out, rom, dest, defines, *files = sys.argv[1:]
    out = Path(out)
    sys.path.insert(0, str(Path(awsdk) / "tools"))
    import sysrof
    aliases = [(r[0], r[1], int(r[2])) for r in csv.reader(open(Path(__file__).resolve().parent.parent
               / "config" / "aliases.tsv"), delimiter="\t") if r and not r[0].startswith("#")]
    sub = (out / "kofxi_sdk.sub").read_text()
    (out / "mod").mkdir(exist_ok=True)
    for f in files:
        name = "game_%s.obj" % Path(f).stem
        m, msg, raw = cmatch.compile_c(f, cmatch.DEFAULT_OPTS.split() + ["-define=" + defines], awsdk)
        (out / "mod" / name).write_bytes(gameobjs.add_labels(sysrof, raw, aliases))
        old, sub = sub, re.sub(r"(?i)\baw\\" + re.escape(name), lambda _: "mod\\" + name, sub)
        if sub == old:
            sys.exit("error: %s is not in the link" % name)
    sub = sub.replace("kofxi_sdk.abs", "kofxi_mod.abs").replace("kofxi_sdk.map", "kofxi_mod.map")
    (out / "kofxi_mod.sub").write_text(sub)
    wibo = os.environ.get("WIBO")
    r = subprocess.run(([wibo] if wibo else []) + [os.path.join(os.environ["SHC_DIR"], "lnk.exe"),
                       "-subcommand=kofxi_mod.sub"], cwd=out, capture_output=True, text=True)
    print("\n".join(l for l in (r.stdout + r.stderr).splitlines() if re.search(r"\((W|E|F)\)|\*\*", l)))
    if r.returncode:
        sys.exit("error: lnk")
    end = int(re.search(r"^DSGSFD15\s+H'\w+\s+-\s+H'(\w+)", (out / "kofxi_mod.map").read_text(errors="replace"), re.M)[1], 16)
    ram = int(re.search(r"\bBSG\((\w+)\)", sub)[1], 16)
    if end > ram:
        sys.exit("error: the program ends at %08X and the variables start at %08X" % (end, ram))
    print("the program ends at %08X; the variables start at %08X" % (end, ram))
    here = Path(__file__).resolve().parent
    subprocess.run([sys.executable, here / "elfimage.py", out / "kofxi_mod.abs", out / "kofxi_mod.bin", "-",
                    "%X" % end], stdout=subprocess.DEVNULL)
    sys.exit(subprocess.run([sys.executable, here / "mkrom.py", awsdk, rom, out / "kofxi_mod.bin", dest]).returncode)


if __name__ == "__main__":
    main()
