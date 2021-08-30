#include "stdafx.h"
#include "IHistogram.h"
#include "UniDataBox.h"

CIHistogram::CIHistogram()
{
	m_nType = IP_HISTOGRAM;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_pHist = NULL;
	m_pHistSqueeze = NULL;
	m_nWidth = 0, m_nHeight = 0, m_dBitDepth = 0;
	m_bBuildHistogram = FALSE;
	m_nMinHist = 65536; m_nMaxHist = 0;
	m_nMaxVal = 0, m_nMinVal = 65536;
	m_nThreshold = 1;
	m_nSqueezeX = 170, m_nSqueezeY = 130;
	m_FontThreshold.CreateFont(5, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	//m_clrFontThreshold = RGB(250, 225, 0);
	m_clrFontThreshold = RGB(250, 100, 0);
}


CIHistogram::~CIHistogram()
{
	Clean();
}

void CIHistogram::SetInfo(double dBitDepth, int nWidth, int nHeight, int nThreshold)
{
	m_dBitDepth = dBitDepth;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nThreshold = nThreshold;
}

BOOL CIHistogram::BuildHistogram(unsigned short* pImage, double dBitDepth, int nWidth, int nHeight, int nThreshold, double dMax)
{
	//Clean();

	//if (nWidth == 0 || nHeight == 0)
	//{
	//	nWidth = m_nWidth;
	//	nHeight = m_nHeight;
	//	dBitDepth = m_dBitDepth;
	//}
	//else
	//{
	//	m_nWidth = nWidth;
	//	m_nHeight = nHeight;
	//	m_dBitDepth = dBitDepth;
	//}

	//if (nWidth > 0 && nHeight > 0 && dBitDepth > 0)
	//{
	//	int nDepth =	pow(2.0, dBitDepth);
	//	
	//	m_pHist = new int[nDepth];
	//	memset(m_pHist, 0, sizeof(int)* nDepth);
	//	
	//	int nSize = nWidth * nHeight;

	//	for (int i = 0; i < nSize; i++)
	//	{
	//		unsigned short block = 0;
	//		memcpy(&block, pImage + i, 2);
	//		//m_pHist[pImage[i]] += 1;
	//		m_pHist[block] += 1;
	//	}

	//	for (int i = 0; i < nDepth; i++)
	//	{
	//		if (m_pHist[i] > m_nMaxHist)		m_nMaxHist = m_pHist[i];
	//		if (m_pHist[i] < m_nMinHist)		m_nMinHist = m_pHist[i];
	//	}
	//}
	//m_bBuildHistogram = TRUE;
	return TRUE;
}

BOOL CIHistogram::BuildHistogram(unsigned char* pImage, double dBitDepth , int nWidth , int nHeight, int nThreshold, double dMax)
{
	Clean();

	if (nWidth == 0 || nHeight == 0)
	{
		nWidth = m_nWidth;
		nHeight = m_nHeight;
		dBitDepth = m_dBitDepth;
		nThreshold = m_nThreshold;
	}
	else
	{
		m_nWidth = nWidth;
		m_nHeight = nHeight;
		m_dBitDepth = dBitDepth;
		m_nThreshold = nThreshold;
	}

	if (nWidth > 0 && nHeight > 0 && dBitDepth > 0)
	{
		int nDepth = 0;
		if (dMax > 0)
		{
			nDepth = dMax+1000;
		}
		else
		{ 
			nDepth = pow(2.0, dBitDepth);
		}
		m_pHist = new int[nDepth];
		memset(m_pHist, 0, sizeof(int)* nDepth);

		int nSize = nWidth * nHeight;

		for (int i = 0; i < nSize; i++)
		{
			unsigned short block = 0;
			memcpy(&block, &pImage[i*2], 2);
			//m_pHist[pImage[i]] += 1;
			if(block > 100 && block <  m_nMaxVal)
				m_pHist[block] += 1;
			if (block > m_nMaxVal) m_nMaxVal = block;
			if (block < m_nMinVal) m_nMinVal = block;
		}

		int nMaxIndex = 0, nLowPeakLimit = 0;
		for (int i = 0; i < nDepth; i++)
		{
			if (m_pHist[i] > m_nMaxHist)
			{
				m_nMaxHist = m_pHist[i];
				nMaxIndex = i;
			}
			if (m_pHist[i] < m_nMinHist)		m_nMinHist = m_pHist[i];
			
			if (m_pHist[i] < 100) m_pHist[i] = 0;
		}
		// Find 0
		for (int i = nMaxIndex; i < nMaxIndex + 500; i++)
		{
			if (m_pHist[i] == 0)
				nLowPeakLimit = i;
			/*if (i > nMaxIndex - 300 && i < nMaxIndex + 300)
				m_pHist[i] = m_pHist[i] * 0.05;
			else
				m_pHist[i] = m_pHist[i] * 0.1;*/
			
		}
		int nMaxUpperLimit = nMaxIndex + nLowPeakLimit;
		if (nMaxUpperLimit > nDepth) nMaxUpperLimit = nDepth;
		for (int i = 0; i < nMaxUpperLimit; i++)
		{
			m_pHist[i] *= 0.01;
		}
	}
	m_bBuildHistogram = TRUE;
	return TRUE;
}

BOOL CIHistogram::SqueezeHistogram(int nSqueezeX, int nSqueezeY, int nThreshold)
{
	if (m_bBuildHistogram == TRUE)
	{
		int nRangeX = 0, nRangeY = 0, nZero = 0, nTemp = 0;
		//int nDepth = pow(2.0, m_dBitDepth);
		int nDepth = m_nMaxVal - m_nMinVal, nMax = 0, nMin = 32767;
		int nThresholdValue = 0;
		if (m_nThreshold > 0)
			nThresholdValue = nDepth / 100 * m_nThreshold;
		else
			nThresholdValue = 0;

		__int64 nSum = 0;
		nRangeX = nDepth / nSqueezeX;
		//nRangeY = m_nMaxHist / nSqueezeY;
		
		m_pHistSqueeze = new int[nSqueezeX];
		int TotalPixel = 0;
		for (int i = 0; i < nSqueezeX; i++)
		{
			nSum = 0; nZero = 0; 
			for (int j = 0; j < nRangeX; j++)
			{
				if ((j + (i*nRangeX)) > nThresholdValue)
				{
					nTemp = m_pHist[j + (i*nRangeX)];
					if (nTemp == 0) nZero++;
					else
					{
						nSum += nTemp;
					};
				}
			}
			TotalPixel += nSum;
			//m_pHistSqueeze[i] = nSum / (nRangeX - nZero);
			m_pHistSqueeze[i] = nSum;
			if (m_pHistSqueeze[i] > nMax) nMax = m_pHistSqueeze[i];
			if (m_pHistSqueeze[i] < nMin) nMin = m_pHistSqueeze[i];
		}
		nRangeY = nMax / (nSqueezeY - 5);
		if (nRangeY < 1)
		{
			delete [] m_pHistSqueeze;
			m_pHistSqueeze = NULL;
			return FALSE;
		}
		for (int i = 0; i < nSqueezeX; i++)
		{
			m_pHistSqueeze[i] = m_pHistSqueeze[i] / nRangeY;
		}
		int nMaxValue = 0;
		for (int i = nSqueezeX-1; i > 0; i--)
		{
			int nVal = m_pHistSqueeze[i];
			if (nVal > 1)
			{
				nMaxValue = i;
				break;
			}				
		}
		nDepth = nRangeX * nMaxValue + 1;
		/////////////////////////////////////////////////////////////////
		nRangeX = nDepth / nSqueezeX;
		//nRangeY = m_nMaxHist / nSqueezeY;
		if (m_pHistSqueeze) {
			delete[] m_pHistSqueeze;
			m_pHistSqueeze = NULL;
		}
		m_pHistSqueeze = new int[nSqueezeX];
		TotalPixel = 0;
		for (int i = 0; i < nSqueezeX; i++)
		{
			nSum = 0; nZero = 0;
			for (int j = 0; j < nRangeX; j++)
			{
				if ((j + (i*nRangeX)) > nThresholdValue)
				{
					nTemp = m_pHist[j + (i*nRangeX)];
					if (nTemp == 0) nZero++;
					else
					{
						nSum += nTemp;
					};
				}
			}
			TotalPixel += nSum;
			//m_pHistSqueeze[i] = nSum / (nRangeX - nZero);
			m_pHistSqueeze[i] = nSum;
			if (m_pHistSqueeze[i] > nMax) nMax = m_pHistSqueeze[i];
			if (m_pHistSqueeze[i] < nMin) nMin = m_pHistSqueeze[i];
		}
		nRangeY = nMax / (nSqueezeY - 5);
		if (nRangeY < 1)
		{
			delete[] m_pHistSqueeze;
			m_pHistSqueeze = NULL;
			return FALSE;
		}
		for (int i = 0; i < nSqueezeX; i++)
		{
			m_pHistSqueeze[i] = m_pHistSqueeze[i] / nRangeY;
		}
		/////////////////////////////////////////////////////////////////




		m_nSqueezeX = nSqueezeX;
		m_nSqueezeY = nSqueezeY;
		return TRUE;
	}
	return FALSE;
}

void CIHistogram::Clean()
{
	m_nWidth = 0, m_nHeight = 0, m_dBitDepth = 0.0;
	m_nMinVal = 65536; m_nMaxVal = 0;
	m_nMinHist = 65536; m_nMaxHist = 0;

	m_nThreshold = 1;

	if (m_pHist != NULL)
	{
		delete[] m_pHist;
		m_pHist = NULL;
	}
	if (m_pHistSqueeze != NULL)
	{
		delete[] m_pHistSqueeze;
		m_pHistSqueeze = NULL;
	}
	m_bBuildHistogram = FALSE;
	m_FontThreshold.DeleteObject();
}

int* CIHistogram::GetHistogram()
{
	return m_pHist;
}

int* CIHistogram::GetHistogramSqueeze()
{
	return m_pHistSqueeze;
}

void CIHistogram::Run(CUniImage* pImage)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pImage != NULL)
	{
		double dMin = 0.0;
		double dMax = 0.0;
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
			{
				int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
				if (pImage->OutlineRaw(pImage->m_nOriWidth, pImage->m_nOriHeight, nLineWidth));
			}
		}
		// 1. Inverse & check min/max
		/*minMaxLoc(pImage->m_matRaw, &dMin, &dMax);

		pImage->m_nMaxValue = dMax;
		pImage->m_nMinValue = dMin;

		int nWWidth = pImage->m_nMaxValue - pImage->m_nMinValue;
		int nWCenter = pImage->m_nMinValue + (nWWidth / 2);*/

		/*pImage->m_nWWidth = nWWidth;
		pImage->m_nWLevel = nWCenter;*/
		//pImage->SetWindowWidthLevel(nWWidth, nWCenter);
	}
}

void CIHistogram::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{
	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, 1, DEFAULT_WHITE);
	brush.CreateStockObject(NULL_BRUSH);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);

	if (m_pHistSqueeze != NULL)
	{
		for (int i = 0; i < rtDraw.Width(); i++)
		{
			CPoint ptStart, ptEnd;
			ptStart = CPoint(rtDraw.left + i, rtDraw.bottom - 1);
			ptEnd = CPoint(rtDraw.left + i, rtDraw.bottom - m_pHistSqueeze[i] - 1);
			pDC->MoveTo(ptStart);
			pDC->LineTo(ptEnd);
		}
	}
	rtDraw.right += 45;
	pDC->Rectangle(&rtDraw);
	pDC->SelectObject(poldpen);

	if (m_nThreshold > 2)
	{
		int nLength = m_nMaxValue - m_nMinValue;
		
		if (nLength > 0 && m_nThreshold > 0)
		{
			int nThreshold = nLength / 100 * m_nThreshold;
			double dPointX = rtDraw.Width() / 100.0 * m_nThreshold;
			CPoint pt1 = CPoint(rtDraw.left + dPointX, rtDraw.bottom-1), pt2 = CPoint(rtDraw.left + dPointX, rtDraw.top);

			CPen dashPen(PS_DOT, 1, RGB(255, 50, 0)), *oldPen = NULL;
			oldPen = pDC->SelectObject(&dashPen);
			pDC->SetROP2(R2_COPYPEN);
			pDC->MoveTo(pt1);
			pDC->LineTo(pt2);

			pDC->SetROP2(R2_COPYPEN);

			CString strText;
			CFont* pOldFont = NULL;
			pOldFont = pDC->SelectObject(&m_FontThreshold);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(m_clrFontThreshold);			
			pDC->SetTextAlign(TA_LEFT | TA_BASELINE);

			strText.Format(L"%d", nThreshold);
			pDC->TextOutW(rtDraw.left + 2,rtDraw.bottom -2 , strText);
			
			pDC->SelectObject(pOldFont);
			pDC->SelectObject(oldPen);
		}
	}
	pDC->SelectObject(poldbrush);
}

void CIHistogram::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nThreshold = msg.m_nThreshold;
}

CIHistogram& CIHistogram::operator=(const CIHistogram& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;

	m_pHist = NULL;
	int nDepth = pow(2.0, ip.m_dBitDepth);
	m_pHist = new int[nDepth];
	memcpy(m_pHist, ip.m_pHist, sizeof(int)*nDepth);
	
	m_pHistSqueeze = NULL;
	m_pHistSqueeze = new int[ip.m_nSqueezeX];
	memcpy(m_pHistSqueeze, ip.m_pHistSqueeze, sizeof(int)* ip.m_nSqueezeX);

	m_nWidth = ip.m_nWidth;
	m_nHeight = ip.m_nHeight;
	m_dBitDepth = ip.m_dBitDepth;
	m_bBuildHistogram = ip.m_bBuildHistogram;
	m_nMinHist = ip.m_nMinHist;
	m_nMaxHist = ip.m_nMaxHist;
	m_nMaxVal = ip.m_nMaxVal;
	m_nMinVal = ip.m_nMinVal;
	m_nThreshold = ip.m_nThreshold;

	return *this;
}
void CIHistogram::Assign(const CImageProcessing& ip)
{
	//CIHistogram* pIP = (CIHistogram*)&ip;

	//m_nType = pIP->m_nType;
	//m_nIndex = pIP->m_nIndex;
	//m_bUse = pIP->m_bUse;
	//m_nMinValue = pIP->m_nMinValue;
	//m_nMaxValue = pIP->m_nMaxValue;

	//if (pIP->m_pHist == NULL) return;

	//m_pHist = NULL;
	//int nDepth = pow(2.0, pIP->m_dBitDepth);
	//m_pHist = new int[nDepth];
	//memcpy(m_pHist, pIP->m_pHist, sizeof(int)*nDepth);

	//m_pHistSqueeze = NULL;
	//m_pHistSqueeze = new int[pIP->m_nSqueezeX];
	//memcpy(m_pHistSqueeze, pIP->m_pHistSqueeze, sizeof(int)*  pIP->m_nSqueezeX);

	//m_nWidth = pIP->m_nWidth;
	//m_nHeight = pIP->m_nHeight;
	//m_dBitDepth = pIP->m_dBitDepth;
	//m_bBuildHistogram = pIP->m_bBuildHistogram;
	//m_nMinHist = pIP->m_nMinHist;
	//m_nMaxHist = pIP->m_nMaxHist;
	//m_nMaxVal = pIP->m_nMaxVal;
	//m_nMinVal = pIP->m_nMinVal;
	//m_nThreshold = pIP->m_nThreshold;
}