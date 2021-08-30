#pragma once


// CEchoStatusWnd

class CEchoStatusWnd : public CWnd
{
	DECLARE_DYNAMIC(CEchoStatusWnd)

public:
	CEchoStatusWnd();
	virtual ~CEchoStatusWnd();

	COLORREF m_outLineCol;
	COLORREF m_bkCol;
	int m_nOutline;
	CFont m_Font;

	int m_nType;
	CString m_strName;
	CRect m_rtName;
	CRect m_rtImage;

	BOOL m_bEchoStatus;
	CBitmap m_bmpConnect;
	CBitmap m_bmpDisconnect;

	BOOL m_bStop;
	BOOL m_bRunEcho;

	void SetRunEcho(BOOL bSet) { m_bRunEcho = bSet; };
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnDestroy();
};


