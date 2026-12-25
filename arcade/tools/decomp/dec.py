# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# dec.py START END... : symbolic listing of SHC -optimize=0 code
import os,sys
HERE=os.path.dirname(os.path.abspath(__file__)); ROOT=os.path.dirname(os.path.dirname(HERE))
import sys,struct,re
sys.path.insert(0,ROOT+'/tools')
D=open(ROOT+'/build/kofxi.bin','rb').read();B=0x8C010000
def u16(a): return struct.unpack_from('<H',D,a-B)[0]
def u32(a): return struct.unpack_from('<I',D,a-B)[0]
def f32(v): return repr(round(struct.unpack('<f',struct.pack('<I',v))[0],7))+'f'
names={}
try:
    for l in open(ROOT+'/build/kofxi_sdk.map',errors='ignore'):
        m=re.match(r'\s*define _(\w+)\(([0-9A-F]{8})\)',l)
        if m: names[int(m[2],16)]=m[1]
except Exception: pass
LAST={}
CODE={}
def nm(v):
    if 0x8C010000<=v<0x8C105000: return names.get(v,'f_%08X'%v)
    return 'g_%08X'%v
def s8(x): return x-256 if x&128 else x
class V:  # value: base string + const
    __slots__=('b','c')
    def __init__(s,b,c=0): s.b=b;s.c=c
    def __str__(s):
        if s.b is None:
            c=s.c&0xFFFFFFFF
            if 0x8C000000<=c<0x8D000000: return nm(c)
            sc=c-(1<<32) if c&0x80000000 else c
            return str(sc) if -70000<sc<70000 else '0x%X'%c
        if s.c: return '(%s %s %d)'%(s.b,'+' if s.c>0 else '-',abs(s.c))
        return s.b
K=lambda c:V(None,c)
def par(x):
    x=str(x); return x if re.fullmatch(r'[\w.>&\-]+(\[.*\])?|\(.*\)|\w+\(.*\)',x) and x.count('(')<2 else '('+x+')'
def decomp(lo,hi):
    R={i:V('r%d'%i) for i in range(16)}; R[15]=V('SP',0)
    F={i:'fr%d'%i for i in range(16)}
    frame=[0]; pr=0; T=['T']; mac=['?']; fpul=['?']
    out=[]; targets=set(); lits=set(); code=set()
    # pass 1 reach
    work=[lo]; tables={}
    while work:
        a=work.pop()
        while lo<=a<hi and a not in code:
            code.add(a); w=u16(a); n=(w>>8)&15
            def d8(x): return a+4+2*s8(x&255)
            if w>>8 in(0x89,0x8B,0x8D,0x8F):
                t=d8(w); targets.add(t); work.append(t)
                if w>>8 in(0x8D,0x8F): code.add(a+2)
            elif w>>12==0xA:
                x=w&0xFFF; x=x-4096 if x&0x800 else x; t=a+4+2*x; targets.add(t); work.append(t); code.add(a+2); break
            elif w==0x000B: code.add(a+2); break
            elif w&0xF0FF==0x0023: # braf
                # table: mova before
                tb=None
                for k in range(a-2,a-12,-2):
                    if u16(k)>>8==0xC7: tb=((k+4)&~3)+4*(u16(k)&255)
                cnt=None
                for k in range(a-2,a-40,-2):
                    if u16(k)>>12==0xE: cnt=u16(k)&255; break
                code.add(a+2); ent=[]
                if tb:
                    i=0
                    while i<(cnt or 99):
                        o=struct.unpack('<h',struct.pack('<H',u16(tb+2*i)))[0]; t=a+4+o
                        ent.append(t); targets.add(t); work.append(t); i+=1
                tables[a]=ent; break
            a+=2
    LAST[lo]=max(code); CODE[lo]=set(code)
    tmp=[0]
    def slot(o): return 's%d'%(o)
    def addr(v,extra=0):
        v=V(v.b,v.c+extra)
        if v.b=='SP':
            return slot(v.c+frame[0])
        if v.b is None: return nm(v.c&0xFFFFFFFF)
        return v
    def load(v,sz,extra=0):
        a=addr(v,extra)
        if isinstance(a,str): return a if sz=='l' and a[0]=='s' else a+'.'+sz
        if abs(a.c)>0x1000000: return '%s[%s].%s'%(nm(a.c&0xFFFFFFFF),a.b,sz)
        return '%s->%s%d'%(par(a.b),sz,a.c)
    def emit(a,s):
        out.append((a,s))
        m=re.fullmatch(r'(s\d+(?:\.[bwf])?) = (.*)',s)
        if m:
            for k in range(15):
                if R[k].b is not None and sp(R[k])==m[2]: R[k]=V(m[1])
            for k in range(16):
                if F[k]==m[2] and not re.fullmatch(r'[\d.]+f',m[2]): F[k]=m[1]
    args={}; pushes=[]
    def call(a,t):
        if t.endswith(('8C0FC218','8C0FC374','divls','modls')):
            R[0]=binop('%' if t.endswith(('8C0FC374','modls')) else '/',R[1],R[0]); return
        ar=[('%s'%R[i]) for i in range(4,8) if i in args]+[F[i] for i in range(4,12) if ('f',i) in args]+pushes[::-1]
        tmp[0]+=1; n='t%d'%tmp[0]
        emit(a,'%s = %s(%s)'%(n,t,', '.join(sp(x) for x in ar)))
        args.clear(); pushes.clear(); R[0]=V(n); F[0]=n
    def sp(x):
        m=re.fullmatch(r'\(?SP(?: ([+-]) (\d+))?\)?',str(x))
        if m: return '&'+slot(frame[0]+int((m[1] or '+')+(m[2] or '0')))
        return str(x)
    def binop(o,x,y): return V('(%s %s %s)'%(sp(x),o,sp(y)))
    def step(a):
        w=u16(a); o=w>>12; n=(w>>8)&15; m=(w>>4)&15; d=w&15; i=w&255
        def setr(k,v):
            R[k]=v
            if 4<=k<=7: args[k]=1
        S={0:'b',1:'w',2:'l'}
        if w==9: return
        if o==0xE: setr(n,K(s8(i)))
        elif o==9:
            v=struct.unpack('<h',struct.pack('<H',u16(a+4+2*i)))[0]; setr(n,K(v))
        elif o==0xD: setr(n,K(u32(((a+4)&~3)+4*i)))
        elif w>>8==0xC7: R[0]=V('LIT',((a+4)&~3)+4*i)
        elif o==0 and d in(4,5,6):
            st=store_t(R[0],R[n],S[d-4]); emit(a,'%s = %s'%(st,sp(R[m])))
        elif o==0 and d in(12,13,14): setr(n,V(load2(R[0],R[m],S[d-12])))
        elif o==2 and d<3: emit(a,'%s = %s'%(load(R[n],S[d]),sp(R[m])))
        elif o==2 and d in(4,5,6):
            if n==15: 
                R[15]=V('SP',R[15].c-4)
                if m>=8: pass
                else: pushes.append(sp(R[m]))
            else: emit(a,'?predec')
        elif o==6 and d<3: setr(n,V(load(R[m],S[d])) if not(R[m].b=='LIT') else K(u32(R[m].c)))
        elif o==6 and d in(4,5,6):
            if m==15: R[15]=V('SP',R[15].c+4)
            else: emit(a,'?postinc')
        elif o==6 and d==3: setr(n,V(R[m].b,R[m].c))
        elif o==6 and d==7: setr(n,V('~'+par(R[m])))
        elif o==6 and d==11: setr(n,V('-'+par(R[m])))
        elif o==6 and d in(12,13,14,15): setr(n,V({12:'(uchar)',13:'(ushort)',14:'(char)',15:'(short)'}[d]+par(R[m])))
        elif o==1: emit(a,'%s = %s'%(load(R[n],'l',4*d),sp(R[m])))
        elif o==5: setr(n,V(load(R[m],'l',4*d)))
        elif w>>8 in(0x80,0x81): z=n; emit(a,'%s = %s'%(load(R[m],'bw'[z],d*(1+z)),sp(R[0])))
        elif w>>8 in(0x84,0x85): z=n-4; R[0]=V(load(R[m],'bw'[z],d*(1+z)))
        elif o==7: setr(n,V(R[n].b,R[n].c+s8(i)))
        elif o==3:
            if d==12:
                x,y=R[n],R[m]
                if y.b is None: setr(n,V(x.b,x.c+(y.c if y.c<0x80000000 else y.c-(1<<32)) if x.b else x.c+y.c))
                elif x.b is None: setr(n,V(y.b,y.c+x.c))
                else: setr(n,V('(%s + %s)'%(sp(V(x.b)),sp(V(y.b))),x.c+y.c))
            elif d==8:
                y=R[m]
                setr(n,V(R[n].b,R[n].c-y.c) if y.b is None else binop('-',R[n],y))
            elif d in(0,2,3,6,7): T[0]='%s %s %s'%(sp(R[n]),{0:'==',2:'>=u',3:'>=',6:'>u',7:'>'}[d],sp(R[m]))
            else: setr(n,V('?3%x(%s,%s)'%(d,R[n],R[m])))
        elif o==2 and d in(8,9,10,11):
            if d==8: T[0]='!(%s & %s)'%(sp(R[n]),sp(R[m])) if n!=m else '%s == 0'%sp(R[n])
            else: setr(n,binop({9:'&',10:'^',11:'|'}[d],R[n],R[m]))
        elif o==2 and d in(14,15): mac[0]='(%s * %s)'%(sp(R[n]),sp(R[m]))
        elif o==0 and d==7: mac[0]='(%s * %s)'%(sp(R[n]),sp(R[m]))
        elif w>>8==0x88: T[0]='%s == %d'%(sp(R[0]),s8(i))
        elif w>>8==0xC8: T[0]='!(%s & %d)'%(sp(R[0]),i)
        elif w>>8 in(0xC9,0xCA,0xCB): R[0]=binop({0xC9:'&',0xCA:'^',0xCB:'|'}[w>>8],R[0],K(i))
        elif w&0xF0FF in(0x4000,0x4020,0x4008,0x4018,0x4028):
            k={0:1,0x20:1,8:2,0x18:8,0x28:16}[w&0xFF]; x=R[n]; mm=re.fullmatch(r'\((.*) << (\d+)\)',x.b or '')
            if x.b is None: setr(n,K(x.c<<k))
            elif mm and not x.c: setr(n,V('(%s << %d)'%(mm[1],int(mm[2])+k)))
            else: setr(n,V('(%s << %d)'%(sp(x),k)))
        elif w&0xF0FF in(0x4001,0x4021,0x4009,0x4019,0x4029):
            k={1:1,0x21:1,9:2,0x19:8,0x29:16}[w&0xFF]; z='>>' if w&0xFF==0x21 else '>>u'; x=R[n]; mm=re.fullmatch(r'\((.*) %s (\d+)\)'%z,x.b or '')
            setr(n,V('(%s %s %d)'%(mm[1],z,int(mm[2])+k)) if mm and not x.c else V('(%s %s %d)'%(sp(x),z,k)))
        elif o==4 and d in(12,13):
            y=R[m]
            if y.b is None: setr(n,V('(%s %s %d)'%(sp(R[n]),'<<' if y.c>0 else '>>'+('' if d==12 else 'u'),abs(y.c))))
            else: setr(n,V('(%s shift %s)'%(sp(R[n]),sp(y))))
        elif w&0xF0FF==0x4011: T[0]='%s >= 0'%sp(R[n])
        elif w&0xF0FF==0x4015: T[0]='%s > 0'%sp(R[n])
        elif w&0xF0FF==0x0029: setr(n,V('(%s)'%T[0]))
        elif w&0xF0FF==0x001A: setr(n,V(mac[0]))
        elif w&0xF0FF in(0x4022,0x4026):
            R[15]=V('SP',R[15].c+(-4 if w&0xFF==0x22 else 4))
        elif w&0xF0FF==0x405A: fpul[0]=sp(R[n])
        elif w&0xF0FF==0x005A: setr(n,V(fpul[0]))
        elif o==15:
            def sf(k,v): F[k]=v; args[('f',k)]=1
            if w&0xFF==0x2D: sf(n,'(float)'+par(fpul[0]) if not re.fullmatch(r'-?\d+',fpul[0]) else fpul[0]+'.0f')
            elif w&0xFF==0x3D: fpul[0]='(long)'+par(F[n])
            elif w&0xFF==0x1D: fpul[0]=F[n]
            elif w&0xFF==0x0D: sf(n,'FP:'+fpul[0])
            elif w&0xFF==0x8D: sf(n,'0.0f')
            elif w&0xFF==0x9D: sf(n,'1.0f')
            elif w&0xFF==0x4D: sf(n,'-'+F[n])
            elif w&0xFF==0x5D: sf(n,'fabsf(%s)'%F[n])
            elif d in(0,1,2,3): sf(n,'(%s %s %s)'%(F[n],'+-*/'[d],F[m]) if not(d==0 and n==m and F[n]=='1.0f') else '2.0f')
            elif d in(4,5): T[0]='%s %s %s'%(F[n],{4:'==',5:'>'}[d],F[m])
            elif d==14: sf(n,'(%s + %s * %s)'%(F[n],F[0],F[m]))
            elif d==12: sf(n,F[m])
            elif d==8: sf(n,load(R[m],'f') if R[m].b!='LIT' else f32(u32(R[m].c)))
            elif d==6: sf(n,load2(R[0],R[m],'f'))
            elif d==10: emit(a,'%s = %s'%(load(R[n],'f'),F[m]))
            elif d==7: emit(a,'%s = %s'%(store_t(R[0],R[n],'f'),F[m]))
            else: emit(a,'?f %04X'%w)
        else: emit(a,'? %04X'%w)
        if R[15].b=='SP': frame[0]=0; frame[0]=-R[15].c if False else frame[0]
    def comb(x,y):
        if x.b is None: return V(y.b,y.c+x.c) if y.b else K(x.c+y.c)
        if y.b is None: return V(x.b,x.c+y.c)
        return None
    def load2(r0,rm,sz):
        c=comb(r0,rm)
        if c is not None and (c.b is not None): return load(c,sz)
        x,y=(r0,rm)
        g=x if x.b is None else y; h=y if g is x else x
        if g.b is None: return '%s[%s].%s'%(nm(g.c&0xFFFFFFFF),sp(h),sz)
        return '(%s + %s)->%s'%(sp(x),sp(y),sz)
    store_t=load2
    a=lo; prev=None
    # frame size: SP after prologue is reference. scan
    s=lo; spc=0
    while True:
        w=u16(s)
        if w&0xFF0F==0x2F06: spc-=4
        elif w&0xF0FF==0x4F22&0xF0FF and (w>>8)&15==15: spc-=4
        elif w>>8==0x7F: spc+=s8(w&255); s+=2; break
        elif w>>8==0x90 : lit=struct.unpack('<h',struct.pack('<H',u16(s+4+2*(w&255))))[0]
        elif w==0x3F0C: spc+=lit; s+=2; break
        else: break
        s+=2
    base=spc
    slot_=slot
    def slot(o): return 's%d'%(o-base)
    a=lo; saved={}; ended=False; nofall=False
    def keep(t):
        if t>a and t not in saved: saved[t]=({k:V(v.b,v.c) for k,v in R.items()},dict(F),T[0])
    while a<hi:
        if a not in code: a+=2; continue
        if a in targets:
            if nofall and a in saved:
                R.update(saved[a][0]); F.update(saved[a][1]); T[0]=saved[a][2]
            emit(a,'L%04X:'%(a&0xFFFF))
        nofall=False
        w=u16(a)
        if ended: R[15]=V('SP',base); ended=False
        t8=a+4+2*s8(w&255)
        hx=lambda t:'L%04X'%(t&0xFFFF)
        if w>>8 in(0x89,0x8D): 
            c=T[0]
            if w>>8==0x8D: step(a+2)
            keep(t8); emit(a,'if (%s) goto %s'%(c,hx(t8)))
        elif w>>8 in(0x8B,0x8F):
            c=T[0]
            if w>>8==0x8F: step(a+2)
            keep(t8); emit(a,'if NOT(%s) goto %s'%(c,hx(t8)))
        elif w>>12 in(0xA,0xB):
            x=w&0xFFF; x=x-4096 if x&0x800 else x; t=a+4+2*x
            if u16(a+2)!=9: step(a+2)
            if w>>12==0xB: call(a,nm(t)); a+=4; continue
            # skip bra to next code
            keep(t); nofall=True; emit(a,'goto '+hx(t)); a+=4; continue
        elif w&0xF0FF==0x400B:
            t=sp(R[(w>>8)&15]); step(a+2); call(a,t); a+=4; continue
        elif w==0x000B:
            if u16(a+2)!=9: step(a+2)
            emit(a,'return %s'%sp(R[0])); ended=True; nofall=True; a+=4; continue
        elif a in tables:
            for t in tables[a]: keep(t)
            nofall=True
            emit(a,'switch: '+' '.join('%d:%s'%(i,hx(t)) for i,t in enumerate(tables[a]))+'   [r0=%s]'%sp(R[0])); a+=4; continue
        else: step(a)
        a+=2
    # peephole: fold t = call used once immediately
    res=[]
    for k,(a,s) in enumerate(out): res.append(s if s.startswith('L') and s.endswith(':') else '  '+s)
    txt='\n'.join(res)
    # drop gotos to next label
    txt=re.sub(r'  goto (L\w+)\n(?=\1:)','',txt)
    # merge tN = f(); x = tN
    txt=re.sub(r'  (t\d+) = (.*)\n  (s\d+|\S+->\S+) = \1\n',r'  \3 = \2\n',txt)
    # a call used once, in the next statement
    def one(m):
        rest=txt[m.end():]
        return m[0]
    changed=True
    while changed:
        changed=False
        for m in re.finditer(r'  (t\d+) = (.*)\n(.*)\n',txt):
            if len(re.findall(r'\b%s\b'%m[1],txt))==2 and re.search(r'\b%s\b'%m[1],m[3]) and 'return' not in m[3]:
                txt=txt[:m.start()]+re.sub(r'\b%s\b'%m[1],lambda _:m[2],m[3])+'\n'+txt[m.end():]; changed=True; break
    # remove unused tN
    for t in set(re.findall(r'\bt\d+\b',txt)):
        if len(re.findall(r'\b%s\b'%t,txt))==1: txt=re.sub(r'\b%s = '%t,'',txt)
    # invert "if (c) goto A; goto B; A:" 
    txt=re.sub(r'  if NOT\((.*)\) goto (L\w+)\n  goto (L\w+)\n(?=\2:)',r'  if (\1) goto \3\n',txt)
    txt=re.sub(r'  if \((.*)\) goto (L\w+)\n  goto (L\w+)\n(?=\2:)',r'  if NOT(\1) goto \3\n',txt)
    lab=set(re.findall(r'goto (L\w+)|:(L\w+)',txt)); lab={x for p in lab for x in p if x}
    txt='\n'.join(l for l in txt.split('\n') if not(l.startswith('L') and l[:-1] not in lab))
    print('== f_%08X  frame %d'%(lo,-spc)); print(txt)
if __name__=='__main__':
    cen=sorted(int(l.split('\t')[0],16) for l in open(ROOT+'/build/census.tsv') if re.match('[0-9A-F]{8}\t',l))
    lo,hi=int(sys.argv[1],16),int(sys.argv[2],16)
    extra=[int(x,16) for x in sys.argv[3:]]
    st=sorted(set([a for a in cen if lo<=a<hi]+[lo]+extra))
    for a,b in zip(st,st[1:]+[hi]): decomp(a,b)
