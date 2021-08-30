// AText.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AText.h"


// CAText

CAText::CAText()
{
	m_ptBase.SetPoint(10, 10);
	m_ptDistance.SetPoint(2, 2);
	m_nPos = 2;

	m_bSelect = FALSE;
	m_nFontSize = 150;
	m_crFont = RGB(0, 100, 200);
	m_strFontName = _T("arial");
	m_bMultiLine = FALSE;
	m_nTextHeight = 0;
	m_nTextWidth = 0;
	m_nObjectType = 1;
	m_nLineNo = 1;
	m_nFontHeightMin = 10;
	m_nFontHeightMax = 35;
	m_fFontHeight = 25;
}

CAText::~CAText()
{
	m_arrText.RemoveAll();
}


void CAText::Draw(CPaintDC* pDC, CRect rtClient)
{
	if (!m_bMultiLine)
	{
		CFont* pOldFont = NULL;
		pOldFont = pDC->SelectObject(&m_Font);
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(m_crFont);
		pDC->SetTextAlign(TA_LEFT | TA_BASELINE);

		TEXTMETRIC tm;
		pDC->GetTextMetrics(&tm);
		m_nTextHeight = tm.tmHeight + tm.tmExternalLeading;
		m_nTextWidth = (tm.tmAveCharWidth * m_strText.GetLength()) + 30;


		if (m_nPos == POS_RIGHT)
		{
			pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
			pDC->TextOutW(m_ptBase.x + m_ptDistance.x + 2, m_ptBase.y + m_ptDistance.y, m_strText);
		}
		else if (m_nPos == POS_LEFT)
		{
			pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
			pDC->TextOutW(m_ptBase.x - m_ptDistance.x - m_nTextWidth, m_ptBase.y + m_ptDistance.y, m_strText);
		}
		m_bDrawGuide = FALSE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_rtGuide, 3);
		pDC->SelectObject(pOldFont);
	}
	else
	{
		CFont* pOldFont = NULL;
		pOldFont = pDC->SelectObject(&m_Font);
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(m_crFont);

		TEXTMETRIC tm;
		pDC->GetTextMetrics(&tm);
		m_nTextHeight = (tm.tmHeight + tm.tmExternalLeading);
		m_nTextWidth = (tm.tmAveCharWidth * 18 /* Assume 1 line has 25 character max.*/) + 20;
		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);

		if (m_nPos == POS_RIGHT)
		{
			int nHeight = m_rtGuide.top;
			for (int i = 0; i < m_arrText.GetCount(); i++)
			{
				pDC->SetTextAlign(TA_LEFT | TA_TOP);
				pDC->TextOutW(m_rtGuide.left, nHeight + (m_nTextHeight * i), m_arrText.GetAt(i));
			}
			//pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
			//pDC->DrawText(m_strText, &m_rtGuide, DT_LEFT | DT_BOTTOM);
			//pDC->DrawText(m_strText, &m_rtGuide, DT_LEFT);
		}
		else if (m_nPos == POS_LEFT)
		{
			int nHeight = m_rtGuide.top;
			for (int i = 0; i < m_arrText.GetCount(); i++)
			{
				pDC->SetTextAlign(TA_RIGHT | TA_TOP);
				pDC->TextOutW(m_rtGuide.right, nHeight + (m_nTextHeight * i), m_arrText.GetAt(i));
			}
			//pDC->DrawText(m_strText, &m_rtGuide, DT_LEFT | DT_VCENTER);
			//pDC->SetTextAlign(TA_RIGHT | TA_BASELINE);
			//pDC->DrawText(m_strText, &m_rtGuide, DT_LEFT | DT_VCENTER);
		}
		//m_bDrawGuide = TRUE;

		DrawGripRect((CClientDC*)pDC, m_rtGuide, 3);
		pDC->SelectObject(pOldFont);
	}
}
void CAText::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{

}
void CAText::DrawObject(CClientDC* pDC)
{

}

void CAText::DrawGuide(CClientDC* pDC)
{
	int nLength = m_strFontName.GetLength();

	switch (m_nPos)
	{
	case POS_LEFT:
		m_rtGuide.SetRect(m_ptBase.x - m_nTextWidth - m_ptDistance.x, m_ptBase.y - (m_nTextHeight*m_nLineNo / 2), m_ptBase.x - m_ptDistance.x, m_ptBase.y + (m_nTextHeight*m_nLineNo / 2) + 5);
		break;
	case POS_TOP:
		break;
	case POS_RIGHT:
		m_rtGuide.SetRect(m_ptBase.x + m_ptDistance.x, m_ptBase.y - (m_nTextHeight*m_nLineNo / 2), m_ptBase.x + m_nTextWidth + m_ptDistance.x, m_ptBase.y + (m_nTextHeight*m_nLineNo / 2) + 5);
		break;
	case POS_BOTTOM:
		break;
	default:
		break;
	}

	if (m_bDrawGuide == TRUE)
	{
		CBrush brush, *pOldBrush = NULL;
		brush.CreateStockObject(NULL_BRUSH);
		pOldBrush = pDC->SelectObject(&brush);
		CPen pen, *pOldPen = NULL;
		pen.CreatePen(PS_DOT, m_nGuideThickness, m_crGuide);
		pOldPen = pDC->SelectObject(&pen);
		pDC->Rectangle(&m_rtGuide);
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBrush);
		//TRACE(_T("(DRAW GUIDE) %04d,%04d,%04d,%04d, width:%04d, height: %04d \n"), m_rtGuide.left, m_rtGuide.top, m_rtGuide.right, m_rtGuide.bottom, m_rtGuide.Width(), m_rtGuide.Height());
	}
}

void CAText::DrawGuideGrip(CClientDC* pDC)
{

}

void CAText::DrawGripRect(CClientDC* pDC, CRect rtGuide, int nRadius)
{

	int radius = nRadius;

	m_rtGuideGrip[0].SetRect(rtGuide.left - radius, rtGuide.top - radius, rtGuide.left + radius, rtGuide.top + radius);
	m_rtGuideGrip[1].SetRect(rtGuide.right - radius, rtGuide.top - radius, rtGuide.right + radius, rtGuide.top + radius);
	m_rtGuideGrip[2].SetRect(rtGuide.left - radius, rtGuide.bottom - radius, rtGuide.left + radius, rtGuide.bottom + radius);
	m_rtGuideGrip[3].SetRect(rtGuide.right - radius, rtGuide.bottom - radius, rtGuide.right + radius, rtGuide.bottom + radius);

	if (m_bSelect != 0)
	{
		pDC->Rectangle(m_rtGuideGrip[0]);
		pDC->Rectangle(m_rtGuideGrip[1]);
		pDC->Rectangle(m_rtGuideGrip[2]);
		pDC->Rectangle(m_rtGuideGrip[3]);
	}
}

BOOL CAText::CheckSelection(UINT nFlags, CPoint point)
{
	BOOL bSelectPT = FALSE, bSelectOB = FALSE;

	if (PtInSelectPoint(point) == TRUE)
	{
		m_bSelect = !m_bSelect;
		if (m_bSelect)
		{
			bSelectPT = TRUE;
			m_nSelectionType = 1;
		}
	}
	else
		bSelectPT = FALSE;

	if (PtInSelectObject(point) == TRUE)
	{
		if (!bSelectPT)
		{
			m_bSelect = !m_bSelect;
			if (m_bSelect)
			{
				bSelectOB = TRUE;
				m_nSelectionType = 2;
			}
		}
	}
	else
		bSelectOB = FALSE;

	if (bSelectPT == FALSE && bSelectOB == FALSE)
		return FALSE;
	else
		return m_nObjectType;
}

BOOL CAText::PtInSelectPoint(CPoint ptMouse)
{
	return TRUE;
}

BOOL CAText::PtInSelectObject(CPoint ptMouse)
{
	return TRUE;
}

CPoint CAText::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
{
	// ori(real image) to screen
	CPoint ptReturn(0, 0);
	return ptReturn;
}

CPoint CAText::RewindCoordinate(CPoint point, BOOL bCurrent)		// screen to ori(real image)
{
	CPoint ptReturn(0, 0);
	return ptReturn;
}

void CAText::SetFont(CString strFontName, COLORREF crFont, int nFontSize)
{
	m_strFontName = strFontName;
	m_crFont = crFont;
	m_nFontSize = nFontSize;
}

void CAText::ApplyFont()
{
	m_Font.CreatePointFont(m_nFontSize, m_strFontName);
}

void CAText::SetText(CString strText)
{
	m_strText = strText;
}


void CAText::SetTextPos(CPoint ptPos)
{
	m_ptBase = ptPos;
}

void CAText::SetMultiLine(int nLineNo, BOOL bSet)
{
	m_nLineNo = nLineNo;
	m_bMultiLine = bSet;
}

void CAText::SetFreeFont(CString strFontName, int nFontHeight, COLORREF crFont, int nFontWidth)
{
	m_fFontHeight = nFontHeight;
	if (m_fFontHeight < m_nFontHeightMin) m_fFontHeight = m_nFontHeightMin;
	if (m_fFontHeight > m_nFontHeightMax) m_fFontHeight = m_nFontHeightMax;
	m_Font.DeleteObject();
	m_Font.CreateFont(m_fFontHeight, nFontWidth, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
	m_crFont = crFont;
}

void CAText::SetMinMaxFontSize(int nMin, int nMax)
{
	if ((nMin > 5 && nMax > 5) && (nMin < 100 && nMax < 100))
	{
		m_nFontHeightMin = nMin;
		m_nFontHeightMax = nMax;
	}
}

void CAText::SetCoordinateMsg(CCoordinateMsg msg)
{
	m_CoordMsgOld.m_nRotateAngle = m_nRotateAngle;
	m_CoordMsgOld.m_nZoomDiffX = m_nZoomDiffX;
	m_CoordMsgOld.m_nZoomDiffY = m_nZoomDiffY;
	m_CoordMsgOld.m_fZoomRate = m_fZoomRate;
	m_CoordMsgOld.m_fDisplayRate = m_fDisplayRate;
	m_CoordMsgOld.m_bFlip = m_bFlip;
	m_CoordMsgOld.m_bReverse = m_bReverse;
	m_CoordMsgOld.m_fPanMoveX = m_fPanMoveX;
	m_CoordMsgOld.m_fPanMoveY = m_fPanMoveY;
	m_CoordMsgOld.m_ptImageCenter = m_ptImageCenter;
	m_CoordMsgOld.m_rtClient = m_rtClient;
	m_CoordMsgOld.m_rtDisplay = m_rtDisplay;
	m_CoordMsgOld.m_nZDiffX = m_nZDiffX;
	m_CoordMsgOld.m_nZDiffY = m_nZDiffY;
	m_CoordMsgOld.m_fPixelSpacingX = m_fPixelSpacingX;
	m_CoordMsgOld.m_fPixelSpacingY = m_fPixelSpacingY;
	m_CoordMsgOld.m_bFitRotate = m_bFitRotate;
	m_CoordMsgOld.m_nFitOffsetX = m_nFitOffsetX;
	m_CoordMsgOld.m_nFitOffsetY = m_nFitOffsetY;


	m_nRotateAngle = msg.m_nRotateAngle;
	m_nZoomDiffX = msg.m_nZoomDiffX;
	m_nZoomDiffY = msg.m_nZoomDiffY;
	m_fOldZoomRate = m_fZoomRate;
	m_fOldDisplayRate = m_fDisplayRate;
	m_fZoomRate = msg.m_fZoomRate;
	m_fDisplayRate = msg.m_fDisplayRate;
	m_fRealZoomRate = m_fZoomRate * m_fDisplayRate;

	m_bFlip = msg.m_bFlip;
	m_bReverse = msg.m_bReverse;
	m_fPanMoveX = msg.m_fPanMoveX;
	m_fPanMoveY = msg.m_fPanMoveY;
	m_ptImageCenter = msg.m_ptImageCenter;
	m_rtOldClient = m_rtClient;
	m_rtClient = msg.m_rtClient;
	m_rtOldDisplay = m_rtDisplay;
	m_rtDisplay = msg.m_rtDisplay;
	m_nZDiffX = msg.m_nZDiffX;
	m_nZDiffY = msg.m_nZDiffY;
	m_fPixelSpacingX = msg.m_fPixelSpacingX;
	m_fPixelSpacingY = msg.m_fPixelSpacingY;
	m_ptDisplay = msg.m_ptDisplay;
	m_nWindowWidth = msg.m_nWindowWidth;
	m_nWindowLevel = msg.m_nWindowLevel;
	m_pUniImage = (void*)msg.m_pUniImage;
	m_bFitRotate = msg.m_bFitRotate;
	m_nFitOffsetX = msg.m_nFitOffsetX;
	m_nFitOffsetY = msg.m_nFitOffsetY;
	SetCoordinateJob();
}