#ifndef __WINCE_AYGSHELL_H__
#define __WINCE_AYGSHELL_H__

#include <windows.h>
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
#include <aygshell.h>

#ifndef SHIDIF_EMPTYMENU
#define SHIDIF_EMPTYMENU            0x0020
#endif

extern BOOL (WINAPI *as_SHInitDialog) (PSHINITDLGINFO pshidi);
extern BOOL (WINAPI *as_SHFullScreen) (HWND hwndRequester, DWORD dwState);
extern BOOL (WINAPI *as_SHCreateMenuBar) (SHMENUBARINFO * pmb);
extern BOOL (WINAPI *as_SHInitExtraControls) (void);
extern BOOL (WINAPI *as_SHHandleWMSettingChange) (HWND hwnd, WPARAM wParam, LPARAM lParam, SHACTIVATEINFO * psai);
extern DWORD (WINAPI *as_SHRecognizeGesture) (SHRGINFO *shrg);
#endif

void aygshell_init(void);
void aygshell_cleanup(void);

#endif //#ifndef __WINCE_AYGSHELL_H__
