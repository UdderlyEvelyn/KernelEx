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

/* Reconstructed wrappers for the Unicode User32 exports referenced by
 * comctl32/syslink.c. The original per-function source files were not
 * present in the recovered Kex22 partial sources. */

#include <windows.h>
#include "common.h"

/* MAKE_EXPORT RegisterClassW_new=RegisterClassW */
ATOM WINAPI RegisterClassW_new(CONST WNDCLASSW *lpwcx)
{
	return RegisterClassW(lpwcx);
}

/* MAKE_EXPORT DefWindowProcW_new=DefWindowProcW */
LRESULT WINAPI DefWindowProcW_new(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam)
{
	return DefWindowProcW(hWnd, Msg, wParam, lParam);
}
