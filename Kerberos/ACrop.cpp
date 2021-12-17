// ACrop.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ACrop.h"
#include "UniImage.h"


using namespace Gdiplus;

// CACrop
CACrop::CACrop()
{
	m_nObjectType = IDT_CROP;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);
	m_ptOldStart.SetPoint(0, 0);
	m_ptOldEnd.SetPoint(0, 0);
	m_nRectRadius = 14;
	m_bSelectStartPT = FALSE;
	m_bSelectEndPT = FALSE;
	m_nPenWidth = 1;
	m_crPen = RGB(0, 70, 255);
	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);

	m_Text.ApplyFont();
	m_bShutterMode = TRUE;
	m_bROIMode = FALSE;
	m_crFont = RGB(255, 255, 255);
	m_strFontName = L"Arial";
	m_nFontSizeFactor = 20;
	m_bResize = FALSE;
	m_nGripPos = 0;
	m_bCropType = 0; // rectangle
	m_bCropSizeMove = FALSE;
}

CACrop::~CACrop()
{
}


// CACrop 멤버 함수
CACrop::CACrop(COLORREF crPen, COLORREF crFont, int nPenWidth, int nFontSizeFactor, CString strFontName)
{
	m_nObjectType = IDT_CROP;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);
	m_ptOldStart.SetPoint(0, 0);
	m_ptOldEnd.SetPoint(0, 0);
	m_nRectRadius = 14;
	m_bSelectStartPT = FALSE;
	m_bSelectEndPT = FALSE;
	m_nPenWidth = nPenWidth;
	m_crPen = crPen;
	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);

	m_Text.ApplyFont();
	m_bShutterMode = TRUE;
	m_bROIMode = FALSE;
	m_crFont = crFont;
	m_strFontName = strFontName;
	m_nFontSizeFactor = nFontSizeFactor;
	m_bResize = FALSE;
	m_nGripPos = 0;
}


void CACrop::Draw(CPaintDC* pDC, CRect rtClient)
{
	CPoint ptDisp;
	ptDisp.x = m_rtDisplay.left;
	ptDisp.y = m_rtDisplay.top;
	m_ptRealDisplay = RewindCoordinate(ptDisp);
	
	//HGDIOBJ poldgdi = NULL;
	Graphics g(pDC->GetSafeHdc());
	
	if (m_bLocationCorrect == TRUE) // for saved location.
	{
		m_ptRealStart += m_ptRealDisplay;
		m_ptRealEnd += m_ptRealDisplay;
		m_bLocationCorrect = FALSE;
	}

	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	m_pOldPen = pDC->SelectObject(&m_Pen);

	if (m_ptStart == m_ptEnd) return;

	if (m_bMouseMove == FALSE)
	{
		rtRoi.left = m_ptStart.x;
		rtRoi.top = m_ptStart.y;
		rtRoi.right = m_ptEnd.x;
		rtRoi.bottom = m_ptEnd.y;
		if (m_bShutterMode == TRUE)
		{
			//CRgn rgnFill, rgnClient, rgnRect;
			//rgnRect.CreateRectRgn(rtRoi.left, rtRoi.top, rtRoi.right, rtRoi.bottom);
			//rgnFill.CreateRectRgnIndirect(&rtClient);
			//rgnClient.CreateRectRgnIndirect(&rtClient);
			//rgnFill.CombineRgn(&rgnRect, &rgnClient, RGN_XOR);

			if (rtRoi.left > rtRoi.right)
			{
				int nTemp = rtRoi.left;
				rtRoi.left = rtRoi.right;
				rtRoi.right = nTemp;
			}
			if (rtRoi.top > rtRoi.bottom)
			{
				int nTemp = rtRoi.top;
				rtRoi.top = rtRoi.bottom;
				rtRoi.bottom = nTemp;
			}



			Gdiplus::Rect rtRoiGdi(rtRoi.left, rtRoi.top, rtRoi.Width(), rtRoi.Height());
			Gdiplus::Rect rtRgnFill(rtClient.left, rtClient.top, rtClient.Width(), rtClient.Height());
			Gdiplus::Rect rtRgnClient(rtClient.left, rtClient.top, rtClient.Width(), rtClient.Height());
			
			Gdiplus::Region rgnFillGdi(rtRgnFill), rgnClientGdi(rtRgnClient), rgnRectGdi(rtRoiGdi);

			rgnFillGdi.Exclude(&rgnRectGdi);
			
			

			//brush.CreateSolidBrush(RGB(0, 0, 0));
			//poldbrush = pDC->SelectObject(&brush);

			SolidBrush brush2(Color(50, 250, 0, 0));
			//poldgdi = pDC->SelectObject(&brush2);
			
			//g.FillRectangle((Gdiplus::Brush*)&brush2, rtRoiGdi);
			g.FillRegion((Gdiplus::Brush*)&brush2, &rgnFillGdi);
			

			CPoint ptCenter;
			ptCenter.x = rtRoi.left + rtRoi.Width() / 2;
			ptCenter.y = rtRoi.top + rtRoi.Height() / 2;

			Gdiplus::Rect rtRgnCenter(ptCenter.x-30, ptCenter.y-30,60, 60);
			Gdiplus::Region rgnFillCenter(rtRgnCenter);
			
			g.FillEllipse((Gdiplus::Brush*)&brush2, rtRgnCenter);

			pDC->MoveTo(ptCenter.x, ptCenter.y - 40);
			pDC->LineTo(ptCenter.x, ptCenter.y + 40);
			pDC->MoveTo(ptCenter.x - 40, ptCenter.y);
			pDC->LineTo(ptCenter.x + 40, ptCenter.y);

			if (m_bCropType == 1)
			{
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

				pDC->Ellipse(&rtRoi);

				pDC->SetROP2(R2_COPYPEN);
				pDC->SelectObject(oldPen);
				pDC->SelectObject(poldbrush);
			}

			//pDC->PaintRgn(&rgnFill);
			//rgnRect.DeleteObject();
			//rgnFill.DeleteObject();
			//rgnClient.DeleteObject();
		}
		else
		{
			brush.CreateStockObject(NULL_BRUSH);
			poldbrush = pDC->SelectObject(&brush);

			pDC->Rectangle(&rtRoi);

			if (m_bROIMode == TRUE)
			{
				if (m_RoiInfoMsg.IsEmpty())
				{
					CRoiInfoMsg roiMsg;
					roiMsg = ((CUniImage*)m_pUniImage)->CalRoiRectangle(m_ptRealStart, m_ptRealEnd, TRUE);
					m_RoiInfoMsg = roiMsg;
				}
				CString strText;
				CStringArray m_arrText;
				m_Text.m_arrText.RemoveAll();
				float fAve = m_RoiInfoMsg.m_fAve;
				float fStd = m_RoiInfoMsg.m_fStd;
				int nTotalNo = m_RoiInfoMsg.m_nTotalPixelNo;
				strText.Format(L"MAX Value : %d", m_RoiInfoMsg.m_nMaxVal);
				m_arrText.Add(strText);
				strText.Format(L"MIN Value : %d", m_RoiInfoMsg.m_nMinVal);
				m_arrText.Add(strText);
				strText.Format(L"Sum : %d", m_RoiInfoMsg.m_nSumVal);
				m_arrText.Add(strText);
				strText.Format(L"Ave : %.2f", fAve);
				m_arrText.Add(strText);
				strText.Format(L"Std Dev : %.2f", fStd);
				m_arrText.Add(strText);
				strText.Format(L"Pixel No : %d", nTotalNo);
				m_arrText.Add(strText);
				m_Text.m_arrText.Copy(m_arrText);

				m_Text.SetText(strText);
				m_Text.SetTextPos(m_ptEnd);
				m_Text.SetMultiLine(6);

				if (m_ptStart.x > m_ptEnd.x) m_Text.m_nPos = 0; // left
				else m_Text.m_nPos = 2; // right

				m_Text.SetFreeFont(m_strFontName, rtClient.Height() / m_nFontSizeFactor, m_crFont);
				m_Text.Draw(pDC);
				m_arrText.RemoveAll();
			}
		}
		//pDC->SelectObject(poldbrush);

		//m_bDrawGuide = TRUE;
	}
	else
	{
		DrawRectMove((CClientDC*)pDC);
	}
	DrawRectMove((CClientDC*)pDC);
	DrawGuide((CClientDC*)pDC);
	DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);

	pDC->SelectObject(m_pOldPen);
	//TRACE(_T("Draw: %04d, %04d, %04d, %04d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CACrop::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CRect rtRoi;
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	CBrush brush, *poldbrush;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	m_ptStart.y *= -1;
	m_ptEnd.y *= -1;

	m_ptStart.x += szDiff.cx;
	m_ptStart.y -= szDiff.cy;
	m_ptEnd.x += szDiff.cx;
	m_ptEnd.y -= szDiff.cy;

	m_pOldPen = pDC->SelectObject(&m_Pen);

	if (m_ptStart == m_ptEnd) return;

	if (m_bMouseMove == FALSE)
	{
		rtRoi.left = m_ptStart.x;
		rtRoi.top = m_ptStart.y;
		rtRoi.right = m_ptEnd.x;
		rtRoi.bottom = m_ptEnd.y;
		// do not support printing shutter
		/*	if (m_bShutterMode == TRUE)
		{
		CRgn rgnFill, rgnClient, rgnClientRect, rgnRect;
		rgnRect.CreateRectRgn(rtRoi.left, rtRoi.top, rtRoi.right, rtRoi.bottom);
		rgnFill.CreateRectRgnIndirect(&rtClient);
		rgnClient.CreateRectRgnIndirect(&rtClient);
		rgnFill.CombineRgn(&rgnRect, &rgnClient, RGN_XOR);

		brush.CreateSolidBrush(RGB(0, 0, 0));
		poldbrush = pDC->SelectObject(&brush);

		pDC->PaintRgn(&rgnFill);

		rgnRect.DeleteObject();
		rgnFill.DeleteObject();
		rgnClient.DeleteObject();
		}
		else
		*/
		//	{
		brush.CreateStockObject(NULL_BRUSH);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtRoi);
		// do not support printing texts for roi.
		/*
		if (m_bROIMode == TRUE)
		{
		CString strText;
		float fAve = m_RoiInfoMsg.m_fAve;
		float fStd = m_RoiInfoMsg.m_fStd;
		int nTotalNo = m_RoiInfoMsg.m_nTotalPixelNo;
		strText.Format(_T("MAX Value: %d \nMIN Value: %d \nSum: %d \n"),
		m_RoiInfoMsg.m_nMaxVal,
		m_RoiInfoMsg.m_nMinVal,
		m_RoiInfoMsg.m_nSumVal
		);
		CString strText2;
		strText2.Format(_T("Ave: %.2f \nStd Dev: %.2f \nTotal Pixel No: %d"), fAve, fStd, nTotalNo);
		strText += strText2;
		m_Text.SetText(strText);
		m_Text.SetTextPos(m_ptEnd);
		m_Text.SetMultiLine(6);

		if (m_ptStart.x > m_ptEnd.x) m_Text.m_nPos = 0; // left
		else m_Text.m_nPos = 2; // right

		m_Text.Draw(pDC);

		}
		*/
		//	}
		pDC->SelectObject(poldbrush);
		//m_bDrawGuide = TRUE;
		DrawGuide((CClientDC*)pDC);
		DrawGripRect((CClientDC*)pDC, m_ptStart, m_ptEnd, m_nRectRadius);
	}
	else
	{
		DrawRectMove((CClientDC*)pDC);
	}
	pDC->SelectObject(m_pOldPen);
}
void CACrop::DrawObject(CClientDC* pDC)
{

}

void CACrop::DrawRectMove(CClientDC* pDC)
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

void CACrop::DrawGuide(CClientDC* pDC)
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

void CACrop::DrawGuideGrip(CClientDC* pDC)
{

}



CRect CACrop::CalInvalidateRegion()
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

void CACrop::KeepOldPoint()
{
	m_ptOldStart = m_ptStart;
	m_ptOldEnd = m_ptEnd;
	m_rtOldGripStart = m_rtGripStart;
	m_rtOldGripEnd = m_rtGripEnd;
	//	TRACE(_T("KEEP OLD S: %03d %03d, E: %03d %03d\n"), m_ptOldStart.x, m_ptOldStart.y, m_ptOldEnd.x, m_ptOldEnd.y);
	//	TRACE(_T("KEEP NEW S: %03d %03d, E: %03d %03d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CACrop::DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius)
{
//	if (m_bDrawGripRect == TRUE)
	{
		CPen pen, *oldpen = NULL;
		CBrush brush, *oldbrush = NULL;
		brush.CreateSolidBrush(RGB(255, 255, 255));
		pen.CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		int radius = nRadius;
		m_rtGripStart.SetRect(ptStart.x - radius, ptStart.y - radius, ptStart.x + radius, ptStart.y + radius);
		m_rtGripEnd.SetRect(ptEnd.x - radius, ptEnd.y - radius, ptEnd.x + radius, ptEnd.y + radius);
		//if (m_bSelect != 0)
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

BOOL CACrop::PtInSelectPoint(CPoint ptMouse)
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

BOOL CACrop::PtInSelectObject(CPoint ptMouse)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;
	if (m_bDrawGripRect == TRUE)
	{
		CPoint ptStart, ptEnd;
		ptStart = m_ptStart;
		ptEnd = m_ptEnd;

		int nDist = 100;
		CRect rect((ptStart.x < ptEnd.x ? ptStart.x : ptEnd.x) - 15, (ptStart.y < ptEnd.y ? ptStart.y : ptEnd.y) - 15,
			(ptStart.x >= ptEnd.x ? ptStart.x : ptEnd.x) + 15, (ptStart.y >= ptEnd.y ? ptStart.y : ptEnd.y) + 15);

		CRect rtRoi((ptStart.x < ptEnd.x ? ptStart.x : ptEnd.x), (ptStart.y < ptEnd.y ? ptStart.y : ptEnd.y),
			(ptStart.x >= ptEnd.x ? ptStart.x : ptEnd.x), (ptStart.y >= ptEnd.y ? ptStart.y : ptEnd.y));

		CRect rtSub = rect;
		rtSub.DeflateRect(30, 30);

		CRgn rgnFull, rgnSubtract;
		rgnFull.CreateRectRgn(rect.left, rect.top, rect.right, rect.bottom);
		rgnSubtract.CreateRectRgn(rtSub.left, rtSub.top, rtSub.right, rtSub.bottom);
		rgnFull.CombineRgn(&rgnFull, &rgnSubtract, RGN_XOR);

		if (!(rgnFull.PtInRegion(ptMouse)))
		{
			rgnFull.DeleteObject();
			rgnSubtract.DeleteObject();

			CPoint ptCenter;
			ptCenter.x = rtRoi.left + rtRoi.Width() / 2;
			ptCenter.y = rtRoi.top + rtRoi.Height() / 2;

			CRgn rgnCenter;
			//rgnCenter.CreateRectRgn(ptCenter.x - 30, ptCenter.y - 30, ptCenter.x + 30, ptCenter.y + 30);
			rgnCenter.CreateEllipticRgn(ptCenter.x - 30, ptCenter.y - 30, ptCenter.x + 30, ptCenter.y + 30);
			if(!(rgnCenter.PtInRegion(ptMouse)))
			{
				return FALSE;
			}
			else
			{
				rgnCenter.DeleteObject();
				return TRUE;
			}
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

BOOL CACrop::CheckSelection(UINT nFlags, CPoint point)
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

void CACrop::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CACrop::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
	m_Text.SetPtBase(ptEnd);
};

void CACrop::SetPointOldStart(CPoint ptStart)
{
	m_ptOldStart = ptStart;
};

void CACrop::SetPointOldEnd(CPoint ptEnd)
{
	m_ptOldEnd = ptEnd;
};

CPoint CACrop::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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

	//if (m_bFlip)
	//{
	//	//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
	//	//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
	//	//	else
	//	ptReturn = Flip(ptReturn, m_ptImageCenter);
	//}
	//if (m_bReverse)
	//{
	//	//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
	//	//		ptReturn = Flip(ptReturn, m_ptImageCenter);
	//	//	else
	//	ptReturn = Reverse(ptReturn, m_ptImageCenter);
	//}
	//if (m_nRotateAngle>0)
	//{
	//	ptReturn = RotatePoint(ptReturn, m_ptImageCenter, (float)m_nRotateAngle);
	//}
	//	TRACE(_T("Ap: Point: %04d, %04d | Return: %04d, %04d | fDisp: %04f | fZoom: %04f | ZoomDiff: %04d, %04d | Bak ori: %04d, %04d\n")
	//		, point.x, point.y, ptReturn.x, ptReturn.y, m_fDisplayRate, m_fZoomRate
	//		, m_nZoomDiffX, m_nZoomDiffY, m_nZDiffX, m_nZDiffY);

	return ptReturn;
}

CPoint CACrop::RewindCoordinate(CPoint point, BOOL bCurrent)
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

void CACrop::SetCoordinateJob()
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

void CACrop::SetCoordinateMsg(CCoordinateMsg msg)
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