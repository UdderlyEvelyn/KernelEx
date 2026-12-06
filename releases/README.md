# Release artifacts

## Current release

- `KernelEx-reconstruction-2026-12-06.7z`
- `KernelEx-reconstruction-2026-12-06.7z.sha256`

This is the install-ready archive. Extract it and copy the contents of `bin/`
into `C:\WINDOWS\KERNELEX`. See `README.txt` inside the archive for full
instructions, provenance and caveats.

Verify with:

```sh
sha256sum -c releases/KernelEx-reconstruction-2026-12-06.7z.sha256
```

## Earlier artifacts

- `KernelEx-reconstruction-snapshot.7z` — working snapshot with a nested
  `snapshot/` directory. Superseded by the dated release above.
- `README-snapshot.txt`, `SHA256SUMS`, `snapshot/` — source-side snapshot tree
  used to assemble the release.

All binaries in the current release are source-built from the reconstructed
tree; see `docs/provenance-manifest.csv` in the repository or in the archive.
