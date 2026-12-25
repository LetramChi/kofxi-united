# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""names the PS2 code calls where the arcade's calls X, from pairs that are only alike"""
import pickle,sys,os,collections,struct,glob,difflib
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']; os.chdir('/home/claude/kofxi-ps2')
import elf,fmatch as F
M=pickle.load(open('/tmp/x/map.pkl','rb')); res=pickle.load(open('/tmp/x/exact.pkl','rb')); out,ps=pickle.load(open('/tmp/x/pair.pkl','rb')); data=open(F.ELF,'rb').read()
def t(w):
    op=w>>26
    if op in(2,3): return ('j',op)
    if op==0: return ('r',w&63,(w>>6)&31)
    if op==1: return ('b',(w>>16)&31)
    if op in(4,5,6,7,20,21,22,23): return ('b',op&15)
    if op==0x11: return ('f',w&63,(w>>21)&31)
    return ('i',op)
V=collections.defaultdict(collections.Counter)
for o in glob.glob('/tmp/x/aw/[a-z]*.c.o'):
    fn,D,S=elf.load(o)
    for n,(w,rel,_) in fn.items():
        if n in M['done']: continue
        v=res.get(n)
        if not v: continue
        a=M['pinned'].get(n) or (v[2] if v[3]>.7 else None)
        if a not in ps: continue
        R={x[0]//4:S[x[2]][0] for x in rel if x[1]==4}
        P=struct.unpack_from('<%dI'%(ps[a][0]//4),data,a-0xFFF00)
        for i,j,k in difflib.SequenceMatcher(None,[t(x) for x in w],[t(x) for x in P],autojunk=False).get_matching_blocks():
            if k<4: continue
            for q in range(k):
                if i+q in R and P[j+q]>>26 in(2,3): V[R[i+q]][(P[j+q]&0x3FFFFFF)<<2]+=1
soft={}
for s,c in V.items():
    if s in M['pinned'] or s in M['amap']: continue
    a,k=c.most_common(1)[0]; tot=sum(c.values())
    if k/tot>=.6: soft[s]=(a,k,tot)
pickle.dump(soft,open('/tmp/x/soft.pkl','wb'))
print(len(soft)); print(' '.join('%s=%X(%d/%d)'%(s,a,k,t) for s,(a,k,t) in sorted(soft.items(),key=lambda x:-x[1][1]) if s[:2]!='f_' or k>1)[:3500])
