#include "defines.h"
#include "DcxDWMModule.h"
#include <VersionHelpers.h>

#pragma warning(push)
#pragma warning(disable: 26425)	//warning C26425 : Assigning 'nullptr' to a static variable.

DcxDWMModule::~DcxDWMModule(void) noexcept
{
	unload();
}

namespace
{
	bool IsWindows11OrGreater() noexcept
	{
		constexpr WORD wMajorVersion = HIBYTE(_WIN32_WINNT_WINTHRESHOLD), wMinorVersion = LOBYTE(_WIN32_WINNT_WINTHRESHOLD), wBuildMajor = 21996ui16;
		OSVERSIONINFOEXW osvi = { sizeof(osvi), 0, 0, 0, 0, {0}, 0, 0 };
		DWORDLONG        const dwlConditionMask = VerSetConditionMask(
			VerSetConditionMask(
				VerSetConditionMask(
					0, VER_MAJORVERSION, VER_GREATER_EQUAL),
				VER_MINORVERSION, VER_GREATER_EQUAL),
			VER_BUILDNUMBER, VER_GREATER_EQUAL);

		osvi.dwMajorVersion = wMajorVersion;
		osvi.dwMinorVersion = wMinorVersion;
		osvi.dwBuildNumber = wBuildMajor;

		return VerifyVersionInfoW(&osvi, VER_MAJORVERSION | VER_MINORVERSION | VER_BUILDNUMBER, dwlConditionMask) != FALSE;
	}
}

bool DcxDWMModule::load(void)
{
	if (isUseable())
		return false;

	DCX_DEBUG(mIRCLinker::debug, __FUNCTIONW__, TEXT("Loading DWMAPI.DLL..."));
	m_hModule = LoadLibrary(TEXT("dwmapi.dll"));
	if (m_hModule)
	{
		DCX_DEBUG(mIRCLinker::debug, __FUNCTIONW__, TEXT("DWMAPI.DLL Loaded, Vista+ OS Assumed"));

#pragma warning(push)
#pragma warning(disable: 4191)
#pragma warning(disable: 26493)	//warning C26493 : Don't use C-style casts that would perform a static_cast downcast, const_cast, or reinterpret_cast. (type.4: http://go.microsoft.com/fwlink/p/?LinkID=620420)

		ASSIGN_PROC(DwmIsCompositionEnabled);
		ASSIGN_PROC(DwmGetWindowAttribute);
		ASSIGN_PROC(DwmSetWindowAttribute);
		ASSIGN_PROC(DwmExtendFrameIntoClientArea);
		ASSIGN_PROC(DwmEnableBlurBehindWindow);
		ASSIGN_PROC(DwmGetColorizationColor);
		ASSIGN_PROC(DwmEnableMMCSS);
		ASSIGN_PROC(DwmFlush);
		ASSIGN_PROC(DwmGetCompositionTimingInfo);

		ASSIGN_PROC(DwmRenderGesture);
		ASSIGN_PROC(DwmShowContact);
		ASSIGN_PROC(DwmTetherContact);

		ASSIGN_PROC(DwmTransitionOwnedWindow);

		ASSIGN_PROC(DwmInvalidateIconicBitmaps);
		ASSIGN_PROC(DwmSetIconicLivePreviewBitmap);
		ASSIGN_PROC(DwmSetIconicThumbnail);

		ASSIGN_PROC(DwmRegisterThumbnail);
		ASSIGN_PROC(DwmUnregisterThumbnail);
		ASSIGN_PROC(DwmUpdateThumbnailProperties);
		ASSIGN_PROC(DwmQueryThumbnailSourceSize);

#pragma warning(pop)

#if DCX_DEBUG_OUTPUT
		if (DwmIsCompositionEnabledUx)
			mIRCLinker::debug(__FUNCTIONW__, TEXT("Found Vista+ DWM Functions"));
#endif

		refreshComposite();
	}
	return isUseable();
}

bool DcxDWMModule::unload(void) noexcept
{
	if (isUseable())
	{
		GSL_SUPPRESS(lifetime.1) FreeLibrary(m_hModule);
		m_hModule = nullptr;
		DwmIsCompositionEnabledUx = nullptr;
		DwmGetWindowAttributeUx = nullptr;
		DwmSetWindowAttributeUx = nullptr;
		DwmExtendFrameIntoClientAreaUx = nullptr;
		DwmEnableBlurBehindWindowUx = nullptr;
		DwmGetColorizationColorUx = nullptr;

		DwmEnableMMCSSUx = nullptr;
		DwmFlushUx = nullptr;
		DwmGetCompositionTimingInfoUx = nullptr;

		DwmRenderGestureUx = nullptr;
		DwmShowContactUx = nullptr;
		DwmTetherContactUx = nullptr;

		DwmTransitionOwnedWindowUx = nullptr;

		DwmInvalidateIconicBitmapsUx = nullptr;
		DwmSetIconicLivePreviewBitmapUx = nullptr;
		DwmSetIconicThumbnailUx = nullptr;

		DwmRegisterThumbnailUx = nullptr;
		DwmUnregisterThumbnailUx = nullptr;
		DwmUpdateThumbnailPropertiesUx = nullptr;
		DwmQueryThumbnailSourceSizeUx = nullptr;
	}
	return isUseable();
}
#pragma warning(pop)

const bool &DcxDWMModule::refreshComposite() noexcept
{
	BOOL bAero;
	if (FAILED(dcxDwmIsCompositionEnabled(&bAero)))
		bAero = FALSE;

	m_bAero = (bAero != FALSE);
	return m_bAero;
}

HRESULT DcxDWMModule::dcxDwmSetWindowAttribute(_In_ HWND hwnd, _In_ DWORD dwAttribute, _In_ LPCVOID pvAttribute, _In_ DWORD cbAttribute) noexcept
{
	if (DwmSetWindowAttributeUx != nullptr)
		return DwmSetWindowAttributeUx(hwnd, dwAttribute, pvAttribute, cbAttribute);
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmGetWindowAttribute(_In_ HWND hwnd, _In_ DWORD dwAttribute, _Out_ PVOID pvAttribute, _In_ DWORD cbAttribute) noexcept
{
	if (DwmGetWindowAttributeUx != nullptr)
		return DwmGetWindowAttributeUx(hwnd, dwAttribute, pvAttribute, cbAttribute);
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmIsCompositionEnabled(_Out_ BOOL *pfEnabled) noexcept
{
	if (DwmIsCompositionEnabledUx != nullptr)
		return DwmIsCompositionEnabledUx(pfEnabled);
	if (pfEnabled)
		*pfEnabled = FALSE;
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmExtendFrameIntoClientArea(_In_ HWND hwnd, _In_ const MARGINS *pMarInset) noexcept
{
	if (DwmExtendFrameIntoClientAreaUx != nullptr)
		return DwmExtendFrameIntoClientAreaUx(hwnd, pMarInset);
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmEnableBlurBehindWindow(_In_ HWND hwnd, _In_ const DWM_BLURBEHIND *pBlurBehind) noexcept
{
	if (DwmEnableBlurBehindWindowUx != nullptr)
		return DwmEnableBlurBehindWindowUx(hwnd, pBlurBehind);
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmGetColorizationColor( _Out_ DWORD *pcrColorization, _Out_ BOOL *pfOpaqueBlend) noexcept
{
	if (DwmGetColorizationColorUx != nullptr)
		return DwmGetColorizationColorUx(pcrColorization, pfOpaqueBlend);
	return DWM_E_COMPOSITIONDISABLED;
}

HRESULT DcxDWMModule::dcxDwmEnableMMCSS(_In_ BOOL fEnableMMCSS) noexcept
{
	if (DwmEnableMMCSSUx)
		return DwmEnableMMCSSUx(fEnableMMCSS);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmFlush() noexcept
{
	if (DwmFlushUx)
		return DwmFlushUx();
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmGetCompositionTimingInfo(_In_ HWND hwnd, _Out_ DWM_TIMING_INFO* pTimingInfo) noexcept
{
	if (DwmGetCompositionTimingInfoUx)
		return DwmGetCompositionTimingInfoUx(hwnd, pTimingInfo);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmShowContact(DWORD dwPointerID, DWM_SHOWCONTACT eShowContact) noexcept
{
	if (DwmShowContactUx)
		return DwmShowContactUx(dwPointerID, eShowContact);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmRenderGesture(_In_ GESTURE_TYPE gt, _In_ UINT cContacts, _In_reads_(cContacts) const DWORD* pdwPointerID, _In_reads_(cContacts) const POINT* pPoints) noexcept
{
	if (DwmRenderGestureUx)
		return DwmRenderGestureUx(gt, cContacts, pdwPointerID, pPoints);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmTetherContact(DWORD dwPointerID, BOOL fEnable, POINT ptTether) noexcept
{
	if (DwmTetherContactUx)
		return DwmTetherContactUx(dwPointerID, fEnable, ptTether);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmInvalidateIconicBitmaps(HWND hwnd) noexcept
{
	if (DwmInvalidateIconicBitmapsUx)
		return DwmInvalidateIconicBitmapsUx(hwnd);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmSetIconicLivePreviewBitmap(HWND hwnd, HBITMAP hbmp, POINT* pptClient, DWORD dwSITFlags) noexcept
{
	if (DwmSetIconicLivePreviewBitmapUx)
		return DwmSetIconicLivePreviewBitmapUx(hwnd, hbmp, pptClient, dwSITFlags);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmSetIconicThumbnail(HWND hwnd, HBITMAP hbmp, DWORD dwSITFlags) noexcept
{
	if (DwmSetIconicThumbnailUx)
		return DwmSetIconicThumbnailUx(hwnd, hbmp, dwSITFlags);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmTransitionOwnedWindow(HWND hwnd, DWMTRANSITION_OWNEDWINDOW_TARGET target) noexcept
{
	if (DwmTransitionOwnedWindowUx)
		return DwmTransitionOwnedWindowUx(hwnd, target);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmRegisterThumbnail(_In_ HWND hwndDestination, _In_ HWND hwndSource, _Out_ PHTHUMBNAIL phThumbnailId) noexcept
{
	if (DwmRegisterThumbnailUx != nullptr)
		return DwmRegisterThumbnailUx(hwndDestination, hwndSource, phThumbnailId);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmUnregisterThumbnail(_In_ HTHUMBNAIL hThumbnailId) noexcept
{
	if (DwmUnregisterThumbnailUx != nullptr)
		return DwmUnregisterThumbnailUx(hThumbnailId);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmUpdateThumbnailProperties(_In_ HTHUMBNAIL hThumbnailId, _In_ const DWM_THUMBNAIL_PROPERTIES* ptnProperties) noexcept
{
	if (DwmUpdateThumbnailPropertiesUx != nullptr)
		return DwmUpdateThumbnailPropertiesUx(hThumbnailId, ptnProperties);
	return E_NOTIMPL;
}

HRESULT DcxDWMModule::dcxDwmQueryThumbnailSourceSize(_In_ HTHUMBNAIL hThumbnail, _Out_ PSIZE pSize) noexcept
{
	if (DwmQueryThumbnailSourceSizeUx != nullptr)
		return DwmQueryThumbnailSourceSizeUx(hThumbnail, pSize);
	return E_NOTIMPL;
}
