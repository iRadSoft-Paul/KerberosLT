#pragma once
#include "definition.h"

// CUniXTPButton
//#include <XTToolkitPro.h>
class CUniXTPButton : public CButton
{
	DECLARE_DYNAMIC(CUniXTPButton)

public:
	CUniXTPButton();
	virtual ~CUniXTPButton();
	BOOL m_bSetBkColor;
	BOOL m_bSetTextColor;
	COLORREF m_clrBk;
	COLORREF m_clrText;

	void SetTextColor(BOOL bSet, COLORREF clrText);
	void SetBkColor(BOOL bSet, COLORREF clrBk);
	virtual void RefreshMetrics()
	{
		
		
	}
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};


