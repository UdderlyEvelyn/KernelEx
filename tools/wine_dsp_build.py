#!/usr/bin/env python3
"""Minimal VC6 .dsp build driver for Wine.

Parses old Visual C++ 6 .dsp files and emits/runs cl.exe / rc.exe / link.exe
commands. Only the release configuration is supported. This is intentionally
a small, auditable harness rather than a full IDE replacement.
"""

import argparse
import os
import re
import shlex
import subprocess
import sys
from pathlib import Path

VC = r"C:\MSVC600\VC98\Bin"
COMMON_BIN = r"C:\MSVC600\Common\MSDev98\Bin"
DDK_INC = r"C:\98DDK\inc\win98"
DDK_LIB = r"C:\98DDK\lib\i386\free"
PSDK_FEB_INC = r"C:\PSDK_Feb2003\Include"
PSDK_FEB_LIB = r"C:\PSDK_Feb2003\Lib"
PSDK_INC = r"C:\Program Files\Microsoft Platform SDK\Include"
PSDK_LIB = r"C:\Program Files\Microsoft Platform SDK\Lib"
PSDK_FALLBACK_INC = r"C:\PSDK2003\Include"
PSDK_FALLBACK_LIB = r"C:\PSDK2003\Lib"


def win_path(p):
    """Translate an absolute unix path under / to a Wine Z: path."""
    p = str(p)
    if not p.startswith("/"):
        return p
    return "Z:" + p.replace("/", "\\")


def parse_dsp(path, config):
    text = path.read_text(errors="replace")
    lines = text.splitlines()
    has_cfg = any("$(CFG)" in line for line in lines)
    current_cfg = None
    # Some simple projects (kexcrt) have no !IF configuration blocks.
    active = not has_cfg
    cpp, rsc, link = [], [], []
    outdir = "Release"
    sources = []
    excluded = set()
    last_source = None
    target_type = ""

    for raw in lines:
        line = raw.strip()
        m = re.match(r'!IF\s+"\$\(CFG\)"\s+==\s+"([^"]+)"', line)
        if not m:
            m = re.match(r'!ELSEIF\s+"\$\(CFG\)"\s+==\s+"([^"]+)"', line)
        if m:
            current_cfg = m.group(1)
            active = current_cfg == config or (
                config not in (current_cfg,) and current_cfg.endswith("Win32 " + config.replace("Win32 ", ""))
            )
            last_source = None
            continue
        if line.startswith("!ENDIF"):
            active = False
            last_source = None
            continue

        if line.startswith("# TARGTYPE"):
            tm = re.search(r'"Win32 \(x86\) ([^"]+)"', line)
            if tm:
                target_type = tm.group(1)
            continue

        if active:
            for prefix, bucket in (("CPP", cpp), ("RSC", rsc), ("LINK32", link)):
                am = re.match(r"#\s+ADD\s+" + prefix + r"\s+(.+)$", line)
                if am:
                    bucket.append(am.group(1).strip())
            om = re.match(r"#\s+PROP\s+Output_Dir\s+\"([^\"]+)\"", line)
            if om:
                outdir = om.group(1)

        if line.startswith("SOURCE="):
            src = line[len("SOURCE="):].strip().strip('"')
            if "InputPath" not in src:
                src = src.replace("\\", "/")
                sources.append(src)
                last_source = src

        if active and last_source and line.startswith("# PROP Exclude_From_Build 1"):
            excluded.add(last_source)
            last_source = None

    sources = [s for s in sources if s not in excluded]
    return " ".join(cpp), " ".join(rsc), " ".join(link), outdir, sources, target_type


def output_name(dsp, link, target_type):
    m = re.search(r'/out:"?([^"\s]+)"?', link, re.I)
    if m:
        return m.group(1)
    stem = dsp.stem
    if "Dynamic-Link Library" in target_type:
        return f"{stem}.dll"
    if "Static Library" in target_type:
        return f"{stem}.lib"
    return f"{stem}.exe"


def build_project(root, dsp, config, extra_includes, extra_libs, dry_run):
    cpp, rsc, link, outdir, sources, target_type = parse_dsp(dsp, config)
    if "External Target" in target_type:
        print(f"SKIP {dsp} (external/custom-build target)", file=sys.stderr)
        return True
    # /YX (automatic PCH) reuses a PCH across differently-configured TUs and
    # produces stale declarations in VC6; disable it for reproducible builds.
    cpp = " ".join(t for t in cpp.split() if t.lower() not in ("/yx", "/yx-"))
    proj = dsp.parent
    out = output_name(dsp, link, target_type).replace("\\", "/")
    if out.startswith(outdir + "/"):
        out_path = proj / out
    else:
        out_path = proj / outdir / out
    out_path.parent.mkdir(parents=True, exist_ok=True)

    objs = []
    rcs = []
    defs = []
    cmds = []
    for src in sources:
        if src.endswith(".h"):
            continue
        if src.endswith(".def"):
            defs.append(src)
            continue
        if src.endswith(".rc"):
            obj = out_path.parent / (Path(src).stem + ".res")
            rcs.append(obj)
            cmd = [r"C:\MSVC600\Common\MSDev98\Bin\RC.EXE", rsc,
                   '"/fo' + win_path(obj) + '"', win_path(proj / src)]
            cmds.append((src, cmd))
            continue
        if src.endswith((".c", ".cpp", ".cxx")):
            obj = out_path.parent / (Path(src).stem + ".obj")
            objs.append(obj)
            cmd = [VC + r"\CL.EXE", cpp,
                   '/FI"' + win_path(root / "common" / "msvc_quirks.h") + '"']
            for inc in extra_includes:
                cmd.append("/I" + inc)
            if "/c" not in cpp.lower().split():
                cmd.append("/c")
            cmd += [win_path(proj / src), "/Fo" + win_path(obj)]
            cmds.append((src, cmd))

    if "Static Library" in target_type:
        link_cmd = [VC + r"\LIB.EXE", "/NOLOGO", "/MACHINE:IX86"]
        for obj in objs:
            link_cmd.append(win_path(obj))
        link_cmd.append("/OUT:" + win_path(out_path))
    else:
        # Turn the Visual Studio link line into a link command. Keep only
        # switches and libraries; object/resource/def files are explicit.
        link_tokens = shlex.split(link, posix=False)
        link_flags = []
        skip_next = False
        for i, tok in enumerate(link_tokens):
            if skip_next:
                skip_next = False
                continue
            if tok.lower().startswith("/entry:"):
                # Some DSPs specify an empty /entry:""; drop it entirely.
                if tok.lower() == "/entry:":
                    skip_next = True
                continue
            if tok.startswith("/out:"):
                continue
            if tok.startswith("/"):
                link_flags.append(tok)
            elif tok.lower().endswith((".lib", ".clb")):
                link_flags.append(tok)

        # VC6's LIBC.LIB and the reconstructed kexcrt overlap on a few CRT
        # symbols; keep the first definition (kexcrt, listed before LIBC).
        link_cmd = [VC + r"\LINK.EXE"] + link_flags + ["/force:multiple"]
        if dsp.name.lower() == "core.dsp":
            link_cmd.append(win_path(out_path.parent / "k32ord.lib"))

        for lib in extra_libs:
            link_cmd.append(lib)
        for obj in objs:
            link_cmd.append(win_path(obj))
        for res in rcs:
            link_cmd.append(win_path(res))
        for df in defs:
            link_cmd.append("/DEF:" + win_path(proj / df))
        link_cmd.append("/OUT:" + win_path(out_path))

    k32_lib = out_path.parent / "k32ord.lib"
    bat = []
    bat.append("@echo off")
    bat.append("set PATH=" + VC + ";" + COMMON_BIN + ";C:\\98DDK\\bin;%PATH%")
    incs = []
    libs = []
    if (Path.home() / ".wine/drive_c/PSDK_Feb2003/Include").exists():
        incs.append(PSDK_FEB_INC)
        libs.append(PSDK_FEB_LIB)
    incs += [r"C:\MSVC600\VC98\Include", r"C:\MSVC600\VC98\MFC\Include",
             r"C:\MSVC600\VC98\ATL\Include", win_path(root / "common"), DDK_INC]
    libs += [r"C:\MSVC600\VC98\Lib", r"C:\MSVC600\VC98\MFC\Lib",
             win_path(root / "output-i386" / "Release"), DDK_LIB]
    if not (Path.home() / ".wine/drive_c/PSDK_Feb2003/Include").exists():
        if (Path.home() / ".wine/drive_c/Program Files/Microsoft Platform SDK/Include").exists():
            incs.append(PSDK_INC)
            libs.append(PSDK_LIB)
        elif (Path.home() / ".wine/drive_c/PSDK2003/Include").exists():
            incs.append(PSDK_FALLBACK_INC)
            libs.append(PSDK_FALLBACK_LIB)
    bat.append("set INCLUDE=" + ";".join(incs))
    # RC.EXE needs the VC98 resource headers; the PSDK winres.h is a stripped
    # MFC-era copy that omits VS_VERSION_INFO and the language constants.
    rc_incs = [r"C:\MSVC600\VC98\Include", r"C:\MSVC600\VC98\MFC\Include",
               win_path(root / "common")]
    bat.append("set LIB=" + ";".join(libs))
    bat.append("cd /d " + win_path(proj))
    if dsp.name.lower() == "core.dsp":
        k32_obj = out_path.parent / "k32ord.obj"
        bat.append(VC + r"\CL.EXE /nologo /c /TC /DK32ORD_IMPLIB /FI..\common\msvc_quirks.h /I..\common /Fo" +
                   win_path(k32_obj) + " " + win_path(proj / ".." / "common" / "k32ord.h"))
        bat.append("if errorlevel 1 exit /b 1")
        bat.append(VC + r"\LIB.EXE /NOLOGO /MACHINE:IX86 /DEF:" +
                   win_path(proj / ".." / "common" / "k32ord.def") + " /OUT:" +
                   win_path(k32_lib) + " " + win_path(k32_obj))
        bat.append("if errorlevel 1 exit /b 1")
    if dsp.name.lower() == "sdbcreate.dsp":
        # The SDK/DDK ships no Sdb API import library. VC6 LIB.EXE emits
        # decorated import names, which Windows apphelp.dll does not export;
        # llvm-dlltool --kill-at keeps decorated symbols but imports the
        # undecorated names used by every version of apphelp.dll.
        r = subprocess.run([
            "llvm-dlltool", "-m", "i386", "--dllname", "apphelp.dll",
            "--input-def", str(proj / "sdbapi_stdcall.def"),
            "--output-lib", str(out_path.parent / "sdbapi.lib"),
            "--kill-at",
        ], capture_output=True, text=True)
        if r.returncode != 0:
            print(f"FAILED sdbapi import lib: {r.stderr}", file=sys.stderr)
            return False
    for src, cmd in cmds:
        if src.endswith(".rc"):
            bat.append("set INCLUDE=" + ";".join(rc_incs))
        bat.append("echo " + " ".join(cmd))
        bat.append(" ".join(cmd))
        bat.append("if errorlevel 1 exit /b 1")
        if src.endswith(".rc"):
            bat.append("set INCLUDE=" + ";".join(incs))
    # cmd.exe has an 8191-character line limit; use a linker response file.
    rsp_path = out_path.parent / "_link.rsp"
    rsp_path.write_text("\r\n".join(link_cmd[1:]) + "\r\n")
    rsp_win = win_path(rsp_path)
    bat.append("echo " + link_cmd[0] + " @" + rsp_win)
    bat.append(link_cmd[0] + " @" + rsp_win)
    bat.append("if errorlevel 1 exit /b 1")

    bat_path = out_path.parent / "_build.bat"
    bat_path.write_text("\r\n".join(bat) + "\r\n")
    if dry_run:
        print("\n".join(bat))
        return True
    env = os.environ.copy()
    env["WINEDEBUG"] = "-all"
    r = subprocess.run(["wine", "cmd", "/c", win_path(bat_path)], env=env, timeout=1800)
    if r.returncode != 0:
        print(f"FAILED {dsp}", file=sys.stderr)
        return False
    if not out_path.exists():
        print(f"MISSING OUTPUT {out_path}", file=sys.stderr)
        return False
    print(f"OK {out_path}")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", required=True, help="unix path to source tree copy")
    ap.add_argument("--config", default="Win32 Release")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("projects", nargs="*")
    args = ap.parse_args()

    root = Path(args.root).resolve()
    if args.config.startswith("Win32 ") or " - Win32 " in args.config:
        config = args.config
    else:
        config = "Win32 " + args.config
    default_projects = [
        "util/prep/prep.dsp",
        "core/core.dsp",
        "apilibs/kexbasen/kexbasen.dsp",
        "apilibs/kexbases/kexbases.dsp",
        "kexCOM/kexCOM.dsp",
        "sheet/sheet.dsp",
        "verify/verify.dsp",
        "util/sdbcreate/sdbcreate.dsp",
        "kexcontrol/kexcontrol.dsp",
    ]
    projects = args.projects or default_projects

    ok = True
    for rel in projects:
        dsp = root / rel
        if not dsp.exists():
            print("MISSING", dsp, file=sys.stderr)
            ok = False
            continue
        if not build_project(root, dsp, config, [], [], args.dry_run):
            ok = False
            if not args.dry_run:
                break
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
