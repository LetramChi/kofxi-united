# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""root.py - where the folder `ps2` of this repository is, for these scripts: from their own place or, when they are copied to
/tmp/x, from the variable KOFXI_PS2."""
import os
import sys

ROOT = os.environ.get('KOFXI_PS2') or os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if not os.path.exists(ROOT + '/config/splat.yaml'):
    sys.exit("export KOFXI_PS2=the folder `ps2` of this repository")
