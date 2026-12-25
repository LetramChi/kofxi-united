# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys,pickle,os,collections,random
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']; os.chdir('/home/claude/kofxi-ps2')
import fmatch as F, rabbitizer, difflib
M=pickle.load(open('/tmp/x/map.pkl','rb')); res=pickle.load(open('/tmp/x/exact.pkl','rb'))
out,ps=pickle.load(open('/tmp/x/pair.pkl','rb')); data=open(F.ELF,'rb').read()
import glob; W={}
for o in glob.glob('/tmp/x/aw/*.c.o'): W.update(F.functions(o))
import struct
def dis(w): 
    s=rabbitizer.Instruction(w,vram=0,category=rabbitizer.InstrCategory.R5900).disassemble(); return ' '.join(s.split())
cl=collections.Counter(); N=[]
for n,v in res.items():
    if n in M['done']: continue
    a=M['pinned'].get(n) or v[2]
    if a not in ps or (v[3]<.8 and n not in M['pinned']): continue
    code=ps[a][0]; ws=W[n]; k=len(ws)
    while k>2 and ws[k-1][0]==0 and k*4>code: k-=1
    A=[dis(F.masked(struct.unpack_from('<I',data,a-0xFFF00+4*i)[0],False)) for i in range(code//4)]; B=[dis(F.masked(w,r)) for w,r in ws[:k]]
    N.append((n,a,code,k*4,A,B))
print(len(N),sum(x[2] for x in N))
random.seed(int(sys.argv[1])); 
for n,a,c,k,A,B in random.sample([x for x in N if x[2]<0x200 and (len(sys.argv)<4 or x[2]==x[3])],int(sys.argv[2])):
    print('=====',n,hex(a),hex(c),hex(k))
    import re
    op=lambda s:re.sub(r'-?0x[0-9A-F]+\(|, -?0x[0-9A-F]+$','',s)
    sm=difflib.SequenceMatcher(None,[x for x in A],[x for x in B],autojunk=False); z=0
    for t,i1,i2,j1,j2 in sm.get_opcodes():
        if t=='equal': continue
        x,y=A[i1:i2],B[j1:j2]
        # drop differences that are only addresses
        if len(x)==len(y) and all(p.split(' ')[0]==q.split(' ')[0] and ('0x0' in q) for p,q in zip(x,y)): continue
        print('  ps2:',' | '.join(x)[:150],'\n   aw:',' | '.join(y)[:150]); z+=1
        if z>=5: break
