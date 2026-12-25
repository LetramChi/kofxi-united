#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""mkrom.py - puts a program back into the cartridge's first ROM: the way to the board.

  mkrom.py AWSDK ROM PROGRAM OUT

ROM is the original ax3201p01.fmem1 (encrypted), PROGRAM the linked program
(build/kofxi_sdk_built.bin). OUT is ROM with that program in its place, encrypted again, and the
size in the header changed if it is another. The rest of the ROM stays as it is.
"""
import struct, sys
from pathlib import Path

KEY = 0xD3


def encrypt(awrom, data):
    """The cipher works on each 16-bit word with the low 16 bits of its address: turn it round."""
    swap_a = [awrom.bitswap16(a, awrom.ADDR_SWAP) for a in range(65536)]
    # decrypting address 0 gives T[swap(c)]; for another address a, T[swap(c) ^ swap_a(a)]
    plain = struct.unpack("<65536H", b"".join(
        struct.pack("<H", awrom.decrypt_word(c, 0, KEY)) for c in range(65536)))
    pbox_r = awrom.PERM[KEY >> 6][::-1]
    where = [0] * 65536                 # plain word -> swap(c) ^ swap_a(a)
    unswap = [0] * 65536                # swap(c) -> c
    for c in range(65536):
        s = awrom.bitswap16(c, pbox_r)
        where[plain[c]] = s
        unswap[s] = c
    n = len(data) // 2
    words = struct.unpack("<%dH" % n, data)
    return struct.pack("<%dH" % n, *(unswap[where[w] ^ swap_a[i & 0xFFFF]] for i, w in enumerate(words)))


def main():
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    sys.path.insert(0, str(Path(sys.argv[1]) / "tools"))
    import awrom
    rom = Path(sys.argv[2]).read_bytes()
    prog = Path(sys.argv[3]).read_bytes()
    img = bytearray(awrom.decrypt(rom, KEY))
    if not img.startswith(b"SYSTEM_X_APP"):
        sys.exit("error: %s is not KOF XI's first ROM" % sys.argv[2])
    h = awrom.header(img)
    at, room = h["progOffset"], min(h["mprOffset"], len(rom)) - h["progOffset"]
    print("program at 0x%X, %d bytes; room for %d; the new one has %d" % (at, h["progSize"], room, len(prog)))
    if len(prog) > room:
        sys.exit("error: it does not fit before the cartridge's files")
    img[at:at + len(prog)] = prog
    if len(prog) != h["progSize"]:
        struct.pack_into("<I", img, 0x68, len(prog))
    out = encrypt(awrom, bytes(img))
    Path(sys.argv[4]).write_bytes(out)
    print("the same as the original ROM" if out == rom else
          "%d bytes differ from the original ROM" % sum(a != b for a, b in zip(out, rom)))


if __name__ == "__main__":
    main()
