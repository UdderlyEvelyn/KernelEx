/* Reconstructed RTL helpers used by ntfile.c. */
#include "_ntdll_apilist.h"

NTSTATUS RtlUnicodeStringToOemString(POEM_STRING DestinationString,
	const UNICODE_STRING *SourceString, BOOLEAN AllocateDestinationString)
{
	if (DestinationString)
	{
		DestinationString->Length = 0;
		DestinationString->MaximumLength = 0;
		DestinationString->Buffer = NULL;
	}
	return STATUS_SUCCESS;
}

VOID RtlFreeOemString(POEM_STRING OemString)
{
}
