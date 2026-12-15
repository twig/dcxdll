/*!
 * \file dcxipaddress.h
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

#ifndef _DCXIPADDRESS_H_
#define _DCXIPADDRESS_H_

#include "defines.h"
#include "Classes/dcxcontrol.h"

class DcxDialog;

class DcxIpAddress final
	: public DcxControl
{
public:
	DcxIpAddress() = delete;
	DcxIpAddress(const DcxIpAddress&) = delete;
	GSL_SUPPRESS(c.128) DcxIpAddress& operator =(const DcxIpAddress&) = delete;	// No assignments!
	DcxIpAddress(DcxIpAddress&&) = delete;
	GSL_SUPPRESS(c.128) DcxIpAddress& operator =(DcxIpAddress&&) = delete;

	DcxIpAddress(const UINT ID, gsl::strict_not_null<DcxDialog* const> p_Dialog, const HWND mParentHwnd, const RECT* const rc, const TString& styles);
	~DcxIpAddress() noexcept;

	LRESULT OurMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bParsed) final;
	LRESULT ParentMessage(UINT uMsg, WPARAM wParam, LPARAM lParam, BOOL& bParsed) final;

	//void parseInfoRequest(const TString & input, PTCHAR szReturnValue) const final;
	void parseInfoRequest(const TString& input, const refString<TCHAR, MIRC_BUFFER_SIZE_CCH>& szReturnValue) const final;
	void parseCommandRequest(const TString& input) final;
	dcxWindowStyles parseControlStyles(const TString& tsStyles) final;

	bool setRange(const int nField, const BYTE iMin, const BYTE iMax) noexcept;
	const Dcx::range_t<BYTE>& getRange(const int nField) const noexcept;
	void setFocus(const int nField) noexcept;
	void setAddress(const DWORD dwIpAddress) noexcept;
	int getAddress(const LPDWORD lpdwIpAddress) const noexcept;
	void clearAddress() noexcept;

	template <typename T>
	void AddressToString(T* strBuffer, size_t iSize) const noexcept
	{
		DWORD ip{};
		this->getAddress(&ip);
		if constexpr (std::is_same_v<char, T>)
		{
			_ts_snprintf(strBuffer, iSize, "%u.%u.%u.%u",
				FIRST_IPADDRESS(ip),
				SECOND_IPADDRESS(ip),
				THIRD_IPADDRESS(ip),
				FOURTH_IPADDRESS(ip));
		}
		else {
			_ts_snprintf(strBuffer, iSize, L"%u.%u.%u.%u",
				FIRST_IPADDRESS(ip),
				SECOND_IPADDRESS(ip),
				THIRD_IPADDRESS(ip),
				FOURTH_IPADDRESS(ip));
		}
	}

	template <class T>
	T AddressToString() const
	{
		DWORD ip{};
		this->getAddress(&ip);

		T res{};
		if constexpr (std::is_same_v<char, typename T::value_type>)
		{
			_ts_snprintf(res, "%u.%u.%u.%u",
				FIRST_IPADDRESS(ip),
				SECOND_IPADDRESS(ip),
				THIRD_IPADDRESS(ip),
				FOURTH_IPADDRESS(ip));
		}
		else {
			_ts_snprintf(res, L"%u.%u.%u.%u",
				FIRST_IPADDRESS(ip),
				SECOND_IPADDRESS(ip),
				THIRD_IPADDRESS(ip),
				FOURTH_IPADDRESS(ip));
		}
		return res;
	}

	inline const TString getType() const final { return TEXT("ipaddress"); };
	inline const DcxControlTypes getControlType() const noexcept final { return DcxControlTypes::IPADDRESS; }

	void toXml(TiXmlElement* const xml) const final;
	TiXmlElement* toXml(void) const final;
	void fromXml(const TiXmlElement* xDcxml, const TiXmlElement* xThis) final;

	static inline WNDPROC m_hDefaultClassProc{ nullptr };	//!< Default window procedure

	LRESULT CallDefaultClassProc(const UINT uMsg, WPARAM wParam, LPARAM lParam) noexcept final;
private:
	Dcx::range_t<BYTE> m_nInvalid{ 255, 0 };			// invalid value, b > e
	Dcx::range_t<BYTE> m_nFieldRanges[4]{ {255, 0},{255, 0},{255, 0},{255, 0} };	// initalized as invalid
};

#endif // _DCXIPADDRESS_H_
