#!/usr/bin/env python3
"""awrom.py - look inside an Atomiswave program ROM.

  awrom.py info    ROM --key 0xNN            header, load words, library version strings
  awrom.py decrypt ROM --key 0xNN -o OUT     write the decrypted program (--epr: the whole EPR area)
  awrom.py key     ROM                       try all 256 keys and print the ones that give a header

ROM is the cartridge's first flash ROM as dumped (for example ax3201p01.fmem1),
or an already decrypted copy (then leave --key out).

The cipher is the one documented by Andreas Naive and Olivier Galibert for MAME
(awboard.cpp, BSD-3-Clause); this is a rewrite of it in Python.
"""
import argparse, re, struct, sys

PERM = [
    [14, 1, 11, 15, 7, 3, 8, 13, 0, 4, 2, 12, 6, 10, 5, 9],
    [8, 10, 1, 3, 7, 4, 11, 2, 5, 15, 6, 0, 12, 13, 9, 14],
    [4, 5, 9, 6, 1, 13, 7, 11, 10, 0, 14, 12, 8, 15, 2, 3],
    [12, 7, 11, 2, 0, 5, 15, 6, 1, 8, 14, 4, 9, 13, 3, 10],
]
SBOX = [
    ([11, 8, 6, 25, 2, 7, 23, 28, 5, 10, 21, 20, 1, 26, 17, 19, 14, 27, 22, 30, 15, 4, 9, 24, 31, 3, 16, 12, 0, 18, 29, 13],
     [13, 5, 9, 6, 4, 2, 11, 10, 12, 0, 8, 1, 3, 14, 15, 7],
     [1, 13, 11, 3, 8, 7, 9, 10, 12, 15, 4, 14, 0, 5, 6, 2],
     [3, 0, 5, 6, 2, 4, 1, 7]),
    ([9, 15, 28, 7, 13, 24, 2, 23, 21, 1, 22, 16, 18, 8, 17, 31, 27, 6, 30, 12, 4, 20, 5, 19, 0, 25, 3, 29, 10, 14, 11, 26],
     [5, 2, 13, 11, 8, 6, 12, 1, 4, 3, 0, 10, 14, 15, 7, 9],
     [11, 6, 10, 0, 12, 1, 8, 14, 2, 9, 13, 3, 7, 4, 15, 5],
     [1, 5, 6, 2, 4, 7, 3, 0]),
    ([17, 25, 29, 27, 5, 11, 10, 21, 2, 8, 13, 0, 30, 3, 14, 16, 22, 1, 7, 15, 31, 18, 4, 20, 9, 19, 26, 24, 23, 28, 12, 6],
     [15, 3, 2, 11, 7, 14, 6, 12, 1, 13, 0, 8, 9, 4, 10, 5],
     [6, 12, 5, 7, 4, 8, 2, 3, 1, 14, 13, 11, 9, 10, 0, 15],
     [5, 1, 0, 3, 4, 6, 2, 7]),
    ([7, 21, 9, 20, 10, 28, 31, 11, 16, 15, 14, 30, 27, 23, 5, 25, 0, 22, 24, 2, 6, 17, 3, 18, 4, 12, 13, 19, 26, 1, 29, 8],
     [10, 6, 5, 1, 13, 0, 9, 2, 15, 14, 7, 11, 8, 3, 12, 4],
     [8, 6, 15, 13, 2, 7, 1, 3, 11, 0, 14, 10, 4, 5, 12, 9],
     [6, 5, 4, 1, 0, 2, 3, 7]),
]
XOR = [0x0000, None, 0x97CF, 0x4BE3, 0x2255, 0x8DD6, None, 0xC6A2,
       0xA1E8, 0xB3BF, 0x3B1A, 0x547A, None, 0x935F, None, None]
ADDR_SWAP = [13, 5, 2, 14, 10, 9, 4, 15, 11, 6, 1, 12, 8, 7, 3, 0]


def bitswap16(v, vec):
    r = 0
    for i in range(16):
        r |= ((v >> vec[i]) & 1) << (15 - i)
    return r


def decrypt_word(cipher, address, key):
    """One 16-bit word; address is the word's index in the ROM board's space."""
    pbox = PERM[key >> 6]
    s0, s1, s2, s3 = SBOX[(key >> 4) & 3]
    x = XOR[key & 15]
    if x is None:
        raise ValueError("key 0x%02X uses an XOR entry no known game has" % key)
    aux = bitswap16(cipher, pbox[::-1]) ^ bitswap16(address & 0xFFFF, ADDR_SWAP)
    return ((s3[aux >> 13] << 13) | (s2[(aux >> 9) & 15] << 9) | (s1[(aux >> 5) & 15] << 5) | s0[aux & 31]) ^ x


def decrypt(data, key, base_word=0):
    """Decrypt a whole image. The cipher only depends on the low 16 bits of the
    word address, so one table per address residue does the job quickly."""
    n = len(data) // 2
    words = struct.unpack("<%dH" % n, data[:n * 2])
    pbox_r = PERM[key >> 6][::-1]
    s0, s1, s2, s3 = SBOX[(key >> 4) & 3]
    x = XOR[key & 15]
    if x is None:
        raise ValueError("key 0x%02X uses an XOR entry no known game has" % key)
    # f(c, a) = T[ swap(c) ^ swapA(a) ]: two 64K tables
    swap_c = [bitswap16(c, pbox_r) for c in range(65536)]
    swap_a = [bitswap16(a, ADDR_SWAP) for a in range(65536)]
    t = [((s3[v >> 13] << 13) | (s2[(v >> 9) & 15] << 9) | (s1[(v >> 5) & 15] << 5) | s0[v & 31]) ^ x
         for v in range(65536)]
    out = [t[swap_c[w] ^ swap_a[(base_word + i) & 0xFFFF]] for i, w in enumerate(words)]
    return struct.pack("<%dH" % n, *out)


def header(dec):
    f = lambda a, n: dec[a:a + n].split(b"\0")[0].decode("ascii", "replace").rstrip()
    w = lambda a: struct.unpack_from("<I", dec, a)[0]
    return {
        "board": f(0x00, 16), "vendor": f(0x10, 32), "title": f(0x30, 32),
        "date": "%s-%s-%s" % (f(0x50, 4), f(0x54, 2), f(0x56, 2)),
        "mprOffset": w(0x58), "unk_5C": w(0x5C), "progOffset": w(0x60),
        "gamePC": w(0x64), "progSize": w(0x68), "testPC": w(0x6C),
    }


# text the libraries and the compiler leave in a program
VERSION_RE = re.compile(
    rb"[\x20-\x7e]*(?:Ver(?:sion)?[ .]?\d|Build:|LIBRARY|[A-Z][a-z]{2} [ \d]\d (?:19|20)\d\d|"
    rb"(?:sy|km|nl|gd|pd|sd|ad|mw|bp)[A-Z][A-Za-z]+ Ver|Hitachi|SH SERIES|shinobi|kamui|ninja|-cpu=sh)[\x20-\x7e]*")


def version_strings(dec):
    seen, out = set(), []
    for m in VERSION_RE.finditer(dec):
        s = m.group(0).strip()
        if 8 <= len(s) <= 120 and s not in seen:
            seen.add(s)
            out.append((m.start(), s.decode("ascii")))
    return out


def load(path, key):
    data = open(path, "rb").read()
    if key is None:
        if not data.startswith(b"SYSTEM_X_APP"):
            sys.exit("error: not a decrypted Atomiswave ROM; pass --key")
        return data
    return decrypt(data, key)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for name in ("info", "decrypt", "key"):
        p = sub.add_parser(name)
        p.add_argument("rom")
        if name != "key":
            p.add_argument("--key", type=lambda s: int(s, 0))
        if name == "decrypt":
            p.add_argument("-o", "--output", required=True)
            p.add_argument("--epr", action="store_true", help="write the whole EPR area, header included")
    a = ap.parse_args()

    if a.cmd == "key":
        head = open(a.rom, "rb").read(16)
        if head.startswith(b"SYSTEM_X_APP"):
            print("already decrypted")
            return
        cw = struct.unpack("<6H", head[:12])
        want = struct.unpack("<6H", b"SYSTEM_X_APP")
        found = [k for k in range(256) if XOR[k & 15] is not None
                 and all(decrypt_word(c, i, k) == w for i, (c, w) in enumerate(zip(cw, want)))]
        print("keys:", " ".join("0x%02X" % k for k in found) or "none (not an Atomiswave program ROM?)")
        return

    dec = load(a.rom, a.key)
    if not dec.startswith(b"SYSTEM_X_APP"):
        sys.exit("error: no SYSTEM_X_APP header after decryption; wrong key? (try: awrom.py key ROM)")
    h = header(dec)
    if a.cmd == "decrypt":
        po, ps = h["progOffset"], h["progSize"]
        if a.epr or not (0 < po < len(dec) and 0 < ps <= len(dec) - po):
            out, what = (dec[:h["mprOffset"]] if 0 < h["mprOffset"] <= len(dec) else dec), "EPR area"
        else:
            out, what = dec[po:po + ps], "program, loads at 0x%08X" % h["gamePC"]
        open(a.output, "wb").write(out)
        print("wrote %s: %d bytes (%s)" % (a.output, len(out), what))
        return
    for k, v in h.items():
        print("%-10s %s" % (k, ("0x%08X" % v) if isinstance(v, int) else v))
    print("\nlibrary and compiler strings (offset in the EPR area):")
    for off, s in version_strings(dec[:h["mprOffset"]] if 0 < h["mprOffset"] <= len(dec) else dec):
        print("  %06X  %s" % (off, s))


if __name__ == "__main__":
    main()
