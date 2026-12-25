# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""compiles kofxi-atomiswave's src/game/*.c with mwccps2; reports what fails"""
import re,os,subprocess,sys,glob
sys.path.insert(0,'/home/claude/kofxi-ps2/tools'); os.chdir('/home/claude/kofxi-ps2')
sys.path.insert(0,'/tmp/x')
import fmatch as F, relayout as RL
B='mwcps2-3.0.1b198-051011'; AW='/tmp/aw/src'
def conv(s):
    s=re.sub(r'\blong\s+long\b','__LL',s); s=re.sub(r'\blong\b','int',s); s=s.replace('int int','int'); s=re.sub(r'#include <([^>]*)>',r'#include "\1"',s); return s.replace('__LL','long')
os.makedirs('/tmp/x/aw',exist_ok=True)
for h in glob.glob(AW+'/include/*.h')+glob.glob(AW+'/game/*.h'):
    open('/tmp/x/aw/'+os.path.basename(h),'w').write(conv(open(h,encoding='utf-8',errors='replace').read()))
for n,b in(('mathf.h','float sinf(float);float cosf(float);float sqrtf(float);float fabsf(float);float atan2f(float,float);\n'),('math.h',''),('stdarg.h','typedef char *va_list;\n#define va_start(a,b) (a=(char*)&b)\n#define va_end(a)\n#define va_arg(a,t) (*(t*)(a+=4))\n'),('stdlib.h',''),('machine.h',''),('umachine.h','')):
    if not os.path.exists('/tmp/x/aw/'+n): open('/tmp/x/aw/'+n,'w').write(b)
fold=os.path.realpath('tools/mwcc/'+B); ok=0
FIX={'command.c':[(r'^int f_8C07D114\(unsigned short ch, int idx, CMD \*c\)\n',r'int f_8C07D114(ch, idx, c) unsigned short ch; int idx; CMD *c;\n'),(r'^int f_8C08111C\(int port, int ch, unsigned short m, unsigned short lv\)\n',r'int f_8C08111C(port, ch, m, lv) int port; int ch; unsigned short m; unsigned short lv;\n'),(r'^int f_8C07D114\(unsigned short ch, int idx, CMD \*c\);\n',''),(r'^int f_8C08111C\(int port, int btn[^\n]*\n','')],'chrpal.c':[(r'st = &g_8C111CF8',r'st = (void *)&g_8C111CF8')]}
for c in sorted(glob.glob(AW+'/game/*.c')):
    n=os.path.basename(c); t=open(c,encoding='utf-8',errors='replace').read(); t=re.sub(r'#ifdef KOFXI_PORT +/\* called before they are defined[^\n]*\n(.*?)#endif\n',r'\1',t,flags=re.S); t=conv(t)
    for a,b in [x for x in FIX.get(n,[]) if n!='command.c']: t=re.sub(a,b,t,flags=re.M)
    if len(sys.argv)<2: t=RL.relayout(t,'/tmp/x/aw')
    tn='/tmp/x/tuned/'+n
    if os.path.exists(tn): t=re.sub(r'#include <([^>]*)>',r'#include "\1"',open(tn).read())
    open('/tmp/x/aw/'+n,'w').write(t)
    r=subprocess.run(['setarch','x86_64','-R','-L',os.path.abspath('tools/wibo'),'./mwccps2.exe','-c','-O4,p','-nostdinc','-sdatathreshold','0','-i',os.path.relpath('/tmp/x/aw',fold),'-relax_pointers','-flag','divbyzerocheck','/tmp/x/aw/'+n,'-o','/tmp/x/aw/'+n+'.o'],cwd=fold,capture_output=True,text=True)
    t=r.stdout+r.stderr
    if r.returncode==0: ok+=1
    else:
        e=re.findall(r'#\s+(\d+): (.*)\n#\s+Error:.*\n((?:#.*\n)+)',t)
        print(n,len(e),[(x[0],x[1],x[2][:130]) for x in e][:1],t[:200] if not e else '',len(re.findall('Error:',t)))
print(ok,'ok')
