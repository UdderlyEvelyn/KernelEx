# Provenance Tracking

This document tracks provenance for changes in this working tree that were derived from external KernelEx development artifacts (jumper/MSFN line) rather than original metaxor source.

## Source Artifacts (inputs)

| Artifact | Origin | Retrieved from | Local copy | Notes |
|---|---|---|---|---|
| `Update (4.5.2019.24).7z` | jumper KernelEx update package (as mirrored) | https://dl.malwarewatch.org/software/features/kernelex/ (archive password `mysubsarethebest`) | `updates/jumper/4.5.2019.24/` | Contains binaries + partial source snippets/maps/libs/reg files. Includes `Note.txt`. |
| `Update (15.05.2020).7z` | jumper KernelEx core update package (as mirrored) | https://dl.malwarewatch.org/software/features/kernelex/ | `updates/jumper/2020-05-15/` | Contains CORE.ini 20i, CORE UPDATES.txt, selected binaries. |
| `Kexstubs Configs.7z` | kexstubs config pack (as mirrored) | https://dl.malwarewatch.org/software/features/kernelex/ | `updates/jumper/kexstubs-configs/` | 2 INI configs. |
| `Kstub823.dll`, `Ktree9.exe` | jumper tooling (as mirrored) | https://dl.malwarewatch.org/software/features/kernelex/ | `updates/jumper/` | Preserved as-is. |
| `MSFN Archived Topics.7z` | archived MSFN thread PDFs | https://dl.malwarewatch.org/software/features/kernelex/ | Not vendored (large; PDFs) | Used for changelog/research extraction; see `docs/jumper-msfn-research.md`. |
| MSFN topic 173233 | KernelEx 2022 (Kex22) Test Versions (4.22.26.2) | https://msfn.org/board/topic/173233-kernelex-2022-kex22-test-versions-422262/ | Research notes only | Direct fetch blocked in this environment; used web search snippets + archived PDFs. |
| MSFN topic 157173 | Kext: DIY KernelEx extensions | https://msfn.org/board/topic/157173-kext-diy-kernelex-extensions/ | Research notes only | Background for stubs/configs. |

## Derived / Adapted Changes

| Local file | Change type | Derived from | Evidence / method | Provenance note |
|---|---|---|---|---|
| `apilibs/CORE.INI` | Config replaced | `updates/jumper/2020-05-15/CORE.ini` (Core 20i) | Direct file copy from recovered package | Original preserved as `apilibs/CORE.metaxor.ini`. |
| `apilibs/CORE.metaxor.ini` | Backup copy | `apilibs/CORE.INI` (metaxor baseline) | Direct copy before replacement | Baseline provenance: metaxor/KernelEx git history. |
| `common/kexversion.h` | New file (reference) | `updates/jumper/4.5.2019.24/kexversion.h` | Direct copy | Contains jumper/KernelEx 2016 version metadata; not wired into metaxor build. |
| `apilibs/kexbases/Kernel32/_kernel32_apilist.c` | Source adapted | `updates/jumper/4.5.2019.24/_kernel32_apilist.c` | Direct copy of jumper-provided source snippet; diff reviewed | Jumper header indicates kexbases\\kernel32; copyright Xeno86/jumper. |
| `apilibs/kexbases/Kernel32/_kernel32_apilist.h` | Source adapted | `updates/jumper/4.5.2019.24/_kernel32_apilist.h` | Direct copy | Paired with apilist .c. |
| `apilibs/kexbases/Kernel32/_kernel32_stubs.c` | Source adapted | `updates/jumper/4.5.2019.24/_kernel32_stubs.c` | Direct copy of jumper-provided source snippet; diff reviewed | Uses jumper stub macro family; see common.h note. |
| `apilibs/kexbases/ntdll/_ntdll_apilist.c` | Source adapted | `updates/jumper/4.5.2019.24/_ntdll_apilist.c` | Direct copy | kexbases\\ntdll. |
| `apilibs/kexbases/ntdll/_ntdll_apilist.h` | Source adapted | `updates/jumper/4.5.2019.24/_ntdll_apilist.h` | Direct copy | Paired header. |
| `apilibs/kexbases/ntdll/_ntdll_stubs.c` | Source adapted | `updates/jumper/4.5.2019.24/_ntdll_stubs.c` | Direct copy | kexbases\\ntdll. |
| `apilibs/kexbases/ntdll/rtl.c` | Source adapted | `updates/jumper/4.5.2019.24/rtl.c` | Direct copy | Header path in file: kexbases\\ntdll\\rtl.c. |
| `apilibs/kexbases/ntdll/RtlString.c` | New source file | `updates/jumper/4.5.2019.24/RtlString.c` | Direct copy | Not present in metaxor tree; added alongside rtl.c. |
| `apilibs/kexbases/comctl32/_comctl32_apilist.c` | Source adapted | `updates/jumper/4.5.2019.24/_comctl32_apilist.c` | Direct copy | Header path indicates kexbases comctl32. |
| `apilibs/kexbases/comctl32/_comctl32_apilist.h` | Source adapted | `updates/jumper/4.5.2019.24/_comctl32_apilist.h` | Direct copy | Paired header. |
| `apilibs/kexbasen/netapi32/_netapi32_apilist.c` | Source adapted | `updates/jumper/4.5.2019.24/_netapi32_apilist.c` | Direct copy; diff reviewed | Package header says kexbases\\netapi32 but metaxor layout uses kexbasen/netapi32; placed by component match. |
| `apilibs/kexbasen/netapi32/_netapi32_apilist.h` | Source adapted | `updates/jumper/4.5.2019.24/_netapi32_apilist.h` | Direct copy | Component match. |
| `apilibs/kexbasen/netapi32/_netapi32_stubs.c` | New source file (module) | `updates/jumper/4.5.2019.24/_netapi32_stubs.c` | Direct copy | Was absent in metaxor netapi32 dir. |
| `common/Debug.c` | New source file (reference) | `updates/jumper/4.5.2019.24/Debug.c` | Direct copy | Not wired into metaxor build; preserved for porting. |
| `common/common.h` | Source patched | MSFN changelog (4.5.2015.8, 2015-03-05) | Manual edit based on changelog text + stub usage | Added ERROR_NS/NI/HRESULT_NI/STATUS_NI constants and note about missing jumper stub macro family. |
| `core/apiconfmgr.cpp` | Source patched | MSFN changelog (4.5.2015.8, 2015-03-06) | Manual edit | `ALLOC_CAPACITY` 10 -> 16 (as stated in changelog). |
| `core/apilib.cpp` | Source patched | MSFN changelog (4.5.2015.8, 2015-03-06) | Manual edit | `ALLOC_CAPACITY` 10 -> 16 (as stated in changelog). |
| `apilibs/kexbases/k32ord.lib` | Binary support artifact added | `updates/jumper/4.5.2019.24/k32ord.lib` | Direct copy | Build/link support from jumper package. |
| `apilibs/kexbasen/k32ord.lib` | Binary support artifact added | `updates/jumper/4.5.2019.24/k32ord.lib` | Direct copy | Same artifact. |
| `docs/jumper-msfn-research.md` | Documentation | Web research + archived PDFs + package inspection | Manual synthesis | Cites sources. |
| `docs/binary-analysis.md` | Documentation | Binary inspection (`objdump`, `strings`, `sha256sum`) | Manual analysis | Derived observations. |
| `updates/jumper/**` | Preserved artifacts | malwarewatch mirror | Direct download/extract | Kept for auditability. |

## Binary-Only Artifacts (not fully source-ported)

| Artifact | Observation | Status |
|---|---|---|
| `updates/jumper/4.5.2019.24/KernelEx.dll` | PE DLL, 41 exports matching metaxor core API names (kexGetKEXVersion, IsBadReadPtr, etc.); strings match KernelEx core internals. | Preserved; no source diff reconstructed (requires full disassembly/decompilation). |
| `updates/jumper/4.5.2019.24/kexbasen.dll` | PE DLL; same export names as metaxor (`IsBadReadPtr`, `IsBadWritePtr`, `IsBadCodePtr`, `kexGetVersion`, `kexGetKEXVersion`, ordinal `_CommonUnimpStub@0`). | Preserved; partial source updates applied from included apilist/stubs only. |
| `updates/jumper/4.5.2019.24/kexbases.dll` | PE DLL. | Preserved; partial source updates applied from included apilist/stubs only. |
| `updates/jumper/4.5.2019.24/KEXCOM.DLL` | PE DLL. | Preserved; source exists in `kexCOM/`; not binary-diff ported. |
| `updates/jumper/4.5.2019.24/sheet.dll` | PE DLL. | Preserved; source exists in `sheet/`; not binary-diff ported. |
| `updates/jumper/4.5.2019.24/ApiHook.dll` | PE DLL. | Preserved; source exists in `ApiHook/`; not binary-diff ported. |
| `updates/jumper/4.5.2019.24/VKrnlEx.vxd` | LE/VxD binary. | Preserved; metaxor has vxd source but no binary-vs-source diff proof applied. |
| `updates/jumper/2020-05-15/psapi.dll` | PE DLL (auxiliary). | Preserved; source exists in `auxiliary/psapi/`; not binary-diff ported. |
| `updates/jumper/2020-05-15/uxtheme.dll` | PE DLL (auxiliary). | Preserved; source exists in `auxiliary/uxtheme/`; not binary-diff ported. |

## Verification Notes

- `sha256` comparison shows overlapping binaries in 2019 and 2020 packages are identical for: `KernelEx.dll`, `kexbasen.dll`, `kexbases.dll`, `KEXCOM.DLL`, `sheet.dll`, `VKrnlEx.vxd`, `Verify.exe`. The 2020 package's meaningful delta is primarily `CORE.ini` plus added `psapi.dll`/`uxtheme.dll` (and packaging metadata).
- Build validation not performed (no VC++6/Win98 DDK/NSIS toolchain in environment).

## Addendum: TMT archive (user-provided)

- User provided: `/home/udders/Downloads/KernelEx-4.5.2019.24-TMT.7z` (copied to `updates/jumper/KernelEx-4.5.2019.24-TMT.7z`).
- Contents are the same 4.5.2019.24 jumper/TMT update payload as the malwarewatch `Update (4.5.2019.24).7z` (verified identical hashes for representative source files; TMT uses 8.3 filenames, malwarewatch copy had long filenames).
- This is **not** a full metaxor-layout source tree; it is a flat update package (binaries + partial source snippets + configs + installer/support files).
- Extra source snippets merged after this archive was provided: `User32` apilist/stubs, `shell32` apilist/stubs, `kexbasen/shell32/_shell32_apilist` (from `_shell32n_*`), `SHGetFolderPath.c`, `Kernel32/version.c`, `Kernel32/SignalObjectAndWait.c`, `Kernel32/Vista.c`, `comctl32/syslink.c`, `kexbasen/setupapi/*`, `kexbases/other/*`. Manifest rows added in `docs/provenance-manifest.csv`.
