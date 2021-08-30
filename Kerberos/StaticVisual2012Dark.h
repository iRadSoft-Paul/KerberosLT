#pragma once

#include <XTToolkitPro.h>   // Codejock Software Components
// CStaticVisual2012Dark

class CStaticVisual2012Dark : public CStatic
{
	DECLARE_DYNAMIC(CStaticVisual2012Dark)

public:
	CStaticVisual2012Dark();
	virtual ~CStaticVisual2012Dark();
	float m_fFontHeight;
	CFont m_Font;
	CString m_strText, m_strFontname;
	BOOL m_bDraw;
	int m_nOutlineWidth;
	COLORREF m_clOutline;

	void SetFont(CString strFontname, float fFontHeight);
	void SetText(CString strText);
	void DrawOutline(BOOL bDraw);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();

};


