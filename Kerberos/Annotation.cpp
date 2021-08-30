// Annotation.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "Annotation.h"


// CAnnotation

CAnnotation::CAnnotation()
{
	m_nSelectionType = SELECT_NONE;
	m_rtGuide = CRect(0, 0, 0, 0);
	m_crGuide = RGB(100, 100, 100);
	m_nGuideThickness = 1;
	m_nGripRadius = 1;
	m_rtGrip[0] = { 0,0,0, 0};
	m_rtGrip[1] = { 0,0,0, 0 };
	m_rtGrip[2] = { 0,0,0, 0 };
	m_rtGrip[3] = { 0,0,0, 0 };
	m_crGrip = RGB(100, 100, 100);
	m_bDrawGuide = FALSE;
	m_bSelect = FALSE;

	m_nRotateAngle = 0;
	m_nZoomDiffX = 0, m_nZoomDiffY = 0;
	m_fDisplayRate = 1.0;
	m_fZoomRate = 1.0;
	m_bFlip = FALSE;
	m_bReverse = FALSE;
	m_fPanMoveX = 0.0;
	m_fPanMoveY = 0.0;
	m_ptImageCenter = CPoint(0, 0);
	m_rtDisplay = CRect(0, 0, 0, 0);
	m_nZDiffX = 0; // for back to rtDisplay
	m_nZDiffY = 0; // for back to rtDisplay
	m_fPixelSpacingX = 1.0;
	m_fPixelSpacingY = 1.0;
	m_rtClient.SetRect(0, 0, 0, 0);
	m_rtOldDisplay.SetRect(0, 0, 0, 0);
	m_bMouseMove = FALSE;
	m_bDrawGripRect = FALSE;
	m_nWindowWidth = 0;
	m_nWindowLevel = 0;
	m_nObjectType = 0;
	m_pUniImage = NULL;
	m_ptDisplay = CPoint(0, 0);
	m_ptRealDisplay = CPoint(0, 0);
	m_bLocationCorrect = FALSE;

	m_bFitRotate = FALSE;
	m_nFitOffsetX = 0;
	m_nFitOffsetY = 0;
	m_nPermanentRotate = 0;
}

CAnnotation::~CAnnotation()
{
}


// CAnnotation 멤버 함수

// CAnnotation member functions
void CAnnotation::Draw(CPaintDC* pDC, CRect rtClient)
{

}

void CAnnotation::DrawObject(CClientDC* pDC)
{

}

void CAnnotation::DrawGuide(CClientDC* pDC)
{
	CPen pen, *pOldPen = NULL;
	pen.CreatePen(PS_SOLID, m_nGuideThickness, m_crGuide);
	pOldPen = pDC->SelectObject(&pen);
	pDC->Rectangle(&m_rtGuide);
	pDC->SelectObject(pOldPen);
}

void CAnnotation::DrawGuideGrip(CClientDC* pDC)
{
	CPen pen, *pOldPen = NULL;
	pen.CreatePen(PS_SOLID, m_nGuideThickness, m_crGrip);
	pOldPen = pDC->SelectObject(&pen);
	for (int i = 0; i < 4; i++)
	{
		pDC->Rectangle(&m_rtGrip[i]);
	}
	pDC->SelectObject(pOldPen);
}

BOOL CAnnotation::PtInSelectPoint(CPoint ptMouse)
{
	return FALSE;
}

BOOL CAnnotation::PtInSelectObject(CPoint ptMouse)
{
	return FALSE;
}

void CAnnotation::SwapTwoPoint(CPoint& ptPointA, CPoint& ptPointB)
{
	CPoint ptTemp;
	ptTemp.SetPoint(0, 0);
	ptTemp.SetPoint(ptPointA.x, ptPointA.y);
	ptPointA.SetPoint(ptPointB.x, ptPointB.y);
	ptPointB.SetPoint(ptTemp.x, ptTemp.y);
}

void CAnnotation::SwapTwoRect(CRect& rtRectA, CRect& rtRectB)
{
	CRect rtTemp;
	rtTemp = rtRectA;
	rtRectA = rtRectB;
	rtRectB = rtTemp;
}

BOOL CAnnotation::CheckSelection(UINT nFlags, CPoint point)
{
	return TRUE;
}

void CAnnotation::SetCoordinateMsg(CCoordinateMsg msg)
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

CPoint	CAnnotation::RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle)
{
	CPoint ptRotate(0, 0);

	fAngle = fAngle * PI / 180;
	double s = sin(fAngle);
	double c = cos(fAngle);

	// translate point back to origin:
	ptTarget.x -= ptCenter.x;
	ptTarget.y -= ptCenter.y;

	// rotate point
	double xnew = (double)ptTarget.x * c - (double)ptTarget.y * s;
	double ynew = (double)ptTarget.x * s + (double)ptTarget.y * c;

	// translate point back:
	ptTarget.x = round(xnew + ptCenter.x);
	ptTarget.y = round(ynew + ptCenter.y);

	return ptRotate = ptTarget;
}

CPoint CAnnotation::Flip(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = point.x;
	ptReturn.y = center.y + (center.y - point.y);
	return ptReturn;
}

CPoint CAnnotation::Reverse(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = center.x + (center.x - point.x);
	ptReturn.y = point.y;
	return ptReturn;
}


CPoint CAnnotation::ApplyCoordinateMsg(CPoint point, BOOL bCurrent)
{
	CPoint ptReturn(0, 0);


	return ptReturn;
}

CPoint CAnnotation::RewindCoordinate(CPoint point, BOOL bCurrent)
{
	CPoint ptReturn(0, 0);
	return ptReturn;
}

void CAnnotation::SetCoordinateJob()
{

}

void CAnnotation::SetDrawGripRect(BOOL bSet)
{
	m_bDrawGripRect = bSet;
}

void CAnnotation::KeepOldPoint()
{

}

void CAnnotation::DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{

}

void CAnnotation::DrawPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient)
{

}