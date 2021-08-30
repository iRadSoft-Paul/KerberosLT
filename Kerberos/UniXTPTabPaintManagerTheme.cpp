#include "stdafx.h"
#include "UniXTPTabPaintManagerTheme.h"
#include "definition.h"


CUniXTPTabPaintManagerTheme::CUniXTPTabPaintManagerTheme()
{
}


CUniXTPTabPaintManagerTheme::~CUniXTPTabPaintManagerTheme()
{
}
void CUniXTPTabPaintManagerTheme::RefreshMetrics()
{
	CXTPTabPaintManagerTheme::RefreshMetrics();
}

void CUniXTPTabPaintManagerTheme::DrawSingleButton(CDC *pDC, CXTPTabManagerItem *pItem)
{
	CRect rcItem(pItem->GetRect());

	CXTPTabPaintManagerColorSet *pColorSet = GetColorSet();

	pColorSet->FillPropertyButton(pDC, rcItem, pItem);
	m_pPaintManager->DrawSingleButtonIconAndText(pDC, pItem, pItem->GetRect(), TRUE);
}

void CUniXTPTabPaintManagerTheme::DrawWorkspacePart(CDC* pDC, LPRECT lpRect, XTPTabWorkspacePart workspacePart)
{
	CRect rc(lpRect);

	switch (workspacePart)
	{
	case xtpTabWorkspacePartBorder:
	{
		// fill non client border.
		pDC->Draw3dRect(rc.left, rc.top, rc.Width(), rc.Height(), GetColorSet()->m_clrTabClientBack, GetColorSet()->m_clrTabClientBack);
		rc.DeflateRect(XTP_DPI_X(1), XTP_DPI_Y(1));
		pDC->Draw3dRect(rc.left, rc.top, rc.Width(), rc.Height(), GetColorSet()->m_clrTabClientBack, GetColorSet()->m_clrTabClientBack);
		rc.InflateRect(XTP_DPI_X(1), XTP_DPI_Y(1));

		// draw single line border on the bottom.
		CXTPPenDC pen(*pDC, PS_SOLID, 1, GetColorSet()->m_clrTabClientBorder);
		pDC->MoveTo(rc.left, rc.bottom - XTP_DPI_Y(1));
		pDC->LineTo(rc.right, rc.bottom - XTP_DPI_Y(1));
	}
	break;

	case xtpTabWorkspacePartWidth:
		lpRect->top -= XTP_DPI_Y(1);
		break;

	case xtpTabWorkspacePartVSplitter:
		pDC->FillSolidRect(rc, GetColorSet()->m_clrHeaderFace.clrLight);
		pDC->FillSolidRect(rc.right - XTP_DPI_X(1), rc.top, XTP_DPI_X(1), rc.bottom - rc.top, GetColorSet()->m_clrFrameBorder);
		break;

	case xtpTabWorkspacePartHSplitter:
		pDC->FillSolidRect(rc, GetColorSet()->m_clrHeaderFace.clrLight);
		pDC->FillSolidRect(rc.left, rc.bottom - XTP_DPI_Y(1), rc.right - rc.left, XTP_DPI_Y(1), GetColorSet()->m_clrFrameBorder);
		break;

	case xtpTabWorkspacePartBack:
		pDC->FillSolidRect(rc, GetColorSet()->m_clrTabClientBack);
		break;
	}
}
//void CXTPTabThemeFlat::DrawSingleButton(CDC* pDC, CXTPTabManagerItem* pItem)
//{
//	CRect rcItem(pItem->GetRect());
//
//	InflateRectEx(rcItem, CRect(0, 0, 1, 0), pItem->GetTabManager()->GetPosition());
//
//	GetColorSet()->FillPropertyButton(pDC, rcItem, pItem);
//
//	if (pItem->IsSelected())
//		InflateRectEx(rcItem, CRect(0, 0, 0, 1), pItem->GetTabManager()->GetPosition());
//
//	pDC->Draw3dRect(rcItem, GetColorSet()->m_clrFrameBorder, GetColorSet()->m_clrFrameBorder);
//
//
//	m_pPaintManager->DrawSingleButtonIconAndText(pDC, pItem, pItem->GetRect(), TRUE);
//}


CRect CUniXTPTabPaintManagerTheme::FillTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl)
{

	CRect rcHeader = GetHeaderRect(rcControl, pTabManager);
	GetColorSet()->FillHeader(pDC, rcHeader, pTabManager);

	CRect rcClient = GetClientRect(rcControl, pTabManager);

	if (m_pPaintManager->m_clientFrame == xtpTabFrameBorder)
	{
		GetColorSet()->FillClient(pDC, rcClient, pTabManager);

//		CPen		pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL, brushTitle;
//		pen.CreatePen(PS_SOLID, 1, DEFAULT_BK_COL);
		brush.CreateSolidBrush(DEFAULT_BK_COL);
//		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);
		pDC->Rectangle(rcClient);
		pDC->SelectObject(poldbrush);
//		pDC->SelectObject(poldpen);

		pDC->Draw3dRect(rcClient, GetColorSet()->m_clrFrameBorder, GetColorSet()->m_clrFrameBorder);
	}
	if (m_pPaintManager->m_clientFrame == xtpTabFrameSingleLine)
	{
		GetColorSet()->FillClient(pDC, rcClient, pTabManager);
		DrawSingleLineBorder(pDC, rcClient, pTabManager->GetPosition(), GetColorSet()->m_clrFrameBorder, GetColorSet()->m_clrFrameBorder);
	}


	return rcHeader;
}
