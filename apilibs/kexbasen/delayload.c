/*
 *  KernelEx
 *  Copyright (C) 2010, Xeno86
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

/* Reconstructed from the delayload.h declarations and the symbol/string
 * table of the released Kexbasen.dll (jumper's Kex22 thread archive).
 * The first four bytes of the static string passed to GetForwardProcName
 * are used as a one-time cache for the resolved procedure address. */

#define NeedDelayVars
#include <windows.h>
#include <float.h>
#include "kexcoresdk.h"
#include "delayload.h"

PROC WINAPI GetDelayProc(int iLibrary, LPSTR pExport)
{
	HMODULE hMod = hLibrary[iLibrary];
	if (!hMod)
	{
		hMod = LoadLibraryA(szLibrary[iLibrary]);
		hLibrary[iLibrary] = hMod;
	}
	if (!hMod)
		return NULL;
	return kexGetProcAddress(hMod, pExport);
}

PROC WINAPI GetDelayProcFatal(int iLibrary, LPSTR pExport)
{
	PROC proc = GetDelayProc(iLibrary, pExport);
	if (!proc)
	{
		char msg[256];
		wsprintfA(msg, "kexbasen: Failed to get '%s' proc!", pExport);
		fatal_error(msg);
	}
	return proc;
}

PROC WINAPI GetForwardProcName(int iLibrary, LPSTR szExport)
{
	PROC* cached = (PROC*)szExport;
	if (!*cached)
		*cached = GetDelayProcFatal(iLibrary, szExport + 4);
	return *cached;
}

unsigned long __stdcall GetUnicowsAddress(const char* name)
{
	HMODULE hMod = hLibrary[Unicows];
	if (!hMod)
	{
		/* Loading UNICOWS.DLL may reset the FPU control word. */
		unsigned int fpu_cw = _control87(0, 0);
		hMod = LoadLibraryA(szLibrary[Unicows]);
		if (_control87(0, 0) != fpu_cw)
			_control87(fpu_cw, 0xfffff);
		hLibrary[Unicows] = hMod;
	}
	PROC addr = hMod ? kexGetProcAddress(hMod, name) : NULL;
	if (!addr)
	{
		char msg[256];
		wsprintfA(msg, "kexbasen: Failed to get unicows proc addr: %s", name);
		fatal_error(msg);
	}
	return (unsigned long)addr;
}
