# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""third tuner: two or three changes of type at once (callee's prototype, field, variable, local)"""
import sys,re,os,time,itertools; sys.path[:0]=['/tmp/x']; args=sys.argv[1:]; sys.argv=['x']
import tune2 as T2, tune as T
from concurrent.futures import ProcessPoolExecutor
PT=T.PT; bare=T.bare
TYR=re.compile(r'\b(unsigned char|unsigned short|unsigned int|char|short|int)\b(?=\s*\**\s*(\w*)\s*[;,)\[=]|\s+\w+\s*\()')
MAXD=int(os.environ.get('MAXD','6'))
def paramcasts(s):
    """a parameter's type changed, its old one cast wherever it is used"""
    b=bare(s); h=b.index('{')
    for m in re.finditer(r'\b(unsigned char|unsigned short|char|short|int) (\w+)(?=\s*[,)=;])',b):
        if b[max(0,m.start()-9):m.start()].endswith('unsigned '): continue
        v=m.group(2); body=re.sub(r'(?<![\w.>])%s\b(?!\s*(=(?!=)|[-+|&]=|\+\+|--))'%v,'(%s)%s'%(m.group(1),v),s[max(h,m.end()):])
        for t in T2.KT[:5]:
            if t!=m.group(1): yield s[:m.start(1)]+t+s[m.end(1):max(h,m.end())]+body
def casted(s):
    """the parameters as they are typed now, each cast to another type wherever used"""
    b=bare(s); h=b.index('{')
    for m in re.finditer(r'\b(unsigned char|unsigned short|char|short|int) (\w+)(?=\s*[,)])',b[:h]):
        v=m.group(2)
        for t in T2.KT[:5]:
            if t!=m.group(1): yield s[:h]+re.sub(r'(?<![\w.>])%s\b(?!\s*(=(?!=)|[-+|&]=|\+\+|--))'%v,'(%s)%s'%(t,v),s[h:])
def repair(ch,broke,Tt,base,bud):
    J=lambda c:''.join(x[2] for x in c)
    for n in broke:
        i=next(q for q,(k,m,s) in enumerate(ch) if k=='func' and m==n); t0=time.time(); ok=False
        def sc1(s):
            c=[list(z) for z in ch[:i+1]]; c[i][2]=s
            hd=' '.join(bare(s)[:bare(s).index('{')].split())
            fs=T.comp(J(c),base+'r'); return T.dist(Tt[n],fs[n]) if fs and n in fs else 9999
        cur=ch[i][2]; best=sc1(cur)
        for depth in range(3):
            imp=None
            for s2 in itertools.chain(casted(cur),paramcasts(cur),T.edits(cur)):
                if time.time()-t0>bud: break
                d=sc1(s2)
                if d<best: best=d; imp=s2
                if d==0: break
            if imp: cur=imp
            if best==0 or not imp: break
        if best: return None
        ch=[list(z) for z in ch]; ch[i][2]=cur
        b=bare(cur); hd=' '.join(b[:b.index('{')].split())
    return ch
def job(x):
    base,bud=x; p='/tmp/x/tuned/%s.c'%base
    ch=PT.chunks(open(p).read()); J=lambda c:''.join(x[2] for x in c)
    Tt={n:T.target(n) for k,n,s in ch if k=='func' and T.target(n)}
    own={}
    for n,a in sorted(Tt.items(),key=lambda x:(x[0] not in T.M['amap'],x[0] not in T.M['pinned'])): own.setdefault(a,n)
    Tt={n:a for a,n in own.items()}
    if not Tt: return base,0,0,[]
    sc=T.scores(J(ch),Tt,base+'p')
    if sc is None: return base,-1,0,[]
    ok0=sum(v==0 for v in sc.values()); lost=[]
    cap=lambda v:min(v,60)
    for n in sorted([n for n in sc if 0<sc[n]<=MAXD],key=lambda n:sc[n]):
        if sc[n]==0: continue
        i=next(q for q,(k,m,s) in enumerate(ch) if k=='func' and m==n); ids=set(re.findall(r'\w+',bare(ch[i][2])))
        # the file reduced to this function
        red=[]
        for q,(k,m,s) in enumerate(ch):
            if k=='func' and q!=i:
                b=bare(s); hd=' '.join(b[:b.index('{')].split()).replace('static ',''); red.append(['proto',m,hd+';\n']) if q<i else None
            elif q>i: break
            elif k=='data' and '=' in s and not re.search(r'\{[^}]*\bf_8C',s): red.append([k,m,PT.declof(s)])
            else: red.append([k,m,s])
        me=len(red)-1
        # places: (chunk, start, end, alternatives)
        def places(red):
            out=[]
            for q,(k,m,s) in enumerate(red):
                b=bare(s)
                if q==me:
                    h=b.index('{')
                    for x in TYR.finditer(b):
                        if b[max(0,x.start()-9):x.start()].endswith('unsigned '): continue
                        for t in T2.KT:
                            if t!=x.group(1): out.append((q,x.start(),x.end(),t))
                    continue
                if k not in('type','data','decl','proto'): continue
                if k!='type' and m not in ids: continue
                for x in TYR.finditer(b):
                    if k=='type' and x.group(2) not in ids: continue
                    al=T2.KT if k=='proto' else [T.SGN[x.group(1)]]
                    for t in al:
                        if t!=x.group(1): out.append((q,x.start(),x.end(),t))
            return out
        def ap(red,es):
            r=[list(z) for z in red]
            for q,a,b,t in sorted(es,key=lambda e:(e[0],-e[1])): r[q][2]=r[q][2][:a]+t+r[q][2][b:]
            return r
        def score(es):
            fs=T.comp(J(ap(red,es)),base+'p1')
            return T.dist(Tt[n],fs[n]) if fs and n in fs else 9999
        t0=time.time(); d0=score([]); 
        if d0>99: continue
        P=places(red); S=[]
        for e in P:
            d=score([e]); S.append((d,e))
            if d==0 or time.time()-t0>bud: break
        S.sort(key=lambda z:z[0]); 
        cand=[(d,[e]) for d,e in S if d<d0]
        if not(S and S[0][0]==0):
            good=[e for d,e in S if d<=d0+2][:60]
            seen=0
            for r in (2,3):
                hit=False
                for c in itertools.combinations(good if r==2 else good[:14],r):
                    if len({(e[0],e[1]) for e in c})<r: continue
                    if time.time()-t0>bud: break
                    d=score(c)
                    if d<d0: cand.append((d,list(c)))
                    if d==0: hit=True;break
                if hit: break
        cand.sort(key=lambda z:(z[0],len(z[1])))
        done=False
        for d,es in cand[:6]:
            c2=[list(z) for z in ch]; good=True
            for q,a,b,t in sorted(es,key=lambda e:(e[0],-e[1])):
                k,m,s=red[q]
                if q==me: c2[i][2]=c2[i][2][:a]+t+c2[i][2][b:]; continue
                # the chunk of the file it came from: same kind and text, or a function whose head it is
                src=[z for z,(k2,m2,s2) in enumerate(ch) if m2==m and k2 in(k,'func') ]
                nth=len(TYR.findall(bare(s)[:a]))
                for z in src:
                    b2=bare(c2[z][2]); xs=[x for x in TYR.finditer(b2)]
                    if nth<len(xs): x=xs[nth]; c2[z][2]=c2[z][2][:x.start()]+t+c2[z][2][x.end():]
            new=T.scores(J(c2),Tt,base+'p')
            if new is None: continue
            broke=[x for x in sc if sc[x]==0 and new[x]]
            if broke:
                if len(broke)>5 or new[n]: continue
                c2=repair(c2,broke,Tt,base,bud*2)
                if c2 is None: continue
                new=T.scores(J(c2),Tt,base+'p')
                if new is None or any(sc[x]==0 and new[x] for x in sc): continue
            z=lambda v:(-sum(x==0 for x in v.values()),sum(map(cap,v.values())))
            if z(new)<z(sc): ch,sc=c2,new; done=True; break
        if not done and cand and cand[0][0]==0: lost.append((n,[(red[q][1],red[q][2][a:b],t) for q,a,b,t in cand[0][1]]))
    open(p,'w').write(J(ch))
    return base,ok0,sum(v==0 for v in sc.values()),lost
if __name__=='__main__':
    bud=float(args[0]); names=args[1:] or [f[:-2] for f in os.listdir('/tmp/x/tuned')]
    names.sort(key=lambda b:-os.path.getsize('/tmp/x/tuned/%s.c'%b))
    a=b=0
    with ProcessPoolExecutor(2) as ex:
        for r in ex.map(job,[(n,bud) for n in names]):
            print(*r,flush=True) if r[1]!=r[2] or r[3] else None; a+=max(0,r[1]); b+=r[2]
    print('TOTAL',a,'->',b)
