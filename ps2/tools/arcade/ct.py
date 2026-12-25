# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""tries one small rewrite at a time on every function that does not match yet: conditions, operand order, masks"""
import sys; sys.path.insert(0,'/tmp/x')
from ed import *
import collections
from concurrent.futures import ThreadPoolExecutor
def par(s,i):
    d=0
    for j in range(i,len(s)):
        if s[j]=='(':d+=1
        elif s[j]==')':
            d-=1
            if not d: return j
    return -1
def atoms(c):
    "the pieces of a condition between && and ||, at the top level"
    out=[];d=0;st=0;i=0
    while i<len(c):
        if c[i] in'([':d+=1
        elif c[i] in')]':d-=1
        elif d==0 and c[i:i+2] in('&&','||'): out.append((st,i)); st=i+2; i+=1
        i+=1
    out.append((st,len(c))); return out
def edits(x):
    b=x.index('\n{')
    for m in re.finditer(r'\b(if|while) \(',x):
        if m.start()<b: continue
        i=m.end()-1; j=par(x,i); c=x[i+1:j]
        for s,e in atoms(c):
            a=c[s:e]; t=a.strip(); lead=a[:len(a)-len(a.lstrip())]; tail=a[len(a.rstrip()):]
            alt=[]
            if t.startswith('!') and not re.search(r'&&|\|\|',t):
                u=t[1:]; alt.append(u+' == 0')
            elif t.endswith(' == 0'): alt.append('!('+t[:-5]+')' if re.search(r'[ ]',t[:-5]) and not t.startswith('(') else '!'+t[:-5])
            elif t.endswith(' != 0'): alt.append(t[:-5])
            elif not re.search(r'[<>]=? |[=!]= | = |&&|\|\|',re.sub(r'->|<<|>>','',t)): alt.append(('(%s)'%t if ' ' in t and not (t[0]=='(' and par(t,0)==len(t)-1) else t)+' != 0')
            q=re.match(r'^(.*\S) (==|!=) (\S.*)$',t)
            if q and '(' not in q[3][:1]: alt.append('%s %s %s'%(q[3],q[2],q[1]))
            for z in alt: yield x[:i+1+s]+lead+z+tail+x[i+1+e:]
    for m in re.finditer(r'\((\d+) << (\w+)\) & ([\w\[\]\.>-]+)',x): yield x[:m.start()]+'%s & (%s << %s)'%(m[3],m[1],m[2])+x[m.end():]
    for m in re.finditer(r'\b1 << (\w+) & ([\w\[\]\.>-]+)',x): yield x[:m.start()]+'%s & 1 << %s'%(m[2],m[1])+x[m.end():]
    for m in re.finditer(r'1 << \((\w+) \+ (\d)\)',x): yield x[:m.start()]+'(1 << %s) << %s'%(m[1],m[2])+x[m.end():]
    for m in re.finditer(r'&= (\d+|0x[0-9A-F]+);',x):
        v=int(m[1],0); 
        for w in(0xFF,0xFFFF):
            if v<=w and bin(w^v).count('1')<=3 and v!=w: yield x[:m.start()]+'&= ~0x%X;'%(w^v)+x[m.end():]
    for m in re.finditer(r'\(([^()]+)\) (\w+);|',''): pass
    for m in re.finditer(r'(?<=[(,=] )([\w\[\]\.>-]+) ([+*]) ([\w\[\]\.>-]+)(?=[;,)])',x): yield x[:m.start()]+'%s %s %s'%(m[3],m[2],m[1])+x[m.end():]
    for m in re.finditer(r'\n( +)([\w\[\]\.>-]+) = \2 ([|&^+*-]) ',x): yield x[:m.start()]+'\n%s%s %s= '%(m[1],m[2],m[3])+x[m.end():]
    for m in re.finditer(r'\n( +)([\w\[\]\.>-]+) ([|&^+-])= ',x): yield x[:m.start()]+'\n%s%s = %s %s '%(m[1],m[2],m[2],m[3])+x[m.end():]

TY=['int','short','unsigned short','unsigned char','unsigned int','char','signed char']
def more(x):
    b=x.index('\n{')
    # comparisons with the next number, and turned round
    for m in re.finditer(r' (>|>=|<|<=) (\d+)(?=\)| &&| \|\||;)',x[b:]):
        o,v=m[1],int(m[2]); q={'>':('>=',v+1),'>=':('>',v-1),'<':('<=',v-1),'<=':('<',v+1)}[o]
        if q[1]>=0: yield x[:b+m.start()]+' %s %d'%q+x[b+m.end():]
    # a = v + a
    for m in re.finditer(r'\n( +)(\S+) = ([^\n;()]+?) ([+|&^]) \2;',x): yield x[:m.start()]+'\n%s%s %s= %s;'%(m[1],m[2],m[4],m[3])+x[m.end():]
    # returns
    for m in re.finditer(r'\n( +)if \(([^\n]+)\) \{\n +return ([^\n;]+);\n +\}\n +return ([^\n;]+);',x):
        yield x[:m.start()]+'\n%sif (!(%s)) {\n%s    return %s;\n%s}\n%sreturn %s;'%(m[1],m[2],m[1],m[4],m[1],m[1],m[3])+x[m.end():]
        yield x[:m.start()]+'\n%sreturn %s ? %s : %s;'%(m[1],m[2],m[3],m[4])+x[m.end():]
    L=x.split('\n'); i0=next(i for i,l in enumerate(L) if l=='{'); i1=i0+1
    while i1<len(L) and re.match(r'^    (struct )?[A-Za-z_][\w ]*[ *]\**\w+(\[[^\]]*\])*( = [^;]*)?;',L[i1]) and not L[i1].startswith('    return'): i1+=1
    D=L[i0+1:i1]
    # types of the variables
    for i,l in enumerate(D):
        m=re.match(r'^    (%s) (\w+)(;| = .*;)'%'|'.join(sorted(TY,key=len,reverse=True)),l)
        if m:
            for t in TY:
                if t!=m[1]: yield '\n'.join(L[:i0+1]+D[:i]+['    %s %s%s'%(t,m[2],m[3])+l[m.end():]]+D[i+1:]+L[i1:])
    # order of the variables
    for i in range(len(D)):
        for j in range(len(D)):
            if j!=i and j!=i-1:
                R=D[:i]+D[i+1:]; R.insert(j,D[i]); yield '\n'.join(L[:i0+1]+R+L[i1:])
    # neighbouring statements
    st=re.compile(r'^( +)[^\s{}].*[^:{},]$')
    for i in range(i1,len(L)-1):
        a,c=L[i],L[i+1]
        if a.endswith(';') and c.endswith(';') and ' = ' in a and ' = ' in c and len(a)-len(a.lstrip())==len(c)-len(c.lstrip()) and st.match(a):
            l,r_=a.strip().split(' = ',1); l2,r2=c.strip().split(' = ',1)
            if l not in r2 and l2 not in r_ and l!=l2 and l.split('->')[0].split('.')[0]!=r2.rstrip(';') and not('(' in r_ and '(' in r2):
                b0=re.match(r'\w+$',l); b1=re.match(r'\w+$',l2)
                if b0 and re.search(r'\b%s\b'%l,c) or b1 and re.search(r'\b%s\b'%l2,a): continue
                yield '\n'.join(L[:i]+[c,a]+L[i+2:])
L=[l.split() for l in open('/tmp/x/nx.txt')]
LIM=int(sys.argv[2]) if len(sys.argv)>2 else 9999
by=collections.defaultdict(list)
for d,b,n,a,z in L:
  if int(d)<LIM: by[b].append((int(d),n))
BUD=float(sys.argv[1]) if len(sys.argv)>1 else 60
def one(b):
    import time
    p='/tmp/x/tuned/%s.c'%b; out=[]
    for d,n in by[b]:
        t0=time.time(); s=open(p).read(); cur=[x for k,m,x in T.PT.chunks(s) if k=='func' and m==n]
        if not cur: continue
        cur=cur[0]; orig=cur; tag='ct_'+b
        def sc(x):
            fs=T.comp(s.replace(orig,x),tag)
            return T.dist(T.target(n),fs[n]) if fs and n in fs else 9999
        best=first=sc(cur); go=True
        while go and best and time.time()-t0<BUD:
            go=False
            for y in list(edits(cur))+list(more(cur)):
                if time.time()-t0>BUD: break
                v=sc(y)
                if v<best: best=v; cur=y; go=True; break
        if best<first:
            s=open(p).read()
            fs=T.comp(s,tag); T2=T.comp(s.replace(orig,cur),tag)
            Tt={m:T.target(m) for k,m,_ in T.PT.chunks(s) if k=='func' and T.target(m)}
            if orig in s and all(T.dist(a,T2[m])==0 for m,a in Tt.items() if m in fs and m in T2 and T.dist(a,fs[m])==0): open(p,'w').write(s.replace(orig,cur)); print(b,n,first,'->',best,flush=True)
if __name__=='__main__':
    with ThreadPoolExecutor(2) as e: list(e.map(one,sorted(by,key=lambda b:-len(by[b]))))
