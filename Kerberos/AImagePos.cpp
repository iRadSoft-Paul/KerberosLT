// AImagePos.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AImagePos.h"


// CAImagePos

CAImagePos::CAImagePos()
{
	m_nObjectType = 0;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);

	m_nPenWidth = 1;
	m_crPen = RGB(255, 200, 0);
	//m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);
	m_nType = 0;
	m_nSide = 14;
	m_rtTop.SetRect(0, 0, 0, 0), m_rtBottom.SetRect(0, 0, 0, 0), m_rtLeft.SetRect(0, 0, 0, 0), m_rtRight.SetRect(0, 0, 0, 0);
	m_fFontHeight = m_nSide;
	m_pFont = NULL;
	//m_strTop = L"[H]";
	//m_strLeft = L"[L]";
	//m_strBottom = L"[F]";
	//m_strRight = L"[R]";
}

CAImagePos::~CAImagePos()
{
}


// CAImagePos 멤버 함수

void CAImagePos::Draw(CPaintDC* pDC, CRect rtClient)
{
	CFont* poldfont = NULL;

	CalDrawPosition(rtClient);

	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);

	m_pOldPen = pDC->SelectObject(&m_Pen);
	//if (m_pFont != NULL)
	//	poldfont = pDC->SelectObject(m_pFont);
	poldfont = pDC->SelectObject(&m_Font);

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crPen);

	pDC->SetTextAlign(TA_LEFT | TA_TOP);
	pDC->TextOutW(m_rtTop.left, m_rtTop.top, m_strTop);

	pDC->TextOutW(m_rtBottom.left, m_rtBottom.top, m_strBottom);

	pDC->TextOutW(m_rtRight.left, m_rtRight.top, m_strRight);

	pDC->SetTextAlign(TA_RIGHT | TA_TOP);
	pDC->TextOutW(m_rtLeft.left, m_rtLeft.top, m_strLeft);

	pDC->SelectObject(m_pOldPen);
	//if (m_pFont != NULL)
	pDC->SelectObject(poldfont);

	m_Pen.DeleteObject();
	m_Font.DeleteObject();
}
void CAImagePos::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CFont* poldfont = NULL;

	CalDrawPrintPosition(rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);

	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);

	m_pOldPen = pDC->SelectObject(&m_Pen);

	//	if (m_pFont != NULL)
	//		poldfont = pDC->SelectObject(m_pFont);
	poldfont = pDC->SelectObject(&m_Font);

	pDC->SetTextAlign(TA_LEFT | TA_TOP);
	pDC->TextOutW(m_rtTop.left, m_rtTop.top, m_strTop);

	pDC->TextOutW(m_rtBottom.left, m_rtBottom.top, m_strBottom);

	pDC->TextOutW(m_rtRight.left, m_rtRight.top, m_strRight);

	pDC->SetTextAlign(TA_RIGHT | TA_TOP);
	pDC->TextOutW(m_rtLeft.left, m_rtLeft.top, m_strLeft);

	pDC->SelectObject(m_pOldPen);
	//	if (m_pFont != NULL)
	pDC->SelectObject(poldfont);
	m_Pen.DeleteObject();
	m_Font.DeleteObject();
}

void CAImagePos::DrawImagePos(CClientDC* pDC)
{


}

void CAImagePos::DrawImagePosPrint(CClientDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{

}

void CAImagePos::CalDrawPosition(CRect rtClient)
{
	CPoint ptTopCenter, ptBottomCenter, ptLeftCenter, ptRightCenter;
	int nHalfSide = m_nSide / 2;
	rtClient.DeflateRect(m_nSide, m_nSide, m_nSide, m_nSide);

	ptTopCenter.x = rtClient.left + (rtClient.Width() / 2);
	ptTopCenter.y = rtClient.top;

	ptBottomCenter.x = rtClient.left + (rtClient.Width() / 2);
	ptBottomCenter.y = rtClient.bottom;

	ptLeftCenter.x = rtClient.left - (m_nSide * 1);
	ptLeftCenter.y = rtClient.top + (rtClient.Height() / 2);

	ptRightCenter.x = rtClient.right + (m_nSide * 1);
	ptRightCenter.y = rtClient.top + (rtClient.Height() / 2);

	m_rtTop.left = ptTopCenter.x - nHalfSide;
	m_rtTop.top = ptTopCenter.y - nHalfSide;
	m_rtTop.right = ptTopCenter.x + nHalfSide;
	m_rtTop.bottom = ptTopCenter.y + nHalfSide;

	m_rtBottom.left = ptBottomCenter.x - nHalfSide;
	m_rtBottom.top = ptBottomCenter.y - nHalfSide;
	m_rtBottom.right = ptBottomCenter.x + nHalfSide;
	m_rtBottom.bottom = ptBottomCenter.y + nHalfSide;

	m_rtLeft.left = ptLeftCenter.x + nHalfSide;
	m_rtLeft.top = ptLeftCenter.y - nHalfSide;
	m_rtLeft.right = ptLeftCenter.x + nHalfSide;
	m_rtLeft.bottom = ptLeftCenter.y + nHalfSide;

	m_rtRight.left = ptRightCenter.x - nHalfSide;
	m_rtRight.top = ptRightCenter.y - nHalfSide;
	m_rtRight.right = ptRightCenter.x + nHalfSide;
	m_rtRight.bottom = ptRightCenter.y + nHalfSide;

	m_fFontHeight = m_nSide;
	//if (m_pFont != NULL)
	//	m_pFont->DeleteObject();
	m_Font.DeleteObject();
	if (rtClient.Width() < rtClient.Height())
	{
		m_fFontHeight *= 0.9;
	}
	//if (m_pFont != NULL)
	//{
	//	m_pFont->CreateFont(m_fFontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	//}
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	SetPosition();
}

void CAImagePos::CalDrawPrintPosition(CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CPoint ptTopCenter, ptBottomCenter, ptLeftCenter, ptRightCenter;
	int nHalfSide = m_nSide / 2;
	rtClient.DeflateRect(m_nSide, m_nSide, m_nSide, m_nSide);

	ptTopCenter.x = rtClient.left + (rtClient.Width() / 2);
	ptTopCenter.y = rtClient.top;

	ptBottomCenter.x = rtClient.left + (rtClient.Width() / 2);
	ptBottomCenter.y = rtClient.bottom;

	ptLeftCenter.x = rtClient.left;
	ptLeftCenter.y = rtClient.top + (rtClient.Height() / 2);

	ptRightCenter.x = rtClient.right;
	ptRightCenter.y = rtClient.top + (rtClient.Height() / 2);

	m_rtTop.left = ptTopCenter.x - nHalfSide;
	m_rtTop.top = ptTopCenter.y + nHalfSide;
	m_rtTop.right = ptTopCenter.x + nHalfSide;
	m_rtTop.bottom = ptTopCenter.y - nHalfSide;

	m_rtBottom.left = ptBottomCenter.x - nHalfSide;
	m_rtBottom.top = ptBottomCenter.y + nHalfSide;
	m_rtBottom.right = ptBottomCenter.x + nHalfSide;
	m_rtBottom.bottom = ptBottomCenter.y - nHalfSide;

	m_rtLeft.left = ptLeftCenter.x - nHalfSide;
	m_rtLeft.top = ptLeftCenter.y + nHalfSide;
	m_rtLeft.right = ptLeftCenter.x + nHalfSide;
	m_rtLeft.bottom = ptLeftCenter.y - nHalfSide;

	m_rtRight.left = ptRightCenter.x - nHalfSide;
	m_rtRight.top = ptRightCenter.y + nHalfSide;
	m_rtRight.right = ptRightCenter.x + nHalfSide;
	m_rtRight.bottom = ptRightCenter.y - nHalfSide;

	SetPosition();
}
void CAImagePos::InitialPos()
{
	if (m_strOriRight.GetLength() > 0 && m_strOriBottom.GetLength() > 0)
	{
		m_strRight = m_strOriRight;
		m_strBottom = m_strOriBottom;
		m_strLeft = GetAgainstPos(m_strOriRight);;
		m_strTop = GetAgainstPos(m_strOriBottom);
	}
}

void CAImagePos::SetPosition()
{
	InitialPos();
	if (m_bFlip)
	{
		CString strTemp;
		strTemp = m_strTop;
		m_strTop = m_strBottom;
		m_strBottom = strTemp;

	}
	if (m_bReverse)
	{
		CString strTemp;
		strTemp = m_strRight;
		m_strRight = m_strLeft;
		m_strLeft = strTemp;
	}
	if (m_nRotateAngle>0)
	{
		if (m_nRotateAngle == 90)
		{
			RotatePos();
		}
		else if (m_nRotateAngle == 180)
		{
			RotatePos();
			RotatePos();
		}
		else if (m_nRotateAngle == 270)
		{
			RotatePos();
			RotatePos();
			RotatePos();
		}
	}
}

CString CAImagePos::GetAgainstPos(CString strPos)
{
	if (strPos == L"L")
	{
		return L"R";
	}
	else if (strPos == L"R")
	{
		return L"L";
	}
	else if (strPos == L"A")
	{
		return L"P";
	}
	else if (strPos == L"P")
	{
		return L"A";
	}
	else if (strPos == L"H")
	{
		return L"F";
	}
	else if (strPos == L"F")
	{
		return L"H";
	}
	return L"";
}

CString CAImagePos::RotatePos()
{
	CString strTmp1, strTmp2;
	strTmp1 = m_strRight;
	m_strRight = m_strTop;
	strTmp2 = m_strBottom;
	m_strBottom = strTmp1;
	strTmp1 = m_strLeft;
	m_strLeft = strTmp2;
	m_strTop = strTmp1;
	return 0;
}

void CAImagePos::DrawObject(CClientDC* pDC)
{

}

void CAImagePos::DrawLine(CClientDC* pDC)
{
	CPoint pt1 = m_ptRealStart, pt2 = m_ptRealEnd;

	m_ptStart = ApplyCoordinateMsg(pt1);
	m_ptEnd = ApplyCoordinateMsg(pt2);

	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);

	m_pOldPen = pDC->SelectObject(&m_Pen);


	pDC->MoveTo(m_ptStart);
	pDC->LineTo(m_ptEnd);


	DrawGuide((CClientDC*)pDC);

	pDC->SelectObject(m_pOldPen);

	m_Pen.DeleteObject();
}


void CAImagePos::DrawGuide(CClientDC* pDC)
{
}

void CAImagePos::DrawGuideGrip(CClientDC* pDC)
{
}

BOOL CAImagePos::PtInSelectPoint(CPoint ptMouse)
{
	return FALSE;
}

BOOL CAImagePos::PtInSelectObject(CPoint ptMouse)
{
	return FALSE;
}

BOOL CAImagePos::CheckSelection(UINT nFlags, CPoint point)
{
	return FALSE;
}

void CAImagePos::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CAImagePos::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
	m_Text.SetPtBase(ptEnd);
};

CPoint CAImagePos::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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

	return ptReturn;
}

CPoint CAImagePos::RewindCoordinate(CPoint point, BOOL bCurrent)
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

void CAImagePos::SetCoordinateJob()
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

void CAImagePos::KeepOldPoint()
{

}

void CAImagePos::SetCoordinateMsg(CCoordinateMsg msg)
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