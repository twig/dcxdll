/* \file layoutcellfixed.cpp
 * \brief blah
 *
 * blah
 *
 * \author David Legault ( clickhere at scriptsdb dot org )
 * \version 1.0
 *
 * \b Revisions
 *
 * © ScriptsDB.org - 2006
 */
#include "defines.h"
#include "layoutcellfixed.h"
#include <windowsx.h>

LayoutCellFixed::LayoutCellFixed(DcxControl * dcxc, const FixedType nType) noexcept
	: LayoutCell(dcxc)
	, m_nType(nType)
{
}

LayoutCellFixed::LayoutCellFixed(const HWND mHwnd, const RECT& rc, const FixedType nType) noexcept
	: LayoutCell(mHwnd, rc)
	, m_nType(nType)
{
}

LayoutCellFixed::LayoutCellFixed(const HWND mHwnd, const FixedType nType) noexcept
	//: LayoutCellFixed(mHwnd, RECT{}, nType) // causes cla of fixed size cells to fail due to zero size rect
	: LayoutCell(mHwnd)
	, m_nType(nType)
{
}

LayoutCellFixed::LayoutCellFixed(const RECT & rc, const FixedType nType) noexcept
	: LayoutCellFixed(nullptr, rc, nType)
{
}

const LayoutCell::CellType LayoutCellFixed::getType() const noexcept
{
	return CellType::FIXED;
}

TiXmlElement * LayoutCellFixed::toXml(void)
{
	if (!this->m_BaseControl)
		return nullptr;

	const auto base = this->m_BaseControl->toXml();

	if (base)
	{
		auto& sz = getMinSize();

		if (dcx_testflag(this->m_nType, FixedType::HEIGHT))
			base->SetAttribute("height", this->m_rcWindow.bottom - this->m_rcWindow.top);
		else if (sz.cy > 0)
			base->SetAttribute("minheight", sz.cy);
		if (dcx_testflag(this->m_nType, FixedType::WIDTH))
			base->SetAttribute("width", this->m_rcWindow.right - this->m_rcWindow.left);
		else if (sz.cx > 0)
			base->SetAttribute("minwidth", sz.cx);
	}
	return base;
}

void LayoutCellFixed::toXml(TiXmlElement *const xml)
{
	if (!xml)
		return;

	if (this->m_BaseControl)
		this->m_BaseControl->toXml(xml);

	auto& sz = getMinSize();

	if (dcx_testflag(this->m_nType, FixedType::HEIGHT))
		xml->SetAttribute("height", this->m_rcWindow.bottom - this->m_rcWindow.top);
	else if (sz.cy > 0)
		xml->SetAttribute("minheight", sz.cy);

	if (dcx_testflag(this->m_nType, FixedType::WIDTH))
		xml->SetAttribute("width", this->m_rcWindow.right - this->m_rcWindow.left);
	else if (sz.cx > 0)
		xml->SetAttribute("minwidth", sz.cx);
}

HDWP LayoutCellFixed::ExecuteLayout(const HDWP hdwp) noexcept
{
	auto hdwpdef = hdwp;

	if (m_Hwnd && hdwp && IsWindow(m_Hwnd))
	{
		const RECT rc = this->getClientRect();

		//hdwpdef = DeferWindowPos(hdwpdef, m_Hwnd, nullptr, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER);
		//hdwpdef = DeferWindowPos(hdwpdef, m_Hwnd, nullptr, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOOWNERZORDER );
		//hdwpdef = DeferWindowPos(hdwpdef, m_Hwnd, nullptr, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW);
		hdwpdef = DeferWindowPos(hdwpdef, m_Hwnd, nullptr, rc.left, rc.top, rc.right - rc.left, rc.bottom - rc.top, SWP_NOZORDER | SWP_NOACTIVATE);
	}
	return hdwpdef;
}

void LayoutCellFixed::getMinMaxInfo(CellMinMaxInfo *const pCMMI) const noexcept
{
	if (!pCMMI)
		return;

	if (this->isVisible() && isMinMaxValid(pCMMI))
	{
		const RECT rc = getRect();

		//pCMMI->m_MinSize.x = this->m_rcBorders.left + this->m_rcBorders.right;
		//pCMMI->m_MinSize.y = this->m_rcBorders.top + this->m_rcBorders.bottom;

		if (dcx_testflag(m_nType, FixedType::WIDTH))
		{
			if (m_nType != FixedType::BOTH)
				pCMMI->m_MinSize.y = this->m_rcBorders.top + this->m_rcBorders.bottom;

			pCMMI->m_MinSize.x = rc.right - rc.left;
			pCMMI->m_MaxSize.x = pCMMI->m_MinSize.x;

		}

		if (dcx_testflag(m_nType, FixedType::HEIGHT))
		{
			if (m_nType != FixedType::BOTH)
				pCMMI->m_MinSize.x = this->m_rcBorders.left + this->m_rcBorders.right;

			pCMMI->m_MinSize.y = rc.bottom - rc.top;
			pCMMI->m_MaxSize.y = pCMMI->m_MinSize.y;
		}

		pCMMI->m_MinSize.x = std::max(pCMMI->m_MinSize.x, this->m_szMin.cx);
		pCMMI->m_MinSize.y = std::max(pCMMI->m_MinSize.y, this->m_szMin.cy);
		pCMMI->m_MaxSize.x = std::min(pCMMI->m_MaxSize.x, gsl::narrow_cast<LONG>(Dcx::DpiModule.dcxGetWindowMetrics(m_Hwnd, SM_CXMAXTRACK)));
		pCMMI->m_MaxSize.y = std::min(pCMMI->m_MaxSize.y, gsl::narrow_cast<LONG>(Dcx::DpiModule.dcxGetWindowMetrics(m_Hwnd, SM_CYMAXTRACK)));
	}
	else
		ZeroMemory(pCMMI, sizeof(CellMinMaxInfo));
}

