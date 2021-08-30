// ARuler.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ARuler.h"


// CARuler




CARuler::CARuler()
{
	m_nObjectType = 0;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);

	m_nPenWidth = 1;
	m_crPen = RGB(210, 210, 210);
	//m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);

	//	m_Text.SetFont(L"Arial", RGB(255, 255, 255), 130);
	//	m_Text.ApplyFont();
	m_nGap = 15;
	m_nTickLength = 10;

	m_fRealPixelNumX = 0;
	m_fRealPixelNumY = 0;

	nTick = 0;
	m_pFont = NULL;
}

CARuler::~CARuler()
{
}




// CARuler 메시지 처리기입니다.


void CARuler::Draw(CPaintDC* pDC, CRect rtClient)
{
	CFont* poldfont = NULL;

	CalTickAndGap(rtClient);

	CalDrawPosition(rtClient);

	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);

	m_pOldPen = pDC->SelectObject(&m_Pen);
	//if (m_pFont != NULL)
	//	poldfont = pDC->SelectObject(m_pFont);
	poldfont = pDC->SelectObject(&m_Font);



	DrawRuler((CClientDC*)pDC);

	CPoint ptText(m_ptEnd);

	ptText.x += 0;
	ptText.y += 0;

	//	m_Text.SetTextPos(ptText);
	//	m_Text.SetTextPos(ptText);

	CString strTextStart, strTextEnd;
	if (m_fPixelSpacingX != 0 && m_fPixelSpacingY != 0)
	{
		strTextStart.Format(L"%d cm", nTick);
	}
	else
	{
		strTextStart.Format(L"%d PT", nTick * 100);
	}
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crPen);
	pDC->SetTextAlign(TA_RIGHT | TA_TOP);
	pDC->TextOutW(ptText.x, ptText.y, strTextStart);

	//	m_Text.SetText(strTextStart);

	//	m_Text.m_nPos = 0; // left

	//	m_Text.Draw(pDC);

	pDC->SelectObject(m_pOldPen);
	//if (m_pFont != NULL)
	pDC->SelectObject(poldfont);

	m_Pen.DeleteObject();
	m_Font.DeleteObject();
}
void CARuler::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CFont* poldfont = NULL;

	CRect rtViewClient = rtClient;

	rtViewClient.left = (float)rtClient.left * fDisplayRateX;
	rtViewClient.top = (float)rtClient.top * fDisplayRateY;
	rtViewClient.right = (float)rtClient.right * fDisplayRateX;
	rtViewClient.bottom = (float)rtClient.bottom * fDisplayRateY;

	CalTickAndGap(rtClient);

	CalDrawPrintPosition(rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);

	m_Pen.CreatePen(PS_SOLID, m_nPenWidth, m_crPen);

	m_pOldPen = pDC->SelectObject(&m_Pen);
	//if (m_pFont != NULL)
	//	poldfont = pDC->SelectObject(m_pFont);
	poldfont = pDC->SelectObject(&m_Font);

	DrawRulerPrint((CClientDC*)pDC, rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);

	CPoint ptText(m_ptEnd);

	ptText.x += 0;
	ptText.y += 0;

	//	m_Text.SetTextPos(ptText);
	//	m_Text.SetTextPos(ptText);

	CString strTextStart, strTextEnd;
	if (m_fPixelSpacingX != 0 && m_fPixelSpacingY != 0)
	{
		strTextStart.Format(L"%d cm", nTick);
	}
	else
	{
		strTextStart.Format(L"%d PT", nTick * 100);
	}
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crPen);
	pDC->SetTextAlign(TA_RIGHT | TA_TOP);
	pDC->TextOutW(ptText.x, ptText.y, strTextStart);

	//	m_Text.SetText(strTextStart);

	//	m_Text.m_nPos = 0; // left

	//	m_Text.Draw(pDC);

	pDC->SelectObject(m_pOldPen);
	//	if (m_pFont != NULL)
	pDC->SelectObject(poldfont);

	m_Pen.DeleteObject();
	m_Font.DeleteObject();
}
void CARuler::DrawRuler(CClientDC* pDC)
{
	CPoint ptTickStart(0, 0), ptTickEnd(0, 0);
	float fTickStartX = 0, fTickStartY = 0, fTickEndX = 0, fTickEndY = 0;

	// Draw ruler tick
	fTickStartX = m_ptStart.x - m_nTickLength;
	fTickStartY = m_ptStart.y;

	fTickEndX = m_ptStart.x;
	fTickEndY = m_ptStart.y;

	for (int i = 0; i <= nTick; i++)
	{
		ptTickStart.x = fTickStartX;
		ptTickStart.y = fTickStartY;
		ptTickEnd.x = fTickEndX;
		ptTickEnd.y = fTickEndY;

		pDC->MoveTo(ptTickStart);
		pDC->LineTo(ptTickEnd);

		if (i != nTick)
		{
			if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
			{
				fTickStartY += m_fPixelNumY;
				fTickEndY += m_fPixelNumY;
			}
			else
			{
				fTickStartY += m_fPixelNumX;
				fTickEndY += m_fPixelNumX;
			}
		}
	}
	m_ptEnd.y = ptTickEnd.y;
	// Draw ruler line
	pDC->MoveTo(m_ptStart);
	pDC->LineTo(m_ptEnd);
}

void CARuler::DrawRulerPrint(CClientDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CPoint ptTickStart(0, 0), ptTickEnd(0, 0);
	float fTickStartX = 0, fTickStartY = 0, fTickEndX = 0, fTickEndY = 0;

	CPen pen, *oldpen;
	pen.CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
	oldpen = pDC->SelectObject(&pen);

	// Draw ruler tick
	fTickStartX = m_ptStart.x - m_nTickLength;
	fTickStartY = m_ptStart.y;

	fTickEndX = m_ptStart.x;
	fTickEndY = m_ptStart.y;

	for (int i = 0; i <= nTick; i++)
	{
		ptTickStart.x = fTickStartX;
		ptTickStart.y = fTickStartY;
		ptTickEnd.x = fTickEndX;
		ptTickEnd.y = fTickEndY;

		pDC->MoveTo(ptTickStart);
		pDC->LineTo(ptTickEnd);

		if (i != nTick)
		{
			if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
			{
				fTickStartY -= m_fPixelNumY;
				fTickEndY -= m_fPixelNumY;
			}
			else
			{
				fTickStartY -= m_fPixelNumX;
				fTickEndY -= m_fPixelNumX;
			}
		}
	}
	m_ptEnd.y = ptTickEnd.y;
	// Draw ruler line
	pDC->MoveTo(m_ptStart);
	pDC->LineTo(m_ptEnd);

	pDC->SelectObject(oldpen);
}

void CARuler::CalDrawPosition(CRect rtClient)
{
	int nDist = (float)rtClient.Height() / 3.5;
	float fPixelNum = 0, fRatio = 0;
	// Set Basic Position
	// Start X and Y only for line for rule not each tick
	m_ptStart.x = rtClient.right - m_nGap;
	m_ptStart.y = rtClient.top + nDist;
	m_ptEnd.x = rtClient.right - m_nGap;
	m_ptEnd.y = rtClient.bottom - nDist;

	//	m_fZoomRate;		// zoom rate from fit image to image zoommed.
	//	m_fDisplayRate;		// compare between real image and fit image to layout.
	float fRealPixelLen = (m_ptEnd.y - m_ptStart.y) / m_fZoomRate / m_fDisplayRate;

	if (m_fPixelSpacingY != 0 && m_fPixelSpacingX != 0)
	{
		if (m_fPixelSpacingY > 2) m_fPixelSpacingY = 2.0;
		if (m_fPixelSpacingX > 2) m_fPixelSpacingX = 2.0;
		// Cal Tic 10mm  = 1cm
		if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
		{
			// pixel num compare with real size image pixels
			m_fRealPixelNumY = 10 / m_fPixelSpacingY;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumY;

			if (nLeft > (m_fRealPixelNumY / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY) + 1;

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY);

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}


		}
		else
		{
			m_fRealPixelNumX = 10 / m_fPixelSpacingX;
			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumX;

			if (nLeft > (m_fRealPixelNumX / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX) + 1;

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX);

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}


		}
	}
	else
	{
		// 100 Pixel
		if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
		{
			// pixel num compare with real size image pixels
			m_fRealPixelNumY = 100;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumY;

			if (nLeft > (m_fRealPixelNumY / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY) + 1;

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY);

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			fPixelNum *= 0.25;
		}
		else
		{
			m_fRealPixelNumX = 100;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumX;

			if (nLeft > (m_fRealPixelNumX / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX) + 1;

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX);

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			fPixelNum *= 0.25;
		}
	}

	fPixelNum *= 1.5;

	if (fPixelNum < 7) fPixelNum = 7;
	if (fPixelNum > 25) fPixelNum = 25;

	/*m_pFont->DeleteObject();
	m_pFont->CreateFont(fPixelNum, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
	*/
	m_Font.DeleteObject();
	m_Font.CreateFont(fPixelNum, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");
}

void CARuler::CalDrawPrintPosition(CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	int nDist = (float)rtClient.Height() / 3.5;
	float fPixelNum = 0;
	// Set Basic Position
	// Start X and Y only for line for rule not each tick
	m_ptStart.x = rtClient.right - ((float)m_nGap / fDisplayRateX);
	m_ptStart.y = rtClient.top + ((float)nDist);
	m_ptEnd.x = rtClient.right - ((float)m_nGap / fDisplayRateX);
	m_ptEnd.y = rtClient.bottom - ((float)nDist);

	//	m_fZoomRate;		// zoom rate from fit image to image zoommed.
	//	m_fDisplayRate;		// compare between real image and fit image to layout.

	float fRealPixelLen = (m_ptEnd.y - m_ptStart.y) / m_fZoomRate / m_fDisplayRate;

	if (m_fPixelSpacingY != 0 && m_fPixelSpacingX != 0)
	{
		// Cal Tic 10mm  = 1cm
		if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
		{
			// pixel num compare with real size image pixels
			m_fRealPixelNumY = 10 / m_fPixelSpacingY;

			int nLeft = (int)(fRealPixelLen) % (int)m_fRealPixelNumY;

			if (nLeft > (m_fRealPixelNumY / 2))
			{
				nTick = ((int)(fRealPixelLen) / (int)m_fRealPixelNumY) + 1;

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			else
			{
				nTick = ((int)(fRealPixelLen) / (int)m_fRealPixelNumY);

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
		}
		else
		{
			m_fRealPixelNumX = 10 / m_fPixelSpacingX;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumX;

			if (nLeft > (m_fRealPixelNumX / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX) + 1;

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX);

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
		}
	}
	else
	{
		// 100 Pixel
		if (m_nRotateAngle == 0 || m_nRotateAngle == 180)
		{
			// pixel num compare with real size image pixels
			m_fRealPixelNumY = (float)100;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumY;

			if (nLeft > (m_fRealPixelNumY / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY) + 1;

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumY);

				fPixelNum = m_fPixelNumY = (m_fRealPixelNumY * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumY);
			}
			fPixelNum *= 0.25;
		}
		else
		{
			m_fRealPixelNumX = (float)50;

			int nLeft = (int)fRealPixelLen % (int)m_fRealPixelNumX;

			if (nLeft > (m_fRealPixelNumX / 2))
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX) + 1;

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			else
			{
				nTick = ((int)fRealPixelLen / (int)m_fRealPixelNumX);

				fPixelNum = m_fPixelNumX = (m_fRealPixelNumX * m_fZoomRate * m_fDisplayRate);

				m_ptEnd.y = m_ptStart.y + (nTick * m_fPixelNumX);
			}
			fPixelNum *= 0.25;
		}
	}
	m_ptStart.y *= -1;
	m_ptStart.x += szDiff.cx;
	m_ptStart.y -= szDiff.cy;

	m_ptEnd.y *= -1;
	m_ptEnd.x += szDiff.cx;
	m_ptEnd.y -= szDiff.cy;

	fPixelNum *= 1.5;
	if (fPixelNum < 15) fPixelNum = 15;
	if (fPixelNum > 30) fPixelNum = 30;
	/*
	if (m_pFont != NULL)
	{
	m_pFont->DeleteObject();

	m_pFont->CreateFont(fPixelNum, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	}*/
	m_Font.DeleteObject();

	m_Font.CreateFont(fPixelNum, 0, 0, 0, 0, FW_EXTRABOLD, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
}
void CARuler::DrawObject(CClientDC* pDC)
{

}

void CARuler::DrawLine(CClientDC* pDC)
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


void CARuler::DrawGuide(CClientDC* pDC)
{
}

void CARuler::DrawGuideGrip(CClientDC* pDC)
{
}

BOOL CARuler::PtInSelectPoint(CPoint ptMouse)
{
	return FALSE;
}

BOOL CARuler::PtInSelectObject(CPoint ptMouse)
{
	return FALSE;
}

BOOL CARuler::CheckSelection(UINT nFlags, CPoint point)
{
	return FALSE;
}

void CARuler::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CARuler::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
	m_Text.SetPtBase(ptEnd);
};

CPoint CARuler::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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

CPoint CARuler::RewindCoordinate(CPoint point, BOOL bCurrent)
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

void CARuler::SetCoordinateJob()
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

void CARuler::KeepOldPoint()
{

}
void CARuler::CalTickAndGap(CRect rtClient)
{
	int nTickMax = 10, nTickMin = 2, nGapMax = 10, nGapMin = 5;

	m_nTickLength = rtClient.Width() / 35;
	if (m_nTickLength > nTickMax)
	{
		m_nTickLength = nTickMax;
	}
	if (m_nTickLength < nTickMin)
	{
		m_nTickLength = nTickMin;
	}

	m_nGap = rtClient.Width() / 30;
	if (m_nGap > nGapMax)
	{
		m_nGap = nGapMax;
	}
	if (m_nGap < nGapMin)
	{
		m_nGap = nGapMin;
	}
}

void CARuler::SetCoordinateMsg(CCoordinateMsg msg)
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