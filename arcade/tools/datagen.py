#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Escribe en C los datos de un archivo, leidos de la ROM, con los tipos que el archivo ya declara.

    datagen.py ARCHIVO.c DESDE HASTA [PROG]

Toma cada `extern ... g_DIRECCION` del archivo que cae en el tramo y la escribe como definicion con
su inicializador: numeros segun su tipo, punteros por su nombre (o el texto, si apunta a uno),
structs y arreglos con sus llaves. Un arreglo sin tamano llega hasta el simbolo siguiente. Avisa
si algo no cierra: un tipo mas largo que el hueco, bytes que nadie declara o un puntero a algo sin
declarar. Las definiciones van al final del archivo: asi los textos que nombran quedan en C
despues de los del codigo, como en la ROM. Necesita pycparser y cpp.
"""
import re,struct,subprocess,sys,os
sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
import names
B=0x8c010000; d=b''
from pycparser import c_parser,c_ast,c_generator
def prep(path):
    t=open(path).read(); t=re.sub(r'#include <[^>]*>','',t); t=re.sub(r'(?m)^#pragma.*$','',t)
    t=subprocess.run(['cpp','-P','-I','src/include','-'],input=t,capture_output=True,text=True,check=True).stdout
    t=re.sub(r'va_arg\(([^,()]+),[^()]*\)',r'(0)',t)
    return 'typedef char *va_list; typedef unsigned int size_t;\n'+t
class T:
    def __init__(s,path):
        s.ast=c_parser.CParser().parse(prep(path)); s.td={};s.st={};s.ex={}
        for n in s.ast.ext:
            if isinstance(n,c_ast.Typedef): s.td[n.name]=n.type; s.reg(n.type)
            elif isinstance(n,c_ast.Decl):
                s.reg(n.type)
                if n.name: s.ex[n.name]=n
            elif isinstance(n,c_ast.FuncDef): s.ex[n.decl.name]=n.decl
    def reg(s,t):
        while isinstance(t,(c_ast.TypeDecl,c_ast.ArrayDecl,c_ast.PtrDecl)): t=t.type
        if isinstance(t,(c_ast.Struct,c_ast.Union)) and t.decls:
            if t.name: s.st[t.name]=t
            for q in t.decls: s.reg(q.type)
    def res(s,t):
        while isinstance(t,c_ast.TypeDecl): t=t.type
        if isinstance(t,c_ast.IdentifierType) and t.names[0] in s.td: return s.res(s.td[t.names[0]])
        if isinstance(t,(c_ast.Struct,c_ast.Union)) and not t.decls: return s.st[t.name]
        return t
    def const(s,e):
        return eval(c_generator.CGenerator().visit(e))
    def sa(s,t):
        t=s.res(t)
        if isinstance(t,(c_ast.PtrDecl,c_ast.FuncDecl)): return 4,4
        if isinstance(t,c_ast.ArrayDecl):
            z,a=s.sa(t.type); return z*(s.const(t.dim) if t.dim else 0),a
        if isinstance(t,c_ast.IdentifierType):
            n=t.names; z=1 if 'char' in n else 2 if 'short' in n else 8 if 'double' in n else 4; return z,z
        o=0;A=1
        for q in t.decls:
            z,a=s.sa(q.type); A=max(A,a)
            if isinstance(t,c_ast.Union): o=max(o,z)
            else: o=(o+a-1)//a*a+z
        return (o+A-1)//A*A,A
    def names(s): return s.ex
    def val(s,t,a,end,ind=0,hexl=False):
        t=s.res(t); x=lambda f:struct.unpack_from(f,d,a-B)[0]
        if isinstance(t,c_ast.PtrDecl):
            v=x('<I')
            if not v: return '0'
            return s.sym(v,t)
        if isinstance(t,c_ast.IdentifierType):
            n=t.names
            if 'float' in n:
                f=x('<f'); r=repr(f)
                for p in range(1,10):
                    q='%.*g'%(p,f)
                    if struct.pack('<f',float(q))==struct.pack('<f',f): r=q; break
                if 'e' in r: r=repr(float(r))
                return (r if '.' in r else r+'.0')+'f'
            u='unsigned' in n; k={1:'b',2:'h',4:'i'}[s.sa(t)[0]]; v=x('<'+(k.upper() if u else k))
            return ('0x%X'%v if u and v>=4096 else '-2147483647 - 1' if v==-2**31 else str(v))
        if isinstance(t,c_ast.ArrayDecl):
            z,_=s.sa(t.type); n=s.const(t.dim) if t.dim else (end-a)//z
            L=[s.val(t.type,a+i*z,a+i*z+z,ind+1) for i in range(n)]
            return s.wrap(L,ind,z)
        o=0;L=[]
        for q in t.decls:
            z,al=s.sa(q.type); o=(o+al-1)//al*al; L.append(s.val(q.type,a+o,a+o+z,ind+1)); 
            if isinstance(t,c_ast.Union): break
            o+=z
        return s.wrap(L,ind,0)
    def wrap(s,L,ind,z):
        one='{ '+', '.join(L)+' }'
        if len(one)<92-4*ind and '\n' not in one: return one
        pad='    '*(ind+1); out=[];cur=pad
        nested=any(l.startswith('{') for l in L)
        if nested and max(map(len,L))>30:
            return '{\n'+''.join(pad+l+',\n' for l in L).rstrip(',\n')+'\n'+'    '*ind+'}'
        for l in L:
            if len(cur)+len(l)+2>96 and cur.strip(): out.append(cur.rstrip()); cur=pad
            cur+=l+', '
        out.append(cur.rstrip(', ').rstrip()); return '{\n'+'\n'.join(out)+'\n'+'    '*ind+'}'
    def sym(s,v,t):
        for n in (names.called(v),'g_%08X'%v):
            if n in s.ex or n in s.defd: return n
        if 0x8c10ddb4<=v<0x8c1164b0:
            e=d.index(b'\0',v-B); b=d[v-B:e]
            if b and all(32<=c<127 for c in b): return '"%s"'%b.decode().replace('\\','\\\\').replace('"','\\"')
        s.miss.add(v); return names.called(v) if v<0x8c108b68 else 'g_%08X'%v
def gen(path,lo,hi,types=None,skip=()):
    """types: {nombre: 'decl C completa'} agrega o cambia declaraciones"""
    t=T(path); t.miss=set(); types=types or {}
    ex={}
    for n,c in types.items():
        # parsea en el contexto de los typedef del archivo
        src=prep(path)+'\n'+ re.sub(r'\b%s\b'%n,n+'_x',c); a=c_parser.CParser().parse(src); ex[n]=a.ext[-1]; t.reg(ex[n].type)
        ex[n].name=n
    for n,q in t.ex.items():
        m=names.address(n,'g') if n[:2]=='g_' else 0
        if m and lo<=m<hi and n not in ex and n not in skip: ex[n]=q
    t.defd=set(ex); K=sorted(names.address(n) for n in ex); out=[]
    if K[0]!=lo: print('FALTA el comienzo %X (primero %X)'%(lo,K[0]))
    G=c_generator.CGenerator()
    for a,b in zip(K,K[1:]+[hi]):
        n=names.AT.get(a,'g_%08X'%a); q=ex[n]; ty=q.type; r=t.res(ty); z,_=t.sa(ty)
        if isinstance(r,c_ast.ArrayDecl) and not r.dim:
            ez,_=t.sa(r.type); k=(b-a)//ez; left=b-a-k*ez
        else: left=b-a-z
        if left<0 or (left and any(d[b-left-B:b-B])) or left>3: print('OJO %s: tamano %d, hay %d hasta %X, sobran %d'%(n,z,b-a,b,left))
        v=t.val(ty,a,b); q.storage=[]; q.init=None; s=G.visit(q).replace('extern ',''); s=s.replace(n+'_x',n)
        out.append('%s = %s;'%(s,v))
    if t.miss: print('sin declarar:',[hex(x) for x in sorted(t.miss)])
    return '\n'.join(out)+'\n'
if __name__ == "__main__":
    if len(sys.argv) < 4:
        sys.exit(__doc__)
    d = open(sys.argv[4] if len(sys.argv) > 4 else "build/kofxi.bin", "rb").read()
    print(gen(sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)))
