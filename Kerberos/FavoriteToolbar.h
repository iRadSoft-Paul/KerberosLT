#pragma once


// CFavoriteToolbar

class CFavoriteToolbar : public CWnd
{
	DECLARE_DYNAMIC(CFavoriteToolbar)

public:
	CFavoriteToolbar();
	virtual ~CFavoriteToolbar();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


