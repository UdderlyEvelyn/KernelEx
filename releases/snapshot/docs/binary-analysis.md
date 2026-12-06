# Binary Artifact Analysis (Jumper Packages)

This note records evidence gathered from the recovered jumper binary packages and the source-level changes derived from them.

## Scope

Analyzed artifacts:
- `updates/jumper/4.5.2019.24/` (KernelEx.dll, kexbasen.dll, kexbases.dll, KEXCOM.DLL, sheet.dll, ApiHook.dll, VKrnlEx.vxd, Verify.exe, ApiLog.exe)
- `updates/jumper/2020-05-15/` (KernelEx.dll, kexbasen.dll, kexbases.dll, KexCOM.dll, sheet.dll, VKrnlEx.vxd, Verify.exe, psapi.dll, uxtheme.dll)

Tools used: `objdump -p`, `strings -n 6`, `sha256sum` (via Python hashlib), manual diff of package-provided source snippets, and archived MSFN changelog text.

## Hash Comparison (2019 vs 2020)

Overlapping files are byte-identical (SHA-256 same):

| File | 2019 vs 2020 |
|---|---|
| `kexbases.dll` | identical |
| `kexbasen.dll` | identical |
| `KernelEx.dll` | identical |
| `KEXCOM.DLL` / `KexCOM.dll` | identical |
| `sheet.dll` | identical |
| `VKrnlEx.vxd` | identical |
| `Verify.exe` | identical |

Implication: the 2020 package is not a new binary rebuild of those components; its actionable delta is primarily `CORE.ini` (20i), package metadata (`CORE UPDATES.txt`), and inclusion of auxiliary `psapi.dll` / `uxtheme.dll`.

## Export / String Evidence

### `KernelEx.dll` (jumper 2019 binary)
- 41 exports (objdump), including: `kexGetKEXVersion`, `kexGetVersion`, `kexAllocHandle`, `kexAllocObject`, `kexCreateRemoteThread`, `kexGetProcAddress`, `IsBadReadPtr`, `IsBadWritePtr`, `IsBadCodePtr`, `kexOpenThread`, `kexEnumProcesses`, `kexEnumThreads`, etc.
- Strings confirm same core subsystem as metaxor source: `KernelEx Core`, `Software\\KernelEx\\*`, `VKernelEx_ioctl`, `kernelex_dir`, `KEXVersion`, `KUPVersion`.

### `kexbasen.dll` / `kexbases.dll`
- Export `kexGetKEXVersion` / `kexGetVersion` / bad-pointer APIs / `_CommonUnimpStub@0` (kexbases export table contains 2 named exports; kexbasen 12 per objdump).
- kexbases strings include debug channel names for `DbgPrint/DbgPrintEx/vDbgPrintEx/vDbgPrintExWithPrefix/DbgBreakPoint/DbgPrompt`, consistent with ntdll debug API additions in jumper apilist/stubs.

## Source Snippet Diff Evidence (2019 package)

The 2019 package included partial source files that directly match metaxor source layout. Diffs show substantial jumper additions:

- `apilibs/kexbases/Kernel32/_kernel32_apilist.c`: adds SRW locks, ActCtx family, vectored exception handlers, CreateEventExA/W, volume/WOW64/processor APIs, thread/job extensions, and references to ntdll apilist.
- `apilibs/kexbases/Kernel32/_kernel32_stubs.c`: replaces simple UNIMPL stubs with error-returning variants and adds many new stubs (ActCtx, SList, threadpool-vista stubs, logical processor/NUMA/volume path APIs, etc.).
- `apilibs/kexbases/ntdll/_ntdll_apilist.c` + `_ntdll_stubs.c`: expanded NT/RTL API surface (DbgPrintEx family, Rtl* stubs, etc.).
- `apilibs/kexbasen/netapi32/_netapi32_apilist.c` + `_netapi32_stubs.c`: expanded NetAPI stubs (Ds*/NetGetAadJoinInformation/NetFreeAadJoinInformation, etc.).
- `apilibs/kexbases/comctl32/_comctl32_apilist.c/h`: updated API list/header.
- `apilibs/kexbases/ntdll/rtl.c` and new `RtlString.c`: RTL implementation updates/additions.
- `common/kexversion.h`: jumper version metadata (`KernelEx 2016`, 4.5.2016.24, MSFN URL).

These source snippets were copied into the corresponding metaxor source locations (with provenance recorded in `docs/provenance.md`).

## Changelog-Derived Source Patches Applied

From MSFN "KernelEx 4.5 Core Updates" (topic 173233) archived changelog text (release 4.5.2015.8, 2015-03-05/06):

| Change | Evidence | Applied to |
|---|---|---|
| Increase `ALLOC_CAPACITY` from 10 to 16 | Changelog: "Increased ALLOC_CAPACITY in apiconfmgr.cpp and apilib.cpp from 10 to 16" (2015-03-06) | `core/apiconfmgr.cpp`, `core/apilib.cpp` |
| Add `ERROR_NI`/`HRESULT_NI`/`STATUS_NI` (+ `ERROR_NS` seen in jumper stubs) | Changelog (2015-03-05) + jumper stub source constants | `common/common.h` |

Changelog-extracted but not fully applied (needs careful porting/build validation):
- `seUNIMPL_FUNC`/`rseUNIMPL_FUNC`/`s_UNIMPL_FUNC` macro family in `common/common.h` (macro bodies not present in recovered snippets).
- Return-code fixes across shell32/gdi32/user32/winspool/ntdll/oleaut32 stubs.
- CreateProcessW_fix chaining / NTDLL forwards / delay-load improvements (4.5.2015.9 tentative).
- `Kernel32:VirtualProtect` GCC write-access fix (4.5.1 note) - verify against metaxor baseline before applying.
- kexcrt 64-bit return truncation fix / DLL delay loading standardization (4.5.2/4.5.1 notes) - metaxor baseline already diverges; needs targeted comparison.

## Binary-Only Gaps (remaining)

The following were preserved but not reconstructed as source changes in this pass:

- `KernelEx.dll` core behavior differences beyond version metadata/exports (needs disassembly/decompilation against metaxor `core/`).
- `KEXCOM.dll`, `sheet.dll`, `ApiHook.dll` internal fixes.
- `VKrnlEx.vxd` (source exists in `vxd/`, but binary-vs-source delta not yet mapped).
- `psapi.dll`, `uxtheme.dll` auxiliary DLL updates (source in `auxiliary/psapi`, `auxiliary/uxtheme`; not binary-diff ported).
- 2019 package source snippets not mapped to metaxor layout: `_other_apilist.c/h`, `_other_stubs.c`, parts of `Debug.c` integration points.

## Recommended Next Binary-Derivation Steps

1. Disassemble `kexGetKEXVersion`/module init paths in `KernelEx.dll` and compare with `core/main.cpp` / version resources to identify versioning/init changes.
2. Disassemble `VKrnlEx.vxd` exports/services and diff against `vxd/` sources (focus on control/ioctl paths referenced by core strings).
3. For `kexbases.dll`/`kexbasen.dll`, use IDA/Ghidra/rizin on a Windows analysis host to map functions corresponding to newly-added apilist entries; port missing implementations into metaxor module files.
4. Compare 2019/2020 auxiliary `psapi.dll`/`uxtheme.dll` exports to `auxiliary/` source to identify missing APIs.

## Kex22 26pre2 (target binary delta)

Source: `updates/jumper/kex22-thread-attachments/page/54/Kex22_26pre2.7z` (readme: "KernelEx 2022 v4.22.26 Preview #2").

### Readme-stated changes
- Requires KernelEx 4.5.2 plus 4.5.2016.18 full update already installed.
- Preview #2: removed one extra warning dialog.
- Preview #2: calls ExitProcess instead of ExitThread to prevent app hang.
- KernelEx.dll Core resolver can skip all missing API's. Dummy Kexstubs definitions no longer required.
- New version format with Sheet.dll updated to correctly display old and new formats.
- Kstub825 now supports ordinal stub definitions (see Kstub825.ini).

### Binary diff (KernelEx.dll 4.5.2019.24 -> 26pre2)

Exports added (+5): `kexDbgDumpAppSettings`, `kexDbgDumpConfigurations`, `kexDbgDumpImtes`, `kexInit`, `kexUninit` (46 total vs 41).

New strings (evidence): `%s has called missing function %s : %s`, `%s is linked to missing export %s : %s`, `%s: unresolved export %s:%d`, `%s: unresolved export %s:%s hint:%d`, `%s: invalid pattern`, `%s: pattern not found`, `%s: pattern not unique, found occurrences: %d`.

Disassembly anchors (26pre2 imagebase 0xbfa00000, objdump pei-i386):
- `kexInit` @ RVA 0x6062: refcounted init (global at ds:0xbfa38250), loads apilibs/config/merges; returns incremented count.
- `kexUninit` @ RVA 0x610b: refcounted uninit; cleanup when count reaches 0.
- `kexGetKEXVersion` @ RVA 0x58b6: returns constant `0x04161A02`.
- Missing-function handler references string VA 0xbfa0e178 (`%s has called missing function %s : %s`) at code around fileoff 0x74c1; formats message then calls ExitProcess(0x78) (confirms "ExitProcess instead of ExitThread" and missing-API reporting stub behavior).

### Reintegration status
- Source already contains `kexInit`/`kexUninit`/`kexDbgDump*` symbols (core/main.cpp, core/debugproto.h) but implementation shape differs from 26pre2 binary.
- `core/resolver.cpp` currently logs unresolved exports only (`DBGPRINTF` for ordinal/name unresolved export) and returns NULL for static misses; it does not contain the 26pre2 missing-function-called stub/ExitProcess(0x78) path. This is the primary resolver reintegration target.
- Kstub825 ordinal-stub support and sheet version-format changes are not yet ported (binaries preserved in attachments).

### Reintegration applied (continued)

- `core/resolver.cpp`: missing static unresolved exports (ordinal + name) now return callable `KernelExMissingApiStub`; stub calls `ExitProcess(0x78)`; guarded by `KEX_MISSING_API_STUB_ENABLED` (default on) / `KEX_DISABLE_MISSING_API_STUB`. Commit after provenance anchor.

### sheet.dll version-format (26pre2)

26pre2 `sheet.dll` changed version-format display ("new version format with Sheet.dll updated to correctly display old and new formats"). Our `sheet/sheet.cpp` formats `kexGetKEXVersion()` as `v%d.%d.%d` (major.minor.build16); 26pre2 `kexGetKEXVersion` returns `0x04161A02`. 26pre2 `sheet.dll` binary preserved; `sheet/sheet.cpp` source exists in tree; formatting not yet fully re-derived/ported. (Our `kexGetKEXVersion`/`kexversion.h` still return 4.5.x-style codes.)

### Kstub825 ordinal-stub support (26pre2) - no kstubs source

`Kex22_26pre2.7z` ships `Kstub825.dll` + `Kstub825.ini`. Per readme/Kstub825.ini: "Kstub825 now supports ordinal stub definitions" (e.g. `0123=f1e ;(ordinal 123)`; ordinals need leading zeroes; same-length per section); limits: 30KB / 1200 API definitions, 100 DLL sections; Kstub824 added renamed-dll support. No public kstubs source; binary preserved. Not reintegrated. (sheet.dll / VKrnlEx.vxd / KexCOM.dll source IS in tree.)

## Ghidra headless function-level diff (sheet.dll)

Tooling: Ghidra 12.2 headless `analyzeHeadless` + custom Java `ExportDecomp` script; normalized function bodies (addresses/FUN_/DAT_ names masked) compared with Python difflib.

Compared:
- `updates/jumper/4.5.2019.24/sheet.dll` (85 functions)
- `updates/jumper/kex22-thread-attachments/page/54/Kex22_26pre2.7z` -> `sheet.dll` (84 functions)
- 78 functions were exact normalized matches; 7 changed/new.

Changed functions:
- `FUN_100012ad` (~0.87 similarity): config enumeration limit 999 -> 0x10000; removed dot-prefixed config-name special case; refactored noshow handling. Our `sheet/KexLinkage.cpp` already has the 65536 limit and no dot-name hack (from earlier source overlays), so no source change needed.
- `FUN_100027bb` (~0.93): UI control/resource changes; new listbox `0x3f3`, four extra `CB_ADDSTRING`/`SendMessageA(0x143)` entries, version control moved `0x3f4 -> 0x3f5`, one extra tooltip string (LoadString ID offset 8 -> 9, loop 1..7 -> 1..8). Source generation differs from this 4.5.x binary (different IDC_* map), so UI resource layout not ported.
- Other unmatched functions (~0.995) differ only in shifted resource addresses / string IDs.

Resource strings from 26pre2 `sheet.dll`:
- `FileVersion 4.22.26.1`, `ProductVersion 4.22.26`, `ProductName "Kex22: KernelEx 2022"`, `URL msfn.org/board/topic/173233-kex22`, `Comments "Kex22: "`.
- Both 2019.24 and 26pre2 contain format string `KernelEx Core v%u.%u.%u` (3-part display).

Ported from these findings:
- `common/version.h`: KEXVERSION `4,22,26,2`, KEXVERSION_STR `4.22.26.2`, KEXVERSION_CODE `0x04161A02` (from 26pre2 `kexGetKEXVersion` disassembly).
- `sheet/sheet.cpp`: display `major.minor.patch` from `0xMMmmPPpp` version code (was `ver & 0xffff`, giving 6658 for 26pre2).
- `sheet/sheet.rc`: version metadata aligned to Kex22 26pre2 (KEXVERSION macros, product/company/private build/URL). `common/kexversion.h` remains the historical jumper 2019 reference and is not used by the build.

## Auxiliary DLL updates (2020-05-15) ported from Ghidra decompilation

Compared `updates/jumper/4.5.2019.24` stock aux DLLs from the TMT package
(`PSAPI.DLL`, `UXTHEME.DLL`, 2011 timestamps) with `updates/jumper/2020-05-15/psapi.dll`
and `uxtheme.dll` using headless Ghidra `ExportDecomp` + normalized function matching.

### psapi.dll
- 2020 exports 27 APIs (vs 17 in stock): new `EnumDeviceDrivers`,
  `EnumProcessModulesEx`, `GetMappedFileNameA/W`, `GetModuleInformation`,
  device-driver name stubs, `GetPerformanceInfo`, `GetWsChanges/Ex`.
- Decompilation: most new exports are `SetLastError(ERROR_CALL_NOT_IMPLEMENTED); return FALSE/0`
  aliases; `GetModuleInformation` reads a 0x1000 PE header image and reports
  base/SizeOfImage/EntryPoint; `EnumProcesses`/`EnumProcessModules` logic is otherwise unchanged.
- Ported:
  - `auxiliary/psapi/newapis.c` (new APIs, exact stub behavior + GetModuleInformation).
  - `auxiliary/psapi/psapi.def` rewritten with 2020 exact ordinals (1..27) and aliases.
  - `auxiliary/psapi/makefile` / `makefile.msv` include `newapis.o/obj`.

### uxtheme.dll
- 2020 exports 54 named APIs with ordinals/gaps matching the binary
  (BeginBufferedPaint @5, BufferedPaintInit @6, BufferedPaintUnInit @12,
  OpenThemeDataEx @61, ThemeInitApiHook @95, ...). Many exports alias to a
  shared E_NOTIMPL stub (decomp showed identical function addresses).
- Decompilation ported to `auxiliary/uxtheme/delta2020.c`:
  - E_NOTIMPL stubs: BeginBufferedPaint, BufferedPaintInit, EndBufferedPaint,
    OpenThemeDataEx, DrawThemeBackgroundEx, EnableTheming, GetThemeTextExtent, ThemeInitApiHook.
  - Real behavior: CloseThemeData, DrawThemeBackground (magenta FillRect),
    DrawThemeText, EnableThemeDialogTexture, GetCurrentThemeName (copy "KernelEx"
    into wide buffers), GetThemeBackgroundContentRect, GetThemeColor (white),
    GetThemeFont (EnumFontsA), GetThemePartSize (1x1), GetThemeTextMetrics.
  - Removed the corresponding duplicate `UNIMPL_FUNC` lines from `uxtheme.c`.
  - `auxiliary/uxtheme/uxtheme.def` rewritten with exact 2020 ordinals/aliases;
    makefiles include `delta2020.o/obj`.
- `metric.c` already contains the GetThemeSys* implementations matching the 2020 binary.

Build validation not performed (VC6/Win98 DDK/NSIS toolchain unavailable).

## KernelEx.dll / ApiHook.dll 26pre2 function diff

- `ApiHook.dll`: Ghidra headless decompilation found **24/24 functions exact normalized matches** between 2019.24 and 26pre2. No source port needed.
- `KernelEx.dll`: 345 (2019.24) vs 376 (26pre2) functions; massive address shifts from inserted code, so naive body matching is unreliable. Named-function comparison confirms the already-ported items (`kexGetKEXVersion` new code, resolver missing-API strings/stub) and that `kexInit`/`kexUninit` remain refcounted init/uninit. Additional internal refactors (ApiConfigurationManager/SettingsDB/PE-manipulation helpers) are address-shifted and cannot be safely reconstructed without manual Ghidra version tracking; no speculative source changes made.
- `KexCOM.dll` and `VKrnlEx.vxd`: recovered binaries are byte-identical between 2019.24 and 2020 packages, and 26pre2 packages do not include new versions; no binary delta to port.
- `Kstub825`: binary-only; no public source. Ordinal-stub behavior documented, not ported.

Port stage conclusion: source tree now includes the verified, source-derivable Kex22/26pre2 and 2020 aux changes with provenance; remaining gaps require manual binary-diff work or unavailable source.
