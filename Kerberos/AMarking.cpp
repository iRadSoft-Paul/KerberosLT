// AMarking.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AMarking.h"
#include "ARectangle.h"
#include "MarkingDlg.h"
#include "UniDataBox.h"

// CAMarking

CAMarking::CAMarking()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_ptBase.SetPoint(10, 10);
	m_ptDistance.SetPoint(5, 5);
	m_nPos = 2;

	m_bSelect = FALSE;
	m_nFontSize = 150;
	m_crFont = RGB(0, 100, 200);
	//m_strFontName = _T("Tahoma"); Arial Rounded MT Bold
	m_strFontName = _T("Calibri"); 

	m_bMultiLine = FALSE;
	m_nTextHeight = 0;
	m_nTextWidth = 0;
	m_nObjectType = 1;
	m_nLineNo = 1;

	m_nMarkSizeX = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
	m_nMarkSizeY = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
	m_ptPoint.SetPoint(0, 0);
	m_bTextSetUp = FALSE;
	m_bGripMove = FALSE;
	m_nInvalidCount = 0;
	m_bAddInDirect = FALSE;
	m_bIgnoreReverseFlip = FALSE;
}

CAMarking::~CAMarking()
{
}


// CAMarking 멤버 함수

void CAMarking::Draw(CPaintDC* pDC, CRect rtClient)
{
	CPoint ptDisp;
	ptDisp.x = m_rtDisplay.left;
	ptDisp.y = m_rtDisplay.top;

	if (m_bAddInDirect == TRUE)
	{
		m_nRotateAngle = 0;
		m_bAddInDirect = FALSE;
	}
		

	m_ptRealDisplay = RewindCoordinate(ptDisp);

	if (m_bLocationCorrect == TRUE) // for saved location.
	{
		m_ptRealStart += m_ptRealDisplay;
		m_ptRealEnd += m_ptRealDisplay;
		m_bLocationCorrect = FALSE;
	}
	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;
	CPen pen, *poldpen;

	pen.CreatePen(PS_NULL, 0, RGB(0, 0, 0));

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);
	CFont* oldfont = pDC->SelectObject(&m_Font);
	m_pOldPen = pDC->SelectObject(&pen);





	//brush.CreateSolidBrush(RGB(0, 0, 0));
	brush.CreateStockObject(NULL_BRUSH);
	poldbrush = pDC->SelectObject(&brush);

	//TEXTMETRIC tm;
	//pDC->GetTextMetrics(&tm);
	//m_nTextHeight = (tm.tmHeight + tm.tmExternalLeading);
	//m_nTextWidth = (tm.tmAveCharWidth * m_strText.GetLength() + 20);
	CSize szText = pDC->GetTextExtent(m_strText);
	m_nTextHeight = szText.cy;
	m_nTextWidth = szText.cx;
	if (m_bTextSetUp == FALSE)
	{
		if (m_nTextHeight > m_nMarkSizeY)
		{
			m_nMarkSizeY = m_nTextHeight;
		}
		if (m_nTextWidth > m_nMarkSizeX)
		{
			m_nMarkSizeX = m_nTextWidth;
		}

		CPoint pt3, pt4;
		pt3.SetPoint(m_ptPoint.x - m_nMarkSizeX / 2, m_ptPoint.y - m_nMarkSizeY / 2);
		pt4.SetPoint(m_ptPoint.x + m_nMarkSizeX / 2, m_ptPoint.y + m_nMarkSizeY / 2);
		SetPointStart(pt3);
		SetPointEnd(pt4);
		m_ptRealStart = RewindCoordinate(pt3);
		m_ptRealEnd = RewindCoordinate(pt4);
	}
	else
	{
		if (m_bGripMove == TRUE)
		{
			//pDC->SelectObject(oldfont);
			CalFontSize((CClientDC*)pDC, oldfont);
			//oldfont = pDC->SelectObject(&m_Font);
			m_bGripMove = FALSE;
			//pDC->SelectObject(oldfont);
			//oldfont = pDC->SelectObject(&m_Font);
		}

	}

	NormalizePointer(&m_ptStart, &m_ptEnd);
	rtRoi.left = m_ptStart.x;
	rtRoi.top = m_ptStart.y;
	rtRoi.right = m_ptEnd.x;
	rtRoi.bottom = m_ptEnd.y;

	pDC->Rectangle(&rtRoi);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crFont);
	int nOldAlign = pDC->SetTextAlign(TA_CENTER);
	pDC->TextOutW(rtRoi.left + rtRoi.Width() / 2, rtRoi.top + ((rtRoi.Height() - m_nTextHeight) / 2), m_strText);
	pDC->SetTextAlign(nOldAlign);

	//TRACE(_T("MARK DRAW: %d %d %d %d, TEXT OUT: %d %d\n"), rtRoi.left, rtRoi.top, rtRoi.right, rtRoi.bottom, rtRoi.left + rtRoi.Width() / 2, rtRoi.top + ((rtRoi.Height() - m_nTextHeight) / 2));
	pDC->SelectObject(poldbrush);
	//m_bDrawGuide = TRUE;
	DrawGuide((CClientDC*)pDC);
	DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);

	pDC->SelectObject(m_pOldPen);
	pDC->SelectObject(oldfont);
}
void CAMarking::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;
	CPen pen, *poldpen;

	pen.CreatePen(PS_NULL, 0, RGB(0, 0, 0));

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	m_ptStart.y *= -1;
	m_ptEnd.y *= -1;

	m_ptStart.x += szDiff.cx;
	m_ptStart.y -= szDiff.cy;
	m_ptEnd.x += szDiff.cx;
	m_ptEnd.y -= szDiff.cy;

	CFont* oldfont = pDC->SelectObject(&m_Font);
	m_pOldPen = pDC->SelectObject(&pen);


	if (m_ptStart == m_ptEnd) return;


	brush.CreateSolidBrush(RGB(0, 0, 0));
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = pDC->SelectObject(&brush);

	//TEXTMETRIC tm;
	//pDC->GetTextMetrics(&tm);
	//m_nTextHeight = (tm.tmHeight + tm.tmExternalLeading);
	//m_nTextWidth = (tm.tmAveCharWidth * m_strText.GetLength() + 20);
	CSize szText = pDC->GetTextExtent(m_strText);
	m_nTextHeight = szText.cy;
	m_nTextWidth = szText.cx;
	if (m_bTextSetUp == FALSE)
	{
		if (m_nTextHeight > m_nMarkSizeY)
		{
			m_nMarkSizeY = m_nTextHeight;
		}
		if (m_nTextWidth > m_nMarkSizeX)
		{
			m_nMarkSizeX = m_nTextWidth;
		}

		CPoint pt3, pt4;
		pt3.SetPoint(m_ptPoint.x - m_nMarkSizeX / 2, m_ptPoint.y - m_nMarkSizeY / 2);
		pt4.SetPoint(m_ptPoint.x + m_nMarkSizeX / 2, m_ptPoint.y + m_nMarkSizeY / 2);
		SetPointStart(pt3);
		SetPointEnd(pt4);
		m_ptRealStart = RewindCoordinate(pt3);
		m_ptRealEnd = RewindCoordinate(pt4);
	}
	else
	{
		if (m_bGripMove == TRUE)
		{
			//pDC->SelectObject(oldfont);
			CalFontSize((CClientDC*)pDC, oldfont);
			//oldfont = pDC->SelectObject(&m_Font);
			m_bGripMove = FALSE;
			//pDC->SelectObject(oldfont);
			//oldfont = pDC->SelectObject(&m_Font);
		}

	}

	NormalizePrintPointer(&m_ptStart, &m_ptEnd);
	rtRoi.left = m_ptStart.x;
	rtRoi.top = m_ptStart.y;
	rtRoi.right = m_ptEnd.x;
	rtRoi.bottom = m_ptEnd.y;

	pDC->Rectangle(&rtRoi);
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crFont);
	int nOldAlign = pDC->SetTextAlign(TA_CENTER);
	int nHeight = rtRoi.Height();
	if (nHeight < 0) nHeight *= -1;
	pDC->TextOutW(rtRoi.left + rtRoi.Width() / 2, rtRoi.top - ((nHeight - m_nTextHeight) / 2), m_strText);
	pDC->SetTextAlign(nOldAlign);
	TRACE(_T("MARK DRAW: %d %d %d %d, TEXT OUT: %d %d\n"), rtRoi.left, rtRoi.top, rtRoi.right, rtRoi.bottom, rtRoi.left + rtRoi.Width() / 2, rtRoi.top + ((rtRoi.Height() - m_nTextHeight) / 2));
	pDC->SelectObject(poldbrush);
	//m_bDrawGuide = TRUE;
	DrawGuide((CClientDC*)pDC);
	DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);

	pDC->SelectObject(m_pOldPen);
	pDC->SelectObject(oldfont);
}
void CAMarking::DrawMove(CClientDC* pDC)
{
	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	CBrush brush, *poldbrush;
	//brush.CreateStockObject(NULL_BRUSH);
	brush.CreateSolidBrush(RGB(0, 0, 0));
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

void CAMarking::DrawObject(CClientDC* pDC)
{

}

void CAMarking::DrawGuide(CClientDC* pDC)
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

void CAMarking::DrawGuideGrip(CClientDC* pDC)
{

}

void CAMarking::DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius)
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

BOOL CAMarking::CheckSelection(UINT nFlags, CPoint point)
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

BOOL CAMarking::PtInSelectPoint(CPoint ptMouse)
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

BOOL CAMarking::PtInSelectObject(CPoint ptMouse)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	if (m_bDrawGripRect == TRUE)
	{
		CPoint ptStart, ptEnd;
		ptStart = m_ptStart;
		ptEnd = m_ptEnd;

		int nDist = 100;
		CRect rect((ptStart.x < ptEnd.x ? ptStart.x : ptEnd.x), (ptStart.y < ptEnd.y ? ptStart.y : ptEnd.y),
			(ptStart.x >= ptEnd.x ? ptStart.x : ptEnd.x), (ptStart.y >= ptEnd.y ? ptStart.y : ptEnd.y));

		CRgn rgnFull;
		rgnFull.CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
		//rgnSubtract.CreateRectRgn(rtSub.left, rtSub.top, rtSub.right, rtSub.bottom);
		//rgnFull.CombineRgn(&rgnFull, &rgnSubtract, RGN_XOR);

		if (!(rgnFull.PtInRegion(ptMouse)))
		{
			rgnFull.DeleteObject();
			return FALSE;
		}
		else
		{
			rgnFull.DeleteObject();
			return TRUE;
		}

	}
	return FALSE;
}

CPoint CAMarking::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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
	int nRotate = 0;
	nRotate = m_nRotateAngle + m_nPermanentRotate;
	if (nRotate < 0)
	{
		if (nRotate == -90)
			nRotate = 270;
		if (nRotate == -180)
			nRotate == 180;
		if (nRotate == -270)
			nRotate = 90;
	}
	//if (m_nRotateAngle>0 || m_nPermanentRotate > 0)
	//{
	//	int nRotate = 0;
	//	nRotate = m_nRotateAngle + m_nPermanentRotate;
	//	nRotate %= 360;
	if(nRotate > 0)
	{
		ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)nRotate);
	}
	//	TRACE(_T("Ap: Point: %04d, %04d | Return: %04d, %04d | fDisp: %04f | fZoom: %04f | ZoomDiff: %04d, %04d | Bak ori: %04d, %04d\n")
	//		, point.x, point.y, ptReturn.x, ptReturn.y, m_fDisplayRate, m_fZoomRate
	//		, m_nZoomDiffX, m_nZoomDiffY, m_nZDiffX, m_nZDiffY);

	return ptReturn;
}

CPoint CAMarking::RewindCoordinate(CPoint point, BOOL bCurrent)		// screen to ori(real image)
{
	CPoint ptReturn(0, 0);
	float fReturnX = 0.0, fReturnY = 0.0;
	ptReturn = point;

	if (bCurrent == TRUE)
	{
		int nRotate = 0;
		nRotate = m_nRotateAngle + m_nPermanentRotate;
		if (nRotate < 0)
		{
			if (nRotate == -90)
				nRotate = 270;
			if (nRotate == -180)
				nRotate == 180;
			if (nRotate == -270)
				nRotate = 90;
		}
		// rotate
		//if (m_nRotateAngle > 0 || m_nPermanentRotate > 0)
		if(nRotate > 0)
		{
			//int nRotate = 0;
			//nRotate = m_nRotateAngle + m_nPermanentRotate;
			//nRotate %= 360;
			ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)nRotate * (-1));
		}
		if (m_bReverse)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Flip(ptReturn, m_ptImageCenter);
			//	else
			if(m_bIgnoreReverseFlip == FALSE)
				ptReturn = Reverse(ptReturn, m_ptImageCenter);
		}
		if (m_bFlip)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
			//	else
			if (m_bIgnoreReverseFlip == FALSE)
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

		//if (m_bIgnoreReverseFlip == TRUE)
		//	m_bIgnoreReverseFlip = FALSE;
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

CPoint CAMarking::RewindCoordinateFixCurrent(CPoint point, BOOL bCurrent)		// screen to ori(real image)
{
	CPoint ptReturn(0, 0);
	float fReturnX = 0.0, fReturnY = 0.0;
	ptReturn = point;

	if (bCurrent == TRUE)
	{
		// rotate
		//if (m_nRotateAngle > 0)
		//{
		//	ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)m_nRotateAngle * (-1));
		//}
		//if (m_bReverse)
		//{
		//	//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
		//	//		ptReturn = Flip(ptReturn, m_ptImageCenter);
		//	//	else
		//	ptReturn = Reverse(ptReturn, m_ptImageCenter);
		//}
		//if (m_bFlip)
		//{
		//	//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
		//	//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
		//	//	else
		//	ptReturn = Flip(ptReturn, m_ptImageCenter);
		//}

		m_nRotateAngle = 0;
		m_bReverse = 0;
		m_bFlip = 0;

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
		//if (m_CoordMsgOld.m_nRotateAngle > 0)
		//{
		//	ptReturn = RotatePoint(ptReturn, m_CoordMsgOld.m_ptImageCenter, (float)m_CoordMsgOld.m_nRotateAngle * (-1));
		//}
		//if (m_CoordMsgOld.m_bReverse)
		//{
		//	//	if (m_CoordMsgOld.m_nRotateAngle == 90 || m_CoordMsgOld.m_nRotateAngle == 270)
		//	//		ptReturn = Flip(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		//	//	else
		//	ptReturn = Reverse(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		//}
		//if (m_CoordMsgOld.m_bFlip)
		//{
		//	//	if (m_CoordMsgOld.m_nRotateAngle == 90 || m_CoordMsgOld.m_nRotateAngle == 270)
		//	//		ptReturn = Reverse(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		//	//	else
		//	ptReturn = Flip(ptReturn, m_CoordMsgOld.m_ptImageCenter);
		//}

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
void CAMarking::SetFont(CString strFontName, COLORREF crFont, int nFontSize)
{
	m_strFontName = strFontName;
	m_crFont = crFont;
	m_nFontSize = nFontSize;
}

void CAMarking::ApplyFont()
{
	m_Font.CreatePointFont(m_nFontSize, m_strFontName);
}

void CAMarking::SetText(CString strText)
{
	m_strText = strText;
}


void CAMarking::SetTextPos(CPoint ptPos)
{
	m_ptBase = ptPos;
}

void CAMarking::SetMultiLine(int nLineNo, BOOL bSet)
{
	m_nLineNo = nLineNo;
	m_bMultiLine = bSet;
}

void CAMarking::SetCoordinateJob()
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
	if (m_rtDisplay != m_rtOldDisplay || m_CoordMsgOld.m_nRotateAngle != m_nRotateAngle)
	{
		//		if (m_nInvalidCount == 0)
		//			m_nInvalidCount = 2;

		m_bGripMove = TRUE;
		//		m_nInvalidCount--;
	}

	//TRACE(_T("Set Coordinate Job: %04d, %04d | %04d, %04d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}
void CAMarking::KeepOldPoint()
{
	m_ptOldStart = m_ptStart;
	m_ptOldEnd = m_ptEnd;
	m_rtOldGripStart = m_rtGripStart;
	m_rtOldGripEnd = m_rtGripEnd;
	//	TRACE(_T("KEEP OLD S: %03d %03d, E: %03d %03d\n"), m_ptOldStart.x, m_ptOldStart.y, m_ptOldEnd.x, m_ptOldEnd.y);
	//	TRACE(_T("KEEP NEW S: %03d %03d, E: %03d %03d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}
void CAMarking::SetMousePoint(CPoint ptPoint)
{
	m_ptPoint = ptPoint;
}

void CAMarking::CalFontSize(CClientDC* pDC, CFont* oldfont)
{
	CRect rtMarking, rtText;
	int nFontSize1 = 0, nFontSize2 = 0;
	//nFontSize1 = m_nFontSize;
	rtMarking.left = m_ptStart.x;
	rtMarking.top = m_ptStart.y;
	rtMarking.right = m_ptEnd.x;
	rtMarking.bottom = m_ptEnd.y;
	rtMarking.NormalizeRect();

	int nIWidth = 0, nIHeight = 0, nRectWidth = 0, nRectHeight = 0;

	CSize szText = pDC->GetTextExtent(m_strText);

	nRectWidth = rtMarking.Width();
	nRectHeight = rtMarking.Height();

	float fRateX = (float)nRectWidth / (float)szText.cx;
	float fRateY = (float)nRectHeight / (float)szText.cy;

	m_nFontSize *= fRateX;

	m_Font.DeleteObject();
	pDC->SelectObject(oldfont);
	ApplyFont();
	oldfont = pDC->SelectObject(&m_Font);

	CSize szText2 = pDC->GetTextExtent(m_strText);
	m_nTextWidth = szText2.cx;
	m_nTextHeight = szText2.cy;

	if (nRectHeight < szText2.cy)
	{
		fRateY = (float)nRectHeight / (float)szText2.cy;
		m_nFontSize *= fRateY;
		//		TRACE(_T("2.CalFontSize: FontSize - %d, Rect W/H - %d %d, Text Size1 - %d %d,  fRateX/Y - %.4f %.4f, Text Size2 - %d %d\n"),
		//		m_nFontSize, nRectWidth, nRectHeight, szText.cx, szText.cy, fRateX, fRateY, szText2.cx, szText2.cy);
		m_Font.DeleteObject();
		pDC->SelectObject(oldfont);
		ApplyFont();
		oldfont = pDC->SelectObject(&m_Font);
		szText2 = pDC->GetTextExtent(m_strText);
		m_nTextWidth = szText2.cx;
		m_nTextHeight = szText2.cy;
	}
}

void CAMarking::SetInitialRect()
{
	m_rtInitial.left = m_ptStart.x;
	m_rtInitial.top = m_ptStart.y;
	m_rtInitial.right = m_ptEnd.x;
	m_rtInitial.bottom = m_ptEnd.y;
}

BOOL	CAMarking::NormalizePointer(CPoint* pt1, CPoint* pt2)
{
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;

	x1 = pt1->x;
	x2 = pt2->x;
	y1 = pt1->y;
	y2 = pt2->y;

	if (x1 < x2)
	{
		pt1->x = x1;
		pt2->x = x2;
	}
	else
	{
		pt1->x = x2;
		pt2->x = x1;
	}

	if (y1 < y2)
	{
		pt1->y = y1;
		pt2->y = y2;
	}
	else
	{
		pt1->y = y2;
		pt2->y = y1;
	}
	return TRUE;
}
BOOL	CAMarking::NormalizePrintPointer(CPoint* pt1, CPoint* pt2)
{
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;

	pt1->y *= -1;
	pt2->y *= -1;

	x1 = pt1->x;
	x2 = pt2->x;
	y1 = pt1->y;
	y2 = pt2->y;

	if (x1 < x2)
	{
		pt1->x = x1;
		pt2->x = x2;
	}
	else
	{
		pt1->x = x2;
		pt2->x = x1;
	}

	if (y1 < y2)
	{
		pt1->y = y1;
		pt2->y = y2;
	}
	else
	{
		pt1->y = y2;
		pt2->y = y1;
	}

	pt1->y *= -1;
	pt2->y *= -1;
	return TRUE;
}

BOOL CAMarking::PopUpMarkingDlg()
{
	CMarkingDlg dlg;

	dlg.DoModal();

	if (dlg.GetCloseAction() == TRUE)
	{
		return FALSE;
	}

	CString str = dlg.GetTextToInsert();

	if (str.GetLength())
	{
		m_strText = str;
		return TRUE;
	}
	else
	{
		return FALSE;
	}
	return TRUE;
}
//
//void CAMarking::SetCoordinateMsg(CCoordinateMsg msg)
//{
//	m_CoordMsgOld.m_nRotateAngle = m_nRotateAngle;
//	m_CoordMsgOld.m_nZoomDiffX = m_nZoomDiffX;
//	m_CoordMsgOld.m_nZoomDiffY = m_nZoomDiffY;
//	m_CoordMsgOld.m_fZoomRate = m_fZoomRate;
//	m_CoordMsgOld.m_fDisplayRate = m_fDisplayRate;
//	m_CoordMsgOld.m_bFlip = m_bFlip;
//	m_CoordMsgOld.m_bReverse = m_bReverse;
//	m_CoordMsgOld.m_fPanMoveX = m_fPanMoveX;
//	m_CoordMsgOld.m_fPanMoveY = m_fPanMoveY;
//	m_CoordMsgOld.m_ptImageCenter = m_ptImageCenter;
//	m_CoordMsgOld.m_rtClient = m_rtClient;
//	m_CoordMsgOld.m_rtDisplay = m_rtDisplay;
//	m_CoordMsgOld.m_nZDiffX = m_nZDiffX;
//	m_CoordMsgOld.m_nZDiffY = m_nZDiffY;
//	m_CoordMsgOld.m_fPixelSpacingX = m_fPixelSpacingX;
//	m_CoordMsgOld.m_fPixelSpacingY = m_fPixelSpacingY;
//	m_CoordMsgOld.m_bFitRotate = m_bFitRotate;
//	m_CoordMsgOld.m_nFitOffsetX = m_nFitOffsetX;
//	m_CoordMsgOld.m_nFitOffsetY = m_nFitOffsetY;
//
//
//	m_nRotateAngle = msg.m_nRotateAngle;
//	m_nZoomDiffX = msg.m_nZoomDiffX;
//	m_nZoomDiffY = msg.m_nZoomDiffY;
//	m_fOldZoomRate = m_fZoomRate;
//	m_fOldDisplayRate = m_fDisplayRate;
//	m_fZoomRate = msg.m_fZoomRate;
//	m_fDisplayRate = msg.m_fDisplayRate;
//	m_fRealZoomRate = m_fZoomRate * m_fDisplayRate;
//
//	m_bFlip = msg.m_bFlip;
//	m_bReverse = msg.m_bReverse;
//	m_fPanMoveX = msg.m_fPanMoveX;
//	m_fPanMoveY = msg.m_fPanMoveY;
//	m_ptImageCenter = msg.m_ptImageCenter;
//	m_rtOldClient = m_rtClient;
//	m_rtClient = msg.m_rtClient;
//	m_rtOldDisplay = m_rtDisplay;
//	m_rtDisplay = msg.m_rtDisplay;
//	m_nZDiffX = msg.m_nZDiffX;
//	m_nZDiffY = msg.m_nZDiffY;
//	m_fPixelSpacingX = msg.m_fPixelSpacingX;
//	m_fPixelSpacingY = msg.m_fPixelSpacingY;
//	m_ptDisplay = msg.m_ptDisplay;
//	m_nWindowWidth = msg.m_nWindowWidth;
//	m_nWindowLevel = msg.m_nWindowLevel;
//	m_pUniImage = (void*)msg.m_pUniImage;
//	m_bFitRotate = msg.m_bFitRotate;
//	m_nFitOffsetX = msg.m_nFitOffsetX;
//	m_nFitOffsetY = msg.m_nFitOffsetY;
//	SetCoordinateJob();
//}
void CAMarking::SetCoordinateMsg(CCoordinateMsg msg)
{
	m_CoordMsgOld.m_nRotateAngle = m_nPermanentRotate + m_nRotateAngle; //
	m_CoordMsgOld.m_nZoomDiffX = m_nZoomDiffX;
	m_CoordMsgOld.m_nZoomDiffY = m_nZoomDiffY;
	m_CoordMsgOld.m_fZoomRate = m_fZoomRate;
	m_CoordMsgOld.m_fDisplayRate = m_fDisplayRate;
	m_CoordMsgOld.m_bFlip = m_bFlip;   //
	m_CoordMsgOld.m_bReverse = m_bReverse;   //
	m_CoordMsgOld.m_fPanMoveX = m_fPanMoveX;
	m_CoordMsgOld.m_fPanMoveY = m_fPanMoveY;
	m_CoordMsgOld.m_ptImageCenter = m_ptImageCenter;
	m_CoordMsgOld.m_rtClient = m_rtClient;
	m_CoordMsgOld.m_rtDisplay = m_rtDisplay;
	m_CoordMsgOld.m_nZDiffX = m_nZDiffX;
	m_CoordMsgOld.m_nZDiffY = m_nZDiffY;
	m_CoordMsgOld.m_fPixelSpacingX = m_fPixelSpacingX;
	m_CoordMsgOld.m_fPixelSpacingY = m_fPixelSpacingY;
	m_CoordMsgOld.m_bFitRotate = m_bFitRotate;   //
	m_CoordMsgOld.m_nFitOffsetX = m_nFitOffsetX;
	m_CoordMsgOld.m_nFitOffsetY = m_nFitOffsetY;


	m_nRotateAngle = msg.m_nRotateAngle;   //
	//m_nRotateAngle = 0;   //
	m_nZoomDiffX = msg.m_nZoomDiffX;
	m_nZoomDiffY = msg.m_nZoomDiffY;
	m_fOldZoomRate = m_fZoomRate;
	m_fOldDisplayRate = m_fDisplayRate;
	m_fZoomRate = msg.m_fZoomRate;
	m_fDisplayRate = msg.m_fDisplayRate;
	m_fRealZoomRate = m_fZoomRate * m_fDisplayRate;
	
	m_bFlip = msg.m_bFlip;   //
	m_bReverse = msg.m_bReverse;   //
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
	m_bFitRotate = msg.m_bFitRotate;   //
	m_nFitOffsetX = msg.m_nFitOffsetX;
	m_nFitOffsetY = msg.m_nFitOffsetY;
	SetCoordinateJob();
}