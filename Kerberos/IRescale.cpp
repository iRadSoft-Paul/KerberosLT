#include "stdafx.h"
#include "IRescale.h"


CIRescale::CIRescale()
{
	m_nType = IP_RESCALE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	int j = 1;
	for (int i = 50; i < 101; i++)
	{
		m_dRescale[i] = 1.0 + (0.5* (i - 50));
		//m_dRescale[i] = 1.0 + (2* (i - 50));
		m_dRescale[50 - j++] = 1.0 / m_dRescale[i];
	}
	m_nRescalePoint = 50;

	m_nMask = 20;
	m_bMask = FALSE;
}


CIRescale::~CIRescale()
{
}

void CIRescale::Clean()
{

}
__int64 CIRescale::GetCDF(CUniImage* pImage)
{
	Mat matDest;
	double dRescale = 1.0, dDepth = pImage->m_nMaxValue;
	if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
	{
		Mat table(1, dDepth, CV_16U);
		double dMin = 0.0;
		double dMax = 0.0;
		// 1. Inverse & check min/max
		minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
		dDepth = dMax;

		unsigned short* usTable = new unsigned short[dDepth];
		memset(usTable, 32766, sizeof(unsigned short)* dDepth);
		for (int i = 0; i < dDepth; ++i)
		{
			usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, 30)*dDepth);
		}
		matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
		LUT16(pImage->m_matRaw, matDest, usTable, dDepth - 1);

		int nWidth = pImage->m_matRaw.cols / 4;
		int nHeight = pImage->m_matRaw.rows / 4;

		cv::resize(matDest, matDest, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_NEAREST);

		unsigned char* pData = matDest.data;

		__int64 nSum = 0, nCount = 0, nSize = nWidth* nHeight;
		for (int i = 0; i < nSize; i++)
		{
			unsigned short block = 0;
			memcpy(&block, &pData[i * 2], 2);
			if (block > 100)
			{
				nCount++;
				nSum += block;
			}
		}
		int nAve = nSum / nCount;
		pImage->m_nAveBright = nAve;
	}

	return 0;
}
void CIRescale::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matDest3, matDest4, matDest5, matDestBright;
	double dRescale = 1.0, dDepth = pImage->m_nMaxValue;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			//GetCDF(pImage);

			Mat table(1, dDepth, CV_16U);
			double dMin = 0.0;
			double dMax = 0.0;
			// 1. Inverse & check min/max
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			dDepth = dMax;

			unsigned short* usTable = new unsigned short[dDepth];
			unsigned short* usTable2 = new unsigned short[dDepth];
			//unsigned short* usTable = new unsigned short[65536];
			//unsigned short* usTable2 = new unsigned short[65536];


			memset(usTable, 32766, sizeof(unsigned short)* dDepth);
			memset(usTable2, 32766, sizeof(unsigned short)* dDepth);
			//memset(usTable, 65535, sizeof(unsigned short)* 65536);
			//memset(usTable2, 65535, sizeof(unsigned short)* 65536);


			if (m_nRescalePoint > 50)
				dRescale = m_dRescale[m_nRescalePoint];
			else if (m_nRescalePoint == 50)
				dRescale = 1.0;
			else
				dRescale = m_dRescale[m_nRescalePoint];

			CString strTrace;
			strTrace.Format(L"CIRescale::Run::(RescalePoint:Rescale Value) : (%d:%f)\n", m_nRescalePoint, dRescale);
			UniTrace(strTrace);
			//int nMax = 0;
			//double dPeak = dDepth * 0.99;
			dRescale *= 1;
			for (int i = 0; i < dDepth; ++i)
			{
				//usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
				usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
				if (m_nMask >= 20)
				{
					usTable2[i] = saturate_cast<unsigned short> (pow(i / dDepth, m_nMask)*dDepth);
				}
				
				//if (i > dPeak)
				//{
				//	int nPeak = dPeak;
				//	usTable[i] = usTable[nPeak];
				//}
			}

			if (pImage != NULL)
			{
				matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest4.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest5.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);

				//LUT16(pImage->m_matRaw, matDest, table);
				LUT16(pImage->m_matRaw, matDest, usTable, dDepth - 1);

				if (m_nMask >= 20)
				{
					LUT16(pImage->m_matRaw, matDest2, usTable2, dDepth - 1);
					pImage->m_matRaw = matDest; // original rescale
					matDest3 = matDest2; // mask
					

					cv::addWeighted(pImage->m_matRaw, 1.0, matDest2, 1.0, 0.0, matDest2); // raw (rescale) + Mask
					////////////////////////////////////////////////////////////////////////////
					//double dMin2 = 0.0, dMax2 = 0.0, dRate = 1.0;
					//minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
					//minMaxLoc(matDest3, &dMin2, &dMax2);
					//dRate = dMax / dMax2;

					cv::addWeighted(pImage->m_matRaw, 1.0, matDest3, -0.5, 0.0, matDest4); // originally -0.5
					//cv::addWeighted(pImage->m_matRaw, 1.0, matDest3, -0.5, 0.0, matDest4); // originally -0.5
					////////////////////////////////////////////////////////////////////////////
					// Test enhance chest.
					matDest5 = matDest4;

					//Mat matShow;
					//matShow.create(pImage->m_nOriWidth, pImage->m_nOriHeight, CV_8U);
					//matDest5.convertTo(matShow, CV_8U, 0.1);
					//cv::resize(matShow, matShow, cv::Size(matShow.cols / 4, matShow.rows / 4), 0, 0, INTER_AREA);
					//imshow("Convert1", matShow);
					//waitKey();

					minMaxLoc(matDest5, &dMin, &dMax);
					Invert(&matDest5, dMin, dMax);
					
					//matDest5 *= (0.1);
					/*matDest5.convertTo(matShow, CV_8U, 0.1);
					cv::resize(matShow, matShow, cv::Size(matShow.cols / 4, matShow.rows / 4), 0, 0, INTER_AREA);
					imshow("Convert2", matShow);
					waitKey();*/
					matDest5 *= 0.65;
					/*matDest5.convertTo(matShow, CV_8U, 0.1);
					cv::resize(matShow, matShow, cv::Size(matShow.cols / 4, matShow.rows / 4), 0, 0, INTER_AREA);
					imshow("Convert3", matShow);
					waitKey(); */
					minMaxLoc(matDest5, &dMin, &dMax);
					Invert(&matDest5, dMin, dMax);
	
					//matDest5.convertTo(matShow, CV_8U, 0.1);
					//cv::resize(matShow, matShow, cv::Size(matShow.cols / 4, matShow.rows / 4), 0, 0, INTER_AREA);
					//imshow("Convert4", matShow);
					//waitKey();

					cv::addWeighted(matDest4, 1.0, matDest5, 1.0, 0.0, matDest4); // originally -0.5
					// Test enhance chest.
					////////////////////////////////////////////////////////////////////////////
					cv::addWeighted(matDest2, 1.0, matDest4, 1.0, 0.0, matDest2); // ( raw(rescale) + Mask ) - 
					//cv::addWeighted(pImage->m_matRaw, 1.0, matDest4, 1.0, 0.0, matDest2); // ( raw(rescale) + Mask ) - 

					////////////////////////////////////////////////////////////////////////////
					//pImage->m_matRaw = matDest2;
					pImage->m_matRaw = matDest2;
				}
				else
				{
					pImage->m_matRaw = matDest;
				}
				// Divided by 4


			}
			delete[] usTable;
			delete[] usTable2;
			matDest.release();
			matDest2.release();
			matDest3.release();
			matDest4.release();
			matDest5.release();
		}
	}


	//	//Mat matDest, matDest2, matDest3, matDest4;

	//if (m_bUse == TRUE)
	//{
	//	if (pImage != NULL)
	//	{
	//		Mat grad_x, grad_y, grad_x1, grad_y1, abs_xy;
	//		Mat abs_grad_x, abs_grad_y;
	//		Sobel(pImage->m_matRaw, grad_x, CV_16S, 1, 0, 3, 1, 0, BORDER_DEFAULT);
	//		Sobel(pImage->m_matRaw, grad_y, CV_16S, 0, 1, 3, 1, 0, BORDER_DEFAULT);
	//		convertScaleAbs(grad_x, abs_grad_x);
	//		convertScaleAbs(grad_y, abs_grad_y);
	//		addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, abs_xy);
	//		cv::resize(abs_xy, matDest2, cv::Size(abs_xy.cols / 4, abs_xy.rows / 4), 0, 0, INTER_AREA);
	//		imshow("Sobel1", matDest2);
	//		waitKey();

	//		Sobel(abs_xy, grad_x1, CV_16S, 1, 0, 3, 1, 0, BORDER_DEFAULT);
	//		Sobel(abs_xy, grad_y1, CV_16S, 0, 1, 3, 1, 0, BORDER_DEFAULT);

	//		convertScaleAbs(grad_x1, abs_grad_x);
	//		convertScaleAbs(grad_y1, abs_grad_y);
	//		addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, matDest4);
	//		//boxFilter(matDest4, matDest, -1, cv::Size(8, 8));

	//		GaussianBlur(matDest4, matDest, cv::Size(5, 5), 2);


	//		cv::resize(matDest, matDest2, cv::Size(matDest.cols / 4, matDest.rows / 4), 0, 0, INTER_AREA);
	//		imshow("Laplacian", matDest2);
	//		waitKey();
	//		matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	//		for (int i = 0; i < pImage->m_matRaw.cols*pImage->m_matRaw.rows; i++)
	//		{
	//			unsigned short brick = 0;
	//			memcpy(&brick, &matDest.data[i], sizeof(unsigned char));
	//			memcpy(&matDest3.data[i * 2], &brick, sizeof(unsigned short));
	//		}
	//		//boxFilter(matDest3, matDest4, -1, cv::Size(12, 12));

	//		addWeighted(pImage->m_matRaw, 1.0, matDest3, 6.0, 0, matDest);
	//		pImage->m_matRaw = matDest.clone();

	//		// CLAHE
	//		//cv::Size tileGridSize = cv::Size(8, 8);
	//		////Ptr<cv::CLAHE> clahe = createCLAHE(m_nClahe, tileGridSize);
	//		//Ptr<cv::CLAHE> clahe = createCLAHE(1000, tileGridSize);
	//		////clahe->setClipLimit(m_nClahe);
	//		//clahe->apply(pImage->m_matRaw, matDest);

	//		//matDest = equalizeHistogram(pImage);
	//		//pImage->m_matRaw = matDest.clone();

	//		/*add(pImage->m_matRaw, matDest, matDest2);
	//		pImage->m_matRaw = matDest2.clone();*/
	//		pImage->m_matRaw = matDest.clone();

	//		matDest2.release();
	//		matDest3.release();
	//		matDest4.release();
	//		grad_x.release(); grad_y.release();
	//		abs_grad_x.release(); abs_grad_y.release();
	//	}
	//	matDest.release();
	//}
}

/*
void CIRescale::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matDest3, matDest4;
	double dRescale = 1.0, dDepth = pImage->m_nMaxValue;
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

			unsigned short* usTable = new unsigned short[dDepth];
			unsigned short* usTable2 = new unsigned short[dDepth];
			//unsigned short* usTable = new unsigned short[65536];
			//unsigned short* usTable2 = new unsigned short[65536];


			memset(usTable, 32766, sizeof(unsigned short)* dDepth);
			memset(usTable2, 32766, sizeof(unsigned short)* dDepth);
			//memset(usTable, 65535, sizeof(unsigned short)* 65536);
			//memset(usTable2, 65535, sizeof(unsigned short)* 65536);


			if (m_nRescalePoint > 50)
				dRescale = m_dRescale[m_nRescalePoint];
			else if (m_nRescalePoint == 50)
				dRescale = 1.0;
			else
				dRescale = m_dRescale[m_nRescalePoint];

			CString strTrace;
			strTrace.Format(L"CIRescale::Run::(RescalePoint:Rescale Value) : (%d:%f)\n", m_nRescalePoint, dRescale);
			UniTrace(strTrace);
			//int nMax = 0;
			//double dPeak = dDepth * 0.99;
			dRescale *= 1;
			for (int i = 0; i < dDepth; ++i)
			{
				//usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
				usTable[i] = saturate_cast<unsigned short> (pow(i / dDepth, dRescale)*dDepth);
				if (m_nMask >= 20)
				{
					usTable2[i] = saturate_cast<unsigned short> (pow(i / dDepth, m_nMask)*dDepth);
				}

				//if (i > dPeak)
				//{
				//	int nPeak = dPeak;
				//	usTable[i] = usTable[nPeak];
				//}
			}

			if (pImage != NULL)
			{
				matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest2.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				matDest4.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
				//LUT16(pImage->m_matRaw, matDest, table);
				LUT16(pImage->m_matRaw, matDest, usTable, dDepth - 1);
				if (m_nMask >= 20)
				{
					LUT16(pImage->m_matRaw, matDest2, usTable2, dDepth - 1);
					pImage->m_matRaw = matDest; // original rescale
					matDest3 = matDest2; // mask

										 // Clahe
										 //cv::Size tileGridSize = cv::Size(8, 8);
										 //Ptr<cv::CLAHE> clahe = createCLAHE(0.3, tileGridSize);
										 //clahe->setClipLimit(0.3); // 0.1 ~ 2.0
										 //clahe->apply(matDest3, matDest4);
										 //cv::add(pImage->m_matRaw, matDest4, matDest2);
										 // Clahe

										 // Gaussian

										 //cv::Size cvSize;
										 //cvSize.width = 15;
										 //cvSize.height = cvSize.width;
										 //GaussianBlur(matDest3, matDest2, cvSize, 2); // mask gaussian
										 // Gaussian


					cv::addWeighted(pImage->m_matRaw, 1.0, matDest2, 1.0, 0.0, matDest2); // raw (rescale) + Mask
																						  ////////////////////////////////////////////////////////////////////////////

					cv::addWeighted(pImage->m_matRaw, 1.0, matDest3, -0.5, 0.0, matDest4); // originally -0.5
					cv::addWeighted(matDest2, 1.0, matDest4, 1.0, 0.0, matDest2); // ( raw(rescale) + Mask ) - 
																				  //cv::addWeighted(pImage->m_matRaw, 1.0, matDest4, 1.0, 0.0, matDest2); // ( raw(rescale) + Mask ) - 

																				  ////////////////////////////////////////////////////////////////////////////
																				  //pImage->m_matRaw = matDest2;
					pImage->m_matRaw = matDest2;
				}
				else
				{
					pImage->m_matRaw = matDest;
				}
				// Divided by 4


			}
			delete[] usTable;
			delete[] usTable2;
			matDest.release();
			matDest2.release();
			matDest3.release();
			matDest4.release();
		}
	}
}
*/
void CIRescale::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIRescale& CIRescale::operator=(const CIRescale& ip)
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
	m_nMask = ip.m_nMask;
	m_bMask = ip.m_nMask > 0 ? TRUE : FALSE;
	return *this;
}

void CIRescale::Assign(const CImageProcessing& ip)
{
	CIRescale* pIP = (CIRescale*)&ip;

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
	m_nMask = pIP->m_nMask;
	m_bMask = pIP->m_nMask > 0 ? TRUE : FALSE;
}

void CIRescale::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nRescalePoint = msg.m_nRescalePoint;
	m_nMask = msg.m_nMask;
	m_bMask = msg.m_nMask > 0 ? TRUE : FALSE;
}

void CIRescale::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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
			if (pBlock > 65535) pBlock = 65535;

		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2], &Lookup, 2);
	}
}

void CIRescale::Invert(Mat* matRaw, double dMin, double dMax)
{
	//if (pImage != NULL)
	{
		int nWidth = matRaw->cols, nHeight = matRaw->rows;
		if (nWidth > 0 && nHeight > 0)
		{
			int nSize = nWidth * nHeight;
			unsigned short* pData = (unsigned short*)matRaw->data, usData = 0;
			for (int i = 0; i < nSize; i++)
			{
				usData = dMax - (*pData);
				if (dMax < *pData)
				{
					usData = 0;
				}
				(*pData++) = usData;
			}
		}
	}
}
