/*
 * Minimal native NT type declarations for the Kex22 ntdll apilist.
 * The VC6-compatible Platform SDK does not ship DDK headers, and the
 * Windows 98 DDK WDM.H conflicts with the SDK windows.h, so only the
 * types needed by the generated declarations are reproduced here.
 * Defining _NTDEF_ prevents the SDK's ntsecapi.h from redefining them.
 */

#ifndef __KEX_NTDDK_MINI_H
#define __KEX_NTDDK_MINI_H

#ifndef _NTDEF_
#define _NTDEF_
#endif

#ifndef _KEX_NTSTATUS_T
#define _KEX_NTSTATUS_T
typedef LONG NTSTATUS, *PNTSTATUS;
#endif

typedef struct _STRING {
	USHORT Length;
	USHORT MaximumLength;
	PCHAR Buffer;
} STRING, *PSTRING;
typedef STRING ANSI_STRING, *PANSI_STRING;
typedef STRING OEM_STRING, *POEM_STRING;
typedef const char* PCSZ;

typedef struct _UNICODE_STRING {
	USHORT Length;
	USHORT MaximumLength;
	PWSTR Buffer;
} UNICODE_STRING, *PUNICODE_STRING;

typedef struct _OBJECT_ATTRIBUTES {
	ULONG Length;
	HANDLE RootDirectory;
	PUNICODE_STRING ObjectName;
	ULONG Attributes;
	PVOID SecurityDescriptor;
	PVOID SecurityQualityOfService;
} OBJECT_ATTRIBUTES, *POBJECT_ATTRIBUTES;

typedef struct _IO_STATUS_BLOCK {
	union {
		NTSTATUS Status;
		PVOID Pointer;
	};
	ULONG_PTR Information;
} IO_STATUS_BLOCK, *PIO_STATUS_BLOCK;

typedef enum _SECTION_INFORMATION_CLASS {
	SectionBasicInformation,
	SectionImageInformation
} SECTION_INFORMATION_CLASS;

typedef struct _CLIENT_ID {
	HANDLE UniqueProcess;
	HANDLE UniqueThread;
	DWORD UniqueProcessId;
	DWORD UniqueThreadId;
} CLIENT_ID, *PCLIENT_ID;

typedef struct _INITIAL_TEB {
	PVOID StackBase;
	PVOID StackLimit;
	PVOID StackCommit;
	PVOID StackCommitMax;
	PVOID StackReserved;
} INITIAL_TEB, *PINITIAL_TEB;

typedef struct _RTL_BITMAP {
	ULONG SizeOfBitMap;
	PULONG Buffer;
} RTL_BITMAP, *PRTL_BITMAP;

typedef enum _SHUTDOWN_ACTION {
	ShutdownNoReboot,
	ShutdownReboot,
	ShutdownPowerOff
} SHUTDOWN_ACTION;

typedef enum _EVENT_TYPE {
	NotificationEvent,
	SynchronizationEvent
} EVENT_TYPE;

typedef struct _SECTION_BASIC_INFORMATION {
	PVOID BaseAddress;
	ULONG SectionAttributes;
	SIZE_T VirtualSize;
	SIZE_T RawSize;
} SECTION_BASIC_INFORMATION, *PSECTION_BASIC_INFORMATION;

typedef struct _SECTION_IMAGE_INFORMATION {
	PVOID EntryPoint;
	ULONG StackZeroBits;
	ULONG StackReserved;
	ULONG StackCommit;
	USHORT ImageSubsystem;
	USHORT SubSystemType;
	USHORT SubSystemVersionLow;
	USHORT SubSystemVersionHigh;
	ULONG Unknown1;
	ULONG ImageCharacteristics;
	USHORT Machine;
	BOOLEAN ImageContainsCode;
	USHORT DllCharacteristics;
	USHORT SubSystemMajorVersion;
	USHORT SubSystemMinorVersion;
} SECTION_IMAGE_INFORMATION, *PSECTION_IMAGE_INFORMATION;

NTSTATUS RtlUnicodeStringToOemString(POEM_STRING DestinationString,
	const UNICODE_STRING *SourceString, BOOLEAN AllocateDestinationString);
VOID RtlFreeOemString(POEM_STRING OemString);

#define SEC_LARGE_PAGES 0x80000000L

typedef enum _HARDERROR_RESPONSE_OPTION {
	OptionAbortRetryIgnore = 0,
	OptionOk = 1,
	OptionOkCancel = 2,
	OptionRetryCancel = 3,
	OptionYesNo = 4,
	OptionYesNoCancel = 5,
	OptionShutdownSystem = 6,
	OptionOkNoWait = 7,
	OptionCancelTryContinue = 8
} HARDERROR_RESPONSE_OPTION;

DWORD Win32RaiseHardError(LPCSTR lpMessage, LPCSTR lpTitle, UINT uType, BOOL fWait);

typedef enum _KEY_VALUE_INFORMATION_CLASS {
	KeyValueBasicInformation,
	KeyValueFullInformation,
	KeyValuePartialInformation,
	KeyValueFullInformationAlign64,
	KeyValuePartialInformationAlign64,
	MaxKeyValueInfoClass
} KEY_VALUE_INFORMATION_CLASS;

typedef OBJECT_ATTRIBUTES LSA_OBJECT_ATTRIBUTES, *PLSA_OBJECT_ATTRIBUTES;

typedef struct _KEY_VALUE_BASIC_INFORMATION {
	ULONG TitleIndex;
	ULONG Type;
	ULONG NameLength;
	WCHAR Name[1];
} KEY_VALUE_BASIC_INFORMATION, *PKEY_VALUE_BASIC_INFORMATION;

typedef struct _KEY_VALUE_FULL_INFORMATION {
	ULONG TitleIndex;
	ULONG Type;
	ULONG DataOffset;
	ULONG DataLength;
	ULONG NameLength;
	WCHAR Name[1];
} KEY_VALUE_FULL_INFORMATION, *PKEY_VALUE_FULL_INFORMATION;

typedef struct _KEY_VALUE_PARTIAL_INFORMATION {
	ULONG TitleIndex;
	ULONG Type;
	ULONG DataLength;
	UCHAR Data[1];
} KEY_VALUE_PARTIAL_INFORMATION, *PKEY_VALUE_PARTIAL_INFORMATION;

#endif /* __KEX_NTDDK_MINI_H */
