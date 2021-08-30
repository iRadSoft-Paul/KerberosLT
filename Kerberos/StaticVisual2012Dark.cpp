// StaticVisual2012Dark.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StaticVisual2012Dark.h"
#include "definition.h"

// CStaticVisual2012Dark

IMPLEMENT_DYNAMIC(CStaticVisual2012Dark, CStatic)

CStaticVisual2012Dark::CStaticVisual2012Dark()
{
	m_fFontHeight = 20;
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_strText = L"-";
	m_bDraw = FALSE;
	m_nOutlineWidth = 1;
	m_clOutline = DEFAULT_TAB_OUTLINE_COL;
}

CStaticVisual2012Dark::~CStaticVisual2012Dark()
{
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CStaticVisual2012Dark, CStatic)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CStaticVisual2012Dark 메시지 처리기입니다.




void CStaticVisual2012Dark::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CStatic::OnPaint()을(를) 호출하지 마십시오.

	CRect rectClient;
	GetClientRect(&rectClient);
	CPen pen, *oldpen;
	CBrush brush, *oldbrush = NULL;
	if (m_bDraw)
	{
		pen.CreatePen(PS_SOLID, m_nOutlineWidth, m_clOutline);
	}
	else
	{
		pen.CreateStockObject(NULL_PEN);
	}
	
	brush.CreateSolidBrush(COLORREF(DEFAULT_BK_COL_LIGHT));
	oldpen = dc.SelectObject(&pen);
	oldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rectClient);
	dc.SelectObject(oldbrush);
	dc.SelectObject(oldpen);

	CFont* poldfont = NULL;
	CString strText;
	strText = L"-";
	dc.SetBkColor(COLORREF(DEFAULT_BK_COL_LIGHT));
	dc.SetTextColor(DEFAULT_TAB_OUTLINE_COL);
	poldfont = dc.SelectObject(&m_Font);
	dc.DrawText(m_strText, rectClient, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	//CXTPBufferDC memDC(dc, rectClient);
	//memDC.FillSolidRect(rectClient, COLORREF(DEFAULT_BK_COL));
	//CWnd::DefWindowProc(WM_PAINT, (WPARAM)memDC.m_hDC, 0);
}

void CStaticVisual2012Dark::SetFont(CString strFontname, float fFontHeight)
{
	m_fFontHeight = fFontHeight;
	m_strFontname = strFontname;
	m_Font.DeleteObject();
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontname);
}

void CStaticVisual2012Dark::SetText(CString strText)
{
	m_strText = strText;
}
void CStaticVisual2012Dark::DrawOutline(BOOL bDraw)
{
	m_bDraw = bDraw;
}