/* Fallback definitions for Kex22 Core APIs missing from the 4.5.2-era
 * KernelEx core source. Built into the apilibs until core is updated. */
#define KEXCORE_EXPORTS
#include "kexcoresdk.h"
#include <stdio.h>

PVOID kexAllocObject(size_t size)
{
	return HeapAlloc(GetProcessHeap(), 0, size);
}

VOID kexFreeObject(PVOID Object)
{
	if (Object) HeapFree(GetProcessHeap(), 0, Object);
}

HANDLE kexAllocHandle(PVOID TargetProcess, PVOID Object, DWORD dwDesiredAccess)
{
	return NULL;
}

BOOL kexDereferenceObject(PVOID Object)
{
	return TRUE;
}

PVOID kexGetHandleObject(HANDLE hHandle, WORD ObjectType, DWORD dwFlags)
{
	return NULL;
}

VOID kexGrabWin16Lock()
{
}

VOID kexReleaseWin16Lock()
{
}

PVOID kexGetProcess(DWORD dwProcessId)
{
	return NULL;
}

PVOID kexGetThread(DWORD dwThreadId)
{
	return NULL;
}

VOID kexGrabLocks()
{
}

VOID kexReleaseLocks()
{
}

PTDB98 kexCreateRemoteThread(PPDB98 Process, SIZE_T dwStackSize,
	LPTHREAD_START_ROUTINE lpStartAddress, LPVOID lpParameter, DWORD dwCreationFlags)
{
	return NULL;
}

BOOL kexFindObjectHandle(PVOID Process, PVOID Object, WORD ObjectType, PHANDLE Handle)
{
	if (Handle) *Handle = NULL;
	return FALSE;
}

BOOL kexEnumProcesses(DWORD *pProcessIds, DWORD cb, DWORD *pBytesReturned)
{
	if (pBytesReturned) *pBytesReturned = 0;
	return FALSE;
}

BOOL kexEnumThreads(DWORD dwProcessId, DWORD *pThreadIds, DWORD cb, DWORD *pBytesReturned)
{
	if (pBytesReturned) *pBytesReturned = 0;
	return FALSE;
}

DWORD kexGetHandleAccess(HANDLE hHandle)
{
	return 0;
}

BOOL kexGetProcessName(DWORD dwProcessId, char *buffer)
{
	if (buffer) buffer[0] = 0;
	return FALSE;
}

HANDLE kexOpenObjectByName(LPCSTR lpName, WORD ObjectType, DWORD dwDesiredAccess)
{
	return INVALID_HANDLE_VALUE;
}

UINT kexErrorCodeToString(ULONG ErrorCode, LPSTR lpBuffer)
{
	char tmp[32];
	wsprintfA(tmp, "%lu", ErrorCode);
	if (!lpBuffer) return 0;
	lstrcpyA(lpBuffer, tmp);
	return lstrlenA(tmp);
}

void kexDbgDumpConfigurations(void) {}
void kexDbgDumpImtes(void) {}
void kexDbgDumpAppSettings(void) {}
