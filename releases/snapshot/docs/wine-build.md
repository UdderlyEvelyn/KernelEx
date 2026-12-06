See `docs/linux-build-environment.md` for the full Linux/Wine/DOSBox-X setup guide.
# KernelEx build under Wine — feasibility notes

Local environment checked 2026-12-06:
- Wine 11.23 (`/usr/bin/wine`, `/usr/bin/winecfg`), existing `~/.wine` prefix.
- Portable VC6 toolchain: `https://github.com/itsmattkc/MSVC600` cloned to
  `/tmp/opencode/kex-toolchain/MSVC600` (223 MiB).
- No PSDK 2003, Win98/Win2000 DDK, or NSIS installed in the prefix yet.

## Verified locally

With:

```
WINEDEBUG=-all
WINEPATH='Z:\tmp\opencode\kex-toolchain\MSVC600\VC98\Bin;Z:\tmp\opencode\kex-toolchain\MSVC600\Common\MSDev98\Bin'
INCLUDE='Z:\tmp\opencode\kex-build\common;Z:\tmp\opencode\kex-toolchain\MSVC600\VC98\Include'
LIB='Z:\tmp\opencode\kex-build\output-i386\Release;Z:\tmp\opencode\kex-toolchain\MSVC600\VC98\Lib'
```

and `PATH` set to the VC98/Common bin dirs inside `wine cmd /c`:

- `CL.EXE` runs: `Microsoft (R) 32-bit C/C++ Optimizing Compiler Version 12.00.8804`.
  `MSPDB60.DLL` must be in `WINEPATH` (`Common/MSDev98/Bin`).
- A `hello.c` compiled with `CL.EXE /c`, linked with `LINK.EXE`, and the PE32
  exe ran under Wine.
- `kexcrt/makefile.msv` built `kexcrt.lib` successfully under Wine via
  `NMAKE.EXE` (after adding `common/` to `INCLUDE` for `stdint.h`).
- `auxiliary/msimg32` and `auxiliary/pdh` built successfully.
- `auxiliary/psapi` compiled its objects (including the ported `newapis.c`),
  but linking stopped at missing `KernelEx.lib` (core not built yet).
- `MSDEV.EXE core.dsp /MAKE "Core - Win32 Release"` exited 53 with no build
  output — the VC6 IDE build driver is not reliable headless under Wine here.

## Limitations / caveats

1. **Compiler revision.** The portable tree at itsmattkc/MSVC600 pinned commit
   `001c4bafdcf2ef4b474d693acccd35a91e848f40` is the VC6 SP6 toolchain:
   `CL.EXE` 12.00.8804 with backend `C2.DLL` 12.00.9782. This is the same tree
   assembled as `msvc-6.00-9782` by `github.com/nolffan/toolchains`. Tested
   under Wine: hello-world compile/link/run and KernelEx `kexcrt.lib` /
   `KernelEx.dll` builds succeed. Byte-identical output is still not guaranteed
   due to SDK/library and flag differences.
2. **Large `/Zm` heaps.** VC6 with `/Zm800` can hit Wine `VirtualAlloc`
   address-space conflicts (`C1060`). Ryzom's VC6/Wine notes use an IAT
   `VirtualAlloc` hook plus `WINEPRELOADRESERVE`; KernelEx sources do not
   currently use `/Zm800`, but this may appear in larger TUs.
3. **Platform SDK 2003 headers are required for some modules** (e.g.
   `UINT16`, `wtsapi32.h` in `winsta`). Do not blindly put a newer PSDK ahead
   of VC98's `windows.h`/`winnt.h` for VC6 C++ — known `basetsd.h`/`winbase.h`
   incompatibilities exist. Prefer VC98 first, then add PSDK only for missing
   headers, or provide compat shims.
4. **`.dsp` workspace builds need a harness.** `MSDEV.EXE /MAKE` is untried
   upstream and failed locally. Options: parse `.dsp` files into `cl`/`link`
   commands, export `.mak` from Visual Studio on a Windows VM, or run MSDEV
   with a real X display/Xvfb and debug why it exits 53.
5. **VxD is the hard part.** The `VKrnlEx.vxd` project needs the Windows 98
   DDK (or Win2000 DDK) checked build environment, historically installed as
   a real Win98 command.com environment. Wine is not a supported host for
   that toolchain; an actual Win98/Win2K VM (86Box/PCem/QEMU) is the reliable
   route.
6. **NSIS works under Wine** for building the installer once the DLLs exist;
   generated installers still target Windows.

## Conclusion

Yes for the ring-3 C/C++ parts: `cl.exe`, `link.exe`, `lib.exe`, `rc.exe`, and
`nmake.exe` from the itsmattkc portable VC6 tree work under Wine, and real
KernelEx libraries (`kexcrt.lib`, `msimg32.dll`, `pdh.dll`) build.

A *complete* KernelEx build under Wine is not yet proven: it needs a VC6
header/SDK strategy, a `.dsp` build harness (or working `MSDEV.EXE /MAKE`),
and a solution for the Win98 DDK/VxD project. The practical hybrid is:
build ring-3 modules under Wine, build `VKrnlEx.vxd` in a Win98/Win2K DDK VM,
and assemble the installer with NSIS (native Linux makensis or Wine).

## Win98 DDK under Wine (2026-12-06 follow-up)

The Archive.org item `windows-98-in-dosbox-x` was inspected:
- `W98Soft&Drives.zip` (410 MiB) contains only runtime software (DirectX, IE6, JRE, graphics drivers, unofficial SP), no VC/DDK.
- `WinBox 98 SE.zip` (670 MiB) contains DOSBox-X + a 4.29 GB FAT32 Win98 SE image, no VC/DDK. The uploader explicitly says it is not a viable VM substitute.
- The image boots via `imgmount 0 win98c.img -t floppy -fs none`, `imgmount 2 windows98.img -size 512,63,255,522 -t hdd -fs none`, `boot c:`.

Instead of booting that image, the Win98 DDK installer was run under Wine:
- Downloaded `98DDK.rar` from `https://tenox.pdp-11.net/os/win9x/98DDK.rar`, extracted `98DDK.EXE`, ran `setup.exe` under Wine → `C:\98DDK` (full DDK tree: bin, inc/win98, lib/i386/free, src, doc).
- Staged portable VC6 to `C:\MSVC600` in the Wine prefix.
- `setenv.bat` still reports "Installation of MSVC not detected" because VC6 is not registered in the Wine registry, so the environment was set manually.

### VxD build (successful)

From a copy of `vxd/`, with:

```
PATH=C:\98DDK\bin;C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin;%PATH%
INCLUDE=C:\98DDK\inc\win98;C:\MSVC600\VC98\Include
LIB=C:\98DDK\lib\i386\free;C:\MSVC600\VC98\Lib
```

then:

```
CL.EXE /nologo /W3 /O1 /D NDEBUG /I C:\98DDK\inc\win98 /c vxdmain.cpp patch.cpp patch_ifsmgr.cpp patch_kernel32.cpp pemanip.cpp util.c
LINK.EXE /nologo /map /machine:I386 /nodefaultlib /out:Release\VKrnlEx.vxd /vxd /ignore:4078 /ignore:4039 vxdmain.obj patch.obj patch_ifsmgr.obj patch_kernel32.obj pemanip.obj util.obj vxdwraps.clb libc.lib
```

Result: `Release/VKrnlEx.vxd` (13 KB, `MS-DOS executable, LE for MS Windows 4.00 (VxD static)`).
Warnings: `LNK4212` says `.bss`, `.rdata`, `.data` have unknown VxD section types; image may not load. This is normal for the old linker/DDK combination here and needs runtime validation on Win98/ME.

Source fix applied: `vxd/patch.cpp` used `INT8`, which the Win98 DDK headers do not define; replaced with `signed char` (2 occurrences). Semantically identical.

## Updated conclusion

All three toolchain pieces are now demonstrated under Wine:
- ring-3 modules (`kexcrt.lib`, `msimg32.dll`, `pdh.dll`) via VC6/NMAKE;
- auxiliary psapi objects via VC6;
- VxD via VC6 + Win98 DDK headers/libs (`VKrnlEx.vxd` built).

Remaining for a complete build: core/apilibs (`.dsp` harness needed), PSDK 2003 headers for some modules, NSIS installer, and runtime validation in Win98/ME.

## DSP build harness (2026-12-06)

Added `tools/wine_dsp_build.py` — a small, auditable .dsp parser that emits and runs
VC6 `cl.exe`/`rc.exe`/`link.exe` commands under Wine. It handles:
- Release configuration selection by suffix (`Win32 Release`);
- source/header/def/resource lists, exclude flags, compiler/linker/resource flags;
- the core project's custom `k32ord.lib` build step;
- include/lib paths for VC98, MFC/ATL, Wine prefix, and optional `C:\PSDK2003`.

Source portability fixes made to allow release builds with VC98/Win98 DDK headers:
- `common/msvc_quirks.h`: add `UINT16` and `WAITORTIMERCALLBACK` compat typedefs.
- `common/kexcoresdk.h`: define no-op debug macros for `KEXCORE_EXPORTS` release.
- `core/debugproto.cpp`: guard debug-dump functions with `_DEBUG`.
- `core/kexcoresdk.cpp`: implement declared-but-missing `kexGetKernelExDirectory()`.

Build results with this harness:
- OK: `prep.exe`, `core/Release/KernelEx.dll`, `common/KernelEx.lib`.
- Kexbasen/kexbases still blocked on PSDK 2003 types (`WT_*`, `InterlockedCompareExchange` overloads, etc.).
- sheet blocked on `TTS_BALLOON`; verify blocked on `PNMLINK`/`LITEM`/`ICC_LINK_CLASS`; kexCOM on IShellLink abstract methods.
- PSDK 2003 installer (`en_platformsdk_win2003.exe`) was downloaded from Archive.org and launched under Wine, but the GUI installer did not complete headlessly; manual CAB/MSI extraction or interactive install remains.
- NSIS 3.11 portable (`makensis.exe`) works under Wine (`/VERSION` -> v3.11), but installer compilation not yet attempted.

Recommended order once PSDK headers are staged:
1. run `prep.exe` on `apilibs/kexbasen` and `apilibs/kexbases` (regenerates apilist .c/.h);
2. build kexbasen/kexbases/kexCOM/sheet/verify/kexcontrol with the harness;
3. build auxiliary DLLs and Kstub825 via their makefiles;
4. build VxD (already demonstrated);
5. compile `KernelEx.nsi` with Wine NSIS.

## PSDK 2003 staging (manual)

The PSDK 2003 installer hangs under Wine, but its CAB payloads were extracted manually:
- `en_platformsdk_win2003.exe` extracted with 7-Zip.
- All `setup/*.cab` files unpacked; MSI-embedded headers/libs were renamed from
  `<Name>_<ext>.<GUID>` to `<Name>.<ext>` into a staging tree.
- Staged `Include/` and `Lib/` to `C:\PSDK2003` in the Wine prefix.
- `msiexec /a|/i` of individual component MSIs failed with exit 67; manual CAB extraction is the working route.

Additional VC6/PSDK compat definitions were added to `common/msvc_quirks.h`
(`ULONG_PTR`, `MONITOR` handles, `WT_*`, calendar API declarations) and
`apilibs/kexbasen/kernel32/ThreadPool.c` (`Interlocked*` compat macros).

Build status after PSDK staging:
- OK: `prep.exe`, `core/Release/KernelEx.dll`, `common/KernelEx.lib`.
- Kexbasen still needs more `MONITORINFO`/`MONITORINFOEX` struct definitions and device-notification declarations from PSDK; automatic renaming of PSDK headers leaves some header collisions with VC98, so PSDK is kept after VC98 in the include path and compat definitions are added incrementally.
- Kexbases, kexCOM, sheet, verify, sdbcreate, kexcontrol not yet re-verified after this stage.

Next: either install PSDK 2003 interactively into the Wine prefix (best fidelity), or continue adding minimal compat declarations for the remaining Win32 structures.

## After interactive PSDK 2003 install (2026-12-06)

PSDK 2003 was installed interactively into Wine at
`C:\Program Files\Microsoft Platform SDK`; the harness now auto-detects that path
(falling back to the manually staged `C:\PSDK2003`).

Further source compatibility was added while working through kexbasen:
- `FWDPROC` moved to `common/kexcoresdk.h` (function typedef, guarded) and
  `common/common.h` now reuses it;
- `common/kstructs.h` includes `<windows.h>`;
- `common/kexcoresdk.h` includes `<windows.h>`;
- `common/msvc_quirks.h` adds early handle typedefs used by generated apilist headers.

Kexbasen still stops in `uniuser32.c` on monitor/device-notification declarations;
the generated `_user32_apilist.h` flow needs either a forced `<windows.h>` include
or PSDK header order adjustments. Core/tooling builds remain OK.

Committing this state; remaining work is to finish the apilist generated-header
include ordering, then build the remaining DSP projects and NSIS installer.

## February 2003 PSDK and full apilib build (2026-12-06)

The April 2005 SDK was replaced by a manual `C:\PSDK_Feb2003` staging built from
the CAB payloads of the user-provided `en_platformsdk_win2003.exe`. The harness
now puts that SDK first, forces `WIN32_LEAN_AND_MEAN` through
`common/msvc_quirks.h`, uses VC98 resource headers for RC.EXE, writes linker
response files to avoid `cmd.exe`'s line-length limit, and handles static-library
DSP targets with LIB.EXE.

Current `tools/wine_dsp_build.py` results from a clean tree:

- OK: `kexcrt.lib`, `prep.exe`, `core/Release/KernelEx.dll`,
  `apilibs/kexbasen/kexbasen.dll`, `apilibs/kexbases/kexbases.dll`,
  `kexCOM.dll`, `kexcontrol.exe`, `sheet.dll`, `verify.exe`.
- OK (optional): `core/core.dsp` config `Core - Win32 Release APIHOOK` builds
  `core/Release_APIHOOK/KernelEx.dll` with `_ENABLE_APIHOOK`; the default
  `Win32 Release` build does not include it. `ApiHook/ApiLog/ApiLog.dsp` and
  `ApiHook/DebugWindow/DebugWindow.dsp` also build from source. The hook DLL
  must be named `kexApiHook.dll` (or registered via `ApiHookPath`); core does
  not load the files named `ApiHook.dll`/`ApiLog.exe` directly.
- OK: `util/sdbcreate/sdbcreate.exe`. The SDK/DDK does not ship an Sdb API
  import library, but the project already supplies `sdbapi.h` and `sdbapi.def`;
  `sdbapi_stdcall.def` adds the decorated stdcall names needed by VC6's
  `LIB.EXE`, and the harness generates `sdbapi.lib` before linking.
- OK (`tools/build_aux.py`, via each directory's `makefile.msv`): `msimg32.dll`,
  `pdh.dll`, `psapi.dll`, `userenv.dll`, `uxtheme.dll`, `winsta.dll`,
  `wtsapi32.dll`, `Kstub825.dll`.
- SKIP: `auxiliary/auxiliary.dsp` is an **External Target**. It is only a
  Visual Studio container whose custom build command is
  `nmake /f makefile.msv ide`; there are no compile/link rules for the harness
  to parse. It is not a missing-source problem — build the per-DLL makefiles
  with `tools/build_aux.py` instead.
- OK: `vxd/vxd.dsp` now builds `vxd/Release/VKrnlEx.vxd` via the harness
  after adding `<stdlib.h>` to `vxd/patch.cpp`, using static CRT (`/MT`) and
  adding the Win98 DDK lib directory to `LIB`.

`sdbcreate.exe` is a developer utility, not part of the runtime snapshot: it
reads `util/sdbcreate/sdbdb/kexsdb.ini` plus the `.mst` transforms and emits
`KernelEx.sdb`. Its own readme says it requires Windows NT 6.0 or newer. It
was successfully run under Wine with a user-provided 32-bit Windows 10
apphelp.dll (10.0.14393.0) via `tools/regen_sdb.py`, using
`WINEDLLOVERRIDES=apphelp=n` so the native DLL replaces Wine's built-in stub.
The import library must be generated with `llvm-dlltool --kill-at`: VC6's
`LIB.EXE` emits decorated import names that apphelp.dll does not export.

The regenerated `kexsdb.i.reg`/`kexsdb.u.reg` are byte-identical to the
originals. `KernelEx.sdb` differs in four header bytes (format version 3 vs
the original 2, plus two bytes at offset 662); this is attributed to the newer
apphelp version and is unvalidated at runtime.

Sources missing from the recovered Kex22 partial drops were reconstructed from
the generated apilists, the released KEXBASEN/KEXBASES map files, and jumper's
archived MSFN posts: `kexbasen/delayload.c`, the KEX22 `UNIMPL_FUNC` macro
families in `common/common.h`, `User32/globals.c`, `User32/unicode_stubs.c`,
ntdll DDK type shims in `common/ntddk_mini.h`, core-API fallbacks in
`common/kexcore_extra.c`, and the NetAPI32 stubs/header recovered from
`Kexbase.24c.7z`. These are source-built but not byte-identical to the original
Kex22 binaries; see `docs/provenance-manifest.csv`.

The generated apilist headers in the working tree were regenerated with the
newly built `prep.exe` so the committed sources are self-consistent.
