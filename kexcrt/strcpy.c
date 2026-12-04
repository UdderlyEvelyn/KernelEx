/*
 * strcpy.c
 *
 * strcpy()
 */

#include <windows.h>
#include <string.h>

char *strcpy(char *dst, const char *src)
{
	char *q = dst;
	const char *p = src;
	char ch;

	if (!dst) {
        static char sz1k[1024];
        char** pStack= &dst - 1; //starting at return address
        int i, c= wsprintf (sz1k, "Stack dump: \n");
        for (i= 0; i<64; i++)
          c += wsprintf (sz1k+c, (i&7)==7? "%08x\r\n": "%08x ", pStack[i]);
        wsprintf (sz1k+c, "\nCopy to clipboard?");
        if (IDYES==MessageBox (0, sz1k, "strcpy (NULL, ...)", MB_YESNO | MB_ICONSTOP)) do {
            HGLOBAL hCopy;
            if (!OpenClipboard(NULL)) break;
            EmptyClipboard();
            hCopy = GlobalAlloc(GMEM_DDESHARE, 4096);
            if (!hCopy) { CloseClipboard(); break; }
            lstrcpy (GlobalLock(hCopy), sz1k);
            GlobalUnlock (hCopy);
            SetClipboardData (CF_OEMTEXT, hCopy);
            CloseClipboard();
        } while (0);
    } // then crash!

    do {
		*q++ = ch = *p++;
	} while (ch);

	return dst;
}
