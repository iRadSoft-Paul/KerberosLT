#pragma once


// CStitchingOverviewWnd
class CStitchingWnd;
class CStitchingManager;
class CStitchingOverviewWnd : public CWnd
{
	DECLARE_DYNAMIC(CStitchingOverviewWnd)

public:
	CStitchingOverviewWnd();
	virtual ~CStitchingOverviewWnd();
	CStitchingManager* m_pStMan;
	CStitchingWnd* m_pStWnd;
	CFont m_Font;
	void Initialize();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
};


