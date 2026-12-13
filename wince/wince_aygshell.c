/*
 * We want to continue in Simon's idea "One binary rule them all" - one binary runs
 * on as many platform versions as possible, so we shouldn't depend and link against on 
 * extension not available on platforms like WinCE 4.1 which don't have aygshell's SH* 
 * functions etc. At this moment we link only against coredll.lib -- ynezz
 */
#include "wince.h"
#include "wince_aygshell.h"

#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
static HMODULE aygshell_module;

#define NOTHING
#define DECL_AYGSHELL_FUNCTION(linkage, rettype, name, params) \
	typedef rettype (WINAPI *ast_##name) params; \
	linkage ast_##name as_##name
#define GET_AYGSHELL_FUNCTION(module, name) \
	as_##name = (ast_##name) GetProcAddress(module, _T(#name))

DECL_AYGSHELL_FUNCTION(NOTHING, BOOL, SHInitDialog, (PSHINITDLGINFO pshidi));
DECL_AYGSHELL_FUNCTION(NOTHING, BOOL, SHFullScreen, (HWND hwndRequester, DWORD dwState));
DECL_AYGSHELL_FUNCTION(NOTHING, BOOL, SHCreateMenuBar, (SHMENUBARINFO * pmb));
DECL_AYGSHELL_FUNCTION(NOTHING, BOOL, SHInitExtraControls, (void));
DECL_AYGSHELL_FUNCTION(NOTHING, DWORD, SHRecognizeGesture, (PSHRGINFO pshrginfo));
#if !(UNDER_CE < 400)
DECL_AYGSHELL_FUNCTION(NOTHING, BOOL, SHHandleWMSettingChange, (HWND hwnd, WPARAM wParam, LPARAM lParam, SHACTIVATEINFO * psai));
#endif
#endif

void aygshell_init(void)
{
	debug_level((DBG_FUNCTION, "aygshell_init();\n"));
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
	aygshell_module = LoadLibrary(_T("aygshell.dll"));

	/* fatalbox for now... */
	if (!aygshell_module)
		fatalbox("Unable to load aygshell.dll");

	GET_AYGSHELL_FUNCTION(aygshell_module, SHInitDialog);
	GET_AYGSHELL_FUNCTION(aygshell_module, SHFullScreen);
	GET_AYGSHELL_FUNCTION(aygshell_module, SHCreateMenuBar);
	GET_AYGSHELL_FUNCTION(aygshell_module, SHInitExtraControls);
	GET_AYGSHELL_FUNCTION(aygshell_module, SHRecognizeGesture);
#if !(UNDER_CE < 400)
	/* beware, this function doesn't exists on evc4 PPC2003 emulator! */
	GET_AYGSHELL_FUNCTION(aygshell_module, SHHandleWMSettingChange);

	if(!as_SHInitDialog || !as_SHFullScreen || !as_SHCreateMenuBar ||
		!as_SHInitExtraControls || !as_SHHandleWMSettingChange || !as_SHRecognizeGesture) {
#else
	if(!as_SHInitDialog || !as_SHFullScreen || !as_SHCreateMenuBar ||
		!as_SHInitExtraControls || !as_SHRecognizeGesture) {
#endif
		debug_level((DBG_FUNCTION, "aygshell_init - function NULL pointer!\n"));
	}
#endif
}

void aygshell_cleanup(void)
{
	debug_level((DBG_FUNCTION, "aygshell_cleanup();\n"));
#if !defined(WIN32_PLATFORM_HPC2000) && !defined(WIN32_PLATFORM_SYLPH)
	if (aygshell_module)
		FreeLibrary(aygshell_module);
#endif
}
