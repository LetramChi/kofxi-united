# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""the second tuner over m2c's drafts: same rewrites as for the arcade's C, over the source with C's own type names"""
import sys,re,json,glob,os,time,itertools,random; sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools/draft']; args=sys.argv[1:]; sys.argv=['x']
import tune2 as T2, tune as T
import draft_climb as C, draft_first as A
from concurrent.futures import ProcessPoolExecutor
MAXD=40
MAPT={'s8':'char','u8':'unsigned char','s16':'short','u16':'unsigned short','s32':'int','u32':'unsigned int','f32':'float','s64':'long','u64':'unsigned long'}
BACK=[('unsigned char','u8'),('unsigned short','u16'),('unsigned int','u32'),('unsigned long','u64'),('char','s8'),('short','s16'),('int','s32'),('long','s64'),('float','f32')]
fwd=lambda s:re.sub(r'\b(s8|u8|s16|u16|s32|u32|f32|s64|u64)\b',lambda m:MAPT[m.group(1)],s)
def back(s):
    for a,b in BACK: s=re.sub(r'\b%s\b'%a,b,s)
    return s
def comp(src,tag):
    p='/tmp/x/aw/_d_%s.c'%tag; open(p,'w').write(A.HDR+src); o='/tmp/x/_d_%s.o'%tag
    r=T.subprocess.run(['setarch','x86_64','-R','-L','/home/claude/kofxi-ps2/tools/wibo','./mwccps2.exe','-c']+C.F.DEFAULT_OPTS.split()+[p,'-o',o],cwd=T.fold,capture_output=True,text=True)
    return None if r.returncode else T.F.functions(o)
def job(r):
    a,n,c,src,_=r; src=fwd(src); m=re.search(r'(?m)^[^\n;={}]*\b%s\([^;{]*\) \{'%n,src)
    if not m or not a in T.CSZ: return a,n,c,r[3],9999
    pre,cur=src[:m.start()],src[m.start():]
    def sc(p,s):
        f=comp(p+s,n); return T.dist(a,f[n]) if f and n in f else 9999
    best=sc(pre,cur); d0=best; t0=time.time(); seen=set()
    if best>MAXD: return a,n,c,r[3],best
    def protos(pre):
        for m in re.finditer(r'\b(unsigned char|unsigned short|unsigned int|char|short|int)\b(?=\s*[,);(]|\s+\w+\s*[(;\[])',pre):
            for t in T2.KT:
                if t!=m.group(1): yield pre[:m.start()]+t+pre[m.end():]
    def allv(pre,cur):
        for p in protos(pre): yield p,cur
        for s in T.edits(cur): yield pre,s
        bs=back(pre+cur)
        try:
            for z in C.rewrites(bs,n):
                z=fwd(z); m=re.search(r'(?m)^[^\n;={}]*\b%s\([^;{]*\) \{'%n,z)
                if m: yield z[:m.start()],z[m.start():]
        except Exception: pass
    BUD=float(os.environ.get('BUD','40')); rnd=random.Random(n)
    while best and time.time()-t0<BUD:
        imp=False
        try:
            for p,s in allv(pre,cur):
                h=hash((p,s))
                if h in seen: continue
                seen.add(h); d=sc(p,s)
                if d<best: best,pre,cur,imp=d,p,s,True; break
                if time.time()-t0>BUD: break
        except Exception as e: break
        if not imp: break
    # a few at a time
    if 0<best<=8:
        b0,bp,bc=best,pre,cur
        while best and time.time()-t0<BUD*1.6:
            p,s=bp,bc
            try:
                for _ in range(rnd.choice((1,2,2,3))):
                    v=list(itertools.islice(allv(p,s),0,3000)); 
                    if not v: break
                    p,s=rnd.choice(v)
            except Exception: continue
            h=hash((p,s))
            if h in seen: continue
            seen.add(h); d=sc(p,s)
            if d<best: best,pre,cur=d,p,s; bp,bc,b0=p,s,d
            elif d<=b0 or d<=best+2 and rnd.random()<.05: bp,bc,b0=p,s,d
            elif rnd.random()<.01: bp,bc,b0=pre,cur,best
    return a,n,c,back(pre+cur),best
if __name__=='__main__':
    MAXD=int(args[0]); out=args[1]; best={}
    exec(open('/tmp/x/stats.py').read().split("print('all'")[0].replace("sys.argv=['x']",""))
    have=set(done)
    for f in args[2:]:
        for r in json.load(open(f)):
            if r[0] in have or not r[3] or r[4]<0: continue
            if r[1] not in best or r[4]<best[r[1]][4]: best[r[1]]=r
    L=sorted(best.values(),key=lambda r:r[4]); print(len(L),flush=True); res=[]; w=0
    globals()['MAXD']=MAXD
    with ProcessPoolExecutor(2) as ex:
        for i,z in enumerate(ex.map(job,L)):
            res.append(z)
            if z[4]==0: w+=1; print(i,z[1],z[2],'OK',w,flush=True)
            if i%20==0: json.dump(res,open(out,'w'))
    json.dump(res,open(out,'w')); import collections
    print(len(res),w,collections.Counter(min(r[4],60)//10*10 for r in res),[(r[1],r[4]) for r in sorted(res,key=lambda r:r[4]) if 0<r[4]<=6])
