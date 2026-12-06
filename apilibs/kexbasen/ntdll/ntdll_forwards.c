/*
 *  KernelEx
 *  Copyright (C) 2015 jumper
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

#include "delayload.h"

FORWARD_TO(_chkstk, Mmutilse, _chkstk);

FORWARD_TO_MSVCRT(_alloca_probe);
FORWARD_TO_MSVCRT(_ftol);
FORWARD_TO_MSVCRT(_itoa);
FORWARD_TO_MSVCRT(_itoa_s);
FORWARD_TO_MSVCRT(_snprintf);
FORWARD_TO_MSVCRT(_snwprintf);
FORWARD_TO_MSVCRT(_strcmpi);
FORWARD_TO_MSVCRT(_stricmp);
FORWARD_TO_MSVCRT(_strnicmp);
FORWARD_TO_MSVCRT(_strupr);
FORWARD_TO_MSVCRT(_vscwprintf);
FORWARD_TO_MSVCRT(_vsnprintf);
FORWARD_TO_MSVCRT(_vsnwprintf);
FORWARD_TO_MSVCRT(_wcsicmp);
FORWARD_TO_MSVCRT(_wcslwr);
FORWARD_TO_MSVCRT(_wcsnicmp);
FORWARD_TO_MSVCRT(_wcsupr);
FORWARD_TO_MSVCRT(_wtoi);
FORWARD_TO_MSVCRT(abs);
FORWARD_TO_MSVCRT(atoi);
FORWARD_TO_MSVCRT(atol);
FORWARD_TO_MSVCRT(bsearch);
FORWARD_TO_MSVCRT(isalnum);
FORWARD_TO_MSVCRT(isalpha);
FORWARD_TO_MSVCRT(isdigit);
FORWARD_TO_MSVCRT(islower);
FORWARD_TO_MSVCRT(iswctype);
FORWARD_TO_MSVCRT(labs);
FORWARD_TO_MSVCRT(memchr);
FORWARD_TO_MSVCRT(memcmp);
FORWARD_TO_MSVCRT(memcpy);
FORWARD_TO_MSVCRT(memmove);
FORWARD_TO_MSVCRT(memset);
FORWARD_TO_MSVCRT(pow);
FORWARD_TO_MSVCRT(qsort);
FORWARD_TO_MSVCRT(sprintf);
FORWARD_TO_MSVCRT(sqrt);
FORWARD_TO_MSVCRT(sscanf);
FORWARD_TO_MSVCRT(strcat);
FORWARD_TO_MSVCRT(strchr);
FORWARD_TO_MSVCRT(strcmp);
FORWARD_TO_MSVCRT(strcpy);
FORWARD_TO_MSVCRT(strcpy_s);
FORWARD_TO_MSVCRT(strcspn);
FORWARD_TO_MSVCRT(strlen);
FORWARD_TO_MSVCRT(strncat);
FORWARD_TO_MSVCRT(strncmp);
FORWARD_TO_MSVCRT(strncpy);
FORWARD_TO_MSVCRT(strpbrk);
FORWARD_TO_MSVCRT(strrchr);
FORWARD_TO_MSVCRT(strspn);
FORWARD_TO_MSVCRT(strstr);
FORWARD_TO_MSVCRT(strtol);
FORWARD_TO_MSVCRT(strtoul);
FORWARD_TO_MSVCRT(swprintf);
FORWARD_TO_MSVCRT(tolower);
FORWARD_TO_MSVCRT(toupper);
FORWARD_TO_MSVCRT(towlower);
FORWARD_TO_MSVCRT(towupper);
FORWARD_TO_MSVCRT(vsprintf);
FORWARD_TO_MSVCRT(wcscat);
FORWARD_TO_MSVCRT(wcscat_s);
FORWARD_TO_MSVCRT(wcschr);
FORWARD_TO_MSVCRT(wcscmp);
FORWARD_TO_MSVCRT(wcscpy);
FORWARD_TO_MSVCRT(wcscpy_s);
FORWARD_TO_MSVCRT(wcslen);
FORWARD_TO_MSVCRT(wcsncat);
FORWARD_TO_MSVCRT(wcsncmp);
FORWARD_TO_MSVCRT(wcsncpy);
FORWARD_TO_MSVCRT(wcsnlen);
FORWARD_TO_MSVCRT(wcspbrk);
FORWARD_TO_MSVCRT(wcsrchr);
FORWARD_TO_MSVCRT(wcsspn);
FORWARD_TO_MSVCRT(wcsstr);
FORWARD_TO_MSVCRT(wcstol);
FORWARD_TO_MSVCRT(wcstoul);

FORWARD_TO_MSVCRT(_atoi64);
FORWARD_TO_MSVCRT(_itow);
FORWARD_TO_MSVCRT(_ltoa);
FORWARD_TO_MSVCRT(_ltow);
FORWARD_TO_MSVCRT(_memccpy);
FORWARD_TO_MSVCRT(_memicmp);
FORWARD_TO_MSVCRT(_splitpath);
FORWARD_TO_MSVCRT(_strlwr);
FORWARD_TO_MSVCRT(_tolower);
FORWARD_TO_MSVCRT(_toupper);
FORWARD_TO_MSVCRT(_ultoa);
FORWARD_TO_MSVCRT(_ultow);
FORWARD_TO_MSVCRT(_wtoi64);
FORWARD_TO_MSVCRT(_wtol);
FORWARD_TO_MSVCRT(atan);
FORWARD_TO_MSVCRT(ceil);
FORWARD_TO_MSVCRT(cos);
FORWARD_TO_MSVCRT(fabs);
FORWARD_TO_MSVCRT(floor);
FORWARD_TO(isascii, Msvcrt, __isascii);
FORWARD_TO_MSVCRT(iscntrl);
FORWARD_TO_MSVCRT(isgraph);
FORWARD_TO_MSVCRT(ispunct);
FORWARD_TO_MSVCRT(isspace);
FORWARD_TO_MSVCRT(isupper);
FORWARD_TO_MSVCRT(isxdigit);
FORWARD_TO_MSVCRT(log);
FORWARD_TO_MSVCRT(mbstowcs);
FORWARD_TO_MSVCRT(memccpy);
FORWARD_TO_MSVCRT(sin);
FORWARD_TO_MSVCRT(strcmpi);
FORWARD_TO_MSVCRT(strdup);
FORWARD_TO_MSVCRT(strnicmp);
FORWARD_TO_MSVCRT(strtok);
FORWARD_TO_MSVCRT(strupr);
FORWARD_TO_MSVCRT(tan);
FORWARD_TO_MSVCRT(wcscspn);
FORWARD_TO_MSVCRT(wcstombs);
