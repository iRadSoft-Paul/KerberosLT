#pragma once


// CUniTabCtrl

class CUniTabCtrl : public CTabCtrl
{
	DECLARE_DYNAMIC(CUniTabCtrl)

public:
	CUniTabCtrl();
	virtual ~CUniTabCtrl();

	COLORREF m_colBK;
	COLORREF m_select_border_color;
	COLORREF m_select_text_color;
	COLORREF m_unselect_border_color;
	COLORREF m_unselect_text_color;
	CFont m_Font;
	float m_fFontHeight;
	CString m_strFontName;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct);
	virtual void DrawItem(LPDRAWITEMSTRUCT /*lpDrawItemStruct*/);
};


