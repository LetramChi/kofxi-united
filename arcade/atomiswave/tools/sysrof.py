"""sysrof.py - read Hitachi librarian files (LBR2) and the SYSROF objects in them.

Worked out from the libraries themselves; only what module matching needs.

A library is a directory followed by modules, each starting on a 256-byte
boundary. A module is a chain of records: [type][length][body...][checksum],
where length counts the whole record and all its bytes add up to 0xFF (mod 256).
Bit 7 of the type is not part of it. Types used here:

  0x00  first record of a module
  0x06  unit: its name is the first counted string
  0x08  sections: ... size(4) align(4) attr(3) name (counted string); one or more per record
  0x14  exported symbols: entries of section(2) flag(1) address(4) name (counted string).
        Very long C++ names are stored some other way and come out garbled; callers skip them.
  0x1A  section switch: index(4); the data and relocations that follow belong to it
  0x1C  data: flag(1) address(4) count(1) bytes
  0x20  relocations: entries of flag(1) address(4) expression... 0xFF; the field is 4 bytes
  0x7F  end of module
"""
import struct


def _ok(d, p):
    return p + 1 < len(d) and d[p + 1] >= 2 and p + d[p + 1] <= len(d) and (sum(d[p:p + d[p + 1]]) & 255) == 0xFF


class Section:
    def __init__(self, name):
        self.name = name
        self.data = bytearray()
        self.known = bytearray()   # 1 where a data record gave the byte
        self.reloc = bytearray()   # 1 where the linker writes an address

    def put(self, addr, chunk):
        end = addr + len(chunk)
        if end > len(self.data):
            grow = end - len(self.data)
            self.data += bytes(grow); self.known += bytes(grow); self.reloc += bytes(grow)
        self.data[addr:end] = chunk
        self.known[addr:end] = b"\1" * len(chunk)

    def mark_reloc(self, addr):
        if addr + 4 <= len(self.data):
            self.reloc[addr:addr + 4] = b"\1\1\1\1"


class Module:
    def __init__(self, offset):
        self.offset, self.name, self.sections, self.exports, self.symbols = offset, "", {}, [], []


def modules(data):
    """every module of a library (or the one module of a lone .obj)"""
    out = []
    for start in range(0, len(data), 256):
        if data[start] != 0x80 or not _ok(data, start):
            continue
        m, p, names, cur = Module(start), start, [], 0
        pend = b""                              # the exports go on from one record to the next, which can cut one in half
        sizes = []
        while _ok(data, p):
            t, ln = data[p] & 0x7F, data[p + 1]
            body = data[p + 2:p + ln - 1]
            if t == 0x06 and not m.name and len(body) > 8:
                n = body[7]
                m.name = body[8:8 + n].decode("latin-1")
            elif t == 0x08:
                q = 0
                while q + 17 <= len(body):          # flag, start(4), size(4), align(4), attr(3), name
                    n = body[q + 16]
                    names.append(body[q + 17:q + 17 + n].decode("latin-1"))
                    sizes.append(struct.unpack(">I", body[q + 5:q + 9])[0])
                    q += 17 + n
            elif t == 0x14:
                body, q = pend + body, 0
                while q + 8 <= len(body) and q + 8 + body[q + 7] <= len(body):      # section(2) flag(1) address(4) name
                    n = body[q + 7]
                    name = body[q + 8:q + 8 + n].decode("latin-1")
                    m.exports.append(name)
                    m.symbols.append((struct.unpack(">H", body[q:q + 2])[0], struct.unpack(">I", body[q + 3:q + 7])[0], name))
                    q += 8 + n
                pend = body[q:]
            elif t == 0x1A and len(body) >= 4:
                cur = struct.unpack(">I", body[:4])[0]
            elif t == 0x1C and len(body) >= 6:
                addr, cnt = struct.unpack(">I", body[1:5])[0], body[5]
                m.sections.setdefault(cur, Section("")).put(addr, body[6:6 + cnt])
            elif t == 0x20 and cur in m.sections:
                q = 0
                while q + 5 <= len(body):
                    m.sections[cur].mark_reloc(struct.unpack(">I", body[q + 1:q + 5])[0])
                    end = body.find(b"\xff", q + 5)
                    if end < 0:
                        break
                    q = end + 1
            elif t == 0x7F:
                break
            p += ln
        for i in range(len(names)):               # sections with no data records (B) too
            if i not in m.sections and sizes[i]:
                m.sections[i] = Section("")
            if i in m.sections and sizes[i] > len(m.sections[i].data):   # and to their full size
                grow = sizes[i] - len(m.sections[i].data)
                sec = m.sections[i]
                sec.data += bytes(grow); sec.known += bytes(grow); sec.reloc += bytes(grow)
        for i, sec in m.sections.items():
            sec.name = names[i] if i < len(names) else "sec%d" % i
        if m.sections:
            out.append(m)
    return out
