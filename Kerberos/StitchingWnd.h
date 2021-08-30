#pragma once
#include "UniMasterTabWnd.h"

// CStitchingWnd
class CStitchingOverviewWnd;
class CStitchingCtrlWnd;
class CStitchingToolWnd;
class CStitchingWnd : public CUniMasterTabWnd
{
	DECLARE_DYNAMIC(CStitchingWnd)

public:
	CStitchingWnd();
	virtual ~CStitchingWnd();
	BOOL m_bInitialized;
	CRect m_rtStToolWnd;
	CStitchingToolWnd* m_pStToolWnd;
	CRect m_rtStOverViewWnd;
	CStitchingOverviewWnd* m_pStOverviewWnd;
	CRect m_rtStCtrlWnd;
	CStitchingCtrlWnd* m_pStCtrlWnd;
	CFont m_Font;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaintClipboard(CWnd* pClipAppWnd, HGLOBAL hPaintStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


