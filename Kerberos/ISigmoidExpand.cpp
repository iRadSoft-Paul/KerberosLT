#include "stdafx.h"
#include "ISigmoidExpand.h"


CISigmoidExpand::CISigmoidExpand()
{
	m_nType = IP_SIGMOIDE_EXPAND;
	m_nIndex = 0;
	m_bUse = TRUE;


	m_pLookupTarget = NULL;
	m_pLookupAll = NULL;

	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nLookupLength = 0;

	m_dGradiant = -35;
	//m_pSigmoid = NULL;
	//m_pSigmoidExpand = NULL;
	//m_nShiftLK = 0;
	//m_nExceedLookupLength = 12000;
}


CISigmoidExpand::~CISigmoidExpand()
{
}
void CISigmoidExpand::Clean()
{

}


void CISigmoidExpand::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matDest3;
	int nMin = 1, nMax = 65536, nLength = 0;
	double dMin = 0.0, dMax = 0.0;
	if (m_bUse == TRUE)
	{
		Clean();
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			//	m_nMaxValue = nMax = pImage->m_nMaxValue;
			//m_nMaxValue = nMax;;

			pImage->GetMinMax(dMin, dMax);
			m_nMaxValue = dMax;
			m_nMinValue = dMin;// = pImage->m_nMinValue;
		}

		m_nLookupLength = (dMax * 1.3 - dMin);

		if (m_nLookupLength > 65500) m_nLookupLength = 65500;

		if (m_nLookupLength > 0)
		{
			m_pLookupTarget = new unsigned short[m_nLookupLength];
			memset(m_pLookupTarget, 0, sizeof(unsigned short)*m_nLookupLength);

			//m_pLookupAll = new unsigned short[65536];
			//memset(m_pLookupAll, 1, sizeof(unsigned short) * 65536); // General Linear Lookup table.

			CalSigmoidExpand(9, 9);
			
			ShiftLR(-8000);
			//CalLookup(SIGMOID);
		}
		//ShiftLookup();
		//CopyLut(m_pLookupTarget, m_pLookupAll, nMin, nMax, m_nLookupLength, 65536);
	}
		if (pImage != NULL)
		{
			matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			//LUT16(pImage->m_matRaw, matDest, table);
			LUT16(pImage->m_matRaw, matDest, m_pLookupTarget, m_nLookupLength);
			//LUT16(pImage->m_matRaw, matDest2, usTable2);
			// Divided by 4

			//LUT16(pImage->m_matRaw, matDest, usTable);
			//pImage->m_matRaw = matDest;

			matDest.convertTo(matDest2, -1, 0.3, 0.0);

			cv::add(pImage->m_matRaw, matDest2, matDest3);

			pImage->m_matRaw = matDest3;
		}
		delete[] m_pLookupTarget;
		m_pLookupTarget = NULL;
		matDest.release();
		matDest2.release();
		matDest3.release();


	//int a = 0;
	//Mat matDest, matDest2, matDest3;
	//double dRescale = 1.0, dDepth = pImage->m_nMaxValue;
	//if (m_bUse == TRUE)
	//{
	//	Mat table(1, dDepth, CV_16U);
	//	double dMin = 0.0;
	//	double dMax = 0.0;
	//	// 1. Inverse & check min/max
	//	minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
	//	dDepth = dMax;
	//	//unsigned short usTable[dDepth] = { 0. };
	//	unsigned short* usTable = new unsigned short[dDepth];
	//	unsigned short* usTable2 = new unsigned short[dDepth];
	//	//unsigned short* p = (unsigned short*)table.ptr();

	//	if (m_nRescalePoint > 50)
	//		dRescale = m_dRescale[m_nRescalePoint];
	//	else if (m_nRescalePoint == 50)
	//		dRescale = 1.0;
	//	else
	//		dRescale = m_dRescale[m_nRescalePoint];

	//	CString strTrace;
	//	strTrace.Format(L"CIRescale::Run::(RescalePoint:Rescale Value) : (%d:%f)\n", m_nRescalePoint, dRescale);
	//	UniTrace(strTrace);
	//	//int nMax = 0;
	//	//double dPeak = dDepth * 0.99;
	//	for (int i = 0; i < dDepth; ++i)
	//	{
	//		//p[i] = saturate_cast<unsigned short> (pow(i / 65535.0, dGamma)*65535.0);
	//		usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
	//		usTable2[i] = saturate_cast<unsigned short> (pow(i / dDepth, 60)*dDepth);
	//		//if (i > dPeak)
	//		//{
	//		//	int nPeak = dPeak;
	//		//	usTable[i] = usTable[nPeak];
	//		//}
	//	}

	//	if (pImage != NULL)
	//	{
	//		matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	//		matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	//		//LUT16(pImage->m_matRaw, matDest, table);
	//		LUT16(pImage->m_matRaw, matDest, usTable);
	//		LUT16(pImage->m_matRaw, matDest2, usTable2);
	//		// Divided by 4

	//		LUT16(pImage->m_matRaw, matDest, usTable);
	//		pImage->m_matRaw = matDest;

	//		matDest2.convertTo(matDest3, -1, 0.1, 0.0);

	//		cv::add(pImage->m_matRaw, matDest3, matDest2);

	//		pImage->m_matRaw = matDest2;
	//	}
	//	delete[] usTable;
	//	delete[] usTable2;
	//	matDest.release();
	//}
}
void CISigmoidExpand::CalSigmoidExpand(double dSigmoidEndPt, double dX0)
{
	double dValue = 0, dL = dSigmoidEndPt * 2, dK = 1 + (m_dGradiant*0.02);
	int dMid = (m_nLookupLength / 2);
	//m_pSigmoid = new double[m_nLookupLength];
	double dIntervalX = (dSigmoidEndPt * 2) / dMid; // (m_nLookupLength / 2) : half of total length
	double dIntervalY = dMid / (dSigmoidEndPt * 2);
	
	int j = 1;
	for (int i = 0; i < m_nLookupLength; i++)
	{
		if (i < dMid)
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
		else
		{
			if (dMid - j > -1)
				m_pLookupTarget[i] = m_pLookupTarget[dMid - j++];
			else
				m_pLookupTarget[i] = m_pLookupTarget[0];
		}

	}
}
void CISigmoidExpand::ShiftLR(int nMove)
{
	int nSize = 0;
	unsigned short* m_pTemp;
	if (m_pLookupTarget != NULL)
	{
		m_pTemp = new unsigned short[m_nLookupLength];
		if (nMove < 0) 
		{
			nSize = m_nLookupLength;
			int nStart = (m_nLookupLength/2) + nMove;
			for (int i = 0; i < nSize; i++)
			{
				if(nStart < nSize)
					m_pTemp[i] = m_pLookupTarget[nStart++];
				else
					m_pTemp[i] = m_pLookupTarget[nSize -1];
			}
		}
		else
		{
			nSize = m_nLookupLength;
			int nStart = nMove, nIndex = 1;
			for (int i = 0; i < nSize; i++)
			{
				if (i < nStart)
					m_pTemp[i] = m_pLookupTarget[0];
				else
					m_pTemp[i] = m_pLookupTarget[nIndex++];
			}
		}
		memcpy(m_pLookupTarget, m_pTemp, sizeof(unsigned short)*m_nLookupLength);
		delete[] m_pTemp;
		m_pTemp = NULL;
	}
}

void CISigmoidExpand::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CISigmoidExpand& CISigmoidExpand::operator=(const CISigmoidExpand& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	for (int i = 0; i < 101; i++)
	{
		m_dRescale[i] = ip.m_dRescale[i];
	}
	m_nRescalePoint = ip.m_nRescalePoint;
	return *this;
}
void CISigmoidExpand::Assign(const CImageProcessing& ip)
{
	CISigmoidExpand* pIP = (CISigmoidExpand*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	for (int i = 0; i < 101; i++)
	{
		m_dRescale[i] = pIP->m_dRescale[i];
	}
	m_nRescalePoint = pIP->m_nRescalePoint;
}
void CISigmoidExpand::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nRescalePoint = msg.m_nRescalePoint;
}

void CISigmoidExpand::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
{
	int nWidth = src.cols, nHeight = src.rows;
	int nLength = nWidth * nHeight;
	BYTE* pData = src.data;
	for (int i = 0; i < nLength; i++)
	{
		unsigned short pBlock = 0, Lookup = 0;
		memcpy(&pBlock, &pData[i * 2], 2);
		if (nMax > 0)
		{
			if (pBlock >= nMax) pBlock = nMax - 1;
		}
		else
			if (pBlock > 65535) pBlock = 65535;

		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2], &Lookup, 2);
	}
}