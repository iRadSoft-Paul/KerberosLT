#pragma once
#include "WorklistTabWnd.h"

// CUniTabTitle

class CWorklistBaseWnd;
class	CUniTabTitle : public CUniTabWnd
{
	DECLARE_DYNAMIC(CUniTabTitle)

public:
	CUniTabTitle();
	virtual ~CUniTabTitle();
// Variable
	CUniTabWnd* m_pTabWnd;
	CWorklistBaseWnd* m_pWorklistBase;
	int m_nUniTabWndIndex;
	BOOL m_bActive;

	int m_nOutline;
	float m_fFontHeight;
	CFont m_Font;
	CString m_strFontName;
	CString m_strText;
// Method
	BOOL SetTabWnd(CUniTabWnd* pTabWnd) { if (pTabWnd != NULL) { m_pTabWnd = pTabWnd; return TRUE; } return FALSE; };
	BOOL SetTabBase(CWorklistBaseWnd* pWorkBase) { if (pWorkBase != NULL) { m_pWorklistBase = pWorkBase; return TRUE; } return FALSE; };
	BOOL SetUniTabWndIndex(int nIndex) { m_nUniTabWndIndex = nIndex; return TRUE; };
	BOOL SetActive(BOOL bActive = TRUE);
	BOOL SetActiveTabWnd(BOOL bActive = TRUE);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


