/*
 *  KernelEx
 *  Copyright (C) 2013, Ley0k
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

#include "_ntdll_apilist.h"
#include "stdint.h"

static inline int digitval(int ch)
{
	if (ch >= '0' && ch <= '9') {
		return ch - '0';
	} else if (ch >= 'A' && ch <= 'Z') {
		return ch - 'A' + 10;
	} else if (ch >= 'a' && ch <= 'z') {
		return ch - 'a' + 10;
	} else {
		return -1;
	}
}

uintmax_t strntoumax(const char *nptr, char **endptr, int base, size_t n)
{
	int minus = 0;
	uintmax_t v = 0;
	int d;

	while (n && ((unsigned char)*nptr == ' ' ||
	            ((unsigned char)*nptr >= 0x09 && (unsigned char)*nptr <= 0x0d))) {
		nptr++;
		n--;
	}

	/* Single optional + or - */
	if (n) {
		char c = *nptr;
		if (c == '-' || c == '+') {
			minus = (c == '-');
			nptr++;
			n--;
		}
	}

	if (base == 0) {
		if (n >= 2 && nptr[0] == '0' &&
		    (nptr[1] == 'x' || nptr[1] == 'X')) {
			n -= 2;
			nptr += 2;
			base = 16;
		} else if (n >= 1 && nptr[0] == '0') {
			n--;
			nptr++;
			base = 8;
		} else {
			base = 10;
		}
	} else if (base == 16) {
		if (n >= 2 && nptr[0] == '0' &&
		    (nptr[1] == 'x' || nptr[1] == 'X')) {
			n -= 2;
			nptr += 2;
		}
	}

	while (n && (d = digitval(*nptr)) >= 0 && d < base) {
		v = v * base + d;
		n--;
		nptr++;
	}

	if (endptr)
		*endptr = (char *)nptr;

	return minus ? -(long)v : v;
}

__declspec(naked) void _chkstk(void)
{
__asm {
		push    ecx
		cmp     eax, 1000h
		lea     ecx, [esp+4+4]
		jb      short _below

_loop:
		sub     ecx, 1000h
		sub     eax, 1000h
		test    [ecx], eax
		cmp     eax, 1000h
		jnb     short _loop

_below:
		sub     ecx, eax
		mov     eax, esp
		test    [ecx], eax
		mov     esp, ecx
		mov     ecx, [eax]
		mov     eax, [eax+4]
		push    eax
		retn
	}
}
int atoi_NT(const char *nptr)
{
	return (int)strntoumax(nptr, (char **)NULL, 10, ~(size_t) 0);
}

int atol_NT(const char *nptr)
{
	return (long)strntoumax(nptr, (char **)NULL, 10, ~(size_t) 0);
}

