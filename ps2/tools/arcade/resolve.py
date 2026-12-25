# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys,os,glob,struct,collections,pickle,bisect
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']; os.chdir('/home/claude/kofxi-ps2')
import elf, fmatch as F
data=open(F.ELF,'rb').read()
SNK=[(0x12E830,0x1A5908),(0x1A7B70,0x1A7EB8),(0x203C50,0x20ED00),(0x2FD030,0x3583B8)]
def W(a): return struct.unpack_from('<I',data,a-0xFFF00)[0]
sx=lambda v:(v&0xFFFF)-((v&0x8000)<<1)
P={}
for l in list(open('build/census.tsv'))[1:]:
    r=l.rstrip('\n').split('\t'); a=int(r[0],16)
    P[a]=int(r[2],16)
    if 0x12E830<=a<0x3583B8:   # padding after the last return is not code
        while P[a]>8 and W(a+P[a]-4)==0 and W(a+P[a]-8)!=0x03E00008 and W(a+P[a]-8)>>26!=2 and W(a+P[a]-8)>>16!=0x1000: P[a]-=4
SP={a:n for a,n in P.items() if any(x<=a<y for x,y in SNK)}
bysize=collections.defaultdict(list)
for a,n in SP.items(): bysize[n].append(a)
AF={}; order={}; DATA={}
for o in sorted(glob.glob('/tmp/x/aw/*.c.o')):
    f=os.path.basename(o)[:-4]; fn,D,S=elf.load(o)
    names=[]
    for i,(n,b,l,rel,bind) in D.items():
        if n and not n.startswith('@') and any(t==2 for _,t,_,_ in rel): DATA[n]=(b,l,[(o_,S[x][0]) for o_,t,x,_ in rel if t==2])
    for n,(w,rel,bind) in fn.items():
        w=list(w)
        rm={x[0]//4 for x in rel}
        AF[n]=dict(f=f,w=w,rel=[(o_,t,S[s][0] or None,s,S[s][4]) for o_,t,s,_ in rel],rm=rm,bind=bind); names.append(n)
    order[f]=names
def trim(w,size):
    k=len(w)
    while k>2 and w[k-1]==0 and k*4>size: k-=1
    return k
def mm(w,i,rm):
    return w&0xFC000000 if w>>26 in(2,3) else (w&0xFFFF0000 if i in rm else w)
idx=collections.defaultdict(list)
def cand(n):
    d=AF[n]; w=d['w']; out=[]
    sizes={len(w)*4}; k=len(w)
    while k>2 and w[k-1]==0: k-=1; sizes.add(k*4)
    for s in sizes:
        for a in bysize.get(s,[]):
            if all(mm(W(a+4*i),i,d['rm'])==mm(w[i],i,d['rm']) for i in range(s//4)): out.append(a)
    return out
C={n:cand(n) for n in AF}
def refs(n,a):
    """symbol -> address said by the PS2 code at a; None if it contradicts itself"""
    d=AF[n]; out={}; hi={}
    for o,t,s,si,sec in d['rel']:
        w=W(a+o); mine=d['w'][o//4]
        if t==4: v=(w&0x3FFFFFF)<<2; v-= (mine&0x3FFFFFF)<<2
        elif t==5: hi.setdefault((s,si),[]).append((w&0xFFFF,mine&0xFFFF)); continue
        elif t==6:
            H=hi.get((s,si))
            if not H: continue
            # the pair whose sum is consistent
            vs={(h<<16)+sx(w)-((mh<<16)+sx(mine)) for h,mh in H}
            key=(s,si); prev=out.get(key)
            v=prev if prev in vs else sorted(vs)[0]
            if len(vs)>1 and prev is None: v=('?',tuple(vs))
        else: continue
        key=(s,si)
        if key in out and out[key]!=v:
            if isinstance(out[key],tuple) and not isinstance(v,tuple) and v in out[key][1]: pass
            elif isinstance(v,tuple): continue
            else: return None
        out[key]=v
    return {k:v for k,v in out.items() if not isinstance(v,tuple)}
amap={}   # arcade symbol (global) -> ps2 address
votes=collections.defaultdict(collections.Counter)
done=set(); tabs=set()
def tables():
    c=0
    for n,(b,l,rel) in DATA.items():
        if n in tabs or n not in votes: continue
        a=votes[n].most_common(1)[0][0]; at=a-0xFFF00
        if at<0 or at+l>len(data): continue
        rw={o for o,_ in rel}; ok=all(b[i]==data[at+i] for i in range(l) if i//4*4 not in rw)
        tg=[(x,W(a+o)-struct.unpack_from('<I',b,o)[0]) for o,x in rel]
        if not ok or not all(0x100000<=v<0x1E00000 or v==0 for _,v in tg): continue
        if sum(v in SP for x,v in tg if x in AF)<sum(x in AF for x,_ in tg)*.8: continue
        tabs.add(n); c+=1
        for x,v in tg:
            if x and not x.startswith('@'): votes[x][v]+=1
    return c
def accept(n,a):
    r=refs(n,a)
    if r is None: return False
    amap[n]=a; done.add(n)
    for (s,si),v in r.items():
        if s and s!=n and not s.startswith('@') and '$' not in s: votes[s][v]+=1
    return True
for n,c in C.items():
    if len(c)==1 and len(AF[n]['w'])>=8: accept(n,c[0])
for rnd in range(12):
    ch=0; tb=tables()
    for n,c in C.items():
        if n in done or not c: continue
        v=votes.get(n)
        if v:
            a=v.most_common(1)[0][0]
            if a in c and accept(n,a): ch+=1; continue
        good=[]
        for a in c:
            r=refs(n,a)
            if r is None: continue
            bad=sum(1 for (s,_),x in r.items() if s in votes and votes[s].most_common(1)[0][0]!=x); ok=sum(1 for (s,_),x in r.items() if s in votes and votes[s].most_common(1)[0][0]==x)
            if not bad: good.append((ok,a))
        if len(good)==1 and (good[0][0] or len(c)==1): ch+=accept(n,good[0][1]); continue
        # neighbours in the file
        L=order[AF[n]['f']]; i=L.index(n)
        p=next((amap[L[j]] for j in range(i-1,-1,-1) if L[j] in amap),None); q=next((amap[L[j]] for j in range(i+1,len(L)) if L[j] in amap),None)
        if p and q and p<q:
            g=[a for _,a in good if p<a<q]
            if len(g)==1: ch+=accept(n,g[0])
    print('round',rnd,'accepted',ch,'tables',tb,'total',len(done))
    if not ch and not tb: break
for rnd in range(6):
    ch=0
    for n in list(done):
        v=votes.get(n)
        if not v: continue
        a=v.most_common(1)[0][0]
        if a!=amap[n] and a in C[n]:
            for (s,si),x in (refs(n,amap[n]) or {}).items():
                if s in votes: votes[s][x]-=1
            accept(n,a); ch+=1
    # two arcade functions on one address: the one callers do not confirm looks for another
    byA=collections.defaultdict(list)
    for n in done: byA[amap[n]].append(n)
    for a,L in byA.items():
        if len(L)<2: continue
        sure=[n for n in L if votes.get(n) and votes[n][a]>0]
        for n in L:
            if n in sure or not sure: continue
            alt=[x for x in C[n] if x not in byA]
            if len(alt)>=1 and len(C[n])>1:
                for (s,si),x in (refs(n,a) or {}).items():
                    if s in votes: votes[s][x]-=1
                accept(n,alt[0]); ch+=1; break
    for s in list(votes):
        votes[s]=+votes[s]
        if not votes[s]: del votes[s]
    print('fix',ch)
    if not ch: break
got=set(amap.values()); late=0
for n,c in C.items():   # the same code, but its references do not agree with each other: port.py looks into it
    if n not in done and len(c)==1 and len(AF[n]['w'])>=12 and c[0] not in got: amap[n]=c[0]; got.add(c[0]); late+=1
# copies: as many of them on both sides, in the same order
grp=collections.defaultdict(list)
for f,L in order.items():
    for n in L:
        if n not in done and n not in amap and len(C[n])>1 and len(AF[n]['w'])>=12: grp[tuple(sorted(C[n]))].append(n)
for c,L in grp.items():
    free=[a for a in c if a not in got]
    if len(L)==len(free) or len(free)==1:
        for n,a in zip(L,free): amap[n]=a; got.add(a); late+=1
for n,a in amap.items():
    for (s_,si),x in (refs(n,a) or {}).items():
        if s_ and s_ not in votes and not s_.startswith('@') and '$' not in s_: votes[s_][x]+=1
print('late',late)
conf=[(s,dict(v)) for s,v in votes.items() if len(v)>1]
print('exact with an address',len(done),'distinct',len({amap[n] for n in done}),'conflicting symbols',len(conf),conf[:5])
pinned={s:v.most_common(1)[0][0] for s,v in votes.items()}
SOFT={}
if os.path.exists('/tmp/x/soft.pkl'):
    taken=set(amap.values())|set(pinned.values())
    for s,(a,k,t_) in pickle.load(open('/tmp/x/soft.pkl','rb')).items():
        if s in pinned or s in amap: continue
        lib=s[:2]!='f_'
        if (k>=2 and k/t_>=.75 or k==t_ and not lib) and a in P and a not in taken: pinned[s]=a; taken.add(a); SOFT[s]=a
print('soft',len(SOFT))
fnp=[s for s in pinned if s in AF and s not in done]
print('functions pinned by callers though not exact',len(fnp),'data symbols',sum(s not in AF for s in pinned))
u=[n for n in C if C[n] and n not in done]; print('exact but ambiguous',len(u),collections.Counter(len(AF[n]['w'])*4 for n in u).most_common(6))
pickle.dump(dict(amap=amap,pinned=pinned,C=C,order=order,done=done,conf=conf),open('/tmp/x/map.pkl','wb'))
