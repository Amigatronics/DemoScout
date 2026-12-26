# DemoScout

**Find, download and play Amiga demos, on the Amiga.**

DemoScout is a demo downloader and a demo player in a single program for AmigaOS 3.x. It finds demos listed at [pouet.net](https://www.pouet.net), downloads and unpacks them, and plays them in one of two ways:

- **Native:** directly on your Amiga, with its own hardware and in full screen.
- **Emulation:** in a window or in full screen, on an emulated Amiga 500 or Amiga 1200, while Workbench keeps running.

![DemoScout playing Desert Dream](docs/screenshot1.png)

## Requirements

- AmigaOS 3.0 or newer and a 68020 or better
- Workbench on a graphics card (RTG), 15 bits or more
- An Internet connection and AmiSSL 6.1 or newer (the installer can download it)

**A PiStorm is recommended.** It is not required, but the emulation mode needs a very fast processor. Without one you can still find, download and play demos in native mode.

No Kickstart is included. For Amiga 500 demos, copy your own Kickstart 1.3 file to the `ROMs` drawer.

## Download

Get the latest `.lha` from the [Releases](https://github.com/Amigatronics/DemoScout/releases) page, unpack it and double-click on `Install`.

The full manual is [DemoScout.readme](package/DemoScout.readme), also [in Spanish](package/DemoScout_readme_en_espanol.txt).

## Source code

| Folder | Contents |
| --- | --- |
| `DemoScout` | The program |
| `DemoUAE` | The emulator that plays the demos, based on E-UAE |
| `package` | Installer, languages, skins and icons, as shipped |

Both are built on Linux with the m68k-amiga-elf toolchain of [vscode-amiga-debug](https://github.com/BartmanAbyss/vscode-amiga-debug). DemoScout also needs the AmiSSL SDK headers:

```sh
export B=/path/to/vscode-amiga-debug/bin/linux
export SDK=/path/to/AmiSSL/Developer/include
(cd DemoScout && bash build.sh)
(cd DemoUAE && bash build68.sh)
```

## Reporting problems

Set *Log, to report problems* to On in Preferences, play the demo that fails in emulation for two or three minutes, and send us the file with its name from the `Logs` drawer: amigatronics@amigatronics.com

## License

GNU General Public License, version 2 or later. See [COPYING](COPYING).

DemoScout includes E-UAE code (GPL 2), xDMS by André Rodrigues de la Rocha (public domain), stb_image by Sean Barrett (public domain), and bitmaps made from the Exo 2 and Orbitron fonts (SIL Open Font License, see [LICENSES](LICENSES)). The demos belong to their authors.

By Isra Ortuño (Gogeta) - [Amigatronics](https://amigatronics.com), written with the help of Claude.
