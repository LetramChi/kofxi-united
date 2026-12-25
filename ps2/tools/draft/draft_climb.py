# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""second pass: drafts with every function's signature as context, fixed so they compile, then hill-climbing over small rewrites"""
import re,sys,os,json,subprocess,itertools
ARGV=sys.argv[:]; sys.argv=['x']; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import draft_first as A
from concurrent.futures import ProcessPoolExecutor
import fmatch as F
LIM=int(os.environ.get('LIM','12'))
B='mwcps2-3.0.1b198-051011'
def comp(src,name,addr,tag,fix=8):
    """score of a source, adding the casts the compiler asks for. (score, source)"""
    p=A.ROOT+'/build/draft/%s.c'%tag; pre=A.HDR.count('\n')
    for _ in range(fix+1):
        open(p,'w').write(A.HDR+src)
        obj=A.ROOT+'/build/draft/%s.o'%tag
        folder=os.path.realpath(A.ROOT+'/tools/mwcc/'+B)
        r=subprocess.run(['setarch','x86_64','-R','-L',A.ROOT+'/tools/wibo','./mwccps2.exe','-c']+F.DEFAULT_OPTS.split()+[p,'-o',obj],cwd=folder,capture_output=True,text=True)
        t=r.stdout+r.stderr
        if r.returncode==0: break
        lines=src.split('\n'); done=False; ls=t.split('\n')
        for i,l in enumerate(ls):
            m=re.match(r"#\s+(\d+): ",l)
            if not m: continue
            msg=' '.join(x.strip('# ').strip() for x in ls[i+1:i+6])
            n=int(m.group(1))-pre-1
            if not 0<=n<len(lines): return (9999,src)
            k=re.search(r"illegal implicit conversion from '([^']*)' to ?#? ?'([^']*)'",re.sub(r'\s+',' ',msg))
            if k:
                to=re.sub(r'\bsigned char\b','s8',k.group(2)).strip(); L=lines[n]
                if '(*' in to or '(' in to: return (9999,src)
                a=re.match(r'(\s*)(return|[^=]*[^=!<>]=)\s+([^=].*);(.*)$',L)
                if a and '('+to+')' not in a.group(3)[:len(to)+3]:
                    lines[n]='%s%s (%s) (%s);%s'%(a.group(1),a.group(2),to,a.group(3),a.group(4)); done=True; break
            return (9999,src)
        if not done: return (9999,src)
        src='\n'.join(lines)
    else: return (9999,src)
    try: fs=F.functions(obj)
    except BaseException: return (9999,src)
    if name not in fs: return (9999,src)
    ours=fs[name]; bad,_=F.compare(A.data,addr,ours)
    return (len(bad),src,len(ours)*4)
LOADS={'lbu':'u8','lb':'s8','lhu':'u16','lh':'s16','lw':'s32','lwc1':'f32','sb':'s8','sh':'s16','sw':'s32','swc1':'f32','ld':'s64','sd':'s64'}
def balanced(s,i):
    d=0
    for j in range(i,len(s)):
        if s[j]=='(': d+=1
        elif s[j]==')':
            d-=1
            if d==0: return j
    return -1
def deref(src,T):
    """*(expr) -> *(T *)(expr)"""
    out='';i=0
    while i<len(src):
        if src.startswith('*(',i) and re.search(r'(^|[=(,!~;&|<>?:+\-]|return|\n) *$',src[max(0,i-9):i]) and not re.match(r'\*\((s8|u8|s16|u16|s32|u32|s64|f32|s128) \*',src[i:]) and not re.search(r'\) ?$',src[:i]):
            out+='*(%s *)'%T; i+=1; continue
        out+=src[i]; i+=1
    return out
def prep(c,name):
    c=re.sub(r'\bvoid \*','s8 *',c); c=re.sub(r'\bM2C_UNK \*','s8 *',c)
    syms=re.findall(r'^extern M2C_UNK (\w+);',c,re.M)
    for s in syms:
        c=re.sub(r'^extern M2C_UNK %s;'%s,'extern s8 %s[];'%s,c,flags=re.M); c=re.sub(r'&%s\b'%s,s,c)
    c=re.sub(r'\bM2C_UNK\b(?=\s+\w+\()','s32',c)
    c=re.sub(r'\*(var_\w+|temp_\w+)\(',r'(*\1)(',c)
    c=re.sub(r'\bM2C_UNK\b','s32',c)
    c=re.sub(r'\bs8 (\*, 0x[0-9A-F]+|\*, \d)(\)+ = 0x[89A-F][0-9A-F]U?;)',r'u8 \1\2',c)
    c=re.sub(r'\bs16 (\*, 0x[0-9A-F]+|\*, \d)(\)+ = 0x[89A-F][0-9A-F]{3}U?;)',r'u16 \1\2',c)
    for g in re.findall(r'^    +(D_\w+) = 0x[89A-F][0-9A-F]U?;',c,re.M): c=c.replace('extern s8 %s;'%g,'extern u8 %s;'%g)
    for g in re.findall(r'^    +(D_\w+) = 0x[89A-F][0-9A-F]{3}U?;',c,re.M): c=c.replace('extern s16 %s;'%g,'extern u16 %s;'%g)
    SZ={'s16':2,'u16':2,'s32':4,'u32':4,'f32':4}
    for t,v in re.findall(r'^    (s16|u16|s32|u32|f32) \*(\w+);',c,re.M):
        c=re.sub(r'\b%s (\+=|-=) (0x[0-9A-F]+|\d+);'%v,lambda k:'%s %s %d;'%(v,k.group(1),int(k.group(2),0)//SZ[t]),c)
    for t,v in re.findall(r'^    (s8|s16|u16|s32|u32|f32|u8) \*\*(\w+);',c,re.M):
        c=re.sub(r'\b%s (\+=|-=) (0x[0-9A-F]+|\d+);'%v,lambda k:'%s %s %d;'%(v,k.group(1),int(k.group(2),0)//4),c)
    i=0
    while True:
        i=c.find('*(',i)
        if i<0: break
        j=balanced(c,i+1)
        if j>0 and c[j+1:j+2]=='(' and re.search(r'[=(;{}\n,!] *$',c[max(0,i-6):i]): c=c[:i]+'(*(s32 (**)())'+c[i+1:j+1]+')'+c[j+1:]; i+=20
        i+=2
    m=re.search(r'^([^\n;=]*\b%s\()([^;{]*)\) \{'%name,c,re.M)
    if m and m.group(2).strip()!='void':
        ps=[p.strip() for p in m.group(2).split(',')]; have={}
        ok=True
        for p in ps:
            k=re.search(r'\barg(\d)$',p)
            if not k: ok=False;break
            have[int(k.group(1))]=p
        if ok and have:
            new=', '.join(have.get(i,'s32 arg%d'%i) for i in range(max(have)+1))
            c=c[:m.start(2)]+new+c[m.end(2):]
            c=re.sub(r'^([^\n;{]*\b%s\()[^;{]*\);[^\n]*\n'%name,'',c,flags=re.M)
    return c
def neg(e):
    """the opposite of a condition"""
    k=re.match(r'^((?:[^()&|<>=!]|\([^()]*(?:\([^()]*\)[^()]*)*\))+) (==|!=|<|>=|>|<=) ((?:[^()&|<>=!]|\([^()]*(?:\([^()]*\)[^()]*)*\))+)$',e)
    if k: return '%s %s %s'%(k.group(1),{'==':'!=','!=':'==','<':'>=','>=':'<','>':'<=','<=':'>'}[k.group(2)],k.group(3))
    if e.startswith('!(') and balanced(e,1)==len(e)-1: return e[2:-1]
    return '!(%s)'%e
def rewrites(c,name):
    """every single small rewrite of a source"""
    m=re.search(r'^[^\n;=]*\b%s\(([^;{]*)\) \{'%name,c,re.M)
    if not m: return
    head,body=c[:m.end()],c[m.end():]
    # narrower parameters
    for p in re.finditer(r'\b(\w+) (arg\d)\b',m.group(1)):
        ty,a=p.groups()
        for t2,pat in (('u8',r'\(?%s & 0xFF(?!F)\)?'),('u16',r'\(?%s & 0xFFFF\)?'),('s8',r'\(s8\) %s\b'),('s16',r'\(s16\) %s\b')):
            if re.search(pat%a,body):
                h=c[:m.start(1)]+m.group(1).replace('%s %s'%(ty,a),'%s %s'%(t2,a))+c[m.end(1):m.end()]
                b=re.sub(r'\(%s & 0xFF(FF)?\)'%a,a,body) if t2[0]=='u' else re.sub(r'\(s(8|16)\) %s\b'%a,a,body)
                b=re.sub(r'%s & 0xFF(FF)?\b'%a,a,b) if t2[0]=='u' else b
                yield h+b
        for t2 in ('u8','u16','s8','s16','u32'):
            if ty!=t2 and ty in('s32','u8','u16','s8','s16'): yield c[:m.start(1)]+m.group(1).replace('%s %s'%(ty,a),'%s %s'%(t2,a))+c[m.end(1):]
    # return type
    r=re.search(r'^(\w+) (\**)(?=%s\([^;]*\) \{)'%name,c,re.M)
    if r and not r.group(2):
        for t2 in ('s32','u8','s8','u16','s16','u32'):
            if r.group(1) not in('void',t2): yield c[:r.start()]+t2+' '+c[r.end():]
    # prototypes: narrower parameters for the callee, or none said
    for p in re.finditer(r'^(\w+ \**)(func_\w+|\w+)\(([^)]*)\);',c,re.M):
        ps=[x.strip() for x in p.group(3).split(',')] if p.group(3).strip() not in('','void') else []
        for i,x in enumerate(ps):
            if x in('s32','u32','u8','u16','s8','s16'):
                for t2 in ('u8','u16','s16','s8','s32'):
                    if t2!=x:
                        q=ps[:]; q[i]=t2; yield c[:p.start(3)]+', '.join(q)+c[p.end(3):]
                        if t2[0]=='u':
                            mask='0xFF' if t2=='u8' else '0xFFFF'
                            z=re.sub(r'\b(%s\([^;]*?)(\w+) & %s\b'%(p.group(2),mask),r'\1\2',c[p.end():])
                            if z!=c[p.end():]: yield c[:p.start(3)]+', '.join(q)+c[p.end(3):p.end()]+z
        if ps: yield c[:p.start(3)]+c[p.end(3):]
        t0=p.group(1).strip()
        for t2 in ('u8','s8','u16','s16','s32'):
            if t0 in('s32','u8','s8','u16','s16','u32') and t2!=t0: yield c[:p.start(1)]+t2+' '+c[p.end(1):]
        mm=re.search(r'\b%s\('%p.group(2),body)
        if mm:
            j=balanced(body,mm.end()-1)
            k=re.match(r' & (0xFF|0xFFFF)\b',body[j+1:]) if j>0 else None
            if k and t0 in('s32','u32','u8','u16','s16','s8'):
                yield c[:p.start(1)]+('u8' if k.group(1)=='0xFF' else 'u16')+' '+c[p.end(1):m.end()]+body[:j+1]+body[j+1+k.end():]
            if j>0:
                args=[x.strip() for x in body[mm.end():j].split(',')]
                if all(x.count('(')==x.count(')') for x in args):
                    for i,x in enumerate(args):
                        for a2 in dict.fromkeys(re.findall(r'\b(arg\d)\b',m.group(1))):
                            if a2!=x:
                                q=args[:]; q[i]=a2
                                h2=c[:p.start(3)]+c[p.end(3):m.end()]
                                yield h2+body[:mm.end()]+', '.join(q)+body[j:]
                    if args!=['']: yield c[:p.start(3)]+c[p.end(3):m.end()]+body[:mm.end()]+', '.join(args[:-1])+body[j:]
    for a1,b1 in (('s8','u8'),('u8','s8'),('s16','u16'),('u16','s16'),('s32','u32'),('u32','s32')):
        z=body.replace(a1+' *,',b1+' *,').replace('*(%s *)'%a1,'*(%s *)'%b1)
        if z!=body: yield head+z
    # stores and types of fields
    for p in re.finditer(r'(s8|s16|u8|u16|s32|u32) \*(?=[,)])',body):
        t=p.group(1); t2=('u' if t[0]=='s' else 's')+t[1:]
        yield head+body[:p.start()]+t2+' *'+body[p.end():]
    for p in re.finditer(r'^extern (s8|s16|u8|u16|s32|u32) ',head,re.M):
        t=p.group(1); t2=('u' if t[0]=='s' else 's')+t[1:]
        yield head[:p.start()]+'extern '+t2+' '+head[p.end():]+body
    # comparisons
    for p in re.finditer(r'(<|>=|>|<=) (-?(?:0x[0-9A-F]+|\d+))\b',body):
        n=int(p.group(2),0); op=p.group(1)
        o2,n2={'<':('<=',n-1),'>=':('>',n-1),'>':('>=',n+1),'<=':('<',n+1)}[op]
        yield head+body[:p.start()]+'%s %d'%(o2,n2)+body[p.end():]
    for p in re.finditer(r'if \((\w[^()&|]*|\w+\([^()]*\)) (==|!=|<|>|<=|>=) ([^()&|]+)\)',body):
        o={'==':'==','!=':'!=','<':'>','>':'<','<=':'>=','>=':'<='}[p.group(2)]
        yield head+body[:p.start()]+'if (%s %s %s)'%(p.group(3),o,p.group(1))+body[p.end():]
    for p in re.finditer(r'(?<=\()([^()&|]+|\([^()]*\)|[\w]+\([^()]*\)) (<|>|<=|>=) ([^()&|]+|[\w]+\([^()]*\))(?=\))',body):
        o={'<':'>','>':'<','<=':'>=','>=':'<='}[p.group(2)]
        yield head+body[:p.start()]+'%s %s %s'%(p.group(3),o,p.group(1))+body[p.end():]
    for p in re.finditer(r'(    case [^:\n]*:\n)((?:    case [^:\n]*:\n)+)',body):
        L=(p.group(1)+p.group(2)).split('\n')[:-1]
        if len(L)<=4:
            for q in itertools.permutations(L): yield head+body[:p.start()]+'\n'.join(q)+'\n'+body[p.end():]
    for p in re.finditer(r'\*\((s8|u8|s16|u16|s32|f32) \*\)',body):
        for t2 in ('s8','u8','s16','u16','s32','f32'):
            if t2!=p.group(1): yield head+body[:p.start()]+'*(%s *)'%t2+body[p.end():]
    for p in re.finditer(r'\) \+ (\w+)(?=[;)])',body):
        d=0
        for i in range(p.start(),-1,-1):
            d+= (body[i]==')')-(body[i]=='(')
            if d==0: break
        if d==0 and (i==0 or not body[i-1].isalnum()): yield head+body[:i]+p.group(1)+' + '+body[i:p.start()+1]+body[p.end():]
    # elements of an array inside a structure
    for p in re.finditer(r'\n    *(temp_\w+|var_\w+) = ([^;]*);',body):
        v,e=p.groups()
        if len(re.findall(r'\b%s = '%v,body))!=1: continue
        e=re.sub(r'^\(s8 \*\) ','',e).strip()
        while e.startswith('(') and balanced(e,0)==len(e)-1: e=e[1:-1]
        k=re.match(r'^(\w+) \+ (.*)$',e) or re.match(r'^(.*) \+ (\w+)$',e)
        if not k: continue
        x,y=k.groups()
        if re.match(r'^\w+$',y) and '*' in x: x,y=y,x
        while y.startswith('(') and balanced(y,0)==len(y)-1: y=y[1:-1]
        q=re.match(r'^(.*) \* (0x[0-9A-F]+|\d+)$',y)
        if not q or not re.match(r'^\w+$',x): continue
        i,kk=q.groups()
        while i.startswith('(') and balanced(i,0)==len(i)-1: i=i[1:-1]
        fl=re.findall(r'M2C_FIELD\(%s, (\w+) \*, (0x[0-9A-F]+|\d+)\)'%v,body[p.end():]); K=int(kk,0)
        fd=dict((int(o,0),t) for t,o in fl); SZ={'s8':1,'u8':1,'s16':2,'u16':2,'s32':4,'u32':4,'f32':4}
        if not fd or any(t not in SZ for t in fd.values()): continue
        O=min(fd)//4*4
        if max(fd)-O>=K: O=min(fd)
        if max(o+SZ[t] for o,t in fd.items())-O>K: continue
        st='';at=0
        for o in sorted(fd):
            if o-O>at: st+='s8 pad%X[%d]; '%(at,o-O-at)
            elif o-O<at: st=None;break
            st+='%s f%X; '%(fd[o],o-O); at=o-O+SZ[fd[o]]
        if st is None: continue
        if at<K: st+='s8 pad%X[%d]; '%(at,K-at)
        rest=re.sub(r'M2C_FIELD\(%s, (\w+) \*, (0x[0-9A-F]+|\d+)\)'%v,lambda z:'el->e[%s].f%X'%(i,int(z.group(2),0)-O),body[p.end():])
        if re.search(r'\b%s\b'%v,rest) or 'el->' not in rest or ' *el' in body: continue
        dcl='\n    struct { %sstruct { %s} e[1]; } *el = (void *) %s;'%('s8 pad[0x%X]; '%O if O else '',st,x)
        yield head+dcl+body[:p.start()]+rest
        if re.match(r'arg\d$',x) and not re.search(r'\b%s\b'%x,rest.replace(i,'')): pass
    # operands of a sum, an or... in any parenthesis or statement
    for p in re.finditer(r' (\+|&|\||\^|\*) ',body):
        i=p.start(); d=0
        while i>0:
            ch=body[i-1]
            if ch==')': d+=1
            elif ch=='(':
                if d==0: break
                d-=1
            elif d==0 and (ch in ';\n,=' or body[i-7:i]=='return '): break
            i-=1
        j=p.end(); d=0
        while j<len(body):
            ch=body[j]
            if ch=='(': d+=1
            elif ch==')':
                if d==0: break
                d-=1
            elif d==0 and ch in ';\n,?': break
            j+=1
        l,r_=body[i:p.start()].strip(),body[p.end():j]
        if l and '\n' not in l+r_ and not re.search(r' (<|>|<=|>=|==|!=|&&|\|\||\?) ',l+' '+r_) and not (p.group(1)=='&' and re.match(r'^(0x)?[0-9A-F]+$',r_)):
            yield head+body[:i]+(' ' if body[i-1]=='=' else '')+r_+' '+p.group(1)+' '+l+body[j:]
    for p in re.finditer(r'\n( *)([^=\n]+) = (?:\(\w+\) )?\(?\2 ([-+|&^]) ([^;\n]*?)\)?;',body):
        if p.group(4).count('(')==p.group(4).count(')'): yield head+body[:p.start()]+'\n%s%s %s= %s;'%(p.group(1),p.group(2),p.group(3),p.group(4))+body[p.end():]
    # one if around, turned
    for p in re.finditer(r'if \((.*)\) \{\n((?:        [^\n]*\n)+)    \} else \{\n((?:        [^\n]*\n)+)    \}',body):
        yield head+body[:p.start()]+'if (%s) {\n%s    } else {\n%s    }'%(neg(p.group(1)),p.group(3),p.group(2))+body[p.end():]
    # both sides of any comparison, constants one up or down
    for p in re.finditer(r' (<|>|<=|>=) ',body):
        i=p.start(); d=0
        while i>0:
            ch=body[i-1]
            if ch==')': d+=1
            elif ch=='(':
                if d==0: break
                d-=1
            elif d==0 and (body[i-3:i] in('&& ','|| ') or ch in ';\n'): break
            i-=1
        j=p.end(); d=0
        while j<len(body):
            ch=body[j]
            if ch=='(': d+=1
            elif ch==')':
                if d==0: break
                d-=1
            elif d==0 and (body[j:j+4] in(' && ',' || ') or ch in ';\n'): break
            j+=1
        l,r_=body[i:p.start()],body[p.end():j]; op=p.group(1)
        if '\n' in l or '\n' in r_: continue
        o={'<':'>','>':'<','<=':'>=','>=':'<='}[op]
        yield head+body[:i]+'%s %s %s'%(r_,o,l)+body[j:]
        k=re.match(r'^(-?(?:0x[0-9A-Fa-f]+|\d+))(U?)$',r_)
        if k:
            n=int(k.group(1),0); o2,n2={'<':('<=',n-1),'>=':('>',n-1),'>':('>=',n+1),'<=':('<',n+1)}[op]
            yield head+body[:i]+'%s %s %d%s'%(l,o2,n2,k.group(2))+body[j:]
            yield head+body[:i]+'%d%s %s %s'%(n2,k.group(2),{'<':'>','>':'<','<=':'>=','>=':'<='}[o2],l)+body[j:]
    # small locals passed by address sit at the start of a word
    for p in re.finditer(r'\n    (u8|s8|u16|s16) (sp\w+);',body):
        yield head+body[:p.start()]+'\n    %s %s[%d];'%(p.group(1),p.group(2),4//(1 if p.group(1)[1]=='8' else 2))+re.sub(r'(?<![&\w])%s\b'%p.group(2),'%s[0]'%p.group(2),body[p.end():]).replace('&'+p.group(2),p.group(2))
    # blocks of a switch
    for p in re.finditer(r'(switch \([^{]*\{[^\n]*\n)((?:    case [^:\n]*:\n(?:        [^\n]*\n)+)+)',body):
        bl=re.findall(r'    case [^:\n]*:\n(?:    case [^:\n]*:\n)*(?:        [^\n]*\n)+',p.group(2))
        if 1<len(bl)<=4 and ''.join(bl)==p.group(2):
            for q in itertools.permutations(bl): yield head+body[:p.start(2)]+''.join(q)+body[p.end(2):]
    # returns
    for p in re.finditer(r'return ([^;]*) (==|!=) 0;',body):
        e=p.group(1); a,b=('1','0') if p.group(2)=='==' else ('0','1')
        for z in ('if (%s) {\n return %s;\n}\nreturn %s;'%(e,b,a),'if (!(%s)) {\n return %s;\n}\nreturn %s;'%(e,a,b),'return !(%s);'%e,'return !((%s) != 0);'%e,'return ((%s) != 0) ^ 1;'%e,'return (%s) ? %s : %s;'%(e,b,a)):
            yield head+body[:p.start()]+z+body[p.end():]
    for p in re.finditer(r'if \((.*)\) \{\s*return ([^;]*);\s*\}\s*return ([^;]*);',body):
        yield head+body[:p.start()]+'if (%s) {\n return %s;\n}\nreturn %s;'%(neg(p.group(1)),p.group(3),p.group(2))+body[p.end():]
        yield head+body[:p.start()]+'return (%s) ? %s : %s;'%p.groups()+body[p.end():]
        yield head+body[:p.start()]+'if (%s) {\n return %s;\n} else {\n return %s;\n}'%p.groups()+body[p.end():]
        yield head+body[:p.start()]+'if (%s) {\n return %s;\n} else {\n return %s;\n}'%(neg(p.group(1)),p.group(3),p.group(2))+body[p.end():]
        rt=c[r.start(1):r.end()].strip() if r else 's32'
        yield head+'\n    %s ret;'%rt+body[:p.start()]+'if (%s) {\n ret = %s;\n} else {\n ret = %s;\n}\nreturn ret;'%p.groups()+body[p.end():]
        yield head+'\n    %s ret;'%rt+body[:p.start()]+'ret = %s;\nif (!(%s)) {\n ret = %s;\n}\nreturn ret;'%(p.group(2),p.group(1),p.group(3))+body[p.end():]
        yield head+'\n    %s ret;'%rt+body[:p.start()]+'if (!(%s)) {\n ret = %s;\n} else {\n ret = %s;\n}\nreturn ret;'%(p.group(1),p.group(3),p.group(2))+body[p.end():]
    # inline a temp
    for p in re.finditer(r'\n    *(temp_\w+) = ([^;]*);',body):
        v,e=p.groups()
        if len(re.findall(r'\b%s = '%v,body))==1:
            rest=body[p.end():]; yield head+body[:p.start()]+re.sub(r'\b%s\b'%v,lambda _: '('+e+')',rest)
            if len(re.findall(r'\b%s\b'%v,rest))>1: yield head+body[:p.end()]+re.sub(r'\b%s\b'%v,lambda _: '('+e+')',rest,count=1)
    # operand order of sums
    for p in re.finditer(r'\b(\w+) (\+|&|\|) (\w+)\b',body):
        yield head+body[:p.start()]+'%s %s %s'%(p.group(3),p.group(2),p.group(1))+body[p.end():]
    for p in re.finditer(r'\b(\w+) \+ \(',body):
        j=balanced(body,p.end()-1)
        if j>0: yield head+body[:p.start()]+body[p.end()-1:j+1]+' + '+p.group(1)+body[j+1:]
    # temp types
    for p in re.finditer(r'\n    (s32|u8|s8|u16|s16|u32) (temp_\w+|var_\w+);',body):
        for t2 in ('s32','u8','s8','u16','s16','u32','s64'):
            if t2!=p.group(1): yield head+body[:p.start()]+'\n    %s %s;'%(t2,p.group(2))+body[p.end():]
    # declaration order
    ds=re.match(r'\n((?:    [\w ]+\**\w+;\n)+)',body)
    if ds:
        L=ds.group(1).split('\n')[:-1]
        if 1<len(L)<=4:
            for q in itertools.permutations(L):
                if list(q)!=L: yield head+'\n'+'\n'.join(q)+'\n'+body[ds.end():]
def work(j):
    addr,name,code,asm,ctx,old,budget=j
    best=None; tag='W'+name
    ops=[LOADS[o] for o in re.findall(r'\*/\s+(\w+)\s',asm) if o in LOADS]
    Ts=[t for t in dict.fromkeys(ops) if t!='s64'][:5] or ['s32']
    srcs=[]
    for withctx in (True,False):
        try:
            open(A.ROOT+'/build/draft/%s.h'%tag,'w').write(ctx if withctx else '')
            p=A.ROOT+'/build/draft/%s.s'%tag; open(p,'w').write('.set noat\n.set noreorder\n.section .text\n'+A.fixasm(asm))
            r=subprocess.run(['python3',A.ROOT+'/tools/m2c/m2c.py','-t','mipsee-mwcc-c','--valid-syntax','--globals','used']+(['--context',A.ROOT+'/build/draft/%s.h'%tag] if withctx else [])+[p],capture_output=True,text=True)
            c=r.stdout
            if not c.strip() or name+'(' not in c: continue
            if withctx:   # the context's prototypes it uses
                pr=[l for l in ctx.split('\n') if (k:=re.search(r'(\w+)\(',l)) and k.group(1)!=name and re.search(r'\b%s\('%k.group(1),c)]
                c='\n'.join(pr)+'\n'+c
            srcs.append(prep(c,name))
        except Exception: pass
    if old and old[0]: srcs.append(old[0])
    n=0; pool=[]
    for c in srcs:
        dc=deref(c,'@@'); ns=dc.count('@@')
        cand=[c] if not ns else [deref(c,T) for T in Ts]
        if 1<ns<=3 and len(Ts)>1:
            for combo in itertools.product(Ts,repeat=ns):
                if len(set(combo))>1:
                    z=dc
                    for T in combo: z=z.replace('@@',T,1)
                    cand.append(z)
        for v in cand:
            r=comp(v,name,addr,tag); n+=1
            if r[0]<9999: pool.append(r)
    if not pool: return addr,name,code,srcs[0] if srcs else None,-1
    pool.sort(key=lambda r:(r[0]+abs(r[2]-code)//4)); best=pool[0]
    val=lambda r:r[0]+(abs(r[2]-code)//4 if abs(r[2]-code)>12 else 0)
    seen=set()
    if val(best)>LIM: budget=0
    while val(best)>0 and n<budget:
        imp=None
        for v in rewrites(best[1],name):
            if v in seen: continue
            seen.add(v); r=comp(v,name,addr,tag,2); n+=1
            if r[0]<9999 and val(r)<val(best): imp=r; break
            if n>=budget: break
        if imp is None: break
        best=imp
    for e in '.c','.o','.s','.h':
        try: os.unlink(A.ROOT+'/build/draft/%s%s'%(tag,e))
        except OSError: pass
    return addr,name,code,best[1],val(best)
if __name__=='__main__':
    MAX=int(ARGV[1],16); budget=int(ARGV[2]); out=ARGV[3]
    sigs=json.load(open(A.ROOT+'/build/draft/sigs.json'))
    old={}
    for f in ARGV[4:]:
        for r in json.load(open(f)): old[r[1]]=r if r[1] not in old or (r[4]>=0 and (old[r[1]][4]<0 or r[4]<old[r[1]][4])) else old[r[1]]
    def fixs(n,s):
        k=re.search(r'\((.*)\)$',s); ps=k.group(1)
        if ps!='void':
            have={}
            for p in ps.split(','):
                q=re.search(r'arg(\d+)$',p.strip())
                if not q: return None
                have[int(q.group(1))]=p.strip()
            if not have or max(have)>7: return None
            ps=', '.join(re.sub(r'\s*arg\d+$','',have.get(i,'s32 arg')).replace(' arg','').strip() or 's32' for i in range(max(have)+1))
        s=(s[:k.start(1)]+ps+');').replace('M2C_UNK','s32'); s=re.sub(r'\bvoid \*','s8 *',s)
        return s if 's128' not in s and '?' not in s else None
    protos={n:fixs(n,s) for n,s in sigs.items() if s}
    protos.update({'func_00155B50':'s8 *func_00155B50(s8 *, s8 *, s32, s32, s8 *);','func_00155CA0':'void func_00155CA0(s8 *);','func_00155DA0':'void func_00155DA0(s8 *, s8 *);','task_set_next':'void task_set_next(s8 *);','memset':'s8 *memset(s8 *, s32, s32);','memcpy':'s8 *memcpy(s8 *, s8 *, s32);','strcmp':'s32 strcmp(s8 *, s8 *);','func_0019F590':'void func_0019F590(s8 *, s32, s32);','func_0019F580':'void func_0019F580(s8 *, s8 *, s32);','func_0019F5B0':'void func_0019F5B0(s8 *, s32, s32);'})
    units=[l.split() for l in open('config/units.txt') if l[0]!='#' and l.strip()]
    inc=[(int(u[1],16),int(u[2],16)) for u in units]
    bl=A.blocks(); jobs=[]
    TD='typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;\ntypedef int s32; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64; typedef float f32; typedef double f64;\n'
    names={int(r.split('\t')[0],16):(r.split('\t')[4] or 'func_'+r.split('\t')[0]) for r in list(open('build/census.tsv'))[1:]}
    for l in list(open('build/census.tsv'))[1:]:
        r=l.rstrip('\n').split('\t'); a=int(r[0],16); code=int(r[2],16)
        if not(0x12E830<=a<0x1A5900 or 0x1A7B70<=a<0x1A7EB8 or 0x203C50<=a<0x20ED00 or 0x2FD030<=a<0x3583B8): continue
        if any(x<=a<y for x,y in inc) or code>MAX or code<=A.MIN or a not in bl: continue
        nm=names[a]; o=old.get(nm)
        if o and o[4]==0: continue
        cs=[names.get(int(c,16)) for c in (r[5].split() if len(r)>5 else [])]
        ctx=TD+'\n'.join(protos[c] for c in cs if c and c!=nm and protos.get(c))+'\n'
        if a%7==0 or not os.environ.get('SAMPLE'): jobs.append((a,nm,code,bl[a],ctx,(o[3],) if o and o[4]>0 else None,budget))
    print(len(jobs),'to do',flush=True)
    res=[]
    with ProcessPoolExecutor(3) as ex:
        for i,r in enumerate(ex.map(work,jobs,chunksize=1)):
            res.append(r)
            if i%50==49: json.dump(res,open(out,'w')); print(i+1,sum(x[4]==0 for x in res),flush=True)
    json.dump(res,open(out,'w'))
    ok=[r for r in res if r[4]==0]
    print(len(res),'tried',len(ok),'match',sum(r[2] for r in ok),'bytes; no compile',sum(r[4]==-1 for r in res),'near(<=4)',sum(0<r[4]<=4 for r in res))
