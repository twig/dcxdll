#pragma once
#ifndef _DCXDPIMODULES_H_
#define _DCXDPIMODULES_H_

#include "dcxmodule.h"

class DcxDPIModule final
	: public DcxModule
{
	MAKE_PROC_PTR(AdjustWindowRectExForDpi);
	MAKE_PROC_PTR(AreDpiAwarenessContextsEqual);
	MAKE_PROC_PTR(EnableNonClientDpiScaling);
	MAKE_PROC_PTR(GetAwarenessFromDpiAwarenessContext);
	MAKE_PROC_PTR(GetDialogControlDpiChangeBehavior);
	MAKE_PROC_PTR(GetDialogDpiChangeBehavior);
	MAKE_PROC_PTR(GetDpiAwarenessContextForProcess);
	MAKE_PROC_PTR(GetDpiForSystem);
	MAKE_PROC_PTR(GetDpiForWindow);
	MAKE_PROC_PTR(GetDpiFromDpiAwarenessContext);
	MAKE_PROC_PTR(GetSystemDpiForProcess);
	MAKE_PROC_PTR(GetSystemMetricsForDpi);
	MAKE_PROC_PTR(GetThreadDpiAwarenessContext);
	MAKE_PROC_PTR(GetThreadDpiHostingBehavior);
	MAKE_PROC_PTR(GetWindowDpiAwarenessContext);
	MAKE_PROC_PTR(GetWindowDpiHostingBehavior);
	MAKE_PROC_PTR(InheritWindowMonitor);
	MAKE_PROC_PTR(IsValidDpiAwarenessContext);
	MAKE_PROC_PTR(SetDialogControlDpiChangeBehavior);
	MAKE_PROC_PTR(SetDialogDpiChangeBehavior);
	MAKE_PROC_PTR(SetProcessDpiAwarenessContext);
	MAKE_PROC_PTR(SetThreadCursorCreationScaling);
	MAKE_PROC_PTR(SetThreadDpiAwarenessContext);
	MAKE_PROC_PTR(SetThreadDpiHostingBehavior);
	MAKE_PROC_PTR(SystemParametersInfoForDpi);

public:
	constexpr DcxDPIModule(void) noexcept
		: DcxModule()
	{}
	~DcxDPIModule(void) noexcept;

	DcxDPIModule(const DcxDPIModule& other) = delete;	// no copy constructor
	DcxDPIModule(const DcxDPIModule&& other) = delete;	// no move constructor
	GSL_SUPPRESS(c.128) DcxDPIModule& operator =(const DcxDPIModule&) = delete;	// No assignments!
	GSL_SUPPRESS(c.128) DcxDPIModule& operator =(DcxDPIModule&&) = delete;	// No move assignments!

	bool load(void) final;
	bool unload(void) noexcept final;

	static BOOL dcxAdjustWindowRectExForDpi(_Inout_ LPRECT lpRect,_In_ DWORD dwStyle,_In_ BOOL bMenu,_In_ DWORD dwExStyle,_In_ UINT dpi) noexcept;
	static BOOL dcxAreDpiAwarenessContextsEqual(_In_ DPI_AWARENESS_CONTEXT dpiContextA,_In_ DPI_AWARENESS_CONTEXT dpiContextB) noexcept;
	static BOOL dcxEnableNonClientDpiScaling(_In_ HWND hwnd) noexcept;
	static DPI_AWARENESS dcxGetAwarenessFromDpiAwarenessContext(_In_ DPI_AWARENESS_CONTEXT value) noexcept;
	static DIALOG_CONTROL_DPI_CHANGE_BEHAVIORS dcxGetDialogControlDpiChangeBehavior(HWND hWnd) noexcept;
	static DIALOG_DPI_CHANGE_BEHAVIORS dcxGetDialogDpiChangeBehavior(HWND hDlg) noexcept;
	static DPI_AWARENESS_CONTEXT dcxGetDpiAwarenessContextForProcess(HANDLE hProcess) noexcept;
	static UINT dcxGetDpiForSystem(void) noexcept;
	static UINT dcxGetDpiForWindow(_In_opt_ HWND hwnd) noexcept;
	static UINT dcxGetDpiFromDpiAwarenessContext(_In_ DPI_AWARENESS_CONTEXT value) noexcept;
	static UINT dcxGetSystemDpiForProcess(HANDLE hProcess) noexcept;
	static UINT dcxGetSystemMetricsForDpi(_In_ int nIndex, _In_ UINT dpi) noexcept;
	static DPI_AWARENESS_CONTEXT dcxGetThreadDpiAwarenessContext() noexcept;
	static DPI_HOSTING_BEHAVIOR dcxGetThreadDpiHostingBehavior() noexcept;
	static DPI_AWARENESS_CONTEXT dcxGetWindowDpiAwarenessContext(_In_ HWND hwnd) noexcept;
	static DPI_HOSTING_BEHAVIOR dcxGetWindowDpiHostingBehavior(_In_ HWND hwnd) noexcept;
	static BOOL dcxInheritWindowMonitor(_In_ HWND hwnd, _In_opt_ HWND hwndInherit) noexcept;
	static BOOL dcxIsValidDpiAwarenessContext(_In_ DPI_AWARENESS_CONTEXT value) noexcept;
	static BOOL dcxSetDialogControlDpiChangeBehavior(HWND hWnd, _In_ DIALOG_CONTROL_DPI_CHANGE_BEHAVIORS mask, _In_ DIALOG_CONTROL_DPI_CHANGE_BEHAVIORS values) noexcept;
	static BOOL dcxSetDialogDpiChangeBehavior(HWND hDlg, _In_ DIALOG_DPI_CHANGE_BEHAVIORS mask, _In_ DIALOG_DPI_CHANGE_BEHAVIORS values) noexcept;
	static BOOL dcxSetProcessDpiAwarenessContext(_In_ DPI_AWARENESS_CONTEXT value) noexcept;
	static UINT dcxSetThreadCursorCreationScaling(_In_ UINT cursorDpi) noexcept;
	static DPI_AWARENESS_CONTEXT dcxSetThreadDpiAwarenessContext(_In_ DPI_AWARENESS_CONTEXT dpiContext) noexcept;
	static DPI_HOSTING_BEHAVIOR dcxSetThreadDpiHostingBehavior(_In_ DPI_HOSTING_BEHAVIOR value) noexcept;

	static BOOL dcxSystemParametersInfoForDpi(_In_ UINT uiAction,_In_ UINT uiParam,_Inout_ PVOID pvParam,_In_ UINT fWinIni,_In_ UINT dpi) noexcept;
	static UINT dcxGetWindowMetrics(_In_opt_ HWND hwnd, _In_ int nIndex) noexcept;

	/// <summary>
	/// Get mIRC's dpi awareness.
	/// either:
	///  DPI_AWARENESS_INVALID = -1,
	///  DPI_AWARENESS_UNAWARE = 0,
	///  DPI_AWARENESS_SYSTEM_AWARE = 1,
	///	 DPI_AWARENESS_PER_MONITOR_AWARE = 2
	/// </summary>
	static DPI_AWARENESS dcxGetProcessDpiAwareness() noexcept;
};
#endif // _DCXUXMODULES_H_
