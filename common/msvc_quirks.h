/*
 *  KernelEx
 *  Copyright (C) 2009, Xeno86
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

/** @file
 * This file contains workarounds for compiler bugs.
 * This file is included in every file MSVC compiles via forced includes /FI flag.
 */

#ifndef __MSVC_QUIRKS_H
#define __MSVC_QUIRKS_H

/* MSVC 6.0 quirks */
/* PSDK basetsd.h defines UINT16; VC98 alone does not. */
#ifndef _KEX_UINT16_DEFINED
#define _KEX_UINT16_DEFINED
typedef unsigned short UINT16;
#endif

#ifndef _KEX_ULONG_PTR_DEFINED
#define _KEX_ULONG_PTR_DEFINED
typedef unsigned long ULONG_PTR;
typedef long LONG_PTR;
typedef unsigned long DWORD_PTR;
#endif

#ifndef _KEX_WAITORTIMERCALLBACK_DEFINED
#define _KEX_WAITORTIMERCALLBACK_DEFINED
typedef void (__stdcall *WAITORTIMERCALLBACK)(void*, unsigned char);
#endif

/* Handles used in generated apilist headers before windows.h is parsed. */
#ifndef _KEX_MONITOR_HANDLE_DEFINED
#define _KEX_MONITOR_HANDLE_DEFINED
typedef struct HMONITOR__ *HMONITOR;
typedef void* HDEVNOTIFY;
struct tagMONITORINFO;
typedef struct tagMONITORINFO *LPMONITORINFO;
#endif

/* PSDK 2003 constants missing from VC98 headers. */
#ifndef WT_EXECUTEDEFAULT
#define WT_EXECUTEDEFAULT             0x00000000
#define WT_EXECUTEINIOTHREAD          0x00000001
#define WT_EXECUTEINUITHREAD          0x00000002
#define WT_EXECUTEINWAITTHREAD        0x00000004
#define WT_EXECUTEONLYONCE            0x00000008
#define WT_EXECUTELONGFUNCTION        0x00000010
#define WT_EXECUTEINTIMERTHREAD       0x00000020
#define WT_EXECUTEINPERSISTENTTHREAD  0x00000080
#define WT_TRANSFER_IMPERSONATION     0x00000100
#endif

#ifndef TTS_BALLOON
#define TTS_BALLOON 0x40
#endif
#ifndef ICC_LINK_CLASS
#define ICC_LINK_CLASS 0x00008000
#endif

#ifndef _KEX_CALENDAR_API_DEFINED
#define _KEX_CALENDAR_API_DEFINED
int __stdcall GetCalendarInfoA(unsigned long Locale, unsigned long Calendar,
	unsigned long CalType, char* lpCalData, int cchData, unsigned long* lpValue);
int __stdcall GetCalendarInfoW(unsigned long Locale, unsigned long Calendar,
	unsigned long CalType, unsigned short* lpCalData, int cchData, unsigned long* lpValue);
int __stdcall SetCalendarInfoA(unsigned long Locale, unsigned long Calendar,
	unsigned long CalType, const char* lpCalData);
int __stdcall SetCalendarInfoW(unsigned long Locale, unsigned long Calendar,
	unsigned long CalType, const unsigned short* lpCalData);
#endif


#if defined(_MSC_VER) && _MSC_VER < 1201

/* MSVC 6.0 for-loop workaround. */
#define for if (0); else for

/* disable "identifier was truncated to '255' characters in the debug information" */
#pragma warning(disable:4786)

#endif /* MSVC 6.0 quirks */

#endif
