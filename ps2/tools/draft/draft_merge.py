# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""merges matched drafts into src/draft/<page>.c files, each verified as compiled; writes ranges"""
import sys,re,json,os,subprocess,collections
FILES=sys.argv[1:]; sys.argv=['x']; sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import draft_first as A, fmatch as F
from concurrent.futures import ProcessPoolExecutor
B='mwcps2-3.0.1b198-051011'
def conv(s):
    s=re.sub(r'/\*.*?\*/','',s,flags=re.S)
    out='';i=0
    while True:
        j=s.find('M2C_FIELD(',i)
        if j<0: out+=s[i:];break
        out+=s[i:j]
        d=0;k=j+9;parts=[];st=k+1
        while True:
            ch=s[k]
            if ch=='(': d+=1
            elif ch==')':
                d-=1
                if d==0: parts.append(s[st:k]);break
            elif ch==',' and d==1: parts.append(s[st:k]);st=k+1
            k+=1
        e,t,o=[p.strip() for p in parts]
        assert t.endswith('*')
        while e.startswith('(') and A2(e): e=e[1:-1]
        out+='FIELD(%s, %s, %s)'%(conv(e),t[:-1].strip(),o)
        i=k+1
    return out
def A2(e):
    d=0
    for i,ch in enumerate(e):
        d+=(ch=='(')-(ch==')')
        if d==0: return i==len(e)-1
    return False
def split(src,name):
    src=conv(src)
    src=re.sub(r'\bM2C_UNK \*','s8 *',src)
    for q in re.findall(r'^extern (?:M2C_UNK|s32) (\w+);(?=[^\n]*\n)',src,re.M):
        if re.search(r'^extern M2C_UNK %s;'%q,src,re.M): src=re.sub(r'^extern M2C_UNK %s;'%q,'extern s8 %s[];'%q,src,flags=re.M); src=re.sub(r'&%s\b'%q,q,src)
    src=re.sub(r'\bM2C_ERROR\(\)','0',src); src=re.sub(r'\bM2C_UNK\b','s32',src)
    src=re.sub(r'\bM2C_BITWISE\((\w+), ',r'(\1) (',src)
    weak={}
    for q in re.findall(r'^extern \w+ (func_\w+|task_\w+|card_\w+|scene_next|logo_\w+)(?:\[\])?;[^\n]*\n',src,re.M):
        src=re.sub(r'^extern \w+ %s(\[\])?;[^\n]*\n'%q,'',src,flags=re.M)
        src=re.sub(r'(\((s32|s8 \*|int)\) )?&?\b%s\b(?! *\()'%q,lambda k:'(%s) %s'%({'int':'s32'}.get(k.group(2),k.group(2)) or 's8 *',q),src); weak[q]='extern void %s();'%q
    m=re.search(r'^[^\n;=]*\b%s\([^;{]*\) \{'%name,src,re.M)
    if not m: return None
    pre,df=src[:m.start()],src[m.start():].strip()
    decl={}
    for l in pre.split('\n'):
        l=l.strip()
        if not l or l.startswith('extern s32 M2C'): continue
        k=re.search(r'(\w+)\(',l) if '(' in l else re.search(r'(\w+)(\[\d*\])?;',l)
        if not k: return None
        if not l.startswith('extern'): l='extern '+l
        decl[k.group(1)]=re.sub(r'\s+',' ',l)
    sig=df[:df.index('{')].strip()
    ps=sig[sig.index('(')+1:-1]
    ps=', '.join(re.sub(r'\s*\barg\w+$','',p.strip()) for p in ps.split(',')) if ps.strip()!='void' else 'void'
    own='extern '+re.sub(r'\s+',' ',sig[:sig.index('(')+1]+ps+');')
    if re.search(r'M2C_|saved_reg|s128|\bnanf\b',df+pre): return None
    if name in decl and decl[name]!=own: return None
    body=df
    decl={k:v for k,v in decl.items() if re.search(r'\b%s\b'%k,body)}
    for v in re.findall(r'^    [suf]\d+ \**(\w+);$',df,re.M):
        if len(re.findall(r'\b%s\b'%v,df))==1: df=re.sub(r'^    [suf]\d+ \**%s;\n'%v,'',df,flags=re.M)
    decl[name]=own
    for q in weak:
        if q not in decl: decl[q]=weak[q]
    return decl,df
def fmt(t):
    return subprocess.run(['clang-format','--style={BasedOnStyle: LLVM, IndentWidth: 4, ColumnLimit: 120, InsertBraces: true, AllowShortFunctionsOnASingleLine: None, SortIncludes: Never, BreakBeforeBraces: Attach, AllowShortIfStatementsOnASingleLine: Never, IndentCaseLabels: false, PointerAlignment: Right}'],input=t,capture_output=True,text=True).stdout
def text(page,n,g):
    decl={}
    for f in g: merge(decl,f['decl'])
    vars_=sorted(v for v in decl.values() if '(' not in v); fns=sorted(v for v in decl.values() if '(' in v)
    s='/* 0x%X000-0x%XFFF%s: a first draft, made by a program (m2c) from the assembly and corrected until it compiles to the\n * same bytes. To be rewritten with real names and structures; see docs/matching.md. */\n\n#include "game/types.h"\n\n'%(page,page,', part %d'%n if n>1 else '')
    s+='\n'.join(vars_)+('\n\n' if vars_ else '')+'\n'.join(fns)+'\n'
    for f in g: s+='\n/* 0x%X */\n%s\n'%(f['a'],f['df'])
    return fmt(s)
def check(path,g):
    try: fs=F.functions(F.compile_with(B,path,F.DEFAULT_OPTS))
    except SystemExit as e: return None,str(e)
    bad=[f['n'] for f in g if f['n'] not in fs or F.compare(A.data,f['a'],fs[f['n']])[0] or abs(len(fs[f['n']])*4-f['c'])>12]
    return bad,''
def wk(v): return v.startswith('extern void ') and v.endswith('();')
def ok(a,b): return a==b or wk(a) or wk(b)
def merge(d,e):
    for k,v in e.items():
        if k not in d or wk(d[k]): d[k]=v
def page(j):
    pg,fl=j; out=[]; dropped=[]; groups=[]
    for f in fl:
        for g in groups:
            if all(ok(g['d'].get(k,v),v) for k,v in f['decl'].items()): break
        else: g={'d':{},'f':[]}; groups.append(g)
        merge(g['d'],f['decl']); g['f'].append(f)
    i=-1; alone=set()
    while i+1<len(groups):
        i+=1; g=groups[i]
        path='src/draft/%X000%s.c'%(pg,'_%d'%(i+1) if i else ''); fs=g['f']
        while fs:
            open(path,'w').write(text(pg,i+1,fs)); bad,err=check(path,fs)
            if bad is None:   # does not compile: find who, by leaving out each
                ls=re.findall(r'#\s+(\d+): ',err); t=open(path).read().split('\n'); who=None
                for n in ls:
                    for q in range(int(n)-1,-1,-1):
                        k=re.match(r'/\* 0x([0-9A-F]+) \*/',t[q])
                        if k: who=int(k.group(1),16);break
                    if who: break
                bad=[f['n'] for f in fs if f['a']==who] or [fs[-1]['n']]
                why=err[:400]
            else: why='differs in the file'
            if not bad: break
            for f in fs:
                if f['n'] in bad:
                    if len(fs)==1 or f['n'] in alone: dropped.append((f['n'],why))
                    else: alone.add(f['n']); ng={'d':{},'f':[f]}; merge(ng['d'],f['decl']); groups.append(ng)
            fs=[f for f in fs if f['n'] not in bad]
        if fs: out.append((path,fs))
        elif os.path.exists(path): os.unlink(path)
    return out,dropped
if __name__=='__main__':
    os.makedirs('src/draft',exist_ok=True)
    for f in os.listdir('src/draft'): os.unlink('src/draft/'+f)
    best={}
    for f in FILES:
        for r in json.load(open(f)):
            if r[4]==0: best.setdefault(r[1],r)
    rows=[l.rstrip('\n').split('\t') for l in list(open('build/census.tsv'))[1:]]
    size={int(r[0],16):int(r[1],16) for r in rows}; csz={int(r[0],16):int(r[2],16) for r in rows}
    units=[l for l in open('config/units.txt') if '/draft/' not in l]
    inc=[(int(u.split()[1],16),int(u.split()[2],16)) for u in units if u[0]!='#' and u.strip()]
    pages=collections.defaultdict(list); no=0
    for n,r in sorted(best.items(),key=lambda k:k[1][0]):
        a=r[0]
        if csz.get(a)!=r[2] or a==0x347A30 or a not in size or a>=0x3581E0 or a%16 or (a+size[a])%16 or any(x<=a<y for x,y in inc): continue
        sp=split(r[3],n)
        if not sp: no+=1; continue
        pages[a>>12].append(dict(a=a,n=n,c=r[2],decl=sp[0],df=sp[1]))
    with ProcessPoolExecutor(3) as ex: res=list(ex.map(page,sorted(pages.items())))
    ranges=[]; drop=[]
    for o,d in res:
        drop+=d
        for path,fs in o:
            cur=None
            for f in fs:
                e=f['a']+size[f['a']]
                if cur and cur[2]==f['a']: cur[2]=e
                else: cur=[path,f['a'],e]; ranges.append(cur)
    hd=[u for u in units if u[0]=='#']; rs=[u.split() for u in units if u[0]!='#' and u.strip()]
    rs=[[p,int(x,16),int(y,16)] for p,x,y in rs]+ranges; rs.sort(key=lambda r:r[1])
    open('config/units.txt','w').write(''.join(hd)+''.join('%s 0x%X 0x%X\n'%tuple(r) for r in rs))
    print(sum(len(f) for o,_ in res for _,f in o),'functions in',sum(len(o) for o,_ in res),'files; not split',no,'dropped',len(drop))
    for d in drop[:8]: print(d)
