# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys;sys.path[:0]=['/tmp/x'];sys.argv=['x']
import tune as T,difflib,rabbitizer
def d(w): return ' '.join(rabbitizer.Instruction(w,vram=0,category=rabbitizer.InstrCategory.R5900).disassemble().split())
def vv(b,n,f,mx=14):
    p='/tmp/x/tuned/%s.c'%b; s=open(p).read()
    for k,m,x in T.PT.chunks(s):
        if k=='func' and m==n: s=s.replace(x,f(x))
    fs=T.comp(s,'vv'); 
    if not fs: print(n,'nocompile'); return
    N=lambda x:(lambda s:s if not s.startswith(('b','j')) or s.startswith('jr') else s.split(' . ')[0])(d(x))
    A=[N(T.F.masked(x,False)) for x in T.theirs(T.target(n))];B=[N(T.F.masked(w,q))+('@' if q else '') for w,q in fs[n]]
    print('== vv',n,T.dist(T.target(n),fs[n])); c=0
    for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,[x.rstrip('@') for x in B],autojunk=False).get_opcodes():
        if tg=='equal': continue
        if i2-i1==j2-j1 and all(y.endswith('@') and x.split(' ')[0]==y.split(' ')[0] for x,y in zip(A[i1:i2],B[j1:j2])): continue
        c+=1
        if c<mx: print('  %03X %s\n     -> %s'%(4*i1,' | '.join(A[i1:i2])[:260],' | '.join(B[j1:j2])[:260]))
