#!/usr/bin/env python3
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
"""Downloads the tools the build needs into tools/ (git ignores them):

  tools/binutils/   GNU binutils for the R5900, as decompals builds them (as, ld, objcopy, objdump)
  tools/wibo        runs the Windows compilers on Linux (not needed on Windows; on macOS use Linux in a VM or docker)
  tools/mwcc/<id>/  the builds of Metrowerks' mwccps2 that compile SNK's code as it is in the executable: the 3.0.1
                    builds of 2003-2006 (docs/compiler.md), as decomp.me keeps them

  setup.py [--no-compilers]

Then: pip install -r requirements.txt (splat, spimdisasm, rabbitizer).
"""
import io
import os
import platform
import stat
import sys
import tarfile
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, 'tools')
BINUTILS = 'https://github.com/decompals/binutils-mips-ps2-decompals/releases/latest/download/binutils-mips-ps2-decompals-%s.tar.gz'
WIBO = 'https://github.com/decompals/wibo/releases/download/0.7.0/wibo'
COMPILERS = 'https://github.com/decompme/compilers/releases/download/compilers/%s.tar.gz'
# every 3.0.1 build: all of them give SNK's code of src/check/compiler_check.c (22 Dec 2026); the one SNK used is
# still to be told apart with more functions
CANDIDATES = ['mwcps2-3.0.1b44-030325', 'mwcps2-3.0.1b51-030512', 'mwcps2-3.0.1b74-030811', 'mwcps2-3.0.1b75-030916',
              'mwcps2-3.0.1b87-031208', 'mwcps2-3.0.1b95-040309', 'mwcps2-3.0.1b103-040528', 'mwcps2-3.0.1b119-040914',
              'mwcps2-3.0.1b145-050209', 'mwcps2-3.0.1b151-050317', 'mwcps2-3.0.1b198-051011', 'mwcps2-3.0.1b205-051227',
              'mwcps2-3.0.1b210-060308']


def fetch(url):
    print('downloading', url)
    with urllib.request.urlopen(url, timeout=120) as r:
        return r.read()


def untar(blob, into):
    os.makedirs(into, exist_ok=True)
    with tarfile.open(fileobj=io.BytesIO(blob)) as t:
        t.extractall(into, filter='data') if sys.version_info >= (3, 12) else t.extractall(into)
    for name in os.listdir(into):
        path = os.path.join(into, name)
        if os.path.isfile(path):
            os.chmod(path, os.stat(path).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)


def main(argv):
    system = platform.system()
    host = {'Linux': 'linux-x86-64', 'Darwin': 'mac-arm64' if platform.machine() == 'arm64' else 'mac-x86-64',
            'Windows': 'windows-x86-64'}.get(system)
    if not host:
        sys.exit('no binutils build for %s' % system)
    target = os.path.join(TOOLS, 'binutils')
    if not os.path.isdir(target):
        untar(fetch(BINUTILS % host), target)
    if system == 'Linux' and not os.path.exists(os.path.join(TOOLS, 'wibo')):
        with open(os.path.join(TOOLS, 'wibo'), 'wb') as f:
            f.write(fetch(WIBO))
        os.chmod(os.path.join(TOOLS, 'wibo'), 0o755)
    if '--no-compilers' not in argv:
        for c in CANDIDATES:
            into = os.path.join(TOOLS, 'mwcc', c)
            if not os.path.isdir(into):
                untar(fetch(COMPILERS % c), into)
    print('tools ready in', TOOLS)


if __name__ == '__main__':
    main(sys.argv)
