# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys,re,glob,os;sys.path[:0]=['/tmp/x'];sys.argv=['x']
exec(open('/tmp/x/stats.py').read().split("print('all'")[0].replace("sys.argv=['x']",""))
import tune as T
from concurrent.futures import ThreadPoolExecutor
def j(p):
    b=os.path.basename(p)[:-2]; s=open(p).read(); t={m:T.target(m) for k,m,_ in T.PT.chunks(s) if k=='func' and T.target(m)}
    r=T.scores(s,t,'ms'+b) or {}
    return [(b,n,t[n]) for n,v in r.items() if v==0 and t[n] in S and t[n] not in done]
seen={}
with ThreadPoolExecutor(3) as e:
    for r in e.map(j,glob.glob('/tmp/x/tuned/*.c')):
        for b,n,a in r: seen.setdefault(a,[]).append((b,n))
print(len(seen),sum(S[a] for a in seen))
log=open('/tmp/x/port.log').read()
for a,v in sorted(seen.items(),key=lambda x:-S[x[0]]): print(hex(a),S[a],v,'amap' if v[0][1] in T.M['amap'] else 'pin' if v[0][1] in T.M['pinned'] else 'like','LOG' if v[0][1] in log else '')
