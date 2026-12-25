# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""fourth tuner: a type changed along the way a value goes: parameter, argument, local, result, in every file at once"""
import sys,re,os,glob,time,collections;sys.path[:0]=['/tmp/x'];args=sys.argv[1:];sys.argv=['x']
import tune2 as T2, tune as T
from concurrent.futures import ThreadPoolExecutor
PT=T.PT;bare=T.bare
B=[os.path.basename(p)[:-2] for p in sorted(glob.glob('/tmp/x/tuned/*.c'))]
CH={b:PT.chunks(open('/tmp/x/tuned/%s.c'%b).read()) for b in B}
J=lambda c:''.join(x[2] for x in c)
TT={}
for b in B:
    t={n:T.target(n) for k,n,s in CH[b] if k=='func' and T.target(n)}; own={}
    for n,a in sorted(t.items(),key=lambda x:(x[0] not in T.M['amap'],x[0] not in T.M['pinned'])): own.setdefault(a,n)
    TT[b]={n:a for a,n in own.items()}
TYQ='unsigned char|unsigned short|unsigned int|char|short|int'
def score(b,c,tag=''): return T.scores(J(c),TT[b],'f'+tag+b) if TT[b] else {}
with ThreadPoolExecutor(3) as ex: SC=dict(zip(B,ex.map(lambda b:score(b,CH[b]),B)))
CH={b:c for b,c in CH.items() if SC[b] is not None}
print('files',len(CH),'matching',sum(v==0 for b in CH for v in SC[b].values()),flush=True)
WHERE=collections.defaultdict(set); 
for b in CH:
    for k,n,s in CH[b]:
        if k in('func','proto'): WHERE[n].add(b)
DEF=set(n for b in CH for k,n,s in CH[b] if k=='func')
def args_of(b,i):
    j=T.bal(b,i); out=[];d=0;st=i+1
    for p in range(i+1,j+1):
        c=b[p]
        if c in '([':d+=1
        elif c in ')]' and p<j:d-=1
        elif (c==',' and d==0) or p==j: out.append(b[st:p].strip()); st=p+1
    return out
def graph():
    E=collections.defaultdict(set)
    for b in CH:
        for k,n,s in CH[b]:
            if k!='func': continue
            t=bare(s); h=t.index('{'); node={}
            for q,(x,y) in enumerate(T2.params(s)):
                m=re.search(r'(%s)\s+(\w+)$'%TYQ,t[x:y].strip())
                if m: node[m.group(2)]=('P',n,q)
            for m in re.finditer(r'\n\s+(?:%s) (\w+)(?=\s*[;=])'%TYQ,t[h:]): node[m.group(1)]=('L',b,n,m.group(1))
            for m in re.finditer(r'\b(\w+)\s*\(',t[h:]):
                if m.group(1) not in WHERE: continue
                for q,a in enumerate(args_of(t,h+m.end()-1)):
                    a=re.sub(r'^\((?:%s)\)\s*'%TYQ,'',a)
                    if a in node: E[node[a]].add(('P',m.group(1),q)); E[('P',m.group(1),q)].add(node[a])
                    else: E[('A',b,n)].add(('P',m.group(1),q))
            for m in re.finditer(r'\b(\w+) = (\w+)(\(|;)',t[h:]):
                if m.group(1) in node:
                    if m.group(3)==';' and m.group(2) in node: x=node[m.group(2)]
                    elif m.group(3)=='(' and m.group(2) in WHERE: x=('R',m.group(2))
                    else: continue
                    E[node[m.group(1)]].add(x); E[x].add(node[m.group(1)])
            for m in re.finditer(r'\breturn (\w+);',t[h:]):
                if m.group(1) in node: E[node[m.group(1)]].add(('R',n)); E[('R',n)].add(node[m.group(1)])
            for v in node.values(): E[('A',b,n)].add(v)
            E[('A',b,n)].add(('R',n))
    return E
def sub(s,m,t): return s[:m.start(1)]+t+s[m.end(1):]
def apply(nodes,t):
    new={}
    for z in nodes:
        fs=[z[1]] if z[0]=='L' else WHERE[z[1]]
        for b in fs:
            if b not in CH: return None
            c=new.get(b) or [list(x) for x in CH[b]]; new[b]=c
            for x in c:
                if z[0]=='L':
                    if x[0]=='func' and x[1]==z[2]:
                        m=re.compile(r'\n\s+(%s)(?= %s\s*[;=])'%(TYQ,z[3])).search(bare(x[2]))
                        if m: x[2]=sub(x[2],m,t)
                elif x[1]==z[1] and x[0] in('func','proto'):
                    if z[0]=='R': m=re.compile(r'\s*(?:static |extern )*(%s)(?=\s+\w+\s*\()'%TYQ).match(bare(x[2]))
                    else:
                        P=T2.params(x[2]); m=None
                        if z[2]<len(P): m=re.compile(r'\s*(%s)(?=\s*(?:\w+\s*)?$)'%TYQ).match(bare(x[2])[:P[z[2]][1]],P[z[2]][0])
                    if m: x[2]=sub(x[2],m,t)
    return {b:c for b,c in new.items() if J(c)!=J(CH[b])}
cap=lambda v:min(v,40)
def try_(nodes,t):
    global N
    new=apply(nodes,t)
    if not new or len(new)>14: return False
    key=hash(tuple(sorted((b,J(c)) for b,c in new.items())))
    if key in seen: return False
    seen.add(key); N+=1; g=0;w=0;r={}
    for b in sorted(new,key=lambda b:-sum(1 for z in nodes if len(z)>3 and z[1]==b)):
        s=score(b,new[b]); 
        if s is None or any(SC[b][x]==0 and s[x] for x in s): return False
        r[b]=s; w+=sum(v==0 for v in s.values())-sum(v==0 for v in SC[b].values()); g+=sum(map(cap,s.values()))-sum(map(cap,SC[b].values()))
    if w>0 or (w==0 and g<0):
        for b in r: SC[b]=r[b];CH[b]=new[b]; open('/tmp/x/tuned/%s.c'%b,'w').write(J(CH[b]))
        if w: print('+%d'%w,t,nodes[:6],round(time.time()-t0),flush=True)
        return True
    return False
seen=set();N=0;t0=time.time();LIM=float(args[0]) if args else 1500; MAXD=int(args[1]) if len(args)>1 else 12
for rnd in range(2):
    E=graph(); ch_=0
    jobs=sorted((v,b,n) for b in CH for n,v in SC[b].items() if 0<v<=MAXD)
    print('round',rnd,len(jobs),flush=True)
    for v,b,n in jobs:
        if time.time()-t0>LIM: break
        if not SC[b].get(n): continue
        for z in sorted(E.get(('A',b,n),())):
            if not SC[b].get(n): break
            if z[0]!='L' and len(WHERE[z[1]])>14: continue
            rad=[[z]]; S_={z}; fr=[z]
            for _ in range(3):
                fr=[y for x in fr for y in E.get(x,()) if y not in S_ and y[0]!='A']; fr=list(dict.fromkeys(fr))
                if not fr or len(S_)+len(fr)>14: break
                S_|=set(fr); rad.append(sorted(S_))
            for nodes in rad:
                for t in('unsigned short','short','unsigned char','char','int'):
                    if try_(nodes,t): ch_+=1
                    if not SC[b].get(n): break
    if not ch_ or time.time()-t0>LIM: break
print('tries',N,'matching',sum(v==0 for b in CH for v in SC[b].values()),round(time.time()-t0))
