/*!
 * \file xpopupmenumanager.cpp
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
#include "Classes/xpopup/xpopupmenumanager.h"
#include "Dcx.h"

#if DCX_CUSTOM_MENUS
#include <thread>
#include <mutex>

namespace
{
	WNDPROC g_OldmIRCMenusWindowProc = nullptr;
	HWND g_toolTipWin = nullptr;
	TOOLINFO g_toolItem{};
	std::mutex g_ListLock;

	class CallBackTimer
	{
	public:
		CallBackTimer() noexcept
			:_execute(false)
		{}

		~CallBackTimer()
		{
			if (_execute.load(std::memory_order_acquire))
			{
				stop();
			};
		}
		CallBackTimer(const CallBackTimer&) = delete;
		CallBackTimer(CallBackTimer&&) = delete;
		CallBackTimer(const std::atomic<bool>& _execute, const std::thread& _thd) = delete;
		CallBackTimer& operator =(const CallBackTimer&) = delete;
		CallBackTimer& operator =(CallBackTimer&&) = delete;
		bool operator==(const CallBackTimer& other) const = default;

		void setstop() noexcept
		{
			_execute.store(false, std::memory_order_release);
		}

		void stop() noexcept
		{
			setstop();
			if (_thd.joinable())
			{
				try {
					_thd.join();
				}
				catch (...) {}
			}
		}

		void start(int interval, std::function<void(void)> func)
		{
			if (_execute.load(std::memory_order_acquire))
			{
				stop();
			};
			_execute.store(true, std::memory_order_release);
			_thd = std::thread([this, interval, func]()
				{
					while (_execute.load(std::memory_order_acquire))
					{
						func();
						std::this_thread::sleep_for(
							std::chrono::milliseconds(interval));
					}
				});
		}

		void start(int interval, std::function<void(HWND)> func, HWND arg)
		{
			if (_execute.load(std::memory_order_acquire))
			{
				stop();
			};
			_execute.store(true, std::memory_order_release);
			_thd = std::thread([this, interval, func, arg]()
				{
					while (_execute.load(std::memory_order_acquire))
					{
						func(arg);
						std::this_thread::sleep_for(
							std::chrono::milliseconds(interval));
					}
				});
		}

		//template <typename T>
		//void start(int interval, std::function<void(T)> func, T arg)
		//{
		//	if (_execute.load(std::memory_order_acquire))
		//	{
		//		stop();
		//	};
		//	_execute.store(true, std::memory_order_release);
		//	_thd = std::thread([this, interval, func, arg]()
		//		{
		//			while (_execute.load(std::memory_order_acquire))
		//			{
		//				func(arg);
		//				std::this_thread::sleep_for(
		//					std::chrono::milliseconds(interval));
		//			}
		//		});
		//}

		bool is_running() const noexcept
		{
			return (_execute.load(std::memory_order_acquire) &&
				_thd.joinable());
		}

	private:
		std::atomic<bool> _execute;
		std::thread _thd;
	};

	CallBackTimer dcxHoverTimer;

	//// Get list of open menu windows.
	//auto& getGlobalMenuWindowList() noexcept
	//{
	//	static std::vector<HWND> winlist;
	//	return winlist;
	//}

	//HMENU getWindowsMenu(HWND mHwnd) noexcept
	//{
	//	return reinterpret_cast<HMENU>(SendMessage(mHwnd, MN_GETHMENU, 0, 0));
	//}

	//HWND getBackWin()
	//{
	//	std::scoped_lock lk(g_ListLock);
	//	if (const auto& m = getGlobalMenuWindowList(); !m.empty())
	//		return m.back();
	//	return nullptr;
	//}

	//HWND getFirstWin()
	//{
	//	std::scoped_lock lk(g_ListLock);
	//	if (const auto& m = getGlobalMenuWindowList(); !m.empty())
	//		return m.front();
	//	return nullptr;
	//}

	//void AddBackWin(HWND hwnd)
	//{
	//	std::scoped_lock lk(g_ListLock);
	//	getGlobalMenuWindowList().push_back(hwnd);
	//}

	//void RemoveBackWin()
	//{
	//	std::scoped_lock lk(g_ListLock);
	//	if (auto& m = getGlobalMenuWindowList(); !m.empty())
	//		m.pop_back();
	//}
}
#endif

void XPopupMenuManager::load(void)
{
	/***** XPopup Stuff *****/
	WNDCLASSEX wc{};

	const auto hInst = GetModuleHandle(nullptr);

#if DCX_CUSTOM_MENUS
	if (HWND tmp_hwnd = CreateWindowEx(0, TEXT("#32768"), nullptr, WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, hInst, nullptr); tmp_hwnd)
	{
		g_OldmIRCMenusWindowProc = reinterpret_cast<WNDPROC>(SetClassLongPtr(tmp_hwnd, GCLP_WNDPROC, (ULONG_PTR)XPopupMenuManager::mIRCMenusWinProc));
		DestroyWindow(tmp_hwnd);
		DCX_DEBUG(mIRCLinker::debug, __FUNCTIONW__, TEXT("Subclassed Menu Class"));
	}
#endif

	DCX_DEBUG(mIRCLinker::debug, __FUNCTIONW__, TEXT("Registering XPopup..."));

	wc.cbSize = sizeof(WNDCLASSEX);
	wc.style = 0;
	wc.lpfnWndProc = XPopupMenu::XPopupWinProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = hInst;
	wc.hIcon = nullptr;
	wc.hCursor = nullptr;
	//wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wc.hbrBackground = GetStockBrush(COLOR_WINDOWFRAME);
	wc.lpszMenuName = nullptr;
	wc.lpszClassName = XPOPUPMENUCLASS;
	wc.hIconSm = nullptr;
	RegisterClassEx(&wc);

	DCX_DEBUG(mIRCLinker::debug, __FUNCTIONW__, TEXT("Creating menu owner..."));
	m_hMenuOwner = CreateWindow(XPOPUPMENUCLASS, nullptr, 0, 0, 0, 0, 0, HWND_MESSAGE, nullptr, hInst, nullptr);

	m_mIRCPopupMenu = std::make_unique<XPopupMenu>(TEXT("mirc"), (HMENU)nullptr);
	m_mIRCMenuBar = std::make_unique<XPopupMenu>(TEXT("mircbar"), GetMenu(mIRCLinker::getHWND()));

	// XMenuBar stuff
	auto menu = GetMenu(mIRCLinker::getHWND());

	constexpr UINT buffSize = 30U;
	TString label(gsl::narrow_cast<TString::size_type>(buffSize));
	MENUITEMINFO mii{};

	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_STRING;
	mii.cch = buffSize;
	mii.dwTypeData = label.to_chr();

	for (auto i = 0U; GetMenuItemInfo(menu, i, TRUE, &mii); ++i)
	{
		// We've found the tools menu, next one is the scriptable popup.
		if (label == TEXT("&Tools"))
		{
			const auto scriptable = GetSubMenu(menu, gsl::narrow_cast<int>(i + 1));

			// TODO: check if the next one is "&Window"
			m_mIRCScriptMenu = std::make_unique<XPopupMenu>(TEXT("scriptpopup"), scriptable);
			break;
		}

		// Reset buffer size
		mii.cch = buffSize;
	}
}

void XPopupMenuManager::unload(void) noexcept
{
	/***** XPopup Stuff *****/

	clearMenus();

	m_mIRCPopupMenu.reset(nullptr);

	XPopupMenu::cleanMenu(GetMenu(mIRCLinker::getHWND()));

	m_mIRCMenuBar.reset(nullptr);

	m_mIRCScriptMenu.reset(nullptr);

	if (m_hMenuOwner)
		DestroyWindow(m_hMenuOwner);

	UnregisterClass(XPOPUPMENUCLASS, GetModuleHandle(nullptr));

#if DCX_CUSTOM_MENUS
	if (dcxHoverTimer.is_running())
	{
		try {
			dcxHoverTimer.stop();
		}
		catch (...) {};
	}

	if (g_toolTipWin && IsWindow(g_toolTipWin))
		DestroyWindow(g_toolTipWin);

	if (g_OldmIRCMenusWindowProc != nullptr)
	{
		if (HWND tmp_hwnd = CreateWindowEx(0, TEXT("#32768"), nullptr, WS_POPUP, 0, 0, 1, 1, nullptr, nullptr, GetModuleHandle(nullptr), nullptr); tmp_hwnd)
		{
			SetClassLongPtr(tmp_hwnd, GCLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_OldmIRCMenusWindowProc));
			DestroyWindow(tmp_hwnd);
			g_OldmIRCMenusWindowProc = nullptr;
		}
	}
#endif
}

#if DCX_CUSTOM_MENUS
HWND XPopupMenuManager::CreateTrackingToolTip(int toolID, HWND hDlg, WCHAR* pText) noexcept
{
	if (!hDlg || !pText)
		return nullptr;

	// Create a tooltip.
	HWND hwndTT = CreateWindowExW(WS_EX_TOPMOST, TOOLTIPS_CLASS, nullptr,
		WS_POPUP | TTS_NOPREFIX | TTS_ALWAYSTIP,
		CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT, CW_USEDEFAULT,
		hDlg, nullptr, GetModuleHandle(nullptr), nullptr);

	if (!hwndTT)
		return nullptr;

	// Set up the tool information. In this case, the "tool" is the entire parent window.

	g_toolItem.cbSize = sizeof(TOOLINFO);
	g_toolItem.uFlags = TTF_IDISHWND | TTF_TRACK | TTF_ABSOLUTE;
	g_toolItem.hwnd = hDlg;
	g_toolItem.hinst = GetModuleHandle(nullptr);
	g_toolItem.lpszText = pText;
	g_toolItem.uId = from_hwnd<UINT_PTR>(hDlg);

	GetClientRect(hDlg, &g_toolItem.rect);

	// Associate the tooltip with the tool window.

	SendMessage(hwndTT, TTM_ADDTOOL, 0, reinterpret_cast<LPARAM>(&g_toolItem));

	return hwndTT;
}
#endif

LRESULT XPopupMenuManager::OnInitMenuPopup(HWND mHwnd, WPARAM wParam, LPARAM lParam)
{
	if (const auto isWinMenu = (Dcx::dcxHIWORD(lParam) != FALSE); !isWinMenu)
	{
		const auto menu = reinterpret_cast<HMENU>(wParam);
		const auto currentMenubar = GetMenu(mIRCLinker::getHWND());
		const auto switchMenu = (m_mIRCScriptMenu != nullptr) &&        // The mIRC scriptpopup menu has been wrapped,
			(menu == m_mIRCScriptMenu->getMenuHandle()) &&				// The menu the same as the one just shown,
			(currentMenubar != g_OriginalMenuBar) &&					// The menubar is our generated menubar,
			(g_OriginalMenuBar != nullptr);								// And ensure it has been generated.

		//if (const auto wID = Dcx::dcxLOWORD(lParam); wID > 5)
		//{
		//	if (Dcx::XMenubar.parseCallback(wID))
		//		return 0L;
		//}

		if (switchMenu)
			SetMenu(mIRCLinker::getHWND(), g_OriginalMenuBar);

		// let mIRC populate the menus dynamically
		const auto lRes = mIRCLinker::callDefaultWindowProc(mHwnd, WM_INITMENUPOPUP, wParam, lParam);

		if (switchMenu)
			SetMenu(mIRCLinker::getHWND(), currentMenubar);

		if (m_bIsMenuBar = isMenuBarMenu(GetMenu(mHwnd), menu); m_bIsMenuBar)
		{
			if (m_bIsActiveMircMenubarPopup)
			{
				const bool isCustomMenu = Dcx::XPopups.isCustomMenu(menu);

				// Store the handle of the menu being displayed.
				if (isCustomMenu && (m_hMenuCustom == nullptr))
					m_hMenuCustom = menu;

				if (const auto hActive = mIRCLinker::getActiveMDIWindow(); ((!IsZoomed(hActive) || GetSystemMenu(hActive, FALSE) != menu)) && (!isCustomMenu) && (m_hMenuCustom == nullptr)) // This checks for custom submenus.
				{
					m_mIRCMenuBar->convertMenu(menu, TRUE);
					Dcx::m_CurrentMenuAlphaInactive = m_mIRCMenuBar->IsAlphaInactive();
					Dcx::m_CurrentMenuAlphaDefault = m_mIRCMenuBar->IsAlphaDefault();
					Dcx::m_CurrentMenuRounded = m_mIRCMenuBar->IsRoundedWindow();

					if (!m_vpAllMenus.contains(menu))
						m_vpAllMenus[menu] = m_mIRCMenuBar.get();
				}
			}
		}
		else {
			if (m_bIsActiveMircPopup)
			{
				m_mIRCPopupMenu->convertMenu(menu, FALSE);
				Dcx::m_CurrentMenuAlphaInactive = m_mIRCPopupMenu->IsAlphaInactive();
				Dcx::m_CurrentMenuAlphaDefault = m_mIRCPopupMenu->IsAlphaDefault();
				Dcx::m_CurrentMenuRounded = m_mIRCPopupMenu->IsRoundedWindow();

				if (!m_vpAllMenus.contains(menu))
					m_vpAllMenus[menu] = m_mIRCPopupMenu.get();
			}
		}

		m_bIsSysMenu = false;
		return lRes;
	}
	else
		m_bIsSysMenu = true;

	return mIRCLinker::callDefaultWindowProc(mHwnd, WM_INITMENUPOPUP, wParam, lParam);
}

LRESULT XPopupMenuManager::OnUninitMenuPopup(HWND mHwnd, WPARAM wParam, LPARAM lParam) noexcept
{
	auto menu = reinterpret_cast<HMENU>(wParam);

	// Unset the custom menu handle so we dont have to keep track of submenus anymore.
	if (menu == m_hMenuCustom)
		m_hMenuCustom = nullptr;

	if (m_bIsMenuBar && !m_bIsSysMenu && m_bIsActiveMircMenubarPopup)
		m_mIRCMenuBar->deleteAllItemData(menu);

	m_vpAllMenus.erase(menu);

	return mIRCLinker::callDefaultWindowProc(mHwnd, WM_UNINITMENUPOPUP, wParam, lParam);
}

LRESULT XPopupMenuManager::OnExitMenuLoop(HWND mHwnd, WPARAM wParam, LPARAM lParam) noexcept
{
	if (!m_bIsMenuBar && m_bIsActiveMircPopup)
		m_mIRCMenuBar->clearAllMenuItems();

	return mIRCLinker::callDefaultWindowProc(mHwnd, WM_EXITMENULOOP, wParam, lParam);
}

LRESULT XPopupMenuManager::OnCommand(HWND mHwnd, WPARAM wParam, LPARAM lParam) const
{
	// Check if the message came from the menubar
	if ((Dcx::dcxHIWORD(wParam) == 0) && (m_bIsMenuBar))
	{
		if (Dcx::XMenubar.hasCallback())
		{
			// If the user requested the message to be halted ...
			if (Dcx::XMenubar.parseCallback(Dcx::dcxLOWORD(wParam)))
			{
				// Stop parsing and prevent default action.
				return 0L;
			}
		}
		if (dcxSignal.xdock)
		{
			switch (Dcx::dcxLOWORD(wParam))
			{
			case 111: // toolbar
			{
				if (IsWindowVisible(mIRCLinker::getToolbar()))
					mIRCLinker::signal(TEXT("toolbar disabled"));
				else
					mIRCLinker::signal(TEXT("toolbar enabled"));
			}
			break;
			case 112: // switchbar
			{
				if (IsWindowVisible(mIRCLinker::getSwitchbar()))
					mIRCLinker::signal(TEXT("switchbar disabled"));
				else
					mIRCLinker::signal(TEXT("switchbar enabled"));
			}
			break;
			case 210: // treebar
			{
				if (IsWindowVisible(mIRCLinker::getTreebar()))
					mIRCLinker::signal(TEXT("treebar disabled"));
				else
					mIRCLinker::signal(TEXT("treebar enabled"));
			}
			break;
			default:
				break;
			}
		}
	}
	return mIRCLinker::callDefaultWindowProc(mHwnd, WM_COMMAND, wParam, lParam);
}

void XPopupMenuManager::RedrawMenuIfOpen() noexcept
{
	for (auto& win : getGlobalMenuWindowList())
		RedrawWindow(win, nullptr, nullptr, RDW_UPDATENOW | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE | RDW_ERASE);
}

void XPopupMenuManager::setMenuRegion(_In_opt_ HWND win) noexcept
{
	if (!win)
		return;

	auto xMenu = Dcx::XPopups.getMenuByHWND(win);
	if (!xMenu)
		return;

	if (Dcx::VersInfo.isWin11())
	{
		// Ook: this needs testing on win11+
		DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_DEFAULT;
		if (xMenu->IsRoundedWindow())
			preference = DWMWCP_ROUNDSMALL;
		Dcx::DwmModule.dcxDwmSetWindowAttribute(win, DWMWA_WINDOW_CORNER_PREFERENCE, &preference, sizeof(preference));

	}
	else if (const Dcx::dcxWindowRect rc(win); rc)
	{
		if (xMenu->IsRoundedWindow())
		{
			const auto width = rc.Width();
			const auto height = rc.Height();
			constexpr int radius = 10;
			if (auto m_Region = CreateRoundRectRgn(0, 0, width, height, radius, radius); m_Region)
				SetWindowRgn(win, m_Region, TRUE);
		}
		else
			SetWindowRgn(win, nullptr, TRUE);
	}
}

void XPopupMenuManager::setMenuRegionIfOpen() noexcept
{
	for (auto& win : getGlobalMenuWindowList())
		setMenuRegion(win);
}

void XPopupMenuManager::RedrawMenuItem(_In_opt_ HWND mHwnd, _In_opt_ HMENU hMenu, _In_ UINT mID) noexcept
{
	if (!IsWindow(mHwnd) || !hMenu)
		return;

	// If possible only redraw this item.
	if (RECT rcItem{}; GetMenuItemRect(mHwnd, hMenu, mID, &rcItem))
	{
		MapWindowRect(nullptr, mHwnd, &rcItem);
		RedrawWindow(mHwnd, &rcItem, nullptr, RDW_UPDATENOW | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE /*| RDW_ERASE*/);
	}
	else
		RedrawWindow(mHwnd, nullptr, nullptr, RDW_UPDATENOW | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE | RDW_ERASE);
}

void XPopupMenuManager::parseCommand(const TString& input)
{
	parseCommand(input, getMenuByName(input.getfirsttok(1), true));
}

void XPopupMenuManager::parseCommand(const TString& input, XPopupMenu* const p_Menu)
{
	const auto tsMenuName(input.getfirsttok(1));
	const XSwitchFlags flags(input.getnexttok());	// tok 2
	const auto numtok = input.numtok();

	// Special mIRC Menu
	if (!p_Menu && !flags[TEXT('c')])
		throw Dcx::dcxException(TEXT("\"%\" doesn't exist : see /xpopup -c"), tsMenuName);

	// xpopup -b - [MENU] [SWITCH] [FILENAME]
	if (flags[TEXT('b')])
	{
		HBITMAP hBitmap = nullptr;
		TString tsFilename;

		if (numtok > 2)
		{
			tsFilename = input.getlasttoks().trim();	// tok 3, -1

			if (tsFilename == TEXT("none"))
			{
				// ignore 'none' to maintain compatibility
			}
			else {
				if (!IsFile(tsFilename))
					throw Dcx::dcxException(TEXT("Unable to Access File: %"), tsFilename);

				hBitmap = dcxLoadBitmap(hBitmap, tsFilename);

				if (hBitmap == nullptr)
					throw Dcx::dcxException(TEXT("Unable to Load Image: %"), tsFilename);
			}
		}

		p_Menu->setBackBitmap(hBitmap, tsFilename);
	}
	// xpopup -c -> [MENU] [SWITCH] [STYLE]
	// xpopup -c -> [MENU] [SWITCH] [STYLE] $chr(9) (callback alias)
	else if (flags[TEXT('c')])
	{
		if (numtok < 3)
			throw DcxExceptions::dcxInvalidArguments();

		const auto uMenuHash = std::hash<TString>{}(tsMenuName);

		if (uMenuHash == TEXT("mirc"_hash) || uMenuHash == TEXT("mircbar"_hash))
			throw Dcx::dcxException(TEXT("Command not supported with mirc or mircbar menus"));

		if (p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" already exists"), tsMenuName);

		const auto style = XPopupMenu::parseStyle(input.getnexttok());	// tok 3
		if (input.numtok(TSTABCHAR) > 1)
		{
			const auto tsCallback(input.gettok(2, TSTABCHAR).trim());	// tok 4
#if defined(XPOPUP_USE_UNIQUEPTR)
			this->m_vpXPMenu.emplace_back(tsMenuName, style, tsCallback);
#else
			this->m_vpXPMenu.push_back(new XPopupMenu(tsMenuName, style, tsCallback));
#endif
		}
		else
#if defined(XPOPUP_USE_UNIQUEPTR)
			this->m_vpXPMenu.emplace_back(tsMenuName, style);
#else
			this->m_vpXPMenu.push_back(new XPopupMenu(tsMenuName, style));
#endif

		// Ook: maybe change to something like this instead? need to check how this affects alloc/free
		//std::vector<XPopupMenu> testv;
		//testv.emplace_back(tsMenuName, style);
		//auto tete = std::make_unique<XPopupMenu>(tsMenuName, style);
		//std::vector<std::unique_ptr<XPopupMenu>> testv;
		//testv.emplace_back(tete);
		//testv.emplace_back(tsMenuName, style);
		//std::vector<std::shared_ptr<XPopupMenu>> testv;
		//testv.emplace_back(std::make_shared<XPopupMenu>(tsMenuName, style));
	}
	// xpopup -d -> [MENU] [SWITCH]
	else if (flags[TEXT('d')])
	{
		const auto uMenuHash = std::hash<TString>{}(tsMenuName);

		if (uMenuHash == TEXT("mirc"_hash) || uMenuHash == TEXT("mircbar"_hash))
			throw Dcx::dcxException(TEXT("Command not supported with mirc or mircbar menus"));

		this->deleteMenu(p_Menu);
	}
	// xpopup -e -> [MENU] [SWITCH] [+FLAGS] [ID]
	else if (flags[TEXT('e')])
	{
		// executes a given menu command.
		if (numtok < 4)
			throw DcxExceptions::dcxInvalidArguments();

		const XSwitchFlags xFlags(input.getnexttok());
		const auto mID(input.getnexttokas<UINT>());

		if (xFlags[TEXT('p')])
		{
			// ID is a position.
			// menu must be open for this to work atm.
			TriggerMenuPos(Dcx::XPopups.getOwnerWindow(), p_Menu->getMenuHandle(), mID);
		}
		else {
			// ID is a command id
			TriggerMenuCommand(Dcx::XPopups.getOwnerWindow(), mID);
		}
	}
	// xpopup -g -> [MENU] [SWITCH] [+FLAGS] [ARGS]
	// xpopup -g -> [MENU] [SWITCH] [+a] [GID] [ID,IDn,IDn-IDn,:IDn...]
	// xpopup -g -> [MENU] [SWITCH] [+d] [GID,GIDn,GIDn-GIDn...]
	else if (flags[TEXT('g')])
	{
		//const XSwitchFlags xFlags(input.getnexttok());
		//const auto tsGID(input.getnexttok());
		//const auto nGID(tsGID.to_<UINT>());
		//auto tsIDs(input.getlasttoks());
		//const auto n = tsIDs.numtok(TSCOMMACHAR);
		//
		//if (!xFlags[L'+'])
		//	throw DcxExceptions::dcxInvalidFlag();
		//
		//if (xFlags[L'd'])
		//	tsIDs = tsGID;
		//
		//auto HandleIDRange = [=](TString tsID)
		//{
		//	UINT id_start = 0, id_end = 0;
		//	// id range is a range of command ids
		//	//const bool bCmds{ (tsID[0] == L':') };
		//	//if (bCmds)
		//	//	tsID.remove(L':');
		//
		//	if (tsID.numtok(TEXT('-')) == 2)
		//	{
		//		id_start = tsID.getfirsttok(1, TEXT('-')).to_<UINT>();
		//		id_end = tsID.getnexttokas<UINT>(TEXT('-'));
		//	}
		//	else
		//		id_start = id_end = tsID.to_<UINT>();
		//
		//	if (id_end < id_start)
		//		throw Dcx::dcxException(TEXT("Invalid ID : % (menu : %)"), id_end, tsMenuName);
		//	if (id_start == 0)
		//		throw Dcx::dcxException(TEXT("Invalid ID : % (menu : %)"), id_start, tsMenuName);
		//	if (id_end == 0)
		//		throw Dcx::dcxException(TEXT("Invalid ID : % (menu : %)"), id_end, tsMenuName);
		//
		//	for (auto id = id_start; id <= id_end; ++id)
		//	{
		//		if (xFlags[L'a'])
		//		{
		//			// add to group (creates new group if needed).
		//			if (const auto& grp = getGroup(nGID); !grp)
		//				addGroup(nGID);
		//
		//			{
		//				auto& grp = getGroup(nGID);
		//				if (!grp)
		//					throw DcxExceptions::dcxInvalidArguments();
		//
		//				grp.m_GroupIDs.emplace_back(id);
		//			}
		//		}
		//		else if (xFlags[L'd'])
		//		{
		//			// delete from group (deletes group if empty)
		//			deleteGroup(id);
		//		}
		//	}
		//};
		//if (n > 1)
		//{
		//	// multiple ids
		//	const auto itEnd = tsIDs.end();
		//	for (auto itStart = tsIDs.begin(TSCOMMACHAR); itStart != itEnd; ++itStart)
		//	{
		//		HandleIDRange(*itStart);
		//	}
		//}
		//else {
		//	// single id
		//	HandleIDRange(tsIDs);
		//}

		const XSwitchFlags xFlags(input.getnexttok());
		const auto tsGID(input.getnexttok());
		const auto tsIDs(input.getlasttoks());

		if (!xFlags[L'+'])
			throw DcxExceptions::dcxInvalidFlag();

		if (xFlags[L'a'])
		{
			// add to group (creates new group if needed).
			const auto nGID(tsGID.to_<UINT>());

			// create group is it doesnt exist.
			if (const auto& grp = getGroup(nGID); !grp)
				addGroup(nGID);

			auto& grp = getGroup(nGID);
			if (!grp)
				throw DcxExceptions::dcxInvalidArguments();

			// add ranges of id's to group
			Dcx::CallOnRange(tsIDs, INT_MAX, 0, [this, &grp](int id) {
				grp.m_GroupIDs.emplace_back(id);
				});
		}
		else if (xFlags[L'd'])
			Dcx::CallOnRange(tsGID, gsl::narrow_cast<int>(getGroups().size()), 0, [this, xFlags](int nGID) {
			// delete from group (deletes group if empty)
			deleteGroup(nGID);
				});
	}
	// xpopup -i -> [MENU] -i [FLAGS] [INDEX] [FILENAME]
	else if (flags[TEXT('i')])
	{
		if (numtok < 5)
			throw DcxExceptions::dcxInvalidArguments();

		auto himl = p_Menu->getImageList();
		if (!himl)
			throw DcxExceptions::dcxUnableToCreateImageList();

		const auto tsFlags(input.getnexttok());	// tok 3
		const auto tsIndex(input.getnexttok());	// tok 4
		auto filename(input.getlasttoks());		// tok 5, -1

		Dcx::dcxLoadIconRange(himl, filename, false, tsFlags, tsIndex);
	}
	// xpopup -j -> [MENU] [SWITCH]
	else if (flags[TEXT('j')])
	{
		p_Menu->destroyImageList();
	}
	// xpopup -l -> [MENU] [SWITCH] [N] [COLOR | default]
	// xpopup -l -> [MENU] [SWITCH] [N,N2,N3-N4...] [COLOR | default]
	else if (flags[TEXT('l')])
	{
		if (numtok < 4)
			throw DcxExceptions::dcxInvalidArguments();

		//const auto nColors(input.getnexttok());
		//const auto clr(input.getnexttok());
		//const auto clrref = clr.to_<COLORREF>();
		//
		//const auto itEnd = nColors.end();
		//for (auto itStart = nColors.begin(TSCOMMACHAR); itStart != itEnd; ++itStart)
		//{
		//	const auto tsLine(*itStart);
		//	const auto r = Dcx::make_range<int>(tsLine, gsl::narrow_cast<int>(XPopupMenu::MenuColours::XPMC_MAX) - 1);
		//
		//	if ((r.b < gsl::narrow_cast<int>(XPopupMenu::MenuColours::XPMC_MIN)) || (r.e < gsl::narrow_cast<int>(XPopupMenu::MenuColours::XPMC_MIN)) || (r.b > r.e))
		//		throw Dcx::dcxException(TEXT("Invalid index %."), tsLine);
		//
		//	for (const auto nColor : r)
		//	{
		//		if (clr == TEXT("default"))
		//			p_Menu->setDefaultColor(gsl::narrow_cast<XPopupMenu::MenuColours>(nColor));
		//		else
		//			p_Menu->setColor(gsl::narrow_cast<XPopupMenu::MenuColours>(nColor), clrref);
		//	}
		//}

		const auto nColors(input.getnexttok());
		const auto clr(input.getnexttok());
		const auto clrref = clr.to_<COLORREF>();

		Dcx::CallOnRange(nColors, gsl::narrow_cast<int>(XPopupMenu::MenuColours::XPMC_MAX) - 1, 0, [p_Menu, clr, clrref](int nColor) {
			if (clr == TEXT("default"))
				p_Menu->setDefaultColor(gsl::narrow_cast<XPopupMenu::MenuColours>(nColor));
			else
				p_Menu->setColor(gsl::narrow_cast<XPopupMenu::MenuColours>(nColor), clrref);
			});
	}
	// xpopup -m -> mirc -m
	else if (flags[TEXT('m')])
	{
		// do nothing in utf dll as this dll is mirc v7+ only.
	}
	// xpopup -M -> [MENU] [SWITCH] (TEXT)
	else if (flags[TEXT('M')])
	{
		p_Menu->setMarkedText(input.getlasttoks());	// tok 3, -1
	}
	// xpopup -p -> [MENU] [SWITCH] [COLORS]
	else if (flags[TEXT('p')])
	{
		if (numtok < 3)
			throw DcxExceptions::dcxInvalidArguments();

		const auto colors(input.getlasttoks());	// tok 3, -1

		auto i = 1U;
		for (const auto& tmp : colors)
		{
			if (tmp == TEXT("default"))
				p_Menu->setDefaultColor(gsl::narrow_cast<XPopupMenu::MenuColours>(i));
			else
				p_Menu->setColor(gsl::narrow_cast<XPopupMenu::MenuColours>(i), tmp.to_<COLORREF>());
			++i;
		}
	}
	// xpopup -r -> [MENU] [SWITCH]
	else if (flags[TEXT('r')])
	{
		setMenuRegionIfOpen();
		RedrawMenuIfOpen();
	}
	// xpopup -R -> [MENU] [SWITCH] [+FLAGS] (FLAG OPTIONS)
	else if (flags[TEXT('R')])
	{
		if (numtok < 3)
			throw DcxExceptions::dcxInvalidArguments();

		const XSwitchFlags xflags(input.getnexttok());	// tok 3

		if (!xflags[TEXT('+')])
			throw DcxExceptions::dcxInvalidFlag();

		if (xflags[TEXT('a')]) // Set Alpha value of menu. 0-255 (when menu is non active but mouse is still over another submenu)
		{
			const std::byte alpha{ (input.getnexttokas<UINT>() & 0xFF) };	// tok 4

			p_Menu->SetAlphaInactive(alpha);
		}
		else if (xflags[TEXT('A')]) // Set Alpha value of menu. 0-255 (for any time the conditions for +a are not met)
		{
			const std::byte alpha{ (input.getnexttokas<UINT>() & 0xFF) };	// tok 4

			p_Menu->SetAlphaDefault(alpha);
		}
		else if (xflags[TEXT('r')]) // Set Rounded Selector on/off
			p_Menu->SetRoundedSelector((input.getnexttokas<int>() > 0));	// tok 4
		else if (xflags[TEXT('R')]) // Set Rounded menu window on/off
			p_Menu->SetRoundedWindow((input.getnexttokas<int>() > 0));	// tok 4
		else if (xflags[TEXT('t')]) // enable/disable tooltips for menu
		{
			p_Menu->setTooltipsState((input.getnexttokas<int>() ? true : false));
		}
	}
	// xpopup -s -> [MENU] [SWITCH] [+FLAGS] [X] [Y] (OVER HWND)
	else if (flags[TEXT('s')])
	{
		if ((numtok < 5) || (!p_Menu))
			throw DcxExceptions::dcxInvalidArguments();

		const auto mflags = this->parseTrackFlags(input.getnexttok());	// tok 3
		auto x = input.getnexttokas<int>();								// tok 4
		auto y = input.getnexttokas<int>();								// tok 5

		/*
		Add offsetting for multiple monitor based on supplied hwnd this menu is to be associated with
		*/
		if (const auto hTrack = to_hwnd(input.getnexttokas<ULONG_PTR>()); (hTrack && IsWindow(hTrack)))
		{
			// map window relative pos ($mouse.x/y) to screen pos for TrackPopupMenuEx()
			POINT pt{ x, y };
			MapWindowPoints(hTrack, nullptr, &pt, 1);
			x = pt.x;
			y = pt.y;
		}
		else {
			// Adjust relative location to take multi-monitor into account
			MONITORINFO mi{};
			const auto hMon = MonitorFromWindow(mIRCLinker::getHWND(), MONITOR_DEFAULTTONEAREST);

			mi.cbSize = sizeof(mi);
			GetMonitorInfo(hMon, &mi);

			x += mi.rcMonitor.left;
			y += mi.rcMonitor.top;
		}

		const auto ID = TrackPopupMenuEx(p_Menu->getMenuHandle(), TPM_RETURNCMD | mflags, x, y, m_hMenuOwner, nullptr);

		mIRCLinker::exec(TEXT("//.signal -n XPopup-% %"), p_Menu->getName(), ID);
	}
	// xpopup -t -> [MENU] [SWITCH] [STYLE]
	else if (flags[TEXT('t')])
	{
		if (numtok < 3)
			throw DcxExceptions::dcxInvalidArguments();

		const auto style = XPopupMenu::parseStyle(input.getnexttok());	// tok 3

		p_Menu->setStyle(style);
	}
	// xpopup -x -> [MENU] [SWITCH] [+FLAGS]
	else if (flags[TEXT('x')])
	{
		if (numtok < 3)
			throw DcxExceptions::dcxInvalidArguments();

		p_Menu->setItemStyleString(input.getnexttok());
	}
}

TString XPopupMenuManager::parseIdentifier(const TString& input) const
{
	const auto numtok = input.numtok();
	const auto tsMenuName(input.getfirsttok(1));
	const auto prop(input.getnexttok());	// tok 2

	switch (const auto* const p_Menu = getMenuByName(tsMenuName, true); std::hash<TString>{}(prop))
	{
	case TEXT("ismenu"_hash):
	{
		bool bValid{ false };
		if (p_Menu)
		{
			switch (p_Menu->getNameHash())
			{
			case L"mirc"_hash:
			{
				bValid = m_bIsActiveMircPopup;
			}
			break;
			case L"mircbar"_hash:
			case L"scriptpopup"_hash:
			{
				bValid = m_bIsActiveMircMenubarPopup;
			}
			break;
			default:
			{
				bValid = (p_Menu->getMenuHandle() != nullptr);
			}
			break;
			}
		}
		return dcx_truefalse(bValid);
	}
	break;
	case TEXT("istooltips"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return dcx_truefalse(p_Menu->IsToolTipsEnabled());
	}
	break;
	case TEXT("menuname"_hash):
	{
		const auto i = tsMenuName.to_<size_t>();

		if (i > m_vpXPMenu.size())
			throw Dcx::dcxException(TEXT("Invalid index: %"), i);

		// Return number of menus.
		if (i == 0)
		{

			TString tsRes;
			tsRes += m_vpXPMenu.size();
			return tsRes;
		}
		// Return name of specified menu.
		else
			return gsl::at(m_vpXPMenu, i - 1)->getName();
	}
	break;
	case TEXT("menubar"_hash):
		break;
	case TEXT("style"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getStyleString();
	}
	break;
	case TEXT("exstyle"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getItemStyleString();
	}
	break;
	case TEXT("colours"_hash):
	case TEXT("colors"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getColorsString();
	}
	break;
	case TEXT("colour"_hash):
	case TEXT("color"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		if (numtok != 3)
			throw DcxExceptions::dcxInvalidArguments();

		const auto nColor = gsl::narrow_cast<XPopupMenu::MenuColours>(input.getnexttokas<UINT>());	// tok 3

		return p_Menu->getColorString(nColor);
	}
	break;
	case TEXT("isrounded"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return dcx_truefalse(p_Menu->IsRoundedSelector());
	}
	break;
	case TEXT("isroundedmenu"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return dcx_truefalse(p_Menu->IsRoundedWindow());
	}
	break;
	case TEXT("alpha"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		TString tsRes;
		tsRes += gsl::narrow_cast<uint8_t>(p_Menu->IsAlphaInactive());
		return tsRes;
	}
	break;
	case TEXT("alpha-default"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		TString tsRes;
		tsRes += gsl::narrow_cast<uint8_t>(p_Menu->IsAlphaDefault());
		return tsRes;
	}
	break;
	case TEXT("marked"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getMarkedText();
	}
	break;
	case TEXT("imagefile"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getBackBitmapFilename();
	}
	break;
	case TEXT("callback"_hash):
	{
		if (!p_Menu)
			throw Dcx::dcxException(TEXT("\"%\" doesn't exist, see /xpopup -c"), tsMenuName);

		return p_Menu->getCallback();
	}
	break;
	case TEXT("isopen"_hash):
	{
		if (!p_Menu)
			return TEXT("$false");

		//return dcx_truefalse(getFirstWin() != nullptr);

		//auto hWnd = getFirstWin();
		//if (!hWnd)
		//	return TEXT("$false");

		//auto hTmp = getWindowsMenu(hWnd);
		//if (!hTmp)
		//	return TEXT("$false");

		//if (hTmp != p_Menu->getMenuHandle())
		//	return TEXT("$false");

		//return TEXT("$true");

		//auto xMenu = getMenuByHandle(hTmp);
		//if (!xMenu)
		//	return TEXT("$false");

		//if (xMenu->getNameHash() == p_Menu->getNameHash())
		//	return TEXT("$true");

		//return TEXT("$false");

		for (auto& hWnd : this->getGlobalMenuWindowList())
		{
			if (p_Menu->getMenuHandle() == getWindowsMenu(hWnd))
				return TEXT("$true");
		}
		return TEXT("$false");
	}
	break;
	case 0:
	default:
		throw Dcx::dcxException(TEXT("Unknown prop \"%\""), prop);
	}
	return {};
}

const int XPopupMenuManager::parseMPopup(const TString& input)
{
	if (input.numtok() < 2)
		throw DcxExceptions::dcxInvalidArguments();

	const auto uMenuHash = std::hash<TString>{}(input.getfirsttok(1));
	const auto iEnable = input.getnexttokas<int>();	// tok 2
	const auto tsCallback(input.getnexttok());

	if (uMenuHash == TEXT("mirc"_hash))
	{
		m_bIsActiveMircPopup = (iEnable == 1);
		if (!tsCallback.empty())
			m_mIRCPopupMenu->setCallback(tsCallback);
	}
	else if (uMenuHash == TEXT("mircbar"_hash))
	{
		if (iEnable == 1)
		{
			m_bIsActiveMircMenubarPopup = true;
			if (!tsCallback.empty())
			{
				m_mIRCMenuBar->setCallback(tsCallback);
				m_mIRCScriptMenu->setCallback(tsCallback);
			}
		}
		else {
			m_bIsActiveMircMenubarPopup = false;
			XPopupMenu::cleanMenu(GetMenu(mIRCLinker::getHWND()));
	}
}
	return 3;
		}

void XPopupMenuManager::addMenu(XPopupMenu* const p_Menu)
{
#if defined(XPOPUP_USE_UNIQUEPTR)
	if (p_Menu)
		this->m_vpXPMenu.emplace_back(p_Menu);
#else
	if (p_Menu)
		this->m_vpXPMenu.push_back(p_Menu);
#endif
}

void XPopupMenuManager::deleteMenu(const XPopupMenu* const p_Menu) noexcept
{
	if (this->m_vpXPMenu.empty())
		return;

	//auto itStart = this->m_vpXPMenu.begin();
	//auto itEnd = this->m_vpXPMenu.end();
	//
	//while (itStart != itEnd) {
	//
	//	if (*itStart == p_Menu) {
	//
	//		delete *itStart;
	//		this->m_vpXPMenu.erase(itStart);
	//		return;
	//	}
	//
	//	++itStart;
	//}

	//const auto itEnd = this->m_vpXPMenu.end();
	//const auto itGot = std::find(this->m_vpXPMenu.begin(), itEnd, p_Menu);
	//if (itGot != itEnd)
	//{
	//	delete *itGot;
	//	this->m_vpXPMenu.erase(itGot);
	//}

#if defined(XPOPUP_USE_UNIQUEPTR)
	Dcx::eraseIfFound(m_vpXPMenu, p_Menu);
#else
	if (Dcx::eraseIfFound(m_vpXPMenu, p_Menu))
		delete p_Menu;
#endif
}

void XPopupMenuManager::clearMenus() noexcept
{
#if !defined(XPOPUP_USE_UNIQUEPTR)
	for (const auto& a : this->m_vpXPMenu)
		delete a;
#endif

	this->m_vpXPMenu.clear();
}

XPopupMenu* XPopupMenuManager::getMenuByHash(_In_ const std::size_t uHash, _In_ const bool bCheckSpecial) const noexcept
{
	if (bCheckSpecial)
	{
		if (uHash == TEXT("mircbar"_hash))
			return getmIRCMenuBar();
		else if (uHash == TEXT("mirc"_hash))
			return getmIRCPopup();
		else if (uHash == TEXT("scriptpopup"_hash))
			return getmIRCScriptMenu();
	}

	for (const auto& x : m_vpXPMenu)
	{
		if (x)
		{
#if defined(XPOPUP_USE_UNIQUEPTR)
			if (x->getNameHash() == uHash)
				return x.get();
#else
			if (x->getNameHash() == uHash)
				return x;
#endif
		}
	}
	return nullptr;
}

XPopupMenu* XPopupMenuManager::getMenuByName(_In_ const TString& tsName, _In_ const bool bCheckSpecial) const noexcept
{
	return getMenuByHash(std::hash<TString>{}(tsName), bCheckSpecial);
}

/*
 * Retrieves a menu by the handle.
 */
XPopupMenu* XPopupMenuManager::getMenuByHandle(_In_opt_ const HMENU hMenu) const noexcept
{
	if (!hMenu)
		return nullptr;

	// Special cases
	if (auto pMenu = getmIRCMenuBar(); pMenu)
	{
		if (hMenu == pMenu->getMenuHandle())
			return pMenu;
	}
	if (auto pMenu = getmIRCPopup(); pMenu)
	{
		if (hMenu == pMenu->getMenuHandle())
			return pMenu;
	}
	if (auto pMenu = getmIRCScriptMenu(); pMenu)
	{
		if (hMenu == pMenu->getMenuHandle())
			return pMenu;
}

	for (const auto& x : this->m_vpXPMenu)
	{
		if (x)
		{
#if defined(XPOPUP_USE_UNIQUEPTR)
			if (hMenu == x->getMenuHandle())
				return x.get();
#else
			if (hMenu == x->getMenuHandle())
				return x;
#endif
		}
	}

	//if (auto itGet = m_vpAllOpenMenus.find(hMenu); itGet != m_vpAllOpenMenus.end())
	//	return itGet->second;

	for (const auto& a : m_vpAllMenus)
	{
		if (hMenu == a.first)
			return a.second;
	}
	return nullptr;
	}

XPopupMenu* XPopupMenuManager::getMenuByHWND(const HWND mHwnd) const noexcept
{
	if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
	{
		if (auto xMenu = Dcx::XPopups.getMenuByHandle(hMenu); xMenu)
			return xMenu;
	}
	return nullptr;
}

XPopupMenuItem* XPopupMenuManager::_getMenuItemByID(_In_opt_ const HMENU hMenu, _In_ const UINT id, _In_ BOOL bByPos) const noexcept
{
	if (!hMenu)
		return nullptr;

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_DATA;
	if (GetMenuItemInfoW(hMenu, id, bByPos, &mii))
	{
		if (auto* p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		{
			if (Dcx::XPopups.isItemValid(p_Item))
				return p_Item;
		}
	}
	return nullptr;
}

XPopupMenuItem* XPopupMenuManager::getMenuItemByID(_In_opt_ const HMENU hMenu, _In_ const int id) const noexcept
{
	if (id == -1)
		return nullptr;

	return _getMenuItemByID(hMenu, gsl::narrow_cast<UINT>(id), TRUE);
}

XPopupMenuItem* XPopupMenuManager::getMenuItemByCommandID(_In_opt_ const HMENU hMenu, _In_ const UINT id) const noexcept
{
	return _getMenuItemByID(hMenu, id, FALSE);
}


DcxMenuItemGroup& XPopupMenuManager::getGroup(UINT nID) noexcept
{
	static DcxMenuItemGroup gEmpty;
	auto& grps = getGroups();
	for (auto& a : grps)
	{
		if (nID == a.m_ID)
			return a;
	}
	return gEmpty;
}

const DcxMenuItemGroup& XPopupMenuManager::getGroup(UINT nID) const noexcept
{
	const static DcxMenuItemGroup gEmpty;
	const auto& grps = getGroups();
	for (const auto& a : grps)
	{
		if (nID == a.m_ID)
			return a;
	}
	return gEmpty;
}

bool XPopupMenuManager::addGroup(UINT mID)
{
	DcxMenuItemGroup tmp;
	tmp.m_ID = mID;
	getGroups().emplace_back(tmp);

	return true;
}

void XPopupMenuManager::deleteGroup(UINT mID)
{
	if (auto& grp = getGroup(mID); grp)
	{
		auto itEnd = grp.m_GroupIDs.end();
		auto itGet = std::find(grp.m_GroupIDs.begin(), itEnd, mID);
		if (itGet != itEnd)
			grp.m_GroupIDs.erase(itGet);

		if (grp.m_GroupIDs.empty())
		{
			auto& grps = getGroups();
			Dcx::eraseIfFound(grps, grp);
		}
	}
}

HMENU XPopupMenuManager::getWindowsMenu(_In_opt_ HWND mHwnd) noexcept
{
	if (!mHwnd)
		return nullptr;

	return reinterpret_cast<HMENU>(SendMessage(mHwnd, MN_GETHMENU, 0, 0));
}

HWND XPopupMenuManager::getHWNDfromHMENU(_In_opt_ HMENU hMenu) noexcept
{
	if (!hMenu)
		return nullptr;

	std::scoped_lock lk(g_ListLock);
	for (auto& m : getGlobalMenuWindowList())
	{
		if (hMenu == getWindowsMenu(m))
			return m;
	}
	return nullptr;
}

std::vector<HWND>& XPopupMenuManager::getGlobalMenuWindowList() noexcept
{
	static std::vector<HWND> winlist;

	return winlist;
}

HWND XPopupMenuManager::getBackWin()
{
	std::scoped_lock lk(g_ListLock);
	if (const auto& m = getGlobalMenuWindowList(); !m.empty())
		return m.back();
	return nullptr;
}

HWND XPopupMenuManager::getFirstWin()
{
	std::scoped_lock lk(g_ListLock);
	if (const auto& m = getGlobalMenuWindowList(); !m.empty())
		return m.front();
	return nullptr;
}

void XPopupMenuManager::AddBackWin(HWND hwnd)
{
	std::scoped_lock lk(g_ListLock);
	getGlobalMenuWindowList().emplace_back(hwnd);
}

void XPopupMenuManager::RemoveBackWin()
{
	std::scoped_lock lk(g_ListLock);
	if (auto& m = getGlobalMenuWindowList(); !m.empty())
		m.pop_back();
}

void XPopupMenuManager::TriggerMenuItem(_In_opt_ HWND hOwner, _In_opt_ HMENU hMenu, _In_ UINT mPos, _In_ bool bByPos) noexcept
{
	if (!IsWindow(hOwner))
		return;

	if (bByPos)
	{
		if (!hMenu)
			return;

		MENUINFO mi{};
		mi.cbSize = sizeof(MENUINFO);
		mi.fMask = MIM_STYLE;
		if (!GetMenuInfo(hMenu, &mi))
			return;

		if (dcx_testflag(mi.dwStyle, MNS_NOTIFYBYPOS))
			SendMessage(hOwner, WM_MENUCOMMAND, mPos, reinterpret_cast<LPARAM>(hMenu));
		else
		{
			const auto cmdID = GetMenuItemID(hMenu, mPos);
			if (cmdID == UINT_MAX)
				return;

			SendMessage(hOwner, WM_COMMAND, MAKEWPARAM(cmdID, 0), 0);
		}
	}
	else {
		// no HMENU so mPos is a CommandID
		SendMessage(hOwner, WM_COMMAND, MAKEWPARAM(mPos, 0), 0);
	}
}

void XPopupMenuManager::SetMenuAlphaToDefault(_In_opt_ HWND mHwnd) noexcept
{
	if (!mHwnd)
		return;

	if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
		return;

	//if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
	//	dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);

	BYTE bAlpha{};
	DWORD dwFlags{ LWA_ALPHA };
	GetLayeredWindowAttributes(mHwnd, nullptr, &bAlpha, &dwFlags);

	if (bAlpha != gsl::narrow_cast<BYTE>(Dcx::m_CurrentMenuAlphaDefault))
		SetLayeredWindowAttributes(mHwnd, 0, gsl::narrow_cast<BYTE>(Dcx::m_CurrentMenuAlphaDefault), LWA_ALPHA); // 0xCC = 80% Opaque
}

void XPopupMenuManager::SetMenuAlphaToInactive(_In_opt_ HWND mHwnd) noexcept
{
	if (!mHwnd)
		return;

	if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
		return;

	BYTE bAlpha{};
	DWORD dwFlags{ LWA_ALPHA };
	GetLayeredWindowAttributes(mHwnd, nullptr, &bAlpha, &dwFlags);

	if (bAlpha != gsl::narrow_cast<BYTE>(Dcx::m_CurrentMenuAlphaInactive))
		SetLayeredWindowAttributes(mHwnd, 0, gsl::narrow_cast<BYTE>(Dcx::m_CurrentMenuAlphaInactive), LWA_ALPHA); // 0xCC = 80% Opaque
}

void XPopupMenuManager::setCheckState(_In_opt_ HMENU hMenu, _In_ UINT mPos, _In_ BOOL bByPos, _In_ bool bCheck) noexcept
{
	if (!hMenu)
		return;

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_STATE;
	if (!GetMenuItemInfoW(hMenu, mPos, bByPos, &mii))
		return;
	if (bCheck)
		mii.fState |= MFS_CHECKED;
	else
		mii.fState &= ~MFS_CHECKED;

	SetMenuItemInfoW(hMenu, mPos, bByPos, &mii);
}

/*
 * Check if menu handle is a custom menu (don't include converted mIRC menus)
 */
const bool XPopupMenuManager::isCustomMenu(_In_opt_ const HMENU hMenu) const noexcept
{
	if (!hMenu)
		return false;

	for (const auto& x : this->m_vpXPMenu)
	{
		if (x)
		{
			if (hMenu == x->getMenuHandle())
				return true;
		}
	}
	return false;
}

const bool XPopupMenuManager::isMenuBarMenu(_In_opt_ const HMENU hMenu, _In_opt_ const HMENU hMatch)
{
	if (!hMenu || !hMatch)
		return false;

	const auto n = GetMenuItemCount(hMenu);

	for (auto i = decltype(n){0}; i < n; ++i)
	{
		if (const auto hTemp = GetSubMenu(hMenu, i); hTemp)
		{
			if (hTemp == hMatch)
				return true;

			if (isMenuBarMenu(hTemp, hMatch))
				return true;
		}
	}

	return false;
}

const bool XPopupMenuManager::isItemValid(_In_opt_ const XPopupMenuItem* const pItem) const noexcept
{
	if (!pItem)
		return false;

	for (const auto& a : m_vpAllMenus)
	{
		if (const auto b = a.second; b)
		{
			if (b->isItemValid(pItem))
				return true;
		}
	}

	if (m_mIRCMenuBar && m_mIRCMenuBar->isItemValid(pItem))
		return true;
	if (m_mIRCPopupMenu && m_mIRCPopupMenu->isItemValid(pItem))
		return true;
	if (m_mIRCScriptMenu && m_mIRCScriptMenu->isItemValid(pItem))
		return true;
	for (const auto& a : m_vpXPMenu)
	{
		if (a && a->isItemValid(pItem))
			return true;
	}
	return false;
}

const UINT XPopupMenuManager::parseTrackFlags(const TString& flags) noexcept
{
	UINT iFlags = 0;
	const XSwitchFlags xflags(flags);

	if (!xflags[TEXT('+')])
		return 0;

	if (xflags[TEXT('b')])
		iFlags |= TPM_BOTTOMALIGN;
	if (xflags[TEXT('c')])
		iFlags |= TPM_CENTERALIGN;
	if (xflags[TEXT('l')])
		iFlags |= TPM_LEFTALIGN;
	if (xflags[TEXT('m')])
		iFlags |= TPM_LEFTBUTTON;
	if (xflags[TEXT('n')])
		iFlags |= TPM_RIGHTBUTTON;
	if (xflags[TEXT('r')])
		iFlags |= TPM_RIGHTALIGN;
	if (xflags[TEXT('t')])
		iFlags |= TPM_TOPALIGN;
	if (xflags[TEXT('v')])
		iFlags |= TPM_VCENTERALIGN;

	return iFlags;
}

/*
 * Parses the menu information and returns a valid XPopupMenu.
 */
void XPopupMenuManager::LoadPopupsFromXML(const TiXmlElement* const popups, const TiXmlElement* popup, const TString& popupName, const TString& popupDataset)
{
	if (!popups)
		throw DcxExceptions::dcxInvalidArguments();

	if (!popup)
	{
		// Find the dataset with the name we want.
		for (auto element = popups->FirstChildElement("popup"); element; element = element->NextSiblingElement("popup"))
		{
			if (const TString name(element->Attribute("name")); name == popupDataset)
			{
				popup = element;
				break;
			}
		}
	}

	// Dataset not found.
	if (!popup)
		throw Dcx::dcxException(TEXT("No Popup Dataset %"), popupDataset);

	// Destroy a menu which already exists
	if (const auto* const menu = Dcx::XPopups.getMenuByName(popupName, false); menu)
		Dcx::XPopups.deleteMenu(menu);

	// Find global styles branch
	auto globalStyles = popups->FirstChildElement("styles");

	// Move to "all" branch
	if (globalStyles)
		globalStyles = globalStyles->FirstChildElement("all");
	else
		globalStyles = nullptr;

	// Create menu with style (from specific or global)
	const auto style = XPopupMenu::parseStyle(GetMenuAttributeFromXML("style", popup, globalStyles));
	// Ook: this needs looked at, should be protected....
	//const auto menu = new XPopupMenu(popupName, style);
	auto menu = std::make_unique<XPopupMenu>(popupName, style);

	if (queryIntAttribute(popup, "version") > 0)
	{
		VectorOfIcons vIcons;
		// Parse icons
		if (const auto* xIcons = popup->FirstChildElement("icons"); xIcons)
		{
			for (auto xIcon = xIcons->FirstChildElement("icon"); xIcon; xIcon = xIcon->NextSiblingElement("icon"))
			{
				xmlIcon xi;
				xi.xIcon = xIcon;
				xi.tsID = L"0";
				xi.tsType = L"menu";

				vIcons.push_back(xi);
			}
		}
		menu->fromXml(popups, popup, vIcons);
	}
	else {
		const static Dcx::CodeValue<const char*, XPopupMenu::MenuColours> colors[] = {
			{ XPopupMenu::MenuColours::XPMC_BACKGROUND, "bgcolour" },
			{ XPopupMenu::MenuColours::XPMC_ICONBOX, "iconcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX, "cbcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_DISABLED, "discbcolour"},
			{ XPopupMenu::MenuColours::XPMC_SELECTIONBOX_DISABLED, "disselcolour"},
			{ XPopupMenu::MenuColours::XPMC_TEXT_DISABLED, "distextcolour"},
			{ XPopupMenu::MenuColours::XPMC_SELECTIONBOX, "selcolour"},
			{ XPopupMenu::MenuColours::XPMC_SELECTIONBOX_BORDER, "selbordercolour"},
			{ XPopupMenu::MenuColours::XPMC_SEPARATOR, "separatorcolour"},
			{ XPopupMenu::MenuColours::XPMC_TEXT, "textcolour"},
			{ XPopupMenu::MenuColours::XPMC_SELECTEDTEXT, "seltextcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK, "cbtickcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME, "cbframecolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK_DISABLED, "cbdistickcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME_DISABLED, "cbdisframecolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_HOT, "cbhotcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK_HOT, "cbhottickcolour"},
			{ XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME_HOT, "cbhotframecolour"},
			{ XPopupMenu::MenuColours::XPMC_BORDER, "bordercolour"},
			{ XPopupMenu::MenuColours::XPMC_VSEPARATOR, "vseparatorcolour"},
		};

		for (const auto& tmp : colors)
		{
			if (auto tsAttr(GetMenuAttributeFromXML(tmp.value, popup, globalStyles)); !tsAttr.empty())
			{
				mIRCLinker::eval(tsAttr, tsAttr);
				if (!tsAttr.empty())
					menu->setColor(tmp.code, tsAttr.to_<COLORREF>());
			}
		}

		// Set background image if CUSTOM style used
		if ((style == XPopupMenu::MenuStyle::XPMS_CUSTOM) || (style == XPopupMenu::MenuStyle::XPMS_CUSTOMBIG))
		{
			if (TString tsBkg(queryEvalAttribute(popup, "background")); !tsBkg.empty())
			{
				if (const auto hBitmap = dcxLoadBitmap(nullptr, tsBkg); hBitmap)
					menu->setBackBitmap(hBitmap, tsBkg);
			}
		}

		// Parse icons
		if (const auto* xIcons = popup->FirstChildElement("icons"); xIcons)
		{
			for (auto xIcon = xIcons->FirstChildElement("icon"); xIcon; xIcon = xIcon->NextSiblingElement("icon"))
			{
				// Flags
				const TString flags(queryAttribute(xIcon, "flags", "+"));
				const TString indexes(queryAttribute(xIcon, "index", "0"));

				// Filename
				if (const TString tsSrc(queryEvalAttribute(xIcon, "src")); !tsSrc.empty())
				{
					TString command;
					_ts_sprintf(command, TEXT("% -i % % %"), popupName, flags, indexes, tsSrc);
					Dcx::XPopups.parseCommand(command, menu.get());
				}
			}
		}

		if (!LoadPopupItemsFromXML(menu.get(), menu->getMenuHandle(), popup))
			throw Dcx::dcxException(TEXT("Unable to load menu items: %"), popupName);
	}

	// Successfully created a menu.
	Dcx::XPopups.addMenu(menu.release());
}

/*
 * Function to append submenu items into a menu.
 * This method is recursive in order to parse submenus correctly.
 */
const bool XPopupMenuManager::LoadPopupItemsFromXML(XPopupMenu* menu, HMENU hMenu, const TiXmlElement* const items)
{
	if ((!menu) || (!hMenu) || (!items))
		return false;

	// Iterate through each child Element.
	for (const auto* element = items->FirstChildElement("item"); element; element = element->NextSiblingElement("item"))
	{
		MENUITEMINFO mii{};
		const auto nPos = gsl::narrow_cast<UINT>(GetMenuItemCount(hMenu)) + 1U;

		mii.cbSize = sizeof(MENUITEMINFO);

		std::unique_ptr<XPopupMenuItem> item;
		const TString caption(element->Attribute("caption"));

		if (caption == TEXT('-'))
		{
			mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE;
			mii.fType = MFT_OWNERDRAW | MFT_SEPARATOR;

			item = std::make_unique<XPopupMenuItem>(menu, true);
		}
		else {
			const auto mID = gsl::narrow_cast<UINT>(queryIntAttribute(element, "id"));
			const auto mIcon = queryIntAttribute(element, "icon") - 1;
			const XSwitchFlags xState(TString(element->Attribute("state")));

			mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE | MIIM_ID;
			mii.fType = MFT_OWNERDRAW;
			mii.wID = mID;

			// Checked
			if (xState[TEXT('c')])
				mii.fState |= MFS_CHECKED;

			// Gray
			if (xState[TEXT('g')])
				mii.fState |= MFS_GRAYED;

			// Submenu
			if (element->FirstChildElement("item"))
			{
				if (mii.hSubMenu)
					DestroyMenu(mii.hSubMenu);

				mii.fMask |= MIIM_SUBMENU;
				mii.hSubMenu = CreatePopupMenu();

				XPopupMenuManager::LoadPopupItemsFromXML(menu, mii.hSubMenu, element);
			}

			// TODO: command
			item = std::make_unique<XPopupMenuItem>(menu, caption, mIcon, (mii.hSubMenu != nullptr));
			item->setCheckToggle(xState[TEXT('C')]);
		}

		// item never nullptr here
		mii.dwItemData = reinterpret_cast<ULONG_PTR>(item.get());
		menu->m_vpMenuItem.push_back(item.release());
		InsertMenuItem(hMenu, nPos, TRUE, &mii);
	}

	return true;
}

const TString XPopupMenuManager::GetMenuAttributeFromXML(const char* const attrib, const TiXmlElement* const popup, const TiXmlElement* const global)
{
	if (!attrib || !popup)
		return {};

	const TString tmp(popup->Attribute(attrib));

	// Specific menu attribute set, ignore global.
	if (!tmp.empty())
		return tmp;

	// Try to find global style.
	if (!global)
		return tmp;

	return TString(global->Attribute(attrib));
}

#if DCX_CUSTOM_MENUS
void XPopupMenuManager::dcxCheckMenuHover() noexcept
{
	// make a copy of list to avoid it being modified elsewhere.
	if (auto v(getGlobalMenuWindowList()); !v.empty())
		dcxCheckMenuHover2(v.back());
}

void XPopupMenuManager::dcxCheckMenuHover2(HWND win) noexcept
{
	static POINT savedpt{};

	if (!win || !IsWindow(win))
		return;

	if (const Dcx::dcxCursorPos pt; pt)
	{
		if (const Dcx::dcxWindowRect rc(win); rc)
		{
			if (PtInRect(&rc, pt))
			{
				// over window...
				if (pt == savedpt)
				{
					// hover!
					PostMessage(win, WM_NCMOUSEHOVER, HTMENU, Dcx::dcxMAKELPARAM(pt.x, pt.y));
				}
			}
		}
		savedpt = pt;
	}
}

LRESULT CALLBACK XPopupMenuManager::mIRCMenusWinProc(HWND mHwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// Incase execution somehow ends up here without this pointer being set.
	if (!g_OldmIRCMenusWindowProc)
		return DefWindowProc(mHwnd, uMsg, wParam, lParam);

	const WindowMessages mm = gsl::narrow_cast<WindowMessages>(uMsg);

	switch (mm)
	{
	case WindowMessages::eWM_NCCREATE:
	{
		dcxlParam(LPCREATESTRUCT, cs);

		cs->dwExStyle |= WS_EX_LAYERED | WS_EX_COMPOSITED;
	}
	break;

	case WindowMessages::eWM_CREATE:
	{
		{
			dcxlParam(LPCREATESTRUCT, cs);
			cs->dwExStyle |= WS_EX_LAYERED | WS_EX_COMPOSITED;

			// If cs->lpCreateParams is nullptr then this is the first menu window
			// otherwise its an unknown structure?

			// check for previous menu...
			if (!getGlobalMenuWindowList().empty())
			{
				// change previous window.
				if (auto parent = getBackWin(); parent)
				{
					// make sure previous menu is layered.
					if (const auto dwStyle = dcxGetWindowExStyle(parent); !dcx_testflag(dwStyle, WS_EX_LAYERED))
						dcxSetWindowExStyle(parent, dwStyle | WS_EX_LAYERED);
				}
			}
		}

		if (!g_toolTipWin)
		{
			static TCHAR szTest[] = L"tooltip...";
			g_toolTipWin = CreateTrackingToolTip(100, mHwnd, &szTest[0]);
		}

#if DCX_USE_TESTCODE
		//const DWM_WINDOW_CORNER_PREFERENCE preference = DWMWCP_ROUNDSMALL;
		//Dcx::DwmModule.dcxDwmSetWindowAttribute(mHwnd, DWMWA_WINDOW_CORNER_PREFERENCE, &preference, sizeof(preference));

		//MARGINS mi{};
		//mi.cxRightWidth = XPMI_BOXRPAD;
		//mi.cxLeftWidth = XPMI_BOXLPAD;
		//Dcx::DwmModule.dcxDwmExtendFrameIntoClientArea(mHwnd, &mi);

		//const DWMNCRENDERINGPOLICY policy = DWMNCRP_USEWINDOWSTYLE;
		//Dcx::DwmModule.dcxDwmSetWindowAttribute(mHwnd, DWMWA_NCRENDERING_POLICY, &policy, sizeof(policy));

		//DWM_BLURBEHIND bb{};
		//bb.dwFlags = DWM_BB_ENABLE;
		//bb.fEnable = TRUE;
		//bb.hRgnBlur = nullptr;
		//Dcx::DwmModule.dcxDwmEnableBlurBehindWindow(mHwnd, &bb);
#endif

		// add this window to list.
		AddBackWin(mHwnd);

		//const auto lRes = CallWindowProc(g_OldmIRCMenusWindowProc, mHwnd, uMsg, wParam, lParam);
		//if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
		//	dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);
		//return lRes;
	}
	break;

	case WindowMessages::eWM_DESTROY:
	{
		if (getGlobalMenuWindowList().empty())
			break;

		// remove ourselfs.
		RemoveBackWin();

		if (!getGlobalMenuWindowList().empty())
		{
			// get previous menu window.
			if (auto parent = getBackWin(); parent)
				SetMenuAlphaToDefault(parent);
		}
		else {
			if (g_toolTipWin)
			{
				DestroyWindow(g_toolTipWin);
				g_toolTipWin = nullptr;
			}
		}
	}
	break;

#if DCX_USE_TESTCODE
	//case WindowMessages::eWM_DWMCOMPOSITIONCHANGED:
	//{
	//	const MARGINS mi{ -1 };
	//	Dcx::DwmModule.dcxDwmExtendFrameIntoClientArea(mHwnd, &mi);
	//}
	//break;

	//case WindowMessages::eWM_UAHINITMENU:
	//{
	//	//if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
	//	//	dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);
	//
	//	const auto lRes = CallWindowProc(g_OldmIRCMenusWindowProc, mHwnd, uMsg, wParam, lParam);
	//	if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
	//		dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);
	//	SetMenuAlphaToDefault(mHwnd);
	//	return lRes;
	//}
	//break;
#endif

	// code for rounded windows etc..
	case WindowMessages::eWM_SIZE:
	{
		// message is sent AFTER the window is resized.
		// this is client area size, we need window rect

		//if (!Dcx::m_CurrentMenuRounded)
		//	break;

		Dcx::XPopups.setMenuRegion(mHwnd);
	}
	break;

	case WindowMessages::eMN_SELECTITEM:
	{
		switch (const auto val = gsl::narrow_cast<MenuSelectStates>(wParam); val)
		{
		default:
		{
			const auto id = gsl::narrow_cast<int>(wParam);
			if (!dcxHoverTimer.is_running())
			{
				// hide any current tooltip
				if (g_toolTipWin && IsWindow(g_toolTipWin))
					Dcx::dcxToolTip_TrackActivate(g_toolTipWin, FALSE, &g_toolItem);

				if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
				{
					if (auto p_Item = Dcx::XPopups.getMenuItemByID(hMenu, id); p_Item)
					{
						if (p_Item->IsTooltipsEnabled())
						{
							// start thread to check for hover...
							if (!getGlobalMenuWindowList().empty())
							{
								const Dcx::dcxCursorPos pt;
								const Dcx::dcxWindowRect rc(mHwnd);

								if (PtInRect(&rc, pt))
									dcxHoverTimer.start(1200, XPopupMenuManager::dcxCheckMenuHover);
							}
						}
					}
				}
			}
			// popup menus for menu items...
			// message sent to owner window for menu?
			//WM_MENURBUTTONUP
			//TrackPopupMenuEx(? , TPM_RECURSE | TPM_RETURNCMD, ? , ? , ? , ? );
			if (GetKeyState(VK_LBUTTON) < 0)
			{
				if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
				{
					if (auto xItem = Dcx::XPopups.getMenuItemByID(hMenu, id); xItem)
					{
						switch (auto eStyle = gsl::narrow_cast<MainMenuStyle>(xItem->getStyle2()); eStyle)
						{
						case MainMenuStyle::XPMS_TRACK_THEMED:
						case MainMenuStyle::XPMS_TRACK:
						{
							auto xMenu = xItem->getParentMenu();
							if (!xMenu)
								break;

							if (RECT rcItem = xMenu->getMenuItemValueRect(mHwnd, hMenu, id); !IsRectEmpty(&rcItem))
							{
								if (const Dcx::dcxCursorPos pos(mHwnd); PtInRect(&rcItem, pos))
								{
									auto xDiff = pos.x;
									if (dcx_testflag(xMenu->getItemStyle(), XPS_VERTICALSEP))
										xDiff += XPMI_BOXRPAD;

									xItem->m_uProgressValue = gsl::narrow_cast<UINT>((gsl::narrow_cast<double>(xDiff) - rcItem.left) / ((gsl::narrow_cast<double>(rcItem.right) - rcItem.left) / 100.0));

									// redraw item.
									RedrawWindow(mHwnd, &rcItem, nullptr, RDW_UPDATENOW | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE /*| RDW_ERASE*/);
								}
							}
						}
						break;
						default:
							break;
						}
					}
				}
			}
		}
		break;
		case MenuSelectStates::NotOverMenu:
		{
			// if cursor NOT over menu, make all menus default alpha.
			if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
				dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);

			if (Dcx::m_CurrentMenuAlphaInactive == Dcx::m_CurrentMenuAlphaDefault)
				break;

			// iterate through all saved hwnds & make all default alpha.
			for (const auto& win : getGlobalMenuWindowList())
				SetMenuAlphaToDefault(win);
		}
		break;
		case MenuSelectStates::OverScrollDownButton:
		case MenuSelectStates::OverScrollUpButton:
		{
		}
		break;
		}

		//if (wParam != UINT_MAX)
		//{
		//	const auto id = gsl::narrow_cast<int>(wParam);
		//	if (!dcxHoverTimer.is_running())
		//	{
		//		// hide any current tooltip
		//		if (g_toolTipWin && IsWindow(g_toolTipWin))
		//			Dcx::dcxToolTip_TrackActivate(g_toolTipWin, FALSE, &g_toolItem);
		//
		//		if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
		//		{
		//			if (auto p_Item = Dcx::XPopups.getMenuItemByID(hMenu, id); p_Item)
		//			{
		//				if (p_Item->IsTooltipsEnabled())
		//				{
		//					// start thread to check for hover...
		//					if (!getGlobalMenuWindowList().empty())
		//					{
		//						const Dcx::dcxCursorPos pt;
		//						const Dcx::dcxWindowRect rc(mHwnd);
		//
		//						if (PtInRect(&rc, pt))
		//							dcxHoverTimer.start(1200, XPopupMenuManager::dcxCheckMenuHover);
		//					}
		//				}
		//			}
		//		}
		//	}
		//	// popup menus for menu items...
		//	// message sent to owner window for menu?
		//	//WM_MENURBUTTONUP
		//	//TrackPopupMenuEx(? , TPM_RECURSE | TPM_RETURNCMD, ? , ? , ? , ? );
		//	if (GetKeyState(VK_LBUTTON) < 0)
		//	{
		//		if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
		//		{
		//			if (auto xItem = Dcx::XPopups.getMenuItemByID(hMenu, id); xItem)
		//			{
		//				switch (auto eStyle = gsl::narrow_cast<MainMenuStyle>(xItem->getStyle2()); eStyle)
		//				{
		//				case MainMenuStyle::XPMS_TRACK_THEMED:
		//				case MainMenuStyle::XPMS_TRACK:
		//				{
		//					auto xMenu = xItem->getParentMenu();
		//					if (!xMenu)
		//						break;
		//
		//					if (RECT rcItem = xMenu->getMenuItemValueRect(mHwnd, hMenu, id); !IsRectEmpty(&rcItem))
		//					{
		//						if (const Dcx::dcxCursorPos pos(mHwnd); PtInRect(&rcItem, pos))
		//						{
		//							auto xDiff = pos.x;
		//							if (dcx_testflag(xMenu->getItemStyle(), XPS_VERTICALSEP))
		//								xDiff += XPMI_BOXRPAD;
		//
		//							xItem->m_uProgressValue = gsl::narrow_cast<UINT>((gsl::narrow_cast<double>(xDiff) - rcItem.left) / ((gsl::narrow_cast<double>(rcItem.right) - rcItem.left) / 100.0));
		//
		//							// redraw item.
		//							RedrawWindow(mHwnd, &rcItem, nullptr, RDW_UPDATENOW | RDW_FRAME | RDW_INTERNALPAINT | RDW_INVALIDATE /*| RDW_ERASE*/);
		//						}
		//					}
		//				}
		//				break;
		//				default:
		//					break;
		//				}
		//			}
		//		}
		//	}
		//}
		//else
		//	// if cursor NOT over menu, make all menus default alpha.
		//{
		//	if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
		//		dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);
		//
		//	if (Dcx::m_CurrentMenuAlphaInactive == Dcx::m_CurrentMenuAlphaDefault)
		//		break;
		//
		//	// iterate through all saved hwnds & make all default alpha.
		//	for (const auto& win : getGlobalMenuWindowList())
		//		SetMenuAlphaToDefault(win);
		//}
	}
	break;

	case WindowMessages::eMN_FINDMENUWINDOWFROMPOINT:
	{
		if (const auto dwStyle = dcxGetWindowExStyle(mHwnd); !dcx_testflag(dwStyle, WS_EX_LAYERED))
			dcxSetWindowExStyle(mHwnd, dwStyle | WS_EX_LAYERED);

		if (Dcx::m_CurrentMenuAlphaInactive == Dcx::m_CurrentMenuAlphaDefault)
			break;

		const auto lRes = CallWindowProc(g_OldmIRCMenusWindowProc, mHwnd, uMsg, wParam, lParam);
		auto menu_hwnd = to_hwnd(lRes);

		bool bAfter = false;

		// if the returned hwnd is nullptr
		// set alpha to default.
		if (!menu_hwnd)
			bAfter = true;

		for (const auto& win : getGlobalMenuWindowList())
		{
			// if this hwnd matches the returned hwnd
			// set alpha to default.
			if (win == menu_hwnd)
				bAfter = true;

			if (bAfter)
				SetMenuAlphaToDefault(win);
			else
				SetMenuAlphaToInactive(win);
		}

		return lRes;
	}
	break;

	case WindowMessages::eWM_NCMOUSEHOVER:
	{
		if (dcxHoverTimer.is_running())
			dcxHoverTimer.stop();

		if (g_toolTipWin && IsWindow(g_toolTipWin))
		{
			if (auto hMenu = getWindowsMenu(mHwnd); hMenu)
			{
				const POINT pt{ GET_X_LPARAM(lParam) , GET_Y_LPARAM(lParam) };
				if (const auto id = MenuItemFromPoint(mHwnd, hMenu, pt); id >= 0)
				{
					if (auto p_Item = Dcx::XPopups.getMenuItemByID(hMenu, id); p_Item)
					{
						if (p_Item->IsTooltipsEnabled())
						{
							g_toolItem.lpszText = const_cast<TCHAR*>(p_Item->getItemTooltipText().to_wchr());
							Dcx::dcxToolTip_SetToolInfo(g_toolTipWin, &g_toolItem);
							if (!p_Item->getItemTooltipText().empty())
							{
								Dcx::dcxToolTip_TrackActivate(g_toolTipWin, TRUE, &g_toolItem);
								Dcx::dcxToolTip_TrackPosition(g_toolTipWin, pt.x + 10, pt.y - 20);
							}
						}
					}
				}
			}
		}
		return 0;
	}
	break;

	// This enables halting the menu closing &/or item selection.
	case WindowMessages::eMN_BUTTONUP:
	{
		// detect item selection.
		auto hMenu = getWindowsMenu(mHwnd);
		if (!hMenu)
			break;
		
		switch (const auto iID = gsl::narrow_cast<MenuSelectStates>(wParam); iID)
		{
		case MenuSelectStates::OverScrollDownButton:
		case MenuSelectStates::OverScrollUpButton:
		{

		}
		break;
		default:
		{
			auto xItem = Dcx::XPopups.getMenuItemByID(hMenu, gsl::narrow_cast<int>(iID));
			if (!xItem)
				break;

			if (!xItem->IsCheckToggle())
				break;

			if (auto xMenu = xItem->getParentMenu(); xMenu)
			{
				switch (xMenu->getNameHash())
				{
				case L"dialog"_hash:
				{
					// This is a dialog menu, send the message back to trigger on dialog events etc..

					TriggerMenuPos(Dcx::XPopups.getOwnerWindow(), hMenu, gsl::narrow_cast<UINT>(wParam));

					// redraw menu to update the visible state incase this command changes something in the menu its self.
					RedrawMenuIfOpen();
					return 0L;
				}
				break;
				// check toggle doesnt really work for mirc menus other than dialog & custom
				// the command id's change every time the menu changes, making it hard to determine which item was clicked.
				// and we can only send a single command back
				// could embed an id in the item text allowing a constant id to send to a callback alias.
				// Edit: solved by embedding an id in the text which can be sent back.
				//case L"mirc"_hash:
				//case L"mircbar"_hash:
				//case L"scriptpopup"_hash:
				//	break;
				default:
				{
					if (const TString tsCallback(xMenu->getCallback()); !tsCallback.empty())
					{
						TString tsRes;

						// notify callback alias that an item has been clicked that has the toggle setting.
						switch (gsl::narrow_cast<MainMenuStyle>(xItem->getStyle2()))
						{
						case MainMenuStyle::XPMS_PROGRESS:
						case MainMenuStyle::XPMS_TRACK:
						case MainMenuStyle::XPMS_PROGRESS_THEMED:
						case MainMenuStyle::XPMS_TRACK_THEMED:
						{
							const auto uValue = xMenu->getMenuItemPossibleValue(mHwnd, hMenu, gsl::narrow_cast<UINT>(wParam));

							mIRCLinker::eval(tsRes, L"$%(%,%,checksel,%)", tsCallback, xMenu->getName(), xItem->getCommandID(), uValue);
						}
						break;
						default:
						{
							mIRCLinker::eval(tsRes, L"$%(%,%,checksel)", tsCallback, xMenu->getName(), xItem->getCommandID());
						}
						break;
						}

						auto handleState = [xMenu, hMenu, wParam](const TString& tsIDs)
						{
							switch (tsIDs.numtok())
							{
							case 1:
							{
								// one id assume its a group id.
								const auto nGroup = tsIDs.getfirsttok(1).to_<UINT>();

								if (const auto& grp = Dcx::XPopups.getGroup(nGroup); grp)
								{
									for (const auto& gID : grp.m_GroupIDs)
									{
										TString tsPath;
										if (auto gMenu = xMenu->CommandIDToPath(gID, tsPath); gMenu)
											setCheckState(gMenu, gID, FALSE, false);
									}
								}
								setCheckState(hMenu, gsl::narrow_cast<UINT>(wParam), TRUE, true);
							}
							break;
							case 2:
							{
								// two ids assume its a position range.
								const auto nFirst = tsIDs.getfirsttok(1).to_<UINT>() - 1;
								const auto nLast = tsIDs.getnexttokas<UINT>() - 1;

								CheckMenuRadioItem(hMenu, nFirst, nLast, gsl::narrow_cast<UINT>(wParam), MF_BYPOSITION);
							}
							break;
							default:
							{
								// no ids, just check this item.
								setCheckState(hMenu, gsl::narrow_cast<UINT>(wParam), TRUE, true);
							}
							break;
							}
						};
						switch (std::hash<TString>()(tsRes.getfirsttok(1)))
						{
							// if alias returns "$true" then simply halt menu closing (its assumed the script has done whatever needed doing)
						case L"$true"_hash:
							return 0L;
						default:
							break;
						case L"opts"_hash:
						{
							// tsRes == <+flags> <flag args>
							const XSwitchFlags xFlags(tsRes.getnexttok());
							auto tsArgs(tsRes.getlasttoks());

							bool bRedraw = false;

							// set item value (can be combined with either +c or +u)
							// if +v <flag args> == <value> <item text>
							// if +c <flag args> == (<id1> (id2))
							// if +u <flag args> ==
							// if +vc <flag args> == (<id1> (id2))$chr(1)<value> <item text>
							// if +vu <flag args> == <value> <item text>
							if (xFlags[L'v'])
							{
								TString tsText;
								if (xFlags[L'c'])
									tsText = tsArgs.getfirsttok(2, L'\1').trim();
								else
									tsText = tsArgs.trim();
								xItem->m_uProgressValue = tsText.getfirsttok(1).to_<UINT>();
								xItem->setItemText(tsText.getlasttoks());

								bRedraw = true;
							}
							// set item checked (cant be used with +u)
							if (xFlags[L'c'])
							{
								const TString tsText(tsArgs.getfirsttok(1, L'\1').trim());
								handleState(tsText);
							}
							// set item unchecked (cant be used with +c)
							else if (xFlags[L'u'])
								setCheckState(hMenu, gsl::narrow_cast<UINT>(wParam), TRUE, false);

							if (bRedraw)
								RedrawMenuItem(mHwnd, hMenu, gsl::narrow_cast<UINT>(wParam));
							return 0L;
						}
						break;
						// if the alias returns "msg" then send the menu selection back to the menus owner & halt menu closing.
						case L"msg"_hash:
						{
							TriggerMenuPos(Dcx::XPopups.getOwnerWindow(), hMenu, gsl::narrow_cast<UINT>(wParam));

							// redraw menu to update the visible state incase this command changes something in the menu its self.
							RedrawMenuIfOpen();
							return 0L;
						}
						// change items value to match returned text
						// if item type is set as progress or track then change pos of bar instead.
						case L"value"_hash:
						{
							const auto tsText(tsRes.getlasttoks());

							xItem->m_uProgressValue = tsText.getfirsttok(1).to_<UINT>();
							xItem->setItemText(tsText.getlasttoks());

							RedrawMenuItem(mHwnd, hMenu, gsl::narrow_cast<UINT>(wParam));
							return 0L;
						}
						case L"check"_hash:
						{
							handleState(tsRes.getlasttoks());
							return 0L;
						}
						case L"uncheck"_hash:
						{
							setCheckState(hMenu, gsl::narrow_cast<UINT>(wParam), TRUE, false);
							return 0L;
						}
						}
					}
				}
				break;
				}
			}
		}
		break;
		}
	}
	break;

	case WindowMessages::eWM_PRINT:
	{
		const auto lRes = CallWindowProc(g_OldmIRCMenusWindowProc, mHwnd, uMsg, wParam, lParam);

		// for debugging
		//enum class testit
		//{
		//	ePRF_CHECKVISIBLE = PRF_CHECKVISIBLE,
		//	ePRF_NONCLIENT = PRF_NONCLIENT,
		//	ePRF_CLIENT = PRF_CLIENT,
		//	ePRF_CHILDREN = PRF_CHILDREN,
		//	ePRF_ERASEBKGND = PRF_ERASEBKGND,
		//	ePRF_OWNED = PRF_OWNED
		//};
		//const auto tt = gsl::narrow_cast<testit>(lParam);

		if (auto xMenu = Dcx::XPopups.getMenuByHWND(mHwnd); xMenu)
			xMenu->DrawBorder(mHwnd, reinterpret_cast<HDC>(wParam));
		return lRes;
	}
	break;

	case WindowMessages::eWM_NCPAINT:
	{
		if (const auto xMenu = Dcx::XPopups.getMenuByHWND(mHwnd); xMenu)
		{
			if (xMenu->DrawBorder(mHwnd))
				return 0L;
		}
	}
	break;

	default:
		break;
	}

	return CallWindowProc(g_OldmIRCMenusWindowProc, mHwnd, uMsg, wParam, lParam);
}
#endif
