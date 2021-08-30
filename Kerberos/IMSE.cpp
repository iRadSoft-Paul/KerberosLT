#include "stdafx.h"
#include "IMSE.h"
#include "UniDataBox.h"

CIMSE::CIMSE()
{
	m_nType = IP_MULTISCALE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	int j = 1;
	for (int i = 0; i < 50; i++)
	{
		//m_dMultiscale[i] = 1.0 + (0.01* i );
		m_dMultiscale[i] = 1.0 + (0.1* i);
	}
	m_nMultiscalePoint = 5;
	m_nMultiscaleDepth = 5;
}


CIMSE::~CIMSE()
{
}

void CIMSE::Clean()
{

}

//void CIMSE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matDest4, matRaw;
//	double dMSE = 1.0, dDepth = pImage->m_nMaxValue, dSlope = 1.0;
//	
//	if (m_bUse == TRUE)
//	{
//		matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//		matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//		matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//		matDest4.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//		matRaw.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
//		{
//			cv::Size cvSize1, cvSize2, cvSize3, cvSize4;
//			cvSize1.width = 3;
//			cvSize1.height = cvSize1.width;
//			cvSize2.width = 5;
//			cvSize2.height = cvSize2.width;
//			cvSize3.width = 7;
//			cvSize3.height = cvSize3.width;
//			cvSize4.width = 9;
//			cvSize4.height = cvSize4.width;
//			GaussianBlur(pImage->m_matRaw, matDest, cvSize1, 2);
//			GaussianBlur(pImage->m_matRaw, matDest2, cvSize2, 2);
//			GaussianBlur(pImage->m_matRaw, matDest3, cvSize3, 2);
//			GaussianBlur(pImage->m_matRaw, matDest4, cvSize4, 2);
//			
//			matDest = pImage->m_matRaw - matDest;
//			matDest2 = pImage->m_matRaw - matDest2;
//			matDest3 = pImage->m_matRaw - matDest3;
//			matDest4 = pImage->m_matRaw - matDest4;
//
//			//matRaw = matDest + matDest2;
//			matRaw = matDest + matDest2 + matDest3 + matDest4;
//
//			cv::addWeighted(pImage->m_matRaw, 1, matRaw, 5.0, 0.0, matDest);
//			pImage->m_matRaw = matDest;
//		}
//		matRaw.release();
//		matDest.release();
//		matDest2.release();
//		matDest3.release();
//	}
//}

//210728 backup run(01:45) for Laplacian Pyramid.
//void CIMSE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matRaw;
//	double dMSE = 1.0, dDepth = pImage->m_nMaxValue, dSlope = 1.0;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
//		{
//			/////////////////////////////////////////////////////////////////////////////////
//			// Laplacian Pyramid.
//				matDest = LaplacianPyramid(pImage, m_nMultiscaleDepth);
//			/////////////////////////////////////////////////////////////////////////////////
//
////			cv::addWeighted(pImage->m_matRaw, 1, matRaw, 1, 0.0, matDest);
//			pImage->m_matRaw = matDest;
//
//			matRaw.release();
//			matDest.release();
//			matDest2.release();
//			matDest3.release();
//		}
//	}
//}

void CIMSE::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matDest3, matRaw;
	double dMSE = 1.0, dDepth = pImage->m_nMaxValue, dSlope = 1.0;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			/////////////////////////////////////////////////////////////////////////////////
			// Laplacian Pyramid.
			//	matDest = LaplacianPyramid(pImage, m_nMultiscaleDepth);
			/////////////////////////////////////////////////////////////////////////////////

			/////////////////////////////////////////////////////////////////////////////////
			//int nDiamenter = 500, nGradient = 1, nCenter = m_nMultiscalePoint * 1000;
			//double dStrength = m_nMultiscaleDepth * 0.02;
			//matDest = EnhanceContrast(pImage, nDiamenter, nGradient, nCenter, dStrength);
			/////////////////////////////////////////////////////////////////////////////////

			////////////////////////////////////////////////////////////////////////////////
			// Comment Start
			Mat table(1, dDepth, CV_16U);
			double dMin = 0.0;
			double dMax = 0.0;
			// 1. Inverse & check min/max
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			dDepth = dMax;
			unsigned short usTemp = 0;
			unsigned short* usTable = new unsigned short[dDepth];

			double dGamma = 1.0;

			double dMultiPoint = m_dMultiscale[m_nMultiscalePoint];

			dGamma *= dMultiPoint;

			double dMultiValue = m_nMultiscaleDepth;		dMultiValue /= 10.0;

			for (int i = 0; i < dDepth; ++i)
			{
				usTemp = (saturate_cast<unsigned short> (pow(i / dDepth, dGamma)*dDepth)* dMultiValue);
				//usTemp = (saturate_cast<unsigned short> (pow(i / dDepth, dGamma)*dDepth) * 1);
				if (usTemp >= dDepth)
				{
					usTemp = dDepth - 1;
				}
				usTable[i] = usTemp;
				//CString str;
				//str.Format(L"MSE Value : %05d\n", usTemp);
				//UniTrace(str);
			}

			if (pImage != NULL)
			{
				matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				LUT16(pImage->m_matRaw, matDest, usTable, dMax);
				matDest.convertTo(matDest2, -1, 0.35, 0.0);
				//matDest.convertTo(matDest2, -1, 1, 0.0);
				//pImage->m_matRaw += matDest2;
				matRaw.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matRaw = matDest2;
				matDest.release();
				matDest2.release();
				matDest3.release();
			}
			delete[] usTable;
			// Comment End
			////////////////////////////////////////////////////////////////////////////////
			//Mat m_mask_v, m_mask_h;

			//matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			//matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			//matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);

			///*float sobel_v[9] = { -1, 0, 1, -2, 0, 2, -1, 0, 1 };
			//float sobel_h[9] = { -1, -2, -1, 0, 0, 0, 1, 2, 1 };*/
			//float sobel_v[9] = { -3, 0, 3, -10, 0, 10, -3, 0, 3 };
			//float sobel_h[9] = { -3, -10, -3, 0, 0, 0, 3, 10, 3 };

			//m_mask_v = Mat(3, 3, CV_32F, sobel_v);
			//m_mask_h = Mat(3, 3, CV_32F, sobel_h);

			///*filter2D(pImage->m_matRaw, matDest, -1, m_mask_v, Point(-1, -1), 0, BORDER_DEFAULT);
			//filter2D(pImage->m_matRaw, matDest2, -1, m_mask_v, Point(-1, -1), 0, BORDER_DEFAULT);*/
			//filter2D(matRaw, matDest, -1, m_mask_v, Point(-1, -1), 0, BORDER_DEFAULT);
			//filter2D(matRaw, matDest2, -1, m_mask_v, Point(-1, -1), 0, BORDER_DEFAULT);
			//matDest3 = matDest + matDest2;

			//cv::Size cvSize;
			//cvSize.width = 21;
			//cvSize.height = cvSize.width;
			//GaussianBlur(matDest3, matDest2, cvSize, 2);

			//cv::addWeighted(pImage->m_matRaw, 1, matDest2, 0.1, 0.0, matDest);


			cv::addWeighted(pImage->m_matRaw, 1, matRaw, 1, 0.0, matDest);
			pImage->m_matRaw = matDest;



			////////////////////////////////////////////////////////////////////////////////
			//pImage->m_matRaw.convertTo(matDest, -1, 1.5, 0.0);

			//matDest2 = matDest - pImage->m_matRaw;

			//pImage->m_matRaw = matDest2;
			//pImage->m_matRaw += matDest;


			//matDest = matDest.mul(2.0);
			//cv::add(pImage->m_matRaw, matDest, pImage->m_matRaw);
			//Mat table(1, dDepth, CV_16U);
			//double dMin = 0.0;
			//double dMax = 0.0;
			//// 1. Inverse & check min/max
			//minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			//dDepth = dMax;
			//unsigned short* usTable = new unsigned short[dDepth];


			//if (m_nMultiscalePoint > 50)
			//	dSlope = m_dMultiscale[m_nMultiscalePoint ];


			//for (int i = 0; i < dDepth; ++i)
			//{
			//	//p[i] = saturate_cast<unsigned short> (pow(i / 65535.0, dGamma)*65535.0);
			//	usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
			//}

			//if (pImage != NULL)
			//{
			//	matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
			//	//LUT16(pImage->m_matRaw, matDest, table);
			//	LUT16(pImage->m_matRaw, matDest, usTable);
			//	pImage->m_matRaw = matDest;
			//}
			//delete[] usTable;
			matRaw.release();
			matDest.release();
			matDest2.release();
			matDest3.release();
		}
	}
}
void CIMSE::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIMSE& CIMSE::operator=(const CIMSE& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	for (int i = 0; i < 50; i++)
	{
		m_dMultiscale[i] = ip.m_dMultiscale[i];
	}
	m_nMultiscalePoint = ip.m_nMultiscalePoint;
	m_nMultiscaleDepth = ip.m_nMultiscaleDepth;
	return *this;
}
void CIMSE::Assign(const CImageProcessing& ip)
{
	CIMSE* pIP = (CIMSE*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	for (int i = 0; i < 50; i++)
	{
		m_dMultiscale[i] = pIP->m_dMultiscale[i];
	}
	m_nMultiscalePoint = pIP->m_nMultiscalePoint;
	m_nMultiscaleDepth = pIP->m_nMultiscaleDepth;
}
void CIMSE::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nMultiscalePoint = msg.m_nMultiscalePoint;
	m_nMultiscaleDepth = msg.m_nMultiscaleDepth;
}

void CIMSE::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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
			if (pBlock >= nMax)
			{
				pBlock = nMax - 1;
			}
		}
		else
			if (pBlock > 65535)
			{
				pBlock = 65535;
			}

		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2], &Lookup, 2);
		//if (Lookup > nMax)
		//{
		//	CString strDisp;
		//	strDisp.Format(L"Block:%d, Lookup: %d\n", pBlock, Lookup);
		//	UniTrace(strDisp);
		//}
	}
}

Mat CIMSE::LaplacianPyramid(CUniImage* pImage, int nLevel)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	const int nMaxLevel = 10;
	double dMin = 0.0, dMax = 0.0, dMultiscale = 1.0;
	Mat pyrDownMat[nMaxLevel], pyrUpMat[nMaxLevel], cvLaplacian[nMaxLevel], LaplacianPy[nMaxLevel];
	Mat Laplacian, Tmp, Tmp2, TopLayer, matLUT;
	if (nLevel > 10) nLevel = 10;

	pyrDownMat[0] = pImage->m_matRaw;
	for (int i = 0; i < nLevel - 1; i++)
	{
		//cv::pyrDown(pyrDownMat[i], pyrDownMat[i + 1], Size(pyrDownMat[i].cols / 2, pyrDownMat[i].rows / 2));
		cv::pyrDown(pyrDownMat[i], pyrDownMat[i + 1]);
	}

	pyrUpMat[nLevel - 1] = pyrDownMat[nLevel - 1];
	for (int i = nLevel - 1; i > 0; i--)
	{
		//cv::pyrUp(pyrUpMat[i], pyrUpMat[i-1]);
		//cv::pyrUp(pyrDownMat[i], pyrUpMat[i - 1], Size(pyrDownMat[i].cols * 2, pyrDownMat[i].rows * 2));
		cv::pyrUp(pyrDownMat[i], pyrUpMat[i - 1]);
		LaplacianPy[i-1] = pyrDownMat[i - 1] - pyrUpMat[i - 1];
	}
	Mat curImg, upImg;
	curImg = pyrDownMat[nLevel - 1];
	for (int i = nLevel - 1; i > 0; i--)
	{
		cv::pyrUp(curImg, upImg, LaplacianPy[i - 1].size());

//		LaplacianPy[i - 1] *= 3;

		if (i == 1)
		{
			cv::Size cvSize;
			cvSize.width = 3;
			cvSize.height = cvSize.width;
			//GaussianBlur(LaplacianPy[i - 1], LaplacianPy[i - 1], cvSize, 2); // mask gaussian

			minMaxLoc(LaplacianPy[i - 1], &dMin, &dMax);
			unsigned short* usTableGaussian = NULL;

			usTableGaussian = CreateGammaTable(0, dMax, 15, TRUE);
			matLUT.create(LaplacianPy[i - 1].rows, LaplacianPy[i - 1].cols, CV_16U);
			LUT16(LaplacianPy[i - 1], matLUT, usTableGaussian, dMax);
			delete[]usTableGaussian;

			LaplacianPy[i - 1] = matLUT.clone();
			matLUT.release();


			minMaxLoc(upImg, &dMin, &dMax);
			//unsigned short* usTableGaussian = NULL;
			usTableGaussian = NULL;
						
			//usTableGaussian = CreateGammaTable(dMin, dMax, dMultiscale, TRUE);
			usTableGaussian = CreateGammaTable(0, dMax, 0.75, TRUE);
			matLUT.create(upImg.rows, upImg.cols, CV_16U);
			LUT16(upImg, matLUT, usTableGaussian, dMax);
			delete[]usTableGaussian;

			upImg = matLUT.clone();
			matLUT.release();
			//float weights5[9] = { 0, -1, 0, -1, 5, -1, 0, -1, 0 };
			//Mat m_mask5 = Mat(3, 3, CV_32F, weights5);
			//filter2D(upImg, upImg, -1, m_mask5, Point(-1, -1), 0, BORDER_DEFAULT);

		}
		if (i == 2)
		{
			minMaxLoc(upImg, &dMin, &dMax);
			unsigned short* usTableGaussian = NULL;
			usTableGaussian = CreateGammaTable(0, dMax, 0.75, TRUE);
			matLUT.create(upImg.rows, upImg.cols, CV_16U);
			LUT16(upImg, matLUT, usTableGaussian, dMax);
			delete[]usTableGaussian;

			upImg = matLUT.clone();
			matLUT.release();
		}
		if (i == 3)
		{

		}

		CStringA strA;
		strA.Format("Laplacian[%d]", i - 1);
		//pBox->display16UC1(LaplacianPy[i - 1], strA, 2);
			

		curImg = upImg + LaplacianPy[i - 1];
	}
//	return LaplacianPy[0];
	return curImg;
//	for (int i = 0; i < nLevel - 1; i++)
//	{
//		CStringA str;
//		str.Format("Laplacian %d Level", i);
//		cv::resize(pyrDownMat[i], Tmp, cv::Size(pyrUpMat[i].cols, pyrUpMat[i].rows), 0.0, 0.0, INTER_CUBIC);
//		subtract(Tmp, pyrUpMat[i], LaplacianPy[i]);
//		//ShowImage16(LaplacianPy[i], str, 1);
//	}
//	Tmp = pyrUpMat[nLevel - 1];
////	Mat mulValue(pImage->m_nOriWidth, pImage->m_nOriHeight, CV_16UC1, Scalar(2.0));
//
//	dMultiscale = m_dMultiscale[m_nMultiscalePoint];
//	CString strTrace;
//	strTrace.Format(L"CIMSE::Run::(m_nMultiscalePoint:dMultiscale Value) : (%d:%f)\n", m_nMultiscalePoint, dMultiscale);
//	UniTrace(strTrace);
//	for (int i = nLevel - 1; i > 0; i--)
//	{
//
//		TopLayer = Tmp;
//		cv::pyrUp(TopLayer, Tmp);
//		//Tmp is Gaussian. >>> Lookup Table adjust
//		minMaxLoc(Tmp, &dMin, &dMax);
//		unsigned short* usTableGaussian = NULL;
//		dMultiscale = m_dMultiscale[m_nMultiscalePoint];
//		
//		//usTableGaussian = CreateGammaTable(dMin, dMax, dMultiscale, TRUE);
//		usTableGaussian = CreateGammaTable(0, dMax, dMultiscale, TRUE);
//		//cv::boxFilter(Tmp, Tmp, -1, cv::Size(5, 5));
//		matLUT.create(Tmp.rows, Tmp.cols, CV_16U);
//		LUT16(Tmp, matLUT, usTableGaussian, dMax);
//		delete []usTableGaussian;
//
//		
//		//////////////////////////////////////////////////////////////////
//		cv::resize(matLUT, Tmp2, cv::Size(LaplacianPy[i-1].cols, LaplacianPy[i-1].rows), 0.0, 0.0, INTER_CUBIC);
//
//		// LaplacianPy[i-1] is Laplician >>> Look Table adjust with min max
//		minMaxLoc(LaplacianPy[i - 1], &dMin, &dMax);
//		unsigned short* usTableLaplacian = NULL;
//		dMultiscale = (m_dMultiscale[m_nMultiscalePoint] /2);
//
//		//usTableLaplacian = CreateGammaTable(dMin, dMax, dMultiscale, FALSE);
//		usTableLaplacian = CreateGammaTable(0, dMax, dMultiscale, FALSE);
//		matLUT.release();
//		matLUT.create(Tmp2.rows, Tmp2.cols, CV_16U);
//		LUT16(LaplacianPy[i - 1], matLUT, usTableLaplacian, dMax);
//		delete[] usTableLaplacian;
//		//////////////////////////////////////////////////////////////////
//		//add(Tmp2, matLUT, Tmp);
//		add(Tmp2, LaplacianPy[i - 1], Tmp);
//	}
	Laplacian = Tmp;
	return Laplacian;
}

unsigned short* CIMSE::CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse)
{
	//double dBitDepth = dMax - dMin;
	double dBitDepth = dMax;
	unsigned short* usTable = new unsigned short[dBitDepth];
	double dGammaUse = 1.0;
	if (bReverse == TRUE) // Gaussian
	{
		dGammaUse = dGamma;
		for (int i = 0; i < dBitDepth; ++i)
		{
			usTable[i] = saturate_cast<unsigned short> (pow(i / dBitDepth, dGammaUse)*dBitDepth) + dMin;
		}
	}
	else // Laplacian
	{
		dGammaUse = 1.0 / dGamma;
		for (int i = 0; i < dBitDepth; ++i)
		{
			usTable[i] = saturate_cast<unsigned short> (pow(i / dBitDepth, dGammaUse)*dBitDepth + dMin);
		}
	}
	return usTable;
}

Mat CIMSE::EnhanceContrast(CUniImage* pImage, int nDiameter, int nGradient, int nCenter, double dStrength)
{
	double dMin = 0.0, dMax = 0.0, dMultiscale = 1.0;

	minMaxLoc(pImage->m_matRaw, &dMin, &dMax);

	int nDepth = dMax;

	int nHalf = nDepth / 2;

	unsigned short* usTable = new unsigned short[dMax];

	for (int i = 0; i < nDepth; i++)
	{
		double radius = 0, D = 30, n = 1.0;
		double dDiameter = nDiameter;
		radius = (double) sqrt(pow((i - nCenter), 2.0));

		int nVal = (nDepth / (1 + pow((double)(radius / dDiameter), (double)(2 * nGradient)))) * dStrength;

		usTable[i] = nVal;
	}

	Mat matGraph(256, 256, CV_8UC1, Scalar(0));
	for (int i = 0; i < 256; i++)
	{
		int nVal = usTable[i * 130]; // 130 only for 32767 max value
		int nIndex = nVal / 255;
		nIndex = 255 - nIndex;
		if (nIndex < 0) nIndex = 0;
		matGraph.at<uchar>(nIndex, i) = 255;
	}
	cv::imshow("Enhancement Graph", matGraph);

	Mat matLUT;
	matLUT.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	LUT16(pImage->m_matRaw, matLUT, usTable);
	delete[]usTable;

	return matLUT;
}