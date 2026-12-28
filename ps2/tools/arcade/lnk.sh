cd "${KOFXI_PS2:?export it: the folder ps2 of this repository}"; python3 /tmp/x/link.py; make -s census|tail -n1|cut -c1-60; python3 -m splat split config/splat.yaml >/dev/null 2>&1; /tmp/all.sh 8
