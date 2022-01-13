#include "stdafx.h"
#include "ILookupTable.h"
#include "UniImage.h"
#include "IHistogram.h"

CILookupTable::CILookupTable()
{
	m_nType = IP_LOOKUP_TABLE;
	m_nIndex = 0;
	m_bUse = TRUE;
	m_nLookupType = 11;

	m_pLookupTarget = NULL;
	m_pLookupAll = NULL;

	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nLookupLength = 0;
	
	m_dGradiant = 0;
	m_pSigmoid = NULL;
	m_pSigmoidExpand = NULL;
	m_nShiftLK = 0;
	m_nExceedLookupLength = 12000;
}


CILookupTable::~CILookupTable()
{
	Clear();
}
void CILookupTable::Clean()
{
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nLookupLength = 0;

	if (m_pLookupTarget != NULL)
	{
		delete[] m_pLookupTarget;
		m_pLookupTarget = NULL;
	}
	if (m_pLookupAll != NULL)
	{
		delete[] m_pLookupAll;
		m_pLookupAll = NULL;
	}
	if (m_pSigmoid != NULL)
	{
		delete[] m_pSigmoid;
		m_pSigmoid = NULL;
	}
	if (m_pSigmoidExpand != NULL)
	{
		delete[] m_pSigmoidExpand;
		m_pSigmoidExpand = NULL;
	}
}
void CILookupTable::Run(CUniImage* pImage)
{
	Mat matDest;
	int nMin = 1, nMax = 65536, nLength = 0;
	if (m_bUse == TRUE)
	{
		Clear();
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			//m_nMaxValue = nMax = pImage->m_nMaxValue;
			
			double dMax = 0, dMin = 0;
			cv::minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			m_nMaxValue = dMax + (dMax *0.25);
			m_nMinValue = nMin = pImage->m_nMinValue = dMin;

			nMax = dMax;
			nMin = dMin;
		}
		//if (pImage->m_pHist != NULL)
		//{
		//	int nThresholdValue = m_nMaxValue / 100 * pImage->m_pHist->m_nThreshold;
		//	if (nThresholdValue > m_nMinValue)
		//	{
		//		m_nMinValue = nMin = nThresholdValue;
		//	}
		//	if(pImage->m_pHist->m_nMaxVal > m_nMaxValue)
		//		m_nMaxValue = nMax = pImage->m_pHist->m_nMaxVal;
		//}
		
		
		m_nLookupLength = (nMax - nMin);
		if (m_nLookupLength > 0)
		{
			m_pLookupTarget = new unsigned short[m_nLookupLength];
			memset(m_pLookupTarget, 0, sizeof(unsigned short)*m_nLookupLength);

			m_pLookupAll = new unsigned short[65536];
			memset(m_pLookupAll, 1, sizeof(unsigned short) * 65536); // General Linear Lookup table.

			if (m_nLookupType == LINEAR)
			{
				CalLookup(LINEAR);
			}
			else if (m_nLookupType == SIGMOID)
			{
				CalLookup(SIGMOID);
			}

			ShiftLookup();

			CopyLut(m_pLookupTarget, m_pLookupAll, nMin, nMax, m_nLookupLength, 65536);

			if (pImage != NULL)
			{
				matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				//LUT16(pImage->m_matRaw, matDest, table);
				LUT16(pImage->m_matRaw, matDest, m_pLookupAll);
				pImage->m_matRaw = matDest;
			}
			matDest.release();
		}
	}
}

void CILookupTable::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{
	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));
	brush.CreateStockObject(NULL_BRUSH);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);

	if (m_pLookupTarget != NULL)
	{
		if (m_nMaxValue - m_nMinValue > 0)
		{
			int nXRange = (m_nMaxValue - m_nMinValue) / rtDraw.Width();
			int nYRange = (m_nMaxValue - m_nMinValue) / rtDraw.Height();
			int nSelX = m_nLookupLength / nXRange;
			int nSelY = m_nLookupLength / nYRange;

			for (int i = 0; i < nSelX; i++)
			{
				CPoint ptStart, ptEnd;
				int nStartInverse = 0, nEndInverse = 0, nStartValue = 0, nEndValue = 0;
				nStartValue = m_pLookupTarget[i*nXRange];
				nEndValue = m_pLookupTarget[((i + 1)*nXRange)];

				if (nStartValue > m_nLookupLength) nStartValue = m_nLookupLength;
				if (nEndValue > m_nLookupLength) nEndValue = m_nLookupLength;
				
				nStartInverse = rtDraw.bottom - ((nStartValue) / nXRange);
				nEndInverse = rtDraw.bottom - ((nEndValue) / nXRange);
				
				ptStart.SetPoint(rtDraw.left + i, nStartInverse);
				ptEnd.SetPoint(rtDraw.left + i + 1, nEndInverse);
				pDC->MoveTo(ptStart);
				pDC->LineTo(ptEnd);
				//UniTrace(L"Lookup Draw : From (%d:%d) To (%d:%d) \n", ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
			}
		}
	}
	//	pDC->Rectangle(&rt);
	//pDC->Rectangle(&m_rtHist);

	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);
}
void CILookupTable::CalLookup(int nType)
{
	if (nType == LINEAR)
	{
		CalLinear(m_dGradiant, m_nMinValue, m_nMaxValue);
	}
	else if (nType == SIGMOID)
	{
		double dSigmoidEndPt = 9;
		CalSigmoid(dSigmoidEndPt, dSigmoidEndPt);
	}
}

void CILookupTable::CalLinear(double dGradiant, int nMin, int nMax)
{
	for (int i = 0; i < m_nLookupLength; i++)
	{
		__int64 nValue = 0;
		// x1, y1 / x2, y2 comes from Latitude.
		// Increasing gradiant means max goes left min goes to right.
		CPoint64 ptMin(nMin, nMin), ptMax(nMax, nMax);
		if (dGradiant == 0)
		{
			nValue = i;
		}
		else if (dGradiant > 0)
		{
			////////////////////////////////
			int nRange = dGradiant * m_nLookupLength / 150;
			ptMax.x -= nRange;
			ptMin.x += nRange;

			nValue = (((ptMax.y - ptMin.y) * (i - ptMin.x)) / ((ptMax.x - ptMin.x)) + ptMin.y);
			if (nValue > 60000)
			{
				nValue = 60000;
			}
			else if (nValue < 0)
			{
				nValue = 0;
			}
			//CString strTrace;
			//strTrace.Format(L"Latitude : %05d\n", nValue);
			//UniTrace(strTrace);
		}
		else if (dGradiant < 0)
		{

			int nRange = dGradiant*(-1) * m_nLookupLength / 150;
			//ptMax.x += nRange;
			//ptMin.x -= nRange;
			ptMax.y -= nRange;
			ptMin.y += nRange;
			//////////////////////////////
			nValue = (((ptMax.y - ptMin.y) * (i - ptMin.x)) / ((ptMax.x - ptMin.x)) + ptMin.y);
			if (nValue > nMax)
			{
				nValue = nMax;
			}
			else if (nValue < 0)
			{
				nValue = 0;
			}
			//CString strTrace;
			//strTrace.Format(L"Index : %d, Latitude : %05d\n",i, nValue);
			//UniTrace(strTrace);
		}
		m_pLookupTarget[i] = nValue;
	}
}

void CILookupTable::CalSigmoid(double dSigmoidEndPt, double dX0)
{
	double dValue = 0, dL = dSigmoidEndPt * 2, dK = 1 + (m_dGradiant*0.02);

	//m_pSigmoid = new double[m_nLookupLength];
	double dIntervalX = (dSigmoidEndPt * 2) / m_nLookupLength;
	double dIntervalY = m_nLookupLength / (dSigmoidEndPt * 2);

	for (int i = 0; i < m_nLookupLength; i++)
	{
		double dX = -1.0 * dK*((dIntervalX*i) - dX0);
		dValue = dL / (1.0 + exp(dX));
		dValue = dValue * dIntervalY;

		if (dValue > m_nMaxValue)
		{
			dValue = m_nMaxValue;
		}
		//if (dValue > 0 && dValue < m_nMinValue)
		//{
		//	dValue = m_nMinValue;
		//}
		else if (dValue < 0) dValue = 0;

		m_pLookupTarget[i] = (dValue);
	}
	////////////////////////////////////////////////////////
	//// Test at 211111 Paul.
	//for (int i = 0; i < m_nLookupLength; i++)
	//{
	//	double dValL = i;
	//	double dValY = m_pLookupTarget[i];
	//	if (i < m_nLookupLength / 2)
	//	{
	//		double dValYN = dValL - dValY;
	//		double temp = m_pLookupTarget[i];
	//		m_pLookupTarget[i] = temp + dValYN;
	//	}
	//	else
	//	{
	//		double dValYN = dValL - dValY;
	//		double temp = m_pLookupTarget[i];
	//		m_pLookupTarget[i] = temp - dValYN;
	//	}
	//}//////////////////////////////////////////////////////
}

void CILookupTable::CalSigmoidExpand(double dSigmoidEndPt, double dX0)
{
	double dValue = 0, dL = dSigmoidEndPt * 2, dK = 1 + (m_dGradiant*0.02);

	//m_pSigmoid = new double[m_nLookupLength];
	double dIntervalX = (dSigmoidEndPt * 2) / m_nLookupLength;
	double dIntervalY = m_nLookupLength / (dSigmoidEndPt * 2);
	for (int i = 0; i < m_nLookupLength; i++)
	{
		double dX = -1.0 * dK*((dIntervalX*i) - dX0);
		dValue = dL / (1.0 + exp(dX));
		dValue = dValue * dIntervalY;

		if (dValue > m_nMaxValue)
		{
			dValue = m_nMaxValue;
		}
		//if (dValue > 0 && dValue < m_nMinValue)
		//{
		//	dValue = m_nMinValue;
		//}
		else if (dValue < 0) dValue = 0;

		m_pLookupTarget[i] = dValue;
	}
}
void CILookupTable::CopyLut(unsigned short* pSrc, unsigned short* pDest, int nMin, int nMax, int nSrcLength, int nDestLength)
{
	for (int i = 0; i < nSrcLength; i++)
	{
		/*if (i + nMin < nDestLength)
		{
			pDest[i + nMin] = pSrc[i];
		}*/
		pDest[i] = pSrc[i];
	}
}

CILookupTable& CILookupTable::operator=(const CILookupTable& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_dGradiant = ip.m_dGradiant;
	m_nShiftLK = ip.m_nShiftLK;

	m_nLookupType = ip.m_nLookupType;

	if (ip.m_pLookupTarget != NULL)
	{
		int nLookupLength = m_nMaxValue = m_nMinValue;
		delete[] m_pLookupTarget;
		m_pLookupTarget = new unsigned short[nLookupLength];
		memcpy(m_pLookupTarget, ip.m_pLookupTarget, sizeof(unsigned short)* nLookupLength);
	}

	if (ip.m_pLookupAll != NULL)
	{
		delete[] m_pLookupAll;
		m_pLookupAll = new unsigned short[65536];
		memcpy(m_pLookupAll, ip.m_pLookupAll, sizeof(unsigned short) * 65536);
	}
	return *this;
}
void CILookupTable::Assign(const CImageProcessing& ip)
{
	CILookupTable* pIP = (CILookupTable*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_dGradiant = pIP->m_dGradiant;
	m_nShiftLK = pIP->m_nShiftLK;

	m_nLookupType = pIP->m_nLookupType;

	if (pIP->m_pLookupTarget != NULL)
	{
		int nLookupLength = m_nMaxValue = m_nMinValue;
		delete[] m_pLookupTarget;
		m_pLookupTarget = new unsigned short[nLookupLength];
		memcpy(m_pLookupTarget, pIP->m_pLookupTarget, sizeof(unsigned short)* nLookupLength);
	}

	if (pIP->m_pLookupAll != NULL)
	{
		delete[] m_pLookupAll;
		m_pLookupAll = new unsigned short[65536];
		memcpy(m_pLookupAll, pIP->m_pLookupAll, sizeof(unsigned short) * 65536);
	}

}
void CILookupTable::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	//m_nMinValue = msg.m_nMinValue; // only get from pImage(CUniImage set by Pixel Tune) at first.
	//m_nMaxValue = msg.m_nMaxValue;
	m_nLookupType = msg.m_nLookupType;
	m_dGradiant = msg.m_dGradient - 50.0;
	m_nShiftLK = msg.m_nShiftLK;
}

void CILookupTable::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
{
	int nWidth = src.cols, nHeight = src.rows;
	int nLength = nWidth * nHeight;
	BYTE* pData = src.data;
	for (int i = 0; i < nLength; i++)
	{
		unsigned short pBlock = 0, Lookup = 0;
		memcpy(&pBlock, &pData[i * 2], 2);
		if (pBlock >= m_nLookupLength)
			pBlock = m_nLookupLength - 1;
		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2], &Lookup, 2);
	}
}

void CILookupTable::Clear()
{
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nLookupLength = 0;

	if (m_pLookupTarget != NULL)
	{
		delete [] m_pLookupTarget;
		m_pLookupTarget = NULL;
	}
	if (m_pLookupAll != NULL)
	{
		delete[] m_pLookupAll;
		m_pLookupAll = NULL;
	}
	if (m_pSigmoid != NULL)
	{
		delete[] m_pSigmoid;
		m_pSigmoid = NULL;
	}
	if (m_pSigmoidExpand != NULL)
	{
		delete[] m_pSigmoidExpand;
		m_pSigmoidExpand = NULL;
	}
}

//void CILookupTable::CalShiftLinear(double dGradiant, int nMin, int nMax)
void CILookupTable::CalShiftLinear(int nMinX, int nMinY, int nMaxX, int nMaxY)
{
	for (int i = 0; i < m_nLookupLength; i++)
	{
		__int64 nValue = 0;
		// x1, y1 / x2, y2 comes from Latitude.
		// Increasing gradiant means max goes left min goes to right.
		CPoint64 ptMin(nMinX, nMinY), ptMax(nMaxX, nMaxY);

		nValue = (((ptMax.y - ptMin.y) * (i - ptMin.x)) / (ptMax.x - ptMin.x)) + ptMin.y;

/*		if (nValue > nMaxY)
		{
			nValue = nMaxY;
		}
		else*/ if (nValue < 0)
		{
			nValue = 0;
		}
		m_pLookupTarget[i] = nValue;
	}
}

void CILookupTable::ShiftLookup()
{
	unsigned short* pLookupTemp = NULL;
	unsigned short uLow = 0, usMax = m_nMaxValue;
	pLookupTemp = new unsigned short[m_nLookupLength];
	memset(pLookupTemp, 0, sizeof(unsigned short)*m_nLookupLength);

	int nShiftInterval = m_nLookupLength / 100;

	if (m_nShiftLK > 0)
	{
		if (m_nLookupType == LINEAR)
		{

			nShiftInterval *= m_nShiftLK;
			for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
			{
				unsigned short uBlock = m_pLookupTarget[i];
				pLookupTemp[nShiftInterval + i] = uBlock;
			}
			//if (m_dGradiant == 0)
			//{
			//	memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
			//}
			if (m_dGradiant >= 0)
			{
				//memset as 0 need.
				for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
				{
					pLookupTemp[i + nShiftInterval] = m_pLookupTarget[i];
				}
				for (int i = 0; i < nShiftInterval; i++)
				{
					pLookupTemp[i] = m_pLookupTarget[0];
				}
				memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
			}
			//CalShiftLinear(nShiftInterval, pLookupTemp[nShiftInterval], m_nLookupLength - 1, pLookupTemp[m_nLookupLength - 1]);
			else if (m_dGradiant < 0)
			{
				for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
				{
					pLookupTemp[i + nShiftInterval] = m_pLookupTarget[i];
				}
				CalShiftLinear(nShiftInterval, pLookupTemp[nShiftInterval], m_nLookupLength - 1, pLookupTemp[m_nLookupLength - 1]);
			}

//memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
		}
		else if (m_nLookupType == SIGMOID)
		{
			nShiftInterval *= m_nShiftLK;
			memset(pLookupTemp, 0, sizeof(unsigned short)*m_nLookupLength);
			for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
			{
				unsigned short uBlock = m_pLookupTarget[i];
				pLookupTemp[nShiftInterval + i] = uBlock;
			}
			for (int i = 0; i < nShiftInterval; i++)
			{
				pLookupTemp[i] = pLookupTemp[nShiftInterval];
			}
			memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
		}
	}
	else if(m_nShiftLK < 0)
	{
		nShiftInterval *= (m_nShiftLK * -1); // m_nShiftLK is minus value
		if (m_nLookupType == LINEAR)
		{
			if (m_dGradiant >= 0)
			{
				for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
				{
					pLookupTemp[i] = m_pLookupTarget[i + nShiftInterval];
				}
				for (int i = m_nLookupLength - nShiftInterval; i < m_nLookupLength; i++)
				{
					pLookupTemp[i] = m_pLookupTarget[m_nLookupLength - 1];
				}
				memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
			}
			else if (m_dGradiant < 0)
			{
				for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
				{
					pLookupTemp[i] = m_pLookupTarget[i + nShiftInterval];
				}
				CalShiftLinear(0, pLookupTemp[0], m_nLookupLength - nShiftInterval - 1, pLookupTemp[m_nLookupLength - nShiftInterval - 1]);
			}
		}
		else if (m_nLookupType == SIGMOID)
		{
			memset(pLookupTemp, m_nMaxValue, sizeof(unsigned short)*m_nLookupLength);
			for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
			{
				unsigned short uBlock = m_pLookupTarget[i];
				pLookupTemp[i] = m_pLookupTarget[i + nShiftInterval];
			}
			for (int i = m_nLookupLength - nShiftInterval; i < m_nLookupLength; i++)
			{
				pLookupTemp[i] = pLookupTemp[m_nLookupLength - nShiftInterval - 1];
			}
			memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
		}
	}
	delete[] pLookupTemp;
}

//if (m_nShiftLK > 0)
//{
//	if (m_nLookupType == LINEAR)
//	{
//		nShiftInterval *= m_nShiftLK;
//		for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
//		{
//			unsigned short uBlock = m_pLookupTarget[i];
//			if (i < nShiftInterval && m_nLookupType == SIGMOID)
//			{
//				pLookupTemp[i] = m_nMinValue;
//			}
//			pLookupTemp[nShiftInterval + i] = uBlock;
//		}
//		memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
//	}
//	else if (m_nLookupType == SIGMOID)
//	{
//		nShiftInterval *= m_nShiftLK;
//		memset(pLookupTemp, 0, sizeof(unsigned short)*m_nLookupLength);
//		for (int i = 0; i < m_nLookupLength - nShiftInterval; i++)
//		{
//			unsigned short uBlock = m_pLookupTarget[i];
//			pLookupTemp[nShiftInterval + i] = uBlock;
//		}
//		for (int i = 0; i < nShiftInterval; i++)
//		{
//			pLookupTemp[i] = pLookupTemp[nShiftInterval];
//		}
//		memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
//	}
//}
//else if (m_nShiftLK < 0)
//{
//	nShiftInterval *= m_nShiftLK; // m_nShiftLK is minus value
//	if (m_nLookupType == LINEAR)
//	{
//		for (int i = 0; i < m_nLookupLength + nShiftInterval; i++)
//		{
//			if (i < nShiftInterval)
//			{
//				pLookupTemp[i] = m_nMinValue;
//			}
//			pLookupTemp[i] = m_pLookupTarget[i - nShiftInterval];
//		}
//		memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
//	}
//	else if (m_nLookupType == SIGMOID)
//	{
//		memset(pLookupTemp, m_nMaxValue, sizeof(unsigned short)*m_nLookupLength);
//		for (int i = 0; i < m_nLookupLength + nShiftInterval; i++)
//		{
//			unsigned short uBlock = m_pLookupTarget[i];
//			pLookupTemp[i] = m_pLookupTarget[i - nShiftInterval];
//		}
//		for (int i = m_nLookupLength + nShiftInterval; i < m_nLookupLength; i++)
//		{
//			pLookupTemp[i] = pLookupTemp[m_nLookupLength + nShiftInterval - 1];
//		}
//		memcpy(m_pLookupTarget, pLookupTemp, sizeof(unsigned short)*m_nLookupLength);
//	}
//}