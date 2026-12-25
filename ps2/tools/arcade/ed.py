# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# helpers to apply hand edits: ap(file,{func:edit}, whole-file edit) keeps the change if no match is lost and reports
import re,sys
import tune as T
from vv import vv
def ap(b,edits,whole=None,force=False):
    p='/tmp/x/tuned/%s.c'%b; s0=s=open(p).read()
    for k,m,x in T.PT.chunks(s):
        if k=='func' and m in edits: s=s.replace(x,edits[m](x))
    if whole: s=whole(s)
    Tt={m:T.target(m) for k,m,_ in T.PT.chunks(s0) if k=='func' and T.target(m)}
    a=T.scores(s0,Tt,'eda'); c=T.scores(s,Tt,'edb')
    if not c: print(b,'nocompile'); print(getattr(T,'err','')); return False
    won=[n for n in a if a[n] and not c[n]]; lost=[n for n in a if not a[n] and c[n]]
    ch=[(n,a[n],c[n]) for n in a if a[n]!=c[n]]
    ok=force or (not lost and sum(z for _,_,z in ch)<=sum(y for _,y,_ in ch) and ch)
    print(b,'SAVED' if ok else 'not saved','won',won,'lost',lost,ch[:14])
    if ok: open(p,'w').write(s)
    return ok
def dcl(t):
    def f(s):
        i=re.search(r'^(/\*[^\n]*(\n [^\n]*)*\*/\n)?[^\n;{=]*\b(f_8C\w+|\w+)\([^;{]*\)\n\{',s,re.M).start()
        add=''.join(l+'\n' for l in t.strip().split('\n') if not re.search(r'^\S[^\n]*\b%s\s*[(\[;=]'%re.search(r'(\w+)\s*(\(|\[|;)',l).group(1),s,re.M))
        return s[:i]+add+'\n'+s[i:] if add else s
    return f
def r(x,*p):
    for a,b in p:
        if a not in x: print('MISSING',a[:70])
        x=x.replace(a,b)
    return x
def raw(b,n,lo=0,hi=9999,f=None):
    s=open('/tmp/x/tuned/%s.c'%b).read()
    if f:
        for k,m,x in T.PT.chunks(s):
            if k=='func' and m==n: s=s.replace(x,f(x))
    fs=T.comp(s,'raw')
    if not fs: print('nocompile'); return
    from vv import d
    for i,(w,q) in enumerate(fs[n]):
        if lo<=4*i<hi: print('%03X %s%s'%(4*i,d(w),' @' if q else ''))
def nm(*ads):
    import pickle
    N=pickle.load(open('/tmp/x/NAME.pkl','rb')); 
    for a in ads: print('%X'%a, N.get(a) or [k for k,v in N.items() if v==a or v=='0x%x'%a][:3])
def bd(b,n,f=None):
    'differences with the branch offsets'
    s=open('/tmp/x/tuned/%s.c'%b).read()
    if f:
        for k,m,x in T.PT.chunks(s):
            if k=='func' and m==n: s=s.replace(x,f(x))
    from vv import d
    fs=T.comp(s,'bd'); th=T.theirs(T.target(n)); us=fs[n]
    print('##',n,len(th),len(us))
    for i,(a,(w,q)) in enumerate(zip(th,us)):
        if T.F.masked(a,q)!=T.F.masked(w,q): print('  %03X  %s   ->   %s%s'%(4*i,d(a),d(w),' @' if q else ''))
