#pragma once

#define MAX_LAYOUT_ROW_SELECT 9
#define MAX_LAYOUT_COL_SELECT 9
// CFreeLayoutWnd

class CFreeLayoutWnd : public CWnd
{
	DECLARE_DYNAMIC(CFreeLayoutWnd)

public:
	CFreeLayoutWnd();
	virtual ~CFreeLayoutWnd();
	BOOL m_bMouseIn;
	CRect m_rtFreeLayout[MAX_LAYOUT_ROW_SELECT*MAX_LAYOUT_COL_SELECT];
	BOOL CalFreeLayoutSelect(CRect rtClient);

	int m_nRow;
	int m_nCol;

	int m_nType;

	void SetLayoutType(int nType) {
		m_nType = nType;
	}
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


