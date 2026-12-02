/*!
 * \file xpopupmenu.cpp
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
#include "Classes/xpopup/xpopupmenu.h"
#include "Classes/xpopup/xmenubar.h"
#include "Dcx.h"

 // menu class name is "#32768"

XPopupMenu::XPopupMenu(const TString& tsMenuName, MenuStyle mStyle)
	: XPopupMenu(tsMenuName, CreatePopupMenu())
{
	m_MenuStyle = mStyle;

	if (!XPopupMenuManager::m_vpAllMenus.contains(m_hMenu)) //this shouldnt be needed? as this is done in constructor below.
		XPopupMenuManager::m_vpAllMenus[m_hMenu] = this;
}

XPopupMenu::XPopupMenu(const TString& tsMenuName, MenuStyle mStyle, const TString& tsCallback)
	: XPopupMenu(tsMenuName, mStyle)
{
	m_tsCallback = tsCallback;
}

XPopupMenu::XPopupMenu(const TString& tsName, HMENU hMenu)
	: m_hMenu(hMenu), m_tsMenuName(tsName), m_menuNameHash(std::hash<TString>{}(tsName)), m_bDestroyHMENU(m_menuNameHash != TEXT("mircbar"_hash) && m_menuNameHash != TEXT("dialog"_hash) && m_menuNameHash != TEXT("scriptpopup"_hash))
{
	if (!XPopupMenuManager::m_vpAllMenus.contains(m_hMenu))
		XPopupMenuManager::m_vpAllMenus[m_hMenu] = this;
}

XPopupMenu::~XPopupMenu()
{
	if (this->m_bAttachedToMenuBar)
		this->detachFromMenuBar(nullptr);

	this->clearAllMenuItems();

	this->m_hBitmap.reset();

	XPopupMenuManager::m_vpAllMenus.erase(m_hMenu);

	//if (m_hMenu && m_menuNameHash != TEXT("mircbar"_hash) && m_menuNameHash != TEXT("dialog"_hash))
	//	DestroyMenu(this->m_hMenu);

	// Ook: possible fix for `Commands` menu failing after dcx is unloaded. (needs looked at more)
	//if (m_hMenu && m_menuNameHash != TEXT("mircbar"_hash) && m_menuNameHash != TEXT("dialog"_hash) && m_menuNameHash != TEXT("scriptpopup"_hash))
	//	DestroyMenu(this->m_hMenu);

	if (m_hMenu && IsHMENUDestrucible())
		DestroyMenu(this->m_hMenu);

	destroyImageList();
}

void XPopupMenu::parseXPopCommand(const TString& input)
{
	//const XSwitchFlags flags(input.gettok(2));
	//const auto path(input.getfirsttok(1, TSTABCHAR).gettok(3, -1).trim());	// tok 1
	//const auto path_toks = path.numtok();
	//
	//HMENU hMenu = nullptr;
	//
	// Item Positions
	//if (path_toks == 1)
	//	hMenu = m_hMenu;
	//else {
	//	hMenu = parsePath(path.gettok(1, gsl::narrow_cast<ptrdiff_t>(path_toks - 1)), m_hMenu);
	//
	//	if (!hMenu)
	//		throw DcxExceptions::dcxInvalidPath();
	//}
	//// this should never be null here.
	//if (!hMenu)
	//	throw Dcx::dcxException(TEXT("Menu is NULL."));
	//
	//const auto numtok = input.numtok();
	//const auto tabtoks = input.numtok(TSTABCHAR);
	//const auto tsTabTwo(input.getlasttoks().trim());	// tok 2, -1
	//const auto toks_in_tab_two = tsTabTwo.numtok();
	//auto nPos = path.gettok(gsl::narrow_cast<ptrdiff_t>(path_toks)).to_int() - 1;
	//
	//// xpop -a - [MENU] [SWITCH] [PATH] [TAB] [+FLAGS] [ID] [ICON] ItemText (: Command) ([TAB] [TOOLTIP])
	//if (flags[TEXT('a')])
	//{
	//	if ((tabtoks < 2) || (toks_in_tab_two < 4))
	//		throw DcxExceptions::dcxInvalidArguments();
	//
	//	const XSwitchFlags xflags(tsTabTwo.getfirsttok(1));		// tok 1 [+FLAGS]
	//	const auto mID = tsTabTwo.getnexttokas<UINT>();		// tok 2 [ID]
	//	const auto nIcon = tsTabTwo.getnexttokas<int>() - 1;	// tok 3 [ICON]
	//
	//	TString tsItemText, tsTooltip;
	//	//TString itemcom;
	//
	//	{
	//		const auto itemtext(tsTabTwo.getlasttoks());			// tok 4, -1 ItemText....
	//
	//		if (tsTabTwo.numtok(TSTABCHAR) > 1)
	//		{
	//			tsItemText = itemtext.getfirsttok(1, TSTABCHAR).trim();
	//			tsTooltip = itemtext.getlasttoks().trim();
	//		}
	//		else
	//			tsItemText = itemtext;
	//
	//		// Ook: this never seems to be used....
	//		//if (tsItemText.numtok(TEXT(':')) > 1)
	//		//{
	//		//	const TString tsTmp(tsItemText.getfirsttok(1, TEXT(':')).trim());
	//		//	itemcom = tsItemText.getnexttok(TEXT(':')).trim();
	//		//	tsItemText = tsTmp;
	//		//}
	//	}
	//
	//	if (nPos == -1)
	//		nPos += GetMenuItemCount(hMenu) + 1;
	//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//
	//	std::unique_ptr<XPopupMenuItem> p_Item;
	//
	//	if (tsItemText == TEXT('-'))
	//	{
	//		mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE;
	//		mii.fType = MFT_OWNERDRAW | MFT_SEPARATOR;
	//
	//		p_Item = std::make_unique<XPopupMenuItem>(this, true);
	//	}
	//	else {
	//		mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE | MIIM_ID;
	//		mii.fType = MFT_OWNERDRAW;
	//		mii.wID = mID;
	//
	//		if (!xflags[TEXT('+')])
	//			throw DcxExceptions::dcxInvalidFlag();
	//
	//		// submenu
	//		if (xflags[TEXT('s')])
	//		{
	//			mii.fMask |= MIIM_SUBMENU;
	//			if (mii.hSubMenu)
	//				DestroyMenu(mii.hSubMenu);
	//
	//			mii.hSubMenu = CreatePopupMenu();
	//
	//			if (!mii.hSubMenu)
	//				throw Dcx::dcxException(TEXT("Failed to create submenu."));
	//		}
	//		if (xflags[TEXT('c')])
	//			mii.fState |= MFS_CHECKED;
	//		if (xflags[TEXT('g')])
	//			mii.fState |= MFS_GRAYED;
	//
	//		p_Item = std::make_unique<XPopupMenuItem>(this, tsItemText, tsTooltip, nIcon, (mii.hSubMenu != nullptr));
	//
	//		if (xflags[TEXT('r')])
	//		{
	//			mii.fType |= MFT_RADIOCHECK;
	//			p_Item->setRadioCheck(true);
	//		}
	//
	//		p_Item->setCheckToggle(xflags[TEXT('C')]);
	//	}
	//
	//	mii.dwItemData = reinterpret_cast<ULONG_PTR>(p_Item.get());
	//	this->m_vpMenuItem.push_back(p_Item.release());
	//	InsertMenuItem(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
	//}
	//// xpop -c - [MENU] [SWITCH] [PATH]
	//else if (flags[TEXT('c')])
	//{
	//	if (numtok < 3)
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_SUBMENU | MIIM_DATA;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (mii.hSubMenu)
	//	{
	//		this->deleteAllItemData(mii.hSubMenu);
	//		DestroyMenu(mii.hSubMenu);
	//	}
//
	//	mii.hSubMenu = CreatePopupMenu();
//
	//	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		p_Item->setSubMenu(TRUE);
//
	//	mii.fMask = MIIM_SUBMENU;
//
	//	SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
	//}
	//// xpop -d - [MENU] [SWITCH] [PATH]
	//else if (flags[TEXT('d')])
	//{
	//	if (numtok < 3)
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_SUBMENU | MIIM_DATA;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (mii.hSubMenu)
	//	{
	//		this->deleteAllItemData(mii.hSubMenu);
	//		DestroyMenu(mii.hSubMenu);
	//	}
//
	//	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		p_Item->setSubMenu(FALSE);
//
	//	mii.hSubMenu = nullptr;
	//	mii.fMask = MIIM_SUBMENU;
//
	//	SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
	//}
	//// xpop -f - [MENU] [SWITCH] [PATH]
	//else if (flags[TEXT('f')])
	//{
	//	if (numtok < 3)
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_SUBMENU | MIIM_DATA;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (mii.hSubMenu)
	//	{
	//		this->deleteAllItemData(mii.hSubMenu);
	//		DestroyMenu(mii.hSubMenu);
	//	}
//
	//	if (const auto* const p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		this->deleteMenuItemData(p_Item, nullptr);
//
	//	DeleteMenu(hMenu, gsl::narrow_cast<UINT>(nPos), MF_BYPOSITION);
	//}
	//// xpop -i - [MENU] [SWITCH] [PATH] [TAB] [ICON]
	//else if (flags[TEXT('i')])
	//{
	//	if ((tabtoks < 2) || (toks_in_tab_two < 1))
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	const auto nIcon = tsTabTwo.to_int();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_DATA;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		p_Item->setItemIcon(nIcon);
	//}
	//// xpop -s - [MENU] [SWITCH] [PATH] [TAB] [+FLAGS]
	//// xpop -s - [MENU] [SWITCH] [PATH] [TAB] +r [FIRST] [LAST]
	//else if (flags[TEXT('s')])
	//{
	//	if ((tabtoks < 2) || (toks_in_tab_two < 1))
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	const XSwitchFlags xflags(tsTabTwo.getfirsttok(1));
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	const auto p_Item = getMenuItem(hMenu, nPos);
	//	if (!p_Item)
	//		throw DcxExceptions::dcxInvalidItem();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_STATE;
//
	//	// Flags may be empty, so no error if + is misssing.
	//	if (xflags[TEXT('+')])
	//	{
	//		if (xflags[TEXT('c')])
	//			mii.fState |= MFS_CHECKED;
	//		if (xflags[TEXT('g')])
	//			mii.fState |= MFS_GRAYED;
//
	//		p_Item->setCheckToggle(xflags[TEXT('C')]);
//
	//		if (xflags[TEXT('r')])
	//		{
	//			const auto nFirst = tsTabTwo.getnexttokas<UINT>() - 1;
	//			const auto nLast = tsTabTwo.getnexttokas<UINT>() - 1;
	//			CheckMenuRadioItem(hMenu, nFirst, nLast, nPos, MF_BYPOSITION);
	//		}
	//		if (xflags[TEXT('R')])
	//			Dcx::XPopups.RedrawMenuIfOpen();
	//	}
	//	else
	//		p_Item->setCheckToggle(false);
//
	//	SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
	//}
	//// xpop -t - [MENU] [SWITCH] [PATH] [TAB] Itemtext
	//else if (flags[TEXT('t')])
	//{
	//	if ((tabtoks < 2) || (toks_in_tab_two < 1))
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_DATA | MIIM_STATE | MIIM_SUBMENU | MIIM_FTYPE | MIIM_ID;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		p_Item->setItemText(tsTabTwo);
//
	//	// this is to make sure system resets the measurement of the itemwidth on next display
	//	DeleteMenu(hMenu, gsl::narrow_cast<UINT>(nPos), MF_BYPOSITION);
	//	InsertMenuItem(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
	//}
	//// xpop -T - [MENU] [SWITCH] [PATH] [TAB] (text)
	//else if (flags[TEXT('T')])
	//{
	//	if (tabtoks < 2)
	//		throw DcxExceptions::dcxInvalidArguments();
//
	//	if (nPos < 0)
	//		throw DcxExceptions::dcxInvalidPath();
//
	//	MENUITEMINFO mii{};
	//	mii.cbSize = sizeof(MENUITEMINFO);
	//	mii.fMask = MIIM_DATA;
//
	//	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
	//		throw Dcx::dcxException("Unable to get menu item info");
//
	//	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
	//		p_Item->setItemTooltip(tsTabTwo);
	//}

	// new version
	// all commands have the general syntax
	// [MENU] [SWITCH] [PATH] [TAB] [DATA]
	// [PATH] could be:
	//	1: a normal path - 3 4 3
	//		same as the old version, menu is gotten by parsePath()
	//	2: a command id - :455
	//		menu is gotten by CommandIDToPath()
	//		path var is adjusted to be normal 3 4 3 style
	//	3: a group id - =4
	//		menu can have many diff values depending on the grouped items
	//		groups are created by /xpop -g command.
	//	4: a selection of these - 3 4 3,:455,=4
	//

	const auto fullpath(input.getfirsttok(1, TSTABCHAR).gettok(3, -1).trim());	// tok 1

	for (TString path(fullpath.getfirsttok(1, TSCOMMACHAR)); !path.empty(); path = fullpath.getnexttok(TSCOMMACHAR))
	{
		auto path_toks = path.numtok();
		HMENU hMenu = nullptr;

		switch (path[0])
		{
		case L':':
		{
			// CommandID
			const auto mID = path.right(-1).to_<UINT>();
			path.clear();
			hMenu = CommandIDToPath(mID, path);
			path_toks = path.numtok();
		}
		break;

		case L'=':
		{
			// GID
			const auto gid = path.right(-1).to_<UINT>();
			for (const auto& a : Dcx::XPopups.getGroups())
			{
				if (gid == a.m_ID)
				{
					// found matching group
					// proccess all id's in group. (id's are positions, or command id's)
					for (const auto& id : a.m_GroupIDs)
					{
						TString tsNewInput;
						_ts_sprintf(tsNewInput, L"% :%\t%", input.gettok(1, 2), id, input.getlasttoks());
						parseXPopCommand(tsNewInput);
					}
					return;
				}
			}
			throw DcxExceptions::dcxInvalidPath();
		}
		break;

		default:
		{
			// Item Positions
			if (path_toks == 1)
				hMenu = m_hMenu;
			else {
				hMenu = parsePath(path.gettok(1, gsl::narrow_cast<ptrdiff_t>(path_toks - 1)), m_hMenu);

				if (!hMenu)
					throw DcxExceptions::dcxInvalidPath();
			}
		}
		break;
		}

		// this should never be null here.
		if (!hMenu)
			throw Dcx::dcxException(TEXT("Menu is NULL."));

		const XSwitchFlags flags(input.gettok(2));
		const auto numtok = input.numtok();
		const auto tabtoks = input.numtok(TSTABCHAR);
		const auto tsTabTwo(input.getlasttoks().trim());	// tok 2, -1
		const auto toks_in_tab_two = tsTabTwo.numtok();
		const auto nPos = path.gettok(gsl::narrow_cast<ptrdiff_t>(path_toks)).to_int() - 1;

		// xpop -a - [MENU] [SWITCH] [PATH] [TAB] [+FLAGS] [ID] [ICON] ItemText (: Command) ([TAB] [TOOLTIP])
		if (flags[TEXT('a')])
		{
			// [PATH] cant be GID for this command.
			if ((tabtoks < 2) || (toks_in_tab_two < 4))
				throw DcxExceptions::dcxInvalidArguments();

			xpop_a(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -c - [MENU] [SWITCH] [PATH]
		else if (flags[TEXT('c')])
		{
			if (numtok < 3)
				throw DcxExceptions::dcxInvalidArguments();

			xpop_c(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -d - [MENU] [SWITCH] [PATH]
		else if (flags[TEXT('d')])
		{
			if (numtok < 3)
				throw DcxExceptions::dcxInvalidArguments();

			xpop_d(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -f - [MENU] [SWITCH] [PATH]
		else if (flags[TEXT('f')])
		{
			if (numtok < 3)
				throw DcxExceptions::dcxInvalidArguments();

			xpop_f(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -i - [MENU] [SWITCH] [PATH] [TAB] [ICON]
		else if (flags[TEXT('i')])
		{
			if ((tabtoks < 2) || (toks_in_tab_two < 1))
				throw DcxExceptions::dcxInvalidArguments();

			xpop_i(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -s - [MENU] [SWITCH] [PATH] [TAB] [+FLAGS]
		// xpop -s - [MENU] [SWITCH] [PATH] [TAB] +r [FIRST] [LAST]
		else if (flags[TEXT('s')])
		{
			if ((tabtoks < 2) || (toks_in_tab_two < 1))
				throw DcxExceptions::dcxInvalidArguments();

			xpop_s(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -t - [MENU] [SWITCH] [PATH] [TAB] Itemtext
		else if (flags[TEXT('t')])
		{
			if ((tabtoks < 2) || (toks_in_tab_two < 1))
				throw DcxExceptions::dcxInvalidArguments();

			xpop_t(hMenu, nPos, path, tsTabTwo);
		}
		// xpop -T - [MENU] [SWITCH] [PATH] [TAB] (text)
		else if (flags[TEXT('T')])
		{
			if (tabtoks < 2)
				throw DcxExceptions::dcxInvalidArguments();

			xpop_T(hMenu, nPos, path, tsTabTwo);
		}
	}
}

void XPopupMenu::parseXPopIdentifier(const TString& input, const refString<TCHAR, MIRC_BUFFER_SIZE_CCH>& szReturnValue) const
{
	const auto numtok = input.numtok();
	const auto propHash = std::hash<TString>{}(input.getfirsttok(2));		// tok 2
	const auto path(input.getlasttoks());		// tok 3, -1

	if (numtok < 3)
		throw DcxExceptions::dcxInvalidArguments();

	// [NAME] [ID] [PROP] [PATH]
	switch (propHash)
	{
	case TEXT("num"_hash):
	{
		HMENU hMenu = nullptr;
		if (path == TEXT("root"))
			hMenu = m_hMenu;
		else
			hMenu = parsePath(path, m_hMenu);

		if (!hMenu)
			throw Dcx::dcxException("Unable to get menu");

		const auto i = GetMenuItemCount(hMenu);
		_ts_snprintf(szReturnValue, TEXT("%d"), i);
	}
	break;
	case TEXT("text"_hash):
	case TEXT("tooltip"_hash):
	case TEXT("icon"_hash):
	{
		if (MENUITEMINFO mii{}; getMenuInfo(MIIM_DATA, path, mii))
		{
			const auto* const p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData);
			if (p_Item == nullptr)
				throw Dcx::dcxException("Unable to get menu data");

			if (propHash == TEXT("text"_hash))
				szReturnValue = p_Item->getItemText().to_chr();
			else if (propHash == TEXT("tooltip"_hash))
				szReturnValue = p_Item->getItemTooltipText().to_chr();
			else if (propHash == TEXT("icon"_hash))
			{
				const auto i = p_Item->getItemIcon() + 1;
				_ts_snprintf(szReturnValue, TEXT("%d"), i);
			}
		}
	}
	break;
	case TEXT("checked"_hash):
	case TEXT("enabled"_hash):
	{
		if (MENUITEMINFO mii{}; getMenuInfo(MIIM_STATE, path, mii))
		{
			if (propHash == TEXT("checked"_hash))
				szReturnValue = dcx_truefalse(dcx_testflag(mii.fState, MFS_CHECKED));
			else if (propHash == TEXT("enabled"_hash))
				szReturnValue = dcx_truefalse(!dcx_testflag(mii.fState, MFS_GRAYED));
		}
	}
	break;
	case TEXT("submenu"_hash):
	{
		if (MENUITEMINFO mii{}; getMenuInfo(MIIM_SUBMENU, path, mii))
		{
			if (mii.hSubMenu)
				szReturnValue = TEXT('1');
			else
				szReturnValue = TEXT('0');
		}
	}
	break;
	default:
		throw Dcx::dcxException("Unknown Property");
	}
}

HIMAGELIST& XPopupMenu::getImageList() noexcept
{
	if (!m_hImageList)
		m_hImageList = ImageList_Create(16, 16, ILC_COLOR32 | ILC_MASK, 1, 0);

	return m_hImageList;
}

void XPopupMenu::destroyImageList() noexcept
{
	if (this->m_hImageList)
		ImageList_Destroy(this->m_hImageList);

	this->m_hImageList = nullptr;
}

TString XPopupMenu::getStyleString() const
{
	switch (getStyle())
	{
	case XPopupMenu::MenuStyle::XPMS_OFFICE2003:
		return TEXT("office2003");
	case XPopupMenu::MenuStyle::XPMS_OFFICE2003_REV:
		return TEXT("office2003rev");
	case XPopupMenu::MenuStyle::XPMS_OFFICEXP:
		return TEXT("officeXP");
	case XPopupMenu::MenuStyle::XPMS_ICY:
		return TEXT("icy");
	case XPopupMenu::MenuStyle::XPMS_ICY_REV:
		return TEXT("icyrev");
	case XPopupMenu::MenuStyle::XPMS_GRADE:
		return TEXT("grade");
	case XPopupMenu::MenuStyle::XPMS_GRADE_REV:
		return TEXT("graderev");
	case XPopupMenu::MenuStyle::XPMS_VERTICAL:
		return TEXT("vertical");
	case XPopupMenu::MenuStyle::XPMS_VERTICAL_REV:
		return TEXT("verticalrev");
	case XPopupMenu::MenuStyle::XPMS_NORMAL:
		return TEXT("normal");
	case XPopupMenu::MenuStyle::XPMS_CUSTOM:
		return TEXT("custom");
	case XPopupMenu::MenuStyle::XPMS_BUTTON:
		return TEXT("button");
	case XPopupMenu::MenuStyle::XPMS_BUTTON_REV:
		return TEXT("buttonrev");
	case XPopupMenu::MenuStyle::XPMS_BUTTON_THEMED:
		return TEXT("button_themed");
	case XPopupMenu::MenuStyle::XPMS_BUTTON_REV_THEMED:
		return TEXT("buttonrev_themed");
	case XPopupMenu::MenuStyle::XPMS_CUSTOMBIG:
		return TEXT("custombig");
	default:
		return TEXT("unknown");
	}
}

TString XPopupMenu::getColorsString() const
{
	TString tsRes;
	_ts_sprintf(tsRes, TEXT("% % % % % % % % % % % % % % % % % % % %"), getColor(XPopupMenu::MenuColours::XPMC_BACKGROUND), getColor(XPopupMenu::MenuColours::XPMC_ICONBOX),
		getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX), getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_DISABLED), getColor(XPopupMenu::MenuColours::XPMC_SELECTIONBOX_DISABLED),
		getColor(XPopupMenu::MenuColours::XPMC_TEXT_DISABLED), getColor(XPopupMenu::MenuColours::XPMC_SELECTIONBOX), getColor(XPopupMenu::MenuColours::XPMC_SELECTIONBOX_BORDER),
		getColor(XPopupMenu::MenuColours::XPMC_SEPARATOR), getColor(XPopupMenu::MenuColours::XPMC_TEXT), getColor(XPopupMenu::MenuColours::XPMC_SELECTEDTEXT),
		getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK), getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME), getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK_DISABLED),
		getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME_DISABLED), getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_HOT),
		getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_TICK_HOT), getColor(XPopupMenu::MenuColours::XPMC_CHECKBOX_FRAME_HOT), getColor(XPopupMenu::MenuColours::XPMC_BORDER),
		getColor(XPopupMenu::MenuColours::XPMC_VSEPARATOR)
	);
	return tsRes;
}

void XPopupMenu::setColor(const MenuColours nColor, const COLORREF clrColor) noexcept
{
	switch (nColor)
	{
	case MenuColours::XPMC_BACKGROUND:
		this->m_MenuColors.m_clrBack = clrColor;
		break;

	case MenuColours::XPMC_ICONBOX:
		m_MenuColors.m_clrBox = clrColor;
		m_MenuColors.m_clrLightBox = XPopupMenuItem::LightenColor(200, m_MenuColors.m_clrBox);
		break;

	case MenuColours::XPMC_CHECKBOX:
		this->m_MenuColors.m_clrCheckBox.m_clrBackground = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME:
		this->m_MenuColors.m_clrCheckBox.m_clrFrame = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_TICK:
		this->m_MenuColors.m_clrCheckBox.m_clrTick = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledBackground = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledFrame = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_TICK_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledTick = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotBackground = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotFrame = clrColor;
		break;

	case MenuColours::XPMC_CHECKBOX_TICK_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotTick = clrColor;
		break;

	case MenuColours::XPMC_SELECTIONBOX_DISABLED:
		this->m_MenuColors.m_clrDisabledSelection = clrColor;
		break;

	case MenuColours::XPMC_TEXT_DISABLED:
		this->m_MenuColors.m_clrDisabledText = clrColor;
		break;

	case MenuColours::XPMC_SELECTIONBOX:
		this->m_MenuColors.m_clrSelection = clrColor;
		break;

	case MenuColours::XPMC_SELECTIONBOX_BORDER:
		this->m_MenuColors.m_clrSelectionBorder = clrColor;
		break;

	case MenuColours::XPMC_SEPARATOR:
		this->m_MenuColors.m_clrSeparatorLine = clrColor;
		break;

	case MenuColours::XPMC_VSEPARATOR:
		this->m_MenuColors.m_clrVerticalSeparatorLine = clrColor;
		break;

	case MenuColours::XPMC_TEXT:
		this->m_MenuColors.m_clrText = clrColor;
		break;

	case MenuColours::XPMC_SELECTEDTEXT:
		this->m_MenuColors.m_clrSelectedText = clrColor;
		break;

	case MenuColours::XPMC_BORDER:
		this->m_MenuColors.m_clrBorder = clrColor;
		break;

	case MenuColours::XPMC_MAX:
	default:
		break;
	}
}

COLORREF XPopupMenu::getColor(const MenuColours nColor) const noexcept
{
	switch (nColor)
	{
	case MenuColours::XPMC_BACKGROUND:
		return this->m_MenuColors.m_clrBack;

	case MenuColours::XPMC_ICONBOX:
		return this->m_MenuColors.m_clrBox;

	case MenuColours::XPMC_CHECKBOX:
		return this->m_MenuColors.m_clrCheckBox.m_clrBackground;

	case MenuColours::XPMC_CHECKBOX_FRAME:
		return this->m_MenuColors.m_clrCheckBox.m_clrFrame;

	case MenuColours::XPMC_CHECKBOX_TICK:
		return this->m_MenuColors.m_clrCheckBox.m_clrTick;

	case MenuColours::XPMC_CHECKBOX_DISABLED:
		return this->m_MenuColors.m_clrCheckBox.m_clrDisabledBackground;

	case MenuColours::XPMC_CHECKBOX_FRAME_DISABLED:
		return this->m_MenuColors.m_clrCheckBox.m_clrFrame;

	case MenuColours::XPMC_CHECKBOX_TICK_DISABLED:
		return this->m_MenuColors.m_clrCheckBox.m_clrTick;

	case MenuColours::XPMC_CHECKBOX_HOT:
		return this->m_MenuColors.m_clrCheckBox.m_clrHotBackground;

	case MenuColours::XPMC_CHECKBOX_FRAME_HOT:
		return this->m_MenuColors.m_clrCheckBox.m_clrFrame;

	case MenuColours::XPMC_CHECKBOX_TICK_HOT:
		return this->m_MenuColors.m_clrCheckBox.m_clrTick;

	case MenuColours::XPMC_SELECTIONBOX_DISABLED:
		return this->m_MenuColors.m_clrDisabledSelection;

	case MenuColours::XPMC_TEXT_DISABLED:
		return this->m_MenuColors.m_clrDisabledText;

	case MenuColours::XPMC_SELECTIONBOX:
		return this->m_MenuColors.m_clrSelection;

	case MenuColours::XPMC_SELECTIONBOX_BORDER:
		return this->m_MenuColors.m_clrSelectionBorder;

	case MenuColours::XPMC_SEPARATOR:
		return this->m_MenuColors.m_clrSeparatorLine;

	case MenuColours::XPMC_VSEPARATOR:
		return this->m_MenuColors.m_clrVerticalSeparatorLine;

	case MenuColours::XPMC_TEXT:
		return this->m_MenuColors.m_clrText;

	case MenuColours::XPMC_SELECTEDTEXT:
		return this->m_MenuColors.m_clrSelectedText;

	case MenuColours::XPMC_BORDER:
		return this->m_MenuColors.m_clrBorder;

	case MenuColours::XPMC_MAX:
	default:
		return 0;
	}
}

TString XPopupMenu::getColorString(MenuColours nColor) const
{
	if (nColor < XPopupMenu::MenuColours::XPMC_MIN || nColor > XPopupMenu::MenuColours::XPMC_MAX)
		throw Dcx::dcxException(TEXT("Invalid colour index used: %"), gsl::narrow_cast<UINT>(nColor));

	TString tsRes;
	tsRes += getColor(nColor);
	return tsRes;
}

GSL_SUPPRESS(type.4)
void XPopupMenu::setDefaultColor(_In_ const MenuColours nColor) noexcept
{
	switch (nColor)
	{
	case MenuColours::XPMC_BACKGROUND:
		this->m_MenuColors.m_clrBack = RGB(255, 255, 255);
		break;

	case MenuColours::XPMC_ICONBOX:
		m_MenuColors.m_clrBox = RGB(184, 199, 146);
		//m_MenuColors.m_clrLightBox = XPopupMenuItem::LightenColor(200, m_MenuColors.m_clrBox); // == XPopupMenuItem::LightenColor(200, RGB(184, 199, 146)) == RGB(240, 243, 231)
		m_MenuColors.m_clrLightBox = RGB(240, 243, 231);
		break;

	case MenuColours::XPMC_CHECKBOX:
		this->m_MenuColors.m_clrCheckBox.m_clrBackground = RGB(255, 128, 0);
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME:
		this->m_MenuColors.m_clrCheckBox.m_clrFrame = RGB(0, 0, 0);
		break;

	case MenuColours::XPMC_CHECKBOX_TICK:
		this->m_MenuColors.m_clrCheckBox.m_clrTick = RGB(0, 0, 0);
		break;

	case MenuColours::XPMC_CHECKBOX_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledBackground = RGB(200, 200, 200);
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledBackground = RGB(200, 200, 200);
		break;

	case MenuColours::XPMC_CHECKBOX_TICK_DISABLED:
		this->m_MenuColors.m_clrCheckBox.m_clrDisabledBackground = RGB(128, 128, 128);
		break;

	case MenuColours::XPMC_CHECKBOX_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotBackground = RGB(255, 128, 123);
		break;

	case MenuColours::XPMC_CHECKBOX_FRAME_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotFrame = RGB(0, 0, 255);
		break;

	case MenuColours::XPMC_CHECKBOX_TICK_HOT:
		this->m_MenuColors.m_clrCheckBox.m_clrHotTick = RGB(0, 0, 255);
		break;

	case MenuColours::XPMC_SELECTIONBOX_DISABLED:
		this->m_MenuColors.m_clrDisabledSelection = RGB(255, 255, 255);
		break;

	case MenuColours::XPMC_TEXT_DISABLED:
		this->m_MenuColors.m_clrDisabledText = RGB(128, 128, 128);
		break;

	case MenuColours::XPMC_SELECTIONBOX:
		this->m_MenuColors.m_clrSelection = RGB(255, 229, 179);
		break;

	case MenuColours::XPMC_SELECTIONBOX_BORDER:
		this->m_MenuColors.m_clrSelectionBorder = RGB(0, 0, 0);
		break;

	case MenuColours::XPMC_SEPARATOR:
		this->m_MenuColors.m_clrSeparatorLine = RGB(128, 128, 128);
		break;

	case MenuColours::XPMC_VSEPARATOR:
		this->m_MenuColors.m_clrVerticalSeparatorLine = RGB(128, 128, 128);
		break;

	case MenuColours::XPMC_TEXT:
		this->m_MenuColors.m_clrText = RGB(0, 0, 0);
		break;

	case MenuColours::XPMC_SELECTEDTEXT:
		this->m_MenuColors.m_clrSelectedText = RGB(0, 0, 0);
		break;

	case MenuColours::XPMC_BORDER:
		this->m_MenuColors.m_clrBorder = CLR_INVALID;
		//this->m_MenuColors.m_clrBorder = this->m_MenuColors.m_clrBack;
		break;

	case MenuColours::XPMC_MAX:
	default:
		break;
	}
}

HMENU XPopupMenu::parsePath(const TString& path, const HMENU hParent, const UINT depth)
{
	if (!hParent)
		return nullptr;

	const auto iItem = path.gettok(gsl::narrow_cast<int>(depth)).to_int() - 1;
	auto hMenu = GetSubMenu(hParent, iItem);

	if (depth == path.numtok())
		return hMenu;
	else if (hMenu)
		return parsePath(path, hMenu, depth + 1U);

	return nullptr;
}

void XPopupMenu::setItemStyleString(const TString& tsFlags)
{
	const XSwitchFlags xflags(tsFlags);

	if (!xflags[TEXT('+')])
		throw DcxExceptions::dcxInvalidFlag();

	UINT iStyles = 0;
	if (xflags[TEXT('i')])
		iStyles |= XPS_ICON3D;
	if (xflags[TEXT('d')])
		iStyles |= XPS_DISABLEDSEL;
	if (xflags[TEXT('p')])
		iStyles |= XPS_ICON3DSHADOW;
	if (xflags[TEXT('D')])
		iStyles |= XPS_DOUBLESEP;
	if (xflags[TEXT('v')])
		iStyles |= XPS_VERTICALSEP;

	setItemStyle(iStyles);
}

TString XPopupMenu::getItemStyleString() const
{
	TString szStyles(TEXT('+'));
	const UINT iExStyles = getItemStyle();

	if (dcx_testflag(iExStyles, XPS_ICON3D))
		szStyles += TEXT('i');
	if (dcx_testflag(iExStyles, XPS_DISABLEDSEL))
		szStyles += TEXT('d');
	if (dcx_testflag(iExStyles, XPS_ICON3DSHADOW))
		szStyles += TEXT('p');
	if (dcx_testflag(iExStyles, XPS_DOUBLESEP))
		szStyles += TEXT('D');
	if (dcx_testflag(iExStyles, XPS_VERTICALSEP))
		szStyles += TEXT('v');

	return szStyles;
}

void XPopupMenu::deleteMenuItemData(const XPopupMenuItem* const p_Item, LPMENUITEMINFO mii) noexcept
{
	//auto itStart = this->m_vpMenuItem.begin();
	//auto itEnd = this->m_vpMenuItem.end();
	//
	//while (itStart != itEnd) {
	//
	//	if (*itStart == p_Item) {
	//		if (mii != nullptr)
	//			mii->dwItemData = (*itStart)->getItemDataBackup();
	//		delete *itStart;
	//		this->m_vpMenuItem.erase(itStart);
	//		return;
	//	}
	//
	//	++itStart;
	//}

	//const auto itEnd = m_vpMenuItem.end();
	//const auto itGot = std::find(m_vpMenuItem.begin(), itEnd, p_Item);
	//if (itGot != itEnd)
	//{
	//	if (mii != nullptr)
	//		mii->dwItemData = (*itGot)->getItemDataBackup();
	//	delete *itGot;
	//	m_vpMenuItem.erase(itGot);
	//}

	if (Dcx::eraseIfFound(m_vpMenuItem, p_Item))
	{
		if (mii)
			mii->dwItemData = p_Item->getItemDataBackup();
		delete p_Item;
	}
}

void XPopupMenu::deleteAllItemData(HMENU hMenu) noexcept
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA;

	const auto n = GetMenuItemCount(hMenu);

	for (auto i = decltype(n){0}; i < n; ++i)
	{
		if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii))
		{
			if (const auto* const p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
			{
				// load the old dwItemData value back to make mIRC happy
				this->deleteMenuItemData(p_Item, &mii);
				mii.fMask = MIIM_DATA;
				SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii);
			}

			if (mii.hSubMenu)
				this->deleteAllItemData(mii.hSubMenu);
		}
	}
}

/*!
 * \brief blah
 *
 * Only called for custom xpopup menus, NOT mIRC menus.
 */
LRESULT CALLBACK XPopupMenu::XPopupWinProc(HWND mHwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	// for use when debugging.
	//const WindowMessages mm = static_cast<WindowMessages>(uMsg);

	switch (uMsg)
	{
	case WM_INITMENU:
	{
		Dcx::XPopups.setOwnerWindow(mHwnd);

		auto hMenu = reinterpret_cast<HMENU>(wParam);
		if (auto xMenu = Dcx::XPopups.getMenuByHandle(hMenu); xMenu)
		{
			Dcx::m_CurrentMenuAlphaInactive = xMenu->IsAlphaInactive();
			Dcx::m_CurrentMenuAlphaDefault = xMenu->IsAlphaDefault();
			Dcx::m_CurrentMenuRounded = xMenu->IsRoundedWindow();
		}
	}
	break;

	case WM_MENUCOMMAND:
	{
		auto hMenu = reinterpret_cast<HMENU>(lParam);
		if (!hMenu)
			break;

		auto xItem = Dcx::XPopups.getMenuItemByID(hMenu, gsl::narrow_cast<int>(wParam));
		if (!xItem)
			break;

		// xMenu should never be null
		if (auto xMenu = xItem->getParentMenu(); xMenu)
			mIRCLinker::exec(TEXT("//.signal -n XPopup-% %"), xMenu->getName(), xItem->getCommandID());
	}
	break;

	case WM_MEASUREITEM:
	{
		dcxlParam(LPMEASUREITEMSTRUCT, lpms);

		if (lpms->CtlType == ODT_MENU)
			return OnMeasureItem(mHwnd, lpms);
	}
	break;

	case WM_DRAWITEM:
	{
		dcxlParam(LPDRAWITEMSTRUCT, lpdis);

		if (lpdis->CtlType == ODT_MENU)
			return OnDrawItem(mHwnd, lpdis);
	}
	break;

	default:
		break;
	}

	return DefWindowProc(mHwnd, uMsg, wParam, lParam);
}

LRESULT XPopupMenu::OnMeasureItem(const HWND mHwnd, LPMEASUREITEMSTRUCT lpmis)
{
	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(lpmis->itemData); p_Item)
	{
		const auto size = p_Item->getItemSize(mHwnd);
		lpmis->itemWidth = gsl::narrow_cast<UINT>(size.cx);
		lpmis->itemHeight = gsl::narrow_cast<UINT>(size.cy);

		if (auto p_Menu = p_Item->getParentMenu(); p_Menu)
		{
			Dcx::m_CurrentMenuAlphaInactive = p_Menu->IsAlphaInactive();
			Dcx::m_CurrentMenuAlphaDefault = p_Menu->IsAlphaDefault();
			Dcx::m_CurrentMenuRounded = p_Menu->IsRoundedWindow();
		}
	}
	return TRUE;
}

LRESULT XPopupMenu::OnDrawItem(const HWND mHwnd, LPDRAWITEMSTRUCT lpdis)
{
	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(lpdis->itemData); p_Item)
		p_Item->DrawItem(lpdis);

	return TRUE;
}

void XPopupMenu::convertMenu(HMENU hMenu, const BOOL bForce)
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA | MIIM_FTYPE | MIIM_STRING | MIIM_ID;
	auto string = std::make_unique<TCHAR[]>(MIRC_BUFFER_SIZE_CCH);

	const auto n = GetMenuItemCount(hMenu);

	for (auto i = decltype(n){0}; i < n; ++i)
	{
		mii.dwTypeData = string.get();
		mii.cch = MIRC_BUFFER_SIZE_CCH;

		if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii))
		{
			if (!dcx_testflag(mii.fType, MFT_OWNERDRAW) || bForce)
			{
				mii.fType |= MFT_OWNERDRAW;
				std::unique_ptr<XPopupMenuItem> p_Item;

				if (dcx_testflag(mii.fType, MFT_SEPARATOR))
					p_Item = std::make_unique<XPopupMenuItem>(this, true, mii.dwItemData);
				else {
					TString tsItem(string);

					//TString tsItem(string), tsTooltipText, tsStyle;
					//int nIcon{ -1 };
					//bool bCheckToggle{}, bRadioCheck{};
					//UINT nSpecialID{};

					// fixes identifiers in the dialog menu not being resolved. 
					// do this BEFORE checking for special chars as these are often $chr()'s
					// TODO Needs testing to see if it causes any other issues, like double eval's)

					if (bForce && this->getNameHash() == TEXT("dialog"_hash))
						mIRCLinker::eval(tsItem, tsItem); // we can use tsItem for both args as the second arg is copied & used before the first arg is set with the return value.

					//{
					//	// handle icons
					//	if (constexpr TCHAR sepChar = TEXT('\v'); tsItem.numtok(sepChar) > 1)	// 11
					//	{
					//		nIcon = tsItem.getfirsttok(1, sepChar).to_int() - 1;	// tok 1, TEXT('\v')	get embeded icon number if any
					//
					//		if (tsItem.numtok(sepChar) > 2)	// 11
					//		{
					//			// second \v token taken to be style info for item. Overrides the menus style.
					//			tsStyle = tsItem.getnexttok(sepChar).trim();
					//		}
					//		tsItem = tsItem.getlasttoks().trim();				// tok last, TEXT('\v')	get real item text
					//	}
					//}
					//{
					//	// handles tooltips
					//	if (constexpr TCHAR sepChar = TEXT('\t'); tsItem.numtok(sepChar) > 1)
					//	{
					//		const TString tsTmp(tsItem);
					//		tsItem = tsTmp.getfirsttok(1, sepChar).trim();	// tok 1, get real item text
					//		tsTooltipText = tsTmp.getlasttoks().trim();		// tok 2-, get tooltip text
					//	}
					//}
					////check if the first char is $chr(12), if so then the text is utf8 (this is kept for compatability with old script only)
					//if (tsItem[0] == 12)
					//{
					//	// remove $chr(12) from text and trim whitespaces
					//	tsItem = tsItem.right(-1).trim();
					//	bRadioCheck = true;
					//}
					//if (const auto nPos = tsItem.find(L'\x0e', 1); nPos != -1)	// $chr(14)
					//{
					//	ptrdiff_t nEnd{ nPos + 1 };
					//	while (tsItem[nEnd] >= L'0' && tsItem[nEnd] <= L'9')
					//	{
					//		++nEnd;
					//	}
					//	if ((nEnd - nPos) > 1)
					//	{
					//		auto tsID(tsItem.sub(nPos, nEnd));
					//		tsItem.remove(tsID.to_chr());
					//		tsID.remove(L'\x0e');
					//		if (!tsID.empty())
					//			nSpecialID = tsID.to_<UINT>();
					//	}
					//	else
					//		tsItem.remove(L'\x0e');
					//	tsItem.trim();
					//	bCheckToggle = true;
					//}
					//
					//p_Item = std::make_unique<XPopupMenuItem>(this, tsItem, tsTooltipText, nIcon, (mii.hSubMenu != nullptr), mii.dwItemData);
					//
					//if (p_Item)
					//{
					//	if (!tsStyle.empty())
					//		p_Item->setOverrideStyle(gsl::narrow_cast<UINT>(parseStyle(tsStyle)));
					//	p_Item->setCheckToggle(bCheckToggle);
					//	if (nSpecialID)
					//		p_Item->setCommandID(nSpecialID);
					//	else
					//		p_Item->setCommandID(mii.wID);
					//	p_Item->setRadioCheck(bRadioCheck);
					//}

					p_Item = std::make_unique<XPopupMenuItem>(this, tsItem, (mii.hSubMenu != nullptr), mii.dwItemData);

					// If command id wasnt extracted from item text, set it here.
					if (p_Item->getCommandID() == 0)
						p_Item->setCommandID(mii.wID);
				}

				const auto lpItem = p_Item.release();
				mii.dwItemData = reinterpret_cast<ULONG_PTR>(lpItem);
				this->m_vpMenuItem.emplace_back(lpItem);

				//mii.dwItemData = reinterpret_cast<ULONG_PTR>(p_Item.get());
				//this->m_vpMenuItem.push_back(p_Item.release());
				SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii);
			}
		}
	}
}

void XPopupMenu::cleanMenu(HMENU hMenu) noexcept
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA | MIIM_FTYPE;

	const auto n = GetMenuItemCount(hMenu);

	for (auto i = decltype(n){0}; i < n; ++i)
	{
		if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii))
		{
			if (mii.hSubMenu)
				XPopupMenu::cleanMenu(mii.hSubMenu);

			if (dcx_testflag(mii.fType, MFT_OWNERDRAW))
			{
				mii.fType &= ~MFT_OWNERDRAW;
				mii.dwItemData = 0;
				SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(i), TRUE, &mii);
			}
		}
	}
}

void XPopupMenu::clearAllMenuItems() noexcept
{
	for (const auto& a : this->m_vpMenuItem)
		delete a;

	this->m_vpMenuItem.clear();
}

void XPopupMenu::setBackBitmap(HBITMAP hBitmap, const TString& tsFilename)
{
	this->m_hBitmap.reset();

	this->m_hBitmap.m_hBitmap = hBitmap;
	this->m_hBitmap.m_tsFilename = tsFilename;
}

bool XPopupMenu::attachToMenuBar(HMENU menubar, const TString& label)
{
	// Already attached
	if (this->m_bAttachedToMenuBar)
		return false;

	// Add the menu to the mIRC window menubar
	this->m_bAttachedToMenuBar = Dcx::XMenubar.addToMenuBar(menubar, this, label);
	return this->m_bAttachedToMenuBar;
}

void XPopupMenu::detachFromMenuBar(HMENU menubar) noexcept
{
	// Not attached, dont bother
	if (!this->m_bAttachedToMenuBar)
		return;

	Dcx::XMenubar.removeFromMenuBar(menubar, this);
	this->m_bAttachedToMenuBar = false;
}

bool XPopupMenu::getMenuInfo(_In_ const UINT iMask, _In_ const TString& path, _In_ MENUITEMINFO& mii) const
{
	HMENU hMenu = nullptr;
	const auto path_toks = path.numtok();

	if (path_toks == 1)
		hMenu = this->m_hMenu;
	else
		hMenu = this->parsePath(path.gettok(1, gsl::narrow_cast<int>(path_toks - 1)), this->m_hMenu);

	if (!hMenu)
		throw Dcx::dcxException("Unable to get menu");

	const auto nPos = path.gettok(gsl::narrow_cast<int>(path_toks)).to_int() - 1;

	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	ZeroMemory(&mii, sizeof(MENUITEMINFO));
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = iMask;

	return GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

XPopupMenuItem* XPopupMenu::getMenuItem(_In_ HMENU hMenu, _In_ int nPos) const
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_DATA;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		return p_Item;

	return nullptr;
}

XPopupMenuItem* XPopupMenu::getMenuItem(_In_ const TString& path) const
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);

	if (getMenuInfo(MIIM_DATA, path, mii))
		return reinterpret_cast<XPopupMenuItem*>(mii.dwItemData);

	return nullptr;
}

XPopupMenuItem* XPopupMenu::getMenuItem(_In_ UINT mID) const noexcept
{
	for (auto xItem : m_vpMenuItem)
	{
		if (xItem && (mID == xItem->getCommandID()))
			return xItem;
	}
	return nullptr;
}

RECT XPopupMenu::getMenuItemRect(HWND mHwnd, HMENU hMenu, UINT mID) noexcept
{
	RECT rcItem{};
	if (!IsWindow(mHwnd) || !hMenu)
		return rcItem;

	GetMenuItemRect(mHwnd, hMenu, mID, &rcItem);

	MapWindowRect(nullptr, mHwnd, &rcItem);

	return rcItem;
}

RECT XPopupMenu::getMenuItemTextRect(HWND mHwnd, HMENU hMenu, UINT mID) noexcept
{
	RECT rcItem = getMenuItemRect(mHwnd, hMenu, mID);
	if (IsRectEmpty(&rcItem))
		return rcItem;

	rcItem.left = XPMI_BOXLPAD + XPMI_BOXWIDTH + XPMI_BOXRPAD;
	return rcItem;
}

RECT XPopupMenu::getMenuItemValueRect(HWND mHwnd, HMENU hMenu, UINT mID) const noexcept
{
	RECT rcItem = getMenuItemRect(mHwnd, hMenu, mID);
	if (IsRectEmpty(&rcItem))
		return rcItem;

	if (dcx_testflag(this->getItemStyle(), XPS_VERTICALSEP))
		rcItem.left = XPMI_BOXLPAD + XPMI_BOXWIDTH + XPMI_BOXRPAD;

	return rcItem;
}

int XPopupMenu::getMenuItemPossibleValue(HWND mHwnd, HMENU hMenu, UINT mID) const noexcept
{
	int uValue{ -1 };
	if (RECT rcItem = this->getMenuItemValueRect(mHwnd, hMenu, mID); !IsRectEmpty(&rcItem))
	{
		if (const Dcx::dcxCursorPos pos(mHwnd); PtInRect(&rcItem, pos))
		{
			auto xDiff = pos.x;
			if (dcx_testflag(this->getItemStyle(), XPS_VERTICALSEP))
				xDiff += XPMI_BOXRPAD;

			uValue = gsl::narrow_cast<int>((gsl::narrow_cast<double>(xDiff) - rcItem.left) / ((gsl::narrow_cast<double>(rcItem.right) - rcItem.left) / 100.0));
		}
	}
	return uValue;
}

XPMENUBAR& XPopupMenu::getMenuBarSettings(HWND hFore) noexcept
{
	if (const auto d = Dcx::Dialogs.getDialogByHandle(hFore); d)
		return d->getMenubarSettings();

	return Dcx::XMenubar.m_Settings;
}

HMENU XPopupMenu::CommandIDToPath(_In_ UINT mID, _Out_ TString& tsPath, _In_opt_ HMENU hMenu) const
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_ID | MIIM_SUBMENU | MIIM_DATA;

	if (!hMenu)
		hMenu = m_hMenu;

	if (!hMenu)
		return nullptr;

	const auto nCnt = GetMenuItemCount(hMenu);
	for (int i{}; i < nCnt; ++i)
	{
		GetMenuItemInfoW(hMenu, i, TRUE, &mii);
		if (mii.wID == mID)
		{
			tsPath.addtok(++i);
			return hMenu;
		}
		if (auto xItem = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); xItem)
		{
			if (xItem->getCommandID() == mID)
			{
				tsPath.addtok(++i);
				return hMenu;
			}
		}
		if (mii.hSubMenu)
		{
			TString tsRes;
			if (auto hFound = CommandIDToPath(mID, tsRes, mii.hSubMenu); hFound)
			{
				tsPath.clear();
				tsPath.addtok(i + 1);
				tsPath.addtok(tsRes);
				return hFound;
			}
		}
	}
	return nullptr;
}

void XPopupMenu::setItemCheckToggle(UINT nPos, bool bEnable) const
{
	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_DATA;

	if (GetMenuItemInfo(this->getMenuHandle(), nPos, TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		p_Item->setCheckToggle(bEnable);
}

const bool XPopupMenu::isItemValid(const XPopupMenuItem* const pItem) const noexcept
{
	if (!pItem)
		return false;

	for (const XPopupMenuItem* const a : m_vpMenuItem)
	{
		if ((a) && (a == pItem))
			return true;
	}
	return false;
}

void XPopupMenu::toXml(VectorOfIcons& vIcons, TiXmlElement* const xml) const
{
	if (!xml)
		return;

	{
		switch (getStyle())
		{
		case XPopupMenu::MenuStyle::XPMS_OFFICE2003:
			xml->SetAttribute("style", "office2003");
			break;
		case XPopupMenu::MenuStyle::XPMS_OFFICE2003_REV:
			xml->SetAttribute("style", "office2003rev");
			break;
		case XPopupMenu::MenuStyle::XPMS_OFFICEXP:
			xml->SetAttribute("style", "officexp");
			break;
		case XPopupMenu::MenuStyle::XPMS_ICY:
			xml->SetAttribute("style", "icy");
			break;
		case XPopupMenu::MenuStyle::XPMS_ICY_REV:
			xml->SetAttribute("style", "icyrev");
			break;
		case XPopupMenu::MenuStyle::XPMS_GRADE:
			xml->SetAttribute("style", "grade");
			break;
		case XPopupMenu::MenuStyle::XPMS_GRADE_REV:
			xml->SetAttribute("style", "graderev");
			break;
		case XPopupMenu::MenuStyle::XPMS_CUSTOM:
			xml->SetAttribute("style", "custom");
			break;
		case XPopupMenu::MenuStyle::XPMS_VERTICAL:
			xml->SetAttribute("style", "vertical");
			break;
		case XPopupMenu::MenuStyle::XPMS_VERTICAL_REV:
			xml->SetAttribute("style", "verticalrev");
			break;
		case XPopupMenu::MenuStyle::XPMS_BUTTON:
			xml->SetAttribute("style", "button");
			break;
		case XPopupMenu::MenuStyle::XPMS_BUTTON_REV:
			xml->SetAttribute("style", "buttonrev");
			break;
		case XPopupMenu::MenuStyle::XPMS_BUTTON_THEMED:
			xml->SetAttribute("style", "button_themed");
			break;
		case XPopupMenu::MenuStyle::XPMS_BUTTON_REV_THEMED:
			xml->SetAttribute("style", "buttonrev_themed");
			break;
		case XPopupMenu::MenuStyle::XPMS_CUSTOMBIG:
			xml->SetAttribute("style", "custombig");
			break;
		default:
		case XPopupMenu::MenuStyle::XPMS_NORMAL:
			xml->SetAttribute("style", "normal");
			break;
		}
	}

	if (auto tsMark(getMarkedText()); !tsMark.empty())
		xml->SetAttribute("mark", tsMark.c_str());

	if (!m_hBitmap.m_tsFilename.empty() && m_hBitmap.m_tsFilename != L"none")
		xml->LinkEndChild(m_hBitmap.toXml());

	xmlSaveImageList(vIcons, xml);

	xml->LinkEndChild(getColors().toXml());

	if (this->IsRoundedSelector())
		xml->SetAttribute("roundedselector", "1");
	if (this->IsRoundedWindow())
		xml->SetAttribute("roundedwindow", "1");
	if (this->IsToolTipsEnabled())
		xml->SetAttribute("tooltips", "1");

	if (auto alpha = gsl::narrow_cast<int>(this->IsAlphaInactive()); alpha < 255)
		xml->SetAttribute("alpha-inactive", alpha);

	if (auto alpha = gsl::narrow_cast<int>(this->IsAlphaDefault()); alpha < 255)
		xml->SetAttribute("alpha-default", alpha);

	if (auto tsCallback(getCallback()); !tsCallback.empty())
		xml->SetAttribute("callback", tsCallback.c_str());

	{
		const TString tsStyles(getItemStyleString());
		xml->SetAttribute("itemstyles", tsStyles.c_str());
	}

	// TODO: save menu items...
	//for (const auto& item : this->m_vpMenuItem)
	//{
	//	xml->LinkEndChild(item->toXml(vIcons));
	//}
}

TiXmlElement* XPopupMenu::toXml(VectorOfIcons& vIcons) const
{
	auto xml = std::make_unique<TiXmlElement>("menu");
	toXml(vIcons, xml.get());
	return xml.release();
}

void XPopupMenu::fromXml(const TiXmlElement* xDcxml, const TiXmlElement* xThis, const VectorOfIcons& vIcons)
{
	if (!xThis)
		return;

	if (const TString tsMark(queryAttribute(xThis, "mark")); !tsMark.empty())
		this->setMarkedText(tsMark);

	this->SetRoundedSelector((queryIntAttribute(xThis, "roundedselector") > 0));
	this->SetRoundedWindow((queryIntAttribute(xThis, "roundedwindow") > 0));
	this->setTooltipsState((queryIntAttribute(xThis, "tooltips") > 0));

	this->SetAlphaInactive(gsl::narrow_cast<std::byte>(queryIntAttribute(xThis, "alpha-inactive", 255)));
	this->SetAlphaDefault(gsl::narrow_cast<std::byte>(queryIntAttribute(xThis, "alpha-default", 255)));

	if (const TString tsCallback(queryAttribute(xThis, "callback")); !tsCallback.empty())
		this->setCallback(tsCallback);

	if (auto xml = xThis->FirstChildElement("image"); xml)
		m_hBitmap.fromXml(xml);

	if (const TString tsStyle(queryAttribute(xThis, "style")); !tsStyle.empty())
		this->setStyle(this->parseStyle(tsStyle));

	if (const TString tsStyle(queryAttribute(xThis, "itemstyles")); !tsStyle.empty())
		this->setItemStyleString(tsStyle);

	if (auto xml = xThis->FirstChildElement("colours"); xml)
		m_MenuColors.fromXml(xml);

	if (auto himl = this->getImageList(); himl)
	{
		for (auto& a : vIcons)
		{
			if ((a.tsType != L"menu") || (a.tsID != L"0"))
				continue;

			TString tsSrc(queryEvalAttribute(a.xIcon, "src"));
			const TString tsIndex(queryAttribute(a.xIcon, "index", "0"));
			const TString tsFlags(queryAttribute(a.xIcon, "flags", "+"));
			Dcx::dcxLoadIconRange(himl, tsSrc, false, tsFlags, tsIndex);
		}
	}

	// now check for items...
	if (!Dcx::XPopups.LoadPopupItemsFromXML(this, this->getMenuHandle(), xThis))
		throw Dcx::dcxException(TEXT("Unable to load menu items: %"), this->getName());
}

void XPopupMenu::xmlSaveImageList(VectorOfIcons& vIcons, TiXmlElement* xml) const
{
	if (!m_hImageList || !xml)
		return;

	if (const auto cnt = ImageList_GetImageCount(m_hImageList); cnt > 0)
	{
		//if (!xml->Attribute("iconsize"))
		//{
		//	if (int cx{}, cy{}; ImageList_GetIconSize(m_hImageList, &cx, &cy))
		//	{
		//		xml->SetAttribute("iconsize", cx); // XPMI_ICONSIZE
		//	}
		//}

		xmlIcon xIcon;

		xIcon.tsType = L"menu";
		xIcon.tsID = L"0";
		xIcon.tsFlags = L"+B";

		for (int i{}; i < cnt; ++i)
		{
			if (auto hIcon = ImageList_GetIcon(m_hImageList, i, ILD_TRANSPARENT); hIcon)
			{
				Auto(DestroyIcon(hIcon));

				xIcon.tsSrc = IconToBase64(hIcon);

				vIcons.emplace_back(xIcon);
			}
		}
	}
}

bool XPopupMenu::DrawBorder() const
{
	if (getColor(MenuColours::XPMC_BORDER) == CLR_INVALID)
		return false;

	return DrawBorder(XPopupMenuManager::getBackWin());
}

bool XPopupMenu::DrawBorder(_In_opt_ HWND hWnd) const noexcept
{
	if (!IsWindow(hWnd))
		return false;

	if (auto menuDc = ::GetWindowDC(hWnd); menuDc)
	{
		Auto(ReleaseDC(hWnd, menuDc));

		return DrawBorder(hWnd, menuDc);
	}
	return false;
}

bool XPopupMenu::DrawBorder(_In_opt_ HWND hWnd, _In_opt_ HDC hdc) const noexcept
{
	if (!IsWindow(hWnd) || !hdc)
		return false;

	const auto clr = getColor(MenuColours::XPMC_BORDER);

	//// if using rounded menu windows then draw border in background colour.
	//if (this->IsRoundedWindow())
	//	clr = getColor(MenuColours::XPMC_BACKGROUND);

	if (clr == CLR_INVALID)
		return false;

	{
		// get the menu windows rect
		Dcx::dcxWindowRect rect(hWnd);
		// get its client area (mapped to screen)
		const Dcx::dcxClientRect rcClient(hWnd, nullptr);
		// get the border width as the diff between the window rect left edge & the client rect left edge.
		const int borderXThiness = rcClient.left - rect.left;
		const int borderYThiness = rcClient.top - rect.top;

		// draw border.
		//if (this->IsRoundedWindow())
		//{
		//	if (auto hrgn = CreateRectRgn(0, 0, 0, 0); hrgn)
		//	{
		//		if (GetWindowRgn(hWnd, hrgn) != ERROR)
		//		{
		//			if (auto hBrush = CreateSolidBrush(clr); hBrush)
		//			{
		//				FrameRgn(hdc, hrgn, hBrush, borderXThiness, borderYThiness);
		//
		//				DeleteBrush(hBrush);
		//			}
		//		}
		//		DeleteRgn(hrgn);
		//	}
		//}
		//else {
			// make window rect zero based.

		::OffsetRect(&rect, -rect.left, -rect.top);

		//exclude non border area from drawing.
		::ExcludeClipRect(hdc, rect.left + borderXThiness, rect.top + borderYThiness, rect.right - borderXThiness, rect.bottom - borderYThiness);

		auto hFore = GetForegroundWindow();
		if (getMenuBarSettings(hFore).m_bMergeWindowBarAndMenu)
		{
			if (XPopupMenuManager::getFirstWin() == hWnd)
			{
				if (HMENU hBar = GetMenu(hFore); hBar)
				{
					for (UINT nID{ 0 }, nState{}; (nState = GetMenuState(hBar, nID, MF_BYPOSITION)) != -1; ++nID)
					{
						if (dcx_testflag(nState, MF_HILITE))
						{
							MENUBARINFO mbi{};
							mbi.cbSize = sizeof(MENUBARINFO);
							if (GetMenuBarInfo(hFore, OBJID_MENU, nID + 1, &mbi))
							{
								MapWindowRect(hFore, hWnd, &mbi.rcBar);
								const int w = (mbi.rcBar.right - mbi.rcBar.left);
								RECT rcExcludeJoin = rect;
								rcExcludeJoin.left++;
								rcExcludeJoin.right = rect.left + w - 1;
								rcExcludeJoin.bottom = rect.top + borderYThiness;
								Dcx::FillRectColour(hdc, &rcExcludeJoin, getColor(MenuColours::XPMC_BACKGROUND));
								::ExcludeClipRect(hdc, rcExcludeJoin.left, rcExcludeJoin.top, rcExcludeJoin.right, rcExcludeJoin.bottom);
							}
							break;
						}
					}
				}
			}
		}

		if (auto hPen = CreatePen(PS_INSIDEFRAME, 1, clr); hPen)
		{
			auto hOldPen = SelectPen(hdc, hPen);
			if (auto hBrush = CreateSolidBrush(getColor(MenuColours::XPMC_BACKGROUND)); hBrush)
			{
				auto hOldBrush = SelectBrush(hdc, hBrush);
				if (this->IsRoundedWindow())
					RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, 5, 5);
				else
					Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
				SelectBrush(hdc, hOldBrush);
				DeleteBrush(hBrush);
			}
			SelectPen(hdc, hOldPen);
			DeletePen(hPen);
		}
		//}
	}
	return true;
}

void XPopupMenu::xpop_a(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	// xpop -a - [MENU] [SWITCH] [PATH] [TAB] [+FLAGS] [ID] [ICON] ItemText (: Command) ([TAB] [TOOLTIP])
	// [PATH] cant be GID for this command.

	if (path[0] == L'=')
		throw DcxExceptions::dcxInvalidPath();

	const XSwitchFlags xflags(tsTabTwo.getfirsttok(1));		// tok 1 [+FLAGS]
	const auto mID = tsTabTwo.getnexttokas<UINT>();		// tok 2 [ID]
	const auto nIcon = tsTabTwo.getnexttokas<int>() - 1;	// tok 3 [ICON]

	TString tsItemText, tsTooltip;
	//TString itemcom;

	{
		const auto itemtext(tsTabTwo.getlasttoks());			// tok 4, -1 ItemText....

		if (tsTabTwo.numtok(TSTABCHAR) > 1)
		{
			tsItemText = itemtext.getfirsttok(1, TSTABCHAR).trim();
			tsTooltip = itemtext.getlasttoks().trim();
		}
		else
			tsItemText = itemtext;

		// Ook: this never seems to be used....
		//if (tsItemText.numtok(TEXT(':')) > 1)
		//{
		//	const TString tsTmp(tsItemText.getfirsttok(1, TEXT(':')).trim());
		//	itemcom = tsItemText.getnexttok(TEXT(':')).trim();
		//	tsItemText = tsTmp;
		//}
	}

	if (nPos == -1)
		nPos += GetMenuItemCount(hMenu) + 1;

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);

	std::unique_ptr<XPopupMenuItem> p_Item;

	if (tsItemText == TEXT('-'))
	{
		mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE;
		mii.fType = MFT_OWNERDRAW | MFT_SEPARATOR;

		p_Item = std::make_unique<XPopupMenuItem>(this, true);
	}
	else {
		mii.fMask = MIIM_DATA | MIIM_FTYPE | MIIM_STATE | MIIM_ID;
		mii.fType = MFT_OWNERDRAW;
		mii.wID = mID;

		if (!xflags[TEXT('+')])
			throw DcxExceptions::dcxInvalidFlag();

		// submenu
		if (xflags[TEXT('s')])
		{
			mii.fMask |= MIIM_SUBMENU;
			mii.hSubMenu = AddSubMenu();

			if (!mii.hSubMenu)
				throw Dcx::dcxException(TEXT("Failed to create submenu."));
		}
		if (xflags[TEXT('c')])
			mii.fState |= MFS_CHECKED;
		if (xflags[TEXT('g')])
			mii.fState |= MFS_GRAYED;

		p_Item = std::make_unique<XPopupMenuItem>(this, tsItemText, tsTooltip, nIcon, (mii.hSubMenu != nullptr));

		if (xflags[TEXT('r')])
		{
			mii.fType |= MFT_RADIOCHECK;
			p_Item->setRadioCheck(true);
		}

		p_Item->setCheckToggle(xflags[TEXT('C')]);
	}

	p_Item->setCommandID(mID);

	mii.dwItemData = reinterpret_cast<ULONG_PTR>(p_Item.get());
	this->m_vpMenuItem.emplace_back(p_Item.release());
	InsertMenuItem(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

void XPopupMenu::xpop_c(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	DeleteSubMenu(mii.hSubMenu);

	mii.hSubMenu = AddSubMenu();

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		p_Item->setSubMenu(TRUE);

	mii.fMask = MIIM_SUBMENU;

	SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

void XPopupMenu::xpop_d(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	DeleteSubMenu(mii.hSubMenu);

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		p_Item->setSubMenu(FALSE);

	mii.hSubMenu = nullptr;
	mii.fMask = MIIM_SUBMENU;

	SetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

void XPopupMenu::xpop_f(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_SUBMENU | MIIM_DATA;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	DeleteSubMenu(mii.hSubMenu);

	if (const auto* const p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		this->deleteMenuItemData(p_Item, nullptr);

	DeleteMenu(hMenu, gsl::narrow_cast<UINT>(nPos), MF_BYPOSITION);
}

void XPopupMenu::xpop_i(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo) const
{
	const auto nIcon = tsTabTwo.to_int();

	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	const auto p_Item = getMenuItem(hMenu, nPos);
	if (!p_Item)
		throw DcxExceptions::dcxInvalidItem();

	p_Item->setItemIcon(nIcon);
}

void XPopupMenu::xpop_s(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo) const
{
	const XSwitchFlags xflags(tsTabTwo.getfirsttok(1));

	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	const auto p_Item = getMenuItem(hMenu, nPos);
	if (!p_Item)
		throw DcxExceptions::dcxInvalidItem();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_STATE;

	// Flags may be empty, so no error if + is missing.
	if (xflags[TEXT('+')])
	{
		if (xflags[TEXT('c')])
			mii.fState |= MFS_CHECKED;
		if (xflags[TEXT('g')])
			mii.fState |= MFS_GRAYED;

		p_Item->setCheckToggle(xflags[TEXT('C')]);

		if (xflags[TEXT('r')])
		{
			const auto nFirst = tsTabTwo.getnexttokas<UINT>() - 1;
			const auto nLast = tsTabTwo.getnexttokas<UINT>() - 1;
			CheckMenuRadioItem(hMenu, nFirst, nLast, nPos, MF_BYPOSITION);
		}
		if (xflags[TEXT('R')])
		{
			Dcx::XPopups.setMenuRegionIfOpen();
			Dcx::XPopups.RedrawMenuIfOpen();
		}
	}
	else
		p_Item->setCheckToggle(false);

	SetMenuItemInfoW(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

void XPopupMenu::xpop_t(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_DATA | MIIM_STATE | MIIM_SUBMENU | MIIM_FTYPE | MIIM_ID;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		p_Item->setItemText(tsTabTwo);

	// this is to make sure system resets the measurement of the itemwidth on next display
	DeleteMenu(hMenu, gsl::narrow_cast<UINT>(nPos), MF_BYPOSITION);
	InsertMenuItem(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii);
}

void XPopupMenu::xpop_T(HMENU hMenu, int nPos, const TString& path, const TString& tsTabTwo)
{
	if (nPos < 0)
		throw DcxExceptions::dcxInvalidPath();

	MENUITEMINFO mii{};
	mii.cbSize = sizeof(MENUITEMINFO);
	mii.fMask = MIIM_DATA;

	if (GetMenuItemInfo(hMenu, gsl::narrow_cast<UINT>(nPos), TRUE, &mii) == FALSE)
		throw Dcx::dcxException("Unable to get menu item info");

	if (const auto p_Item = reinterpret_cast<XPopupMenuItem*>(mii.dwItemData); p_Item)
		p_Item->setItemTooltip(tsTabTwo);
}

HMENU XPopupMenu::AddSubMenu()
{
	auto hSubMenu = CreatePopupMenu();
	if (hSubMenu)
	{
		if (!XPopupMenuManager::m_vpAllMenus.contains(hSubMenu))
			XPopupMenuManager::m_vpAllMenus[hSubMenu] = this;
	}
	return hSubMenu;
}

void XPopupMenu::DeleteSubMenu(HMENU hSubMenu) noexcept
{
	if (!hSubMenu)
		return;

	this->deleteAllItemData(hSubMenu);
	DestroyMenu(hSubMenu);

	XPopupMenuManager::m_vpAllMenus.erase(hSubMenu);
}

/*
 * Parses a string to a menu style.
 */
XPopupMenu::MenuStyle XPopupMenu::parseStyle(const TString& tsStyle) noexcept
{
	//auto style = XPopupMenu::MenuStyle::XPMS_OFFICE2003;
	//
	//switch (std::hash<TString>{}(tsStyle))
	//{
	//case TEXT("office2003rev"_hash):
	//	style = MenuStyle::XPMS_OFFICE2003_REV;
	//	break;
	//case TEXT("officexp"_hash):
	//	style = MenuStyle::XPMS_OFFICEXP;
	//	break;
	//case TEXT("icy"_hash):
	//	style = MenuStyle::XPMS_ICY;
	//	break;
	//case TEXT("icyrev"_hash):
	//	style = MenuStyle::XPMS_ICY_REV;
	//	break;
	//case TEXT("grade"_hash):
	//	style = MenuStyle::XPMS_GRADE;
	//	break;
	//case TEXT("graderev"_hash):
	//	style = MenuStyle::XPMS_GRADE_REV;
	//	break;
	//case TEXT("vertical"_hash):
	//	style = MenuStyle::XPMS_VERTICAL;
	//	break;
	//case TEXT("verticalrev"_hash):
	//	style = MenuStyle::XPMS_VERTICAL_REV;
	//	break;
	//case TEXT("normal"_hash):
	//	style = MenuStyle::XPMS_NORMAL;
	//	break;
	//case TEXT("custom"_hash):
	//	style = MenuStyle::XPMS_CUSTOM;
	//	break;
	//case TEXT("button"_hash):
	//	style = MenuStyle::XPMS_BUTTON;
	//	break;
	//case TEXT("buttonrev"_hash):
	//	style = MenuStyle::XPMS_BUTTON_REV;
	//	break;
	//case TEXT("button_themed"_hash):
	//	style = MenuStyle::XPMS_BUTTON_THEMED;
	//	break;
	//case TEXT("buttonrev_themed"_hash):
	//	style = MenuStyle::XPMS_BUTTON_REV_THEMED;
	//	break;
	//case TEXT("custombig"_hash):
	//	style = MenuStyle::XPMS_CUSTOMBIG;
	//	break;
	//case TEXT("progress"_hash):
	//	style = MenuStyle::XPMS_PROGRESS;
	//	break;
	//case TEXT("track"_hash):
	//	style = MenuStyle::XPMS_TRACK;
	//	break;
	//case TEXT("progress_themed"_hash):
	//	style = MenuStyle::XPMS_PROGRESS_THEMED;
	//	break;
	//case TEXT("track_themed"_hash):
	//	style = MenuStyle::XPMS_TRACK_THEMED;
	//	break;
	//case TEXT("themed"_hash):
	//	style = MenuStyle::XPMS_THEMED;
	//	break;
	//default:
	//	break;
	//}
	//return style;

	return XPMENUBAR::StyleFromString(tsStyle);
}

void XPMENUBAR::UAHDrawMenuBar(HWND mHwnd, UAHMENU* pUDM) noexcept
{
	m_bDrawSysButtons = false;

	if (!m_menuTheme)
		m_menuTheme = DcxUXModule::dcxOpenThemeData(mHwnd, L"Menu");

	RECT rc{};

	// get the menubar rect
	{
		MENUBARINFO mbi = { sizeof(mbi) };
		GetMenuBarInfo(mHwnd, OBJID_MENU, 0, &mbi);

		RECT rcWindow;
		GetWindowRect(mHwnd, &rcWindow);

		// the rcBar is offset by the window rect
		rc = mbi.rcBar;
		OffsetRect(&rc, -rcWindow.left, -rcWindow.top);
	}

	switch (m_Style)
	{
	case MainMenuStyle::XPMS_ICY:
	case MainMenuStyle::XPMS_OFFICE2003:
	case MainMenuStyle::XPMS_GRADE:
	{
		const auto clrStart = (m_Default.m_Colours.m_clrBack != CLR_INVALID) ? m_Default.m_Colours.m_clrBack : RGB(184, 199, 146);
		const auto clrEnd = (m_Default.m_Colours.m_clrHot != CLR_INVALID) ? m_Default.m_Colours.m_clrHot : RGB(240, 243, 231);
		XPopupMenuItem::DrawGradient(pUDM->hdc, &rc, clrStart, clrEnd, true);
	}
	break;
	case MainMenuStyle::XPMS_ICY_REV:
	case MainMenuStyle::XPMS_OFFICE2003_REV:
	case MainMenuStyle::XPMS_GRADE_REV:
	{
		const auto clrStart = (m_Default.m_Colours.m_clrHot != CLR_INVALID) ? m_Default.m_Colours.m_clrHot : RGB(240, 243, 231);
		const auto clrEnd = (m_Default.m_Colours.m_clrBack != CLR_INVALID) ? m_Default.m_Colours.m_clrBack : RGB(184, 199, 146);
		XPopupMenuItem::DrawGradient(pUDM->hdc, &rc, clrStart, clrEnd, true);
	}
	break;
	case MainMenuStyle::XPMS_None:
		break;
	case MainMenuStyle::XPMS_CUSTOMBIG:
	{
		if (m_BkgImage.m_hBitmap)
			dcxDrawBitMap(pUDM->hdc, &rc, m_BkgImage.m_hBitmap, (m_Style != MainMenuStyle::XPMS_CUSTOM), false);
	}
	break;
	case MainMenuStyle::XPMS_OFFICEXP:
	case MainMenuStyle::XPMS_CUSTOM:
	case MainMenuStyle::XPMS_NORMAL:
	default:
	{
		if (m_Default.m_Colours.m_clrBack != CLR_INVALID)	// if menu colour set, use it
			Dcx::FillRectColour(pUDM->hdc, &rc, m_Default.m_Colours.m_clrBack);
		else if (m_menuTheme)	// otherwise try themed drawing
			DcxUXModule::dcxDrawThemeBackground(m_menuTheme, pUDM->hdc, MENU_BARBACKGROUND, (pUDM->dwFlags == 0xa00 ? MB_ACTIVE : MB_INACTIVE), &rc, nullptr);
		else
			Dcx::FillRectColour(pUDM->hdc, &rc, GetSysColor(COLOR_MENUBAR));	// if all else fails draw as standard menu colour.
	}
	break;
	}

	//// if bitmap set draw it over the background colour.
	//if (m_BkgImage.m_hBitmap)
	//	dcxDrawBitMap(pUDM->hdc, &rc, m_BkgImage.m_hBitmap, (m_Style != MainMenuStyle::XPMS_CUSTOM), false);
}

static ULONG_PTR dcxGetMenuItemData(HMENU hMenu, int iPos) noexcept
{
	MENUITEMINFO mii = { sizeof(mii), MIIM_DATA };

	GetMenuItemInfo(hMenu, iPos, TRUE, &mii);

	return mii.dwItemData;
}

struct DCXMENUITEMINFO
{
	MENUITEMINFO m_mi{ sizeof(MENUITEMINFO), MIIM_TYPE };
	TCHAR m_szString[256]{};

	DCXMENUITEMINFO() = default;

	DCXMENUITEMINFO(const MENUITEMINFO& m_mi) noexcept
		: m_mi(m_mi)
	{
	}

	bool operator==(const DCXMENUITEMINFO& other) const = default;
};

static DCXMENUITEMINFO dcxGetMenubarItemInfo(HMENU hMenu, int iPos) noexcept
{
	DCXMENUITEMINFO mii;

	if (!hMenu || iPos < 0)
		return mii;

	//NB: These must be done as seperate calls, they dont work when combined.
	GetMenuItemInfo(hMenu, iPos, TRUE, &mii.m_mi);

	mii.m_mi.fMask = MIIM_STATE;
	GetMenuItemInfo(hMenu, iPos, TRUE, &mii.m_mi);

	mii.m_mi.fMask = MIIM_BITMAP;
	GetMenuItemInfo(hMenu, iPos, TRUE, &mii.m_mi);

	mii.m_mi.fMask = MIIM_STRING;
	mii.m_mi.dwTypeData = &mii.m_szString[0];
	mii.m_mi.cch = gsl::narrow_cast<UINT>(std::size(mii.m_szString) - 1);

	GetMenuItemInfo(hMenu, iPos, TRUE, &mii.m_mi);

	return mii;
}

void XPMENUBAR::dcxDrawMenuIcon(HMENU hMenu, int iPos, HDC hdc, LPRECT prc) noexcept
{
	if (!prc || !hdc || !hMenu)
		return;

	// item is an icon.
	if (auto hIconWnd = to_hwnd(dcxGetMenuItemData(hMenu, iPos)); hIconWnd)
	{
		int iWidth = 16;
		int iHeight = 16;
		HICON hIcon{};
		if (IsWindow(hIconWnd))
		{
			// data is a window, get icon ptr
			iWidth = DcxDPIModule::dcxGetWindowMetrics(hIconWnd, SM_CXSMICON);
			iHeight = DcxDPIModule::dcxGetWindowMetrics(hIconWnd, SM_CYSMICON);
			hIcon = Dcx::dcxWindow_GetIcon(hIconWnd, ICON_SMALL2, DcxDPIModule::dcxGetDpiForWindow(hIconWnd));

			if (!hIcon)
				hIcon = Dcx::dcxClass_GetPtr<HICON>(hIconWnd, GCLP_HICONSM);

			if (!hIcon)
				hIcon = Dcx::dcxClass_GetPtr<HICON>(hIconWnd, GCLP_HICON);
		}
		else {
			// data is NOT a window, assume its an actual icon.
			const auto iDPI = DcxDPIModule::dcxGetDpiForSystem();
			iWidth = DcxDPIModule::dcxGetSystemMetricsForDpi(SM_CXSMICON, iDPI);
			iHeight = DcxDPIModule::dcxGetSystemMetricsForDpi(SM_CYSMICON, iDPI);
			hIcon = reinterpret_cast<HICON>(hIconWnd);
		}

		if (hIcon)
		{
			//now center icon in item area.
			const int iLeft = prc->left + (((prc->right - prc->left) - iWidth) / 2);
			const int iTop = prc->top + (((prc->bottom - prc->top) - iHeight) / 2);

			// finally draw icon
			DrawIconEx(hdc, iLeft, iTop, hIcon, iWidth, iHeight, 0, nullptr, DI_NORMAL);
		}
	}
}

void XPMENUBAR::dcxDrawSystemButton(HTHEME hTheme, int iStateID, HDC hdc, LPRECT prc, HBITMAP hBm) noexcept
{
	if (!prc || !hBm)
		return;

	if (!m_Default.m_hBkgNormal.m_hBitmap)
		Dcx::FillRectColour(hdc, prc, m_Default.m_Colours.m_clrBack);

	if (hTheme)
	{
		int iItemPartId = MENU_BARBACKGROUND;
		if (hBm == HBMMENU_MBAR_CLOSE)
		{
			iItemPartId = MENU_SYSTEMCLOSE;
			CopyRect(&m_rcClose, prc);
		}
		else if (hBm == HBMMENU_MBAR_MINIMIZE)
		{
			iItemPartId = MENU_SYSTEMMINIMIZE;
			CopyRect(&m_rcMin, prc);
		}
		else if (hBm == HBMMENU_MBAR_RESTORE)
		{
			iItemPartId = MENU_SYSTEMRESTORE;
			CopyRect(&m_rcRestore, prc);
		}

		DcxUXModule::dcxDrawThemeBackground(hTheme, hdc, iItemPartId, iStateID, prc, nullptr);
	}
	else {
		// draw using non theme method.
		LPWSTR szResource{};
		if (hBm == HBMMENU_MBAR_MINIMIZE)
			szResource = MAKEINTRESOURCEW(45);
		else if (hBm == HBMMENU_MBAR_RESTORE)
			szResource = MAKEINTRESOURCEW(46);
		else if (hBm == HBMMENU_MBAR_CLOSE)
			szResource = MAKEINTRESOURCEW(47);

		const auto iWidth = (prc->right - prc->left);
		const auto iHeight = (prc->bottom - prc->top);
		if (auto hIcon = static_cast<HICON>(LoadImageW(GetModuleHandle(nullptr), szResource, IMAGE_ICON, iWidth, iHeight, LR_SHARED)); hIcon)
			DrawIconEx(hdc, prc->left, prc->top, hIcon, iWidth, iHeight, 0, nullptr, DI_NORMAL);
	}
}

XPMENUBARITEM XPMENUBAR::UAHGetMenuBarItemData(int iPosition) noexcept
{
	XPMENUBARITEM& mbi = this->m_Default;
	//mbi.m_hBkg.m_hBitmap = nullptr;

	try {
		if (this->m_ItemSettings.contains(iPosition))
			mbi = this->m_ItemSettings[iPosition];
	}
	catch (...) {};

	return mbi;
}

//XPMENUBARDRAWCOLOURS XPMENUBAR::UAHGetMenuBarColours(const XPMENUBARITEM & mbi, UINT itemState) noexcept
//{
//	XPMENUBARDRAWCOLOURS clrs{ mbi.m_Colours.m_clrBox, mbi.m_Colours.m_clrText, mbi.m_Colours.m_clrBox, mbi.m_Colours.m_clrBack };
//
//	if (this->m_bDrawBorder)
//		clrs.m_clrBorder = mbi.m_Colours.m_clrBorder;
//
//	if (itemState & ODS_HOTLIGHT)
//	{
//		// hot tracking
//		clrs.m_clrFill = mbi.m_Colours.m_clrHot;
//		clrs.m_clrText = mbi.m_Colours.m_clrHotText;
//		if (this->m_bDrawBorder)
//			clrs.m_clrBorder = mbi.m_Colours.m_clrHotBorder;
//	}
//	if (itemState & ODS_SELECTED)
//	{
//		clrs.m_clrFill = mbi.m_Colours.m_clrSelection;
//		clrs.m_clrText = mbi.m_Colours.m_clrSelectedText;
//		if (this->m_bDrawBorder)
//			clrs.m_clrBorder = mbi.m_Colours.m_clrSelectionBorder;
//	}
//	if ((itemState & ODS_GRAYED) || (itemState & ODS_DISABLED))
//	{
//		// disabled / grey text
//		clrs.m_clrFill = mbi.m_Colours.m_clrDisabled;
//		clrs.m_clrText = mbi.m_Colours.m_clrDisabledText;
//		if (this->m_bDrawBorder)
//			clrs.m_clrBorder = mbi.m_Colours.m_clrBorder;
//	}
//
//	return clrs;
//}
//
//XPMENUBARDRAWCOLOURS XPMENUBAR::UAHGetMenuBarColours(int iPosition, UINT itemState) noexcept
//{
//	return UAHGetMenuBarColours(UAHGetMenuBarItemData(iPosition), itemState);
//}
//
//XPMENUBARDRAWCOLOURS XPMENUBAR::UAHGetMenuBarColours(UAHDRAWMENUITEM* pUDMI) noexcept
//{
//	return UAHGetMenuBarColours(pUDMI->umi.iPosition, pUDMI->dis.itemState);
//}
//
//BARITEMSTATES XPMENUBAR::UAHGetThemeState(UAHDRAWMENUITEM* pUDMI) noexcept
//{
//	auto iStateID = MBI_NORMAL;
//	//if ((pUDMI->dis.itemState & ODS_INACTIVE) | (pUDMI->dis.itemState & ODS_DEFAULT))
//	//{
//	//	// normal display
//	//	iStateID = MBI_NORMAL;
//	//}
//
//	if (pUDMI->dis.itemState & ODS_HOTLIGHT)
//	{
//		// hot tracking
//		iStateID = MBI_HOT;
//	}
//	if (pUDMI->dis.itemState & ODS_SELECTED)
//	{
//		// clicked -- MENU_POPUPITEM has no state for this, though MENU_BARITEM does
//		iStateID = MBI_PUSHED;
//	}
//	if ((pUDMI->dis.itemState & ODS_GRAYED) || (pUDMI->dis.itemState & ODS_DISABLED))
//	{
//		// disabled / grey text
//		switch (iStateID)
//		{
//		case MBI_HOT:
//			iStateID = MBI_DISABLEDHOT;
//			break;
//		case MBI_PUSHED:
//			iStateID = MBI_DISABLEDPUSHED;
//			break;
//		case MBI_NORMAL:
//		default:
//			iStateID = MBI_DISABLED;
//			break;
//		}
//	}
//	return iStateID;
//}

void XPMENUBAR::UAHDrawMenuBarItem(HWND mHwnd, UAHDRAWMENUITEM* pUDMI) noexcept
{
	//const auto mbi = UAHGetMenuBarItemData(pUDMI->umi.iPosition);
	//const auto mbistate = mbi.getStateData(pUDMI);
	//
	//// get the menu item string
	//wchar_t menuString[256]{};
	//MENUITEMINFO mii = { sizeof(mii), MIIM_STRING };
	//{
	//	mii.dwTypeData = &menuString[0];
	//	mii.cch = gsl::narrow_cast<UINT>(std::size(menuString) - 1);
	//
	//	GetMenuItemInfo(pUDMI->um.hmenu, pUDMI->umi.iPosition, TRUE, &mii);
	//}
	//
	//// get the item state for drawing
	//DWORD dwFlags = DT_CENTER | DT_SINGLELINE | DT_VCENTER;
	//
	//if (pUDMI->dis.itemState & ODS_NOACCEL)
	//	dwFlags |= DT_HIDEPREFIX;
	//
	//if (!this->m_menuTheme)
	//	this->m_menuTheme = DcxUXModule::dcxOpenThemeData(mHwnd, L"Menu");
	//
	////pUDMI->dis.rcItem.bottom++; // removes gap
	//
	//if (mbistate.m_Img.m_hBitmap)
	//	dcxDrawBitMap(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Img.m_hBitmap, true, false);
	//else {
	//	if (this->m_BkgImage.m_hBitmap)
	//		dcxDrawTranslucentRect(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrFill, mbistate.m_Clrs.m_clrBorder, this->m_bDrawRoundedBorder);
	//	else {
	//		if (this->m_bDrawRoundedBorder)
	//			Dcx::FillRectColour(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrBack);
	//
	//		dcxDrawRect(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrFill, mbistate.m_Clrs.m_clrBorder, this->m_bDrawRoundedBorder);
	//	}
	//}
	//
	//if (const auto fType = dcxGetMenuItemType(pUDMI->um.hmenu, pUDMI->umi.iPosition); dcx_testflag(fType, MFT_BITMAP))
	//{
	//	// item is a bitmap type, so its either the system menu icon, min, restore, or close
	//	// (wont be max button, as it must already be max to have these items in the menubar)
	//	const auto hBm = dcxGetMenuItemBitmap(pUDMI->um.hmenu, pUDMI->umi.iPosition);
	//
	//	if (hBm > HBMMENU_POPUP_MINIMIZE)
	//	{
	//		// not a preset bitmap type, assume its an actual bitmap.
	//		dcxDrawBitMap(pUDMI->um.hdc, &pUDMI->dis.rcItem, hBm, true, false);
	//	}
	//	else if (hBm == HBMMENU_SYSTEM)
	//	{
	//		// item is an icon.
	//		dcxDrawMenuIcon(pUDMI->um.hmenu, pUDMI->umi.iPosition, pUDMI->um.hdc, &pUDMI->dis.rcItem);
	//	}
	//	else {
	//		m_bDrawSysButtons = true;
	//		dcxDrawSystemButton(this->m_menuTheme, mbistate.m_ThemeState, pUDMI->um.hdc, &pUDMI->dis.rcItem, hBm);
	//	}
	//}
	//else if (!_ts_isEmpty(menuString))
	//{
	//	if (this->m_menuTheme)
	//	{
	//		const DTTOPTS opts = { sizeof(opts), (this->m_bDrawShadowText ? DTT_TEXTCOLOR | DTT_SHADOWCOLOR : DTT_TEXTCOLOR), mbistate.m_Clrs.m_clrText,0,RGB(0,0,0) };
	//
	//		DcxUXModule::dcxDrawThemeTextEx(this->m_menuTheme, pUDMI->um.hdc, MENU_BARITEM, mbistate.m_ThemeState, &menuString[0], mii.cch, dwFlags, &pUDMI->dis.rcItem, &opts);
	//	}
	//	else {
	//		if (this->m_bDrawShadowText)
	//			dcxDrawShadowText(pUDMI->um.hdc, &menuString[0], mii.cch, &pUDMI->dis.rcItem, dwFlags, mbistate.m_Clrs.m_clrText, RGB(0, 0, 0), 5, 5);
	//		else {
	//			const auto clrOld = SetTextColor(pUDMI->um.hdc, mbistate.m_Clrs.m_clrText);
	//			DrawTextW(pUDMI->um.hdc, &menuString[0], mii.cch, &pUDMI->dis.rcItem, dwFlags);
	//			SetTextColor(pUDMI->um.hdc, clrOld);
	//		}
	//	}
	//}

	const auto mbi = UAHGetMenuBarItemData(pUDMI->umi.iPosition);
	const auto mbistate = mbi.getStateData(pUDMI);

	// get the menu item string
	const auto mii = dcxGetMenubarItemInfo(pUDMI->um.hmenu, pUDMI->umi.iPosition);

	// get the item state for drawing
	DWORD dwFlags = DT_CENTER | DT_SINGLELINE | DT_VCENTER;

	if (pUDMI->dis.itemState & ODS_NOACCEL)
		dwFlags |= DT_HIDEPREFIX;

	if (!this->m_menuTheme)
		this->m_menuTheme = DcxUXModule::dcxOpenThemeData(mHwnd, L"Menu");

	if (this->m_bMergeWindowBarAndMenu)
		pUDMI->dis.rcItem.bottom++; // removes gap

	if (mbistate.m_Img.m_hBitmap)
		dcxDrawBitMap(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Img.m_hBitmap, true, false);
	else {
		if (this->m_BkgImage.m_hBitmap)
			dcxDrawTranslucentRect(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrFill, mbistate.m_Clrs.m_clrBorder, this->m_bDrawRoundedBorder);
		else {
			if (this->m_bDrawRoundedBorder)
				Dcx::FillRectColour(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrBack);

			dcxDrawRect(pUDMI->um.hdc, &pUDMI->dis.rcItem, mbistate.m_Clrs.m_clrFill, mbistate.m_Clrs.m_clrBorder, this->m_bDrawRoundedBorder);
		}
	}

	if (dcx_testflag(mii.m_mi.fType, MFT_BITMAP))
	{
		// item is a bitmap type, so its either the system menu icon, min, restore, or close
		// (wont be max button, as it must already be max to have these items in the menubar)
		const auto hBm = mii.m_mi.hbmpItem;

		if (hBm > HBMMENU_POPUP_MINIMIZE)
		{
			// not a preset bitmap type, assume its an actual bitmap.
			dcxDrawBitMap(pUDMI->um.hdc, &pUDMI->dis.rcItem, hBm, true, false);
		}
		else if (hBm == HBMMENU_SYSTEM)
		{
			// item is an icon.
			dcxDrawMenuIcon(pUDMI->um.hmenu, pUDMI->umi.iPosition, pUDMI->um.hdc, &pUDMI->dis.rcItem);
		}
		else {
			m_bDrawSysButtons = true;
			dcxDrawSystemButton(this->m_menuTheme, mbistate.m_ThemeState, pUDMI->um.hdc, &pUDMI->dis.rcItem, hBm);
		}
	}
	else if (!_ts_isEmpty(mii.m_szString))
	{
		if (this->m_menuTheme)
		{
			const DTTOPTS opts = { sizeof(opts), (this->m_bDrawShadowText ? DTT_TEXTCOLOR | DTT_SHADOWCOLOR : DTT_TEXTCOLOR), mbistate.m_Clrs.m_clrText,0,RGB(0,0,0) };

			DcxUXModule::dcxDrawThemeTextEx(this->m_menuTheme, pUDMI->um.hdc, MENU_BARITEM, mbistate.m_ThemeState, &mii.m_szString[0], mii.m_mi.cch, dwFlags, &pUDMI->dis.rcItem, &opts);
		}
		else {
			if (this->m_bDrawShadowText)
				dcxDrawShadowText(pUDMI->um.hdc, &mii.m_szString[0], mii.m_mi.cch, &pUDMI->dis.rcItem, dwFlags, mbistate.m_Clrs.m_clrText, RGB(0, 0, 0), 5, 5);
			else {
				const auto clrOld = SetTextColor(pUDMI->um.hdc, mbistate.m_Clrs.m_clrText);
				DrawTextW(pUDMI->um.hdc, &mii.m_szString[0], mii.m_mi.cch, &pUDMI->dis.rcItem, dwFlags);
				SetTextColor(pUDMI->um.hdc, clrOld);
			}
		}
	}
}

void XPMENUBAR::UAHDrawMenuNCBottomLine(HWND hWnd) const noexcept
{
	if (!hWnd)
		return;

	MENUBARINFO mbi = { sizeof(mbi) };
	if (!GetMenuBarInfo(hWnd, OBJID_MENU, 0, &mbi))
		return;

	RECT rcClient{};
	GetClientRect(hWnd, &rcClient);
	MapWindowRect(hWnd, nullptr, &rcClient);

	RECT rcWindow{};
	GetWindowRect(hWnd, &rcWindow);

	OffsetRect(&rcClient, -rcWindow.left, -rcWindow.top);

	// the rcBar is offset by the window rect
	RECT rcAnnoyingLine = rcClient;
	rcAnnoyingLine.bottom = rcAnnoyingLine.top;
	rcAnnoyingLine.top--;

	//RECT rcAnnoyingLine = mbi.rcBar;
	//rcAnnoyingLine.top = rcAnnoyingLine.bottom;
	//rcAnnoyingLine.bottom = rcAnnoyingLine.top + 2;

	if (HDC hdc = GetWindowDC(hWnd); hdc)
	{
		Dcx::FillRectColour(hdc, &rcAnnoyingLine, m_Default.m_Colours.m_clrBack);
		ReleaseDC(hWnd, hdc);
	}
}

void XPMENUBAR::UAHDrawUpdateSysButtons(HWND hWnd, POINT pos) noexcept
{
	//POINT pos{};
	//GetCursorPos(&pos);

	RECT rcWindow{};
	GetWindowRect(hWnd, &rcWindow);

	pos.x -= rcWindow.left;
	pos.y -= rcWindow.top;

	if (HDC hdc = GetWindowDC(hWnd); hdc)
	{
		dcxDrawSystemButton(this->m_menuTheme, PtInRect(&m_rcClose, pos) ? MBI_HOT : MBI_NORMAL, hdc, &m_rcClose, HBMMENU_MBAR_CLOSE);
		dcxDrawSystemButton(this->m_menuTheme, PtInRect(&m_rcMin, pos) ? MBI_HOT : MBI_NORMAL, hdc, &m_rcMin, HBMMENU_MBAR_MINIMIZE);
		dcxDrawSystemButton(this->m_menuTheme, PtInRect(&m_rcRestore, pos) ? MBI_HOT : MBI_NORMAL, hdc, &m_rcRestore, HBMMENU_MBAR_RESTORE);

		ReleaseDC(hWnd, hdc);
	}
}

// [+FLAGS] [ARGS]

void XPMENUBAR::Setup(HWND mHwnd, const XSwitchFlags& xflags, TString tsArgs)
{
	// control the custom menu bar settings
	if (!xflags[TEXT('+')])
		throw DcxExceptions::dcxInvalidFlag();

	// Enable flag is used by its self, cant be combined with other flags.
	// e = enable, [ARGS] = 1 or 0
	// r = enable/disable rounded borders, [ARGS] = 1 or 0
	// O = enable/disable drawing borders, [ARGS] = 1 or 0
	// m = enable/disable merge menubar and its menu when open, [ARGS] = 1 or 0
	// f = load background image, [ARGS] = [+fileflags] path/filename.bmp or [ARGS] = [ITEM INDEX] [+fileflags] path/filename.bmp
	// F = load background image for whole menubar, [ARGS] = path/filename.bmp or [ARGS] = [ITEM INDEX] path/filename.bmp
	// s = enable/disable shadow text, [ARGS] = 1 or 0
	// v = visible/invisible menubar (works with custom or standard menubars)
	// S = menubar style, [ARGS] = stylename
	// 
	// i = item specific. combines with other flags +it = set item text colour.
	// R = redraw menubar. (can be combined with any flags, or used by its self)
	// 
	// [ARGS] = [ITEM INDEX] [TEXT] [SELECTED TEXT] [HOT TEXT] [BACKGROUND] [SELECTED BACKGROUND] [HOT BACKGROUND] [BORDER] [SELECTED BORDER] [HOT BORDER]
	// or when not item specific
	// [ARGS] = [TEXT] [SELECTED TEXT] [HOT TEXT] [BACKGROUND] [SELECTED BACKGROUND] [HOT BACKGROUND] [BORDER] [SELECTED BORDER] [HOT BORDER]
	//
	// t = text colour.
	// T = selected text colour.
	// H = hot text colour.
	// b = background colour
	// B = selected background colour.
	// h = hot background colour.
	// w = border colour.
	// W = selected border colour.
	// o = hot border colour.

	auto _LoadMenuItemImage = [](XPMENUBARITEM& xpItem, const TString& tsFname, const XSwitchFlags& fFlags) {
		if (fFlags[L'n']) //normal
		{
			if (tsFname.empty())
				xpItem.m_hBkgNormal.reset();
			else {
				xpItem.m_hBkgNormal.m_tsFilename = tsFname;
				xpItem.m_hBkgNormal.m_hBitmap = dcxLoadBitmap(xpItem.m_hBkgNormal.m_hBitmap, xpItem.m_hBkgNormal.m_tsFilename);
			}
		}

		if (fFlags[L's']) //selected
		{
			if (tsFname.empty())
				xpItem.m_hBkgSelected.reset();
			else {
				xpItem.m_hBkgSelected.m_tsFilename = tsFname;
				xpItem.m_hBkgSelected.m_hBitmap = dcxLoadBitmap(xpItem.m_hBkgSelected.m_hBitmap, xpItem.m_hBkgSelected.m_tsFilename);
			}
		}

		if (fFlags[L'h']) //hot
		{
			if (tsFname.empty())
				xpItem.m_hBkgHot.reset();
			else {
				xpItem.m_hBkgHot.m_tsFilename = tsFname;
				xpItem.m_hBkgHot.m_hBitmap = dcxLoadBitmap(xpItem.m_hBkgHot.m_hBitmap, xpItem.m_hBkgHot.m_tsFilename);
			}
		}
	};
	const auto numtok = tsArgs.numtok();

	if (xflags[TEXT('e')])
	{
		// enable/disable
		m_bEnable = (tsArgs == TEXT("1"));
	}
	else if (xflags[TEXT('r')])
	{
		// enable/disable
		m_bDrawRoundedBorder = (tsArgs == TEXT("1"));
	}
	else if (xflags[TEXT('m')])
	{
		// enable/disable, Merge top of menu with bottom of menubar item.
		m_bMergeWindowBarAndMenu = (tsArgs == TEXT("1"));
	}
	else if (xflags[TEXT('O')])
	{
		// enable/disable
		m_bDrawBorder = (tsArgs == TEXT("1"));
	}
	else if (xflags[TEXT('f')] && !xflags[TEXT('i')])
	{
		// load bkg image.
		const XSwitchFlags fFlags(tsArgs.getfirsttok(1));
		const auto tsFname(tsArgs.getlasttoks());

		_LoadMenuItemImage(m_Default, tsFname, fFlags);
	}
	else if (xflags[TEXT('s')])
	{
		// enable/disable
		m_bDrawShadowText = (tsArgs == TEXT("1"));
	}
	else if (xflags[TEXT('S')])
	{
		// style
		m_Style = XPopupMenu::parseStyle(tsArgs);
	}
	else if (xflags[TEXT('v')])
	{
		auto hTmp = GetMenu(mHwnd);

		// visable/invisable
		if (tsArgs == TEXT("1"))
		{
			if (m_hMenuBackup && m_hMenuBackup != hTmp && IsMenu(m_hMenuBackup))
			{
				SetMenu(mHwnd, m_hMenuBackup);
				m_hMenuBackup = nullptr;
			}
		}
		else {
			if (!m_hMenuBackup && m_hMenuBackup != hTmp)
			{
				SetMenu(mHwnd, nullptr);
				m_hMenuBackup = hTmp;
			}
		}
	}
	else {

		auto _SetColours = [](const XSwitchFlags& xflags, const TString& tsArgs, const XPMENUBARCOLORS& colDefaults) {
			XPMENUBARCOLORS cols{ colDefaults };
			const static XPMENUBARCOLORS defcols;

			if (xflags[TEXT('t')])
			{
				// value of -1 (CLR_INVALID) means ignore.
				// value of `def` means set to default.
				if (const auto tsClr(tsArgs.gettok(1)); tsClr == L"def")
					cols.m_clrText = defcols.m_clrText;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrText = clr;
			}
			if (xflags[TEXT('T')])
			{
				if (const auto tsClr(tsArgs.gettok(2)); tsClr == L"def")
					cols.m_clrSelectedText = defcols.m_clrSelectedText;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrSelectedText = clr;
			}
			if (xflags[TEXT('H')])
			{
				if (const auto tsClr(tsArgs.gettok(3)); tsClr == L"def")
					cols.m_clrHotText = defcols.m_clrHotText;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrHotText = clr;
			}
			if (xflags[TEXT('b')])
			{
				if (const auto tsClr(tsArgs.gettok(4)); tsClr == L"def")
					cols.m_clrBack = defcols.m_clrBack;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrBack = clr;
				cols.m_clrBox = cols.m_clrBack;
			}
			if (xflags[TEXT('B')])
			{
				if (const auto tsClr(tsArgs.gettok(5)); tsClr == L"def")
					cols.m_clrSelection = defcols.m_clrSelection;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrSelection = clr;
			}
			if (xflags[TEXT('h')])
			{
				if (const auto tsClr(tsArgs.gettok(6)); tsClr == L"def")
					cols.m_clrHot = defcols.m_clrHot;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrHot = clr;
			}
			if (xflags[TEXT('w')])
			{
				if (const auto tsClr(tsArgs.gettok(7)); tsClr == L"def")
					cols.m_clrBorder = defcols.m_clrBorder;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrBorder = clr;
			}
			if (xflags[TEXT('W')])
			{
				if (const auto tsClr(tsArgs.gettok(8)); tsClr == L"def")
					cols.m_clrSelectionBorder = defcols.m_clrSelectionBorder;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrSelectionBorder = clr;
			}
			if (xflags[TEXT('o')])
			{
				if (const auto tsClr(tsArgs.gettok(9)); tsClr == L"def")
					cols.m_clrHotBorder = defcols.m_clrHotBorder;
				else if (const auto clr(tsClr.to_<COLORREF>()); clr != CLR_INVALID)
					cols.m_clrHotBorder = clr;
			}
			return cols;
		};

		if (xflags[TEXT('i')])
		{
			// item flags
			const auto mItem = tsArgs.getfirsttok(1).to_int() - 1;
			if (mItem < 0)
				throw DcxExceptions::dcxInvalidItem();

			XPMENUBARITEM xpItem;
			xpItem.m_Colours = m_Default.m_Colours;	// copy existing defaults first.
			if (m_ItemSettings.contains(mItem))	// see if custom item alrdy exists.
				xpItem = m_ItemSettings[mItem];	// if so copy it into new item.

			if (xflags[TEXT('f')])
			{
				// load bkg image.
				const XSwitchFlags fFlags(tsArgs.getnexttok());
				const auto tsFname(tsArgs.getlasttoks());

				_LoadMenuItemImage(xpItem, tsFname, fFlags);
			}
			else {
				if (numtok < 9)
					throw DcxExceptions::dcxInvalidArguments();

				xpItem.m_Colours = _SetColours(xflags, tsArgs.getlasttoks(), xpItem.m_Colours);
			}
			m_ItemSettings[mItem] = xpItem;
		}
		else {
			// general flags
			if (xflags[TEXT('F')])
			{
				// load bkg image.
				m_BkgImage.m_tsFilename = tsArgs;
				if (m_BkgImage.m_tsFilename.empty())
					m_BkgImage.reset();
				else
					m_BkgImage.m_hBitmap = dcxLoadBitmap(m_BkgImage.m_hBitmap, m_BkgImage.m_tsFilename);
			}
			else if (numtok == 9)
				m_Default.m_Colours = _SetColours(xflags, tsArgs, m_Default.m_Colours);
		}
	}
	if (xflags[TEXT('R')])
		DrawMenuBar(mHwnd);
}

XPMENUBARDRAWCOLOURS XPMENUBARITEM::GetDrawColours(UINT itemState) const noexcept
{
	XPMENUBARDRAWCOLOURS clrs{ m_Colours.m_clrBox, m_Colours.m_clrText, m_Colours.m_clrBorder, m_Colours.m_clrBack };

	if (itemState & ODS_HOTLIGHT)
	{
		// hot tracking
		clrs.m_clrFill = m_Colours.m_clrHot;
		clrs.m_clrText = m_Colours.m_clrHotText;
		clrs.m_clrBorder = m_Colours.m_clrHotBorder;
	}
	if (itemState & ODS_SELECTED)
	{
		clrs.m_clrFill = m_Colours.m_clrSelection;
		clrs.m_clrText = m_Colours.m_clrSelectedText;
		clrs.m_clrBorder = m_Colours.m_clrSelectionBorder;
	}
	if ((itemState & ODS_GRAYED) || (itemState & ODS_DISABLED))
	{
		// disabled / grey text
		clrs.m_clrFill = m_Colours.m_clrDisabled;
		clrs.m_clrText = m_Colours.m_clrDisabledText;
		clrs.m_clrBorder = m_Colours.m_clrBorder;
	}

	return clrs;
}

BARITEMSTATES XPMENUBARITEM::GetThemeState(UAHDRAWMENUITEM* pUDMI) noexcept
{
	auto iStateID = MBI_NORMAL;
	//if ((pUDMI->dis.itemState & ODS_INACTIVE) | (pUDMI->dis.itemState & ODS_DEFAULT))
	//{
	//	// normal display
	//	iStateID = MBI_NORMAL;
	//}

	if (pUDMI->dis.itemState & ODS_HOTLIGHT)
	{
		// hot tracking
		iStateID = MBI_HOT;
	}
	if (pUDMI->dis.itemState & ODS_SELECTED)
	{
		// clicked -- MENU_POPUPITEM has no state for this, though MENU_BARITEM does
		iStateID = MBI_PUSHED;
	}
	if ((pUDMI->dis.itemState & ODS_GRAYED) || (pUDMI->dis.itemState & ODS_DISABLED))
	{
		// disabled / grey text
		switch (iStateID)
		{
		case MBI_HOT:
			iStateID = MBI_DISABLEDHOT;
			break;
		case MBI_PUSHED:
			iStateID = MBI_DISABLEDPUSHED;
			break;
		case MBI_NORMAL:
		default:
			iStateID = MBI_DISABLED;
			break;
		}
	}
	return iStateID;
}

const dcxImage& XPMENUBARITEM::GetStateImage(UINT itemState) const noexcept
{
	if ((itemState & ODS_GRAYED) || (itemState & ODS_DISABLED))
		return m_hBkgNormal; // disabled / grey text

	if (itemState & ODS_SELECTED)
		return m_hBkgSelected;	// selected

	if (itemState & ODS_HOTLIGHT)
		return m_hBkgHot; // hot tracking

	return m_hBkgNormal;
}

XPMENUBARITEMSTATEDATA XPMENUBARITEM::getStateData(UAHDRAWMENUITEM* pUDMI) const noexcept
{
	XPMENUBARITEMSTATEDATA bisd{};

	bisd.m_ThemeState = GetThemeState(pUDMI);
	bisd.m_Clrs = GetDrawColours(pUDMI->dis.itemState);
	bisd.m_Img = GetStateImage(pUDMI->dis.itemState);

	return bisd;
}
