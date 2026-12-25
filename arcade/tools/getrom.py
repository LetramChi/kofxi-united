#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""getrom.py - the program ROM out of your kofxi.zip (the set of MAME and Flycast).

  getrom.py ZIP OUT

It is looked for by its contents, not by its name. A dump that is not the known one is refused."""
import hashlib, sys, zipfile

SHA1 = "cce3897b104f5d923d8136485fc80eb9717ff4b5"       # ax3201p01.fmem1


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    with zipfile.ZipFile(sys.argv[1]) as z:
        for i in z.infolist():
            if i.file_size == 0x800000:
                data = z.read(i)
                if hashlib.sha1(data).hexdigest() == SHA1:
                    open(sys.argv[2], "wb").write(data)
                    print("%s: %s, as expected" % (sys.argv[2], i.filename))
                    return
    sys.exit("error: %s does not have the original ax3201p01.fmem1 (SHA-1 %s)" % (sys.argv[1], SHA1))


if __name__ == "__main__":
    main()
