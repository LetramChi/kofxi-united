# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
from ed import *
import io,contextlib
def tr(b,f,vs,whole=None):
    'apply the first/best of several edits'
    best=None
    p='/tmp/x/tuned/%s.c'%b; s0=open(p).read()
    fn=[x for k,m,x in T.PT.chunks(s0) if k=='func' and m==f][-1]
    base=T.scores(s0,{f:T.target(f)},'trb')[f]
    for i,v in enumerate(vs):
        n=fn; miss=0
        for a,c in v:
            if a not in n: miss=1; print('  missing',repr(a[:50]))
            n=n.replace(a,c)
        s=s0.replace(fn,n)
        if whole: s=whole(s)
        c=T.scores(s,{f:T.target(f)},'trc')
        d=c[f] if c else None
        print(f,i,base,'->',d if d is not None else err())
        if d is not None and (best is None or d<best[0]): best=(d,n)
    if best and best[0]<base: ap(b,{f:lambda x:best[1]},whole)
def err():
    e=getattr(T,'err',''); i=e.find('Error:'); return e[max(0,i-150):i+300]
