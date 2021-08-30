#pragma once


// CUniTabWnd
class CUniTabTitle;
class CWorklistBaseWnd;
class CUniTabWnd : public CWnd
{
	DECLARE_DYNAMIC(CUniTabWnd)

public:
	CUniTabWnd();
	virtual ~CUniTabWnd();
// Variable

	COLORREF m_bkColor;
	COLORREF m_bkActColor;
	COLORREF m_FontCol;
	COLORREF m_FontColAct;
	COLORREF m_OutCol;

	int m_nCreateIndex;
	CString m_strWorklistType;
// Method
	BOOL SetBkColor(COLORREF bkColor) { m_bkColor = bkColor; return TRUE; };
	BOOL SetCreateIndex(int nIndex);
	BOOL SetWorklistType(CString strWorklistType);
	BOOL GetCreateIndex() { return m_nCreateIndex; }
	CString GetWorklistType() { return m_strWorklistType; };
	virtual void SetFocusWnd();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


