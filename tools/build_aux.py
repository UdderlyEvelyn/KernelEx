#!/usr/bin/env python3
"""Build the auxiliary KernelEx DLLs from their makefile.msv files under Wine.

Usage: python3 tools/build_aux.py /path/to/source/tree
"""

import os
import subprocess
import sys
from pathlib import Path

DIRS = ["msimg32", "pdh", "psapi", "userenv", "uxtheme", "winsta",
        "wtsapi32", "kstub825"]


def win_path(p):
    p = str(p)
    return "Z:" + p.replace("/", "\\") if p.startswith("/") else p


def main():
    root = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()
    aux = root / "auxiliary"
    inc = ";".join([
        r"C:\PSDK_Feb2003\Include",
        r"C:\MSVC600\VC98\Include",
        r"C:\MSVC600\VC98\MFC\Include",
        r"C:\98DDK\inc\win98",
        win_path(root / "common"),
    ])
    lib = ";".join([
        r"C:\PSDK_Feb2003\Lib",
        r"C:\MSVC600\VC98\Lib",
        win_path(root / "output-i386" / "Release"),
    ])
    env = os.environ.copy()
    env["WINEDEBUG"] = "-all"
    for name in DIRS:
        d = aux / name
        bat = d / "_wine_build_aux.bat"
        bat.write_text("\r\n".join([
            "@echo off",
            r"set PATH=C:\MSVC600\VC98\Bin;C:\MSVC600\Common\MSDev98\Bin;%PATH%",
            "set INCLUDE=" + inc,
            "set LIB=" + lib,
            "cd /d " + win_path(d),
            "nmake /nologo /f makefile.msv all",
        ]) + "\r\n")
        r = subprocess.run(["wine", "cmd", "/c", win_path(bat)], env=env,
                           timeout=600)
        if r.returncode != 0:
            print(f"FAILED {name}", file=sys.stderr)
            return 1
        print(f"OK {win_path(root / 'output-i386' / 'Release' / (name + '.dll'))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
