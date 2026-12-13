/*
 * wince.h: WINCE-specific inter-module stuff.
 */

#ifndef PUTTY_WINCE_H
#define PUTTY_WINCE_H

#include "tree234.h"

#ifndef AUTO_WINSOCK
#if UNDER_CE < 400
#undef NO_IPV6
#define NO_IPV6
#include <winsock.h>
#else
#include <winsock2.h>
#endif
#endif
#include <windows.h>

#ifndef FILENAME_MAX
#define FILENAME_MAX MAX_PATH
#endif

/* misc.c */
#ifndef vsnprintf
#define vsnprintf _vsnprintf
#endif

/* proxy.c */
#ifndef strnicmp
#define strnicmp _strnicmp
#endif

/* ssh.c */
#ifndef stricmp
#define stricmp _stricmp
#endif

#define WINCE_WIN_PATH _T("\\Windows")

#define STD_INPUT_HANDLE (DWORD)-10
#define STD_OUTPUT_HANDLE (DWORD)-11
#define STD_ERROR_HANDLE (DWORD)-12

#define BN_DOUBLECLICKED	5
#define SWP_NOREDRAW		0x0008
#define WS_OVERLAPPEDWINDOW	(WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX)
#define PC_NOCOLLAPSE		0x04
#define NORMAL_PRIORITY_CLASS	0
#define FLAG_SYNCAGENT 0x1000
#define GetCharWidth32W GetCharWidth32

#define DBG_NONE 0x0000
#define DBG_USER 0x0001
#define DBG_VERBOSE 0x0002
#define DBG_FUNCTION 0x0004
#define DBG_WMSG 0x0008
#define DBG_ALL (DBG_USER | DBG_VERBOSE | DBG_FUNCTION | DBG_WMSG)
int debug_level;
int wince_device;

#define MulDiv(x,y,z) (((x)*(y))/(z))

struct Filename {
    char path[FILENAME_MAX];
};
#define f_open(filename, mode, isprivate) ( fopen((filename).path, (mode)) )

struct FontSpec {
    char name[64];
    int isbold;
    int height;
    int charset;
};

#ifndef CLEARTYPE_QUALITY
#define CLEARTYPE_QUALITY 5
#endif
#define FONT_QUALITY(fq) ( \
    (fq) == FQ_DEFAULT ? DEFAULT_QUALITY : \
    (fq) == FQ_ANTIALIASED ? ANTIALIASED_QUALITY : \
    (fq) == FQ_NONANTIALIASED ? NONANTIALIASED_QUALITY : \
    CLEARTYPE_QUALITY)

/*
 * Where we can, we use GetWindowLongPtr and friends because they're
 * more useful on 64-bit platforms, but they're a relatively recent
 * innovation, missing from VC++ 6 and older MinGW.  Degrade nicely.
 * (NB that on some systems, some of these things are available but
 * not others...)
 */

#ifndef GCLP_HCURSOR
/* GetClassLongPtr and friends */
#undef  GetClassLongPtr
#define GetClassLongPtr GetClassLong
#undef  SetClassLongPtr
#define SetClassLongPtr SetClassLong
#define GCLP_HCURSOR GCL_HCURSOR
/* GetWindowLongPtr and friends */
#undef  GetWindowLongPtr
#define GetWindowLongPtr GetWindowLong
#undef  SetWindowLongPtr
#define SetWindowLongPtr SetWindowLong
#undef  GWLP_USERDATA
#define GWLP_USERDATA GWL_USERDATA
#undef  DWLP_MSGRESULT
#define DWLP_MSGRESULT DWL_MSGRESULT
/* Since we've clobbered the above functions, we should clobber the
 * associated type regardless of whether it's defined. */
#undef LONG_PTR
#define LONG_PTR LONG
#endif

#define BOXFLAGS DLGWINDOWEXTRA
#define BOXRESULT (DLGWINDOWEXTRA + sizeof(LONG_PTR))
#define DF_END 0x0001

/*
 * Global variables. Most modules declare these `extern', but
 * window.c will do `#define PUTTY_DO_GLOBALS' before including this
 * module, and so will get them properly defined.
*/
#ifndef GLOBAL
#ifdef PUTTY_DO_GLOBALS
#define GLOBAL
#else
#define GLOBAL extern
#endif
#endif

#ifndef DONE_TYPEDEFS
#define DONE_TYPEDEFS
typedef struct config_tag Config;
typedef struct backend_tag Backend;
typedef struct terminal_tag Terminal;
#endif

#define PUTTY_REG_POS _T("Software\\SimonTatham\\PuTTY")
#define PUTTY_REG_PARENT _T("Software\\SimonTatham")
#define PUTTY_REG_PARENT_CHILD _T("PuTTY")
#define PUTTY_REG_GPARENT _T("Software")
#define PUTTY_REG_GPARENT_CHILD _T("SimonTatham")

//#define PUTTY_HELP_FILE "putty.hlp"
//#define PUTTY_CHM_FILE "putty.chm"
//#define PUTTY_HELP_CONTENTS "putty.cnt"

#define GETTICKCOUNT GetTickCount
#define CURSORBLINK GetCaretBlinkTime()
#define TICKSPERSEC 1000 /* GetTickCount returns milliseconds */

#define DEFAULT_CODEPAGE CP_ACP

typedef HDC Context;

/*
 * Window handles for the windows that can be running during a
 * PuTTY session.
 */
GLOBAL HWND hwnd;	/* the main terminal window */
GLOBAL HWND logbox;

/*
 * The all-important instance handle.
 */
GLOBAL HINSTANCE hinst;

/*
 * Help file stuff in winhelp.c.
 */
//void init_help(void);
//void shutdown_help(void);
//int has_help(void);
//void launch_help(HWND hwnd, const char *topic);
//void quit_help(HWND hwnd);

/*
 * The terminal and logging context are notionally local to the
 * Windows front end, but they must be shared between window.c and
 * windlg.c. Likewise the saved-sessions list.
 */
GLOBAL Terminal *term;
GLOBAL void *logctx;

#define WM_XUSER     (WM_USER + 0x2000) 
#define WM_NETEVENT  (WM_APP + 5)

typedef struct {
	UINT Msg;
	SOCKET socket;
} WSAAsyncEmulationParam_struct;
typedef WSAAsyncEmulationParam_struct WSAAsyncEmulationParam; 

/*
 * On Windows, we send MA_2CLK as the only event marking the second
 * press of a mouse button. Compare unix.h.
 */
#define MULTICLICK_ONLY_EVENT 1

/*
 * On Windows, data written to the clipboard must be NUL-terminated.
 */
#define SELECTION_NUL_TERMINATED 1

/*
 * On Windows, copying to the clipboard terminates lines with CRLF.
 */
#define SEL_NL { 13, 10 }

/*
 * Maximum number of sockets we care about.  If we were really so inclined, we
 * could make this a dynamic sized array, but it's not worth the effort right
 * now.
 */
#define WINCE_MAX_SOCKETS   ( 8192 )

/*
 * sk_getxdmdata() does not exist under Windows (not that I
 * couldn't write it if I wanted to, but I haven't bothered), so
 * it's a macro which always returns NULL. With any luck this will
 * cause the compiler to notice it can optimise away the
 * implementation of XDM-AUTHORIZATION-1 in x11fwd.c :-)
 */
#define sk_getxdmdata(socket, lenp) (NULL)

/*
 * File-selector filter strings used in the config box. On Windows,
 * these strings are of exactly the type needed to go in
 * `lpstrFilter' in an OPENFILENAME structure.
 */
#define FILTER_KEY_FILES _T("PuTTY Private Key Files (*.ppk)\0*.ppk\0") \
			      _T("All Files (*.*)\0*\0\0\0")
#define FILTER_WAVE_FILES _T("Wave Files (*.wav)\0*.WAV\0") \
			       _T("All Files (*.*)\0*\0\0\0")

/*
 * On some versions of Windows, it has been known for WM_TIMER to
 * occasionally get its callback time simply wrong, and call us
 * back several minutes early. Defining these symbols enables
 * compensation code in timing.c.
 */
#define TIMING_SYNC
#define TIMING_SYNC_TICKCOUNT

/*
 * winnet.c dynamically loads WinSock 2 or WinSock 1 depending on
 * what it can get, which means any WinSock routines used outside
 * that module must be exported from it as function pointers. So
 * here they are.
 */
#if !(UNDER_CE < 400)
extern int (WINAPI *p_WSAAsyncSelect)
    (SOCKET s, HWND hWnd, u_int wMsg, long lEvent);
extern int (WINAPI *p_WSAEventSelect)
    (SOCKET s, WSAEVENT hEventObject, long lNetworkEvents);
extern int (WINAPI *p_WSAEnumNetworkEvents)
    (SOCKET s, WSAEVENT hEventObject, LPWSANETWORKEVENTS lpNetworkEvents);
extern DWORD (WINAPI *p_WSAWaitForMultipleEvents)(DWORD cEvents, const WSAEVENT FAR * lphEvents, BOOL fWaitAll, DWORD dwTimeout, BOOL fAlertable);
extern WSAEVENT (WINAPI *p_WSACreateEvent)(void);
extern BOOL (WINAPI *p_WSACloseEvent)(WSAEVENT);
#endif
extern int (WINAPI *p_select)
    (int nfds, fd_set FAR * readfds, fd_set FAR * writefds,
     fd_set FAR *exceptfds, const struct timeval FAR * timeout);
extern int (WINAPI *p_WSAGetLastError)(void);
extern int (WINAPI *p_ioctlsocket)( SOCKET s, long cmd, u_long FAR *argp);
extern int socket_writable(SOCKET skt);
extern void socket_reselect_all(void);

/*
 * Exports from windlg.c.
 */
int do_config(void);
int do_reconfig(HWND, int);
void showeventlog(HWND);
void showabout(HWND);
void force_normal(HWND hwnd);
void modal_about_box(HWND hwnd);
void show_wce_configure(HWND hwnd);

/*
 * Exports from wince_misc.c.
 */
extern OSVERSIONINFO osVersion;
BOOL init_winver(void); 

/*
 * Exports from wince_utils.c.
 */
void split_into_argv(char *, int *, char ***, char ***);

/*
 * Exports from unicode.c.
 */
struct unicode_data;
void init_ucs(Config *, struct unicode_data *);

/*
 * Exports from wince_window.c
 */
void fatalbox(char *fmt, ...);

/*
 * Exports from wince_handle.c.
 */
#define HANDLE_FLAG_OVERLAPPED 1
#define HANDLE_FLAG_IGNOREEOF 2
#define HANDLE_FLAG_UNITBUFFER 4
struct handle;
typedef int (*handle_inputfn_t)(struct handle *h, void *data, int len);
typedef void (*handle_outputfn_t)(struct handle *h, int new_backlog);
struct handle *handle_input_new(HANDLE handle, handle_inputfn_t gotdata,
				void *privdata, int flags);
struct handle *handle_output_new(HANDLE handle, handle_outputfn_t sentdata,
				 void *privdata, int flags);
int handle_write(struct handle *h, const void *data, int len);
HANDLE *handle_get_events(int *nevents);
void handle_free(struct handle *h);
void handle_got_event(HANDLE event);
void handle_unthrottle(struct handle *h, int backlog);
int handle_backlog(struct handle *h);
void *handle_get_privdata(struct handle *h);

/*
 * pageantc.c needs to schedule callbacks for asynchronous agent
 * requests. This has to be done differently in GUI and console, so
 * there's an exported function used for the purpose.
 * 
 * Also, we supply FLAG_SYNCAGENT to force agent requests to be
 * synchronous in pscp and psftp.
 */
void agent_schedule_callback(void (*callback)(void *, void *, int),
			     void *callback_ctx, void *data, int len);
UINT GetWindowsDirectory(LPTSTR lpBuffer, UINT uSize);
BOOL GetSystemTimeAdjustment(PDWORD lpTimeAdjustment, PDWORD lpTimeIncrement, 
			     PBOOL lpTimeAdjustmentDisabled);
BOOL GetProcessTimes(HANDLE hProcess, LPFILETIME lpCreationTime, 
		     LPFILETIME lpExitTime, LPFILETIME lpKernelTime, 
		     void* lpUserTime);

/*
 * Exports from wince_misc.c
 */
char *unicode2ansi(const wchar_t *source);
wchar_t *ansi2unicode(const char *source);
LONG RegCreateKey(HKEY hKey, LPCTSTR lpSubKey, PHKEY phkResult);
LONG RegOpenKey(HKEY hKey, LPCTSTR lpSubKey, PHKEY phkResult);
LONG RegEnumKey(HKEY hKey, DWORD dwIndex, LPTSTR lpName, DWORD cchName);
BOOL TextOut(HDC hdc, int nXStart, int nYStart, LPCWSTR lpwString, int wcbString);
HFONT CreateFont(int nHeight, int nWidth, int nEscapement, int nOrientation, int fnWeight,
		DWORD fdwItalic, DWORD fdwUnderline, DWORD fdwStrikeOut, DWORD fdwCharSet, 
		DWORD fdwOutputPrecision, DWORD fdwClipPrecision, DWORD fdwQuality, DWORD fdwPitchAndFamily,
		LPCSTR lpszFace);
BOOL GetKeyboardState(PBYTE lpKeyState);
int ToAsciiEx(UINT uVirtKey, UINT uScanCode, PBYTE lpKeyState, LPWORD lpChar, UINT uFlags, HKL dwhkl); 
BOOL get_wince_platform(wchar_t *platform, int bufsize);
BOOL get_wince_oeminfo(wchar_t *oeminfo, int bufsize);
void debug_printf_level(int level, char *fmt, ...);

#ifdef DEBUG
#define debug_level(x) (debug_printf_level x)
#ifdef DEBUG_UDP
void udplog_init();
void udplog_cleanup();
#endif
#else
#define debug_level(x)
#endif /* #ifdef DEBUG */

/*
 * Exports from winser.c.
 */
extern Backend serial_backend;

#endif
