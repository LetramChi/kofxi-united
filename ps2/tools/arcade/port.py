# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""kofxi-atomiswave's C -> src/game of kofxi-ps2: the functions PS2 has, with its names; checked one by one"""
import sys,os,re,glob,pickle,collections,subprocess,struct
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']; os.chdir('/home/claude/kofxi-ps2')
import fmatch as F, elfsections as E
from concurrent.futures import ProcessPoolExecutor
AW='/tmp/aw/src'; B='mwcps2-3.0.1b198-051011'
M=pickle.load(open('/tmp/x/map.pkl','rb')); res=pickle.load(open('/tmp/x/exact.pkl','rb'))
BAD={'gdFsClose'}
symb={k:v for k,v in M['pinned'].items() if k not in BAD}; symb.update({k:v for k,v in M['amap'].items()})
for _k in list(symb):   # names that say their address
    _m=re.match(r'(?:D|func)_([0-9A-F]{8})$',_k)
    if _m: symb[_k]=int(_m.group(1),16)
symb['ADXF_Close']=0x1B04A0; symb['game_fabsf']=0x12EFB0; symb['njRandom']=0x19F120
# close ones, by likeness only
near={n:(v[2],v[3]) for n,v in res.items() if v[3]>=.8}
rows=[l.rstrip('\n').split('\t') for l in list(open('build/census.tsv'))[1:]]
SIZE={int(r[0],16):int(r[1],16) for r in rows}
known={}; 
for l in open('config/symbol_addrs.txt'):
    m=re.match(r'\s*(\w+)\s*=\s*0x([0-9A-Fa-f]+)\s*;',l)
    if m: known.setdefault(int(m.group(2),16),m.group(1))
units=[l.split() for l in open('config/units.txt') if l[0]!='#' and l.strip()]
HAND=[(int(u[1],16),int(u[2],16)) for u in units if '/draft/' not in u[0] and u[0] in open('/tmp/x/handfiles').read().split()]
hand=lambda a: any(x<=a<y for x,y in HAND)
used=collections.defaultdict(list); NAME={}
OWN={}
for n in M['amap']: OWN.setdefault(M['amap'][n],n)
for s in sorted(symb,key=lambda s:(OWN.get(symb[s])!=s,s not in M['amap'],s)):
    a=symb[s]; base=known.get(a)
    if s[:2] in('f_','g_'): base=base or ('func_%08X'%a if s[0]=='f' else 'D_%08X'%a)
    else: base=s
    n=base if base not in used.values() and base not in NAME.values() else None
    if n is None:
        i=2
        while '%s_%d'%(base,i) in NAME.values(): i+=1
        n='%s_%d'%(base,i)
    NAME[s]=n
NAME['gdFsClose']='ADXF_Close'
def words(t):  # split off comments and strings, so types change only in code
    return re.findall(r'/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|//[^\n]*|[^/"\']+|.',t,re.S)
def code(t,fn): return ''.join(w if w[:2] in('/*','//') or w[0] in '"\'' else fn(w) for w in words(t))
def types(s):
    s=re.sub(r'\blong\s+long\b','__LL',s); s=re.sub(r'\bunsigned long(?: int)?\b','unsigned int',s); s=re.sub(r'\blong(?: int)?\b','int',s)
    s=re.sub(r'[ \t]*PORT_ONLY\([^;]*;\)[^\n]*\n','',s)
    return s.replace('__LL','long')
def rename(t): return re.sub(r'\b\w+\b',lambda m:NAME.get(m.group(0),m.group(0)),t)
def chunks(t):
    """top-level pieces: (kind, name, text), each with the comments before it"""
    out=[];i=0;st=0;d=0;n=len(t); start=0
    def push(e):
        nonlocal start
        s=t[start:e]; start=e
        if s.strip(): out.append(s)
    while i<n:
        c=t[i]
        if t.startswith('/*',i): i=t.index('*/',i)+2; continue
        if t.startswith('//',i): i=t.find('\n',i); continue
        if c in '"\'':
            j=i+1
            while t[j]!=c: j+=2 if t[j]=='\\' else 1
            i=j+1; continue
        if c=='#' and d==0 and (i==0 or t[i-1]=='\n'):
            push(i)
            j=i
            while True:
                j=t.find('\n',j)
                if j<0: j=n; break
                if t[j-1]!='\\': break
                j+=1
            i=j+1 if j<n else n; push(i); continue
        if c in '{(': d+=1
        elif c in '})':
            d-=1
            if d==0 and c=='}':
                bare=re.sub(r'/\*.*?\*/','',t[start:i+1],flags=re.S)
                h=bare[:bare.index('{')]
                if '(' in h and '=' not in h and not re.match(r'\s*(typedef|struct\s*\w*\s*$|union|enum)',h):
                    j=t.find('\n',i); j=n if j<0 else j+1
                    i=j; push(j); continue
        elif c==';' and d==0:
            j=t.find('\n',i); j=n if j<0 else j
            if t[i+1:j].strip() and not re.match(r'\s*(/\*[^\n]*\*/\s*$|//)',t[i+1:j]): j=i+1 if '/*' not in t[i+1:j] else (t.index('*/',i)+2)
            i=j+1 if j<n and t[j]=='\n' else j; push(i); continue
        i+=1
    push(n)
    r=[]
    for s in out:
        b=re.sub(r'/\*.*?\*/','',s,flags=re.S).strip()
        if not b: r.append(['comment',None,s]); continue
        if b[0]=='#': r.append(['cpp',None,s]); continue
        h=re.split(r'[{=;]',b)[0]
        if '{' in b and b.endswith('}') and '(' in h and not b.startswith(('typedef','struct','union','enum','const struct')) or re.match(r'^[\w\s*]+\b\w+\([^;{]*\)[^;={]*\{',b) and not b.startswith('typedef'):
            m=re.search(r'(\w+)\s*\(',h); r.append(['func',m.group(1),s]); continue
        if b.startswith('typedef') or re.match(r'^(struct|union|enum)\s*\w*\s*\{',b) and b.endswith('};') or re.match(r'^struct \w+;$',b): r.append(['type',None,s]); continue
        if b.startswith('extern'):
            fp=re.search(r'\(\s*\*+\s*(?:const\s*)?(\w+)\s*(?:\[[^\]]*\]\s*)*\)\s*\(',b)
            if fp: r.append(['decl',fp.group(1),s]); continue
            r.append(['decl',(re.search(r'(\w+)\s*(\(|\[|;)',h+';') or [None,None])[1],s]); continue
        m=re.search(r'(\w+)\s*\((?!\s*\*)',h)
        if m and '=' not in b.split('(')[0] and m.end()-1==h.index('('): r.append(['proto',m.group(1),s]); continue
        m=re.search(r'\(\s*\*\s*(?:const\s*)?(\w+)',h) or re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$',h.strip())
        r.append(['data',m.group(1) if m else None,s])
    return r
def ps2data(a,n):
    global BIN
    try: BIN
    except NameError: BIN=open(F.ELF,'rb').read()
    at=a-0xFFF00; return BIN[at:at+n] if at>=0 else b''
def word(a): return int.from_bytes(ps2data(a,4),'little')
def declof(s):
    """the declaration of a definition"""
    c=re.match(r'^((?:\s|/\*.*?\*/)*)(.*)$',s,re.S); h=c.group(2)
    h=re.sub(r'/\*.*?\*/','',h,flags=re.S).split('=')[0].strip().rstrip(';').strip()
    h=re.sub(r'^static\s+','',h)
    return c.group(1)+'extern '+h+';\n'
def compile_(path):
    try: return F.compile_with(B,path,'-O4,p -nostdinc -sdatathreshold 0 -relax_pointers -flag divbyzerocheck'),''
    except SystemExit as e: return None,str(e)
def noport(t):
    """without what is only for the PC port"""
    t=re.sub(r'#ifdef KOFXI_PORT +/\* called before they are defined[^\n]*\n(.*?)#endif\n',r'\1',t,flags=re.S)
    out=[]; st=[]
    for l in t.split('\n'):
        m=re.match(r'\s*#\s*(ifdef|ifndef|if|else|endif)\b\s*(\w*)',l)
        if m:
            k,w=m.groups()
            if k in('ifdef','ifndef') and w=='KOFXI_PORT': st.append(k=='ifndef'); continue
            if k in('ifdef','ifndef','if'): st.append(None)
            elif k=='else' and st and st[-1] is not None: st[-1]=not st[-1]; continue
            elif k=='endif' and st and st.pop() is not None: continue
        if all(x is not False for x in st): out.append(l)
    return '\n'.join(out)
def build(fname,owner):
    src=open(fname,encoding='utf-8',errors='replace').read(); base=os.path.basename(fname)[:-2]; tuned='/tmp/x/tuned/%s.c'%base
    src=noport(src); src=code(src,types); src=__import__('relayout').relayout(src,'/tmp/x/aw')
    if os.path.exists(tuned): src=open(tuned).read()
    ch=chunks(src)
    if 0: ch=[c for c in ch if c[0] in('type','cpp')]+[c for c in ch if c[0] not in('type','cpp')]
    want={}; other={}
    for k,n,s in ch:
        if k!='func': continue
        a=M['amap'].get(n)
        if a and owner.get(a)==n and not hand(a) and a%16==0 and (a+SIZE.get(a,1))%16==0: want[n]=a
        elif not (a and hand(a)):
            p=symb.get(n) or (near.get(n) or (None,))[0]
            if p and p in SIZE and not hand(p) and not p in owner: other[n]=p
    alias={}; externs=set(); path='src/game/%s.c'%base; log=[]
    for tries in range(60):
        alive='\n'.join(s for k,n,s in ch if k=='func' and n in want)
        # what the kept functions need, and what that needs
        ids=set(re.findall(r'\b\w+\b',re.sub(r'/\*.*?\*/','',alive,flags=re.S))); 
        while True:
            more=set()
            for k,n,s in ch:
                if k=='data' and n in ids and n not in externs: more|=set(re.findall(r'\b\w+\b',re.sub(r'/\*.*?\*/','',s,flags=re.S)))-ids
            if not more: break
            ids|=more
        out='';tail=False;said={n for k,n,s in ch if k in('proto','decl')};dropped={n:s for k,n,s in ch if k=='func' and n not in want}
        for i,(k,n,s) in enumerate(ch):
            if k=='data' and (n in ids and n not in externs) or k=='func' and n in want:
                for w in re.findall(r'\b\w+\b',re.sub(r'/\*.*?\*/','',s,flags=re.S)):
                    if w in dropped and w not in said:
                        said.add(w); b=re.sub(r'/\*.*?\*/','',dropped[w],flags=re.S); pro=re.sub(r'\bstatic ','',re.sub(r'\s+',' ',b[:b.index('{')].strip()))+';\n'; out=out.rstrip('\n')+'\n'+('' if tail else '\n')+pro+'\n'; tail=True
            tail=False
            if k=='func':
                if n in want:
                    if n in alias:
                        # the PS2 calls or reads another one here: its name, declared like the one it stands for
                        s=rename(s)
                        for o_,(nw,_a) in alias[n].items():
                            if any(NAME.get(n3,n3)==nw and k3 in('proto','decl','data') for k3,n3,_ in ch[i:]) and re.match(r'(func|D)_[0-9A-F]{8}',nw): nw+='_9'
                            s=re.sub(r'\b%s\b'%re.escape(o_),nw,s)
                            if nw not in said and not re.search(r'\b%s\b'%re.escape(nw),re.sub(r'/\*.*?\*/','',rename(out),flags=re.S)):
                                said.add(nw); D=None
                                for k3,n3,s3 in ch:
                                    if NAME.get(n3,n3)!=o_ or k3 not in('proto','decl','data','func'): continue
                                    b=re.sub(r'\s+',' ',re.sub(r'/\*.*?\*/','',s3,flags=re.S)).strip()
                                    if k3=='func': b=re.sub(r'\bstatic ','',b[:b.index('{')].strip())+';'
                                    if k3=='data': b=declof(s3).strip() if '=' in s3 else 'extern '+b.replace('extern ','').replace('static ','')
                                    D=rename(b); break
                                if D: out=out.rstrip('\n')+'\n\n'+re.sub(r'\b%s\b'%re.escape(o_),nw,D)+'\n'
                    out+='\n'+s.strip('\n')+'\n'
                elif n in other: out+='\n#ifdef NON_MATCHING\n/* %s0x%X, not matching yet */\n%s\n#endif\n'%('' if n in symb else 'probably ',other[n],s.strip('\n'))
            elif k=='data':
                if n in externs: out+=declof(s) if n in ids else ''
                elif n in ids: out+=s
                elif re.search(r'\b%s\b'%re.escape(n or '?'),''.join(x[2] for x in ch if x[0]=='func' and x[1] in other)): out+=declof(s) if '=' in s else s
            else: out+=s
        out=re.sub(r'\n{3,}','\n\n',rename(out))
        out=re.sub(r'#include "kofxi.h"','#include "game/kofxi.h"',out); out=re.sub(r'#include <(mathf|math|stdlib)\.h>','#include "game/lib.h"',out); out=out.replace('#include <stdarg.h>','#include "game/lib.h"').replace('#include "sprite.h"','#include "game/sprite.h"')
        out=re.sub(r'(#include "game/lib.h"\n)(#include "game/lib.h"\n)+',r'\1',out)
        out=re.sub(r' \* @base 8C\w+ ?\*/'," * From kofxi-atomiswave's src/game/%s.c, the same game on another board. */"%base,out,count=1); out=re.sub(r'\n \*\s*@base 8C\w+','',out)
        open(path,'w').write(out)
        if not want: return base,{},externs,['nothing left'],other
        obj,err=compile_(path)
        if not obj:
            L=[int(x) for x in re.findall(r'#\s+(\d+): ',err)]; t=out.split('\n'); hit=None
            for ln in L:
                for q in range(ln-1,-1,-1):
                    m=re.match(r'^[A-Za-z_][\w\s*]*?\b(\w+)\([^;]*$',t[q])
                    if m: hit=m.group(1); break
                break
            back={NAME.get(n,n):n for n in want}
            if hit in back: log.append('no compile: %s: %s'%(back[hit],' '.join(err.split('Error:')[1].split('\n')[1:3]))); want.pop(back[hit]); continue
            return base,None,externs,log+['does not compile: '+err[:700]],other
        raw=open(obj,'rb').read(); fs=F.functions(obj)
        bad=[]
        for n,a in want.items():
            w=fs.get(NAME.get(n,n))
            if not w: bad.append(n); continue
            k=len(w)
            while k>2 and w[k-1][0]==0 and k*4>SIZE[a]: k-=1
            if F.compare(BINARY,a,w[:k])[0] or not SIZE[a]-16<k*4<=SIZE[a]: bad.append(n)
        if bad:
            log.append('differs: '+' '.join(bad)); [other.setdefault(n,want.pop(n)) for n in bad]; continue
        kn={v:k for k,v in known.items()}; 
        for s_,n_ in NAME.items(): kn.setdefault(n_,symb.get(s_,0x1B04A0))
        import elf; FN,_,SY=elf.load(obj); wrongf=[]; again=[]
        def sx(v): return (v&0xFFFF)-((v&0x8000)<<1)
        for n,a in want.items():
            w,rel,_=FN[NAME.get(n,n)]; hi={}; W={}; every=collections.defaultdict(list)
            for o,t,si,_ in rel:
                sn=SY[si][0]; th=word(a+o); mi=w[o//4]
                tg=kn.get(sn) or (int(sn[5:13],16) if re.match(r'func_[0-9A-F]{8}',sn) else int(sn[2:10],16) if re.match(r'D_[0-9A-F]{8}',sn) else None)
                if t==5: hi.setdefault(si,set()).add(((th&0xFFFF)-(mi&0xFFFF))<<16); continue
                if tg is None: continue
                v={((th&0x3FFFFFF)-(mi&0x3FFFFFF))<<2} if t==4 else {x+sx(th)-sx(mi) for x in hi.get(si,())}
                every[sn].append((v,t))
                if tg not in v: W.setdefault(sn,tg)
            if not W: continue
            new={}
            for sn,tg in W.items():
                c=set.intersection(*[x for x,_ in every[sn]])
                isf=any(t==4 for _,t in every[sn])
                if n in alias or len(c)!=1 or not isf and abs(tg-min(c))<0x1000 and (tg==0x9BDB50 or abs(tg-min(c))<8): new=None; break
                x=min(c); 
                if isf and x not in SIZE: new=None; break
                nn=known.get(x) or next((NAME[k] for k in ([OWN[x]] if x in OWN else [])),None) or next((NAME[k] for k,z in symb.items() if z==x and k in NAME),None) or ('func_%08X' if isf else 'D_%08X')%x
                new[sn]=(nn,x)
            if new: alias[n]=new; again.append(n); continue
            wrongf.append(n); log.append('wrong %s: %s'%(n,' '.join('%s is %X, the code says %s'%(sn,tg,['%X'%x for x in set.intersection(*[x for x,_ in every[sn]])]) for sn,tg in W.items())))
        if wrongf or again:
            for n in wrongf: other.setdefault(n,want.pop(n))
            continue
        _,d=E.place_data(raw,{NAME.get(n,n):a for n,a in want.items()},word,ps2data,kn)
        probs=[x for x in d if x[2]]
        if probs:
            rev={v:k for k,v in NAME.items()}; did=False
            for nm,a,p in probs:
                q=rev.get(nm,nm)
                if q and q not in externs and any(k=='data' and n==q for k,n,_ in ch): externs.add(q); did=True; log.append('data %s: %s'%(nm,p))
            if did: continue
            # an unnamed one (a string): the functions that use it stay out
            names_=[x[0] for x in probs]; log.append('data trouble: %s'%probs[:4])
            hitf=set()
            for n,a in want.items():
                _,d2=E.place_data(raw,{NAME.get(n,n):a},word,ps2data,kn)
                if any(x[2] for x in d2): hitf.add(n)
            if hitf:
                for n in hitf: other.setdefault(n,want.pop(n))
                continue
            return base,None,externs,log,other
        return base,want,externs,log,other
    return base,None,externs,log+['too many tries'],other
BINARY=open(F.ELF,'rb').read()
if __name__=='__main__':
    skip=set(sys.argv[1:])
    owner={}
    for n in M['amap']: owner.setdefault(M['amap'][n],n)
    # headers
    lib='''/* What the game uses of the C library. */
#ifndef GAME_LIB_H
#define GAME_LIB_H
float sinf(float);
float cosf(float);
float sqrtf(float);
float fabsf(float);
float game_fabsf(float);
float atan2f(float, float);
typedef char *va_list;
#define va_start(ap, last) (ap = (char *)&last)
#define va_arg(ap, type) (*(type *)(ap += 4))
#define va_end(ap)
#endif
'''
    open('include/game/lib.h','w').write(lib)
    for h in('kofxi.h','sprite.h'):
        open('include/game/'+h,'w').write(rename(code(open(AW+'/include/'+h).read(),types)))
    fs=[f for f in sorted(glob.glob(AW+'/game/*.c')) if os.path.basename(f)[:-2] not in skip]
    with ProcessPoolExecutor(2) as ex: R=list(ex.map(build,fs,[owner]*len(fs)))
    pickle.dump(R,open('/tmp/x/port.pkl','wb')); pickle.dump(NAME,open('/tmp/x/NAME.pkl','wb'))
    tot=0
    for b,w,ext,log,oth in R:
        print(b,len(w) if w is not None else 'FAIL',len(oth),'ext',len(ext),'|',' ; '.join(log)[:260] if w is None or '-v' in sys.argv else '')
        tot+=len(w or ())
    print(tot,'functions',sum(SIZE[a] for r in R for a in (r[1] or {}).values()),'bytes')
