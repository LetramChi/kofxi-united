# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys; sys.path[:0]=['/tmp/x']; sys.argv=['x']+sys.argv[1:]
import tune as T, collections
c=collections.Counter(); big=0
for b in sys.argv[1:]:
    src=open('/tmp/x/tuned/%s.c'%b).read(); ch=T.PT.chunks(src)
    TT={n:T.target(n) for k,n,s in ch if k=='func' and T.target(n)}
    sc=T.scores(src,TT,'st'+b); 
    print(b,sorted([(v,n,hex(TT[n]),hex(T.CSZ[TT[n]])) for n,v in sc.items() if v])[:60])
