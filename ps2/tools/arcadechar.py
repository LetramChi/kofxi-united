#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Makes the arcade's block of a character out of the PS2 disc's files: frames, tiles, scripts, and the sounds.

  arcadechar.py NUMBER BLOCK.UNI SOUNDS_DIR SLPS_256.60 OUT_DIR [FIRST_ADX]

NUMBER       the character's, in hexadecimal: 29 is Mai (docs/ps2-extras.md)
BLOCK.UNI    from PLA2 for the arcade's rules, from PL2 for Arrange
SOUNDS_DIR   what extract_extras.py --sounds takes out, unpacked
FIRST_ADX    number, in hexadecimal, of the first ADXnnnn.ADX to write (0A00 if not given)

The formats are in docs/ps2-extras.md. What it reads and writes is the game's data: never commit it.
"""
import math
import os
import struct
import sys

import unifile

ELF_BASE = 0xFFF00
SOUND_TABLES = 0x392240             # two pointers for each character: voices, effects
PIECES = {0x29: 137, 0x2A: 140, 0x2B: 143, 0x2C: 146, 0x2E: 149, 0x2D: 152, 0x2F: 155}      # NAME; then NAME_S and NAME_V
SCALE = (230, 230, 230, 230, 307, 409, 512, 614)
EMPTY = b'\xff' * 6                 # a row with no sound: all zeros would be the arcade's "play ADX0000.ADX"


def adx_decode(e):
    """one channel of ADX, 18-byte blocks: (rate, samples)"""
    start, enc, block, bits, channels, rate, total, cut = struct.unpack_from('>HBBBBIIH', e, 2)
    if (enc, block, bits, channels) != (3, 18, 4, 1):
        sys.exit('an ADX of a kind not expected: %r' % ((enc, block, bits, channels),))
    a = math.sqrt(2) - math.cos(2 * math.pi * cut / rate)
    b = math.sqrt(2) - 1
    c = (a - math.sqrt((a + b) * (a - b))) / b
    c1, c2 = int(math.floor(c * 8192)), int(math.floor(c * c * -4096))
    out, p, h1, h2 = [], start + 4, 0, 0
    while len(out) < total:
        scale = struct.unpack_from('>H', e, p)[0] + 1
        for v in e[p + 2:p + 18]:
            for n in (v >> 4, v & 15):
                s = (n - 16 if n & 8 else n) * scale + (c1 * h1 + c2 * h2 >> 12)
                s = max(-32768, min(32767, s))
                out.append(s)
                h1, h2 = s, h1
        p += 18
    return rate, out[:total]


def adpcm_encode(pcm):
    """the board's 4-bit samples"""
    out, v, step = bytearray((len(pcm) + 1) // 2), 0, 127
    for i, s in enumerate(pcm):
        d = s - v
        m = min(7, abs(d) * 4 // step)
        k = step * (2 * m + 1) // 8
        v = max(-32768, min(32767, v - k if d < 0 else v + k))
        step = max(127, min(24576, step * SCALE[m] >> 8))
        out[i >> 1] |= (m | (8 if d < 0 else 0)) << 4 * (i & 1)
    return bytes(out)


def bank(sounds):
    """a SOSB of ADX sounds, laid out as the cartridge's"""
    head = 16 + 4 * len(sounds)
    at = head + 64 * len(sounds)
    offsets, programs, data = [], b'', b''
    for i, e in enumerate(sounds):
        rate, pcm = adx_decode(e)
        if len(pcm) > 65535:
            sys.exit('a sound is too long for the chip')
        body = adpcm_encode(pcm)
        body += b'\x80' * (-len(body) & 3)
        semis = 60 - 12 * math.log2(rate / 44100)       # the note it was recorded as, 60 being 44100 Hz
        note = math.ceil(semis - 0.5)
        fine = round((note - semis) * 256)
        if fine > 127:
            note, fine = note - 1, fine - 256
        start = at + len(data)
        offsets.append(head + 64 * i)
        programs += b'SOSP' + struct.pack('<4H', 0x100 | start >> 16, start & 0xFFFF, 0, len(pcm))
        programs += bytes.fromhex('1f001f3c000000000000000f2400f81ff81ff81ff81ff81f1919191900000000')
        programs += struct.pack('<Bb', note, fine) + bytes(14) + b'ENDP'
        data += body
    size = at + len(data) + 4
    return struct.pack('<4sIII', b'SOSB', 2, size, len(sounds)) + struct.pack('<%dI' % len(offsets), *offsets) + programs + data + b'ENDB'


def pack_of(path):
    b = open(path, 'rb').read()
    n, = struct.unpack_from('>I', b, 4)
    return [b[o:o + z] for o, z in struct.iter_unpack('>II', b[8:8 + 8 * n])]


def sound_sections(number, packs, elf, first_adx):
    """sections 13 to 16, and the ADX files they name. packs: NAME, NAME_S and NAME_V, each a list of ADX"""
    u32 = lambda a: struct.unpack_from('<I', elf, a - ELF_BASE)[0]
    voices_at, effects_at = u32(SOUND_TABLES + 8 * number), u32(SOUND_TABLES + 8 * number + 4)
    row = lambda a: struct.unpack_from('<hBB2s', elf, a - ELF_BASE)
    voices = [row(a) for a in range(voices_at, effects_at, 8)][:64]
    effects = []                    # up to a row that names no sound: 21 for EX Kyo, fewer for the others
    while row(effects_at + 8 * len(effects))[0] >= 0:
        effects.append(row(effects_at + 8 * len(effects)))
    whole, short, long_ = packs
    # a character whose shouts are streamed (kind 6) keeps the rest in NAME_V; the others have all in NAME
    streamed = any(r[1] == 6 for r in voices)
    src = long_ if streamed else whole
    picked = {k: sorted({r[0] for r in voices + effects if r[1] == k and r[0] >= 0}) for k in (3, 4)}
    for n in picked[3] + picked[4]:
        if n >= len(src):
            sys.exit('the table names sound %d of %d' % (n, len(src)))

    # a character may ask for rows past the end of its voices: on the PS2 those fall in its effects, which come right after
    voices = (voices + effects)[:64]

    def table(rows, size):
        t = b''
        for n, kind, prio, rest in rows:
            if n < 0 or (kind, prio) == (0, 0):
                t += EMPTY
            elif kind == 6:
                t += struct.pack('<HBB', first_adx + n, 0, prio) + rest
            else:
                t += struct.pack('<HBB', picked[kind].index(n), kind, prio) + rest
        return (t + b'\xff' * (6 * size))[:6 * size]

    secs = {13: bank([src[n] for n in picked[3]]), 14: table(voices, 64), 15: bank([src[n] for n in picked[4]]),
            16: table(effects, max(16, len(effects) + 1))}
    return secs, {'ADX%04X.ADX' % (first_adx + i): e for i, e in enumerate(short)} if streamed else {}


def main(a):
    if len(a) not in (6, 7):
        sys.exit(__doc__)
    number = int(a[1], 16)
    if number not in PIECES:
        sys.exit('not one of the added characters: %s' % a[1])
    secs = dict(unifile.sections(unifile.to_arcade(open(a[2], 'rb').read())))
    more, files = sound_sections(number, [pack_of(os.path.join(a[3], '%05d.bin' % (PIECES[number] + i))) for i in range(3)],
                                 open(a[4], 'rb').read(), int(a[6], 16) if len(a) > 6 else 0xA00)
    secs.update(more)
    files['%04X.UNI' % number] = unifile.join(secs)
    os.makedirs(a[5], exist_ok=True)
    for n, d in sorted(files.items()):
        open(os.path.join(a[5], n), 'wb').write(d)
        print('%-12s %8d bytes' % (n, len(d)))


if __name__ == '__main__':
    main(sys.argv)
