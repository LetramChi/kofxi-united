# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import struct
def load(path):
    """functions with their relocations, and data objects: ({name:(words,[(off,type,sym,addend)],bind)}, {name:(bytes,relocs)})"""
    d=open(path,'rb').read()
    shoff=struct.unpack_from('<I',d,32)[0]; sz,cnt=struct.unpack_from('<HH',d,46)
    H=[struct.unpack_from('<10I',d,shoff+i*sz) for i in range(cnt)]
    st=next(h for h in H if h[1]==2); so=H[st[6]][4]
    S=[]
    for at in range(st[4],st[4]+st[5],16):
        n,v,l,info,o,sec=struct.unpack_from('<IIIBBH',d,at); S.append((d[so+n:d.index(b'\0',so+n)].decode('latin1'),v,l,info,sec))
    R={}
    for h in H:
        if h[1] in(4,9):
            L=R.setdefault(h[7],[])
            for at in range(h[4],h[4]+h[5],12 if h[1]==4 else 8):
                if h[1]==4: o,i,a=struct.unpack_from('<IIi',d,at)
                else: o,i=struct.unpack_from('<II',d,at); a=None
                L.append((o,i&255,i>>8,a))
    F={};D={}
    for idx,(n,v,l,info,sec) in enumerate(S):
        if not 0<sec<cnt: continue
        h=H[sec]
        if h[1]==1 and h[2]&4:
            if info&15==2: F[n]=([w for w in struct.unpack_from('<%dI'%(l//4),d,h[4]+v)],[(o-v,t,s,a) for o,t,s,a in R.get(sec,[]) if v<=o<v+l],info>>4)
        elif info&15 in(0,1) and h[1] in(1,8) and h[2]&2:
            D[idx]=(n,(d[h[4]+v:h[4]+v+l] if h[1]==1 else None),l,[(o-v,t,s,a) for o,t,s,a in R.get(sec,[]) if v<=o<v+l],info>>4)
    return F,D,S
