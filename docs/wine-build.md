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

1. **Compiler revision.** The portable tree has CL 12.00.8804 (SP5-era
   front end / linker 6.00.8447), not exactly the SP6 toolchain requested by
   `COMPILE.TXT`. Byte-identical output to the 2011 binaries is not guaranteed.
   The `msvc-6.00-9782` tree from `github.com/nolffan/toolchains` is the SP6
   command-line toolchain if exact codegen matters.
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
