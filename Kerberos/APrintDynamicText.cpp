// APrintDynamicText.cpp : implementation file
//

#include "stdafx.h"

#include "APrintDynamicText.h"
#include "StudyData.h"
#include "Definition.h"
// CAPrintDynamicText

CAPrintDynamicText::CAPrintDynamicText()
{
	m_nObjectType = TOOL_DYNAMIC_TEXT;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);
	m_ptOldStart.SetPoint(0, 0);
	m_ptOldEnd.SetPoint(0, 0);
	m_nRectRadius = 5;
	m_bSelectStartPT = FALSE;
	m_bSelectEndPT = FALSE;
	m_nPenWidth = 1;
	m_crPen = RGB(0, 70, 255);
	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);

//	m_Text.ApplyFont();
	m_bShutterMode = FALSE;
	m_bROIMode = FALSE;

	m_bShowText = FALSE;
	m_colorFont = RGB(0, 0, 0);
	m_strFont = L"Arial";
	m_nFontSize = 10;
	m_nAlign = 0;
	m_nStudyDataType = 0;
	m_fFontCompensation = 5;
}

CAPrintDynamicText::~CAPrintDynamicText()
{
}


// CAPrintDynamicText member functions

void CAPrintDynamicText::SetAttribute(CObAttribute attribute)
{
	m_crPen = attribute.m_colorRect;
	m_nPenWidth = attribute.m_nRectWidth;
	m_strDynamicText = attribute.m_strDynamicText;

	m_strFont = attribute.m_strFont;
	m_nFontSize = attribute.m_nFontSize;
	m_colorFont = attribute.m_colorFont;
	m_nAlign = attribute.m_nAlign;
	m_nStudyDataType = attribute.m_nStudyDateType;
}

void CAPrintDynamicText::Draw(CPaintDC* pDC, CRect rtClient)
{
	CRect rtRoi;
	CPen pen, *oldpen = NULL;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;
	CFont font, *poldfont;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	if (m_bSelect == FALSE)
	{
		pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	}
	else
	{
		pen.CreatePen(PS_DOT, 1, RGB(255, 50, 0));
	}
	oldpen = pDC->SelectObject(&pen);
	
	float fFontSize = (float)m_nFontSize * m_fDisplayRate * m_fFontCompensation;
	fFontSize = roundf(fFontSize);

	font.CreateFont(fFontSize, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFont);
	poldfont = pDC->SelectObject(&font);
	if (m_ptStart == m_ptEnd) return;

	if (m_bMouseMove == FALSE)
	{
		rtRoi.left = m_ptStart.x;
		rtRoi.top = m_ptStart.y;
		rtRoi.right = m_ptEnd.x;
		rtRoi.bottom = m_ptEnd.y;


		brush.CreateStockObject(NULL_BRUSH);
		poldbrush = pDC->SelectObject(&brush);
		
		if (m_nPenWidth > 0 && m_bSelect == FALSE)
			pDC->Rectangle(&rtRoi);
		else if (m_bSelect == TRUE)
			pDC->Rectangle(&rtRoi);

		if (m_bShowText)
		{
			rtRoi.DeflateRect(2, 2);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(m_colorFont);
			if (m_nStudyDataType != ST_READING && m_nStudyDataType != ST_CONCLUSION)
			{
				switch (m_nAlign)
				{
				case 0:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
					//pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER);
					break;
				case 1:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
					//pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER);
					break;
				case 2:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
					break;
				}
			}
			else
			{
				switch (m_nAlign)
				{
				case 0:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				case 1:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				case 2:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_RIGHT | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				}
			}
			
			
			//pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_WORDBREAK);
		}

		pDC->SelectObject(poldbrush);
		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	}
	else
	{
		DrawRectMove((CClientDC*)pDC);
	}
	pDC->SelectObject(oldpen);
	pDC->SelectObject(&poldfont);
	font.DeleteObject();
}

void CAPrintDynamicText::DrawPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient)
{
	CRect rtRoi;
	CPen pen, *oldpen = NULL;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;
	CFont font, *poldfont;

	//m_ptStart = ApplyCoordinateMsg(pt1);
	//m_ptEnd = ApplyCoordinateMsg(pt2);

	pt1.y *= -1;
	pt2.y *= -1;

	pt1.x += szDiff.cx;
	pt1.y -= szDiff.cy;
	pt2.x += szDiff.cx;
	pt2.y -= szDiff.cy;

	m_ptStart = pt1;
	m_ptEnd = pt2;

	if (m_bSelect == FALSE)
	{
		pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	}
	else
	{
		pen.CreatePen(PS_DOT, 1, RGB(255, 50, 0));
	}
	oldpen = pDC->SelectObject(&pen);

//	float fFontSize = (float)m_nFontSize * m_fDisplayRate * m_fFontCompensation;
	float fFontSize = (float)m_nFontSize * m_fFontCompensation;
	fFontSize = roundf(fFontSize);

	font.CreateFont(fFontSize, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFont);
	poldfont = pDC->SelectObject(&font);
	if (m_ptStart == m_ptEnd) return;

	if (m_bMouseMove == FALSE)
	{
		rtRoi.left = m_ptStart.x;
		rtRoi.top = m_ptStart.y;
		rtRoi.right = m_ptEnd.x;
		rtRoi.bottom = m_ptEnd.y;


		brush.CreateStockObject(NULL_BRUSH);
		poldbrush = pDC->SelectObject(&brush);

		if (m_nPenWidth > 0 && m_bSelect == FALSE)
			pDC->Rectangle(&rtRoi);
		else if (m_bSelect == TRUE)
			pDC->Rectangle(&rtRoi);

		if (m_bShowText)
		{
			rtRoi.DeflateRect(2, 2);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(m_colorFont);
			if (m_nStudyDataType != ST_READING && m_nStudyDataType != ST_CONCLUSION)
			{
				switch (m_nAlign)
				{
				case 0:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
					//pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER);
					break;
				case 1:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
					//pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER);
					break;
				case 2:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
					break;
				}
			}
			else
			{
				switch (m_nAlign)
				{
				case 0:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				case 1:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_CENTER | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				case 2:
					pDC->DrawText(m_strDynamicText, rtRoi, DT_RIGHT | DT_VCENTER | DT_WORDBREAK | DT_EXTERNALLEADING);
					break;
				}
			}


			//pDC->DrawText(m_strDynamicText, rtRoi, DT_LEFT | DT_VCENTER | DT_WORDBREAK);
		}

		pDC->SelectObject(poldbrush);
		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	}
	else
	{
		DrawRectMove((CClientDC*)pDC);
	}
	pDC->SelectObject(oldpen);
	pDC->SelectObject(&poldfont);
	font.DeleteObject();
}

void CAPrintDynamicText::DrawObject(CClientDC* pDC)
{

}

void CAPrintDynamicText::DrawRectMove(CClientDC* pDC)
{
	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	CBrush brush, *poldbrush;
	brush.CreateStockObject(NULL_BRUSH);
	poldbrush = pDC->SelectObject(&brush);

	rtRoi.left = m_ptStart.x;
	rtRoi.top = m_ptStart.y;
	rtRoi.right = m_ptEnd.x;
	rtRoi.bottom = m_ptEnd.y;

	CPen dashPen(PS_DOT, 1, RGB(255, 50, 0)), *oldPen = NULL;
	oldPen = pDC->SelectObject(&dashPen);
	pDC->SetROP2(R2_COPYPEN);

	pDC->Rectangle(&rtRoi);

	//DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);

	pDC->SetROP2(R2_COPYPEN);
	pDC->SelectObject(oldPen);
	pDC->SelectObject(poldbrush);
}

void CAPrintDynamicText::DrawGuide(CClientDC* pDC)
{
	CRect rtGuide(0, 0, 0, 0);

	if (m_ptStart.x == m_ptEnd.x)
	{
		if (m_ptStart.y > m_ptEnd.y)
		{
			rtGuide.left = m_ptStart.x - 20;
			rtGuide.top = m_ptStart.y;
			rtGuide.right = m_ptStart.x + 20;
			rtGuide.bottom = m_ptEnd.y;
		}
		else
		{
			rtGuide.left = m_ptStart.x - 20;
			rtGuide.top = m_ptEnd.y;
			rtGuide.right = m_ptStart.x + 20;
			rtGuide.bottom = m_ptStart.y;
		}
	}
	else if (m_ptStart.y == m_ptEnd.y)
	{
		if (m_ptStart.x > m_ptEnd.x)
		{
			rtGuide.left = m_ptEnd.x;
			rtGuide.top = m_ptStart.y + 20;
			rtGuide.right = m_ptStart.x;
			rtGuide.bottom = m_ptEnd.y - 20;
		}
		else
		{
			rtGuide.left = m_ptStart.x;
			rtGuide.top = m_ptStart.y + 20;
			rtGuide.right = m_ptEnd.x;
			rtGuide.bottom = m_ptEnd.y - 20;
		}
	}
	else if (m_ptStart.y > m_ptEnd.y)
	{
		if (m_ptStart.x > m_ptEnd.x)
		{
			rtGuide.left = m_ptEnd.x;
			rtGuide.top = m_ptStart.y;
			rtGuide.right = m_ptStart.x;
			rtGuide.bottom = m_ptEnd.y;
		}
		else
		{
			rtGuide.left = m_ptStart.x;
			rtGuide.top = m_ptStart.y;
			rtGuide.right = m_ptEnd.x;
			rtGuide.bottom = m_ptEnd.y;
		}
	}
	else if (m_ptStart.y < m_ptEnd.y)
	{
		if (m_ptStart.x > m_ptEnd.x)
		{
			rtGuide.left = m_ptEnd.x;
			rtGuide.top = m_ptEnd.y;
			rtGuide.right = m_ptStart.x;
			rtGuide.bottom = m_ptStart.y;
		}
		else
		{
			rtGuide.left = m_ptStart.x;
			rtGuide.top = m_ptEnd.y;
			rtGuide.right = m_ptEnd.x;
			rtGuide.bottom = m_ptStart.y;
		}
	}
	m_rtGuide = rtGuide;
	if (m_bDrawGuide == TRUE)
	{
		CBrush brush, *pOldBrush = NULL;
		brush.CreateStockObject(NULL_BRUSH);
		pOldBrush = pDC->SelectObject(&brush);
		CPen pen, *pOldPen = NULL;
		pen.CreatePen(PS_SOLID, m_nGuideThickness, m_crGuide);
		pOldPen = pDC->SelectObject(&pen);
		pDC->Rectangle(&m_rtGuide);
		pDC->SelectObject(pOldPen);
		pDC->SelectObject(pOldBrush);
		//TRACE(_T("(DRAW GUIDE) %04d,%04d,%04d,%04d, width:%04d, height: %04d \n"), m_rtGuide.left, m_rtGuide.top, m_rtGuide.right, m_rtGuide.bottom, m_rtGuide.Width(), m_rtGuide.Height());
	}
}

void CAPrintDynamicText::DrawGuideGrip(CClientDC* pDC)
{

}



CRect CAPrintDynamicText::CalInvalidateRegion()
{
	CRect rtInvalidate;
	int nLeft = 0, nTop = 0, nRight = 0, nBottom = 0;

	if (m_ptStart.x < m_ptEnd.x)
	{
		nLeft = m_ptStart.x;
		nRight = m_ptEnd.x;
	}
	else
	{
		nLeft = m_ptEnd.x;
		nRight = m_ptStart.x;
	}

	if (m_ptStart.y < m_ptEnd.y)
	{
		nTop = m_ptStart.y;
		nBottom = m_ptEnd.y;
	}
	else
	{
		nTop = m_ptEnd.y;
		nBottom = m_ptStart.y;
	}
	rtInvalidate.SetRect(nLeft, nTop, nRight, nBottom);
	rtInvalidate.InflateRect(20, 20);
	return rtInvalidate;
}

void CAPrintDynamicText::KeepOldPoint()
{
	m_ptOldStart = m_ptStart;
	m_ptOldEnd = m_ptEnd;
	m_rtOldGripStart = m_rtGripStart;
	m_rtOldGripEnd = m_rtGripEnd;
	//	TRACE(_T("KEEP OLD S: %03d %03d, E: %03d %03d\n"), m_ptOldStart.x, m_ptOldStart.y, m_ptOldEnd.x, m_ptOldEnd.y);
	//	TRACE(_T("KEEP NEW S: %03d %03d, E: %03d %03d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CAPrintDynamicText::DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius)
{
	if (m_bDrawGripRect == TRUE)
	{
		CPen pen, *oldpen = NULL;
		CBrush brush, *oldbrush = NULL;
		brush.CreateSolidBrush(RGB(255, 255, 255));
		pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		int radius = nRadius;
		m_rtGripStart.SetRect(ptStart.x - radius, ptStart.y - radius, ptStart.x + radius, ptStart.y + radius);
		m_rtGripEnd.SetRect(ptEnd.x - radius, ptEnd.y - radius, ptEnd.x + radius, ptEnd.y + radius);
		if (m_bSelect != 0)
		{
			oldpen = pDC->SelectObject(&pen);
			oldbrush = pDC->SelectObject(&brush);
			pDC->Rectangle(m_rtGripStart);
			pDC->Rectangle(m_rtGripEnd);
			pDC->SelectObject(oldpen);
			pDC->SelectObject(oldbrush);
		}
	}
}

BOOL CAPrintDynamicText::PtInSelectPoint(CPoint ptMouse)
{
	m_bSelectStartPT = FALSE;
	m_bSelectEndPT = FALSE;

	if (PtInRect(&m_rtGripStart, ptMouse) == TRUE)
	{
		m_nSelectionType = SELECT_POINT;
		m_bSelectStartPT = TRUE;
		return TRUE;
	}
	else if (PtInRect(&m_rtGripEnd, ptMouse) == TRUE)
	{
		m_nSelectionType = SELECT_POINT;
		m_bSelectEndPT = TRUE;
		return TRUE;
	}

	return FALSE;
}

BOOL CAPrintDynamicText::PtInSelectObject(CPoint ptMouse)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	if (m_bDrawGripRect == TRUE)
	{
		CPoint ptStart, ptEnd;
		ptStart = m_ptStart;
		ptEnd = m_ptEnd;

		int nDist = 100;
		CRect rect((ptStart.x < ptEnd.x ? ptStart.x : ptEnd.x) - 7, (ptStart.y < ptEnd.y ? ptStart.y : ptEnd.y) - 7,
			(ptStart.x >= ptEnd.x ? ptStart.x : ptEnd.x) + 7, (ptStart.y >= ptEnd.y ? ptStart.y : ptEnd.y) + 7);

		CRect rtSub = rect;
		rtSub.DeflateRect(14, 14);

		CRgn rgnFull, rgnSubtract;
		rgnFull.CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
		//rgnSubtract.CreateRectRgn(rtSub.left, rtSub.top, rtSub.right, rtSub.bottom);
		//rgnFull.CombineRgn(&rgnFull, &rgnSubtract, RGN_XOR);

		if (!(rgnFull.PtInRegion(ptMouse)))
		{
			rgnFull.DeleteObject();
			rgnSubtract.DeleteObject();
			return FALSE;
		}
		else
		{
			rgnFull.DeleteObject();
			rgnSubtract.DeleteObject();
			return TRUE;
		}

	}

	return FALSE;
}

BOOL CAPrintDynamicText::CheckSelection(UINT nFlags, CPoint point)
{
	BOOL bSelectPT = FALSE, bSelectOB = FALSE;
	if (m_bDrawGripRect == TRUE)
	{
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
			return TRUE;
	}
}

void CAPrintDynamicText::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CAPrintDynamicText::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
//	m_Text.SetPtBase(ptEnd);
};

void CAPrintDynamicText::SetPointOldStart(CPoint ptStart)
{
	m_ptOldStart = ptStart;
};

void CAPrintDynamicText::SetPointOldEnd(CPoint ptEnd)
{
	m_ptOldEnd = ptEnd;
};

CPoint CAPrintDynamicText::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
{
	CPoint ptReturn(0, 0);
	float fReturnX = 0.0, fReturnY = 0.0;

	fReturnX = point.x;
	fReturnY = point.y;
	// zoom : fit screen to image
	fReturnX *= m_fDisplayRate;
	fReturnY *= m_fDisplayRate;

	// zoom : current to fit to screen
	fReturnX *= m_fZoomRate;
	fReturnY *= m_fZoomRate;
	// back to rtDisplay
	fReturnX += m_nZDiffX;
	fReturnY += m_nZDiffY;
	// point zoom
	fReturnX -= (m_nZoomDiffX);
	fReturnY -= (m_nZoomDiffY);

	fReturnX -= m_nFitOffsetX;
	fReturnY -= m_nFitOffsetY;

	fReturnX += (m_fPanMoveX * m_fZoomRate);
	fReturnY += (m_fPanMoveY * m_fZoomRate);

	ptReturn.x = fReturnX;
	ptReturn.y = fReturnY;

	if (m_bFlip)
	{
		//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
		//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
		//	else
		ptReturn = Flip(ptReturn, m_ptImageCenter);
	}
	if (m_bReverse)
	{
		//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
		//		ptReturn = Flip(ptReturn, m_ptImageCenter);
		//	else
		ptReturn = Reverse(ptReturn, m_ptImageCenter);
	}
	if (m_nRotateAngle>0)
	{
		ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)m_nRotateAngle);
	}
	//	TRACE(_T("Ap: Point: %04d, %04d | Return: %04d, %04d | fDisp: %04f | fZoom: %04f | ZoomDiff: %04d, %04d | Bak ori: %04d, %04d\n")
	//		, point.x, point.y, ptReturn.x, ptReturn.y, m_fDisplayRate, m_fZoomRate
	//		, m_nZoomDiffX, m_nZoomDiffY, m_nZDiffX, m_nZDiffY);

	return ptReturn;
}

CPoint CAPrintDynamicText::RewindCoordinate(CPoint point, BOOL bCurrent)
{
	CPoint ptReturn(0, 0);
	float fReturnX = 0.0, fReturnY = 0.0;
	ptReturn = point;

	if (bCurrent == TRUE)
	{
		// rotate
		if (m_nRotateAngle > 0)
		{
			ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)m_nRotateAngle * (-1));
		}
		if (m_bReverse)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Flip(ptReturn, m_ptImageCenter);
			//	else
			ptReturn = Reverse(ptReturn, m_ptImageCenter);
		}
		if (m_bFlip)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
			//	else
			ptReturn = Flip(ptReturn, m_ptImageCenter);
		}
		fReturnX = ptReturn.x;
		fReturnY = ptReturn.y;

		fReturnX -= (m_fPanMoveX * m_fZoomRate);
		fReturnY -= (m_fPanMoveY * m_fZoomRate);

		fReturnX += m_nFitOffsetX;
		fReturnY += m_nFitOffsetY;

		fReturnX += m_nZoomDiffX;
		fReturnY += m_nZoomDiffY;

		fReturnX -= m_nZDiffX;
		fReturnY -= m_nZDiffY;

		// zoom : current to fit to screen
		fReturnX /= m_fZoomRate;
		fReturnY /= m_fZoomRate;

		// zoom : fit screen to image
		fReturnX /= m_fDisplayRate;
		fReturnY /= m_fDisplayRate;

		ptReturn.x = fReturnX;
		ptReturn.y = fReturnY;
		//		TRACE(_T("Re: Point: %04d, %04d | Return: %04d, %04d | fDisp: %04f | fZoom: %04f | ZoomDiff: %04d, %04d | Bak ori: %04d, %04d\n")
		//			, point.x, point.y, ptReturn.x, ptReturn.y, m_fDisplayRate, m_fZoomRate
		//			, m_nZoomDiffX, m_nZoomDiffY, m_nZDiffX, m_nZDiffY);

	}
	else
	{
		// rotate
		if (m_CoordMsgOld.m_nRotateAngle > 0)
		{
			ptReturn = RotatePoint(ptReturn, m_CoordMsgOld.m_ptImageCenter, (float)m_CoordMsgOld.m_nRotateAngle * (-1));
		}
		if (m_CoordMsgOld.m_bReverse)
		{
			//	if (m_CoordMsgOld.m_nRotateAngle == 90 || m_CoordMsgOld.m_nRotateAngle == 270)
			//		ptReturn = Flip(ptReturn, m_CoordMsgOld.m_ptImageCenter);
			//	else
			ptReturn = Reverse(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		}
		if (m_CoordMsgOld.m_bFlip)
		{
			//	if (m_CoordMsgOld.m_nRotateAngle == 90 || m_CoordMsgOld.m_nRotateAngle == 270)
			//		ptReturn = Reverse(ptReturn, m_CoordMsgOld.m_ptImageCenter);
			//	else
			ptReturn = Flip(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		}

		fReturnX = ptReturn.x;
		fReturnY = ptReturn.y;

		fReturnX -= (m_CoordMsgOld.m_fPanMoveX * m_CoordMsgOld.m_fZoomRate);
		fReturnY -= (m_CoordMsgOld.m_fPanMoveY * m_CoordMsgOld.m_fZoomRate);

		fReturnX += m_CoordMsgOld.m_nZoomDiffX;
		fReturnY += m_CoordMsgOld.m_nZoomDiffY;

		fReturnX -= m_CoordMsgOld.m_nZDiffX;
		fReturnY -= m_CoordMsgOld.m_nZDiffY;

		// zoom : current to fit to screen
		fReturnX /= m_CoordMsgOld.m_fZoomRate;
		fReturnY /= m_CoordMsgOld.m_fZoomRate;

		// zoom : fit screen to image
		fReturnX /= m_CoordMsgOld.m_fDisplayRate;
		fReturnY /= m_CoordMsgOld.m_fDisplayRate;

		ptReturn.x = fReturnX;
		ptReturn.y = fReturnY;
		//TRACE(_T("Re: Point: %04d, %04d | Return: %04d, %04d | fDisp: %04f | fZoom: %04f | ZoomDiff: %04d, %04d | Bak ori: %04d, %04d\n")
		//	, point.x, point.y, ptReturn.x, ptReturn.y, m_CoordMsgOld.m_fDisplayRate, m_CoordMsgOld.m_fZoomRate
		//	, m_CoordMsgOld.m_nZoomDiffX, m_CoordMsgOld.m_nZoomDiffY, m_CoordMsgOld.m_nZDiffX, m_CoordMsgOld.m_nZDiffY);
	}
	return ptReturn;
}

void CAPrintDynamicText::SetCoordinateJob()
{
	CPoint pt1 = m_ptStart, pt2 = m_ptEnd;

	// For layout change.
	if (m_rtOldDisplay.Width() != 0 && m_rtOldDisplay.Height() != 0)
	{
		if (m_rtClient != m_rtOldClient)	//if (m_rtDisplay != m_rtOldDisplay)
		{
			CPoint pt1, pt2;

			pt1.x = m_rtDisplay.left;
			pt1.y = m_rtDisplay.top;
			pt2.x = m_rtOldDisplay.left;
			pt2.y = m_rtOldDisplay.top;

			// the display rate between new and old is different so need to rewind with different variables
			pt1 = RewindCoordinate(pt1, TRUE);	// new
			pt2 = RewindCoordinate(pt2, FALSE); // old

			int nRDiffX = pt1.x - pt2.x;
			int nRDiffY = pt1.y - pt2.y;

			m_ptRealStart.x += nRDiffX;
			m_ptRealStart.y += nRDiffY;
			m_ptRealEnd.x += nRDiffX;
			m_ptRealEnd.y += nRDiffY;
		}
	}
	//TRACE(_T("Set Coordinate Job: %04d, %04d | %04d, %04d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}
