#pragma once
#include "CaptureParentWnd.h"

// CProcessWnd
class CCaptureProcessFrame;
class CCaptureProcessWnd : public CCaptureParentWnd
{
	DECLARE_DYNAMIC(CCaptureProcessWnd)

public:
	CCaptureProcessWnd();
	virtual ~CCaptureProcessWnd();
	CCaptureProcessFrame* m_pCaptureProcessFrame;
	BOOL m_bInitialized;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


