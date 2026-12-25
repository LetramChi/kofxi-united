# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys,os,glob,pickle,collections,struct
sys.path.insert(0,'/home/claude/kofxi-ps2/tools'); os.chdir('/home/claude/kofxi-ps2')
import fmatch as F
data=open(F.ELF,'rb').read()
out,ps=pickle.load(open('/tmp/x/pair.pkl','rb'))
W={}
for o in glob.glob('/tmp/x/aw/*.c.o'): W.update(F.functions(o))
units=[l.split() for l in open('config/units.txt') if l[0]!='#' and l.strip()]
hand=[(int(u[1],16),int(u[2],16)) for u in units if '/game/' in u[0]]; allu=[(int(u[1],16),int(u[2],16)) for u in units]
res={}; near=collections.Counter(); by=collections.defaultdict(lambda:[0,0,0])
for n,(f,size,top) in out.items():
    best=None
    for r,a in top:
        code=ps[a][0]; ws=W[n]
        while code>8 and data[a-0xFFF00+code-4:a-0xFFF00+code]==bytes(4) and data[a-0xFFF00+code-8:a-0xFFF00+code-4]!=b'\x08\x00\xe0\x03' and data[a-0xFFF00+code-5]>>2!=2 and data[a-0xFFF00+code-6:a-0xFFF00+code-4]!=b'\x00\x10': code-=4
        k=len(ws)
        while k>2 and ws[k-1][0]==0 and k*4>code: k-=1
        if k*4!=code: d=999
        else: d=len(F.compare(data,a,ws[:k])[0])
        if best is None or d<best[0]: best=(d,a,r)
    by[f][0]+=1
    if best:
        res[n]=(f,)+best; near[min(best[0],20) if best[0]<999 else 999]+=1
        if best[0]==0: by[f][1]+=1
        elif best[2]>.8: by[f][2]+=1
pickle.dump(res,open('/tmp/x/exact.pkl','wb'))

print('exact',sum(v[1]==0 for v in res.values()))
