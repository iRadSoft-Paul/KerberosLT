#pragma once
#include "definition.h"

class CUniTabWnd;
class CWorklistTabWnd;
class CWorklistBaseWnd;
class CUniMasterTabWnd;
class CMasterWnd;
class CUniTabFactory
{
public:
	CUniTabFactory();
	virtual ~CUniTabFactory();

	virtual CWnd* CreateUniTab() = 0;
};

class CWorklistTabWndFac
{
public:
	CWorklistTabWndFac();
	virtual ~CWorklistTabWndFac();

	CWorklistTabWnd* CreateUniTab(CString strType, CWorklistBaseWnd* pParentWnd, 
		COLORREF bkColor = DEFAULT_BK_COL, 
		COLORREF bkActColor = DEFAULT_TAB_OUTLINE_COL,
		COLORREF FontCol = DEFAULT_TAB_OUTLINE_COL,
		COLORREF FontColAct = DEFAULT_BK_COL,
		COLORREF OutCol = DEFAULT_TAB_OUTLINE_COL);

	int nCreateIndex;
};

class CUniMasterTabWndFac
{
public:
	CUniMasterTabWndFac();
	virtual ~CUniMasterTabWndFac();

	CUniMasterTabWnd* CreateUniTab(CString strType, CMasterWnd* pParentWnd,
		COLORREF bkColor = DEFAULT_BK_COL,
		COLORREF bkActColor = DEFAULT_TAB_OUTLINE_COL,
		COLORREF FontCol = DEFAULT_TAB_OUTLINE_COL,
		COLORREF FontColAct = DEFAULT_BK_COL,
		COLORREF OutCol = DEFAULT_TAB_OUTLINE_COL);

	int nCreateIndex;
};
