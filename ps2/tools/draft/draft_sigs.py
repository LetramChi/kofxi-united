# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""signature of every function (m2c's guess) -> build/draft/sigs.json"""
import sys,json,re,os
MAXS=0x1800
sys.argv=['x']; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import draft_first as A
from concurrent.futures import ProcessPoolExecutor
def sig(j):
    n,asm=j
    try: c=A.draft(asm,'S'+n)
    except Exception: return n,None
    m=re.search(r'^([^\n;=]*\b%s\([^;{]*\)) \{'%n,c,re.M)
    return n,(m.group(1) if m else None)
if __name__=='__main__':
    bl=A.blocks(); rows=[l.rstrip('\n').split('\t') for l in list(open('build/census.tsv'))[1:]]
    called=set()
    for r in rows:
        a=int(r[0],16)
        if 0x12E830<=a<0x1A5900 or 0x1A7B70<=a<0x1A7EB8 or 0x203C50<=a<0x20ED00 or 0x2FD030<=a<0x3583B8:
            called.add(a)
            for c in (r[5].split() if len(r)>5 else []): called.add(int(c,16))
    jobs=[]
    for r in rows:
        a=int(r[0],16)
        if a in called and a in bl and int(r[2],16)<=MAXS: jobs.append((r[4] or 'func_%08X'%a,bl[a]))
    print(len(jobs))
    with ProcessPoolExecutor(3) as ex: d=dict(ex.map(sig,jobs,chunksize=16))
    json.dump(d,open(A.ROOT+'/build/draft/sigs.json','w')); print(sum(v is not None for v in d.values()))
