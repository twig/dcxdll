#pragma once
#include "dcxmodule.h"

class DcxDWMModule final
	: public DcxModule
{
	bool m_bAero{ false };

	MAKE_PROC_PTR(DwmIsCompositionEnabled);
	MAKE_PROC_PTR(DwmGetWindowAttribute);
	MAKE_PROC_PTR(DwmSetWindowAttribute);
	MAKE_PROC_PTR(DwmExtendFrameIntoClientArea);
	MAKE_PROC_PTR(DwmEnableBlurBehindWindow);
	MAKE_PROC_PTR(DwmGetColorizationColor);
	MAKE_PROC_PTR(DwmEnableMMCSS);
	MAKE_PROC_PTR(DwmFlush);
	MAKE_PROC_PTR(DwmGetCompositionTimingInfo);

	MAKE_PROC_PTR(DwmRenderGesture);
	MAKE_PROC_PTR(DwmShowContact);
	MAKE_PROC_PTR(DwmTetherContact);

	MAKE_PROC_PTR(DwmTransitionOwnedWindow);

	MAKE_PROC_PTR(DwmInvalidateIconicBitmaps);
	MAKE_PROC_PTR(DwmSetIconicLivePreviewBitmap);
	MAKE_PROC_PTR(DwmSetIconicThumbnail);

	MAKE_PROC_PTR(DwmRegisterThumbnail);
	MAKE_PROC_PTR(DwmUnregisterThumbnail);
	MAKE_PROC_PTR(DwmUpdateThumbnailProperties);
	MAKE_PROC_PTR(DwmQueryThumbnailSourceSize);

public:
	constexpr DcxDWMModule(void) noexcept
		: DcxModule()
	{
	}
	~DcxDWMModule(void) noexcept;

	DcxDWMModule(const DcxDWMModule& other) = delete;	// no copy constructor
	DcxDWMModule(const DcxDWMModule&& other) = delete;	// no move constructor
	GSL_SUPPRESS(c.128) DcxDWMModule& operator =(const DcxDWMModule&) = delete;	// No assignments!
	GSL_SUPPRESS(c.128) DcxDWMModule& operator =(const DcxDWMModule&&) = delete;	// No move assignments!

	bool load(void) final;
	bool unload(void) noexcept final;
	const bool& refreshComposite() noexcept;
	static HRESULT dcxDwmSetWindowAttribute(_In_ HWND hwnd, _In_ DWORD dwAttribute, _In_ LPCVOID pvAttribute, _In_ DWORD cbAttribute) noexcept;
	static HRESULT dcxDwmGetWindowAttribute(_In_ HWND hwnd, _In_ DWORD dwAttribute, _Out_ PVOID pvAttribute, _In_ DWORD cbAttribute) noexcept;
	static HRESULT dcxDwmIsCompositionEnabled(_Out_ BOOL* pfEnabled) noexcept;
	static HRESULT dcxDwmExtendFrameIntoClientArea(_In_ HWND hwnd, _In_ const MARGINS* pMarInset) noexcept;
	static HRESULT dcxDwmEnableBlurBehindWindow(_In_ HWND hwnd, _In_ const DWM_BLURBEHIND* pBlurBehind) noexcept;
	static HRESULT dcxDwmGetColorizationColor(_Out_  DWORD* pcrColorization, _Out_ BOOL* pfOpaqueBlend) noexcept;
	static HRESULT dcxDwmEnableMMCSS(_In_ BOOL fEnableMMCSS) noexcept;
	static HRESULT dcxDwmFlush() noexcept;
	static HRESULT dcxDwmGetCompositionTimingInfo(_In_ HWND hwnd, _Out_ DWM_TIMING_INFO* pTimingInfo) noexcept;

	static HRESULT dcxDwmRenderGesture(_In_ GESTURE_TYPE gt, _In_ UINT cContacts, _In_reads_(cContacts) const DWORD* pdwPointerID, _In_reads_(cContacts) const POINT* pPoints) noexcept;
	static HRESULT dcxDwmShowContact(_In_ DWORD dwPointerID, _In_ DWM_SHOWCONTACT eShowContact) noexcept;
	static HRESULT dcxDwmTetherContact(_In_ DWORD dwPointerID, _In_ BOOL fEnable, _In_ POINT ptTether) noexcept;

	static HRESULT dcxDwmTransitionOwnedWindow(HWND hwnd, DWMTRANSITION_OWNEDWINDOW_TARGET target) noexcept;

	static HRESULT dcxDwmInvalidateIconicBitmaps(HWND hwnd) noexcept;
	static HRESULT dcxDwmSetIconicLivePreviewBitmap(HWND hwnd, HBITMAP hbmp, _In_opt_ POINT* pptClient, DWORD dwSITFlags) noexcept;
	static HRESULT dcxDwmSetIconicThumbnail(HWND hwnd, HBITMAP hbmp, DWORD dwSITFlags) noexcept;

	static HRESULT dcxDwmRegisterThumbnail(_In_ HWND hwndDestination, _In_ HWND hwndSource, _Out_ PHTHUMBNAIL phThumbnailId) noexcept;
	static HRESULT dcxDwmUnregisterThumbnail(_In_ HTHUMBNAIL hThumbnailId) noexcept;
	static HRESULT dcxDwmUpdateThumbnailProperties(_In_ HTHUMBNAIL hThumbnailId, _In_ const DWM_THUMBNAIL_PROPERTIES* ptnProperties) noexcept;
	static HRESULT dcxDwmQueryThumbnailSourceSize(_In_ HTHUMBNAIL hThumbnail, _Out_ PSIZE pSize) noexcept;

	const bool& isAero(void) const noexcept { return m_bAero; };
};
