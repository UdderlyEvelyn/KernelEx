/*
 *  KernelEx
 *  Copyright (C) 2008, Xeno86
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

#ifndef __COMMON_H
#define __COMMON_H

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <malloc.h>
#include "kexcoresdk.h"
#include "kstructs.h"

#ifndef _KEX_COMMON_UINT16_DEFINED
#define _KEX_COMMON_UINT16_DEFINED
typedef unsigned short UINT16;
#endif

#include "k32ord.h"

#ifdef __cplusplus
extern "C" {
#endif

void* __cdecl recalloc(void* ptr, size_t size);

typedef int __stdcall STUB(void);
#ifndef _KEX_FWDPROC_DEFINED
#define _KEX_FWDPROC_DEFINED
typedef int __stdcall FWDPROC(void);
#endif

#define FASTCALL __fastcall

extern int acp_mcs;
BOOL common_init(void);
char* file_fixWprefix(char* in);
void fatal_error(const char* msg);

size_t lstrlenAnull(LPCSTR s);
size_t lstrlenWnull(LPCWSTR s);

BOOL WINAPI IsBadUnicodeStringPtr(LPCWSTR lpsz, UINT_PTR ucchMax);
VOID FASTCALL CallRing0(DWORD ProcAddress, PVOID lParam);

#ifdef __cplusplus
};
#endif

/* Jumper KEX22/Core Updates line error constants (2015-03-05 changelog; provenance:
 * MSFN topic 173233 / malwarewatch archived update packages). */
#ifndef ERROR_NS
#define ERROR_NS              50L
#endif
#ifndef ERROR_NI
#define ERROR_NI             120L
#endif
#ifndef HRESULT_NI
#define HRESULT_NI    0x80004001L
#endif
#ifndef STATUS_NI
#define STATUS_NI     0xC0000002L
#endif

/* Jumper Kex22 stub families. CommonUnimpStub (KERNEL32 ordinal 17) takes the
 * return value in EAX, the argument-word count in CL and the last-error value
 * in DL. The DS: prefix is the legacy import+delay stub form; ES: is the newer
 * import-only form. The compiler builds here use the MSVC branches. */

#ifdef __GNUC__
#define UNIMPL_FUNC(name,params) \
	__asm__( ".text\n" \
			 ".globl _" #name "_stub@0\n" \
			 "_" #name "_stub@0:\n\t" \
			 "xor %eax, %eax\n\t" \
			 "movb $" #params ", %cl\n\t" \
			 "jmp _CommonUnimpStub@0\n\t" \
	)
#else
#define UNIMPL_FUNC(name,params) \
	int __declspec(naked) __stdcall name##_stub() \
	{ \
		__asm xor eax,eax \
		__asm mov cl, params \
		__asm jmp dword ptr [CommonUnimpStub] \
	}
#endif

/* Zero return, default ERROR_NI. */
#define sUNIMPL_FUNC(name,params) \
	int __declspec(naked) __stdcall name##_stub() \
	{ \
		__asm xor eax,eax \
		__asm mov cl, params \
		__asm mov dl, ERROR_NI \
		__asm jmp dword ptr [CommonUnimpStub] \
	}

/* Zero return, caller-specified last error. */
#define seUNIMPL_FUNC(name,params,error) \
	int __declspec(naked) __stdcall name##_stub() \
	{ \
		__asm xor eax,eax \
		__asm mov cl, params \
		__asm mov dl, error \
		__asm jmp dword ptr [CommonUnimpStub] \
	}

/* Caller-specified return value, no last-error change. */
#define rsUNIMPL_FUNC(name,ret,params) \
	int __declspec(naked) __stdcall name##_stub() \
	{ \
		__asm mov eax, ret \
		__asm mov cl, params \
		__asm jmp dword ptr [CommonUnimpStub] \
	}

/* Caller-specified return value and last error. */
#define rseUNIMPL_FUNC(name,ret,params,error) \
	int __declspec(naked) __stdcall name##_stub() \
	{ \
		__asm mov eax, ret \
		__asm mov cl, params \
		__asm mov dl, error \
		__asm jmp dword ptr [CommonUnimpStub] \
	}

/* Import-only (ES:) aliases used by later Kex22 stub modules. */
#define se_UNIMPL_FUNC(name,params,error)  seUNIMPL_FUNC(name,params,error)
#define rs_UNIMPL_FUNC(name,ret,params)    rsUNIMPL_FUNC(name,ret,params)
#define rse_UNIMPL_FUNC(name,ret,params,error) rseUNIMPL_FUNC(name,ret,params,error)
#define s_UNIMPL_FUNC(name,params)         sUNIMPL_FUNC(name,params)

#define AtoW(str, bsize) MultiByteToWideChar(CP_ACP, 0, (LPCSTR)str##A, -1, (LPWSTR)str##W, bsize)
#define WtoA(str, bsize) WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)str##W, -1, (LPSTR)str##A, bsize, NULL, NULL)

#define _ALLOC_WtoA(str) \
	const WCHAR* p; \
	int c; \
	for (p = str##W ; *p ; p++); \
	c = p - str##W + 1; \
	c *= acp_mcs; \
	str##A = (char*) alloca(c); \
	WtoA(str, c)
	

#define ALLOC_WtoA(str) \
	char* str##A; \
	if (str##W) \
	{ \
		_ALLOC_WtoA(str); \
	} \
	else str##A = NULL

#define ALLOC_A(str, cnt) \
	char* str##A = str##W ? ((char*) alloca(cnt)) : NULL

#define ABUFtoW(str, inbsize, outbsize) \
	MultiByteToWideChar(CP_ACP, 0, str##A, inbsize, str##W, outbsize)

#define file_GetCP() \
	UINT file_CP = AreFileApisANSI() ? CP_ACP : CP_OEMCP
#define file_AtoW(str, bsize) MultiByteToWideChar(file_CP, 0, str##A, -1, str##W, bsize)
#define file_WtoA(str, bsize) WideCharToMultiByte(file_CP, 0, str##W, -1, str##A, bsize, "_", NULL); \
	str##A = file_fixWprefix(str##A)

#define file_ALLOC_WtoA(str) \
	char* str##A; \
	if (str##W) \
	{ \
		const WCHAR* p; \
		int c; \
		for (p = str##W ; *p ; p++); \
		c = p - str##W + 1; \
		c *= acp_mcs; \
		str##A = (char*) alloca(c); \
		file_WtoA(str, c); \
	} \
	else str##A = NULL

#define file_ABUFtoW(str, cntsrc, bsize) \
	MultiByteToWideChar(file_CP, 0, str##A, cntsrc, str##W, bsize)

//In macros: convert A<->W on stack
#define STACK_WtoA(strW,strA) \
	{ \
		strA = (LPSTR)strW; \
		if (HIWORD(strW)) \
		{ \
			int c = lstrlenWnull((LPCWSTR)strW); \
			if (c) \
			{ \
				c *= 2; \
				strA = (LPSTR)alloca(c); \
				WideCharToMultiByte(CP_ACP, 0, (LPCWSTR)strW, -1, (LPSTR)strA, c, NULL, NULL); \
			} \
		} \
	}
	
#define STACK_AtoW(strA,strW) \
	{ \
		strW = (LPWSTR)strA; \
		if (HIWORD(strA)) \
		{ \
			int c = lstrlenAnull((LPCSTR)strA); \
			if (c) \
			{ \
				strW = (LPWSTR)alloca(c*sizeof(WCHAR)); \
				MultiByteToWideChar(CP_ACP, 0, (LPCSTR)strA, -1, (LPWSTR)strW, c); \
			} \
		} \
	}

#endif
