#pragma once
#include "UniMasterTabWnd.h"
#include "ProcessingFrame.h"
// CProcessingWnd

class CProcessingWnd : public CUniMasterTabWnd
{
	DECLARE_DYNAMIC(CProcessingWnd)

	CProcessingFrame* m_pProcessingFrm;
public:
	CProcessingWnd();
	virtual ~CProcessingWnd();
	BOOL m_bInitialized;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
};


