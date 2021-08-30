#pragma once
#include "UniMasterTabWnd.h"
#include "MasterWnd.h"
// CUniMasterTabTitle
class CMasterWnd;
class CUniMasterTabWnd;
class CUniMasterTabTitle : public CUniTabWnd
{
	DECLARE_DYNAMIC(CUniMasterTabTitle)

public:
	CUniMasterTabTitle();
	virtual ~CUniMasterTabTitle();
	CMasterWnd* m_pMasterWnd;
	CUniMasterTabWnd* m_pTabWnd;
	int m_nUniTabWndIndex;
	BOOL m_bActive;

	int m_nOutline;
	float m_fFontHeight;
	CFont m_Font;
	CString m_strFontName;
	CString m_strText;
	// Method
	//BOOL SetBkColor(COLORREF bkColor) { m_bkColor = bkColor; return TRUE; };
	BOOL SetTabWnd(CUniMasterTabWnd* pTabWnd) { if (pTabWnd != NULL) { m_pTabWnd = pTabWnd; return TRUE; } return FALSE; };
	BOOL SetTabBase(CMasterWnd* pMasterwnd) { if (pMasterwnd != NULL) { m_pMasterWnd = pMasterwnd; return TRUE; } return FALSE; };
	BOOL SetUniTabWndIndex(int nIndex) { m_nUniTabWndIndex = nIndex; return TRUE; };
	BOOL SetActive(BOOL bActive = TRUE);
	BOOL SetActiveTabWnd(BOOL bActive = TRUE);

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
};


