#include "stdafx.h"
#include "IGamma.h"
#include <random>

CIGamma::CIGamma()
{
	m_nType = IP_GAMMA;
	m_nIndex = 0;
	m_bUse = FALSE;	
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	int j = 1;
	for (int i = 50; i < 101; i++)
	{
		m_dGamma[i] = 1.0 + (0.015* (i - 50));
		m_dGamma[50 - j++] = 1.0 / m_dGamma[i];
	}
	m_nGammaPoint = 50;
}


CIGamma::~CIGamma()
{

}
void CIGamma::Clean()
{

}
//void CIGamma::Run(CUniImage* pImage)
//{
//	Mat matDest;
//	double dGamma = 1.0, dDepth = pImage->m_nMaxValue;
//	if (m_bUse == TRUE)
//	{
//		Mat table(1, dDepth, CV_16U);
//		double dMin = 0.0;
//		double dMax = 0.0;
//		// 1. Inverse & check min/max
//		minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
//		dDepth = dMax;
//		//unsigned short usTable[dDepth] = { 0. };
//		unsigned short* usTable = new unsigned short[dDepth];
//		//unsigned short* p = (unsigned short*)table.ptr();
//
//		if (m_nGammaPoint > 50)
//			dGamma = m_dGamma[m_nGammaPoint - 1];
//		else if (m_nGammaPoint == 50)
//			dGamma = 1.0;
//		else
//			dGamma = m_dGamma[m_nGammaPoint];
//		CString strTrace;
//		strTrace.Format(L"CIGamma::Run::(m_nGammaPoint:dGamma Value) : (%d, %f)\n", m_nGammaPoint, dGamma);
//		UniTrace(strTrace);
//		for (int i = 0; i < dDepth; ++i)
//		{
//			//p[i] = saturate_cast<unsigned short> (pow(i / 65535.0, dGamma)*65535.0);
//			double dValue = saturate_cast<unsigned short> (pow(i / dDepth, dGamma)*dDepth);
//			dValue = (dDepth - dValue) / 5;
//			if (i > 1000 && i < (dDepth/3))
//				usTable[i] = dValue;
//			else
//				usTable[i] = i;
//		}
//
//		if (pImage != NULL)
//		{
//			matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//			//LUT16(pImage->m_matRaw, matDest, table);
//			LUT16(pImage->m_matRaw, matDest, usTable);
//			cv::add(pImage->m_matRaw, matDest, pImage->m_matRaw);
//			//pImage->m_matRaw = matDest;
//		}
//		delete[] usTable;
//		matDest.release();
//	}
//}

void CIGamma::Run(CUniImage* pImage)
{
	Mat matDest;
	double dGamma = 1.0, dDepth = pImage->m_nMaxValue;
	std::gamma_distribution<double> distribution(2.0, 2.0);
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			Mat table(1, dDepth, CV_16U);
			double dMin = 0.0;
			double dMax = 0.0;
			// 1. Inverse & check min/max
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			dDepth = dMax;
			//unsigned short usTable[dDepth] = { 0. };
			unsigned short* usTable = new unsigned short[dDepth];
			//unsigned short* p = (unsigned short*)table.ptr();

			if (m_nGammaPoint > 50)
				dGamma = m_dGamma[m_nGammaPoint - 1];
			else if (m_nGammaPoint == 50)
				dGamma = 1.0;
			else
				dGamma = m_dGamma[m_nGammaPoint];

			dGamma *= 1;
			CString strTrace;
			strTrace.Format(L"CIGamma::Run::(m_nGammaPoint:dGamma Value) : (%d, %f)\n", m_nGammaPoint, dGamma);
			UniTrace(strTrace);
			for (int i = 0; i < dDepth; ++i)
			{
				//p[i] = saturate_cast<unsigned short> (pow(i / 65535.0, dGamma)*65535.0);
				usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dGamma)*dDepth);
			}

			if (pImage != NULL)
			{
				matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				//LUT16(pImage->m_matRaw, matDest, table);
				LUT16(pImage->m_matRaw, matDest, usTable, dMax);
				pImage->m_matRaw = matDest;
			}
			delete[] usTable;
			matDest.release();
		}
	}
}
void CIGamma::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIGamma& CIGamma::operator=(const CIGamma& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	for (int i = 0; i < 101; i++)
	{
		m_dGamma[i] = ip.m_dGamma[i];
	}	
	m_nGammaPoint = ip.m_nGammaPoint;
	return *this;
}
void CIGamma::Assign(const CImageProcessing& ip)
{
	CIGamma* pIP = (CIGamma*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;

	for (int i = 0; i < 101; i++)
	{
		m_dGamma[i] = pIP->m_dGamma[i];
	}
	m_nGammaPoint = pIP->m_nGammaPoint;
}
void CIGamma::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	//m_dGamma = msg.m_dGamma;
	m_nGammaPoint = msg.m_nGammaPoint;
}
void CIGamma::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
{
	int nWidth = src.cols, nHeight = src.rows;
	int nLength = nWidth * nHeight;
	BYTE* pData = src.data;
	for (int i = 0; i < nLength; i++)
	{
		unsigned short pBlock = 0, Lookup = 0;
		memcpy(&pBlock, &pData[i*2], 2);
		if (nMax > 0)
		{
			if (pBlock >= nMax) pBlock = nMax - 1;
		}
		else
			if (pBlock > 65535) pBlock = 65535;
		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2] , &Lookup, 2);
	}
}