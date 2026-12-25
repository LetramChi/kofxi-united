# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""gen(start, end, spec): the first C of a function. spec: 'void(TASK *t) s4=t s3=i:u', a name and
a type (st.TY) for each stack slot dec.py lists"""
import sys,re; import os; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import st,dec
def dead(a,e):
    c=set(dec.CODE[a])
    return any(dec.u16(x)==0x000B and x not in c for x in range(a,e,2))
def gen(a,e,spec,mask=0,sub=()):
    r,u=st.cfunc(a,e,spec,mask)
    d=dead(a,e)
    if spec.startswith('void') and not d: r=re.sub(r'\n    return;\n\}\n$','\n}\n',r)
    if not spec.startswith('void') and d: r=re.sub(r'\n\}\n$','\n    return;\n}\n',r)
    # unused / single use temporaries
    for m in list(re.finditer(r'\n( +)(t\d+) = (.*;)',r)):
        if len(re.findall(r'\b%s\b'%m[2],r))==1: r=r.replace(m[0],'\n'+m[1]+m[3],1)
    for m in list(re.finditer(r'\n( +)(t\d+) = (.*);\n +(if \()(?:\(char\))?\2 ',r)): r=r.replace(m[0],'\n'+m[1]+m[4]+m[3]+' ',1)
    r=r.replace('(char)f_','f_')
    for x,y in sub: r=re.sub(x,y,r)
    return r
