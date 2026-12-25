# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import pickle,sys
sys.argv
r=pickle.load(open('/tmp/x/allst.pkl','rb')); port=pickle.load(open('/tmp/x/NAME.pkl','rb'))
exec(open('/tmp/x/stats.py').read().split("print('all'")[0].replace("sys.argv=['x']",""))
seen=set(); L=[]
for x in sorted(r,key=lambda x:x[0]/(x[4]/4)):
    a=int(x[3],16)
    if a in done or a in seen or x[0]>=9999: continue
    seen.add(a); L.append(x)
print(len(L),sum(x[4] for x in L),file=sys.stderr)
print('\n'.join('%d %s %s %s %d'%tuple(x) for x in L))
