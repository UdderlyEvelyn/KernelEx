# Kstub825 clean-room reconstruction

No public source exists for Kstub825. This implementation is reconstructed from:
- `updates/jumper/kex22-thread-attachments/page/54/Kex22_26pre2.7z` binaries/INI
- Ghidra decompilation of `Kstub825.dll` (`get_api_table`, INI parser, stub code generator)
- the documented INI format in `Kstub825.ini`
- the apilib contract in `common/kexcoresdk.h`

## Files

- `auxiliary/kstub825/kstub825.cpp` - clean-room implementation
- `auxiliary/kstub825/kstub825.def`, `makefile`, `makefile.msv`
- `auxiliary/kstub825/Kstub825.ini` - reference config from 26pre2
- `updates/jumper/Kstub825.dll` - original binary preserved for audit

## Implemented behavior

- Locate INI next to DLL (same basename `.ini`), then `Kexstubs.ini`, then `stubs.ini`.
- Enumerate sections; skip `#prefs#` and commented sections.
- Parse named definitions and **ordinal definitions** (new in Kstub825), e.g. `0123=f1e`.
- Parse value codes/shortcuts: `e`, `h`, `n`, `o`, `t`, `f`, `v`, `z`, `p`, and `r#s#[e#]` including 0x hex64 returns.
- Parse forwarding `=>[library]:[function]`, with empty library defaulting to `Msvcrt` and empty function defaulting to the API name.
- Generate executable x86 stubs:
  - forwarders: `mov eax, target; jmp eax` (original args untouched);
  - stubs: optional `SetLastError`, `mov eax/edx:eax`, `ret imm16`.
- Build sorted `apilib_api_table` arrays with NULL terminator and export `get_api_table()`.

## Limits / differences from original

- The interactive `?` prompt option is not implemented; definitions with `?` use parsed/default values.
- Dynamic prompt-based r/e changes at call time are not supported; values are fixed when INI is parsed (process restart).
- No `StepLoad` dialog, no per-definition logging file (the `Log=1` pref is ignored), no KnownDLLs alias handling.
- Stub code is allocated with `VirtualAlloc` per process rather than using the original's shared-memory stub pool. This is simpler but may not share stubs across processes.
- Forwarders are resolved when `get_api_table()` is first called; failures fall back to E_NOTIMPL.

This is intentionally a conservative clean-room subset, not a byte-for-byte clone. Build/runtime validation still requires the Windows VC6/Win98 DDK toolchain.
