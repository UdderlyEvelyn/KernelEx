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
- `psapi.dll`, `uxtheme.dll` auxiliary DLL updates (no matching source in this tree).
- 2019 package source snippets not mapped to metaxor layout: `_other_apilist.c/h`, `_other_stubs.c`, parts of `Debug.c` integration points.

## Recommended Next Binary-Derivation Steps

1. Disassemble `kexGetKEXVersion`/module init paths in `KernelEx.dll` and compare with `core/main.cpp` / version resources to identify versioning/init changes.
2. Disassemble `VKrnlEx.vxd` exports/services and diff against `vxd/` sources (focus on control/ioctl paths referenced by core strings).
3. For `kexbases.dll`/`kexbasen.dll`, use IDA/Ghidra/rizin on a Windows analysis host to map functions corresponding to newly-added apilist entries; port missing implementations into metaxor module files.
4. Compare 2019/2020 auxiliary `psapi.dll`/`uxtheme.dll` exports to `auxiliary/` source to identify missing APIs.
