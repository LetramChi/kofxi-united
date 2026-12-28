# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""tries compiler switches: how many more functions match, how much closer the rest gets"""
from root import ROOT
import sys;sys.path[:0]=['/tmp/x'];O=sys.argv[1:];sys.argv=['x']
import tune as T,re,glob,os,subprocess
from concurrent.futures import ThreadPoolExecutor
EX=[]
def comp(src,tag,ex):
    src=re.sub(r'#include <([^>]*)>',r'#include "\1"',src); p='/tmp/x/aw/_w_%s.c'%tag; open(p,'w').write(src); o='/tmp/x/_w_%s.o'%tag
    r=subprocess.run(['setarch','x86_64','-R','-L',ROOT+'/tools/wibo','./mwccps2.exe','-c','-O4,p','-nostdinc','-sdatathreshold','0','-relax_pointers','-flag','divbyzerocheck']+ex+['-i',os.path.relpath('/tmp/x/aw',T.fold),p,'-o',o],cwd=T.fold,capture_output=True,text=True)
    return None if r.returncode else T.F.functions(o)
F_={}
for p in glob.glob('/tmp/x/tuned/*.c'):
    b=os.path.basename(p)[:-2]; s=open(p).read(); F_[b]=(s,{m:T.target(m) for k,m,_ in T.PT.chunks(s) if k=='func' and T.target(m)})
def one(b,ex):
    s,t=F_[b]; f=comp(s,b,ex)
    if f is None: return None
    return {(b,n):T.dist(a,f[n]) if n in f else 9999 for n,a in t.items()}
def run(ex):
    r={}
    with ThreadPoolExecutor(3) as e:
        for x in e.map(lambda b:one(b,ex),F_):
            if x is None: return None
            r.update(x)
    return r
base=run([]); z=lambda r:(sum(v==0 for v in r.values()),sum(min(v,60) for v in r.values()))
print('base',z(base),flush=True)
for o in O:
    for v in('on','off'):
        r=run(['-pragma','%s %s'%(o,v)])
        if r is None: print(o,v,'error',flush=True); continue
        if r==base: continue
        w=[k for k in r if base[k] and not r[k]]; l=[k for k in r if not base[k] and r[k]]; cl=sum(0<r[k]<base[k] for k in r)
        print(o,v,z(r),'won',len(w),w[:6],'lost',len(l),'closer',cl,flush=True)
