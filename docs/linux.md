# Linux and Steam Deck

The same program as in Windows, in one file: `kofxi-united-X.Y.Z-linux.AppImage`. The two versions, the options, the HD, NETPLAY, replays and updates are the same,
and Windows and Linux play online with each other.

## Play

1. Put the AppImage in a folder of its own, with your `.iso` and your `kofxi.zip` beside it.
2. Let it run: in its properties, *Is executable*; or `chmod +x kofxi-united-*.AppImage`.
3. Open it. `kofxi.ini`, `kofxi.log`, `data`, `saves` and `replays` go in that folder. If it cannot be written, in `~/.local/share/kofxi-united`.

If the disc or the ROM are not there, the program shows the folders and you choose them, with the keyboard or a gamepad.

**Steam Deck:** in Desktop Mode, do the three steps; then, in Steam, *Add a Non-Steam Game* and choose the AppImage. In Gaming Mode it opens in full screen. The menu
of the options is START + BACK (the two small buttons at the sides of the screen), because the STEAM button is Steam's. `MENU BUTTON`, in `CONTROLS`, changes it.
To write in the chat or your name, STEAM + X shows Steam's keyboard; the program has one of its own for the name and the code.

## What it needs

It is a 32-bit program, as in Windows, so the system has to have the 32-bit C library (2.35 or later) and the 32-bit driver of the graphics card. **Where Steam is
installed, they are there**. If not:

| | |
|---|---|
| Arch and its family | `lib32-glibc`, and `lib32-vulkan-radeon`, `lib32-vulkan-intel` or `lib32-nvidia-utils` |
| Debian, Ubuntu, Mint | `sudo dpkg --add-architecture i386`, and then `libc6:i386`, `mesa-vulkan-drivers:i386` or NVIDIA's `libnvidia-gl-...:i386` |
| Fedora | `glibc.i686`, `mesa-vulkan-drivers.i686` |

The rest comes inside, and is used only if the system does not have it: `kofxi.log` says what was taken from there.

- The picture is Vulkan's. Without it the processor draws, at 640 x 480: `RENDERER`, `SOFTWARE`. There is no OpenGL in Linux.
- If it does not open and says something about FUSE: `APPIMAGE_EXTRACT_AND_RUN=1 ./kofxi-united-*.AppImage`.
- The window is X11's, or XWayland's in a Wayland desktop. `SDL_VIDEODRIVER=wayland` makes it Wayland's, only with Vulkan.

## Build

In Ubuntu 24.04, or another one with these packages, some of them of 32 bits (`sudo dpkg --add-architecture i386`):

```
sudo apt install gcc-multilib g++-multilib cmake ninja-build git curl squashfs-tools wayland-protocols libwayland-bin \
  lib{x11,xext,xrandr,xcursor,xi,xfixes,xss,xtst,xkbcommon,wayland,decor-0,pulse,pipewire-0.3,asound2,udev,dbus-1,egl}-dev:i386 libvulkan1:i386
make sdl-linux    # once: SDL 3 and Mbed TLS
make linux        # ps2/build/port/linux-sdl/kofxi-united.AppImage
```

`make linux-dev` makes the one for tests, that can be beside the other.

## How it is made

- `ps2/port/src/window_sdl.c` has the window, and `arcade/port/src/window_sdl.c` uses it (`united.h`), as `window_win32.c` in Windows. What the two share, keys, sound,
  the picture made by the processor, questions and the list of files, is in `port/src/desk.c`. All of it is in the game's thread.
- The arcade version has a stack of its own with `makecontext`, where Windows has a fiber.
- `port/src/secure.c` is the line to the code server and to GitHub: Mbed TLS with the system's certificates. Windows uses its own, WinHTTP.
- Two players need the same source, and not the same build: `SOURCE`, in the arcade's `version.h`, is a sum of it, and `net.c` compares it. What goes between two PCs has
  to be laid out alike in both: in 32-bit Linux a `double` in a structure goes at a multiple of 4, and in Windows of 8. Those that travel say `aligned(8)` or `packed`.
- The fights are the same to the last bit. `--same FILE` writes a sum of what is seen in each frame: 10 runs of 30,000 frames with random buttons, 258,000 frames of them in
  fights, gave the same file in the Linux build and in the Windows one.
- The system's libraries go before the ones inside the AppImage (`desk_libraries`): those of the graphics driver have to be the system's.
