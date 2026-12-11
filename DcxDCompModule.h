#pragma once
#ifndef _DCXDCOMPMODULE_H_
#define _DCXDCOMPMODULE_H_

#include "dcxmodule.h"

#include <dcomp.h>

class DcxDCompModule final
	: public DcxModule
{
	MAKE_PROC_PTR(DCompositionCreateDevice);
	MAKE_PROC_PTR(DCompositionCreateDevice2);
	MAKE_PROC_PTR(DCompositionCreateDevice3);
	MAKE_PROC_PTR(DCompositionCreateSurfaceHandle);
	MAKE_PROC_PTR(DCompositionAttachMouseDragToHwnd);
	MAKE_PROC_PTR(DCompositionAttachMouseWheelToHwnd);
	MAKE_PROC_PTR(DCompositionBoostCompositorClock);
	MAKE_PROC_PTR(DCompositionGetFrameId);
	MAKE_PROC_PTR(DCompositionGetStatistics);
	MAKE_PROC_PTR(DCompositionGetTargetStatistics);
	MAKE_PROC_PTR(DCompositionWaitForCompositorClock);

public:
	constexpr DcxDCompModule(void) noexcept
		: DcxModule()
	{}
	~DcxDCompModule(void) noexcept;

	DcxDCompModule(const DcxDCompModule& other) = delete;	// no copy constructor
	DcxDCompModule(const DcxDCompModule&& other) = delete;	// no move constructor
	GSL_SUPPRESS(c.128) DcxDCompModule& operator =(const DcxDCompModule&) = delete;	// No assignments!
	GSL_SUPPRESS(c.128) DcxDCompModule& operator =(const DcxDCompModule&&) = delete;	// No move assignments!

	bool load(void) final;
	bool unload(void) noexcept final;

	static HRESULT dcxDCompositionCreateDevice(_In_opt_ IDXGIDevice* dxgiDevice, _In_ REFIID iid, _Outptr_ void** dcompositionDevice) noexcept;
	static HRESULT dcxDCompositionCreateDevice2(_In_opt_ IUnknown* renderingDevice, _In_ REFIID iid, _Outptr_ void** dcompositionDevice) noexcept;
	static HRESULT dcxDCompositionCreateDevice3(_In_opt_ IUnknown* renderingDevice, _In_ REFIID iid, _Outptr_ void** dcompositionDevice) noexcept;
};
#endif // _DCXDCOMPMODULE_H_
