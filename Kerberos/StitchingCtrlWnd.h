#pragma once


// CStitchingCtrlWnd
class CStitchingWnd;
class CStitchingManager;
class CStitchingCtrlWnd : public CWnd
{
	DECLARE_DYNAMIC(CStitchingCtrlWnd)

public:
	CStitchingCtrlWnd();
	virtual ~CStitchingCtrlWnd();
	CStitchingWnd* m_pStWnd;
	CStitchingManager* m_pStMan;
	double m_dZoomClinet, m_dZoom, m_dZoomDist;
	BOOL m_bPan;
	BOOL m_bZoom;
	BOOL m_bWindowWL;
	int m_nMoveCount;
	CPoint m_ptPan, m_ptPanBase, m_ptPanPrev, m_ptMoveBase, m_ptMovePrev;
	void SetFunc(int nFunc);
	BOOL m_bLButtonDown, m_bRButtonDown;
	CPoint m_ptZoom, m_ptZoomBase, m_ptZoomPrev, m_ptMouseMove;
	CFont m_Font;
	double CalFitLR();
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
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};


