// AMeasure.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AMeasure.h"
#include "UniImage.h"

// CAMeasure

CAMeasure::CAMeasure()
{
	m_nObjectType = IDT_MEASURE;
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

	m_crFont = RGB(255, 255, 255);
	m_strFontName = L"Arial";
	m_nFontSizeFactor = 20;
}
CAMeasure::CAMeasure(COLORREF crPen, COLORREF crFont, int nPenWidth, int nFontSizeFactor, CString strFontName)
{
	m_nObjectType = IDT_MEASURE;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);
	m_ptOldStart.SetPoint(0, 0);
	m_ptOldEnd.SetPoint(0, 0);
	m_nRectRadius = 5;
	m_bSelectStartPT = FALSE;
	m_bSelectEndPT = FALSE;
	m_nPenWidth = nPenWidth;
	m_crPen = crPen;
	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);

	m_crFont = crFont;
	m_strFontName = strFontName;
	m_nFontSizeFactor = nFontSizeFactor;

	m_bDrawing = FALSE;
}
CAMeasure::~CAMeasure()
{
}


// CAMeasure 멤버 함수

void CAMeasure::Draw(CPaintDC* pDC, CRect rtClient)
{

	CPoint ptDisp;
	int nCount = 0;
	CBrush brush, *oldbrush = NULL;
	ptDisp.x = m_rtDisplay.left;
	ptDisp.y = m_rtDisplay.top;
	m_ptRealDisplay = RewindCoordinate(ptDisp);
	CUniImage* pUniImage = NULL;

	if (m_bLocationCorrect == TRUE) // for saved location.
	{
		m_ptRealStart += m_ptRealDisplay;
		m_ptRealEnd += m_ptRealDisplay;
		m_bLocationCorrect = FALSE;
	}
	//if (m_pUniImage != NULL)
	//{
	//	pUniImage = (CUniImage*)m_pUniImage;
	//	nCount = pUniImage->m_vUSRegionData.size();
	//}
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	brush.CreateStockObject(NULL_BRUSH);
	oldbrush = pDC->SelectObject(&brush);
	m_pOldPen = pDC->SelectObject(&m_Pen);


	//if (nCount > 0)
	//{
	//	for (int i = 0; i < nCount; i++)
	//	{
	//		if (m_bDrawing == TRUE)
	//		{
	//			if (pUniImage != NULL)
	//			{
	//				CPoint ptLT, ptRB, ptLTApply, ptRBApply;
	//				ptLT.x = pUniImage->m_vUSRegionData[i].GetRegion().left;
	//				ptLT.y = pUniImage->m_vUSRegionData[i].GetRegion().top;
	//				ptRB.x = pUniImage->m_vUSRegionData[i].GetRegion().right;
	//				ptRB.y = pUniImage->m_vUSRegionData[i].GetRegion().bottom;
	//				ptLTApply = ApplyCoordinateMsg(ptLT + m_ptRealDisplay);
	//				ptRBApply = ApplyCoordinateMsg(ptRB + m_ptRealDisplay);
	//				pDC->Rectangle(ptLTApply.x, ptLTApply.y, ptRBApply.x, ptRBApply.y);
	//			}
	//		}
	//	}
	//}

	if (m_bMouseMove == FALSE)
	{
		pDC->MoveTo(m_ptStart);
		pDC->LineTo(m_ptEnd);

		// start point
		DrawMeasureLine((CClientDC*)pDC, m_ptStart, m_ptEnd);
		// end point
		DrawMeasureLine((CClientDC*)pDC, m_ptEnd, m_ptStart);

		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	}
	else
	{
		DrawLineMove((CClientDC*)pDC);
	}

	if (m_fPixelSpacingX == 0 || m_fPixelSpacingY == 0) // pixel
	{
		float fLength = GetLength();
		CString strXUnit, strYUnit;
		float fXDelta = 0.0, fYDelta = 0.0;
		if (nCount > 0)
		{
			/*for (int i = 0; i < nCount; i++)
			{
				if (pUniImage != NULL)
				{
					CPoint ptLT, ptRB, ptLTApply, ptRBApply;
					ptLT.x = pUniImage->m_vUSRegionData[i].GetRegion().left;
					ptLT.y = pUniImage->m_vUSRegionData[i].GetRegion().top;
					ptRB.x = pUniImage->m_vUSRegionData[i].GetRegion().right;
					ptRB.y = pUniImage->m_vUSRegionData[i].GetRegion().bottom;
					ptLTApply = ApplyCoordinateMsg(ptLT + m_ptRealDisplay);
					ptRBApply = ApplyCoordinateMsg(ptRB + m_ptRealDisplay);
					CRect rtRgn;
					rtRgn.SetRect(ptLTApply, ptRBApply);
					if (rtRgn.PtInRect(m_ptStart) == TRUE && rtRgn.PtInRect(m_ptEnd) == TRUE)
					{
						strXUnit = pUniImage->m_vUSRegionData[i].GetUnitXStr();
						strYUnit = pUniImage->m_vUSRegionData[i].GetUnitYStr();
						fXDelta = pUniImage->m_vUSRegionData[i].GetDeltaX();
						fYDelta = pUniImage->m_vUSRegionData[i].GetDeltaY();
						if (strXUnit != L"N/A" && strYUnit != L"N/A")
						{
							break;
						}
					}
				}
			}
			CString strText;
			if (strXUnit == strYUnit)
			{
				fLength = GetLength(fXDelta, fYDelta);
				strText.Format(_T("%.3f %s"), fLength, strXUnit);
			}
			else
			{
				float fDistX = abs(m_ptRealEnd.x - m_ptRealStart.x) * fXDelta;
				float fDistY = abs(m_ptRealEnd.y - m_ptRealStart.y) * fYDelta;
				strText.Format(_T("(X : %.2f %s, Y: %.2f %s)"), fDistX, strXUnit, fDistY, strYUnit);
			}
			m_Text.SetText(strText);
			m_Text.SetTextPos(m_ptEnd);*/
		}
		else
		{
			CString strText;
			strText.Format(_T("%d PT"), (int)fLength);
			m_Text.SetText(strText);
			m_Text.SetTextPos(m_ptEnd);
		}
	}
	else // real length
	{
		float fLength = GetLength();
		CString strText;
		strText.Format(_T("%.02f mm"), fLength);
		m_Text.SetText(strText);
		m_Text.SetTextPos(m_ptEnd);
	}

	if (m_ptStart.x > m_ptEnd.x) m_Text.m_nPos = 0; // left
	else m_Text.m_nPos = 2; // right

	m_Text.SetFreeFont(m_strFontName, rtClient.Height() / m_nFontSizeFactor, m_crFont);
	m_Text.Draw(pDC);

	pDC->SelectObject(m_pOldPen);
	pDC->SelectObject(oldbrush);


	//TRACE(_T("Draw: %04d, %04d, %04d, %04d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CAMeasure::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	m_ptStart.y *= -1;
	m_ptEnd.y *= -1;

	m_ptStart.x += szDiff.cx;
	m_ptStart.y -= szDiff.cy;
	m_ptEnd.x += szDiff.cx;
	m_ptEnd.y -= szDiff.cy;

	m_pOldPen = pDC->SelectObject(&m_Pen);
	if (m_bMouseMove == FALSE)
	{
		pDC->MoveTo(m_ptStart);
		pDC->LineTo(m_ptEnd);

		// start point
		DrawMeasureLine((CClientDC*)pDC, m_ptStart, m_ptEnd);
		// end point
		DrawMeasureLine((CClientDC*)pDC, m_ptEnd, m_ptStart);

		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	}
	else
	{
		DrawLineMove((CClientDC*)pDC);
	}

	if (m_fPixelSpacingX == 0 || m_fPixelSpacingY == 0) // pixel
	{
		float fLength = GetLength();
		CString strText;
		strText.Format(_T("%d PT"), (int)fLength);
		m_Text.SetText(strText);
		m_Text.SetTextPos(m_ptEnd);
	}
	else // real length
	{
		float fLength = GetLength();
		CString strText;
		strText.Format(_T("%.02f mm"), fLength);
		m_Text.SetText(strText);
		m_Text.SetTextPos(m_ptEnd);

	}
	if (m_ptStart.x > m_ptEnd.x) m_Text.m_nPos = 0; // left
	else m_Text.m_nPos = 2; // right
	m_Text.SetFreeFont(m_strFontName, rtClient.Height() / m_nFontSizeFactor, m_crFont);
	m_Text.Draw(pDC);
	pDC->SelectObject(m_pOldPen);

}
void CAMeasure::DrawObject(CClientDC* pDC)
{

}

void CAMeasure::DrawLine(CClientDC* pDC)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);



	m_pOldPen = pDC->SelectObject(&m_Pen);
	DrawMeasureLine(pDC, m_ptOldStart, m_ptOldEnd);

	pDC->MoveTo(m_ptStart);
	pDC->LineTo(m_ptEnd);
	DrawMeasureLine(pDC, m_ptStart, m_ptEnd);

	DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	DrawGuide((CClientDC*)pDC);

	pDC->SelectObject(m_pOldPen);
}

void CAMeasure::DrawLineMove(CClientDC* pDC)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);


	//LOGBRUSH lbr;
	//lbr.lbStyle = BS_SOLID;
	//lbr.lbColor = RGB(0, 255, 0);
	//lbr.lbHatch = 0;
	//CPen dotPen(PS_GEOMETRIC | PS_DASH, 4, &lbr, 0, 0), *oldDotPen = NULL;
	//oldDotPen = pDC->SelectObject(&dotPen);

	CPen dashPen(PS_DOT, 1, RGB(255, 50, 0)), *oldPen = NULL;
	oldPen = pDC->SelectObject(&dashPen);
	pDC->SetROP2(R2_COPYPEN);
	pDC->MoveTo(m_ptStart);
	pDC->LineTo(m_ptEnd);

	DrawMeasureLine(pDC, m_ptStart, m_ptEnd);
	DrawMeasureLine(pDC, m_ptEnd, m_ptStart);

	//DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);

	pDC->SetROP2(R2_COPYPEN);
	pDC->SelectObject(oldPen);

}

void CAMeasure::DrawGuide(CClientDC* pDC)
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

void CAMeasure::DrawGuideGrip(CClientDC* pDC)
{

}

void CAMeasure::DrawArrowHead(CClientDC* pDC, CPoint ptStart, CPoint ptEnd)
{
	double dLength = 20; // 화살표 길이
	double dAngle = 0; //화살표 직선 각도 
	double dGradient = 18; //화살표의 기울기

						   // 선의 각도
	if (ptEnd.x > ptStart.x)
	{
		dAngle = (180.0 * atan((double)(ptEnd.y - ptStart.y) / (double)(ptStart.x - ptEnd.x))) / PI;
	}
	else if (ptEnd.x < ptStart.x)
	{
		dAngle = (180.0*atan((double)(ptEnd.y - ptStart.y) / (double)(ptStart.x - ptEnd.x))) / PI + 180.0;
	}
	else
	{
		if (ptEnd.y < ptStart.y)
			dAngle = 90;
		else
			dAngle = -90;
	}

	CPoint ptArrow1(ptEnd.x - (int)(dLength*cos((PI*(dAngle + dGradient)) / 180)),
		ptEnd.y + (int)(dLength*sin((PI*(dAngle + dGradient)) / 180)));

	CPoint ptArrow2(ptEnd.x - (int)(dLength*cos((PI*(dAngle - dGradient)) / 180)),
		ptEnd.y + (int)(dLength*sin((PI*(dAngle - dGradient)) / 180)));

	CPoint ptBase(ptEnd.x, ptEnd.y);
	CPoint ptArrow[] = { ptBase, ptArrow1, ptArrow2 };

	pDC->Polygon(ptArrow, 3);
}

void CAMeasure::DrawMeasureLine(CClientDC* pDC, CPoint ptStart, CPoint ptEnd)
{
	double dLength = 20; // 화살표 길이
	double dAngle = 0; //화살표 직선 각도 
	double dGradient = 18; //화살표의 기울기

						   // 선의 각도
	if (ptEnd.x > ptStart.x)
	{
		dAngle = (180.0 * atan((double)(ptEnd.y - ptStart.y) / (double)(ptStart.x - ptEnd.x))) / PI;
	}
	else if (ptEnd.x < ptStart.x)
	{
		dAngle = (180.0*atan((double)(ptEnd.y - ptStart.y) / (double)(ptStart.x - ptEnd.x))) / PI + 180.0;
	}
	else
	{
		if (ptEnd.y < ptStart.y)
			dAngle = 90;
		else
			dAngle = -90;
	}

	CPoint ptMeasure1(
		ptEnd.x + (int)(9 * cos((PI*(90 - dAngle)) / 180)),
		ptEnd.y + (int)(9 * sin((PI*(90 - dAngle)) / 180))
	);

	CPoint ptMeasure2(
		ptEnd.x - (int)(9 * cos((PI*(90 - dAngle)) / 180)),
		ptEnd.y - (int)(9 * sin((PI*(90 - dAngle)) / 180))
	);

	pDC->MoveTo(ptMeasure1.x, ptMeasure1.y);
	pDC->LineTo(ptMeasure2.x, ptMeasure2.y);
}

CRect CAMeasure::CalInvalidateRegion()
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

void CAMeasure::KeepOldPoint()
{
	m_ptOldStart = m_ptStart;
	m_ptOldEnd = m_ptEnd;
	m_rtOldGripStart = m_rtGripStart;
	m_rtOldGripEnd = m_rtGripEnd;
	//	TRACE(_T("KEEP OLD S: %03d %03d, E: %03d %03d\n"), m_ptOldStart.x, m_ptOldStart.y, m_ptOldEnd.x, m_ptOldEnd.y);
	//	TRACE(_T("KEEP NEW S: %03d %03d, E: %03d %03d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CAMeasure::DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius)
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

BOOL CAMeasure::PtInSelectPoint(CPoint ptMouse)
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

BOOL CAMeasure::PtInSelectObject(CPoint ptMouse)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	if (m_bDrawGripRect == TRUE)
	{
		CPoint ptStart, ptEnd;
		ptStart = m_ptStart;
		ptEnd = m_ptEnd;

		int nDist = 100;
		CRect rect((ptStart.x < ptEnd.x ? ptStart.x : ptEnd.x) - 5, (ptStart.y < ptEnd.y ? ptStart.y : ptEnd.y) - 5,
			(ptStart.x >= ptEnd.x ? ptStart.x : ptEnd.x) + 5, (ptStart.y >= ptEnd.y ? ptStart.y : ptEnd.y) + 5);

		if (!(rect.PtInRect(ptMouse)))
			return FALSE;

		if (ptStart.y == ptEnd.y)
			nDist = abs(ptStart.y - ptMouse.y);
		else
		{
			float v1, v2, v3, v4, v5;
			v1 = ptEnd.y - ptStart.y;
			v2 = ptStart.x - ptEnd.x;
			v3 = (ptEnd.x * ptStart.y) - (ptStart.x * ptEnd.y);
			v4 = ((v1*ptMouse.x) + (v2*ptMouse.y) + v3);
			v5 = (v4*v4) / ((v1*v1) + (v2*v2));
			nDist = abs((int)v5);
		}

		if (nDist<6)
			return TRUE;
		else
			return FALSE;

		return TRUE;
	}

	return FALSE;
}

BOOL CAMeasure::CheckSelection(UINT nFlags, CPoint point)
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

void CAMeasure::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CAMeasure::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
	m_Text.SetPtBase(ptEnd);
};

void CAMeasure::SetPointOldStart(CPoint ptStart)
{
	m_ptOldStart = ptStart;
};

void CAMeasure::SetPointOldEnd(CPoint ptEnd)
{
	m_ptOldEnd = ptEnd;
};

CPoint CAMeasure::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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

	//	if (m_bFitRotate == TRUE)
	{
		fReturnX -= m_nFitOffsetX;
		fReturnY -= m_nFitOffsetY;
	}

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

CPoint CAMeasure::RewindCoordinate(CPoint point, BOOL bCurrent)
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

		//		if (m_bFitRotate == TRUE)
		//		{
		fReturnX += m_nFitOffsetX;
		fReturnY += m_nFitOffsetY;
		//		}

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

		if (m_bFitRotate == TRUE)
		{
			//	fReturnX += m_nFitOffsetX;
			//	fReturnY += m_nFitOffsetY;
		}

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

void CAMeasure::SetCoordinateJob()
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

float CAMeasure::GetLength()
{
	float fLength = 0.0;

	if (m_fPixelSpacingX != 0 && m_fPixelSpacingY != 0)
	{
		float fDistX = abs(m_ptRealEnd.x - m_ptRealStart.x) * m_fPixelSpacingX;
		float fDistY = abs(m_ptRealEnd.y - m_ptRealStart.y) * m_fPixelSpacingY;
		fLength = fabs(sqrt(fDistX*fDistX + fDistY*fDistY));
	}
	else
	{
		float fDistX = abs(m_ptRealEnd.x - m_ptRealStart.x);
		float fDistY = abs(m_ptRealEnd.y - m_ptRealStart.y);
		fLength = fabs(sqrt(fDistX*fDistX + fDistY*fDistY));
	}
	return fLength;
}

float CAMeasure::GetLength(float fUnitX, float fUnitY)
{
	float fLength = 0.0;

	if (fUnitX != 0 && fUnitY != 0)
	{
		float fDistX = abs(m_ptRealEnd.x - m_ptRealStart.x) * fUnitX;
		float fDistY = abs(m_ptRealEnd.y - m_ptRealStart.y) * fUnitY;
		fLength = fabs(sqrt(fDistX*fDistX + fDistY*fDistY));
	}
	else
	{
		float fDistX = abs(m_ptRealEnd.x - m_ptRealStart.x);
		float fDistY = abs(m_ptRealEnd.y - m_ptRealStart.y);
		fLength = fabs(sqrt(fDistX*fDistX + fDistY*fDistY));
	}
	return fLength;
}

void CAMeasure::SetCoordinateMsg(CCoordinateMsg msg)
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