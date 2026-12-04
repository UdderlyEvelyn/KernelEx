# KernelEx Jumper/MSFN Development Research

Research date: 2026-12-04 (workspace context)
Target source tree: `metaxor/KernelEx` (GitHub), last upstream source commit 2013-05-26 (`4.6.0 Beta 1` era source).

## Summary

The original KernelEx project (Xeno86, SourceForge) was abandoned after the 4.5.2 release line (last official release 4.5.2, 2011-11-14; SourceForge last update 2013-04-30). Community development continued primarily by **jumper** on MSFN, producing incremental binary/test updates (the "Kex22"/Core Updates line) rather than a clean, continuously published full source repository.

The most recent public source repository publication found was `hatarch/KernelEx` (created 2026-03-22), but its commit history matches old 2013-era code (last commit 2013-02-24) and it contains fewer commits than `metaxor/KernelEx`; it is not evidence of active new development.

The most recent development artifacts located during this research are jumper/MSFN-era update packages and archived MSFN threads (mirrored on malwarewatch.org). The latest preserved update package in this workspace is dated **2020-05-15** (Core 20i / "KernelEx 2016" 4.5.2016.x component builds). MSFN thread activity for Kex22 test versions is visible into at least 2022 (thread title references 4.22.26.2), but no full matching public source snapshot for those latest test builds was found.

## Sources

- Original SourceForge project (Xeno86): https://sourceforge.net/projects/kernelex/ (KernelEx 4.5.2, 2011-11-14; last update 2013-04-30)
- metaxor source mirror (this repo upstream): https://github.com/metaxor/KernelEx (642 commits, last commit 2013-05-26)
- hatarch recent repo publication (old history): https://github.com/hatarch/KernelEx (created 2026-03-22, last push 2026-03-22, latest commit in history 2013-02-24)
- MSFN: KernelEx 2022 (Kex22) Test Versions (4.22.26.2): https://msfn.org/board/topic/173233-kernelex-2022-kex22-test-versions-422262/
- MSFN: Kext: DIY KernelEx extensions: https://msfn.org/board/topic/157173-kext-diy-kernelex-extensions/
- MSFN: KernelEx Auxiliary DLL Updates: https://msfn.org/board/topic/173302-kernelex-auxiliary-dll-updates/
- RetroSystemsRevival (jumper update package 4.5.2019.24): https://retrosystemsrevival.blogspot.com/2018/05/kernelex-45201617-updates.html
- MalwareWatch mirror (archived MSFN PDFs + update packages): https://dl.malwarewatch.org/software/features/kernelex/

## Archived MSFN Threads (malwarewatch mirror)

Preserved as PDFs in the malwarewatch "MSFN Archived Topics.7z" archive (password-protected on mirror; not vendored into this repo):

- `KernelEx 4.5 Core Updates` (29 pages) - main jumper core update thread (Kex22/Core Updates line).
- `Kext_ DIY KernelEx extensions` (29 pages).
- `KernelEx Auxiliary DLL Updates` (3 pages).
- `Firefox 24+ For ME And 98` (19 pages, related usage context).

## Update Packages Preserved in This Repo

The following artifacts were downloaded from the malwarewatch mirror and preserved under `updates/jumper/` for reference/adaptation:

### `updates/jumper/4.5.2019.24/` (from `Update (4.5.2019.24).7z`)

Binary/test update payload plus partial source snippets and metadata:
- Binaries: `KernelEx.dll`, `kexbasen.dll`, `kexbases.dll`, `KEXCOM.DLL`, `ApiHook.dll`, `ApiLog.exe`, `sheet.dll` (not included in archive listing? verify), `verify.exe` (not included?), etc.
- Config: `Core.ini` (Core 20e family), `CORE.20i` also present in package set context.
- Version/source snippets: `kexversion.h` (defines `KernelEx 2016`, version 4.5.2016.24, URL points to MSFN topic 173233).
- Partial source: `_kernel32_apilist.c/h`, `_kernel32_stubs.c`, `_ntdll_apilist.c/h`, `_ntdll_stubs.c`, `_netapi32_apilist.c/h`, `_netapi32_stubs.c`, `_other_apilist.c/h`, `_other_stubs.c`, `Debug.c`, `rtl.c`, `RtlString.c`, `_comctl32_apilist.c/h`.
- Build/support artifacts: `k32ord.lib`, `kexbases.lib`, maps/pdbs, `.reg` files (`API-MS-Win.reg`, `LZDLL.reg`, `LZDLL_ME.reg`).
- Package note (`Note.txt`): "All files up to v.18 are included, except for the kernelEx.dll which is v.17. The 18 version is not included due to completely breaking kernelex functionability."

### `updates/jumper/2020-05-15/` (from `Update (15.05.2020).7z`)

Package contents per `CORE UPDATES.txt`:
- `KernelEx.dll 4.5.2016.19`
- `Kexbasen.dll 4.5.2016.24`
- `Kexbases.dll 24`
- `Kexcom.dll 18`
- `Sheet.dll 19`
- `verify.exe 18`
- `VKrnlEx.vxd 18`
- `Core.ini 20i`
- Auxiliary DLL Updates (`psapi.dll`, `uxtheme.dll`)

`Core.ini` (20i) expands configuration modes significantly versus the metaxor-era `apilibs/CORE.INI` (adds BASE/BASE* modes, Win2K/XP/Vista/Win7/Win8/Win10 profiles, experimental PD/MT modes, and additional API mappings/stubs).

### `updates/jumper/kexstubs-configs/`

- `IceDragon 52.ini`
- `Roytam1 FF45.ini`

### Other preserved jumper-era files

- `updates/jumper/Kstub823.dll`
- `updates/jumper/Ktree9.exe`

## Key Changes Observed (from preserved source snippets / packages)

The jumper 2019 package source snippets show substantial API-surface expansion over the metaxor source in the same files:

- `apilibs/kexbases/Kernel32/_kernel32_apilist.c` / `_kernel32_stubs.c`:
  - adds many Vista/NT-era APIs and stubs (e.g. SRW locks, ActCtx family, vectored exception handlers, `CreateEventEx*`, `GetTickCount64`, WOW64/system volume APIs, thread/process/job extensions, etc.).
  - replaces some `UNIMPL_FUNC` usage with `seUNIMPL_FUNC`/`rse_UNIMPL_FUNC` patterns and explicit error/status conventions.
  - adds init hooks for ntdll/apilist integration and CPU info / TryEnterCriticalSection init.
- `apilibs/kexbases/ntdll/_ntdll_apilist.c` / `_ntdll_stubs.c`: expanded RTL/NT API stubs and exports.
- `apilibs/kexbasen/netapi32/_netapi32_apilist.c` / `_netapi32_stubs.c`: expanded NetAPI stubs/exports.
- `common/kexversion.h` added (jumper line version metadata).

The 2020 Core.ini (20i) materially changes default compatibility profiles/mappings and is the clearest config-level "fix/update" that can be applied to source.

## Known Development Notes (from MSFN / package notes)

- Kex22/Core Updates are test versions built on top of KernelEx 4.5.2 behavior (per jumper posts in archived thread).
- Known structural limitations mentioned in thread: API names must be sorted in memory; plugin limit (std + kexbases + kexbasen + two more); DLL must exist/be loaded for new API addition; KnownDLLs constraints; Psapi code problems.
- 4.5.2019.24 package note warns v18 `KernelEx.dll` broke KernelEx functionality and is excluded.
- Jumper stated updates are not "end-user ready" full releases; install flow historically required base 4.5.2 then file replacement.

## Source Adaptations Applied in This Tree

Applied/adapted from the preserved jumper update artifacts:

- `apilibs/CORE.INI` replaced with the jumper Core 20i configuration (from 2020-05-15 package) to carry forward the newer compatibility profiles/mappings.
- `common/kexversion.h` added from jumper 2019 source snippet (version metadata/reference for the jumper line).
- `apilibs/kexbases/Kernel32/_kernel32_apilist.c` updated to jumper 2019 version.
- `apilibs/kexbases/Kernel32/_kernel32_stubs.c` updated to jumper 2019 version.
- `apilibs/kexbases/ntdll/_ntdll_apilist.c` updated to jumper 2019 version.
- `apilibs/kexbases/ntdll/_ntdll_stubs.c` updated to jumper 2019 version.
- `apilibs/kexbasen/netapi32/_netapi32_apilist.c` updated to jumper 2019 version.
- `apilibs/kexbasen/netapi32/_netapi32_stubs.c` updated to jumper 2019 version.
- Preserved full update payloads under `updates/jumper/` for further manual porting/build validation.

## Not Fully Integrated (requires build-system-aware porting / missing source)

- Jumper binary-only components in update packages (compiled `KernelEx.dll`, `kexbasen.dll`, `kexbases.dll`, `vkrnlex.vxd`, `kexcom.dll`, `sheet.dll`, `uxtheme.dll`, `psapi.dll`, etc.) are preserved but not decompiled/reconstructed into source.
- The 2019 package contains additional source snippets (`_other_*`, `_comctl32_*`, `Debug.c`, `rtl.c`, `RtlString.c`, headers/libs) that do not map 1:1 to metaxor's layout; they are preserved in `updates/jumper/4.5.2019.24/` for targeted integration.
- Kex22 versions newer than the preserved 2020 package (including thread references up to 4.22.26.2) were not fully recoverable as source from available mirrors during this session; only thread evidence/packages were collected.

## Recommended Next Porting Steps

1. Diff `updates/jumper/4.5.2019.24/Core.ini` and `updates/jumper/2020-05-15/CORE.ini` against app-specific needs; validate mode names against `kexinit`/sheet expectations.
2. Port jumper `_other_*` and `_comctl32_*` apilist/stub additions into the matching metaxor module layout.
3. Reconcile `kexversion.h` with metaxor build scripts/resource files (or keep as external reference until wired).
4. Build with the documented toolchain (VC++ 6.0 SP6 + 2003 PSDK; Win98 DDK for VKRNLEX; NSIS) on a Windows build environment.
5. Validate on Win98/WinME test targets with baseline 4.5.2 install + replacement workflow before attempting installer changes.
