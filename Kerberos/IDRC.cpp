#include "stdafx.h"
#include "IDRC.h"
# define M_PI 3.14159265358979323846 /* pi */
# define M_E 2.7182818284590452354 /* e */
CIDRC::CIDRC()
{
	m_nType = IP_ENHANCE_DRC;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nBoxSize = 10;
	m_nStrength = 2;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}

CIDRC::~CIDRC()
{
}
void CIDRC::Clean()
{

}
void CIDRC::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matIntermediate, matMulti;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			double dMin = 0.0, dMax = 0.0;
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);

			double dGamma = 1.0 + m_nBoxSize * 0.2;
			unsigned short* pGammaTable = CreateGammaTable(dMin, dMax, dGamma);

			matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			LUT16(pImage->m_matRaw, matDest, pGammaTable, dMax);
			delete[] pGammaTable;

			//minMaxLoc(matDest, &dMin, &dMax);
			add(pImage->m_matRaw, matDest, pImage->m_matRaw);
			//pImage->m_matRaw = matDest.clone();
			//minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			matDest.release();
		}
	}
}
//void CIDRC::Run(CUniImage* pImage)
//{
//	Mat matDest, matIntermediate, matMulti;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL)
//		{
//			double dDelta = sqrt(5);
//			double dPosX = 1, dAveC = 10;
//			double dMul = -1 * pow((dPosX - dAveC), 2) / (2 * pow(dDelta, 2));
//			double dValue = 1 / (dDelta * sqrt(2 * M_PI)) * pow(M_E, dMul);
//		}
//	}
//}

void CIDRC::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIDRC& CIDRC::operator=(const CIDRC& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_nBoxSize = ip.m_nBoxSize;
	m_nStrength = ip.m_nStrength;
	return *this;
}

void CIDRC::Assign(const CImageProcessing& ip)
{
	CIDRC* pIP = (CIDRC*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_nBoxSize = pIP->m_nBoxSize;
	m_nStrength = pIP->m_nStrength;
}

void CIDRC::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nBoxSize = msg.m_nDRCBoxSize;
	m_nStrength = msg.m_nDRCStrength;
}

unsigned short* CIDRC::CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse)
{
//	double dBitDepth = dMax - dMin + 1;
	double dBitDepth = dMax + 1;
	unsigned short* usTable = new unsigned short[dBitDepth];
	unsigned short* usTable2 = new unsigned short[dBitDepth];
	unsigned short* usTable3 = new unsigned short[dBitDepth];
	double dGammaUse = 1.0;
	if (bReverse == TRUE) // Gaussian
	{
		dGammaUse = dGamma;
		for (int i = 0; i < dBitDepth; i++)
		{
			usTable[i] = (saturate_cast<unsigned short> (pow(i / dBitDepth, dGammaUse)*dBitDepth));

			//int nShare = i % 100;
			//if (nShare == 0)
			//{
			//	CString strPrint;
			//	strPrint.Format(L"Index is %d, Gamma Curve is %d\n", i, usTable[i]);
			//	UniTrace(strPrint);
			//}
		}
		for (int i = 0; i < dBitDepth; i++)
		{
			int nReverse = dBitDepth - 1 - i;
			usTable2[i] = usTable[nReverse];

			//int nShare = i % 100;
			//if (nShare == 0)
			//{
			//	CString strPrint;
			//	strPrint.Format(L"Index is %d, nReverse : %d, Reverse Gamma Curve is %d\n", i, nReverse, usTable2[i]);
			//	UniTrace(strPrint);
			//}
		}
		//for (int i = 0; i < dBitDepth; i++)
		//{
		//	int nReverse = dBitDepth - 1 - i;
		//	usTable3[nReverse] = usTable2[i];

		//	//int nShare = i % 100;
		//	//if (nShare == 0)
		//	//{
		//	//	CString strPrint;
		//	//	strPrint.Format(L"Index is %d, nReverse : %d, Reverse Gamma Curve is %d\n", i, nReverse, usTable2[i]);
		//	//	UniTrace(strPrint);
		//	//}
		//}

		//drawHist((int*)usTable, 15, L"Reverse");
		for (int i = 0; i < dBitDepth; i++)
		{
			double dGammaValue = usTable2[i], dResult = 0.0;
			
			dGammaValue /= dMax;
			dResult = (i * dGammaValue * m_nStrength);
			usTable[i] = dResult;
			//int nShare = i % 100;
			//if (nShare == 0)
			//{
			//	CString strPrint;
			//	strPrint.Format(L"Index is %d, GammaValue is %.04f, Reverse Curve : %d\n", i, dGammaValue, usTable[i]);
			//	UniTrace(strPrint);
			//}
		}
		Mat matGraph(256, 256, CV_8UC1, Scalar(0));
		/*matGraph.create(256, 256, CV_8UC3);
		for (int i = 0; i < 256; i++)
		{
			for(int j=0; j <256; j++)
				matGraph.at<CV_8UC3>(i, j) = Scalar(0, 0, 0);
		}*/
		//for (int i = 0; i < 256; i++)
		//{
		//	int nVal = usTable[i * 130]; // 130 only for 32767 max value
		//	int nIndex = nVal / 255;
		//	nIndex = 255 - nIndex;
		//	if (nIndex < 0) nIndex = 0;
		//	matGraph.at<uchar>(nIndex, i) = 255;
		//}
		//cv::imshow("Contrast", matGraph);

		//Mat matFilter1(256, 256, CV_8UC1, Scalar(0));
		//for (int i = 0; i < 256; i++)
		//{
		//	double radius, D = 30, n = 1.0;
		//	radius = (double) sqrt(pow((i - 127), 2.0) + pow((double)  (127 - 127), 2.0));

		//	int nVal = (255 / (1 + pow((double)(radius / D), (double)(2 * n))));
		//	nVal = 255 - nVal;
		//	matFilter1.at<uchar>(nVal, i) = 255;

		//}
		//cv::imshow("Butter Worth1", matFilter1);

		//Mat matFilter2(256, 256, CV_8UC1, Scalar(0));
		//for (int i = 0; i < 256; i++)
		//{
		//	double radius, D = 30, n = 1.5;
		//	radius = (double)sqrt(pow((i - 127), 2.0) + pow((double)(127 - 127), 2.0));

		//	int nVal = (255 / (1 + pow((double)(radius / D), (double)(2 * n))));
		//	nVal = 255 - nVal;
		//	matFilter2.at<uchar>(nVal, i) = 255;

		//}
		//cv::imshow("Butter Worth2", matFilter2);

		//Mat matFilter3(256, 256, CV_8UC1, Scalar(0));
		//for (int i = 0; i < 256; i++)
		//{
		//	double radius, D = 30, n = 2.0;
		//	radius = (double)sqrt(pow((i - 127), 2.0) + pow((double)(127 - 127), 2.0));

		//	int nVal = (255 / (1 + pow((double)(radius / D), (double)(2 * n))));
		//	nVal = 255 - nVal;
		//	matFilter3.at<uchar>(nVal, i) = 255;

		//}
		//cv::imshow("Butter Worth3", matFilter3);
		//	drawHist((int*)usTable, 15, L"Reverse Multiple");
	}
	else // Laplacian
	{
		dGammaUse = 1.0 / dGamma;
		for (int i = 0; i < dBitDepth; ++i)
		{
			usTable[i] = saturate_cast<unsigned short> (pow(i / dBitDepth, dGammaUse)*dBitDepth + dMin);
		}
	}
	if (usTable2 != NULL)
		delete[] usTable2;
	if (usTable3 != NULL)
		delete[] usTable3;
	return usTable;
}


void CIDRC::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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