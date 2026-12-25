# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys;sys.path[:0]=['/tmp/x'];a=sys.argv[1:];sys.argv=['x']
import tune as T,rabbitizer
def d(w): return ' '.join(rabbitizer.Instruction(w,vram=0,category=rabbitizer.InstrCategory.R5900).disassemble().split())
ad=int(a[0],16) if a[0].startswith('0x') else T.target(a[0]); lo,hi=int(a[1],16),int(a[2],16)
hi_={}
for i,x in enumerate(T.theirs(ad)):
    s=d(x)
    if x>>26==15: hi_[(x>>16)&31]=(x&0xFFFF)<<16
    elif x>>26 in(9,0x20,0x21,0x23,0x24,0x25,0x28,0x29,0x2b,0x31,0x39) and (x>>21)&31 in hi_:
        im=x&0xFFFF; im-=(im&0x8000)<<1; s+='   ; %X'%(hi_[(x>>21)&31]+im)
        if x>>26 not in(0x28,0x29,0x2b,0x39): hi_.pop((x>>16)&31,None)
    elif x>>26==3: s='jal %X'%((x&0x3FFFFFF)<<2)
    if lo<=4*i<=hi: print('%03X %s'%(4*i,s))
