# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""second tuner: parameter types changed in prototype and definition together; casts put before what is read"""
import sys,re,os,time,itertools; sys.path[:0]=['/tmp/x']; args=sys.argv[1:]; sys.argv=['x']
import tune as T
from concurrent.futures import ProcessPoolExecutor
PT=T.PT; bare=T.bare; old=T.edits
KT=['unsigned short','short','unsigned char','char','int','unsigned int']
def more(s):
    b=bare(s); h=b.index('{')
    # what a pointer cast reads
    for m in re.finditer(r'\*\((unsigned char|char|unsigned short|short|int) \*\)',b[h:]):
        i=h+m.start(); yield s[:i]+'*'+s[h+m.end():]
        for t in KT[:5]:
            if t!=m.group(1): yield s[:i]+'*(%s *)'%t+s[h+m.end():]
    # a cast before a field, an element or a variable
    for m in re.finditer(r'(?<![\w.>)\]&*])(\*?\w+(?:(?:->|\.)\w+|\[[^\[\]\n]*\])*(?:\+\+)?)(?=\s*(?:[;,)<>=!+*/|&^-]|\]))',b[h:]):
        w=m.group(1); i=h+m.start()
        if re.match(r'^(\d|return|else|break|if|goto)',w): continue
        if re.match(r'\s*(=(?!=)|[-+|&^*]=|\+\+|--)',b[h+m.end():]): continue
        for t in KT[:5]: yield s[:i]+'(%s)'%t+s[i:]
        if '++' in w or '->' in w or '[' in w:
            if re.search(r'(\.|->)',w):
                for t in KT[:4]: yield s[:i]+'*(%s *)&'%t+s[i:]
    # the constants of locals, 0xF300 or -0xD00
    for m in re.finditer(r'(?<![\w.])0x([89A-Fa-f][0-9A-Fa-f]{3})\b',b[h:]):
        yield s[:h+m.start()]+str(int(m.group(1),16)-65536)+s[h+m.end():]
def ind(t,k):
    return re.sub(r'(?m)^(?=[^\n#])',' '*k,t) if k>0 else re.sub(r'(?m)^ {%d}'%-k,'',t)
def shapes(s):
    """an early return turned into a block around the rest, and back; else after a return"""
    b=bare(s); h=b.index('{'); end=b.rindex('}')
    lead=re.match(r'\s*',b).end()
    for m in re.finditer(r'\n    if \(',b[h:]):
        i=h+m.end()-1; j=T.bal(b,i)
        if j<0 or b[j+1:j+3]!=' {': continue
        k=T.bal(b,j+2,'{','}'); c=s[i+1:j]; A=s[j+3:k]; pre=s[:h+m.start()]
        if '\n' in c or k<0: continue
        el=b[k+1:k+8]==' else {'; q=T.bal(b,k+7,'{','}') if el else k
        B_=s[k+8:q] if el else ''; rest=s[q+1:end]
        last=re.search(r'\n    return\b([^;]*);\s*$',bare(rest))
        ra=re.match(r'^\s*return\b([^;]*);\s*$',bare(A))
        cs=[('',c)]; z=re.match(r'^!?\(?\((\w+) = (.*)\)( == 0)?\)?$',c)
        z=re.match(r'^!\((\w+) = (.*)\)$',c) or re.match(r'^\((\w+) = (.*)\) == 0$',c)
        if z: cs.append(('\n    %s = %s;'%z.groups(),'!'+z.group(1)))
        for p,cc in cs:
            n=T.neg(cc)
            if ra and last:
                body=(B_.rstrip() if el else '')+ind(rest[:last.start()],4)
                for r in ('\n        return%s;'%last.group(1),''):
                    if r=='' and last.group(1).strip()!=ra.group(1).strip() and not(z and last.group(1).strip()==z.group(1)): continue
                    yield pre+p+'\n    if (%s) {%s%s\n    }\n    return%s;\n'%(n,body,r,ra.group(1) if r else last.group(1))+s[end:]
            if ra and not last and not re.search(r'\breturn [^;]',b):
                yield pre+p+'\n    if (%s) {%s\n    }\n'%(n,(B_.rstrip() if el else '')+ind(rest.rstrip(),4))+s[end:]
            if ra and el: yield pre+p+'\n    if (%s) {%s}'%(cc,A)+ind(B_.rstrip(),-4)+s[q+1:]
        # back: the last if holds everything
        if not el and last and rest[:last.start()].strip()=='':
            la=re.search(r'\n        return\b([^;]*);\s*$',bare(A))
            yield pre+'\n    if (%s) {\n        return%s;\n    }%s\n'%(T.neg(c),last.group(1),ind(A.rstrip(),-4)+('' if la else '\n    return%s;'%last.group(1)))+s[end:]
        if not el and rest.strip()=='' and not re.search(r'\breturn [^;]',b): yield pre+'\n    if (%s) {\n        return;\n    }%s\n'%(T.neg(c),ind(A.rstrip(),-4))+s[end:]
    # one result, set in two places
T.edits=lambda s:itertools.chain(shapes(s),old(s),more(s))
def params(s):
    b=bare(s); i=b.index('('); j=T.bal(b,i); out=[];k=i+1;d=0;st=k
    for p in range(k,j+1):
        c=b[p]
        if c=='(':d+=1
        elif c==')' and p<j:d-=1
        elif (c==',' and d==0) or p==j: out.append((st,p)); st=p+1
    return out
def joint(base):
    src=open('/tmp/x/tuned/%s.c'%base).read(); ch=PT.chunks(src); J=lambda c:''.join(x[2] for x in c)
    Tt={n:T.target(n) for k,n,s in ch if k=='func' and T.target(n)}
    own={}
    for n,a in sorted(Tt.items(),key=lambda x:(x[0] not in T.M['amap'],x[0] not in T.M['pinned'])): own.setdefault(a,n)
    Tt={n:a for a,n in own.items()}
    if not Tt: return base,0,0
    sc=T.scores(src,Tt,base+'j')
    if sc is None: return base,-1,0
    ok0=sum(v==0 for v in sc.values()); cap=lambda v:min(v,60)
    used=set(re.findall(r'\b(\w+)\s*\(',bare('\n'.join(s for k,n,s in ch if k=='func' and sc.get(n,1)))))|{n for n in sc if sc[n]}
    names={n for k,n,s in ch if k in('func','proto') and n in used}
    for n in sorted(names):
        idx=[i for i,(k,m,s) in enumerate(ch) if m==n and k in('func','proto')]
        try: np=len(params(ch[idx[0]][2]))
        except Exception: continue
        for q in range(-1,np):
            best=None
            cur0=None
            for t in KT:
                c2=ch[:]; ok=False
                for i in idx:
                    s=ch[i][2]; b=bare(s)
                    if q<0: m=re.compile(r'\s*(?:static |extern )*(unsigned char|unsigned short|unsigned int|char|short|int)(?=\s+\w+\s*\()').match(b); 
                    else:
                        P=params(s)
                        if q>=len(P): m=None
                        else: m=re.compile(r'\s*(unsigned char|unsigned short|unsigned int|char|short|int)(?=\s*(?:\w+\s*)?$)').match(b[:P[q][1]],P[q][0])
                    if not m: ok=False;break
                    if m.group(1)!=t: ok=True
                    c2[i]=[ch[i][0],n,s[:m.start(1)]+t+s[m.end(1):]]
                if not ok: continue
                new=T.scores(J(c2),Tt,base+'j')
                if new is None or any(sc[x]==0 and new[x] for x in sc): continue
                v=sum(map(cap,new.values()))
                if v<sum(map(cap,sc.values())) and(best is None or v<best[0]): best=(v,c2,new)
            if best: ch,sc=best[1],best[2]
    open('/tmp/x/tuned/%s.c'%base,'w').write(J(ch))
    return base,ok0,sum(v==0 for v in sc.values())
def job(x):
    f,bud=x; b=os.path.basename(f)[:-2]
    try: j=joint(b) if os.environ.get('JOINT') else ()
    except Exception as e: j=repr(e)[:200]
    return j,T.run((f,bud))
if __name__=='__main__':
    bud=float(args[0]); names=args[1:] or [f[:-2] for f in os.listdir('/tmp/x/tuned')]
    fs=sorted(['/tmp/aw/src/game/%s.c'%n for n in names],key=lambda f:-os.path.getsize('/tmp/x/tuned/'+os.path.basename(f)))
    with ProcessPoolExecutor(3) as ex:
        for r in ex.map(job,[(f,bud) for f in fs]): print(*r,flush=True)
