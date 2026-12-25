# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# wv.py STEM VARIANTS.py : whole-file scores of text variants
# VARIANTS.py fills V[name] = text, from BASE and R(old, new)
import sys,subprocess,re,os
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../..')); st=sys.argv[1]
BASE=open('src/game/%s.c'%st).read(); V={'base':BASE}
def R(a,b,n=1):
    assert a in BASE,a; return BASE.replace(a,b,n)
exec(open(sys.argv[2]).read())
os.makedirs('build/var/game',exist_ok=True)
if not os.path.exists('build/var/include'): os.symlink('../../src/include','build/var/include')
for k,t in V.items():
    f='build/var/game/%s.c'%st; open(f,'w').write(t)
    o=subprocess.run(['python3','tools/cmatch.py',f,'build/kofxi.bin','--awsdk',os.environ['AWSDK'],'--map','build/kofxi_sdk.map'],capture_output=True,text=True).stdout
    m=re.search(r'total: .*',o); fb=re.search(r'^   8C\w+ (f_\w+)',o,re.M); e=re.findall(r'.*\(E\).*',o)
    print('%-12s'%k,m[0] if m else e[:2], 'primera:',fb and fb[1])
