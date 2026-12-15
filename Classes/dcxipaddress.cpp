/*!
 * \file dcxipaddress.cpp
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
#include "Classes/dcxipaddress.h"
#include "Classes/dcxdialog.h"

 /*!
  * \brief Constructor
  *
  * \param ID Control ID
  * \param p_Dialog Parent DcxDialog Object
  * \param mParentHwnd Parent Window Handle
  * \param rc Window Rectangle
  * \param styles Window Style Tokenized List
  */
DcxIpAddress::DcxIpAddress(const UINT ID, gsl::strict_not_null<DcxDialog* const> p_Dialog, const HWND mParentHwnd, const RECT* const rc, const TString& styles)
	: DcxControl(ID, p_Dialog, DcxControlTypes::IPADDRESS)
{
	const auto ws = parseControlStyles(styles);

	m_Hwnd = dcxCreateWindow(
		ws.m_ExStyles,
		DCX_IPADDRESSCLASS,
		ws.m_Styles | WS_CHILD,
		rc,
		mParentHwnd,
		ID,
		this);

	if (!IsValidWindow())
		throw DcxExceptions::dcxUnableToCreateWindow();

	if (ws.m_NoTheme)
		DcxUXModule::dcxSetWindowTheme(m_Hwnd, L" ", L" ");

	setNoThemed(ws.m_NoTheme);

	this->setControlFont(Dcx::dcxGetStockObject<HFONT>(DEFAULT_GUI_FONT), FALSE);

	if (styles.istok(TEXT("tooltips")))
	{
		if (!IsWindow(p_Dialog->getToolTipHWND()))
			throw Dcx::dcxException("Unable to Initialize Tooltips");

		setToolTipHWND(p_Dialog->getToolTipHWND());
		AddToolTipToolInfo(getToolTipHWND(), m_Hwnd);
	}

	// fix bug with disabled creation
	// todo: fix this properly
	if (dcx_testflag(ws.m_Styles, WS_DISABLED))
	{
		EnableWindow(m_Hwnd, TRUE);
		EnableWindow(m_Hwnd, FALSE);
	}
}

/*!
 * \brief blah
 *
 * blah
 */

DcxIpAddress::~DcxIpAddress() noexcept
{
}

void DcxIpAddress::toXml(TiXmlElement* const xml) const
{
	//char buf[128]{};
	//this->AddressToString(&buf[0], Dcx::countof(buf));
	//__super::toXml(xml);
	//xml->SetAttribute("caption", &buf[0]);

	const TString buf(AddressToString<TString>());

	__super::toXml(xml);

	xml->SetAttribute("caption", buf.c_str());

	// save ip range allowed
	// NB: atm we cant get the range from the control.
	for (int nField{}; nField < 4; ++nField)
	{
		if (auto& r = this->getRange(nField); (r.b <= r.e))
		{
			TiXmlElement xField("field");

			xField.SetAttribute("num", nField + 1);
			xField.SetAttribute("min", r.b);
			xField.SetAttribute("max", r.e);

			xml->InsertEndChild(xField);
		}
	}
}

TiXmlElement* DcxIpAddress::toXml(void) const
{
	auto xml = std::make_unique<TiXmlElement>("control");
	toXml(xml.get());
	return xml.release();
}

void DcxIpAddress::fromXml(const TiXmlElement* xDcxml, const TiXmlElement* xThis)
{
	if (!xDcxml || !xThis || !m_Hwnd)
		return;

	__super::fromXml(xDcxml, xThis);

	for (auto xField = xThis->FirstChildElement("field"); xField; xField = xField->NextSiblingElement("field"))
	{
		const auto nField = queryIntAttribute(xThis, "num") - 1;
		const auto nMin = gsl::narrow_cast<BYTE>(queryIntAttribute(xThis, "min") & 0xFF);
		const auto nMax = gsl::narrow_cast<BYTE>(queryIntAttribute(xThis, "max", 255) & 0xFF);
		if ((nField >= 0) && (nField < 4))
			this->setRange(nField, nMin, nMax);
	}

	const TString tsIP(queryAttribute(xThis, "caption"));
	this->setAddress(tsIP.to_addr());
}

dcxWindowStyles DcxIpAddress::parseControlStyles(const TString& tsStyles)
{
	return parseGeneralControlStyles(tsStyles);
}

/*!
 * \brief $xdid Parsing Function
 *
 * \param input [NAME] [ID] [PROP] (OPTIONS)
 * \param szReturnValue mIRC Data Container
 *
 * \return > void
 */

void DcxIpAddress::parseInfoRequest(const TString& input, const refString<TCHAR, MIRC_BUFFER_SIZE_CCH>& szReturnValue) const
{
	// [NAME] [ID] [PROP]
	switch (std::hash<TString>{}(input.getfirsttok(3)))
	{
	case L"ip"_hash:
	{
		szReturnValue = AddressToString<TString>().to_chr();
	}
	break;
	// [NAME] [ID] [PROP] [FIELD]
	case L"range"_hash:
	{
		const auto nField = input.getnexttokas<int>() - 1;
		if ((nField < 0) || (nField > 3))
			throw DcxExceptions::dcxInvalidArguments();

		const auto& [iMin, iMax] = getRange(nField);
		if ((iMin == 255) && (iMax == 0))
			szReturnValue = TEXT("0 255");	// range not set, so supply 0 - 255
		else
			_ts_snprintf(szReturnValue, TEXT("%d %d"), iMin, iMax);
	}
	break;
	default:
		this->parseGlobalInfoRequest(input, szReturnValue);
	}
}

void DcxIpAddress::parseCommandRequest(const TString& input)
{
	const XSwitchFlags flags(input.getfirsttok(3));

	const auto numtok = input.numtok();

	// xdid -r [NAME] [ID] [SWITCH]
	if (flags[TEXT('r')])
		this->clearAddress();

	// xdid -a [NAME] [ID] [SWITCH] IP.IP.IP.IP
	if (flags[TEXT('a')])
	{
		if (numtok < 4)
			throw DcxExceptions::dcxInvalidArguments();

		const auto IP(input.getnexttok().strip());	// tok 4

		if (IP.numtok(TEXT('.')) != 4)
			throw Dcx::dcxException(TEXT("Invalid Address: %"), IP);

		this->setAddress(IP.to_addr());
	}
	// xdid -g [NAME] [ID] [SWITCH] [N] [MIN] [MAX]
	else if (flags[TEXT('g')])
	{
		if (numtok < 6)
			throw DcxExceptions::dcxInvalidArguments();

		const auto nField = input.getnexttokas<int>() - 1;				// tok 4
		const auto min = gsl::narrow_cast<BYTE>(input.getnexttokas<int>() & 0xFF);	// tok 5
		const auto max = gsl::narrow_cast<BYTE>(input.getnexttokas<int>() & 0xFF);	// tok 6

		if (nField < 0 || nField > 3)
			throw DcxExceptions::dcxOutOfRange();

		this->setRange(nField, min, max);
	}
	// xdid -j [NAME] [ID] [SWITCH] [N]
	else if (flags[TEXT('j')])
	{
		if (numtok < 4)
			throw DcxExceptions::dcxInvalidArguments();

		const auto nField = input.getnexttokas<int>() - 1;	// tok 4

		if (nField < 0 || nField > 3)
			throw DcxExceptions::dcxOutOfRange();

		this->setFocus(nField);
	}
	// This is to avoid invalid flag message.
	// xdid -r [NAME] [ID] [SWITCH]
	else if (flags[TEXT('r')])
	{
		//this->clearAddress();
	}
	else
		this->parseGlobalCommandRequest(input, flags);
}

bool DcxIpAddress::setRange(const int nField, const BYTE iMin, const BYTE iMax) noexcept
{
	if ((nField < 0) || (nField > 3) || (iMin > iMax))
		return false;

	m_nFieldRanges[nField].b = iMin;
	m_nFieldRanges[nField].e = iMax;
	return Dcx::dcxIpAddressCtrl_SetRange(m_Hwnd, nField, iMin, iMax);
}

const Dcx::range_t<BYTE>& DcxIpAddress::getRange(const int nField) const noexcept
{
	if ((nField < 0) || (nField > 3))
		return m_nInvalid;

	return m_nFieldRanges[nField];
}

void DcxIpAddress::setFocus(const int nField) noexcept
{
	Dcx::dcxIpAddressCtrl_SetFocus(m_Hwnd, nField);
}

void DcxIpAddress::setAddress(const DWORD dwIpAddress) noexcept
{
	Dcx::dcxIpAddressCtrl_SetAddress(m_Hwnd, dwIpAddress);
}

int DcxIpAddress::getAddress(const LPDWORD lpdwIpAddress) const noexcept
{
	return Dcx::dcxIpAddressCtrl_GetAddress(m_Hwnd, lpdwIpAddress);
}

void DcxIpAddress::clearAddress() noexcept
{
	Dcx::dcxIpAddressCtrl_ClearAddress(m_Hwnd);
}

LRESULT DcxIpAddress::ParentMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bParsed)
{
	switch (uMsg)
	{
	case WM_NOTIFY:
	{
		dcxlParam(LPNMHDR, hdr);

		if (!hdr)
			break;
#pragma warning(push)
#pragma warning(disable: 26454)	//: warning C26454 : Arithmetic overflow : '-' operation produces a negative unsigned result at compile time(io.5).

		if (hdr->code == IPN_FIELDCHANGED)
		{
			if (dcx_testflag(getEventMask(), DCX_EVENT_EDIT))
				this->execAliasEx(TEXT("edit,%u"), getUserID());
			bParsed = TRUE;
		}
#pragma warning(pop)
	}
	break;
	default:
		break;
	}
	return 0L;
}

LRESULT DcxIpAddress::OurMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bParsed)
{
	switch (uMsg)
	{
	case WM_LBUTTONUP:
	case WM_RBUTTONUP:
	case WM_CONTEXTMENU:
	case WM_SETCURSOR:
		break;

	case WM_MOUSEACTIVATE:
	{
		if (dcx_testflag(getEventMask(), DCX_EVENT_CLICK))
		{
			switch (Dcx::dcxHIWORD(lParam))
			{
			case WM_LBUTTONUP:
			{
				execAliasEx(TEXT("sclick,%u"), getUserID());
			}
			break;
			case WM_RBUTTONUP:
			{
				execAliasEx(TEXT("rclick,%u"), getUserID());
			}
			break;
			default:
				break;
			}
		}
		bParsed = TRUE;
		return MA_NOACTIVATE;
	}
	break;
	//case WM_SIZE:
	//	{
	//		this->redrawWindow();
	//	}
	//	break;
	case WM_DESTROY:
	{
		this->CallDefaultClassProc(uMsg, wParam, lParam);

		delete this;
		bParsed = TRUE;
	}
	break;

	default:
		return this->CommonMessage(uMsg, wParam, lParam, bParsed);
		break;
	}

	return 0L;
}

LRESULT DcxIpAddress::CallDefaultClassProc(const UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept
{
	if (m_hDefaultClassProc)
		return CallWindowProc(m_hDefaultClassProc, this->m_Hwnd, uMsg, wParam, lParam);

	return DefWindowProc(this->m_Hwnd, uMsg, wParam, lParam);
}
