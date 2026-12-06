#!/usr/bin/env python3
"""Regenerate KernelEx.sdb with sdbcreate.exe and a user-provided apphelp.dll.

Usage:
  python3 tools/regen_sdb.py /path/to/source/tree /path/to/apphelp.dll

The native apphelp.dll must be 32-bit and export the Sdb* functions. Wine's
built-in apphelp stub is bypassed with WINEDLLOVERRIDES=apphelp=n.
"""

import os
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


def win_path(p):
    p = str(p)
    return "Z:" + p.replace("/", "\\") if p.startswith("/") else p


def main():
    root = Path(sys.argv[1] if len(sys.argv) > 1 else ".").resolve()
    apphelp = Path(sys.argv[2]).resolve() if len(sys.argv) > 2 else None
    if apphelp is None or not apphelp.exists():
        print("usage: regen_sdb.py SOURCE_ROOT APPHELP_DLL", file=sys.stderr)
        return 2

    tool = root / "util/sdbcreate/Release/sdbcreate.exe"
    if not tool.exists():
        print(f"missing {tool}; build sdbcreate.dsp first", file=sys.stderr)
        return 2

    work = Path(tempfile.mkdtemp(prefix="kex-sdb-", dir="/tmp/opencode"))
    shutil.copy2(tool, work / "sdbcreate.exe")
    shutil.copy2(apphelp, work / "apphelp.dll")
    inputs = root / "util/sdbcreate/sdbdb"
    for f in inputs.iterdir():
        shutil.copy2(f, work / f.name)

    bat = work / "_regen.bat"
    bat.write_text("\r\n".join([
        "@echo off",
        "cd /d " + win_path(work),
        "sdbcreate.exe kexsdb.ini KernelEx.sdb kexsdb.reg",
        "echo EXIT=%ERRORLEVEL%",
    ]) + "\r\n")

    env = os.environ.copy()
    env["WINEDEBUG"] = "-all"
    env["WINEDLLOVERRIDES"] = "apphelp=n"
    r = subprocess.run(["wine", "cmd", "/c", win_path(bat)], env=env, timeout=300)
    if r.returncode != 0:
        print("sdbcreate failed", file=sys.stderr)
        return 1

    for name in ("KernelEx.sdb", "kexsdb.i.reg", "kexsdb.u.reg"):
        shutil.copy2(work / name, inputs / name)
        print(name, (inputs / name).stat().st_size)
    return 0


if __name__ == "__main__":
    sys.exit(main())
