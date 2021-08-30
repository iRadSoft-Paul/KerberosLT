// ADemographicInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ADemographicInfo.h"
#include "UniDataBox.h"


// CADemographicInfo

//IMPLEMENT_DYNAMIC(CADemographicInfo, CObject)

CADemographicInfo::CADemographicInfo()
{
	m_nObjectType = 0;
	m_ptStart.SetPoint(0, 0);
	m_ptEnd.SetPoint(0, 0);
	m_ptRealStart.SetPoint(0, 0);
	m_ptRealEnd.SetPoint(0, 0);

	m_nPenWidth = 1;
	m_crPen = RGB(210, 210, 210);
	m_pOldPen = NULL;
	m_nDiffX = 0, m_nDiffY = 0;
	m_ptObMoveStart = CPoint(0, 0);
	m_ptObMoveEnd = CPoint(0, 0);
	m_pFont = NULL;
	//m_Font.CreatePointFont(150, L"Arial");
	//m_pFont->CreatePointFont(150, L"Arial");


	m_fFontWidth = 30;
	m_fFontHeight = 25;
	m_pZoom = new CDemographicElement;
	m_pWWidth = new CDemographicElement;
	m_pWLevel = new CDemographicElement;
	m_DemoEleList.AddTail(m_pZoom);
	m_DemoEleList.AddTail(m_pWWidth);
	m_DemoEleList.AddTail(m_pWLevel);

	m_nDemographicFontHeightMax = 35;
	m_nDemographicFontHeightMin = 5;
}

CADemographicInfo::~CADemographicInfo()
{
	Reset();
}

void CADemographicInfo::Reset()
{
	POSITION pos = NULL;
	pos = m_DemoEleList.GetHeadPosition();
	while (pos)
	{
		CDemographicElement* pDemoEle = (CDemographicElement*)m_DemoEleList.GetNext(pos);
		pDemoEle->Clean();
		delete  pDemoEle;
	}
	m_DemoEleList.RemoveAll();
}

// CADemographicInfo member functions
// CARuler


// CARuler member functions


// CAMeasure member functions

void CADemographicInfo::Draw(CPaintDC* pDC, CRect rtClient)
{
	CFont* poldfont = NULL;
	CPoint ptText(0, 0);
	CBrush brush, *oldbrush = NULL;
	CPen pen, *oldpen = NULL;
	pen.CreatePen(PS_SOLID, 1, m_crPen);
	brush.CreateStockObject(NULL_BRUSH);

	CalDEleLayout(rtClient);

	oldbrush = pDC->SelectObject(&brush);
	oldpen = pDC->SelectObject(&pen);
	poldfont = pDC->SelectObject(&m_Font);
	//if (m_pFont != NULL)
	//	poldfont = pDC->SelectObject(m_pFont);


	// line position check routine
	/*
	for (int i = 0; i < 20; i++)
	{
	for (int j = 0; j < 5; j++)
	{
	pDC->Rectangle(m_rtDEle[i][j]);
	}
	}
	*/
	SetData();
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crPen);


	POSITION pos = NULL;
	pos = m_DemoEleList.GetHeadPosition();

	CString strValue;

	while (pos)
	{
		CDemographicElement* pDemoEle = (CDemographicElement*)m_DemoEleList.GetNext(pos);
		int nRow = pDemoEle->GetRowCol().x;
		int nCol = pDemoEle->GetRowCol().y;
		if (nCol == 0 || nCol == 1)
		{
			ptText.x = m_rtDEle[nRow][nCol].left;
			ptText.y = m_rtDEle[nRow][nCol].top + m_rtDEle[nRow][nCol].Height() / 10;
			pDC->SetTextAlign(TA_LEFT | TA_TOP);

			strValue = pDemoEle->GetValue();

			//if (strValue.IsEmpty())
			//{
			//	pDC->TextOutW(ptText.x, ptText.y, L"EMPTY VALUE");
			//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"EMPTY VALUE");
			//}
			//else
			{
				pDC->TextOutW(ptText.x, ptText.y, strValue);
				//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, pDemoEle->GetValue());
			}

		}
		else if (nCol == 3 || nCol == 4)
		{
			ptText.x = m_rtDEle[nRow][nCol].right - 10;
			ptText.y = m_rtDEle[nRow][nCol].top + m_rtDEle[nRow][nCol].Height() / 10;

			pDC->SetTextAlign(TA_RIGHT | TA_TOP);
			strValue = pDemoEle->GetValue();

			//if (strValue.IsEmpty())
			//{
			//	pDC->TextOutW(ptText.x, ptText.y, L"EMPTY VALUE");
			//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"EMPTY VALUE");
			//}
			//else
			{
				pDC->TextOutW(ptText.x, ptText.y, pDemoEle->GetValue());
				//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, pDemoEle->GetValue());
			}

		}
	}


	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldbrush);
	//if (m_pFont != NULL)
	pDC->SelectObject(poldfont);
	m_Font.DeleteObject();
}

void CADemographicInfo::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CFont* poldfont = NULL;
	CPoint ptText(0, 0);
	CBrush brush, *oldbrush = NULL;
	CPen pen, *oldpen = NULL;
	pen.CreatePen(PS_SOLID, 1, m_crPen);
	brush.CreateStockObject(NULL_BRUSH);

	CalDEleLayout(rtClient);

	oldbrush = pDC->SelectObject(&brush);
	oldpen = pDC->SelectObject(&pen);
	poldfont = pDC->SelectObject(&m_Font);
	//if (m_pFont != NULL)
	//	poldfont = pDC->SelectObject(m_pFont);

	SetData();

	pDC->SetBkMode(TRANSPARENT);
	pDC->SetTextColor(m_crPen);

	POSITION pos = NULL;
	pos = m_DemoEleList.GetHeadPosition();
	CString strValue;
	while (pos)
	{
		CDemographicElement* pDemoEle = (CDemographicElement*)m_DemoEleList.GetNext(pos);
		int nRow = pDemoEle->GetRowCol().x;
		int nCol = pDemoEle->GetRowCol().y;
		if (nCol == 0 || nCol == 1)
		{
			ptText.x = m_rtDEle[nRow][nCol].left;
			ptText.y = m_rtDEle[nRow][nCol].top + m_rtDEle[nRow][nCol].Height() / 10;

			ptText.y *= -1;

			ptText.x += szDiff.cx;
			ptText.y -= szDiff.cy;

			pDC->SetTextAlign(TA_LEFT | TA_TOP);

			pDC->TextOutW(ptText.x, ptText.y, pDemoEle->GetValue());
		}
		else if (nCol == 3 || nCol == 4)
		{
			ptText.x = m_rtDEle[nRow][nCol].right - 10;
			ptText.y = m_rtDEle[nRow][nCol].top + m_rtDEle[nRow][nCol].Height() / 10;

			ptText.y *= -1;

			ptText.x += szDiff.cx;
			ptText.y -= szDiff.cy;

			pDC->SetTextAlign(TA_RIGHT | TA_TOP);

			pDC->TextOutW(ptText.x, ptText.y, pDemoEle->GetValue());
		}
	}
	pDC->SelectObject(oldpen);
	pDC->SelectObject(oldbrush);
	//if (m_pFont != NULL)
	pDC->SelectObject(poldfont);
	m_Font.DeleteObject();
}

void CADemographicInfo::SetData()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	// FIXED VALUE
	CString strZoom, strWindowWidth, strWindowLevel;
	strZoom.Format(L"ZOOM : %.02f %%", m_fZoomRate * m_fDisplayRate * 100);
	strWindowWidth.Format(L"W-WIDTH: %d", m_nWindowWidth);
	strWindowLevel.Format(L"W-LEVEL: %d", m_nWindowLevel);

	m_pZoom->SetRowCol(17, 4);
	m_pZoom->SetValue(strZoom);
	m_pWWidth->SetRowCol(18, 4);
	m_pWWidth->SetValue(strWindowWidth);
	m_pWLevel->SetRowCol(19, 4);
	m_pWLevel->SetValue(strWindowLevel);

}

void CADemographicInfo::CalDEleLayout(CRect rtClient)
{
	int nIndex = 0, nEmpty = 0;
	//m_LayoutManager.RecalLayoutDemographic(rtClient, 20, 5);

	if (rtClient.Height() > 800)
	{
		nEmpty = rtClient.Height() - 700;
	}
	else if (rtClient.Height() > 500 && rtClient.Height() < 800)
	{
		nEmpty = rtClient.Height() - 550;
	}
	else if (rtClient.Height() > 300 && rtClient.Height() < 500)
	{
		nEmpty = rtClient.Height() / 3;
	}
	else if (rtClient.Height() > 200 && rtClient.Height() < 300)
	{
		nEmpty = rtClient.Height() / 4;
	}
	else if (rtClient.Height() < 200)
	{
		nEmpty = 0;
	}
	m_LayoutManager.RecalLayoutDemographicUpDown(rtClient, 20, 5, nEmpty);
	for (int i = 0; i < 20; i++)
	{
		for (int j = 0; j < 5; j++)
		{
			m_rtDEle[i][j] = m_LayoutManager.GetDemographicRect(nIndex++);
		}
	}
	int nHeight = m_rtDEle[0][0].Height();

	m_fFontHeight = nHeight;
	if (m_fFontHeight < m_nDemographicFontHeightMin) m_fFontHeight = m_nDemographicFontHeightMin;
	if (m_fFontHeight > m_nDemographicFontHeightMax) m_fFontHeight = m_nDemographicFontHeightMax;
	m_Font.DeleteObject();
	//if (m_pFont != NULL)
	//	m_pFont->DeleteObject();

	//	if (rtClient.Width() < rtClient.Height())
	//	{
	//		m_fFontHeight *= 0.7;
	//	}
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	/*if (m_pFont != NULL)
	{
	m_pFont->CreateFont(m_fFontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	}*/
}

BOOL CADemographicInfo::AddTail(CDemographicElement* pDemoEle)
{
	if (pDemoEle != NULL)
	{
		//CString strLog;
		//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start 2 -1:AddTail \n");
		//UniTrace(strLog);
		m_DemoEleList.AddTail(pDemoEle);
	}
	return TRUE;
}

void CADemographicInfo::DrawObject(CClientDC* pDC)
{
}
void CADemographicInfo::DrawGuide(CClientDC* pDC)
{
}
void CADemographicInfo::DrawGuideGrip(CClientDC* pDC)
{
}
BOOL CADemographicInfo::PtInSelectPoint(CPoint ptMouse)
{
	return FALSE;
}
BOOL CADemographicInfo::PtInSelectObject(CPoint ptMouse)
{
	return FALSE;
}
BOOL CADemographicInfo::CheckSelection(UINT nFlags, CPoint point)
{
	return FALSE;
}

void CADemographicInfo::SetPointStart(CPoint ptStart, CPoint ptMove)
{
	m_ptStart = ptStart + ptMove;
}

void CADemographicInfo::SetPointEnd(CPoint ptEnd, CPoint ptMove)
{
	m_ptEnd = ptEnd + ptMove;
	m_Text.SetPtBase(ptEnd);
};

CPoint CADemographicInfo::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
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

CPoint CADemographicInfo::RewindCoordinate(CPoint point, BOOL bCurrent)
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

void CADemographicInfo::SetCoordinateJob()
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

			float fHeightRate = (float)m_rtClient.Height() / (float)m_rtOldClient.Height();
		}
	}
	//TRACE(_T("Set Coordinate Job: %04d, %04d | %04d, %04d\n"), m_ptStart.x, m_ptStart.y, m_ptEnd.x, m_ptEnd.y);
}

void CADemographicInfo::KeepOldPoint()
{

}

void CADemographicInfo::SetCoordinateMsg(CCoordinateMsg msg)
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

}