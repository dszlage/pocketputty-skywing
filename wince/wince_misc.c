/*
 * winmisc.c: miscellaneous Windows-specific things
 */

#include <stdio.h>
#include <stdlib.h>
#include "putty.h"

OSVERSIONINFO osVersion;

UINT GetWindowsDirectory(LPTSTR lpBuffer, UINT uSize)
{
	_stprintf(lpBuffer, WINCE_WIN_PATH);
	return (_tcslen(WINCE_WIN_PATH));
}

BOOL GetUserName(LPSTR lpBuffer, LPDWORD nSize)
{
	return (FALSE);
}

BOOL GetSystemTimeAdjustment(PDWORD lpTimeAdjustment,
				PDWORD lpTimeIncrement,
				PBOOL lpTimeAdjustmentDisabled)
{
	*lpTimeAdjustment = 0;
	*lpTimeIncrement = 0;
	*lpTimeAdjustmentDisabled = TRUE;

	return TRUE;
}

BOOL GetProcessTimes(HANDLE hProcess, LPFILETIME lpCreationTime,
			LPFILETIME lpExitTime, LPFILETIME lpKernelTime,
			void* lpUserTime)
{
	return TRUE;
}

LONG RegCreateKey(HKEY hKey, LPCTSTR lpSubKey, PHKEY phkResult)
{
	DWORD dwDisp;
	return (RegCreateKeyEx(hKey, lpSubKey, 0, NULL, 0, 0, NULL, phkResult, &dwDisp));
}

LONG RegOpenKey(HKEY hKey, LPCTSTR lpSubKey, PHKEY phkResult)
{
	return (RegOpenKeyEx(hKey, lpSubKey, 0, 0, phkResult));
}

LONG RegEnumKey(HKEY hKey, DWORD dwIndex, LPTSTR lpName, DWORD cchName)
{
	return (RegEnumKeyEx(hKey, dwIndex, lpName, &cchName, 0, NULL, NULL, NULL));
}

BOOL TextOut(HDC hdc, int nXStart, int nYStart, LPCWSTR lpwString, int wcbString)
{
	RECT *rect = snew(RECT);
	int result;
	
	rect->left = nXStart;
	rect->top = nYStart;
	/* Aleq: ooops! Nasty temporary workaroung */
	rect->right = 0;
	rect->bottom = 0;

	/* Aleq: Possibly DT_NOCLIP usage? */
	rect->bottom = rect->top + DrawText(hdc, lpwString, wcbString, rect, DT_CALCRECT);
	result = DrawText(hdc, lpwString, wcbString, rect, DT_LEFT);
	sfree(rect);

	return (result);
}

HFONT CreateFont(int nHeight, int nWidth, int nEscapement, int nOrientation, int fnWeight,
		DWORD fdwItalic, DWORD fdwUnderline, DWORD fdwStrikeOut, DWORD fdwCharSet,
		DWORD fdwOutputPrecision, DWORD fdwClipPrecision, DWORD fdwQuality, DWORD fdwPitchAndFamily,
		LPCSTR lpszFace)
{
	LOGFONTW lfw;
	wchar_t *wface;

	lfw.lfHeight = nHeight;
	lfw.lfWidth = nWidth;
	lfw.lfEscapement = nEscapement;
	lfw.lfOrientation = nOrientation;
	lfw.lfWeight = fnWeight;
	lfw.lfItalic = (BYTE) fdwItalic;
	lfw.lfUnderline = (BYTE) fdwUnderline;
	lfw.lfStrikeOut = (BYTE) fdwStrikeOut;
	lfw.lfCharSet = (BYTE) fdwCharSet;
	lfw.lfOutPrecision = (BYTE) fdwOutputPrecision;
	lfw.lfClipPrecision = (BYTE) fdwClipPrecision;
	lfw.lfQuality = (BYTE) fdwQuality;
	lfw.lfPitchAndFamily = (BYTE) fdwPitchAndFamily;

	wface = ansi2unicode(lpszFace);
	wcsncpy(lfw.lfFaceName, wface, wcslen(wface));
	sfree(wface);

	return (CreateFontIndirect(&lfw));
}

BOOL GetKeyboardState(PBYTE lpKeyState)
{
	int vk;

	for (vk = 0; vk <= 0xFF; vk++)
		lpKeyState[vk] = (BYTE) GetKeyState(vk);

	return TRUE;
}

int ToAsciiEx(UINT uVirtKey, UINT uScanCode, PBYTE lpKeyState, LPWORD lpChar, UINT uFlags, HKL dwhkl)
{
	return 0;
}

BOOL init_winver(void)
{
	ZeroMemory(&osVersion, sizeof(osVersion));
	osVersion.dwOSVersionInfoSize = sizeof (OSVERSIONINFO);

	return GetVersionEx ( (OSVERSIONINFO *) &osVersion);
}

BOOL get_wince_oeminfo(wchar_t *oeminfo, int bufsize)
{
	return SystemParametersInfo(SPI_GETOEMINFO, bufsize, oeminfo, FALSE);
}

BOOL get_wince_platform(wchar_t *platform, int bufsize)
{
	return SystemParametersInfo(SPI_GETPLATFORMTYPE, bufsize, platform, FALSE);
}

char *unicode2ansi(const wchar_t *source)
{
	char *result = snewn(wcslen(source) *sizeof(wchar_t) +1, char);
	wcstombs(result, source, wcslen(source) *sizeof(wchar_t) +1);
	return (result);
}

wchar_t *ansi2unicode(const char *source)
{
	wchar_t *result = snewn(strlen(source) +1, wchar_t);
	mbstowcs(result, source, strlen(source) +1);
	return (result);
} 

void platform_get_x11_auth(char *display, int *proto, unsigned char *data, int *datalen)
{
	/* We don't support this at all under Windows nor WinCE. */
}

const char platform_x11_best_transport[] = "localhost";

char *platform_get_x_display(void)
{
	return NULL;
}

Filename filename_from_str(const char *str)
{
	Filename ret;
	
	strncpy(ret.path, str, sizeof(ret.path));
	ret.path[sizeof(ret.path)-1] = '\0';

	return ret;
}

const char *filename_to_str(const Filename *fn)
{
	return fn->path;
}

int filename_equal(Filename f1, Filename f2)
{
	return !strcmp(f1.path, f2.path);
}

int filename_is_null(Filename fn)
{
	return !*fn.path;
}

char *get_username(void)
{
	DWORD namelen;
	char *user;

	namelen = 0;
	if (GetUserName(NULL, &namelen) == FALSE) {
		/*
		 * Apparently this doesn't work at least on Windows XP SP2.
		 * Thus assume a maximum of 256. It will fail again if it
		 * doesn't fit.
		 */
		namelen = 256;
	}

	user = snewn(namelen, char);
	GetUserName(user, &namelen);

	return user;
}
