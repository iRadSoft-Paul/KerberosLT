#pragma once
#include "WorklistTabWnd.h"

// CEditWnd
class CEditFrame;
class CEditWnd : public CWorklistTabWnd
{
	DECLARE_DYNAMIC(CEditWnd)

public:
	CEditWnd();
	virtual ~CEditWnd();
	CEditFrame* m_pWorklistFrameEdit;
	BOOL m_bInitialized;

	virtual void SetFocusWnd();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


