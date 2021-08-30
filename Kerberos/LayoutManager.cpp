#include "stdafx.h"
#include "LayoutManager.h"


CLayoutManager::CLayoutManager()
{
	m_nImageRow = 2;
	m_nImageCol = 2;

	for (int i = 0; i < IMAGELAYOUT_ROW_MAX*IMAGELAYOUT_COL_MAX; i++)
		m_rtImgLayout[i] = CRect(0, 0, 0, 0);

}

CLayoutManager::~CLayoutManager()
{
}

CRect CLayoutManager::GetImageRect(int nIndex)
{
	//	int nIndex = 0;
	if (nIndex >= 0 && nIndex < IMAGELAYOUT_ROW_MAX*IMAGELAYOUT_COL_MAX)
		return m_rtImgLayout[nIndex];
	else
		return CRect(0, 0, 0, 0);
}
/*
BOOL CLayoutManager::SetImageRect(UINT nRow, UINT nCol, CRect rtRect)
{
if (nRow >= 0 && nRow < IMAGELAYOUT_ROW_MAX && nCol >= 0 && nCol < IMAGELAYOUT_COL_MAX)
{
if (rtRect.Width() > 0 && rtRect.Height() > 0)
{
m_rtImageLayout[nRow][nCol] = rtRect;
return TRUE;
}
}
return FALSE;
}
*/


BOOL CLayoutManager::RecalLayout(CRect rtClient)
{
	UINT nBaseLeft = 0, nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nImageWidth = 0, nImageHeight = 0, nIndex = 0;
	// Thumbnail area and Image area, Thumbnail always left.
	if (rtClient.Width() == 0 || rtClient.Height() == 0) return FALSE;

	// Each Image area
	// row col -->
	// |  1  2  3  4
	// V  5  6  7  8
	//    9 10 11 12

	nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
	m_rtImageRegion.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.bottom);

	nImageWidth = m_rtImageRegion.Width() / m_nImageCol;
	nImageHeight = m_rtImageRegion.Height() / m_nImageRow;
	CRect rtTemp;


	/*for (int nRow = 0; nRow < IMAGELAYOUT_ROW_MAX; nRow++)
	{
	for (int nCol = 0; nCol < IMAGELAYOUT_COL_MAX; nCol++)
	m_rtImageLayout[nRow][nCol].SetRect(0, 0, 0, 0);
	}*/
	for (int i = 0; i < IMAGELAYOUT_ROW_MAX*IMAGELAYOUT_COL_MAX; i++)
	{
		m_rtImgLayout[i].SetRect(0, 0, 0, 0);
	}
	for (int nRow = 0; nRow < m_nImageRow; nRow++)
	{
		nLeft = m_rtImageRegion.left;
		nBaseLeft = m_rtImageRegion.left;
		nTop = m_rtImageRegion.top + (nImageHeight * nRow);
		nBottom = nTop + nImageHeight;
		if (nRow + 1 == m_nImageRow)
		{
			nBottom = m_rtImageRegion.bottom - 1;
		}
		for (int nCol = 0; nCol < m_nImageCol; nCol++)
		{
			nLeft = nBaseLeft + nCol * nImageWidth;
			nRight = nLeft + nImageWidth;
			nIndex = (nRow*m_nImageCol) + nCol;
			m_rtImgLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
		}
	}
	/*
	for (int nRow = 0; nRow < m_nImageRow; nRow++)
	{
	nLeft = m_rtImageRegion.left;
	nBaseLeft = m_rtImageRegion.left;
	nTop = m_rtImageRegion.top + (nImageHeight * nRow);
	nBottom = nTop + nImageHeight;
	if (nRow + 1 == m_nImageRow) nBottom = m_rtImageRegion.bottom - 1;
	for (int nCol = 0; nCol < m_nImageCol; nCol++)
	{
	nLeft = nBaseLeft + nCol * nImageWidth;
	nRight = nLeft + nImageWidth;
	m_rtImageLayout[nRow][nCol].SetRect(nLeft, nTop, nRight, nBottom);
	}
	}
	*/
	return TRUE;
}
// max row: 20, max col: 7 currently.
BOOL CLayoutManager::RecalLayoutDemographic(CRect rtClient, int nDemoRow, int nDemoCol)
{
	CRect rtDemographicRegion; // 20 * 7
	float nBaseLeft = 0, nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nImageWidth = 0, nImageHeight = 0;
	int nIndex = 0;
	// Thumbnail area and Image area, Thumbnail always left.
	if (rtClient.Width() == 0 || rtClient.Height() == 0) return FALSE;

	// Each Image area
	// row col -->
	// |  1  2  3  4
	// V  5  6  7  8
	//    9 10 11 12

	nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
	rtDemographicRegion.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.bottom);

	nImageWidth = (float)rtDemographicRegion.Width() / (float)nDemoCol;
	nImageHeight = (float)rtDemographicRegion.Height() / (float)nDemoRow;
	CRect rtTemp;


	/*for (int nRow = 0; nRow < IMAGELAYOUT_ROW_MAX; nRow++)
	{
	for (int nCol = 0; nCol < IMAGELAYOUT_COL_MAX; nCol++)
	m_rtImageLayout[nRow][nCol].SetRect(0, 0, 0, 0);
	}*/
	for (int i = 0; i < nDemoRow*nDemoCol; i++)
	{
		m_rtDemographicLayout[i].SetRect(0, 0, 0, 0);
	}
	for (int nRow = 0; nRow < nDemoRow; nRow++)
	{
		nLeft = rtDemographicRegion.left;
		nBaseLeft = rtDemographicRegion.left;
		nTop = rtDemographicRegion.top + (nImageHeight * nRow);
		nBottom = nTop + nImageHeight;
		if (nRow + 1 == nDemoRow)
		{
			nBottom = rtDemographicRegion.bottom - 1;
		}
		for (int nCol = 0; nCol < nDemoCol; nCol++)
		{
			nLeft = nBaseLeft + nCol * nImageWidth;
			nRight = nLeft + nImageWidth;
			nIndex = (nRow*nDemoCol) + nCol;
			m_rtDemographicLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
		}
	}
	return TRUE;
}

// max row: 20, max col: 7 currently.
BOOL CLayoutManager::RecalLayoutDemographicUpDown(CRect rtClient, int nDemoRow, int nDemoCol, int nMaxHeight)
{
	CRect rtDemographicRegion, rtClientUp, rtClientDown; // 20 * 7
	BOOL bNormal = TRUE;
	float nBaseLeft = 0, nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nImageWidth = 0, nImageHeight = 0;
	int nIndex = 0, nRowUp = 0, nRowDown = 0, nRowDownStart = 0;

	// Thumbnail area and Image area, Thumbnail always left.
	if (rtClient.Width() == 0 || rtClient.Height() == 0) return FALSE;

	if (rtClient.Height() > nMaxHeight)
	{
		bNormal = FALSE;
		rtClientUp = rtClientDown = rtClient;

		rtClientUp.bottom = (rtClient.Height() / 2) - ((nMaxHeight) / 2);
		rtClientDown.top = (rtClient.Height() / 2) + ((nMaxHeight) / 2);
	}


	// Each Image area
	// row col -->
	// |  1  2  3  4
	// V  5  6  7  8
	//    9 10 11 12
	if (bNormal == TRUE)
	{
		nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
		rtDemographicRegion.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.bottom);

		nImageWidth = (float)rtDemographicRegion.Width() / (float)nDemoCol;
		nImageHeight = (float)rtDemographicRegion.Height() / (float)nDemoRow;
		CRect rtTemp;


		/*for (int nRow = 0; nRow < IMAGELAYOUT_ROW_MAX; nRow++)
		{
		for (int nCol = 0; nCol < IMAGELAYOUT_COL_MAX; nCol++)
		m_rtImageLayout[nRow][nCol].SetRect(0, 0, 0, 0);
		}*/
		for (int i = 0; i < nDemoRow*nDemoCol; i++)
		{
			m_rtDemographicLayout[i].SetRect(0, 0, 0, 0);
		}
		for (int nRow = 0; nRow < nDemoRow; nRow++)
		{
			nLeft = rtDemographicRegion.left;
			nBaseLeft = rtDemographicRegion.left;
			nTop = rtDemographicRegion.top + (nImageHeight * nRow);
			nBottom = nTop + nImageHeight;
			if (nRow + 1 == nDemoRow)
			{
				nBottom = rtDemographicRegion.bottom - 1;
			}
			for (int nCol = 0; nCol < nDemoCol; nCol++)
			{
				nLeft = nBaseLeft + nCol * nImageWidth;
				nRight = nLeft + nImageWidth;
				nIndex = (nRow*nDemoCol) + nCol;
				m_rtDemographicLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
			}
		}
	}
	else // empty center.
	{
		nRowUp = nRowDown = nDemoRow / 2;
		nRowDownStart = nRowUp + 1;
		// up rect
		nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
		rtDemographicRegion.SetRect(rtClientUp.left, rtClientUp.top, rtClientUp.right, rtClientUp.bottom);

		nImageWidth = (float)rtDemographicRegion.Width() / (float)nDemoCol;
		nImageHeight = (float)rtDemographicRegion.Height() / (float)nRowUp;
		CRect rtTemp;

		for (int i = 0; i < nRowUp*nDemoCol; i++)
		{
			m_rtDemographicLayout[i].SetRect(0, 0, 0, 0);
		}
		for (int nRow = 0; nRow < nRowUp; nRow++)
		{
			nLeft = rtDemographicRegion.left;
			nBaseLeft = rtDemographicRegion.left;
			nTop = rtDemographicRegion.top + (nImageHeight * nRow);
			nBottom = nTop + nImageHeight;
			if (nRow + 1 == nRowUp)
			{
				nBottom = rtDemographicRegion.bottom - 1;
			}
			for (int nCol = 0; nCol < nDemoCol; nCol++)
			{
				nLeft = nBaseLeft + nCol * nImageWidth;
				nRight = nLeft + nImageWidth;
				nIndex = (nRow*nDemoCol) + nCol;
				m_rtDemographicLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
			}
		}
		// down rect
		nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
		rtDemographicRegion.SetRect(rtClientDown.left, rtClientDown.top, rtClientDown.right, rtClientDown.bottom);

		nImageWidth = (float)rtDemographicRegion.Width() / (float)nDemoCol;
		nImageHeight = (float)rtDemographicRegion.Height() / (float)nRowDown;
		//		CRect rtTemp;

		for (int i = ((nRowUp * nDemoCol) + 1); i < nDemoRow*nDemoCol; i++)
		{
			m_rtDemographicLayout[i].SetRect(0, 0, 0, 0);
		}
		for (int nRow = 0; nRow < nRowDown; nRow++)
		{
			nLeft = rtDemographicRegion.left;
			nBaseLeft = rtDemographicRegion.left;
			nTop = rtDemographicRegion.top + (nImageHeight * nRow);
			nBottom = nTop + nImageHeight;
			if (nRow + 1 == nRowDown)
			{
				nBottom = rtDemographicRegion.bottom - 1;
			}
			for (int nCol = 0; nCol < nDemoCol; nCol++)
			{
				nLeft = nBaseLeft + nCol * nImageWidth;
				nRight = nLeft + nImageWidth;
				nIndex = ((nRow + nRowDown) * nDemoCol) + nCol;
				m_rtDemographicLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
			}
		}
	}

	return TRUE;
}
CRect CLayoutManager::GetDemographicRect(int nIndex)
{
	//	int nIndex = 0;
	if (nIndex >= 0 && nIndex < 140)
		return m_rtDemographicLayout[nIndex];
	else
		return CRect(0, 0, 0, 0);
}