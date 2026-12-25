# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
import sys;sys.path[:0]=['/tmp/x'];a_=sys.argv[1:];sys.argv=['x']
import tune as T
for x in a_:
    b,n=x.split(':');print('/////',x)
    for k,m,s in T.PT.chunks(open('/tmp/x/tuned/%s.c'%b).read()):
        if m==n:print(s.strip()[:1500])
