// StitchingObject.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingObject.h"
#include "UniImage.h"
#include "ImageObject.h"
#include "ObjectContent.h"

// CStitchingObject

CStitchingObject::CStitchingObject()
{
	m_pIO = NULL;
	m_ptMove.x = 0;
	m_ptMove.y = 0;
	m_rtTarget = CRect(0, 0, 0, 0);
	m_dZoomRate = 1.0;
	m_dZoomClient = 1.0;
	m_nIndex = 0;
	m_dMax = 0.0;
	m_dRatio = 0.0;
}

CStitchingObject::~CStitchingObject()
{
	m_matColor.release();
}


// CStitchingObject 멤버 함수
BOOL CStitchingObject::SetImageObject(CImageObject* pIO)
{
	if (pIO != NULL)
	{
		m_pIO = pIO;
		return TRUE;
	}
	return FALSE;
}

CRect CStitchingObject::CalDrawRect(CRect rtClient)
{
	double dWidth = 0, dHeight = 0, dRealWidth = 0, dRealHeight = 0, dRealTotalHeight = 0;
	double dZoomRate = 0.0, dZoomWidth = 0.0, dZoomHeight = 0.0, dZoomRateX = 0.0, dZoomRateY = 0.0;

	dWidth = rtClient.Width();
	dHeight = rtClient.Height();

	dRealWidth = m_pIO->m_pUniImage->m_nOriWidth;
	dRealHeight = m_pIO->m_pUniImage->m_nOriHeight;

	//Total Height is longer than width
	dZoomRateY = dHeight / dRealHeight;
	dZoomRateX = dWidth / dRealWidth;
	dZoomRateY > dZoomRateX ? dZoomRate = dZoomRateX : dZoomRate = dZoomRateY;

	dZoomWidth = dRealWidth * dZoomRate;
	dZoomHeight = dRealHeight * dZoomRate;


	int nLeft = 0;
	if (dZoomRate == dZoomRateX) // x is smaller, nLeft is y
	{
		nLeft = (rtClient.Height() - dZoomHeight) / 2;

		m_rtDisplay.top = nLeft;
		m_rtDisplay.left = 0;
		m_rtDisplay.right = rtClient.Width();
		m_rtDisplay.bottom = nLeft+ dZoomHeight;
	}
	else // nLeft is x
	{
		nLeft = (rtClient.Width() - dZoomWidth) / 2;

		m_rtDisplay.top = 0;
		m_rtDisplay.left = nLeft;
		m_rtDisplay.right = nLeft + dZoomWidth;
		m_rtDisplay.bottom = rtClient.Height();
	}
	return m_rtDisplay;
}

CRect CStitchingObject::CalDrawRect(CRect rtClient, int nIndex, int nTotal)
{
	double dWidth = 0, dHeight = 0, dRealWidth=0, dRealHeight=0, dRealTotalHeight = 0;
	double dZoomRate=0.0, dZoomWidth = 0.0, dZoomHeight = 0.0, dZoomRateX = 0.0, dZoomRateY = 0.0;

	dWidth = rtClient.Width();
	dHeight = rtClient.Height();

	dRealWidth = m_pIO->m_pUniImage->m_nOriWidth;
	dRealHeight = m_pIO->m_pUniImage->m_nOriHeight;
	dRealTotalHeight = dRealHeight * nTotal;

	//Total Height is longer than width
	dZoomRateY = dHeight / dRealTotalHeight;
	dZoomRateX = dWidth / dRealWidth;
	dZoomRateY > dZoomRateX ? dZoomRate = dZoomRateX : dZoomRate = dZoomRateY;
	
	dZoomWidth = dRealWidth * dZoomRate;
	dZoomHeight = dRealHeight * dZoomRate;
	
	m_dZoomRate = dZoomRate;

	int nLeft = 0;
	nLeft = (rtClient.Width() - dZoomWidth) / 2;

	m_rtDisplay.top = nIndex * dZoomHeight;
	m_rtDisplay.left = nLeft;
	m_rtDisplay.right = nLeft + dZoomWidth;
	m_rtDisplay.bottom = m_rtDisplay.top + dZoomHeight;

	return m_rtDisplay;
}
CRect CStitchingObject::CalDrawRect(CRect rtClient, int nIndex, int nTotal, double dZoomClient)
{
	double dWidth = 0, dHeight = 0, dRealWidth = 0, dRealHeight = 0, dRealTotalHeight = 0;
	double dZoomRate = 0.0, dZoomWidth = 0.0, dZoomHeight = 0.0, dZoomRateX = 0.0, dZoomRateY = 0.0;

	dWidth = rtClient.Width() * dZoomClient;
	dHeight = rtClient.Height() * dZoomClient;

	dRealWidth = m_pIO->m_pUniImage->m_nOriWidth;
	dRealHeight = m_pIO->m_pUniImage->m_nOriHeight;
	dRealTotalHeight = dRealHeight * nTotal;

	//Total Height is longer than width
	dZoomRateY = dHeight / dRealTotalHeight;
	dZoomRateX = dWidth / dRealWidth;
	dZoomRateY > dZoomRateX ? dZoomRate = dZoomRateX : dZoomRate = dZoomRateY;

	dZoomWidth = dRealWidth * dZoomRate;
	dZoomHeight = dRealHeight * dZoomRate;

	m_dZoomRate = dZoomRate;

	int nLeft = 0;
	nLeft = ((rtClient.Width() * dZoomClient) - dZoomWidth) / 2;

	m_rtDisplay.top = nIndex * dZoomHeight;
	m_rtDisplay.left = nLeft;
	m_rtDisplay.right = nLeft + dZoomWidth;
	m_rtDisplay.bottom = m_rtDisplay.top + dZoomHeight;
	
	m_dZoomClient = dZoomClient;

	return m_rtDisplay;
}

CRect CStitchingObject::CalDrawRect(CRect rtClient, int nIndex, int nTotal, double dZoomClient, double dZoomUser)
{
	double dWidth = 0, dHeight = 0, dRealWidth = 0, dRealHeight = 0, dRealTotalHeight = 0;
	double dZoomRate = 0.0, dZoomWidth = 0.0, dZoomHeight = 0.0, dZoomRateX = 0.0, dZoomRateY = 0.0;

	dWidth = rtClient.Width() * dZoomClient;
	dHeight = rtClient.Height() * dZoomClient;

	dRealWidth = m_pIO->m_pUniImage->m_nOriWidth;
	dRealHeight = m_pIO->m_pUniImage->m_nOriHeight;
	dRealTotalHeight = dRealHeight * nTotal;

	//Total Height is longer than width
	dZoomRateY = dHeight / dRealTotalHeight;
	dZoomRateX = dWidth / dRealWidth;
	dZoomRateY > dZoomRateX ? dZoomRate = dZoomRateX : dZoomRate = dZoomRateY;

	dZoomWidth = dRealWidth * dZoomRate;
	dZoomHeight = dRealHeight * dZoomRate;

	m_dZoomRate = dZoomRate;

	int nLeft = 0;
	nLeft = ((rtClient.Width() * dZoomClient) - dZoomWidth) / 2;

	m_rtDisplay.top = nIndex * dZoomHeight;
	m_rtDisplay.left = nLeft;
	m_rtDisplay.right = nLeft + dZoomWidth;
	m_rtDisplay.bottom = m_rtDisplay.top + dZoomHeight;

	m_dZoomClient = dZoomClient;
	//////////////////////////////////////////////////////////////////////////
	dZoomWidth = dZoomWidth * dZoomUser;
	dZoomHeight = dZoomHeight * dZoomUser;

	m_rtDisplayFit.top = nIndex * dZoomHeight;
	m_rtDisplayFit.left = 0;
	m_rtDisplayFit.right = dZoomWidth;
	m_rtDisplayFit.bottom = m_rtDisplay.top + dZoomHeight;

	m_rtDisplayTotal.left = 0;
	m_rtDisplayTotal.top = 0;
	m_rtDisplayTotal.right = dZoomWidth;
	m_rtDisplayTotal.bottom = dZoomHeight * 3;

	return m_rtDisplay;
}

void CStitchingObject::Clean()
{
	if (m_pIO != NULL)
	{
		m_pIO->Clean();
	}
}

void CStitchingObject::MoveImage(int nMoveX, int nMoveY)
{
	m_ptMove.x = nMoveX;
	m_ptMove.y = nMoveY;
}

int CStitchingObject::GetZoomedMoveX()
{
	int nReturn = m_ptMove.x * m_dZoomRate;
	return nReturn;
}
int CStitchingObject::GetZoomedMoveY()
{
	int nReturn = m_ptMove.y * m_dZoomRate;
	return nReturn;
}

void CStitchingObject::WindowLevel(CPoint point)
{
	m_pIO->m_pUniImage->WindowLevel(point);
}

void CStitchingObject::WindowLevelSpeed(CPoint point)
{
	m_pIO->m_pUniImage->WindowLevelSpeed(point, 400);
}

void CStitchingObject::ExtractLaplacianSrc(cv::Rect rt)
{
	if (m_matColor.rows > 0 && m_matColor.cols > 0)
	{
		m_matLaplacianSrc.release();

		Mat subImage = m_matColor(rt);

		subImage.copyTo(m_matLaplacianSrc);

	}
}

void CStitchingObject::CreateMatColorFromRaw()
{
	m_matColor.release();
	m_matColor = Mat(m_pIO->m_pUniImage->m_matRaw.rows, m_pIO->m_pUniImage->m_matRaw.cols, CV_8UC3);
	m_matColor *= 0;
}