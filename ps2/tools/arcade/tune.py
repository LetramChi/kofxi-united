# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""tunes an arcade file's C until more of its functions give the PS2's code: types first, then each function"""
import sys,os,re,glob,pickle,struct,subprocess,time,itertools,random
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']; os.chdir('/home/claude/kofxi-ps2')
import fmatch as F, port as PT, relayout as RL
from rapidfuzz.distance import Levenshtein as L
from concurrent.futures import ProcessPoolExecutor
data=open(F.ELF,'rb').read(); fold=os.path.realpath('tools/mwcc/mwcps2-3.0.1b198-051011')
CSZ={}
for l in list(open('build/census.tsv'))[1:]:
    r=l.split('\t'); CSZ[int(r[0],16)]=int(r[2],16)
M=PT.M; res=PT.res
def trim(a):
    # padding after the last return is not code
    k=CSZ[a]//4; w=struct.unpack_from('<%dI'%k,data,a-0xFFF00)
    while k>2 and w[k-1]==0 and w[k-2]!=0x03E00008 and w[k-2]>>26!=2 and w[k-2]>>16!=0x1000: k-=1
    return k*4
for _a in list(CSZ):
    if 0x12E830<=_a<0x3583B8: CSZ[_a]=trim(_a)
def target(n):
    a=M['amap'].get(n) or M['pinned'].get(n)
    if a is None or a not in CSZ:
        v=res.get(n); a=v[2] if v and v[3]>=.75 else None
    return a if a in CSZ else None
TH={}
def theirs(a):
    if a not in TH: TH[a]=struct.unpack_from('<%dI'%(CSZ[a]//4),data,a-0xFFF00)
    return TH[a]
def dist(a,ws):
    t=theirs(a); k=len(ws)
    while k>2 and ws[k-1][0]==0 and k>len(t): k-=1
    if k==len(t):
        d=sum(F.masked(x,r)!=F.masked(w,r) for x,(w,r) in zip(t,ws))
        if d<=6: return d
    ws=ws[:k]; rel={i for i,(w,r) in enumerate(ws) if r}
    def kk(w,r=False):
        op=w>>26
        if op in(2,3): return op
        if op in(1,4,5,6,7,20,21,22,23): return w&0xFFFF0000
        if op==15: return w&0xFFFF0000 if r or 0x35<=(w&0xFFFF)<=0x1E0 else w
        return w
    A=[kk(x) for x in t]; B=[kk(w) if not r else kk(w)&0xFFFF0000 for w,r in ws]
    # words with a relocation: compare without the low half on both sides
    relops={b&0xFFFF0000 for b,(w,r) in zip(B,ws) if r}
    A=[x&0xFFFF0000 if x&0xFFFF0000 in relops and x>>26 not in(0,) else x for x in A]; B=[x&0xFFFF0000 if x&0xFFFF0000 in relops and x>>26 not in(0,) else x for x in B]
    return max(1,L.distance(A,B))+ (0 if k!=len(t) else 0)
def comp(src,tag):
    src=re.sub(r'#include <([^>]*)>',r'#include "\1"',src); p='/tmp/x/aw/_t_%s.c'%tag; open(p,'w').write(src); o='/tmp/x/_t_%s.o'%tag
    r=subprocess.run(['setarch','x86_64','-R','-L','/home/claude/kofxi-ps2/tools/wibo','./mwccps2.exe','-c','-O4,p','-nostdinc','-sdatathreshold','0','-relax_pointers','-flag','divbyzerocheck','-i',os.path.relpath('/tmp/x/aw',fold),p,'-o',o],cwd=fold,capture_output=True,text=True)
    if r.returncode:
        global err; err=(r.stdout+r.stderr)[:700]
        return None
    return F.functions(o)
def scores(src,T,tag):
    fs=comp(src,tag)
    if fs is None: return None
    return {n:dist(a,fs[n]) if n in fs else 9999 for n,a in T.items()}
TY=r'(?:unsigned char|signed char|char|unsigned short|short|unsigned int|int)'
ALT={'char':['unsigned char','short','int'],'unsigned char':['char','unsigned short','int'],'short':['unsigned short','int','unsigned char'],'unsigned short':['short','int','unsigned char'],'int':['unsigned int','unsigned short','unsigned char','short'],'unsigned int':['int']}
SGN={'char':'unsigned char','unsigned char':'char','short':'unsigned short','unsigned short':'short','int':'unsigned int','unsigned int':'int'}
def bare(s): return re.sub(r'/\*.*?\*/',lambda m:' '*len(m.group(0)),s,flags=re.S)
def bal(s,i,o='(',c=')'):
    d=0
    for j in range(i,len(s)):
        if s[j]==o: d+=1
        elif s[j]==c:
            d-=1
            if d==0: return j
    return -1
OPN={'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>'}
def neg(e):
    e=e.strip(); m=re.match(r'^((?:[^()&|<>=!?]|->|\((?:[^()]|\([^()]*\))*\))+?) ?(==|!=|<=|>=|<|>) ?((?:[^()&|<>=!?]|->|\((?:[^()]|\([^()]*\))*\))+)$',e)
    if m: return '%s %s %s'%(m.group(1),OPN[m.group(2)],m.group(3))
    if e.startswith('!') and re.match(r'^![\w.>\-\[\]]+$',e): return e[1:]
    if e.startswith('!(') and bal(e,1)==len(e)-1: return e[2:-1]
    if re.match(r'^[\w.>\-\[\]]+$',e): return '!'+e
    return '!(%s)'%e
def edits(s):
    """every small rewrite of a function's text"""
    b=bare(s); h=b.index('{')
    # types of parameters and locals
    for m in re.finditer(r'\b%s\b(?=\s+\**\w+\s*[;,)=\[])'%TY,b):
        if b[max(0,m.start()-9):m.start()].endswith('unsigned '): continue
        for t in ALT.get(m.group(0),[]): yield s[:m.start()]+t+s[m.end():]
    # the return type
    m=re.match(r'\s*(?:static )?(%s)(?=\s+\w+\()'%TY,b)
    if m:
        for t in ALT.get(m.group(1),[]): yield s[:m.start(1)]+t+s[m.end(1):]
    # order of the locals
    dl=[m for m in re.finditer(r'\n    (?:const |static |struct |unsigned )*\w+ [\w\s*,\[\]()]*;[^\n]*(?=\n)',b[h:]) if not re.match(r'\n    (return|goto|break|continue)\b',m.group(0))]
    run=[]
    for m in dl:
        if run and run[-1].end()!=m.start(): break
        run.append(m)
    if 1<len(run)<=14:
        L_=[s[h+m.start():h+m.end()] for m in run]; a0,a1=h+run[0].start(),h+run[-1].end()
        for i in range(len(L_)):
            for j in range(len(L_)):
                if i!=j and not(j==i+1): q=L_[:i]+L_[i+1:]; q.insert(j if j<i else j,L_[i]); yield s[:a0]+''.join(q)+s[a1:]
    # casts and masks
    for m in re.finditer(r'\((unsigned char|unsigned short|short|char|int|unsigned int)\) ?(?=[\w(*])',b[h:]):
        i=h+m.start(); yield s[:i]+s[h+m.end():]
        for t in ALT[m.group(1)][:2]: yield s[:i]+'(%s)'%t+s[h+m.end():]
    for m in re.finditer(r' & (255|65535|0xFF|0xFFFF)\b',b[h:]): yield s[:h+m.start()]+s[h+m.end():]
    # constants that a byte or a short makes the same
    for m in re.finditer(r' ([-+]) (\d+)\b(?!\.)',b[h:]):
        k=int(m.group(2)); o=m.group(1)
        for w in (256,65536):
            if w//2<=k<w: yield s[:h+m.start()]+' %s %d'%('-' if o=='+' else '+',w-k)+s[h+m.end():]
    for m in re.finditer(r'(?<=[=(,] )-(\d+)\b|(?<=[=(,] )(\d{5})\b',b[h:]):
        k=m.group(0); v=int(k); v2=v+65536 if v<0 else v-65536
        if -32768<=v<0 or 32768<=v<65536: yield s[:h+m.start()]+str(v2)+s[h+m.end():]
    # comparisons
    for m in re.finditer(r' (<|>|<=|>=|==|!=) ',b[h:]):
        i=h+m.start(); d=0; op=m.group(1)
        while i>0:
            ch=b[i-1]
            if ch in ')]': d+=1
            elif ch in '([':
                if d==0: break
                d-=1
            elif d==0 and (b[i-3:i] in('&& ','|| ') or ch in ';\n?:,'or b[i-7:i]=='return ' or b[i-2:i]=='= '): break
            i-=1
        j=h+m.end(); d=0
        while j<len(b):
            ch=b[j]
            if ch in '([': d+=1
            elif ch in ')]':
                if d==0: break
                d-=1
            elif d==0 and (b[j:j+4] in(' && ',' || ') or ch in ';\n?:,'): break
            j+=1
        l,r=s[i:h+m.start()],s[h+m.end():j].rstrip()
        if '\n' in l+r: continue
        sw={'<':'>','>':'<','<=':'>=','>=':'<=','==':'==','!=':'!='}[op]; tl=s[j-(len(s[h+m.end():j])-len(r)):j]
        yield s[:i]+'%s %s %s'%(r,sw,l)+tl+s[j:]
        if re.match(r'^-?\d+$',r) and op in('<','>','<=','>='):
            k=int(r); o2,k2={'<':('<=',k-1),'>=':('>',k-1),'>':('>=',k+1),'<=':('<',k+1)}[op]
            yield s[:i]+'%s %s %d'%(l,o2,k2)+tl+s[j:]
        if r=='0' and op in('==','!='): yield s[:i]+('!%s'%l if op=='==' and re.match(r'^[\w.>\-\[\]]+$',l) else l if op=='!=' else '!(%s)'%l)+tl+s[j:]
    # if / else turned
    for m in re.finditer(r'if \(',b[h:]):
        i=h+m.end()-1; j=bal(b,i)
        if j<0 or b[j+1:j+3]!=' {': continue
        k=bal(b,j+2,'{','}'); c=s[i+1:j]
        if k<0 or '\n' in c: continue
        if b[k+1:k+8]==' else {':
            q=bal(b,k+7,'{','}'); yield s[:i+1]+neg(c)+') '+s[k+7:q+1]+' else '+s[j+2:k+1]+s[q+1:]
        A=s[j+2:k+1]
        r1=re.search(r'return\b([^;]*);\s*\}$',bare(A))
        r2=re.match(r'\s*return\b([^;]*);',b[k+1:])
        if r1 and r2 and A.count(';')==1:
            x,y=r1.group(1).strip(),r2.group(1).strip(); ind=s[s.rfind('\n',0,h+m.start())+1:h+m.start()]; e=k+1+r2.end()
            yield s[:i+1]+neg(c)+') {\n%s    return %s;\n%s}\n%sreturn %s;'%(ind,y,ind,ind,x)+s[e:]
            yield s[:h+m.start()]+'return %s ? %s : %s;'%('(%s)'%c,x,y)+s[e:]
            yield s[:i+1]+c+') {\n%s    return %s;\n%s} else {\n%s    return %s;\n%s}'%(ind,x,ind,ind,y,ind)+s[e:]
            yield s[:i+1]+neg(c)+') {\n%s    return %s;\n%s} else {\n%s    return %s;\n%s}'%(ind,y,ind,ind,x,ind)+s[e:]
    for m in re.finditer(r'return ([^;?\n]+) \? ([^;:\n]+) : ([^;\n]+);',b[h:]):
        c,x,y=m.groups(); i=h+m.start(); yield s[:i]+'if (%s) {\n        return %s;\n    }\n    return %s;'%(c,x,y)+s[h+m.end():]; yield s[:i]+'if (%s) {\n        return %s;\n    }\n    return %s;'%(neg(c),y,x)+s[h+m.end():]; yield s[:i]+'return %s ? %s : %s;'%(neg(c),y,x)+s[h+m.end():]
    # operands
    for m in re.finditer(r' (\+|&|\||\^|\*) ',b[h:]):
        i=h+m.start(); d=0
        while i>0:
            ch=b[i-1]
            if ch in ')]': d+=1
            elif ch in '([':
                if d==0: break
                d-=1
            elif d==0 and (ch in ';\n,=?:<>!' and b[i-2:i]!='->' or b[i-7:i]=='return ' or b[i-3:i] in('&& ','|| ')): break
            i-=1
        while b[i]==' ': i+=1
        j=h+m.end(); d=0
        while j<len(b):
            ch=b[j]
            if ch in '([': d+=1
            elif ch in ')]':
                if d==0: break
                d-=1
            elif d==0 and (ch in ';\n,?:' or ch in '<>=!&|' and b[j-1]!='-'): break
            j+=1
        while b[j-1]==' ': j-=1
        l,r=s[i:h+m.start()],s[h+m.end():j]
        if l.strip() and r.strip() and '\n' not in l+r: yield s[:i]+r+' '+m.group(1)+' '+l+s[j:]
    for m in re.finditer(r'\n( *)([\w.>\-\[\]]+) ([-+|&^])= ([^;\n]+);',b[h:]):
        i=h+m.start(); yield s[:i]+'\n%s%s = %s %s %s;'%(m.group(1),m.group(2),m.group(2),m.group(3),m.group(4) if re.match(r'^[\w.>\-\[\]]+$',m.group(4)) else '(%s)'%m.group(4))+s[h+m.end():]
    # a step and the test after it
    X=r'[\w.>\-\[\]]+'
    for m in re.finditer(r'\n +(%s)(--|\+\+);[^\n]*\n( +)(if|while|switch) \(((?:\([\w ]+\) ?)?)\1\b'%X,b[h:]):
        i=h+m.start(); yield s[:i]+'\n%s%s (%s%s%s'%(m.group(3),m.group(4),m.group(5),m.group(2),m.group(1))+s[h+m.end():]
    for m in re.finditer(r'\n +(%s) ([-+|&]?=) ([^;\n]+);[^\n]*\n( +)(if|while|switch) \((!?)\1\b'%X,b[h:]):
        i=h+m.start(); yield s[:i]+'\n%s%s (%s(%s %s %s)'%(m.group(4),m.group(5),m.group(6),m.group(1),m.group(2),m.group(3))+s[h+m.end():]
    for m in re.finditer(r'\n( +)(if|while|switch) \((!?)\((%s) = ((?:[^()]|\([^()]*\))+)\)'%X,b[h:]):
        i=h+m.start(); yield s[:i]+'\n%s%s = %s;\n%s%s (%s%s'%(m.group(1),m.group(4),m.group(5),m.group(1),m.group(2),m.group(3),m.group(4))+s[h+m.end():]
    # calls the PS2 has one more of, or one less: a statement that is only a call goes away
    for m in re.finditer(r'\n +\w+\([^\n]*\);(?=\n)',b[h:]): yield s[:h+m.start()]+s[h+m.end():]
    # neighbouring statements
    st=[m for m in re.finditer(r'\n( +)[^\n{}]*;(?=\n)',b[h:])]
    for x,y in zip(st,st[1:]):
        if x.end()==y.start() and x.group(1)==y.group(1) and not re.search(r'\b(return|break|goto|continue)\b',x.group(0)+y.group(0)) and '(' not in x.group(0)[:0]:
            yield s[:h+x.start()]+s[h+y.start():h+y.end()]+s[h+x.start():h+x.end()]+s[h+y.end():]
    # x++ and friends in a for, 0 as a comparison with a pointer...: a value set and used once
    for m in re.finditer(r'\n    +(\w+) = ([^;\n]+);',b[h:]):
        v,e=m.group(1),s[h+m.start(2):h+m.end(2)]; rest=b[h+m.end():]
        if len(re.findall(r'\b%s\b'%v,rest))==1 and len(re.findall(r'\b%s = '%v,b))==1:
            z=re.search(r'\b%s\b'%v,rest); i=h+m.end()+z.start(); yield s[:h+m.start()]+s[h+m.end():i]+'(%s)'%e+s[i+len(v):]
def constswap(s,a,ws):
    """the constants the PS2's code has where this one's has others"""
    t=theirs(a); k=len(ws)
    A=[(x>>26,)+((x&63,) if x>>26==0 else ()) for x in t]; B=[(w>>26,)+((w&63,) if w>>26==0 else ()) for w,r in ws]
    out=set()
    import difflib
    for i,j,n in difflib.SequenceMatcher(None,B,A,autojunk=False).get_matching_blocks():
        for q in range(n):
            w,r=ws[i+q]; x=t[j+q]; op=w>>26
            if r or op in(0,1,2,3,4,5,6,7,0x11,20,21,22,23) or w&0xFFFF==x&0xFFFF or (w>>21)&31==29: continue
            p,c=w&0xFFFF,x&0xFFFF; sg=lambda v:v-65536 if v&0x8000 else v
            if op==15:
                import struct as st
                if 0x3800<=p<0x4F00 or 0xB800<=p<0xCF00: out.add(('f',st.unpack('<f',st.pack('<I',p<<16))[0],st.unpack('<f',st.pack('<I',c<<16))[0]))
                out.add((p<<16,c<<16)); continue
            out.add((sg(p),sg(c)))
            if op in(0xA,0xB): out.add((sg(p)-1,sg(c)-1))
    b=bare(s)
    for o in out:
        if o[0]=='f':
            for m in re.finditer(r'(?<![\w.])(\d+\.\d*(?:e-?\d+)?)f?\b',b):
                if abs(float(m.group(1))-abs(o[1]))<1e-6*max(1,abs(o[1])): yield s[:m.start()]+repr(abs(round(o[2],7)))+'f'+s[m.end():]
            continue
        p,c=o
        for m in re.finditer(r'(?<![\w.])(-?)(0x[0-9A-Fa-f]+|\d+)\b(?!\.)',b):
            v=int(m.group(2),0)*(-1 if m.group(1) else 1)
            for w in (v,-v):
                if w in(p,p&0xFFFF,p&0xFFFFFFFF) and (abs(w)>1 or p==w):
                    n=c if w==p else c&0xFFFF if w==(p&0xFFFF) else c&0xFFFFFFFF
                    if w!=v: n=-n
                    yield s[:m.start()]+(hex(n) if m.group(2)[:2]=='0x' and n>=0 else str(n))+s[m.end():]
def run(job):
    f,budget=job; t0=time.time(); base=os.path.basename(f)[:-2]
    tp='/tmp/x/tuned/%s.c'%base
    if os.path.exists(tp): src=open(tp).read()
    else:
        src=PT.noport(open(f,encoding='utf-8',errors='replace').read()); src=PT.code(src,PT.types); src=RL.relayout(src,'/tmp/x/aw')
        for a,b in FIX.get(base,[]): src=re.sub(a,b,src,flags=re.M)
    ch=PT.chunks(src); T={}
    for k,n,s in ch:
        if k=='func' and target(n): T[n]=target(n)
    # one PS2 function, one owner
    own={}
    for n,a in sorted(T.items(),key=lambda x:(x[0] not in M['amap'],x[0] not in M['pinned'])): own.setdefault(a,n)
    T={n:a for a,n in own.items()}
    if not T: return base,0,0,0,0
    J=lambda c:''.join(x[2] for x in c)
    # functions the PS2 does not have go, to compile less
    sc=scores(J(ch),T,base)
    if sc is None: return base,-1,0,0,0
    ok0=sum(v==0 for v in sc.values()); nc=0
    def better(new):
        """more of them match, none is lost; or the same ones and closer"""
        if new is None: return False
        if any(sc[n]==0 and new[n] for n in sc): return False
        cap=lambda d:min(d,60)
        return sum(cap(v) for v in new.values())<sum(cap(v) for v in sc.values())
    # 1. types of fields, variables and prototypes that functions still off use
    for rnd in range(int(os.environ.get('TYPES','2'))):
        ch0=J(ch); off=[s for k,n,s in ch if k=='func' and n in T and sc[n]]
        ids=set(re.findall(r'\w+',bare('\n'.join(off)))); ch_=0
        for ci,(k,n,s) in enumerate(ch):
            if k not in('type','data','decl','proto') or time.time()-t0>budget*.5: continue
            pos=0
            while True:
                b=bare(ch[ci][2]); m=re.compile(r'\b(unsigned char|unsigned short|unsigned int|char|short|int)\b(?=\s*\**\s*(\w*)\s*[;,)\[=]|\s+\w+\()').search(b,pos)
                if not m: break
                pos=m.end()
                nm=m.group(2) or n
                if k=='type' and nm not in ids or k!='type' and n not in ids: continue
                if k=='data' and '=' in b: 
                    if m.start()>b.index('='): break
                alts=[SGN[m.group(1)]] if k!='proto' else ALT[m.group(1)]
                for t in alts:
                    s2=ch[ci][2][:m.start()]+t+ch[ci][2][m.end():]
                    c2=ch[:]; c2[ci]=[k,n,s2]; nc+=1
                    # a prototype and its definition go together
                    new=scores(J(c2),T,base)
                    if better(new): ch=c2; sc=new; ch_+=1; pos=m.start()+len(t); break
        if not ch_: break
    ok1=sum(v==0 for v in sc.values())
    # 2. each function by itself: the file with only it
    F_=[(sc[n],i) for i,(k,n,s) in enumerate(ch) if k=='func' and n in T and 0<sc[n]<=40]; F_.sort()
    for _,i in F_:
        if time.time()-t0>budget: break
        n=ch[i][1]; pre=[]
        for q,(k,m,s) in enumerate(ch):
            if k=='func' and q!=i:
                b=bare(s); hd=' '.join(b[:b.index('{')].split())
                if 'static' in hd: hd=hd.replace('static ','')
                pre.append(hd+';\n' if q<i else '')
            elif k=='data' and re.search(r'\{[^}]*\bf_8C',s): pre.append(PT.declof(s) if '=' in s else s)
            else: pre.append(s)
        head=''.join(pre[:i]); one=lambda s:head+'\n'+s
        last={}
        def sc1(s):
            fs=comp(one(s),base+'1')
            if not fs or n not in fs: return 9999
            d=dist(T[n],fs[n]); last[hash(s)]=fs[n]
            if len(last)>4000: last.clear()
            return d
        cur=ch[i][2]; best=sc1(cur)
        if best==9999: continue
        start=time.time(); seen=set()
        while best and time.time()-start<max(2,min(40,budget/8)):
            imp=False
            for s2 in itertools.chain(constswap(cur,T[n],last[hash(cur)]) if hash(cur) in last else (),edits(cur)):
                hk=hash(s2)
                if hk in seen: continue
                seen.add(hk); nc+=1; d=sc1(s2)
                if d<best: best,cur,imp=d,s2,True; break
                if time.time()-start>40: break
            if not imp: break
        # combinations: a few changes at a time, keeping what is no worse
        if RAND and 0<best<=14:
            rnd_=random.Random(n); start=time.time(); base_,bd=cur,best; lim=RAND
            while bd and time.time()-start<lim:
                s2=base_; 
                for _ in range(rnd_.choice((1,1,2,2,3))):
                    E_=list(edits(s2))
                    if not E_: break
                    s2=rnd_.choice(E_)
                hk=hash(s2)
                if hk in seen: continue
                seen.add(hk); nc+=1; d=sc1(s2)
                if d<best: best,cur=d,s2; base_,bd=s2,d; start=time.time()
                elif d<=bd or (d<=best+2 and rnd_.random()<.05): base_,bd=s2,d
                elif rnd_.random()<.01: base_,bd=cur,best
        if cur!=ch[i][2]:
            c2=ch[:]; c2[i]=['func',n,cur]; 
            # its prototype follows it
            b=bare(cur); hd=' '.join(b[:b.index('{')].split())
            for q,(k,m,s) in enumerate(c2):
                if k=='proto' and m==n: c2[q]=['proto',n,re.match(r'((?:\s|/\*.*?\*/)*)',s,re.S).group(1)+hd+';\n']
            new=scores(J(c2),T,base)
            if better(new): ch=c2; sc=new
            else:
                c2=ch[:]; c2[i]=['func',n,cur]; new=scores(J(c2),T,base)
                if better(new): ch=c2; sc=new
    os.makedirs('/tmp/x/tuned',exist_ok=True); open(tp,'w').write(J(ch))
    ok2=sum(v==0 for v in sc.values())
    return base,len(T),ok0,ok1,ok2,nc,round(time.time()-t0)
RAND=float(os.environ.get('RAND','0'))
FIX={'chrpal':[(r'st = &g_8C111CF8',r'st = (void *)&g_8C111CF8')]}
if __name__=='__main__':
    budget=float(sys.argv[1]); names=sys.argv[2:]
    fs=sorted(glob.glob('/tmp/aw/src/game/*.c'),key=lambda f:-os.path.getsize(f))
    if names: fs=[f for f in fs if os.path.basename(f)[:-2] in names]
    tot=[0,0,0,0]
    with ProcessPoolExecutor(2) as ex:
        for r in ex.map(run,[(f,budget) for f in fs]):
            print(*r,flush=True)
            for i in range(4): tot[i]+=max(0,r[1+i])
    print('TOTAL pairs %d, matching %d -> types %d -> functions %d'%tuple(tot))
