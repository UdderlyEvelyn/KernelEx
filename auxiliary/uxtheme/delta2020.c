/*
 *  uxtheme additions from jumper KernelEx 2020 aux update.
 *  Derived from Ghidra decompilation of updates/jumper/2020-05-15/uxtheme.dll.
 *  This file is part of KernelEx source code; GPL-2.0 licensed.
 */

#include <windows.h>
#include <stddef.h>

#ifndef E_NOTIMPL
#define E_NOTIMPL        0x80004001L
#endif
#ifndef E_HANDLE
#define E_HANDLE         0x80070006L
#endif
#ifndef S_OK
#define S_OK             0L
#endif
#define KEX_E_NOTFOUND   0x80070490L /* HRESULT_FROM_WIN32(ERROR_NOT_FOUND) */

/* Minimal type definitions matching the 2020 uxtheme exports. */
typedef void *HTHEME;
typedef void *HPAINTBUFFER;
typedef int BP_BUFFERFORMAT;
typedef void *BP_PAINTPARAMS;
typedef int THEMESIZE;

static void kex_theme_name(LPWSTR dst, int cch)
{
	int i, n = (cch > 9) ? 9 : cch;
	static const WCHAR name[] = L"KernelEx";
	if (!dst || n <= 0)
		return;
	for (i = 0; i < n; i++)
		dst[i] = name[i];
	dst[n - 1] = 0;
}

/* Canonical E_NOTIMPL stubs (used as alias targets in uxtheme.def). */
HRESULT WINAPI BeginBufferedPaint(HDC hdcTarget, RECT *prcTarget,
	BP_BUFFERFORMAT dwFormat, BP_PAINTPARAMS *pPaintParams, HDC *phdc)
{
	return E_NOTIMPL;
}

HRESULT WINAPI BufferedPaintInit(void)
{
	return E_NOTIMPL;
}

HRESULT WINAPI EndBufferedPaint(HPAINTBUFFER hBufferedPaint, BOOL fUpdateTarget)
{
	return E_NOTIMPL;
}

HRESULT WINAPI ThemeInitApiHook(void)
{
	return E_NOTIMPL;
}

HRESULT WINAPI OpenThemeDataEx(HWND hwnd, LPCWSTR pszSubAppName, LPCWSTR pszSubIdList)
{
	return E_NOTIMPL;
}

HRESULT WINAPI DrawThemeBackgroundEx(HTHEME hTheme, int iPartId, int iStateId,
	int iPropId, LPWSTR pszThemeFileName, int cchMaxBuffChars)
{
	return E_NOTIMPL;
}

HRESULT WINAPI EnableTheming(BOOL fEnable)
{
	return E_NOTIMPL;
}

HRESULT WINAPI GetThemeTextExtent(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	LPCWSTR pszText, int cchCharCount, DWORD dwTextFlags, LPCRECT pBoundingRect,
	LPRECT pExtentRect)
{
	return E_NOTIMPL;
}

/* Real behavior ported from the 2020 binary decompilation. */
HRESULT WINAPI CloseThemeData(HTHEME hTheme)
{
	return S_OK;
}

HRESULT WINAPI DrawThemeBackground(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	LPCRECT pRect, LPCRECT pClipRect)
{
	HBRUSH hbr = CreateSolidBrush(0x00ff00ff);
	FillRect(hdc, pRect, hbr);
	DeleteObject(hbr);
	return S_OK;
}

HRESULT WINAPI DrawThemeText(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	LPCWSTR pszText, int cchText, DWORD dwTextFlags, DWORD dwTextFlags2, LPCRECT pRect)
{
	return DrawTextW(hdc, pszText, cchText, (LPRECT)pRect, dwTextFlags) ? S_OK : E_NOTIMPL;
}

HRESULT WINAPI EnableThemeDialogTexture(HWND hwnd, DWORD dwFlags)
{
	return S_OK;
}

HRESULT WINAPI GetCurrentThemeName(LPWSTR pszThemeFileName, int cchMaxNameChars,
	LPWSTR pszColorBuff, int cchMaxColorChars, LPWSTR pszSizeBuff, int cchMaxSizeChars)
{
	kex_theme_name(pszThemeFileName, cchMaxNameChars);
	kex_theme_name(pszColorBuff, cchMaxColorChars);
	kex_theme_name(pszSizeBuff, cchMaxSizeChars);
	return S_OK;
}

HRESULT WINAPI GetThemeBackgroundContentRect(HTHEME hTheme, HDC hdc, int iPartId,
	int iStateId, LPCRECT pBoundingRect, LPRECT pContentRect)
{
	*pContentRect = *pBoundingRect;
	return S_OK;
}

HRESULT WINAPI GetThemeColor(HTHEME hTheme, int iPartId, int iStateId, int iPropId,
	COLORREF *pColor)
{
	*pColor = 0xffffff;
	return S_OK;
}

static int CALLBACK kex_enum_font_proc(const LOGFONTA *lf, const TEXTMETRICA *tm,
	DWORD dwFontType, LPARAM lParam)
{
	LOGFONTW *out = (LOGFONTW *)lParam;
	int i;
	if (!lf || !out)
		return 0;
	CopyMemory(out, lf, offsetof(LOGFONTA, lfFaceName));
	MultiByteToWideChar(CP_ACP, 0, lf->lfFaceName, -1, out->lfFaceName, LF_FACESIZE);
	for (i = 0; i < LF_FACESIZE; i++)
		if (lf->lfFaceName[i] == 0)
			break;
	return 0;
}

HRESULT WINAPI GetThemeFont(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	int iPropId, LOGFONTW *pFont)
{
	if (!hdc)
		return KEX_E_NOTFOUND;
	EnumFontsA(hdc, NULL, kex_enum_font_proc, (LPARAM)pFont);
	return S_OK;
}

HRESULT WINAPI GetThemePartSize(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	LPCRECT prc, THEMESIZE eSize, SIZE *psz)
{
	psz->cx = 1;
	psz->cy = 1;
	return S_OK;
}

HRESULT WINAPI GetThemeTextMetrics(HTHEME hTheme, HDC hdc, int iPartId, int iStateId,
	TEXTMETRICW *ptm)
{
	if (!hdc)
		return 1;
	return GetTextMetricsA(hdc, (LPTEXTMETRICA)ptm) ? 0 : 1;
}
