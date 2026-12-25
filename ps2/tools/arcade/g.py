# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""try a parameter type of one function in every file"""
import sys,re,os,glob;sys.path[:0]=['/tmp/x'];args=sys.argv[1:];sys.argv=['x']
import tune2 as T2, tune as T
def change(s,fn,pos,t):
    ch=T.PT.chunks(s); hit=0
    for c in ch:
        if c[1]==fn and c[0] in('proto','func'):
            for q in pos:
                P=T2.params(c[2])
                if q>=len(P): continue
                m=re.compile(r'\s*(unsigned char|unsigned short|unsigned int|char|short|int)(?=\s*(?:\w+\s*)?$)').match(T.bare(c[2])[:P[q][1]],P[q][0])
                if m and m.group(1)!=t: c[2]=c[2][:m.start(1)]+t+c[2][m.end(1):]; hit=1
    return ''.join(c[2] for c in ch) if hit else None
def trial(changes,write=False,only=None):
    W=L_=0
    for p in sorted(glob.glob('/tmp/x/tuned/*.c')):
        b=os.path.basename(p)[:-2]; s0=s=open(p).read(); h=False
        for fn,pos,t in changes:
            if fn in s:
                r=change(s,fn,pos,t)
                if r: s=r;h=True
        if not h: continue
        Tt={m:T.target(m) for k,m,_ in T.PT.chunks(s0) if k=='func' and T.target(m)}
        a=T.scores(s0,Tt,'g0');c=T.scores(s,Tt,'g1')
        if not a or not c: print(b,'nocompile',bool(a),bool(c));continue
        w=[n for n in a if a[n] and not c[n]];l=[(n,c[n]) for n in a if not a[n] and c[n]]
        W+=len(w);L_+=len(l); print(b,'won',w,'lost',l,'closer',sum(0<c[n]<a[n] for n in a),'farther',sum(0<a[n]<c[n] for n in a))
        if write: open(p,'w').write(s)
    print('TOTAL',W,L_)
