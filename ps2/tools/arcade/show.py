# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys; sys.path[:0]=['/tmp/x']; a_=sys.argv[1:]; sys.argv=['x']
import tune as T, rabbitizer, difflib
def d(w): return ' '.join(rabbitizer.Instruction(w,vram=0,category=rabbitizer.InstrCategory.R5900).disassemble().split())
b=a_[0]; src=open('/tmp/x/tuned/%s.c'%b).read(); ch=T.PT.chunks(src); fs=T.comp(src,'sh')
for n in a_[1:]:
    s=next(s for k,m,s in ch if k=='func' and m==n); a=T.target(n)
    print('=====',n,hex(a)); 
    if len(s)<2500: print(s.strip())
    A=[d(T.F.masked(x,False)) for x in T.theirs(a)]; B=[d(T.F.masked(w,r))+('   @' if r else '') for w,r in fs[n]]
    sm=difflib.SequenceMatcher(None,[x.split(' ')[0] if '@' in y else x for x,y in zip(A,A)],[y for y in B],autojunk=False)
    for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,A,[y.replace('   @','') for y in B],autojunk=False).get_opcodes():
        if t=='equal': continue
        if i2-i1==j2-j1 and all('@' in y and x.split(' ')[0]==y.split(' ')[0] for x,y in zip(A[i1:i2],B[j1:j2])): continue
        print('  ps2 %03X: %s\n   aw    : %s'%(4*i1,' | '.join(A[i1:i2])[:260],' | '.join(B[j1:j2])[:260]))
