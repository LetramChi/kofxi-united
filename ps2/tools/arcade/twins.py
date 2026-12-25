# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys,pickle,collections;sys.path[:0]=['/tmp/x'];sys.argv=['x']
import tune as T
exec(open('/tmp/x/stats.py').read().split("print('all'")[0])
def key(a,strict):
    out=[]
    for x in T.theirs(a):
        op=x>>26
        if op in(2,3): out.append(op)
        elif op==15: out.append(x>>16)
        elif strict: out.append(x)
        elif op in(9,0x23,0x20,0x21,0x24,0x25,0x28,0x29,0x2b,0x31,0x39,13): out.append(x>>16)
        else: out.append(x)
    while out and out[-1]==0: out.pop()
    return tuple(out)
D=collections.defaultdict(list)
for a in S: D[key(a,0)].append(a)
und=[a for a in S if a not in done]
w=[a for a in und if any(b in done for b in D[key(a,0)])]
print('undone with a done twin',len(w),sum(S[a] for a in w))
g=[v for v in D.values() if len([a for a in v if a not in done])>1]
print('groups of undone twins',len(g),sum(S[a] for v in g for a in v if a not in done), 'saved',sum(S[v[0]]*(len([a for a in v if a not in done])-1) for v in g))
for v in sorted(g,key=lambda v:-S[v[0]]*len(v))[:25]: print(S[v[0]],['%X%s'%(a,'*' if a in done else '') for a in v][:12])
print(sorted((S[a],hex(a),hex(next(b for b in D[key(a,0)] if b in done))) for a in w)[-40:])
