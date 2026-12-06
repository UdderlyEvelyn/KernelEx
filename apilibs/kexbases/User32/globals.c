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
 */

/* Reconstructed globals/initializers referenced by desktop.c, winsta.c and
 * exit.c. Their original defining source was not in the recovered Kex22
 * partial sources. */

#include "desktop.h"
#include "main.h"

DWORD gpidMpr = 0;
PPDB98 MprProcess = NULL;
PPDB98 Msg32Process = NULL;
DWORD HardErrorThreadId = 0;
PHARD_ERROR_DATA pHardErrorData[MAX_HARD_ERRORS + 1];

DWORD Win32RaiseHardError(LPCSTR lpMessage, LPCSTR lpTitle, UINT uType, BOOL fWait)
{
	return 0;
}

BOOL ppi_init(PPDB98 Process)
{
	return TRUE;
}

BOOL pti_init(PTDB98 Thread)
{
	return TRUE;
}
