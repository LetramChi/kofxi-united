# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import re,rabbitizer
d=open('/home/claude/kofxi-ps2/build/SLPS_256.60','rb').read()
W=lambda a:int.from_bytes(d[a-0xFFF00:a-0xFFF00+4],'little')
R=[(0x12E830,0x1A5908),(0x1A7B70,0x1A7EB8),(0x203C50,0x20ED00),(0x2FD030,0x3583B8)]
us=[l.split() for l in open('/home/claude/kofxi-ps2/config/units.txt') if l.strip() and l[0]!='#']
unit=lambda a:next((u[0].split('/')[-1] for u in us if int(u[1],16)<=a<int(u[2],16)),'-')
starts=sorted({int(m,16) for m in re.findall(r'^glabel func_([0-9A-F]{8})',open('/home/claude/kofxi-ps2/build/asm/100.s').read(),re.M)})
import bisect
fn=lambda a:starts[bisect.bisect_right(starts,a)-1]
S=lambda x:x-0x10000 if x&0x8000 else x
tab={}; cmpr={}
for lo,hi in R:
    for a in range(lo,hi,4):
        i=W(a); op=i>>26; off=i&0xFFFF
        if op in(0x21,0x25) and off==0xEA:       # lh/lhu x,0xEA(y): the character
            r=(i>>16)&31; idx={r}; his={}; adr={}
            for b in range(a+4,a+4*28,4):
                j=W(b); o=j>>26; rs=(j>>21)&31; rt=(j>>16)&31; rd=(j>>11)&31
                if o==0 and (j&63) in(0,0x38) and rt in idx and j: idx.add(rd)      # sll
                elif o==0xC and rs in idx and off is not None: idx.add(rt)
                elif o==15: his[rt]=(j&0xFFFF)<<16
                elif o==9 and rs in his: adr[rt]=his[rs]+S(j&0xFFFF)
                elif o==0 and (j&63)==0x21 and ((rs in idx and rt in adr) or (rt in idx and rs in adr)): tab.setdefault(adr[rs] if rs in adr else adr[rt],set()).add(fn(a))
                elif o in(9,10,11) and rs in idx and 33<=S(j&0xFFFF)<=49: cmpr.setdefault(fn(a),set()).add(S(j&0xFFFF))
                elif o==9 and rs==0 and 40<=(j&0xFFFF)<=47: cmpr.setdefault(fn(a),set()).add(j&0xFFFF)
                if o in(3,): break
print('tables by character:')
for t in sorted(tab): print(hex(t),[hex(x)+' '+unit(x) for x in sorted(tab[t])][:4],[hex(W(t+4*i)) for i in(40,41,44,47,48)])
print('compared with an id:')
for f in sorted(cmpr): print(hex(f),unit(f),sorted(cmpr[f]))
