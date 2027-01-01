#!/bin/bash
# Copyright (C) 2026 LetramChi and contributors. AGPL-3.0, with the terms of NOTICE.md
# appimage.sh PROGRAM TO.AppImage - the Linux program in one file, for a Steam Deck and the rest (docs/linux.md). It needs squashfs-tools, curl and python3.
# With it go the libraries of 32 bits that SDL opens, as Ubuntu has them, for systems without them: desk.c takes the system's own first.
set -e
PROGRAM=$(readlink -f "$1"); TO=$(readlink -m "$2"); ROOT=$(cd "$(dirname "$0")/.." && pwd)
RUNTIME=https://github.com/AppImage/type2-runtime/releases/download/20251108/runtime-x86_64
SUM=2fca8b443c92510f1483a883f60061ad09b46b978b2631c807cd873a47ec260d
KEEP=$ROOT/ps2/build/runtime-x86_64
[ -e "$KEEP" ] || curl -sfL "$RUNTIME" -o "$KEEP"
echo "$SUM  $KEEP" | sha256sum -c --quiet
A=$(mktemp -d); trap 'rm -r "$A"' EXIT
mkdir -p "$A/usr/lib32" "$A/usr/share/doc"
install -m 755 "$PROGRAM" "$A/kofxi-united"
cp "$ROOT/ps2/port/res/kofxi-united.png" "$A/"; ln -s kofxi-united.png "$A/.DirIcon"
cp "$ROOT/LICENSE" "$ROOT/NOTICE.md" "$ROOT"/ps2/port/res/*.txt "$A/usr/share/doc/"; cp "$ROOT"/arcade/port/res/*.txt "$A/usr/share/doc/"
cp "$ROOT/ps2/build/tls-src/LICENSE" "$A/usr/share/doc/Mbed-TLS-LICENSE.txt"; cp "$ROOT/ps2/build/sdl-src/LICENSE.txt" "$A/usr/share/doc/SDL-LICENSE.txt"
cp "$ROOT/arcade/NOTICE.md" "$A/usr/share/doc/NOTICE-arcade.md"; cp "$ROOT/ps2/NOTICE.md" "$A/usr/share/doc/NOTICE-ps2.md"
cp "$ROOT/port/gekkonet/LICENSE" "$A/usr/share/doc/GekkoNet-LICENSE.txt"; cp "$ROOT/port/gekkonet/zpp/LICENSE" "$A/usr/share/doc/zpp_bits-LICENSE.txt"; cp "$ROOT/port/monocypher/LICENCE.md" "$A/usr/share/doc/Monocypher-LICENCE.md"
cat > "$A/kofxi-united.desktop" <<'D'
[Desktop Entry]
Type=Application
Name=KOF XI United
Exec=kofxi-united
Icon=kofxi-united
Categories=Game;ArcadeGame;
D
cat > "$A/AppRun" <<'D'
#!/bin/sh
HERE=$(dirname "$(readlink -f "$0")")
export APPDIR="$HERE"
if [ ! -e /lib/ld-linux.so.2 ] && [ ! -e /usr/lib/ld-linux.so.2 ] && [ ! -e /usr/lib32/ld-linux.so.2 ]; then
    T="KOF XI United is a 32-bit program, and this system has no 32-bit libraries. Installing Steam brings them. If not, look for glibc and the graphics drivers of 32 bits: lib32-glibc (Arch), libc6:i386 (Debian, Ubuntu), glibc.i686 (Fedora)."
    echo "$T" >&2
    zenity --error --text="$T" 2>/dev/null || kdialog --error "$T" 2>/dev/null || xmessage "$T" 2>/dev/null
    exit 1
fi
exec "$HERE/kofxi-united" "$@"
D
chmod 755 "$A/AppRun"
python3 - "$A" <<'P'
import os, shutil, subprocess, sys
to = sys.argv[1]
at = '/usr/lib/i386-linux-gnu/'
want = ('libX11.so.6 libXext.so.6 libXcursor.so.1 libXi.so.6 libXfixes.so.3 libXrandr.so.2 libXss.so.1 libwayland-client.so.0 '
        'libwayland-cursor.so.0 libwayland-egl.so.1 libxkbcommon.so.0 libdbus-1.so.3 libpulse.so.0 libudev.so.1 libvulkan.so.1').split()
own = {'libc.so.6', 'libm.so.6', 'ld-linux.so.2', 'libdl.so.2', 'libpthread.so.0', 'librt.so.1', 'libresolv.so.2'}     # the system's C library
packages, lines = set(), []


def go(name, order):
    if name in own or name in order:
        return
    path = next((d + name for d in (at, at + 'pulseaudio/') if os.path.exists(d + name)), None)
    if not path:
        sys.exit('there is no %s of 32 bits here: docs/linux.md says which packages' % name)
    for line in subprocess.run(['objdump', '-p', path], capture_output=True, text=True).stdout.splitlines():
        if 'NEEDED' in line:
            go(line.split()[1], order)
    order.append(name)
    shutil.copy(os.path.realpath(path), to + '/usr/lib32/' + name)
    who = subprocess.run(['dpkg', '-S', '*' + os.path.basename(os.path.realpath(path))], capture_output=True, text=True).stdout
    packages.update(p.split(':')[0] for p in who.splitlines() if ':i386' in p)


for name in want:                       # desk.c: desk_libraries
    needs = []
    go(name, needs)
    lines.append(name + ' ' + ' '.join(needs))
open(to + '/usr/lib32/order.txt', 'w').write('\n'.join(lines) + '\n')
os.makedirs(to + '/usr/share/doc/libraries')
for p in sorted(packages):
    c = '/usr/share/doc/%s/copyright' % p
    if os.path.exists(c):
        shutil.copy(c, to + '/usr/share/doc/libraries/%s.txt' % p)
open(to + '/usr/share/doc/libraries/README.txt', 'w').write(
    'usr/lib32 has these packages of Ubuntu, as they are, for systems without them. Each one keeps its license, beside this file.\n'
    'Their source: https://packages.ubuntu.com and https://launchpad.net/ubuntu\n\n' + '\n'.join(
        subprocess.run(['dpkg-query', '-W', '-f', '${source:Package} ${source:Version} (${Package})', p + ':i386'], capture_output=True, text=True).stdout for p in sorted(packages)) + '\n')
P
mksquashfs "$A" "$TO.tmp" -root-owned -noappend -comp zstd -Xcompression-level 19 -b 1M -quiet -no-progress
cat "$KEEP" "$TO.tmp" > "$TO"; rm "$TO.tmp"; chmod 755 "$TO"
ls -l "$TO"
