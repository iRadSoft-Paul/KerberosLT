#include "stdafx.h"
#include "UniXTPTabPaintManagerColorSet.h"
#include "definition.h"

CUniXTPTabPaintManagerColorSet::CUniXTPTabPaintManagerColorSet()
{

}


CUniXTPTabPaintManagerColorSet::~CUniXTPTabPaintManagerColorSet()
{

}
void CUniXTPTabPaintManagerColorSet::FillHeader(	CDC* pDC,	CRect rc,	CXTPTabManager* pTabManager)
{
	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
}

void CUniXTPTabPaintManagerColorSet::FillNavigateButton(CDC* pDC, CXTPTabManagerNavigateButton* pButton,	CRect& rc)
{
	CRect rt, rts;
	rts = rt = rc;
	rts.DeflateRect(1, 1, 1, 1);
	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, 1, DEFAULT_WHITE);
	brush.CreateSolidBrush(DEFAULT_BK_COL_VS2012);
	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rt);
	pDC->MoveTo(rts.left, rts.top);
	pDC->LineTo(rts.right, rts.bottom);
	pDC->MoveTo(rts.right, rts.top);
	pDC->LineTo(rts.left, rts.bottom);

	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);
}

void CUniXTPTabPaintManagerColorSet::Test()
{

}