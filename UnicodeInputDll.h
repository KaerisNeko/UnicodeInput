#pragma once

#include <Windows.h>

/*
* DLL Pre-compiled header
* ================================================================
*/

#ifdef DLL_EXPORT
#define DLL_VARIABLE    extern "C" __declspec(dllexport)
#define DLL_CLASS       __declspec(dllexport)
#define DLL_API         extern "C" __declspec(dllexport)
#else
#define DLL_VARIABLE    extern "C" __declspec(dllimport)
#define DLL_CLASS       __declspec(dllimport)
#define DLL_API         extern "C" __declspec(dllimport)
#endif

/*
* DLL Main
* ================================================================
*/

DLL_API BOOL InstallHook(HWND hwndFdbk);
DLL_API BOOL UninstallHook();

LRESULT CALLBACK KeyboardProc(int nCode, WPARAM wParam, LPARAM lParam);

/*
* Build:
* ================================================================
*   1. Set def file
*       Source files -> Add Module-definition file
*
*           EXPORT
*               [#WINAPI_FUNC_NAME1#]
*               [#WINAPI_FUNC_NAME2#]
*               [...]
*
*   2. Build solution
*
*   3. Copy .h/ .lib/ .dll to proj
*
*   4. Proj:
*       #include "#DLL_NAME#.h"
*       #pragma comment(lib, "#DLL_NAME#.lib")
*/


