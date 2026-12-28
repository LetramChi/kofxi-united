# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
from root import ROOT
import re,pickle,sys
sys.path[:0]=['/tmp/x'];sys.argv=['x']
import os
os.chdir(ROOT)
R=[(0x12E830,0x1A5908),(0x1A7B70,0x1A7EB8),(0x203C50,0x20ED00),(0x2FD030,0x3583B8)]
rows=[l.rstrip('\n').split('\t') for l in list(open('build/census.tsv'))[1:]]
S={int(r[0],16):int(r[1],16) for r in rows}
S={a:s for a,s in S.items() if any(x<=a<y for x,y in R)}
U=[]
for l in open('config/units.txt'):
    p=l.split()
    if len(p)>2 and p[0][0]!='#':
        U+=[(int(p[i],16),int(p[i+1],16)) for i in range(1,len(p)-1,2)]
done={a for a in S if any(x<=a<y for x,y in U)}
non={}
import glob
for f in glob.glob('src/game/*.c'):
    for m in re.finditer(r'#ifdef NON_MATCHING\n/\* (probably )?0x([0-9A-F]+)',open(f).read()): non[int(m[2],16)]=f
print('all',len(S),sum(S.values()),'done',len(done),sum(S[a] for a in done))
n=[a for a in non if a in S and a not in done]; print('nonmatching C',len(n),sum(S[a] for a in n))
rest=sorted(a for a in S if a not in done and a not in non); print('no C',len(rest),sum(S[a] for a in rest))
pickle.dump(rest,open('/tmp/x/rest.pkl','wb'))
b=[(0,64),(65,128),(129,256),(257,512),(513,1024),(1025,4096),(4097,99999)]
for lo,hi in b:
    z=[a for a in rest if lo<=S[a]<=hi]; print(lo,hi,len(z),sum(S[a] for a in z))
import collections
c=collections.Counter()
for a in rest:c[a>>14<<14]+=S[a]
print(' '.join('%X:%d'%(k,v) for k,v in sorted(c.items())))
