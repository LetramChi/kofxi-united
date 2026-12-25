# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""the signatures of the functions already in C, read from src/, over m2c's guesses in build/draft/sigs.json"""
import re,os,json,glob
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); P=ROOT+'/build/draft/sigs.json'
d=json.load(open(P)); n=0
MAP=[(r'\bunsigned char\b','u8'),(r'\bsigned char\b|\bchar\b','s8'),(r'\bunsigned short\b','u16'),(r'\bshort\b','s16'),(r'\bunsigned int\b','u32'),(r'\bint\b','s32'),(r'\bfloat\b','f32'),(r'\blong\b','s64')]
OK={'s8','u8','s16','u16','s32','u32','f32','s64','void'}
def ty(t):
    t=re.sub(r'\b(const|static|extern|struct)\b','',t)
    if '(' in t: return 's8 *'
    for a,b in MAP: t=re.sub(a,b,t)
    k=re.match(r'\s*(\w+)\s*(\**)',t)
    if not k: return None
    b,p=k.groups()
    if '[' in t: p+='*'
    if p: return (b if b in OK and b!='void' else 's8')+' '+'*'*min(len(p),1)
    return b if b in OK else None
for f in glob.glob(ROOT+'/src/game/*.c')+glob.glob(ROOT+'/src/draft/*.c'):
    s=re.sub(r'/\*.*?\*/','',open(f).read(),flags=re.S); s=re.sub(r'#ifdef NON_MATCHING.*?#endif','',s,flags=re.S)
    for m in re.finditer(r'(?m)^((?!typedef|return|else)[A-Za-z_][\w \*]*?)\b(\w+)\(([^;{}]*)\)\s*\{',s):
        r=ty(m.group(1)); a=[x.strip() for x in m.group(3).split(',')]
        if not r: continue
        if a in(['void'],['']): ps='void'
        else:
            ps=[ty(re.sub(r'\b\w+$','',x) if '*' in x or len(x.split())>1 and '[' not in x else x) for x in a]
            if None in ps: continue
            ps=', '.join('%s%sarg%d'%(p,'' if p.endswith('*') else ' ',i) for i,p in enumerate(ps))
        d[m.group(2)]='%s%s%s(%s)'%(r,'' if r.endswith('*') else ' ',m.group(2),ps); n+=1
json.dump(d,open(P,'w')); print(n,'signatures from the C,',len(d),'in all')
