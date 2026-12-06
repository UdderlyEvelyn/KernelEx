# Speculative Ports (Kex22 26pre2)

These changes are derived from binary evidence but the exact source association was not recoverable. They are marked `SPECULATIVE` in the source and are lower-confidence than the committed verified ports.

| Area | Change | Evidence | Confidence | Risk |
|---|---|---|---|---|
| `core/resolver.cpp` | Record last missing caller/module/API and log with 26pre2 strings (`"%s has called missing function %s : %s"`, `"%s is linked to missing export %s : %s"`, `hint:%d`) | New strings in 26pre2 `KernelEx.dll`; missing-API skip behavior in readme/disassembly | Medium-low: strings confirmed, argument association reconstructed | Debug/logging only; release `DBGPRINTF` is no-op. Stub still `ExitProcess(0x78)`. |
| `sheet/resource.h`, `sheet/sheet.rc`, `sheet/sheet.cpp` | Add second version text control (`IDC_KEXVER2` / 1013, 26pre2 control `0x3f5`), reposition half-width, set same version string | 26pre2 `FUN_100027bb`: version control moved `0x3f4 -> 0x3f5`, one extra string/tooltip; `LoadString` offset 8 -> 9 | Low: source UI generation differs from 4.5.x binary | Cosmetic; may place an extra static label. Resource ID 1013 is free in this tree. |
| `apilibs/CORE.INI` | Replace stray `Kstub824` line with `Kstub825` in `[BASE] contents` | 26pre2 ships `Kstub825.dll` + `Kstub825.ini`; readme says ordinal stub definitions | Medium: Kstub825 is definitely the 26pre2 stub module | Could change stub loading on Win98/ME; `Kstub825.dll` must be deployed or KernelEx may skip missing plugin. |

All speculative edits are in normal source files but carry comments identifying them.

## Not attempted

- Reconstructing Kstub825 source (never public).
- Porting address-shifted `KernelEx.dll` internals (`ApiConfigurationManager`, `SettingsDB`, PE helpers) without manual Ghidra version tracking.
- Reconstructing 26pre2 sheet UI resource layout exactly (different IDC_* generation in this source tree).
