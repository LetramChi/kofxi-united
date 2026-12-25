# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# st.py : turns dec.py's listing into structured C
import re,io,contextlib,sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__))); import dec
def listing(lo,hi):
    f=io.StringIO()
    with contextlib.redirect_stdout(f): dec.decomp(lo,hi)
    return f.getvalue().rstrip('\n').split('\n')
def dead(lo,hi):
    # an epilogue nobody reaches
    txt=[dec.u16(a) for a in range(lo,hi,2)]
    n=sum(1 for i,w in enumerate(txt) if w==0x000B)
    return n
NEG={'==':'!=','!=':'==','>=':'<','<':'>=','>':'<=','<=':'>','>=u':'<u','>u':'<=u'}
def split_top(c):
    d=0
    for i,ch in enumerate(c):
        if ch in '([': d+=1
        elif ch in ')]': d-=1
        elif d==0:
            m=re.match(r' (==|!=|>=u|<=u|>u|<u|>=|<=|>|<) ',c[i:])
            if m: return c[:i],m[1],c[i+len(m[0]):]
    return None
def cond(c,neg):
    m=re.fullmatch(r'!\((.*)\)',c)
    if m: return m[1] if neg else '!(%s)'%m[1]
    s=split_top(c)
    a,op,b=s
    if neg: op=NEG[op]
    op=op.rstrip('u')
    if b=='0' and op=='==' and False: return '!'+a
    return '%s %s %s'%(a,op,b)
class It: pass
def parse(lines):
    its=[];lab={}
    for l in lines[1:]:
        if re.fullmatch(r'L\w+:',l): lab[l[:-1]]=len(its); continue
        t=l.strip(); x=It(); x.t=t; x.k='s'
        m=re.fullmatch(r'if (NOT)?\((.*)\) goto (L\w+)',t)
        if m: x.k='c'; x.not_=bool(m[1]); x.c=m[2]; x.to=m[3]
        elif t.startswith('goto '): x.k='g'; x.to=t[5:]
        elif t.startswith('return'): x.k='r'
        elif t.startswith('switch:'):
            x.k='sw'; x.ent=[(int(a),b) for a,b in re.findall(r'(\d+):(L\w+)',t)]
        its.append(x)
    return its,lab
class S:
    def __init__(s,its,lab,mask=0,void=False): s.I=its;s.L=lab;s.mask=mask;s.n=0;s.void=void
    def at(s,l): return s.L.get(l,len(s.I))
    def jump(s,x): # expression true when the jump is taken
        return cond(x.c,x.not_)
    def fall(s,x): return cond(x.c,not x.not_)
    def run(s,i,hi,ctx):
        out=[]; I=s.I
        while i<hi:
            x=I[i]
            if x.k=='s':
                # do-while: some later backward cond jumps here
                e=s.dowhile(i,hi,ctx)
                if e and not getattr(x,'indo',0):
                    j,c=e; x.indo=1
                    out+=['do {']+ind(s.run(i,j,dict(ctx,brk=j+1,cont=None)))+['} while (%s);'%c]; i=j+1; continue
                # for loop
                r=s.loop(i,i+1,hi,ctx)
                if r: out+=r[0]; i=r[1]; continue
                out.append(x.t+';'); i+=1; continue
            if x.k=='r':
                out.append('RETURN %s;'%x.t[7:]); i+=1; continue
            if x.k=='g':
                r=s.loop(None,i,hi,ctx)
                if r: out+=r[0]; i=r[1]; continue
                t=s.at(x.to)
                if t==ctx.get('end') and i==hi-1: i+=1; continue
                if t==ctx.get('brk'): out.append('break;')
                elif t==ctx.get('cont'): out.append('continue;')
                elif t==hi and i==hi-1: pass
                else: out.append('goto %s;'%x.to)
                i+=1; continue
            if x.k=='sw' or (x.k=='c'):
                r=s.switch(i,hi,ctx)
                if r: out+=r[0]; i=r[1]; continue
            if x.k=='c':
                r=s.iff(i,hi,ctx); out+=r[0]; i=r[1]; continue
            out.append('/* ?? %s */'%x.t); i+=1
        return out
    def dowhile(s,i,hi,ctx):
        for j in range(i,hi):
            y=s.I[j]
            if y.k=='c' and s.at(y.to)==i and j>i-1:
                # not a for loop body
                if not any(z.k=='g' and i<s.at(z.to)<=j for z in s.I[max(0,i-1):i]): return j,s.jump(y)
        return None
    def loop(s,init,g,hi,ctx):
        I=s.I
        if g>=hi or I[g].k!='g': return None
        c=s.at(I[g].to); b=g+1
        if c<=b or c>=hi: return None
        # condition items c..: [stmts] cond
        j=c
        if I[j].k!='c': return None
        y=I[j]
        if s.at(y.to)==b: exp=s.jump(y); end=j+1
        elif j+1<hi and I[j+1].k=='g' and s.at(I[j+1].to)==b and s.at(y.to)==j+2: exp=s.fall(y); end=j+2
        else: return None
        inc=c
        step=''
        if init is not None:
            m=re.fullmatch(r'(\S+) = (.*)',I[init].t)
            if m and re.search(r'(^|\W)%s\W'%re.escape(m[1]),exp+' '):
                k=c-1
                if I[k].k=='s' and I[k].t.startswith(m[1]+' = '):
                    body=s.run(b,k,dict(ctx,brk=end,cont=k,end=None))
                    return ['for (%s; %s; %s) {'%(I[init].t,exp,I[k].t)]+ind(body)+['}'],end
            return None
        body=s.run(b,c,dict(ctx,brk=end,cont=c,end=None))
        return ['while (%s) {'%exp]+ind(body)+['}'],end
    def switch(s,i,hi,ctx):
        I=s.I
        j=i; cases=[]; ex=None
        if I[i].k=='sw':
            return s.swbody('SW',[(a,s.at(b)) for a,b in I[i].ent],None,i+1,hi,ctx)
        # range check then table
        if I[i].k=='c' and i+1<hi and I[i+1].k=='sw':
            m=split_top(I[i].c); e=m[0]; D=s.at(I[i].to); off=0
            mm=re.fullmatch(r'\((.*) ([-+]) (\d+)\)',e)
            if mm: e=mm[1]; off=int(mm[3])*(1 if mm[2]=='-' else -1)
            return s.swbody(e,[(a+off,s.at(b)) for a,b in I[i+1].ent],D,i+2,hi,ctx)
        while j<hi and I[j].k=='c' and not I[j].not_:
            m=split_top(I[j].c) if not I[j].c.startswith('!(') else None
            if not m or m[1]!='==' or not re.fullmatch(r'-?\d+',m[2]) or (ex is not None and m[0]!=ex) or s.at(I[j].to)<=j: break
            ex=m[0]; cases.append((int(m[2]),s.at(I[j].to))); j+=1
        if len(cases)<2 or j>=hi or I[j].k!='g': return None
        return s.swbody(ex,cases,s.at(I[j].to),j+1,hi,ctx)
    def swbody(s,ex,cases,D,b,hi,ctx):
        I=s.I; mx=max(t for _,t in cases)
        end=None
        cand=[s.at(I[k].to) for k in range(b,hi) if I[k].k=='g' and s.at(I[k].to)>mx and k<max(mx,D or 0)+400]
        if D is None: D=max(cand) if cand else hi
        # end: target of gotos that leave the cases
        if D>=mx:
            c2=[s.at(I[k].to) for k in range(b,D) if I[k].k=='g' and s.at(I[k].to)>=D]
            end=max(c2) if c2 else D
        else: end=max(cand) if cand else hi
        if end>hi: end=hi
        starts={}
        for v,t in cases:
            starts.setdefault(t,[]).append('case %d:'%v)
        if D<end or (D in starts and D!=end): starts.setdefault(D,[]).append('default:')
        ks=sorted(starts); out=['switch (%s) {'%ex]
        for n,k in enumerate(ks):
            if k>=end: 
                out+=starts[k]+['    break;']; continue
            e=ks[n+1] if n+1<len(ks) and ks[n+1]<end else end
            body=s.run(k,e,dict(ctx,brk=end,end=None))
            if body and re.match(r'(break|RETURN|goto|continue)',body[-1]): pass
            elif e==end: body.append('break;')
            out+=starts[k]+ind(body)
        return out+['}'],end
    def iff(s,i,hi,ctx):
        I=s.I
        # longest chain
        j=i
        while j+1<hi and I[j+1].k=='c' and (j+1) not in s.targets_from_outside(i,j+1): j+=1
        while True:
            B=j+1; F=s.at(I[j].to)
            ok=F>j and all(s.at(I[k].to) in(F,B) for k in range(i,j))
            if ok or j==i: break
            j-=1
        x=I[i]; F=s.at(I[j].to); B=j+1
        if F<=j: return ['if (%s) goto %s; /* back */'%(s.jump(I[j]),I[j].to)],j+1
        if F==ctx.get('cont') and F<=hi and F!=hi or F>hi:
            if F==ctx.get('brk'): return ['if (%s) {'%s.jump(I[j]),'    break;','}'],j+1
            if F==ctx.get('cont'): return ['if (%s) {'%s.jump(I[j]),'    continue;','}'],j+1
            if F>hi: return ['if (%s) goto %s;'%(s.jump(I[j]),I[j].to)],j+1
        e=s.fall(I[j]); terms=[('&',e)]
        mixed=any(s.at(I[k].to)==B for k in range(i,j))
        nest=False
        if j>i and mixed and s.at(I[i].to)==F and s.at(I[i].to)!=B:
            pk=(s.mask>>s.n)&1; s.n+=1
            if pk and not (F-1>=B and I[F-1].k=='g'):
                r=s.iff(i+1,F if F<=hi else hi,dict(ctx,end=F)) if False else (s.run(i+1,F,dict(ctx,end=F)),F)
                return ['if (%s) {'%s.fall(I[i])]+ind(r[0])+['}'],F
        if j>i and not mixed:
            nest=(s.mask>>s.n)&1; s.n+=1
        # else part
        el=None; bend=F
        if F-1>=B and I[F-1].k=='g' and F<=hi:
            M=s.at(I[F-1].to)
            if F<M<=hi and M!=ctx.get('cont') : el=(F,M); bend=F-1
        body=s.run(B,bend,dict(ctx,end=F))
        if nest:
            cs=[s.fall(I[k]) for k in range(i,j+1)]
            out=body
            for c in reversed(cs): out=['if (%s) {'%c]+ind(out)+['}']
            if el: out[-1:]=['} else {']+ind(s.run(el[0],el[1],ctx))+['}']
            return out,(el[1] if el else F)
        for k in range(j-1,i-1,-1):
            if s.at(I[k].to)==F: e='%s && %s'%(p(s.fall(I[k])),e if '||' not in e else '('+e+')')
            else: e='%s || %s'%(s.jump(I[k]),e)
        out=['if (%s) {'%e]+ind(body)
        if el:
            eb=s.run(el[0],el[1],ctx)
            if len(eb) and eb[0].startswith('if (') and eb[-1]=='}' and s.single(eb): out+=['} else '+eb[0]]+eb[1:]
            else: out+=['} else {']+ind(eb)+['}']
            return out,el[1]
        return out+['}'],F
    def single(s,eb):
        d=0
        for k,l in enumerate(eb):
            if l.startswith('}') and not l.endswith('{') and k<len(eb)-1: return False
            if k and not l.startswith((' ','}')): return False
        return True
    def targets_from_outside(s,i,j): return set()
def p(e): return e
def ind(b): return ['    '+l for l in b]
def fix(l):
    # C dressing
    l=l.replace('(uchar)((ushort)s68->w0)','(s68->w0 & 255)').replace('(uchar)','').replace('(ushort)','')
    l=re.sub(r'(\S+) = \(\1 ([|&+-]) ([^()]+|\(.*\))\)(;|$|\))',lambda m:'%s %s= %s%s'%(m[1],m[2],m[3],m[4]),l)
    l=re.sub(r'(\S+) \+= 1(;|$|\))',r'\1++\2',l); l=re.sub(r'(\S+) -= 1(;|$|\))',r'\1--\2',l)
    def inv(m):
        v=int(m[1],0)&0xFFFFFFFF; n=(~v)&0xFFFFFFFF
        return '&= ~%s'%(n if n<70000 else '0x%X'%n) if v&0x80000000 else m[0]
    l=re.sub(r'&= (-?\w+)',lambda m: inv(m) if re.fullmatch(r'-?\d+|0x\w+',m[1]) else m[0],l)
    l=l.replace('>>u','>>').replace('(uchar)','').replace('(ushort)','')
    l=re.sub(r'(g_\w{8})\.[bwl]\b',r'\1',l)
    l=re.sub(r'(->p520)->b0\b',r'\1[0]',l)
    return l
def func(lo,hi,mask=0,ren=None,types=None,void=None,raw=False):
    L=listing(lo,hi); its,lab=parse(L); st=S(its,lab,mask)
    b=st.run(0,len(its),{})
    st.L0=L
    return b,st

def tidy(l):
    l=fix(l)
    for a,b in ((r'\(\((\w+) << 3\) \+ \1\) << 3',r'\1 * 72'),):
        pass
    X=r'((?:[\w>-]|\[\w+\])+)'
    l=re.sub(r'\(\(\('+X+r' << 3\) \+ \1\) << 3\)',r'\1 * 72',l)
    l=re.sub(r'\(\('+X+r' << 1\) \+ \(\1 << 2\)\)',r'\1 * 6',l)
    l=re.sub(r'\(\(\('+X+r' << 1\) \+ \1\) << 3\)',r'\1 * 24',l)
    l=re.sub(r'\(\('+X+r' << 3\) \+ \1\)',r'\1 * 9',l)
    l=re.sub(r'\(\('+X+r' << 2\) \+ \1\)',r'\1 * 5',l)
    l=re.sub(r'\(\('+X+r' << 1\) \+ \1\)',r'\1 * 3',l)
    l=re.sub(r'\('+X+r' << ([1-5])\)',lambda m:'%s * %d'%(m[1],1<<int(m[2])),l)
    # strip one redundant outer paren of an assignment
    m=re.fullmatch(r'(\s*\S+ [-+|&]?= )\((.*)\);',l)
    if m and bal(m[2]): l=m[1]+m[2]+';'
    l=re.sub(r'\(long\)\((.*)\)(;|\)$)',lambda m:'(long)(%s)%s'%(unp(m[1]),m[2]),l)
    l=re.sub(r'!= 0\)( \{|;|$)',r'!= 0)\1',l)
    return l
def unp(x):
    while x.startswith('(') and x.endswith(')') and bal(x[1:-1]): x=x[1:-1]
    return x
def bal(x):
    d=0
    for c in x:
        d+=(c=='(')-(c==')')
        if d<0: return False
    return d==0
TY={'o':'FTR *','q':'FTR *','p':'unsigned char *','c':'char ','u':'unsigned char ','h':'unsigned short ','s':'short ','l':'long ','ul':'unsigned long ','t':'TASK *','P':'unsigned short *','b':'BULLET *','f':'float ','cc':'char *','lp':'long *'}
SIZE={}  # sizes of other types, arrays and structs
def cfunc(addr,end,spec,mask=0):
    """spec: 'ret(params) s24=o:o s20=q:q s8=i ...'  type after ':' (TY), long by default"""
    ret,rest=spec.split('(',1); params,rest=rest.split(')',1)
    B,S_=func(addr,end,mask)
    names={}; decl=[]
    np=len([x for x in params.split(',') if x.strip() and x.strip()!='void'])
    for w in rest.split():
        if w[0]=='!': continue
        sl,nmx=w.split('='); nm_,_,ty=nmx.partition(':'); names[sl]=nm_
        decl.append((int(re.sub(r'\D','',sl)),nm_,ty or 'l'))
    pn=[re.findall(r'\w+',x)[-1] for x in params.split(',') if x.strip() and x.strip()!='void']
    out=[]
    b=[]
    for l in B:
        if re.fullmatch(r's\d+(\.\w)? = f?r\d+;',l): continue
        b.append(l)
    txt='\n'.join(tidy(l) for l in b)
    for sl,n in names.items(): txt=re.sub(r'\b%s(\.[bwf])?\b(?!\.)'%sl,n,txt)
    un=sorted(set(re.findall(r'\bs\d+\b(?:\.\w)?',txt)))
    if ret.strip()=='void': txt=re.sub(r'RETURN .*;','return;',txt)
    else: txt=re.sub(r'RETURN (.*);',lambda m:'return %s;'%unp(m[1]),txt)
    SZ=dict({'c':1,'u':1,'h':2,'s':2},**SIZE)
    full=[]; low=None
    for o,n,t in sorted(decl,key=lambda x:-x[0]):
        if low is not None and addr!=0x8C0E5C90 and (low//4*4)-((o+SZ.get(t,4)+3)//4*4)>=4:
            g=(low//4*4)-((o+SZ.get(t,4)+3)//4*4); full.append((o+SZ.get(t,4),'unk%d%s'%(low//4*4-g,'' if g==4 else '[%d]'%(g//4)),'l'))
        full.append((o,n,t)); low=o
    if low is not None and low//4*4>0 and addr!=0x8C0E5C90:
        g=low//4*4; full.append((-1,'unk0%s'%('' if g==4 else '[%d]'%(g//4)),'l'))
    if len(set(x[0] for x in full))!=len(full): print('dup',hex(addr))
    decl=full
    d=''.join('    %s%s;\n'%(TY[t],n) for o,n,t in decl if n not in pn)
    r='%s f_%08X(%s)\n{\n%s%s%s\n}\n'%(ret.strip(),addr,params,d,'\n' if d else '',''.join('    '+l+'\n' if l.strip() else '\n' for l in txt.split('\n')).rstrip('\n'))
    return r,un
