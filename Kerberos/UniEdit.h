#pragma once

#include <XTToolkitPro.h>   // Codejock Software Components
// CUniEdit

enum VIEW_TYPE {
	SEARCH_UNI = 0,
	SEARCH_MWL = 1,
	SEARCH_EDIT = 2, 
	SEARCH_NEWP = 3
};
enum EDIT_TYPE {
	SEARCH_VIEW_EDIT = 1
};

class CUniEdit : public CXTPEdit
{
	DECLARE_DYNAMIC(CUniEdit)

public:
	CUniEdit();
	virtual ~CUniEdit();
	COLORREF m_bkCol;
	COLORREF m_FontCol;
	int m_nType;
	int m_nEditType;
	CWnd* m_pParentWnd;
	void SetType(int nType) { m_nType = nType; };
	void SetEditType(int nType) { m_nEditType = nType; };
	void SetParentWnd(CWnd* pWnd) { m_pParentWnd = pWnd; };
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


