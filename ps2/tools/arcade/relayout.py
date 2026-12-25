# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""re-lays the player's block (504 bytes on the arcade, 584 on the PS2) in a file's typedefs"""
import re,subprocess,os,struct,sys
sys.path[:0]=['/tmp/x','/home/claude/kofxi-ps2/tools']
import fmatch as F, elf
def m(o):   # arcade offset -> PS2 offset
    if o<44: return o
    if o<56: return o+2
    if o<84: return o
    if o<208: return o+16
    if o<240: return o+48
    return o+80
B='mwcps2-3.0.1b198-051011'
def fields(body):
    out=[]
    for x in re.finditer(r'([^;]*?);([ \t]*/\*.*?\*/)?',body,re.S):
        d=x.group(1); c=(x.group(2) or '').strip(); lead=re.findall(r'/\*.*?\*/',d,re.S); d=' '.join(re.sub(r'/\*.*?\*/','',d,flags=re.S).split())
        n=re.search(r'\(\s*\*\s*(\w+)',d) or re.search(r'(\w+)\s*(?:\[[^\]]*\]\s*)*$',d)
        if n: out.append((d,n.group(1),c,lead))
    return out
def relayout(src,inc,want=504,name=None,mp=m,newsize=584):
    for t in list(re.finditer(r'typedef struct(?: \w+)? \{\n(.*?)\n\} (\w+);([^\n]*)',src,re.S)):
        T=t.group(2)
        if '{' in t.group(1) or name and T!=name: continue
        pre=src[:t.end()]
        # only the types before it
        q='\n'.join(l for l in re.findall(r'^#include "[^\n]*|^#define[^\n]*|^typedef struct(?: \w+)? \{\n.*?\n\} [^\n]*|^typedef [^{\n]*;[^\n]*|^struct \w+;|^(?:struct \w+ \{\n.*?\n\};)',pre,re.S|re.M))
        fs=fields(t.group(1)); fs=[f for f in fs if not re.match(r'^struct\b.*\{',f[0])]
        test=q+'\nunsigned int kx[] = {sizeof(%s), %s};\n'%(T,', '.join('(unsigned int)&((%s *)0)->%s, sizeof(((%s *)0)->%s)'%(T,f[1],T,f[1]) for f in fs))
        p='/tmp/x/rl_%d.c'%os.getpid(); open(p,'w').write(test)
        fold=os.path.realpath('/home/claude/kofxi-ps2/tools/mwcc/'+B)
        r=subprocess.run(['setarch','x86_64','-R','-L','/home/claude/kofxi-ps2/tools/wibo','./mwccps2.exe','-c','-nostdinc','-sdatathreshold','0','-relax_pointers','-flag','divbyzerocheck','-i',os.path.relpath(inc,fold),p,'-o',p+'.o'],cwd=fold,capture_output=True,text=True)
        if r.returncode:
            if T in('PLAYER','PSLOT'): print('  ? ',T,(r.stdout+r.stderr)[:300].replace('\n',' '))
            continue
        _,D,_=elf.load(p+'.o'); k=next(struct.unpack('<%dI'%(l//4),b) for n,b,l,*_ in D.values() if n=='kx')
        if k[0]!=want: continue
        body=src[t.end():]
        new=[];at=0;out=[]
        for i,(d,n,c,lead) in enumerate(fs):
            o,s=k[1+2*i],k[2+2*i]
            if re.match(r'(unk|pad)',n) and not re.search(r'(->|\.)%s\b'%n,body): continue
            # an array that crosses a place where the block grew: its pieces would part
            no=mp(o)
            if s>1 and mp(o+s-1)-(o+s-1)!=no-o and o+s-1 not in(): 
                if n in('l176','l208') : pass
            new.append((no,s,d,n,c,lead,o))
        for no,s,d,n,c,lead,o in new:
            if no>at: out.append('    char unk%X[%d];'%(at,no-at))
            for l in lead: out.append('    '+l)
            out.append('    %s;%s'%(d,(' '*max(1,28-len(d))+c if c else ''))+('' if no==o else ('' if c else ' '*max(1,28-len(d)))+' /* +0x%X here */'%no))
            at=no+s
        if at<newsize: out.append('    char unk%X[%d];'%(at,newsize-at))
        src=src[:t.start()]+re.match(r'typedef struct(?: \w+)? \{',t.group(0)).group(0)+'\n'+'\n'.join(out)+'\n} %s;'%T+'                       /* 0x%X bytes; a field\'s name carries its place on the arcade */'%newsize+src[t.end():]
        return relayout_done(src)
    return src
def relayout_done(s): return s
