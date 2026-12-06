# Ghidra Version Tracking: KernelEx.dll (2019.24 -> 26pre2)

Setup:
- Ghidra 12.2 headless, project `/tmp/ghidra_vt/Kex22VT`.
- Source: `updates/jumper/4.5.2019.24/KernelEx.dll` imported to `/src`.
- Destination: 26pre2 `KernelEx.dll` from `updates/jumper/kex22-thread-attachments/page/54/Kex22_26pre2.7z` imported to `/dst`.
- Session: `Kex22Session`, built with `AutoVersionTrackingScript.java`.
- Exports: `ExportVTAssociations.java` -> `/tmp/vt_associations.csv` (994 associations) and `ExportVTMatchScores.java` -> `/tmp/vt_matches.csv` (9 match sets).

## Result

High-confidence correlators (`Exact Function Bytes Match`, `Exact Function Instructions Match`, `Exact Function Mnemonics Match`, `Duplicate Function Instructions Match`, `Combined Function and Data Reference Match`) produced 66 same-name matches. All exported core wrappers with exact byte/instruction matches are unchanged:
- `kexAllocHandle`, `kexAllocObject`, `kexAllocObjectName`, `kexAreExtensionsEnabled`, `kexCreateRemoteThread`, `kexDebugPrint`, `kexFindObjectHandle`, `kexFreeObject`, `kexGetHandleAccess`, `kexGetHandleObject`, `kexGetHandleObjectFromProcess`, `kexGetK32Lock`, `kexGetModuleSettings`, `kexGetProcess`, `kexGetProcessName`, `kexGetThread`, `kexGetVersion`, `kexGrabKrnl32Lock`, `kexGrabLocks`, `kexGrabWin16Lock`, `kexOpenObjectByName`, `kexOpenThread`, `kexPsAllocIndex`, `kexPsGetValue`, `kexPsSetValue`, `kexReleaseKrnl32Lock`, `kexReleaseLocks`, `kexReleaseWin16Lock`, `kexResetModuleSettings`, `kexSetHandleAccess`, `kexSetModuleSettings`, `kexShared`, etc.

Low-similarity decompiled comparisons came from shifted addresses/PDB symbol renames (e.g. source `kexFlushAppSettings` mapping to destination `kexEnumProcesses`) and are not reliable evidence of source change. No speculative core rewrites were applied from them.

## Conclusion

The only source-derivable 26pre2 core deltas remain those already ported:
- new version code (`0x04161A02`) / 4 exports (`kexDbgDump*`, `kexInit`, `kexUninit`) - source already declares/implements these;
- resolver missing-API skip/stub behavior (ported + speculative logging);
- 26pre2 strings for unresolved/linked/called missing functions (speculative logging).

The remaining VT-unmatched named functions are internal refactors/renames (`parse_configs`, `parse_overrides`, `ShowError`, `abend`, PE helpers, SettingsDB helpers) without recoverable source-level semantics; they are documented as remaining gaps.
