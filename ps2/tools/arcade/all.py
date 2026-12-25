# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import subprocess,glob,os,re,sys
names=sorted(os.path.basename(p)[:-2] for p in glob.glob('tuned/*.c'))
from concurrent.futures import ThreadPoolExecutor
def r(n):
    try: return subprocess.run(['python3','st.py',n],capture_output=True,text=True,timeout=200).stdout
    except Exception as e: return ''
rows=[]
with ThreadPoolExecutor(3) as ex:
    for n,o in zip(names,ex.map(r,names)):
        for m in re.finditer(r"\((\d+), '(\w+)', '(\w+)', '(\w+)'\)",o): rows.append((int(m[1]),n,m[2],m[3],int(m[4],16)))
rows.sort()
import pickle;pickle.dump(rows,open('allst.pkl','wb'))
import collections
print(len(rows),sum(r[4] for r in rows))
for a,b in((0,2),(3,5),(6,10),(11,20),(21,50),(51,9999)):
    s=[r for r in rows if a<=r[0]<=b];print(a,b,len(s),sum(r[4] for r in s))
for r in rows[:110]:print(r[0],r[1],r[2],r[3],r[4],end=' ; ')
