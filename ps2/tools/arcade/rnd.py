# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import re,glob
C=r'\((\d+\.?\d*)f / 32768\.0f\)|(\d+\.\d+(?:e-\d+)?)f'
tot=0
for f in glob.glob('/tmp/x/tuned/*.c'):
    t=open(f).read(); out=[]; ch=0
    for l in t.split('\n'):
        if 'rand()' in l and not re.search(r'\bint rand',l):
            hit=None
            for m in re.finditer(C,l):
                v=float(m.group(1)) if m.group(1) else float(m.group(2))*32768
                if m.group(1) or float(m.group(2))<0.05: hit=(m,round(v,2) if abs(v-round(v))<.02 else v); break
            if hit:
                m,v=hit; v=round(v)if abs(v-round(v))<.02 else v
                if v==1:
                    l2=l[:m.start()]+'@@'+l[m.end():]; l2=l2.replace(' * @@','').replace('@@ * ','')
                else: l2=l[:m.start()]+'%s.0f'%v+l[m.end():]
                l2=l2.replace('(float)rand()','njRandom()').replace('rand()','njRandom()'); l=l2; ch+=1
        out.append(l)
    if ch:
        t='\n'.join(out); i=t.index('#include'); 
        if 'float njRandom(void);' not in t: 
            j=[m.end() for m in re.finditer(r'^#include[^\n]*\n',t,re.M)][-1]; t=t[:j]+'\nfloat njRandom(void);         /* 0 to 1 */\n'+t[j:]
        open(f,'w').write(t); tot+=ch; print(f[13:],ch,end=' ')
print(tot)
