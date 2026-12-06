KernelEx reconstruction snapshot (UNTESTED / NOT AN OFFICIAL RELEASE)
====================================================================

This package is a development snapshot assembled from the KernelEx
reconstruction tree. It is NOT validated on Windows 98/ME. Use only in a
disposable VM.

Requirements (not included)
---------------------------
- Official KernelEx 4.5.2 installed first.
- The upstream Kex22 26pre2 readme requires the 4.5.2016.18 full update to be
  installed before its overlay files; we have not validated that requirement
  independently.
- Unicows 1.1.3790.0 should be installed in Windows\System.
- Backup C:\WINDOWS\KERNELEX before copying these files.

This baseline requirement is inherited verbatim from the recovered Kex22
26pre2 readme, which shipped these files as an overlay rather than a standalone
install. It has not been independently validated here. The 26pre2 readme also
used KexMpr-.reg / KexMpr+.reg to disable and re-enable KernelEx during the
update; those registry files are not included in this snapshot.

Installation (overlay style)
----------------------------
1. (Upstream overlay path) Install KernelEx 4.5.2 and the 4.5.2016.18 full update.
2. Reboot.
3. Copy the contents of bin\ into C:\WINDOWS\KERNELEX.
4. Reboot again.

File provenance
---------------
Source-built in this reconstruction (VC6 SP6 under Wine, February 2003 PSDK):
- KernelEx.dll, VKrnlEx.vxd (VxD built with the Win98 DDK via vxd.dsp).
- kexbasen.dll, kexbases.dll, KexCOM.dll, sheet.dll, Verify.exe,
  kexcontrol.exe, Kstub825.dll.
- Auxiliary DLLs: MSIMG32.DLL, PDH.DLL, PSAPI.DLL, USERENV.DLL,
  UXTHEME.DLL, WTSAPI32.DLL (built with tools/build_aux.py).
- Optional API-hook builds are in optional/ (see below).
- Developer tools (not installed): tools\prep.exe, tools\sdbcreate.exe.
  Both build here; running sdbcreate.exe to regenerate KernelEx.sdb requires
  Windows NT 6.0+ because it uses the AppHelp Sdb API.

Recovered or non-generated data (no recovered binaries are shipped):
- CORE.INI - from the current source tree, with the speculative Kstub825 entry.
- Kstub825.ini - from Kex22_26pre2.7z.
- sdbdb/KernelEx.sdb - regenerated with tools/regen_sdb.py and a user-provided
  32-bit Windows 10 apphelp.dll (10.0.14393.0). The .i.reg/.u.reg outputs are
  byte-identical to the originals; the .sdb differs in four bytes (including
  the SDB header version, 3 instead of the original 2) because of that DLL.

Optional API hook build
-----------------------
The default KernelEx.dll in bin/ is the normal Release build and does not
include the API-hook infrastructure. An optional build is provided in
optional/:

- KernelEx-APIHOOK.dll - core built with _ENABLE_APIHOOK
  (core.dsp config "Core - Win32 Release APIHOOK").
- kexApiHook.dll - the API logging hook DLL, built from ApiHook/ApiLog/ApiLog.dsp.
  Copy/rename it into C:\WINDOWS\KERNELEX (or set HKLM\Software\KernelEx\ApiHookPath).
- DebugWindow.exe - window-mode log receiver built from ApiHook/DebugWindow.

To use it: replace KernelEx.dll with KernelEx-APIHOOK.dll and place
kexApiHook.dll in the KernelEx directory. Set KEXAPILOG_OUTPUT to file, window
or debug to select the log output. This is experimental and untested at runtime.

Known limitations
-----------------
- Several source files missing from the recovered Kex22 partial drops were
  reconstructed from generated apilists, released map files and archived MSFN
  posts; these are not byte-identical to the original Kex22 binaries.
- kexcore_extra.c supplies fallback definitions for Core APIs missing from the
  4.5.2-era core source. These must be replaced by real Core implementations
  before the snapshot is treated as a faithful Kex22 rebuild.
- KernelEx.sdb was regenerated with a user-provided Windows 10 apphelp.dll.
  Its four-byte difference from the original is unvalidated at runtime;
  an older Windows 7 SP1 apphelp.dll could be used to compare byte-for-byte.
- auxiliary/auxiliary.dsp is an External Target (a Visual Studio container with
  no compile/link rules), so it is skipped by the DSP harness; the individual
  DLLs were built from their makefile.msv files via tools/build_aux.py.
- The speculative resolver logging and Kstub825 CORE.INI change are unvalidated.
- No runtime testing in Windows 98/ME was performed.

Documentation in docs/ describes the build environment, binary analysis,
Ghidra version tracking, Kstub825 reconstruction, speculative ports, and
provenance.

See SHA256SUMS for artifact hashes.
