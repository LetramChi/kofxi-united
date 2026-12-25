# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys;sys.path[:0]=['/tmp/x'];a=sys.argv[1:];sys.argv=['x']
import tune as T,rabbitizer,difflib,pickle
def d(w): return ' '.join(rabbitizer.Instruction(w,vram=0,category=rabbitizer.InstrCategory.R5900).disassemble().split())
R=[r for r in pickle.load(open('/tmp/x/allst.pkl','rb')) if r[2] in a]
for r in R:
    fs=T.comp(open('/tmp/x/tuned/%s.c'%r[1]).read(),'dd'+r[1]); t=T.theirs(T.target(r[2]))
    N=lambda x:(lambda s:s if not s.startswith(('b','j')) or s.startswith('jr') else s.split(' . ')[0])(d(x))
    A=[N(T.F.masked(x,False)) for x in t];B=[N(T.F.masked(w,q))+('@' if q else '') for w,q in fs[r[2]]]
    M=[('lui*' if x.startswith('lui') else x) for x in A]
    print('=====',r)
    def m(x): return x.split(', ')[0].split(' ')[0]
    A2=[x for x in A];B2=[]
    for q in B:B2.append(q)
    sm=difflib.SequenceMatcher(None,[x.split(' 0x9')[0] if x.startswith('lui') else x for x in A],[x[:-1] if x.endswith('@') else x for x in B],autojunk=False); c=0
    for tg,i1,i2,j1,j2 in sm.get_opcodes():
        if tg=='equal': continue
        if i2-i1==j2-j1 and all(y.endswith('@') and x.split(' ')[0]==y.split(' ')[0] for x,y in zip(A[i1:i2],B[j1:j2])): continue
        c+=1
        if c<30: print('  %03X %s\n     -> %s'%(4*i1,' | '.join(A[i1:i2])[:330],' | '.join(B[j1:j2])[:330]))
