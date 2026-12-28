# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
from root import ROOT
import pickle,os,re
os.chdir(ROOT)
R=pickle.load(open('/tmp/x/port.pkl','rb')); NAME=pickle.load(open('/tmp/x/NAME.pkl','rb'))
rows=[l.rstrip('\n').split('\t') for l in list(open('build/census.tsv'))[1:]]; SIZE={int(r[0],16):int(r[1],16) for r in rows}
hf=set(open('/tmp/x/handfiles').read().split())
units=[l for l in open('config/units.txt')]
keep=[l for l in units if l[0]=='#']; rs=[]
for l in units:
    if l[0]!='#' and l.strip() and l.split()[0] in hf: p,a,b=l.split(); rs.append([p,int(a,16),int(b,16)])
for b,w,e,l,o in R:
    p='src/game/%s.c'%b
    if not w:
        if os.path.exists(p): os.unlink(p)
        continue
    cur=None
    for a in sorted(w.values()):
        if cur and cur[2]==a: cur[2]=a+SIZE[a]
        else: cur=[p,a,a+SIZE[a]]; rs.append(cur)
rs.sort(key=lambda r:r[1])
open('config/units.txt','w').write(''.join(keep)+''.join('%s 0x%X 0x%X\n'%tuple(r) for r in rs))
# real names, from the arcade's libraries
s=open('config/symbol_addrs.txt').read(); m=pickle.load(open('/tmp/x/map.pkl','rb')); add=''
for n,a in sorted({**m['pinned'],**m['amap']}.items(),key=lambda x:x[1]):
    if n[:2] in('f_','g_') or re.match(r'(D|func)_[0-9A-F]{8}',n) or n in('gdFsClose','ADXF_Close') or re.search(r'\b%s\b'%re.escape(n),s) or '0x%X;'%a in s: continue
    add+='%s = 0x%X; // type:func\n'%(n,a)
if add: open('config/symbol_addrs.txt','a').write('\n// ---- What stands in for Sega\'s libraries, with their names: what the arcade version\'s code calls in the same place ----\n'+add)
print(len(rs),'ranges')
