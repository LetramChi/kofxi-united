#!/usr/bin/env python3
"""cart.py - checks what reads kofxi.zip in the port, without any file of the game.

  cart.py [CC]     (from the repository's root)"""
import os, random, subprocess, sys, tempfile, zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "atomiswave" / "tools"))
import awrom


def main():
    cc = sys.argv[1] if len(sys.argv) > 1 else "gcc"
    rnd = random.Random(11)
    noise = rnd.randbytes(150000)
    words = b" ".join(rnd.choice([b"ash", b"oswald", b"shen", b"kyo", b"iori", b"terry"]) for _ in range(60000))
    samples = {"empty": b"", "short": b"KOF", "zeros": bytes(300000), "noise": noise, "words": words,
               "mixed": noise[:70000] + words + bytes(70000) + noise}
    done = 0
    with tempfile.TemporaryDirectory() as tmp:
        exe, a, b = (os.path.join(tmp, n) for n in ("t", "a", "b"))
        subprocess.run([cc, "-m32", "-O1", "-w", "-I", str(ROOT / "port/src"), str(ROOT / "tests/cart_test.c"), "-o", exe], check=True)
        for name, data in samples.items():
            for level in (0, 1, 6, 9):
                for strategy in (zlib.Z_DEFAULT_STRATEGY, zlib.Z_FIXED, zlib.Z_HUFFMAN_ONLY):
                    z = zlib.compressobj(level, zlib.DEFLATED, -15, 9, strategy)
                    Path(a).write_bytes(z.compress(data) + z.flush())
                    r = subprocess.run([exe, "inflate", a, b, str(len(data))]).returncode
                    if r or Path(b).read_bytes() != data:
                        sys.exit("inflate fails: %s, level %d, strategy %d (%d)" % (name, level, strategy, r))
                    done += 1
        # cut short or spoiled: it has to say no, not crash
        good = zlib.compress(samples["mixed"], 9)[2:-4]
        for i in range(200):
            bad = bytearray(good[:rnd.randrange(len(good))] if i % 2 else good)
            if not i % 2:
                bad[rnd.randrange(2000)] ^= 1 << rnd.randrange(8)
            Path(a).write_bytes(bad)
            if subprocess.run([exe, "inflate", a, b, str(len(samples["mixed"]))]).returncode not in (0, 3):
                sys.exit("inflate crashes on damaged data")
        data = rnd.randbytes(0x40000)
        Path(a).write_bytes(data)
        subprocess.run([exe, "decrypt", a, b], check=True)
        if Path(b).read_bytes() != awrom.decrypt(data, 0xD3):
            sys.exit("the cipher is wrong")
    print("cart: %d streams, 200 damaged ones and the cipher: all right" % done)


if __name__ == "__main__":
    main()
