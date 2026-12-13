#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <ctype.h>

#include "putty.h"
#include "ssh.h"
#include "storage.h"
#include "dialog.h"
#include "wince_aygshell.h"
#include "wince_time.h"
#include "wince_res.h"
#include <commctrl.h>
#include <commdlg.h>

#define STRSAFE_NO_DEPRECATE

#include <strsafe.h>

extern Config cfg;

#if UNDER_CE < 400
UINT WINAPI IsDlgButtonChecked(HWND hDlg, int nIDButton)
{
	return SendDlgItemMessage((hDlg), (nIDButton), BM_GETCHECK, (WPARAM)0, (LPARAM)0);
}
BOOL WINAPI CheckDlgButton(HWND hDlg, int nIDButton, UINT uCheck)
{
	return SendDlgItemMessage((hDlg), (nIDButton), BM_SETCHECK, (WPARAM)uCheck, (LPARAM)0);
}
#endif

static int CALLBACK LicenceProc(HWND hwnd, UINT msg,
				WPARAM wParam, LPARAM lParam)
{
	
	debug_level((DBG_WMSG, "\nLicenseProc Message %d(%x, %x)\n", msg, wParam, lParam));
	
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		{
		RECT rt;
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
		SHINITDLGINFO shidi;	    
		/* Create a Done button and size it. */
		shidi.dwMask = SHIDIM_FLAGS;
		shidi.dwFlags = SHIDIF_DONEBUTTON | SHIDIF_SIPDOWN | SHIDIF_SIZEDLGFULLSCREEN;
		shidi.hDlg = hwnd;
		as_SHInitDialog(&shidi);
#endif
		SetWindowText(hwnd, L"PocketPuTTy License");
		GetClientRect(hwnd, &rt);
		MoveWindow(GetDlgItem(hwnd, IDC_E_LICENCE), rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		SetDlgItemText(hwnd, IDC_E_LICENCE, 
			L"PuTTY is copyright 1997-2007 Simon Tatham.\r\n\r\n"
			L"Portions \r\ncopyright Robert de Bath, Joris van Rantwijk, "
			L"Delian Delchev, Andreas Schultz, Jeroen Massar, Wez Furlong, "
			L"Nicolas Barry, CORE SDI S.A. and Aleq Berka\r\n\r\n"
			L"Permission is hereby granted, free of charge, to any person "
			L"obtaining a copy of this software and associated documentation "
			L"files (the \"Software\"), to deal in the Software without restriction "
			L"including without limitation the rights to use, copy, modify, merge, "
			L"publish, distribute, sublicense, and/or sell copies of the Software, and "
			L"to permit persons to whom the Software is furnished to do so, subject to "
			L"the following conditions:\r\n\r\n"
			L"The above copyright notice and this permission notice shall be included in "
			L"all copies or substantial portions of the Software.\r\n\r\n"
			L"THE SOFTWARE IS PROVIDED \"AS IS\", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR "
			L"IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS "
			L"FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL SIMON TATHAM BE "
			L"LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, "
			L"TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE "
			L"OR OTHER DEALINGS IN THE SOFTWARE.");
		SendMessage(GetDlgItem(hwnd, IDC_E_LICENCE), EM_SETSEL, -1, 0);
		return FALSE;
		}
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDOK:
		case IDCANCEL:
			debug_level((DBG_WMSG, "IDOK/IDCANCEL\n"));
			EndDialog(hwnd, TRUE);
			return FALSE;
		}
		return FALSE;
	case WM_CLOSE:
		debug_level((DBG_WMSG, "WM_CLOSE\n"));
		EndDialog(hwnd, TRUE);
		return FALSE;
	}
	return FALSE;
}

static int CALLBACK AboutProc(HWND hwnd, UINT msg,
				WPARAM wParam, LPARAM lParam)
{
	debug_level((DBG_WMSG, "\nAboutProc Message %d(%x, %x)\n", msg, wParam, lParam));
	
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		{
		SYSTEM_POWER_STATUS_EX2 powerstat;
		wchar_t *wver;
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
		SHINITDLGINFO shidi;
		/* Create a Done button and size it.*/
		shidi.dwMask = SHIDIM_FLAGS;
		shidi.dwFlags = SHIDIF_DONEBUTTON | SHIDIF_SIPDOWN | SHIDIF_SIZEDLGFULLSCREEN;
		shidi.hDlg = hwnd;

		as_SHInitDialog(&shidi);
#endif
		SetWindowText(hwnd, L"About PocketPuTTy");
		SetDlgItemText(hwnd, IDA_TEXT1, L"PocketPuTTy");
		wver = ansi2unicode(ver);
		SetDlgItemText(hwnd, IDC_BUILD, wver);
		sfree(wver);

		if (GetSystemPowerStatusEx2(
			&powerstat,
			sizeof( SYSTEM_POWER_STATUS_EX2 ),
			FALSE))
		{
			wchar_t buf[ 64 ];

			StringCbPrintf(
				buf,
				sizeof( buf ),
				L"Battery capacity: %lu%%",
				powerstat.BatteryLifePercent);

			SetDlgItemText(hwnd, IDC_BATTLIFE, buf);
		}
		}
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDOK:
			debug_level((DBG_WMSG, "About - IDOK\n"));
		case IDCANCEL:
			debug_level((DBG_WMSG, "About - IDCANCEL\n"));
			EndDialog(hwnd, TRUE);
			return FALSE;
		case IDA_LICENCE:
			debug_level((DBG_WMSG, "About - IDA_LICENCE\n"));
			DialogBox(hinst, MAKEINTRESOURCE(IDD_LICENCEBOX), 
				NULL, LicenceProc);
			SetForegroundWindow(hwnd);
			return FALSE;
		/* Load web browser */
		case IDA_WEB:
		case IDC_POCKETPUTTY_WEB:
			debug_level((DBG_WMSG, "IDA_WEB/IDA_PP_WEB\n"));
			{
			LPSHELLEXECUTEINFO lpExecInfo = snew(struct _SHELLEXECUTEINFO);
			lpExecInfo->cbSize = sizeof(struct _SHELLEXECUTEINFO);
			lpExecInfo->fMask = SEE_MASK_NOCLOSEPROCESS;
			lpExecInfo->hwnd = hwnd;
			lpExecInfo->lpVerb = _T("Open");
			if (LOWORD(wParam) == IDA_WEB) {
				lpExecInfo->lpFile = _T("http://www.chiark.greenend.org.uk/~sgtatham/putty/");
			} else {
				lpExecInfo->lpFile = _T("http://www.pocketputty.net/");
			}
			lpExecInfo->lpParameters = _T("");
			lpExecInfo->nShow = SW_SHOWNORMAL;
			ShellExecuteEx(lpExecInfo);
			sfree(lpExecInfo);
			}
			return FALSE;
		}
	case WM_CLOSE:
		debug_level((DBG_WMSG, "WM_CLOSE\n"));
		EndDialog(hwnd, TRUE);
		return FALSE;
	}
	return FALSE;
}

int CALLBACK EnumFontFamProc(LOGFONT FAR *lpelf, TEXTMETRIC FAR *lpntm, int nFontType, LPARAM lParam)
{
	SendMessage((HWND)lParam, CB_ADDSTRING, 0, (LPARAM)lpelf->lfFaceName);
	return TRUE;
}
int CALLBACK SetFontCharsetProc(LOGFONT FAR *lpelf, TEXTMETRIC FAR *lpntm, int nFontType, LPARAM lParam)
{
	cfg.font.charset = lpelf->lfCharSet;
	return TRUE;
}

static int CALLBACK CfgChooseFontProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static HWND hFontlist = NULL;
	HDC hdc;
	TCHAR szBuff[512];
	int i;
	debug_level((DBG_WMSG, "\nCfgChooseFontProc Message %d(%x, %x)\n", msg, wParam, lParam));

	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
		{
			SHINITDLGINFO shidi;
			shidi.dwMask = SHIDIM_FLAGS;
			shidi.dwFlags = SHIDIF_DONEBUTTON | SHIDIF_SIZEDLG;
			shidi.hDlg = hwnd;
			as_SHInitDialog(&shidi);
		}
#endif
		hdc = GetDC(hwnd);
		hFontlist = GetDlgItem(hwnd, IDC_FONTSPEC_NAME);
		SendMessage(hFontlist, CB_RESETCONTENT, 0, 0);
		EnumFontFamilies(hdc, NULL, (FONTENUMPROC)EnumFontFamProc, (LPARAM)hFontlist);
		ReleaseDC(hwnd, hdc);
		mbstowcs(szBuff, cfg.font.name, lenof(szBuff));
		SendMessage(hFontlist, CB_SELECTSTRING, 0, (LPARAM)szBuff);
		if (cfg.font.isbold) {
			CheckDlgButton(hwnd, IDC_FONTSPEC_ISBOLD, BST_CHECKED);
		} else {
			CheckDlgButton(hwnd, IDC_FONTSPEC_ISBOLD, BST_UNCHECKED);
		}
		_itot(cfg.font.height, szBuff, 10);
		SetDlgItemText(hwnd, IDC_FONTSPEC_HEIGHT, szBuff);
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_HEIGHTSPIN), UDM_SETRANGE32, (WPARAM)6, (LPARAM)32);
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_ADDSTRING, 0, (LPARAM)_T("Default"));
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_ADDSTRING, 0, (LPARAM)_T("Antialiased"));
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_ADDSTRING, 0, (LPARAM)_T("Non-Antialiased"));
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_ADDSTRING, 0, (LPARAM)_T("ClearType"));
		SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_SETCURSEL, (WPARAM)cfg.font_quality, 0);
		break;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDOK:
			debug_level((DBG_WMSG, "IDOK\n"));
			i = SendMessage(hFontlist, CB_GETCURSEL, 0, 0);
			if (i != CB_ERR) {
				SendMessage(hFontlist, CB_GETLBTEXT, (WPARAM)i, (LPARAM)szBuff);
				wcstombs(cfg.font.name, szBuff, lenof(cfg.font.name));
				hdc = GetDC(hwnd);
				EnumFontFamilies(hdc, szBuff, (FONTENUMPROC)SetFontCharsetProc, 0);
				ReleaseDC(hwnd, hdc);
				GetDlgItemText(hwnd, IDC_FONTSPEC_HEIGHT, szBuff, lenof(szBuff));
				cfg.font.height = _ttoi(szBuff);
				cfg.font.isbold = (IsDlgButtonChecked(hwnd, IDC_FONTSPEC_ISBOLD) == BST_CHECKED);
				cfg.font_quality = SendMessage(GetDlgItem(hwnd, IDC_FONTSPEC_QUALITY), CB_GETCURSEL, 0, 0);
			}
			EndDialog(hwnd, TRUE);
			return TRUE;
		case IDCANCEL:
			debug_level((DBG_WMSG, "IDCANCEL\n"));
			EndDialog(hwnd, FALSE);
			return TRUE;
		}
		break;
	case WM_CLOSE:
		debug_level((DBG_WMSG, "WM_CLOSE\n"));
		EndDialog(hwnd, FALSE);
		break;
	}
	return FALSE;
}

int choosefont(HWND hwnd)
{
	return DialogBox(hinst, MAKEINTRESOURCE(IDD_CFG_CHOOSEFONT), hwnd, CfgChooseFontProc);
}

HWND hCfgSession = NULL, hCfgWindow = NULL, hCfgSsh = NULL,
	hCfgData = NULL, hCfgConnection = NULL, hCfgSerial = NULL;
#if !(UNDER_CE < 400)
HWND hCfgTunnel = NULL;
#endif
enum {CFG_TAB_SESSION, CFG_TAB_WINDOW, CFG_TAB_CONNECTION, CFG_TAB_DATA, CFG_TAB_SSH,
#if !(UNDER_CE < 400)
      CFG_TAB_TUNNEL,
#endif
	  CFG_TAB_SERIAL};

static int CALLBACK CfgSessionProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	static HWND hSesslist = NULL, hProtocol = NULL;
	struct sesslist sesslist;
	char *sessionname;
	int isdef, i;
	debug_level((DBG_WMSG, "\nCfgSessionProc Message %d(%x, %x)\n", msg, wParam, lParam));

	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		if (cfg.protocol == PROT_SERIAL) {
			mbstowcs(szBuff, cfg.serline, lenof(szBuff));
			SetDlgItemText(hwnd, IDC_HOST, szBuff);
			_itot(cfg.serspeed, szBuff, 10);
			SetDlgItemText(hwnd, IDC_PORT, szBuff);
		} else {
			mbstowcs(szBuff, cfg.host, lenof(szBuff));
			SetDlgItemText(hwnd, IDC_HOST, szBuff);
			_itot(cfg.port, szBuff, 10);
			SetDlgItemText(hwnd, IDC_PORT, szBuff);
		}
		hProtocol = GetDlgItem(hwnd, IDC_PROTOCOL);
		SendMessage(hProtocol, CB_RESETCONTENT, 0, 0);
		SendMessage(hProtocol, CB_ADDSTRING, 0, (LPARAM)_T("Raw"));
		SendMessage(hProtocol, CB_ADDSTRING, 0, (LPARAM)_T("Telnet"));
		SendMessage(hProtocol, CB_ADDSTRING, 0, (LPARAM)_T("Rlogin"));
		SendMessage(hProtocol, CB_ADDSTRING, 0, (LPARAM)_T("SSH"));
		SendMessage(hProtocol, CB_ADDSTRING, 0, (LPARAM)_T("Serial"));
		SendMessage(hProtocol, CB_SETCURSEL, (WPARAM)cfg.protocol, 0);
		if (cfg.protocol == PROT_SERIAL) {
			SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Serial line"));
			SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Speed"));
		} else {
			SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Host Name (or IP address)"));
			SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Port"));
		}
		get_sesslist(&sesslist, TRUE);
		hSesslist = GetDlgItem(hwnd, IDC_SESSLIST);
		SendMessage(hSesslist, LB_RESETCONTENT, 0, 0);
		for (i = 0; i < sesslist.nsessions; i++) {
			mbstowcs(szBuff, sesslist.sessions[i], lenof(szBuff));
			SendMessage(hSesslist, LB_ADDSTRING, 0, (LPARAM)szBuff);
		}
		get_sesslist(&sesslist, FALSE);
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_HOST:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_HOST, szBuff, lenof(szBuff));
				if (cfg.protocol == PROT_SERIAL) {
					wcstombs(cfg.serline, szBuff, lenof(cfg.serline));
				} else {
					wcstombs(cfg.host, szBuff, lenof(cfg.host));
				}
				return TRUE;
			} 
			break;
		case IDC_PORT:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_PORT, szBuff, lenof(szBuff));
				if (cfg.protocol == PROT_SERIAL) {
					cfg.serspeed = _ttoi(szBuff);
				} else {
					cfg.port = _ttoi(szBuff);
				}
				return TRUE;
			}
			break;
		case IDC_PROTOCOL:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				cfg.protocol = SendMessage(hProtocol, CB_GETCURSEL, 0, 0);
				switch (cfg.protocol) {
				case PROT_RAW:
					mbstowcs(szBuff, cfg.host, lenof(szBuff));
					SetDlgItemText(hwnd, IDC_HOST, szBuff);
					_itot(cfg.port, szBuff, 10);
					SetDlgItemText(hwnd, IDC_PORT, szBuff);
					SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Host Name (or IP address)"));
					SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Port"));
					break;
				case PROT_TELNET:
					mbstowcs(szBuff, cfg.host, lenof(szBuff));
					SetDlgItemText(hwnd, IDC_HOST, szBuff);
					SetDlgItemText(hwnd, IDC_PORT, L"23");
					SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Host Name (or IP address)"));
					SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Port"));
					break;
				case PROT_RLOGIN:
					mbstowcs(szBuff, cfg.host, lenof(szBuff));
					SetDlgItemText(hwnd, IDC_HOST, szBuff);
					SetDlgItemText(hwnd, IDC_PORT, L"513");
					SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Host Name (or IP address)"));
					SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Port"));
					break;
				case PROT_SSH:
					mbstowcs(szBuff, cfg.host, lenof(szBuff));
					SetDlgItemText(hwnd, IDC_HOST, szBuff);
					SetDlgItemText(hwnd, IDC_PORT, L"22");
					SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Host Name (or IP address)"));
					SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Port"));
					break;
				case PROT_SERIAL:
					mbstowcs(szBuff, cfg.serline, lenof(szBuff));
					SetDlgItemText(hwnd, IDC_HOST, szBuff);
					_itot(cfg.serspeed, szBuff, 10);
					SetDlgItemText(hwnd, IDC_PORT, szBuff);
					SetDlgItemText(hwnd, IDC_TEXT_HOST, _T("Serial line"));
					SetDlgItemText(hwnd, IDC_TEXT_PORT, _T("Speed"));
					break;
				}
			}
			break;
		case IDC_SESSION_LOAD:
			if ((i = SendMessage(hSesslist, LB_GETCURSEL, 0, 0)) < 0) break;
			SendMessage(hSesslist, LB_GETTEXT, (WPARAM)i, (LPARAM)szBuff);
			sessionname = unicode2ansi(szBuff);
			if (!strcmp(sessionname, "")) {
				sfree(sessionname);
				break;
			}
			isdef = !strcmp(sessionname, "Default Settings");
			load_settings(sessionname, &cfg);
			sfree(sessionname);
			if (isdef) {
				SetDlgItemText(hwnd, IDC_SESSION, _T(""));
			} else {
				SetDlgItemText(hwnd, IDC_SESSION, szBuff);
			}
			SendMessage(hCfgSession, WM_INITDIALOG, 0, 0);
			SendMessage(hCfgWindow, WM_INITDIALOG, 0, 0);
			SendMessage(hCfgConnection, WM_INITDIALOG, 0, 0);
			SendMessage(hCfgData, WM_INITDIALOG, 0, 0);
			SendMessage(hCfgSsh, WM_INITDIALOG, 0, 0);
#if !(UNDER_CE < 400)
			SendMessage(hCfgTunnel, WM_INITDIALOG, 0, 0);
#endif
			SendMessage(hCfgSerial, WM_INITDIALOG, 0, 0);
			break;
		case IDC_SESSION_SAVE:
			GetDlgItemText(hwnd, IDC_SESSION, szBuff, lenof(szBuff));
			sessionname = unicode2ansi(szBuff);
			if (!strcmp(sessionname, "")) {
				sfree(sessionname);
				break;
			}
			isdef = !strcmp(sessionname, "Default Settings");
			save_settings(sessionname, &cfg);
			get_sesslist(&sesslist, TRUE);
			SendMessage(hSesslist, LB_RESETCONTENT, 0, 0);
			for (i = 0; i < sesslist.nsessions; i++) {
				mbstowcs(szBuff, sesslist.sessions[i], lenof(szBuff));
				SendMessage(hSesslist, LB_ADDSTRING, 0, (LPARAM)szBuff);
			}
			get_sesslist(&sesslist, FALSE);
			sfree(sessionname);
			break;
		case IDC_SESSION_DEL:
			if ((i = SendMessage(hSesslist, LB_GETCURSEL, 0, 0)) < 0) break;
			SendMessage(hSesslist, LB_GETTEXT, (WPARAM)i, (LPARAM)szBuff);
			sessionname = unicode2ansi(szBuff);
			del_settings(sessionname);
			get_sesslist(&sesslist, TRUE);
			SendMessage(hSesslist, LB_RESETCONTENT, 0, 0);
			for (i = 0; i < sesslist.nsessions; i++) {
				mbstowcs(szBuff, sesslist.sessions[i], lenof(szBuff));
				SendMessage(hSesslist, LB_ADDSTRING, 0, (LPARAM)szBuff);
			}
			get_sesslist(&sesslist, FALSE);
			sfree(sessionname);
			break;
		case IDC_SESSLIST:
			if (HIWORD(wParam) == LBN_DBLCLK) {
				i = SendMessage(hSesslist, LB_GETCURSEL, 0, 0);
				SendMessage(hSesslist, LB_GETTEXT, (WPARAM)i, (LPARAM)szBuff);
				sessionname = unicode2ansi(szBuff);
				isdef = !strcmp(sessionname, "Default Settings");
				load_settings(sessionname, &cfg);
				sfree(sessionname);
				if (strcmp(cfg.host, "")) {
					SendMessage(GetParent(GetParent(hwnd)), WM_COMMAND, (WPARAM)IDOK, 0);
				} else {
					if (isdef) {
						SetDlgItemText(hwnd, IDC_SESSION, _T(""));
					} else {
						SetDlgItemText(hwnd, IDC_SESSION, szBuff);
					}
					SendMessage(hCfgSession, WM_INITDIALOG, 0, 0);
					SendMessage(hCfgWindow, WM_INITDIALOG, 0, 0);
					SendMessage(hCfgConnection, WM_INITDIALOG, 0, 0);
					SendMessage(hCfgData, WM_INITDIALOG, 0, 0);
					SendMessage(hCfgSsh, WM_INITDIALOG, 0, 0);
#if !(UNDER_CE < 400)
					SendMessage(hCfgTunnel, WM_INITDIALOG, 0, 0);
#endif
					SendMessage(hCfgSerial, WM_INITDIALOG, 0, 0);
				}
			}
			break;
		}
		return FALSE;
	}
	return FALSE;
}

static int CALLBACK CfgWindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	char szBuff2[512], *cp;
	static HWND hCodepage = NULL;
	int i, j;
	debug_level((DBG_WMSG, "\nCfgWindowProc Message %d(%x, %x)\n", msg, wParam, lParam));
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		_itot(cfg.savelines, szBuff, 10);
		SetDlgItemText(hwnd, IDC_SAVELINES, szBuff);
		if (cfg.scrollbar_in_fullscreen) {
			CheckDlgButton(hwnd, IDC_SCROLLBAR_IN_FULLSCREEN, BST_CHECKED);
		} else {
			CheckDlgButton(hwnd, IDC_SCROLLBAR_IN_FULLSCREEN, BST_UNCHECKED);
		}
		if (cfg.font.isbold) {
			sprintf(szBuff2, "%s, bold, %dpt", cfg.font.name, cfg.font.height);
		} else {
			sprintf(szBuff2, "%s, %dpt", cfg.font.name, cfg.font.height);
		}
		switch (cfg.font_quality) {
		case FQ_ANTIALIASED:
			strcat(szBuff2, ", Antialiased");
			break;
		case FQ_NONANTIALIASED:
			strcat(szBuff2, ", Non-Antialiased");
			break;
		case FQ_CLEARTYPE:
			strcat(szBuff2, ", ClearType");
			break;
		}
		mbstowcs(szBuff, szBuff2, lenof(szBuff));
		SetDlgItemText(hwnd, IDC_FONTSPEC, szBuff);
		hCodepage = GetDlgItem(hwnd, IDC_CODEPAGE);
		SendMessage(hCodepage, CB_RESETCONTENT, 0, 0);
		j = -1;
		for (i = 0; (cp = cp_enumerate(i)) != NULL; i++) {
			mbstowcs(szBuff, cp, lenof(szBuff));
			SendMessage(hCodepage, CB_ADDSTRING, 0, (LPARAM)szBuff);
			if (!strcmp(cfg.line_codepage, cp)) j = i;
		}
		if (j < 0) {
			SendMessage(hCodepage, CB_SETCURSEL, (WPARAM)(i -1), 0);
		} else {
			SendMessage(hCodepage, CB_SETCURSEL, (WPARAM)j, 0);
		}
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_SAVELINES:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_SAVELINES, szBuff, lenof(szBuff));
				cfg.savelines = _ttoi(szBuff);
				return TRUE;
			}
			break;
		case IDC_SCROLLBAR_IN_FULLSCREEN:
			cfg.scrollbar_in_fullscreen = (IsDlgButtonChecked(hwnd, IDC_SCROLLBAR_IN_FULLSCREEN) == BST_CHECKED);
			break;
		case IDC_CHOOSEFONT:
			if (choosefont(hwnd)) {
				if (cfg.font.isbold) {
					sprintf(szBuff2, "%s, bold, %dpt", cfg.font.name, cfg.font.height);
				} else {
					sprintf(szBuff2, "%s, %dpt", cfg.font.name, cfg.font.height);
				}
				switch (cfg.font_quality) {
				case FQ_ANTIALIASED:
					strcat(szBuff2, ", Antialiased");
					break;
				case FQ_NONANTIALIASED:
					strcat(szBuff2, ", Non-Antialiased");
					break;
				case FQ_CLEARTYPE:
					strcat(szBuff2, ", ClearType");
					break;
				}
				mbstowcs(szBuff, szBuff2, lenof(szBuff));
				SetDlgItemText(hwnd, IDC_FONTSPEC, szBuff);
			}
			break;
		case IDC_CODEPAGE:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				cp = cp_enumerate(SendMessage(GetDlgItem(hwnd, IDC_CODEPAGE), CB_GETCURSEL, 0, 0));
				if (cp == NULL || !strcmp(cp, "Use font encoding")) {
					strcpy(cfg.line_codepage, "");
				} else {
					strcpy(cfg.line_codepage, cp);
				}
			}
			break;
		}
		break;
	}
	return FALSE;
}

static int CALLBACK CfgSshProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	debug_level((DBG_WMSG, "\nCfgSshProc Message %d(%x, %x)\n", msg, wParam, lParam));

	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		if (cfg.compression) {
			CheckDlgButton(hwnd, IDC_COMPRESSION, BST_CHECKED);
		} else {
			CheckDlgButton(hwnd, IDC_COMPRESSION, BST_UNCHECKED);
		}
		switch (cfg.sshprot) {
		case 0:
			CheckDlgButton(hwnd, IDC_PROT_SSH1ONLY, BST_CHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH1, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2ONLY, BST_UNCHECKED);
			break;
		case 1:
			CheckDlgButton(hwnd, IDC_PROT_SSH1ONLY, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH1, BST_CHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2ONLY, BST_UNCHECKED);
			break;
		case 2:
			CheckDlgButton(hwnd, IDC_PROT_SSH1ONLY, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH1, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2, BST_CHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2ONLY, BST_UNCHECKED);
			break;
		case 3:
			CheckDlgButton(hwnd, IDC_PROT_SSH1ONLY, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH1, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_PROT_SSH2ONLY, BST_CHECKED);
			break;
		}
		mbstowcs(szBuff, cfg.keyfile.path, lenof(szBuff));
		SetDlgItemText(hwnd, IDC_KEYFILE, szBuff);
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_COMPRESSION:
			cfg.compression = (IsDlgButtonChecked(hwnd, IDC_COMPRESSION) == BST_CHECKED);
			break;
		case IDC_PROT_SSH1ONLY:
			cfg.sshprot = 0;
			break;
		case IDC_PROT_SSH1:
			cfg.sshprot = 1;
			break;
		case IDC_PROT_SSH2:
			cfg.sshprot = 2;
			break;
		case IDC_PROT_SSH2ONLY:
			cfg.sshprot = 3;
			break;
		case IDC_CHOOSEKEYFILE:
			{
				OPENFILENAME ofn;
				TCHAR szFile[MAX_PATH];
				HINSTANCE hInstOFN = LoadLibrary(_T("gsGetFile.dll"));
				memset(&ofn, 0, sizeof(ofn));
				ofn.lStructSize = sizeof(ofn);
				ofn.hwndOwner = hwnd;
				ofn.lpstrFile = szFile;
				ofn.nMaxFile = MAX_PATH;
				ofn.lpstrFilter = FILTER_KEY_FILES;
				ofn.lpstrTitle = _T("PuTTY Private Key File");
				ofn.Flags = OFN_FILEMUSTEXIST;
				if (hInstOFN) {
					BOOL (*gsGetOpenFileName)(OPENFILENAME *pofn);
					(FARPROC)gsGetOpenFileName = GetProcAddress(hInstOFN, _T("gsGetOpenFileName"));
					if (gsGetOpenFileName) {
						mbstowcs(szFile, cfg.keyfile.path, lenof(szFile));
						if (gsGetOpenFileName(&ofn)) SetDlgItemText(hwnd, IDC_KEYFILE, szFile);
					} else {
						if (GetOpenFileName(&ofn)) SetDlgItemText(hwnd, IDC_KEYFILE, szFile);
					}
					FreeLibrary(hInstOFN);
				} else {
					if (GetOpenFileName(&ofn)) SetDlgItemText(hwnd, IDC_KEYFILE, szFile);
				}
			}
			break;
		case IDC_KEYFILE:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_KEYFILE, szBuff, lenof(szBuff));
				wcstombs(cfg.keyfile.path, szBuff, lenof(cfg.keyfile.path));
				return TRUE;
			}
			break;
		}
		break;
	}
	return FALSE;
}

#if !(UNDER_CE < 400)
static int CALLBACK CfgTunnelProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	static HWND hPfwdList = NULL;
	TCHAR szBuff[512], src[16], dest[512];
	static TCHAR type;
	char *p, szBuff2[512];
	int i, j;
	debug_level((DBG_WMSG, "\nCfgTunnelProc Message %d(%x, %x)\n", msg, wParam, lParam));
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		SetDlgItemText(hwnd, IDC_PFWD_SRC, _T(""));
		SetDlgItemText(hwnd, IDC_PFWD_DEST, _T(""));
		CheckDlgButton(hwnd, IDC_PFWD_LOCAL, BST_CHECKED);
		CheckDlgButton(hwnd, IDC_PFWD_REMOTE, BST_UNCHECKED);
		CheckDlgButton(hwnd, IDC_PFWD_DYNAMIC, BST_UNCHECKED);
		type = 'L';
		hPfwdList = GetDlgItem(hwnd, IDC_PFWD_LIST);
		SendMessage(hPfwdList, LB_RESETCONTENT, 0, 0);
		p = cfg.portfwd;
		while (*p) {
			mbstowcs(szBuff, p, lenof(szBuff));
			SendMessage(hPfwdList, LB_ADDSTRING, 0, (LPARAM)szBuff);
			p += strlen(p) +1;
		}
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_PFWD_LOCAL:
			type = 'L';
			break;
		case IDC_PFWD_REMOTE:
			type = 'R';
			break;
		case IDC_PFWD_DYNAMIC:
			type = 'D';
			break;
		case IDC_PFWD_ADD:
			src[0] = type;
			GetDlgItemText(hwnd, IDC_PFWD_SRC, src +1, lenof(src) -1);
			GetDlgItemText(hwnd, IDC_PFWD_DEST, dest, lenof(dest));
			if (wcslen(src) == 1) {
				MessageBox(hwnd, _T("You need to specify a source port number"), _T("PuTTY Error"), MB_OK|MB_ICONERROR);
				return FALSE;
			}
			if (type != 'D' && wcsstr(dest, _T(":")) == NULL) {
				MessageBox(hwnd, _T("You need to specify a destination address in the form \"host.name:port\""), _T("PuTTY Error"), MB_OK|MB_ICONERROR);
				return FALSE;
			}
			if (type == 'D') {
				wcscpy(szBuff, src);
			} else {
				swprintf(szBuff, _T("%s\t%s"), src, dest);
			}
			wcstombs(szBuff2, szBuff, lenof(szBuff2));
			p = cfg.portfwd;
			while (*p) {
				p += strlen(p) +1;
			}
			if ((p -cfg.portfwd) +strlen(szBuff2) +2 > sizeof(cfg.portfwd)) {
				MessageBox(hwnd, _T("Too many forwardings"), _T("PuTTY Error"), MB_OK|MB_ICONERROR);
				return FALSE;
			}
			strcpy(p, szBuff2);
			p += lenof(szBuff2) +1;
			*p = '\0';
			SendMessage(hPfwdList, LB_ADDSTRING, 0, (LPARAM)szBuff);
			SetDlgItemText(hwnd, IDC_PFWD_SRC, _T(""));
			SetDlgItemText(hwnd, IDC_PFWD_DEST, _T(""));
			return FALSE;
		case IDC_PFWD_REMOVE:
			if ((i = SendMessage(hPfwdList, LB_GETCURSEL, 0, 0)) < 0) return FALSE;
			SendMessage(hPfwdList, LB_DELETESTRING, (WPARAM)i, 0);
			j = SendMessage(hPfwdList, LB_GETCOUNT, 0, 0);
			p = cfg.portfwd;
			for (i = 0; i < j; i++) {
				SendMessage(hPfwdList, LB_GETTEXT, (WPARAM)i, (LPARAM)szBuff);
				wcstombs(p, szBuff, lenof(szBuff));
				p += strlen(p) +1;
			}
			*p = '\0';
			return FALSE;
		}
		return FALSE;
	}
	return FALSE;
}
#endif

static int CALLBACK CfgDataProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	debug_level((DBG_WMSG, "\nCfgDataProc Message %d(%x, %x)\n", msg, wParam, lParam));
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		mbstowcs(szBuff, cfg.username, lenof(szBuff));
		SetDlgItemText(hwnd, IDC_USERNAME, szBuff);
		mbstowcs(szBuff, cfg.termtype, lenof(szBuff));
		SetDlgItemText(hwnd, IDC_TERMTYPE, szBuff);
		mbstowcs(szBuff, cfg.termspeed, lenof(szBuff));
		SetDlgItemText(hwnd, IDC_TERMSPEED, szBuff);
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_USERNAME:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_USERNAME, szBuff, lenof(szBuff));
				wcstombs(cfg.username, szBuff, lenof(cfg.username));
			}
			break;
		case IDC_TERMTYPE:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_TERMTYPE, szBuff, lenof(szBuff));
				wcstombs(cfg.termtype, szBuff, lenof(cfg.termtype));
			}
			break;
		case IDC_TERMSPEED:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_TERMSPEED, szBuff, lenof(szBuff));
				wcstombs(cfg.termspeed, szBuff, lenof(cfg.termspeed));
			}
			break;
		}
		return FALSE;
	}
	return FALSE;
}

static int CALLBACK CfgConnectionProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	debug_level((DBG_WMSG, "\nCfgConnectionProc Message %d(%x, %x)\n", msg, wParam, lParam));
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		_itot(cfg.ping_interval, szBuff, 10);
		SetDlgItemText(hwnd, IDC_PING_INTERVAL, szBuff);
		if (cfg.tcp_nodelay) {
			CheckDlgButton(hwnd, IDC_TCP_NODELAY, BST_CHECKED);
		} else {
			CheckDlgButton(hwnd, IDC_TCP_NODELAY, BST_UNCHECKED);
		}
		if (cfg.tcp_keepalives) {
			CheckDlgButton(hwnd, IDC_TCP_KEEPALIVE, BST_CHECKED);
		} else {
			CheckDlgButton(hwnd, IDC_TCP_KEEPALIVE, BST_UNCHECKED);
		}
#ifdef NO_IPV6
		cfg.addressfamily = ADDRTYPE_IPV4;
		CheckDlgButton(hwnd, IDC_ADDRTYPE_UNSPEC, BST_UNCHECKED);
		CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV4, BST_CHECKED);
		CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV6, BST_UNCHECKED);
		EnableWindow(GetDlgItem(hwnd, IDC_ADDRTYPE_UNSPEC), FALSE);
		EnableWindow(GetDlgItem(hwnd, IDC_ADDRTYPE_IPV4), FALSE);
		EnableWindow(GetDlgItem(hwnd, IDC_ADDRTYPE_IPV6), FALSE);
#else
		switch (cfg.addressfamily) {
		case ADDRTYPE_UNSPEC:
			CheckDlgButton(hwnd, IDC_ADDRTYPE_UNSPEC, BST_CHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV4, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV6, BST_UNCHECKED);
			break;
		case ADDRTYPE_IPV4:
			CheckDlgButton(hwnd, IDC_ADDRTYPE_UNSPEC, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV4, BST_CHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV6, BST_UNCHECKED);
			break;
		case ADDRTYPE_IPV6:
			CheckDlgButton(hwnd, IDC_ADDRTYPE_UNSPEC, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV4, BST_UNCHECKED);
			CheckDlgButton(hwnd, IDC_ADDRTYPE_IPV6, BST_CHECKED);
			break;
		}
#endif
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_PING_INTERVAL:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_PING_INTERVAL, szBuff, lenof(szBuff));
				cfg.ping_interval = _ttoi(szBuff);
			}
			break;
		case IDC_TCP_NODELAY:
			cfg.tcp_nodelay = (IsDlgButtonChecked(hwnd, IDC_TCP_NODELAY) == BST_CHECKED);
			break;
		case IDC_TCP_KEEPALIVE:
			cfg.tcp_keepalives = (IsDlgButtonChecked(hwnd, IDC_TCP_KEEPALIVE) == BST_CHECKED);
			break;
		case IDC_ADDRTYPE_UNSPEC:
			cfg.addressfamily = ADDRTYPE_UNSPEC;
			break;
		case IDC_ADDRTYPE_IPV4:
			cfg.addressfamily = ADDRTYPE_IPV4;
			break;
		case IDC_ADDRTYPE_IPV6:
			cfg.addressfamily = ADDRTYPE_IPV6;
			break;
		}
		return FALSE;
	}
	return FALSE;
}

static int CALLBACK CfgSerialProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
	TCHAR szBuff[512];
	static HWND hParity = NULL, hFlow = NULL;
	debug_level((DBG_WMSG, "\nCfgSerialProc Message %d(%x, %x)\n", msg, wParam, lParam));
	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
		_itot(cfg.serdatabits, szBuff, 10);
		SetDlgItemText(hwnd, IDC_SER_DATABITS, szBuff);
		_itot(cfg.serstopbits, szBuff, 10);
		SetDlgItemText(hwnd, IDC_SER_STOPBITS, szBuff);
		hParity = GetDlgItem(hwnd, IDC_SER_PARITY);
		SendMessage(hParity, CB_RESETCONTENT, 0, 0);
		SendMessage(hParity, CB_ADDSTRING, 0, (LPARAM)_T("None"));
		SendMessage(hParity, CB_ADDSTRING, 0, (LPARAM)_T("Odd"));
		SendMessage(hParity, CB_ADDSTRING, 0, (LPARAM)_T("Even"));
		SendMessage(hParity, CB_ADDSTRING, 0, (LPARAM)_T("Mask"));
		SendMessage(hParity, CB_ADDSTRING, 0, (LPARAM)_T("Space"));
		SendMessage(hParity, CB_SETCURSEL, (WPARAM)cfg.serparity, 0);
		hFlow = GetDlgItem(hwnd, IDC_SER_FLOW);
		SendMessage(hFlow, CB_RESETCONTENT, 0, 0);
		SendMessage(hFlow, CB_ADDSTRING, 0, (LPARAM)_T("None"));
		SendMessage(hFlow, CB_ADDSTRING, 0, (LPARAM)_T("XON/XOFF"));
		SendMessage(hFlow, CB_ADDSTRING, 0, (LPARAM)_T("RTS/CTS"));
		SendMessage(hFlow, CB_ADDSTRING, 0, (LPARAM)_T("DSR/DTR"));
		SendMessage(hFlow, CB_SETCURSEL, (WPARAM)cfg.serflow, 0);
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
		case IDC_SER_DATABITS:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_SER_DATABITS, szBuff, lenof(szBuff));
				cfg.serdatabits = _ttoi(szBuff);
				return TRUE;
			}
			break;
		case IDC_SER_STOPBITS:
			if (HIWORD(wParam) == EN_UPDATE) {
				GetDlgItemText(hwnd, IDC_SER_STOPBITS, szBuff, lenof(szBuff));
				cfg.serstopbits = _ttoi(szBuff);
				return TRUE;
			}
			break;
		case IDC_SER_PARITY:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				cfg.serparity = SendMessage(hParity, CB_GETCURSEL, 0, 0);
				return TRUE;
			}
			break;
		case IDC_SER_FLOW:
			if (HIWORD(wParam) == CBN_SELCHANGE) {
				cfg.serflow = SendMessage(hFlow, CB_GETCURSEL, 0, 0);
				return TRUE;
			}
			break;
		}
		return FALSE;
	}
	return FALSE;
}

static int CALLBACK ConfigurationProc(HWND hwnd, UINT msg,
					WPARAM wParam, LPARAM lParam)
{
	TCITEM tc;
	RECT rt;
	static HWND hCfgTab = NULL;

 	debug_level((DBG_WMSG, "\nConfigurationProc Message %d(%x, %x)\n", msg, wParam, lParam));

	switch (msg) {
	case WM_INITDIALOG:
		debug_level((DBG_WMSG, "WM_INITDLG\n"));
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
		/* Resize */
		{
			SHINITDLGINFO shidi;
			/* Create a Done button and size it.*/
			shidi.dwMask = SHIDIM_FLAGS;
			shidi.dwFlags = SHIDIF_SIZEDLGFULLSCREEN | SHIDIF_EMPTYMENU;
			shidi.hDlg = hwnd;
			as_SHInitDialog(&shidi);
		}
		as_SHFullScreen(hwnd, SHFS_SHOWSIPBUTTON);
#endif
		hCfgTab = GetDlgItem(hwnd, IDC_CFGTAB);
		tc.mask = TCIF_TEXT;
		tc.pszText = _T("Session");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_SESSION, &tc);
		tc.pszText = _T("Window");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_WINDOW, &tc);
		tc.pszText = _T("Connection");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_CONNECTION, &tc);
		tc.pszText = _T("Data");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_DATA, &tc);
		tc.pszText = _T("SSH");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_SSH, &tc);
#if !(UNDER_CE < 400)
		tc.pszText = _T("Tunnels");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_TUNNEL, &tc);
#endif
		tc.pszText = _T("Serial");
		TabCtrl_InsertItem(hCfgTab, CFG_TAB_SERIAL, &tc);

		hCfgSession = CreateDialog(hinst, (LPCTSTR)IDD_CFG_SESSION, hCfgTab, (DLGPROC)CfgSessionProc);
		hCfgWindow = CreateDialog(hinst, (LPCTSTR)IDD_CFG_WINDOW, hCfgTab, (DLGPROC)CfgWindowProc);
		hCfgConnection = CreateDialog(hinst, (LPCTSTR)IDD_CFG_CONNECTION, hCfgTab, (DLGPROC)CfgConnectionProc);
		hCfgData = CreateDialog(hinst, (LPCTSTR)IDD_CFG_DATA, hCfgTab, (DLGPROC)CfgDataProc);
		hCfgSsh = CreateDialog(hinst, (LPCTSTR)IDD_CFG_SSH, hCfgTab, (DLGPROC)CfgSshProc);
#if !(UNDER_CE < 400)
		hCfgTunnel = CreateDialog(hinst, (LPCTSTR)IDD_CFG_TUNNEL, hCfgTab, (DLGPROC)CfgTunnelProc);
#endif
		hCfgSerial = CreateDialog(hinst, (LPCTSTR)IDD_CFG_SERIAL, hCfgTab, (DLGPROC)CfgSerialProc);

		GetClientRect(hwnd, &rt);
		TabCtrl_AdjustRect(hCfgTab, FALSE, &rt);
		MapWindowPoints(hCfgTab, hwnd, (LPPOINT)&rt, 2);
		MoveWindow(hCfgSession, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		MoveWindow(hCfgWindow, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		MoveWindow(hCfgConnection, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		MoveWindow(hCfgData, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		MoveWindow(hCfgSsh, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
#if !(UNDER_CE < 400)
		MoveWindow(hCfgTunnel, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
#endif
		MoveWindow(hCfgSerial, rt.left, rt.top, rt.right -rt.left, rt.bottom -rt.top, FALSE);
		ShowWindow(hCfgSession, SW_SHOW);
		ShowWindow(hCfgWindow, SW_HIDE);
		ShowWindow(hCfgConnection, SW_HIDE);
		ShowWindow(hCfgData, SW_HIDE);
		ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
		ShowWindow(hCfgTunnel, SW_HIDE);
#endif
		ShowWindow(hCfgSerial, SW_HIDE);
		return FALSE;
	case WM_COMMAND:
		debug_level((DBG_WMSG, "WM_COMMAND\n"));
		switch (LOWORD(wParam)) {
			case IDOK:
				debug_level((DBG_WMSG, "IDOK\n"));
				if (cfg.protocol == PROT_SERIAL) {
					if (strcmp(cfg.serline, "")) EndDialog(hwnd, TRUE);
				} else {
					if (strcmp(cfg.host, "")) EndDialog(hwnd, TRUE);
				}
				return FALSE;
			case IDCANCEL:
				debug_level((DBG_WMSG, "IDCANCEL\n"));
				EndDialog(hwnd, FALSE);
				return FALSE;
			case IDC_ABOUT:
				debug_level((DBG_WMSG, "IDC_ABOUT\n"));
				showabout(hwnd);
				return FALSE;
		}
		return FALSE;
	case WM_NOTIFY:
		debug_level((DBG_WMSG, "WM_NOTIFY\n"));
		switch (((NMHDR *)lParam)->code) {
		case TCN_SELCHANGE:
			if (((NMHDR *)lParam)->hwndFrom == hCfgTab) {
				switch (TabCtrl_GetCurSel(hCfgTab)) {
				case CFG_TAB_SESSION:
					ShowWindow(hCfgSession, SW_SHOW);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
				case CFG_TAB_WINDOW:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_SHOW);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
				case CFG_TAB_CONNECTION:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_SHOW);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
				case CFG_TAB_DATA:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_SHOW);
					ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
				case CFG_TAB_SSH:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_SHOW);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
#if !(UNDER_CE < 400)
				case CFG_TAB_TUNNEL:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_HIDE);
					ShowWindow(hCfgTunnel, SW_SHOW);
					ShowWindow(hCfgSerial, SW_HIDE);
					break;
#endif
				case CFG_TAB_SERIAL:
					ShowWindow(hCfgSession, SW_HIDE);
					ShowWindow(hCfgWindow, SW_HIDE);
					ShowWindow(hCfgConnection, SW_HIDE);
					ShowWindow(hCfgData, SW_HIDE);
					ShowWindow(hCfgSsh, SW_HIDE);
#if !(UNDER_CE < 400)
					ShowWindow(hCfgTunnel, SW_HIDE);
#endif
					ShowWindow(hCfgSerial, SW_SHOW);
					break;
				}
			}
			break;
		}
		return FALSE;
	case WM_CLOSE:
		debug_level((DBG_WMSG, "WM_CLOSE\n"));
		EndDialog(hwnd, TRUE);
		return FALSE;
	case WM_SIZE:
		debug_level((DBG_WMSG, "WM_SIZE\n"));
		if (wParam == SIZE_MINIMIZED) EndDialog(hwnd, FALSE);
		return FALSE;
	}
	return FALSE;
}

void showabout(HWND hwnd)
{
	DialogBox(hinst, MAKEINTRESOURCE(IDD_ABOUTBOX), hwnd, AboutProc);
}

int do_config(void)
{
	return DialogBox(hinst, MAKEINTRESOURCE(IDD_MAINBOX), NULL, ConfigurationProc);
}
