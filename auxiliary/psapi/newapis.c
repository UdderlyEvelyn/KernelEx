/*
 *  psapi new APIs (jumper KernelEx 2020 aux update)
 *  Derived from Ghidra decompilation of updates/jumper/2020-05-15/psapi.dll.
 *
 *  This file is part of KernelEx source code and is GPL-2.0 licensed.
 */

#include <windows.h>

typedef struct _KEX_MODULEINFO {
	LPVOID lpBaseOfDll;
	DWORD SizeOfImage;
	LPVOID EntryPoint;
} KEX_MODULEINFO, *LPKEX_MODULEINFO;

BOOL WINAPI EnumDeviceDrivers(HANDLE hProcess, PVOID pv, DWORD cb)
{
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

BOOL WINAPI EnumProcessModulesEx(HANDLE hProcess, HMODULE *lphModule, DWORD cb,
	LPDWORD lpcbNeeded, DWORD dwFilterFlag)
{
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return FALSE;
}

DWORD WINAPI GetMappedFileNameA(HANDLE hProcess, LPVOID lpv, LPSTR lpFilename, DWORD nSize)
{
	SetLastError(ERROR_CALL_NOT_IMPLEMENTED);
	return 0;
}

/* GetModuleInformation: read the PE header from the target module and report
 * base/size/entry point (matches 2020 psapi.dll decompilation). */
BOOL WINAPI GetModuleInformation(HANDLE hProcess, HMODULE hModule,
	LPKEX_MODULEINFO lpmodinfo, DWORD cb)
{
	BYTE buf[0x1000];
	IMAGE_DOS_HEADER *dos;
	IMAGE_NT_HEADERS *nt;

	if (cb < sizeof(KEX_MODULEINFO))
	{
		SetLastError(ERROR_INVALID_PARAMETER);
		return FALSE;
	}
	if (!ReadProcessMemory(hProcess, hModule, buf, sizeof(buf), NULL))
		return FALSE;

	dos = (IMAGE_DOS_HEADER *)buf;
	nt = (IMAGE_NT_HEADERS *)(buf + dos->e_lfanew);
	if (dos->e_magic == IMAGE_DOS_SIGNATURE && dos->e_lfanew < 0xe10 &&
		nt->Signature == IMAGE_NT_SIGNATURE)
	{
		lpmodinfo->lpBaseOfDll = (LPVOID)hModule;
		lpmodinfo->SizeOfImage = nt->OptionalHeader.SizeOfImage;
		lpmodinfo->EntryPoint = (LPVOID)((DWORD)hModule +
			nt->OptionalHeader.AddressOfEntryPoint);
		return TRUE;
	}
	SetLastError(ERROR_MOD_NOT_FOUND);
	return FALSE;
}
