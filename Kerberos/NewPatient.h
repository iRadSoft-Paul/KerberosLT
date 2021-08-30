#pragma once
#include "WorklistTabWnd.h"
// CNewPatient
class CNewPatientFrame;
class CNewPatient : public CWorklistTabWnd
{
	DECLARE_DYNAMIC(CNewPatient)

public:
	CNewPatient();
	virtual ~CNewPatient();
	CNewPatientFrame* m_pNewPatientFrame;
	BOOL m_bInitialized;

	virtual void SetFocusWnd();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
};


