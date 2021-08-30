#pragma once
#include "UniTabWnd.h"
#include "UniMasterTabTitle.h"
#include "MasterWnd.h"

// CUniMasterTabWnd

class CUniMasterTabWnd : public CUniTabWnd
{
	DECLARE_DYNAMIC(CUniMasterTabWnd)

public:
	CUniMasterTabWnd();
	virtual ~CUniMasterTabWnd();

	// Variable
	CMasterWnd* m_pMasterWnd;
	CUniMasterTabTitle* m_pTabTitle;
	//COLORREF m_bkColor;
	//COLORREF m_bkActColor;
	//COLORREF m_FontCol;
	//COLORREF m_FontColAct;
	//COLORREF m_OutCol;

	//int m_nCreateIndex;
	//CString m_strWorklistType;
	// Method
	//BOOL SetBkColor(COLORREF bkColor) { m_bkColor = bkColor; return TRUE; };
	//BOOL SetCreateIndex(int nIndex);
	//BOOL SetWorklistType(CString strWorklistType);
	//BOOL GetCreateIndex() { return m_nCreateIndex; }
	//CString GetWorklistType() { return m_strWorklistType; };
	BOOL SetTabBase(CMasterWnd* pMasterWnd) { if (pMasterWnd != NULL) { m_pMasterWnd = pMasterWnd; return TRUE; } else return FALSE; };
	BOOL SetTabTitle(CUniMasterTabTitle* pTabTitle) { if (pTabTitle != NULL) { m_pTabTitle = pTabTitle; return TRUE; } else return FALSE; }
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


