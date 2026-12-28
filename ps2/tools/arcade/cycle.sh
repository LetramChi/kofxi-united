cd "${KOFXI_PS2:?export it: the folder ps2 of this repository}"
rm -f /tmp/x/soft.pkl; python3 /tmp/x/awcomp.py | cut -c1-300; python3 /tmp/x/pair.py|tail -n1; python3 /tmp/x/exact.py; python3 /tmp/x/resolve.py>/dev/null; python3 /tmp/x/soft.py|head -n1; python3 /tmp/x/resolve.py|tail -n4|cut -c1-120
python3 /tmp/x/port.py -v > /tmp/x/port.log 2>&1; tail -n1 /tmp/x/port.log; grep FAIL -A6 /tmp/x/port.log | cut -c1-600
python3 - <<'P'
import pickle,collections
for b,w,e,l,o in pickle.load(open('/tmp/x/port.pkl','rb')):
    for x in l or []:
        if 'nothing' not in x and 'differs:' not in x: print(b,x[:150])
P
