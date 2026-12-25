# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# checks a hand-written file of the repository: hf.py file addr...
import sys; sys.path.insert(0,'/tmp/x'); a=sys.argv[1:]; sys.argv=['x']
import tune as T
from vv import d
s=open(a[0]).read().replace('"game/kofxi.h"','"kofxi.h"').replace('"game/lib.h"','"stdarg.h"')
fs=T.comp(s,'hf')
if not fs: print(T.err[-900:]); sys.exit()
lim=int(a[-1]) if a[-1].isdigit() else 40; ads=[x for x in a[1:] if x.startswith('0x')]
for x in ads:
    th=T.theirs(int(x,16)); us=fs['func_%08X'%int(x,16)]; k=0; print('##',x,len(th),len(us),'dist',T.dist(int(x,16),us) if 0 else '')
    for i,(p,(w,q)) in enumerate(zip(th,us)):
        if T.F.masked(p,q)!=T.F.masked(w,q):
            k+=1
            if k<=lim: print('  %03X  %s   ->   %s%s'%(4*i,d(p),d(w),' @' if q else ''))
    print('   different:',k)
