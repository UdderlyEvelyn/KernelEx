# KernelEx build environment under Linux (Wine + DOSBox-X)

This document describes the working Linux-side build environment used for the
KernelEx reconstruction: a Wine prefix for the Windows toolchains, a DOSBox-X
Windows 98 image for runtime checks, and a Python harness that drives VC6 from
Linux. It is a setup/ops document; provenance of the reconstructed sources is in
`docs/provenance.md`.

Last updated: 2026-12-06.

## 1. Components

### Linux host

- Wine 11.23 (`wine`, `winecfg`).
- Python 3, 7-Zip (`7z`), `objdump`, Ghidra 12.2 headless (`analyzeHeadless`).
- Git clone of `https://github.com/itsmattkc/MSVC600` at pinned commit
  `001c4bafdcf2ef4b474d693acccd35a91e848f40` (portable VC6 SP6 command-line
  tools, ~223 MiB). This is the same tree that `nolffan/toolchains` builds as
  `msvc-6.00-9782`. It provides `CL.EXE` 12.00.8804, backend `C2.DLL`
  12.00.9782 (the SP6 backend), `LINK.EXE`, `LIB.EXE`, `NMAKE.EXE`, and `RC.EXE`.
  Verified locally: the clone is at the pinned SP6 commit and `C2.DLL` reports
  `12.00.9782.0`; a hello-world C program compiled, linked, and ran under Wine,
  and `kexcrt.lib` / `core/Release/KernelEx.dll` built with the same tree.

### Wine prefix

Current prefix: `~/.wine`.

Installed/staged:

- `C:\MSVC600` — portable VC6 tree copied from the Linux clone.
- `C:\98DDK` — Win98 DDK installed from `98DDK.rar`
  (`https://tenox.pdp-11.net/os/win9x/98DDK.rar`).
- `C:\Program Files\Microsoft Platform SDK` — April 2005 Server 2003 SP1 SDK,
  installed from the Archive.org ISO below. Kept only as a fallback.
- `C:\PSDK_Feb2003` — **preferred** manual staging of the February 2003 SDK,
  extracted from the CAB payloads of `en_platformsdk_win2003.exe`. The harness
  puts its `Include`/`Lib` directories first.
- NSIS 3.11 portable from SourceForge (`nsis-3.11/Bin/makensis.exe`).

`MSPDB60.DLL` must be reachable through `WINEPATH` from
`C:\MSVC600\Common\MSDev98\Bin`, otherwise `CL.EXE` fails to start.

### PSDK source (user-provided)

The installed SDK came from:

- <https://archive.org/details/platform-sdk-from-microsoft-windows-server-2003-with-service-pack-1-april-2005-edition-english>
- ISO: `en_ws_2003_sp1_sdk_april_2005.iso` (395.2 MiB, publication date 2005-04-16).

Important caveat: this is the **April 2005 Server 2003 R2 SP1 Platform SDK**, not
the February 2003 edition. Microsoft's own download page states that the last SDK
working with VC6 is the February 2003 edition. The February 2003 SDK is therefore
the correct one for this reconstruction.

Microsoft download `id=15656` is **not** the VC6-compatible edition: it is the
Windows Server 2003 SP1 Platform SDK ISO, version `3790.1830`, file
`5.2.3790.1830.15.PlatformSDK_Svr2003SP1_rtm.img`. Its `ntverp.h` reports build
3790 with QFE 1830. Use the February 2003 SDK instead: Archive.org item
`msdn-full`, file `Platform SDK and DDKs/en_platformsdk_win2003.exe`.

The user-provided copy at `~/Downloads/en_platformsdk_win2003/` is a web/ActiveX
bootstrapper. Its `Setup.Exe` wrapper tries to launch `Setup64.Exe`, which is an
**Itanium PE32+** binary and cannot run in the x86 Wine prefix; passing the
autorun argument `default.htm` still relies on legacy ActiveX and fails. The
payload is usable: extract the x86/common CABs (for example with 7-Zip),
reconstruct normal filenames from the MSI file tables, and stage `Include/` and
`Lib/` manually as `C:\PSDK_Feb2003`. The staged tree reports
`VER_PRODUCTBUILD 3790`, `VER_PRODUCTBUILD_QFE 0`. Only i386 import libraries
should be staged — some CABs contain IA64 copies of the same `.lib` names.

### DOSBox-X Win98 image

- <https://archive.org/details/windows-98-in-dosbox-x>
- Files: `W98Soft&Drives.zip` (~410 MiB) and `WinBox 98 SE.zip` (~670 MiB).
- `WinBox 98 SE.zip` contains DOSBox-X, a config, and a 4.29 GB FAT32 Windows 98
  SE image (`windows98.img`), plus a small boot floppy (`WIN98C.IMG`).
- The uploader warns it is **not a viable substitute for virtual machines**.
- Boot config (from `dosbox-x.conf`):
  - `imgmount 0 win98c.img -t floppy -fs none`
  - `imgmount 2 windows98.img -size 512,63,255,522 -t hdd -fs none`
  - `boot c:`
- File transfer into the image is done with WinImage while DOSBox-X is closed.
- Current use: runtime validation target only. A VxD build inside DOSBox-X is
  unproven; the Win98 DDK was instead installed under Wine and used directly
  with `CL.EXE`/`LINK.EXE` to build `VKrnlEx.vxd`.

## 2. Initial Wine setup

```bash
wineboot                       # initialize ~/.wine if needed
mkdir -p /tmp/opencode/kex-toolchain
git clone --depth 1 https://github.com/itsmattkc/MSVC600 \
  /tmp/opencode/kex-toolchain/MSVC600
cp -a /tmp/opencode/kex-toolchain/MSVC600 ~/.wine/drive_c/MSVC600
```

Verify `CL.EXE`:

```bash
WINEDEBUG=-all \
WINEPATH='C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin' \
wine ~/.wine/drive_c/MSVC600/VC98/Bin/CL.EXE
```

Expected banner:

```
Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 12.00.8804 for 80x86
```

If `mspdb60.dll` is missing, add `C:\MSVC600\Common\MSDev98\Bin` to `WINEPATH`.

Install the PSDK ISO by extracting it with 7-Zip and running its setup under
Wine (or interactively with `winecfg`/`wine`), leaving headers/libs at:

```
C:\Program Files\Microsoft Platform SDK\Include
C:\Program Files\Microsoft Platform SDK\Lib
```

Install the Win98 DDK from `98DDK.rar` under Wine; the working layout is:

```
C:\98DDK\bin
C:\98DDK\inc\win98
C:\98DDK\lib\i386\free
C:\98DDK\src
```

Install NSIS 3.11 portable:

```bash
curl -sL -o /tmp/opencode/nsis.zip \
  "https://sourceforge.net/projects/nsis/files/NSIS%203/3.11/nsis-3.11.zip/download"
cd /tmp/opencode && unzip -q -o nsis.zip
WINEDEBUG=-all wine nsis-3.11/Bin/makensis.exe /VERSION   # v3.11
```

## 3. Environment variables used by commands

Inside `wine cmd /c`, the working set is:

```
PATH=C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin;C:\98DDK\bin;%PATH%
INCLUDE=C:\MSVC600\VC98\Include;C:\MSVC600\VC98\MFC\Include;\
        C:\MSVC600\VC98\ATL\Include;<src>\common;C:\98DDK\inc\win98;\
        C:\Program Files\Microsoft Platform SDK\Include
LIB=C:\MSVC600\VC98\Lib;C:\MSVC600\VC98\MFC\Lib;\
    <src>\output-i386\Release;\
    C:\Program Files\Microsoft Platform SDK\Lib
```

where `<src>` is the Windows path to the source-tree copy (e.g.
`Z:\tmp\opencode\kex-build\src`).

Rule of thumb: keep VC98 headers first and append the PSDK afterwards. Putting
a newer PSDK ahead of VC98's `windows.h`/`winnt.h` is known to break VC6 C++
(`C2733`, `basetsd.h`/`__w64` issues). `tools/wine_dsp_build.py` implements this
order automatically.

## 4. Build workflow

### 4.1 Copy the source tree

Builds are done in a disposable copy so generated files never dirty the repo:

```bash
rm -rf /tmp/opencode/kex-build/src
mkdir -p /tmp/opencode/kex-build/src
cd /home/udders/Projects/KernelEx
tar -cf - --exclude=.git . | (cd /tmp/opencode/kex-build/src && tar -xf -)
mkdir -p /tmp/opencode/kex-build/src/output-i386/Release
```

### 4.2 kexcrt

```bash
cd /tmp/opencode/kex-build/src/kexcrt
WINEDEBUG=-all wine cmd /c \
  "set INCLUDE=<src>\common;C:\MSVC600\VC98\Include&& \
   set LIB=<src>\output-i386\Release;C:\MSVC600\VC98\Lib&& \
   set PATH=C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin;%PATH%&& \
   C:\MSVC600\VC98\Bin\NMAKE.EXE /nologo /f makefile.msv"
```

Copy `kexcrt.lib` into `<src>\kexcrt\` and `<src>\output-i386\Release\`.

### 4.3 Header preparser, core, and other DSP projects

`MSDEV.EXE core.dsp /MAKE` exits 53 under Wine here, so use
`tools/wine_dsp_build.py` (a small .dsp parser that emits `cl`/`rc`/`link`
commands). It strips `/YX` because automatic PCH reuse gave stale declarations.

```bash
cd /tmp/opencode/kex-build/src
python3 /home/udders/Projects/KernelEx/tools/wine_dsp_build.py \
  --root . util/prep/prep.dsp core/core.dsp
```

Regenerate apilist headers:

```bash
WINEDEBUG=-all wine util/prep/Release/prep.exe apilibs/kexbasen
WINEDEBUG=-all wine util/prep/Release/prep.exe apilibs/kexbases
```

Then build the remaining DSP projects:

```bash
python3 /home/udders/Projects/KernelEx/tools/wine_dsp_build.py --root . \
  apilibs/kexbasen/kexbasen.dsp apilibs/kexbases/kexbases.dsp \
  kexCOM/kexCOM.dsp sheet/sheet.dsp verify/verify.dsp \
  util/sdbcreate/sdbcreate.dsp kexcontrol/kexcontrol.dsp
```

Current status: `prep.exe`, `core/Release/KernelEx.dll`, and
`common/KernelEx.lib` build. Kexbasen is still blocked on generated apilist
header declarations (`MONITORINFO*`, `IS_INTRESOURCE`, device notification) —
see `docs/wine-build.md` for the incremental compat work.

### 4.4 Auxiliary DLLs and Kstub825

Auxiliary makefiles work through `wine cmd /c ... NMAKE.EXE /f makefile.msv`
inside each `auxiliary/<module>` directory. Kstub825 has its own
`auxiliary/kstub825/makefile.msv`.

### 4.5 VxD (demonstrated working)

With DDK includes/libs and VC6, from a copy of `vxd/`:

```
SET PATH=C:\98DDK\bin;C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin;%PATH%
SET INCLUDE=C:\98DDK\inc\win98;C:\MSVC600\VC98\Include
SET LIB=C:\98DDK\lib\i386\free;C:\MSVC600\VC98\Lib

CL.EXE /nologo /W3 /O1 /D NDEBUG /I C:\98DDK\inc\win98 /c vxdmain.cpp patch.cpp patch_ifsmgr.cpp patch_kernel32.cpp pemanip.cpp util.c
LINK.EXE /nologo /map /machine:I386 /nodefaultlib /out:Release\VKrnlEx.vxd /vxd /ignore:4078 /ignore:4039 vxdmain.obj patch.obj patch_ifsmgr.obj patch_kernel32.obj pemanip.obj util.obj vxdwraps.clb libc.lib
```

Result: `Release/VKrnlEx.vxd`, an LE VxD binary. `LNK4212` section warnings are
expected and require runtime validation.

### 4.6 Installer

Once DLLs are in the expected output paths:

```bash
WINEDEBUG=-all wine /tmp/opencode/nsis-3.11/Bin/makensis.exe KernelEx.nsi
```

NSIS 3.11 runs under Wine; the generated installer targets Windows, not Linux.

## 5. Known issues

- `CL.EXE` reports 12.00.8804 while backend `C2.DLL` reports 12.00.9782; this is
  normal for the pinned VC6 SP6 tree. Byte-identical output to the 2011 binaries
  is still not guaranteed because PSDK/library versions and build flags differ.
- `/Zm800` can hit Wine `VirtualAlloc` conflicts (`C1060`); Ryzom's VC6/Wine
  notes use an IAT `VirtualAlloc` hook + `WINEPRELOADRESERVE`. Current KernelEx
  sources do not use `/Zm800`.
- April 2005 PSDK is newer than the last VC6-supported SDK (February 2003).
- `MSDEV.EXE /MAKE` failed locally; the Python harness is the supported route.
- DOSBox-X Win98 is for validation, not a supported DDK/VM replacement.
- Repo files mostly use CRLF; when checking staged whitespace use
  `git -c core.whitespace=cr-at-eol diff --cached --check`.

## 6. Sources

- VC6 portable toolchain: <https://github.com/itsmattkc/MSVC600>
- SP6 toolchain source: <https://github.com/nolffan/toolchains> (its `fetch.sh`
  builds `msvc-6.00-9782` from itsmattkc/MSVC600 pinned commit
  `001c4bafdcf2ef4b474d693acccd35a91e848f40`).
- PSDK (installed, April 2005 R2 SP1): Archive.org item linked in section 1.
- February 2003 PSDK alternative: Archive.org item `msdn-full`,
  `Platform SDK and DDKs/en_platformsdk_win2003.exe`.
- Win98 DDK: <https://tenox.pdp-11.net/os/win9x/98DDK.rar>
- DOSBox-X Win98 image: <https://archive.org/details/windows-98-in-dosbox-x>
- NSIS 3.11: <https://sourceforge.net/projects/nsis/files/NSIS%203/3.11/>
- VC6/Wine notes: <https://wiki.ryzom.dev/drafts/vc6_wine_environment>
- Wine VC6 issues: WineHQ forum topic 32530 (`mspdb60.dll`).
