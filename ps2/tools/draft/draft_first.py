# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""drafts every short SNK function with m2c, compiles, compares; keeps matches in build/draft/match.json"""
import re,sys,os,json,subprocess,io,contextlib
from concurrent.futures import ProcessPoolExecutor
ROOT=os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0,os.path.join(ROOT,'tools')); os.makedirs(os.path.join(ROOT,'build','draft'),exist_ok=True); sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
os.chdir(ROOT)
import fmatch as F
MAX=int(sys.argv[1],16) if len(sys.argv)>1 else 0x100
MIN=int(os.environ.get('MIN','0'),16)
data=open(F.ELF,'rb').read()
HDR='''typedef signed char s8; typedef unsigned char u8; typedef short s16; typedef unsigned short u16;
typedef int s32; typedef unsigned int u32; typedef long s64; typedef unsigned long u64; typedef float f32; typedef double f64;
#define NULL 0
'''+open(ROOT+'/tools/m2c/m2c_macros.h').read()
HDR+='#define ELEM(p, T, off, size, i) (((struct { s8 pad[off]; struct { T v; s8 rest[(size) - sizeof(T)]; } e[1]; } *)(p))->e[i].v)\n'
def blocks():
    out={}; block=[]; name=None; addr=None
    for l in open('build/asm/100.s'):
        if l.startswith('nonmatching '):
            if addr is not None: out[addr]=''.join(block)
            block=[];addr=None; continue
        if l.startswith('endlabel'): continue
        if addr is None:
            m=re.search(r'/\* [0-9A-F]+ ([0-9A-F]{8}) ',l)
            if m: addr=int(m.group(1),16)
        block.append(re.sub(r'/\* [0-9A-F]+ ([0-9A-F]{8}) [0-9A-F]{8} \*/',r'/* \1 */',l))
    if addr is not None: out[addr]=''.join(block)
    return out
def fixasm(t):
    # a tail call: its delay slot goes first, then a call and a return (m2c loses the delay slot otherwise)
    t=re.sub(r'^(.*\*/\s+)j(\s+)(?!\.L)(\w+)[ ]*\n(.*)\n',lambda m:'%s\n%sjal%s%s\n%snop\n%sjr $ra\n%snop\n'%(m.group(4).replace('*/  ','*/ '),m.group(1),m.group(2),m.group(3),m.group(1),m.group(1),m.group(1)),t,flags=re.M)
    t=re.sub(r'dsll32(\s+\S+, \S+, )(24|16)\b',r'sll   \1\2',t)
    t=re.sub(r'dsra32(\s+\S+, \S+, )(24|16)\b',r'sra   \1\2',t)
    t=re.sub(r'dsrl32(\s+\S+, \S+, )(24|16)\b',r'srl   \1\2',t)
    return t
def draft(asm,tag):
    p=ROOT+'/build/draft/%s.s'%tag
    open(p,'w').write('.set noat\n.set noreorder\n.section .text\n'+fixasm(asm))
    r=subprocess.run(['python3',ROOT+'/tools/m2c/m2c.py','-t','mipsee-mwcc-c','--valid-syntax','--globals','used',p],capture_output=True,text=True)
    os.unlink(p); return r.stdout
def score(src,name,addr,tag):
    p=ROOT+'/build/draft/%s.c'%tag; open(p,'w').write(HDR+src)
    try:
        with contextlib.redirect_stdout(io.StringIO()),contextlib.redirect_stderr(io.StringIO()):
            fs=F.functions(F.compile_with('mwcps2-3.0.1b198-051011',p,F.DEFAULT_OPTS))
    except BaseException: return -1
    finally:
        os.unlink(p)
    if name not in fs: return -1
    ours=fs[name]
    bad,_=F.compare(data,addr,ours)
    return len(bad),len(ours)*4
def work(j):
    addr,name,code,asm=j
    try: c=draft(asm,name)
    except Exception as e: return addr,name,code,None,-2
    if not c.strip(): return addr,name,code,None,-2
    sc=score(c,name,addr,name)
    if sc!=-1:
        n,size=sc
        if abs(size-code)>12: n=max(n,1)
        sc=n
    return addr,name,code,c,sc
if __name__=='__main__':
    units=[l.split() for l in open('config/units.txt') if l[0]!='#' and l.strip()]
    inc=[(int(u[1],16),int(u[2],16)) for u in units]
    bl=blocks(); jobs=[]
    for l in list(open('build/census.tsv'))[1:]:
        r=l.rstrip('\n').split('\t'); a=int(r[0],16); code=int(r[2],16)
        if not(0x12E830<=a<0x1A5900 or 0x1A7B70<=a<0x1A7EB8 or 0x203C50<=a<0x20ED00 or 0x2FD030<=a<0x3583B8): continue
        if any(x<=a<y for x,y in inc) or code>MAX or code<=MIN or a not in bl: continue
        jobs.append((a,r[4] or 'func_%08X'%a,code,bl[a]))
    with ProcessPoolExecutor(3) as ex: res=list(ex.map(work,jobs,chunksize=8))
    json.dump(res,open(ROOT+'/build/draft/res.json','w'))
    ok=[r for r in res if r[4]==0]
    print(len(res),'tried',len(ok),'match',sum(r[2] for r in ok),'bytes; no compile',sum(r[4]==-1 for r in res),'no draft',sum(r[4]==-2 for r in res),'near(<=4)',sum(0<r[4]<=4 for r in res))
