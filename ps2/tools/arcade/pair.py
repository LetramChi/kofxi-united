# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""pairs each arcade function (compiled with mwccps2) with the PS2 function it is most like"""
import sys,os,glob,struct,collections,math,json,difflib,pickle
sys.path.insert(0,'/home/claude/kofxi-ps2/tools'); os.chdir('/home/claude/kofxi-ps2')
import fmatch as F
data=open(F.ELF,'rb').read()
SNK=[(0x12E830,0x1A5908),(0x1A7B70,0x1A7EB8),(0x203C50,0x20ED00),(0x2FD030,0x3583B8)]
names=F.names(); byaddr={v:k for k,v in names.items()}
def tok(w,rel=False,ps2=False):
    op=w>>26
    if op in(2,3): return ('j',op)
    if op==0: return ('r',w&63,(w>>6)&31) if w&63 in(0,2,3,0x38,0x3A,0x3B,0x3C,0x3E,0x3F) else ('r',w&63)
    if op==1: return ('b',op,(w>>16)&31)
    if op in(4,5,6,7,0x14,0x15,0x16,0x17): return ('b',op&0xF)
    if op==0x11: return ('f',(w>>21)&31,w&63)
    if op==0x0F: return ('lui',) if rel or 0x0035<=(w&0xFFFF)<=0x1E0 else ('lui',w&0xFFFF)
    rs=(w>>21)&31
    if rs==29 : return ('sp',op)
    imm=w&0xFFFF
    if rel: return ('i',op)
    return ('i',op,imm)
def feats(t):
    c=collections.Counter()
    for a in t:
        if a[0]=='i' and len(a)>2 and a[2] not in(0,1): c[a]+=1
        if a[0]=='lui' and len(a)>1: c[a]+=1
    for a,b in zip(t,t[1:]): c[(a,b)]+=1
    return c
ps={}
prev=None
for l in list(open('build/census.tsv'))[1:]:
    r=l.rstrip('\n').split('\t'); a=int(r[0],16); n=int(r[2],16)
    if not any(x<=a<y for x,y in SNK): continue
    ws=struct.unpack_from('<%dI'%(n//4),data,a-0xFFF00)
    # %lo immediates: a load/addiu whose base came from a lui of a data page -> treat as relocated
    hi=set(); t=[]
    for w in ws:
        op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31
        if op==0xF and 0x35<=(w&0xFFFF)<=0x1E0: hi.add(rt); t.append(tok(w,True)); continue
        rel= rs in hi and (op==9 or op>=0x20 or op==0x1E or op==0x1F or op==0x37 or op==0x3F)
        t.append(tok(w,rel))
        if op in(9,0x23) and rs in hi and rt in hi and op==9: hi.discard(rt)
        elif rt in hi and op!=0 and op not in(4,5,0x14,0x15,0x28,0x29,0x2B): hi.discard(rt)
    ps[a]=(t,n,[int(c,16) for c in (r[5].split() if len(r)>5 else [])])
aw={}
for o in sorted(glob.glob('/tmp/x/aw/*.c.o')):
    f=os.path.basename(o)[:-4]
    for n,ws in F.functions(o).items():
        ws=[w for w in ws]
        while ws and ws[-1][0]==0 and len(ws)>2 and ws[-2][0]>>26!=0: ws.pop()
        aw[n]=(f,[tok(w,r) for w,r in ws],len(ws)*4)
print(len(ps),'ps2',len(aw),'arcade')
df=collections.Counter(); PF={a:feats(v[0]) for a,v in ps.items()}
for c in PF.values(): df.update(c.keys())
N=len(PF); idf={k:math.log(N/v) for k,v in df.items()}
inv=collections.defaultdict(list)
norm={}
for a,c in PF.items():
    norm[a]=math.sqrt(sum((min(x,4)*idf[k])**2 for k,x in c.items())) or 1
    for k,x in c.items():
        if df[k]<400: inv[k].append((a,min(x,4)*idf[k]))
out={}
for n,(f,t,size) in aw.items():
    c=feats(t); s=collections.Counter(); nn=math.sqrt(sum((min(x,4)*idf.get(k,math.log(N)))**2 for k,x in c.items())) or 1
    for k,x in c.items():
        if k in inv:
            for a,v in inv[k]: s[a]+=v*min(x,4)*idf[k]
    top=[]
    for a,v in s.most_common(12):
        r=difflib.SequenceMatcher(None,t,ps[a][0],autojunk=False).ratio(); top.append((round(r,3),a))
    top.sort(reverse=True); out[n]=(f,size,top[:4])
pickle.dump((out,{a:(v[1],v[2]) for a,v in ps.items()}),open('/tmp/x/pair.pkl','wb'))
b=collections.Counter()
for f,size,top in out.values():
    if top: b[int(top[0][0]*10)]+=1
print(sorted(b.items()))
