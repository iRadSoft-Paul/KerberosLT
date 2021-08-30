#pragma once
#include "WorklistTabWnd.h"

// CModalityWorklist
class CModalityWorklistFrame;
class CModalityWorklist : public CWorklistTabWnd
{
	DECLARE_DYNAMIC(CModalityWorklist)

public:
	CModalityWorklist();
	virtual ~CModalityWorklist();
	CModalityWorklistFrame* m_pMWLFrame;
	BOOL m_bInitialized;

	virtual void SetFocusWnd();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};


