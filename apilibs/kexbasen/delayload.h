/*
 *  KernelEx
 *  Copyright (C) 2008, Xeno86
 *  Copyright (C) 2015, jumper
 *
 *  This file is part of KernelEx source code.
 *
 *  KernelEx is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published
 *  by the Free Software Foundation; version 2 of the License.
 *
 *  KernelEx is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with GNU Make; see the file COPYING.  If not, write to
 *  the Free Software Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.
 *
 */

#ifndef __DELAYLOAD_H
#define __DELAYLOAD_H

#include "common.h"


/* Library order mirrors the final Kex22 delayload.obj string table
 * (see the 4.5.2019 KEXBASEN.MAP in jumper's thread archive). */
enum  { Advapi32, Cfgmgr32, Icmp, Imagehlp, Kernel32, Mmutilse, Msimg32,
        Msvcrt, Ole32, Oleaut32, Schannel, Shell32, Shfolder, Shlwapi,
        Unicows, User32 };
#ifdef  NeedDelayVars
static  LPSTR	szLibrary[] = {
        "Advapi32.dll", "Cfgmgr32.dll", "Icmp.dll", "Imagehlp.dll",
        "Kernel32.dll", "Mmutilse.dll", "Msimg32.dll", "Msvcrt.dll",
        "Ole32.dll",    "Oleaut32.dll", "Schannel.dll", "Shell32.dll",
        "Shfolder.dll", "Shlwapi.dll",  "Unicows.dll", "User32.dll" };
static	HMODULE hLibrary[sizeof(szLibrary)/sizeof(LPSTR)];
#endif


PROC WINAPI GetDelayProc      (int iLibrary, LPSTR pExport);
PROC WINAPI GetDelayProcFatal (int iLibrary, LPSTR pExport);
PROC WINAPI GetForwardProcName(int iLibrary, LPSTR szExport);

#define GetDelayProcOrd(     i,j) GetDelayProc(     i,(LPSTR)j)
#define GetDelayProcOrdFatal(i,j) GetDelayProcFatal(i,(LPSTR)j)

#ifdef __GNUC__
#define jmp_eax __asm__("jmp *%eax")
#else
#define jmp_eax __asm {jmp eax}
#endif /* __GNUC__ */

#define FORWARD_TO(name, Dll, API) int __declspec(naked) __stdcall name##_fwd(void) { \
	static char dwsz##API[] = "\0\0\0\0"#API; \
	GetForwardProcName(Dll, dwsz##API); \
	jmp_eax }

#define FORWARD_TO_MSVCRT(name) FORWARD_TO(name, Msvcrt, name)
#define FORWARD_TO_UNICOWS(name) FORWARD_TO(name, Unicows, name)

#endif /* __DELAYLOAD_H */
