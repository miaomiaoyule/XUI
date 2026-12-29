#ifndef __MM_HELPER_H__
#define __MM_HELPER_H__

//////////////////////////////////////////////////////////////////////////
#ifndef MMHELPER_API
	#ifdef MMHELPLIB
		#define MMHELPER_API
	#else
		#if defined(_MSC_VER)
			#ifdef MMHELPER_DLL
				#define MMHELPER_API __declspec(dllexport)
			#else
				#define MMHELPER_API __declspec(dllimport)
			#endif
		#else
			#ifdef MMHELPER_DLL
				#define MMHELPER_API __attribute__((visibility("default")))
			#else
				#define MMHELPER_API
			#endif
		#endif
	#endif
#endif

#ifdef _DEBUG
	#ifndef MMTRACE
	#define MMTRACE MMTrace
	#endif
#else
	#ifndef MMTRACE
	#define MMTRACE
	#endif
#endif

// P0607R0 Inline Variables For The STL
#if _HAS_CXX17
#define _INLINE_VAR	inline
#else /* _HAS_CXX17 */
#define _INLINE_VAR
#endif /* _HAS_CXX17 */

// [[nodiscard]] attributes on STL functions
#ifndef _HAS_NODISCARD
#define _HAS_NODISCARD	_HAS_CXX17
#endif /* _HAS_NODISCARD */

#if _HAS_NODISCARD
#define _NODISCARD [[nodiscard]]
#define _NODISCARD_PERF
#else /* ^^^ CAN HAZ [[nodiscard]] ^^^ // vvv NO CAN HAZ [[nodiscard]] vvv */
#define _NODISCARD
#define _NODISCARD_PERF
#endif /* _HAS_NODISCARD */

//////////////////////////////////////////////////////////////////////////
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include <math.h>
#include <string.h>

#include <cwctype>
#include <cwchar>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <string>
#include <algorithm>
#include <atomic>
#include <memory>
#include <functional>
#include <deque>
#include <mutex>
#include <iostream>
#include <fstream>
#include <thread>
#include <codecvt>
using namespace std;

//////////////////////////////////////////////////////////////////////////
// SDL / Win32 switch: set <DuiPlatformSDL>true|false</DuiPlatformSDL> in MMHelper/DuiPlatformSDL.props
// (injects DuiPlatform_SDL and gates SDL3_exports.def). Do not #define here.
#if defined(DuiPlatform_SDL)
	#include "MMPlatformTypes.h"
#else
	#include <tchar.h>
	#include <malloc.h>
	#include <windows.h>
	#include <windowsx.h>
	#include <Tlhelp32.h>  
	#include <ObjBase.h>
	#include <atltypes.h>
	#include <atlstr.h>
	#include <nb30.h>
	#include <CommCtrl.h>
	#include <inaddr.h>
	#include <winsock2.h>
	#include <iphlpapi.h>
	#include <ShTypes.h>
	#include <ShlObj.h>
	#include <Shlwapi.h>
	#include <ShellAPI.h>
	#include <winternl.h>
	#include <WtsApi32.h>
	
	#pragma comment(lib, "ws2_32.lib")
	#pragma comment(lib, "winmm.lib")
	#pragma comment(lib, "wldap32.lib")
	#pragma comment(lib, "Bcrypt.lib")
	#pragma comment(lib, "Userenv.lib")
	#pragma comment(lib, "version.lib")
	#pragma comment(lib, "Wtsapi32.lib")

#ifndef MMDeclare_Super
#define MMDeclare_Super(BaseClass) using Super = BaseClass;
#endif
#endif

//////////////////////////////////////////////////////////////////////////
class CMMRect;
class MMHELPER_API IMMWndInterface
{
public:
	virtual ~IMMWndInterface() {}
	virtual UINT GetWndID() = 0;
	virtual HDC GetWndDC() = 0;
	virtual bool IsVirtualWnd() = 0;
	virtual bool IsWindowVisible() = 0;
	virtual void SetWindowPos(HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) = 0;
	virtual void ShowWindow(int nCmdShow) = 0;
	virtual void Invalidate() = 0;
	virtual HWND GetParent() = 0;
	virtual CMMRect GetWindowRect() = 0;
	virtual CMMRect GetClientRect() = 0;

#ifdef DuiPlatform_SDL
	// Called by MMSdlDispatchEvent for queued async / EXPOSED events.
	virtual void OnWndMessage(SDL_Event &e) = 0;
#endif
};

MMHELPER_API void MMTrace(LPCTSTR pstrFormat, ...);
MMHELPER_API void MMRegisterWnd(HWND hWnd, IMMWndInterface *pWnd);
MMHELPER_API void MMUnregisterWnd(HWND hWnd);
MMHELPER_API IMMWndInterface * MMFindWnd(HWND hWnd);

//////////////////////////////////////////////////////////////////////////
#define MMSvgEnable
#ifdef MMSvgEnable
#if defined(_WIN32) || defined(_WIN64)
#include "../ThirdDepend/svg/Include/svg.h"

#ifdef _MSC_VER
#ifdef _DEBUG
	#ifdef _DLL
		#ifdef _WIN64
		#pragma comment(lib, "../lib/svg64.lib")
		#else
		#pragma comment(lib, "../lib/svg.lib")
		#endif
	#else
		#ifdef _WIN64
		#pragma comment(lib, "../lib/svg64.lib")
		#else
		#pragma comment(lib, "../lib/svg.lib")
		#endif
	#endif
#else
	#ifdef _DLL
		#ifdef _WIN64
		#pragma comment(lib, "../lib/svg64.lib")
		#else
		#pragma comment(lib, "../lib/svg.lib")
		#endif
	#else
		#ifdef _WIN64
		#pragma comment(lib, "../lib/svg64.lib")
		#else
		#pragma comment(lib, "../lib/svg.lib")
		#endif
	#endif
#endif
#endif // _MSC_VER
#endif // _WIN32
#endif

//////////////////////////////////////////////////////////////////////////
#include "MMDefine.h"
#include "MMUtils/MMPoint.h"
#include "MMUtils/MMSize.h"
#include "MMUtils/MMRect.h"
#include "MMString.h"
#include "MMHash.h"
#include "MMModule.h"
#include "MMFile.h"
#include "MMTime.h"
#include "MMStrHelp.h"
#include "MMService.h"
#include "MMCommandLine.h"
#include "MMResource.h"
#include "MMMD5CheckSum.h"
#include "MMAsyncObject.h"
#include "MMProcess.h"
#include "MMDpi.h"
#include "MMReDirection.h"
#include "MMVersion.h"
#include "MMSvg.h"
#include "MMDisplayer.h"
#include "MMTrayIcon.h"
#include "MMEncrypt.h"
#include "MMMagnetBox.h"
#include "MMServiceModel/MMTimerPower.h"
#include "MMServiceModel/MMServiceMsg.h"
#include "MMServiceModel/MMServiceItem.h"
#include "MMServiceModel/MMThreadPool.h"
#include "MMShellExecute/MMShellExecute.h"
#include "MMFileMonitor/MMFileMonitor.h"
#include "MMWinTCPing.h"
#include "MMSocket/Define.h"
#include "MMSocket/SocketClient/IMMTCPSocketClient.h"
#include "MMSocket/SocketServer/IMMTCPSocketServer.h"
#include "MMRegMonitor.h"
#include "MMDragDrop/MMDropSource.h"
#include "MMDragDrop/MMDataObject.h"
#include "MMDragDrop/MMDragDrop.h"
#include "MMSocket/SocketClient/Define.h"
#include "MMSocket/SocketClient/MMTCPSocketClient.h"
#include "MMSocket/SocketServer/Define.h"
#include "MMSocket/SocketServer/MMSocketClientItem.h"
#include "MMSocket/SocketServer/MMTCPSocketServer.h"
//////////////////////////////////////////////////////////////////////////

#endif