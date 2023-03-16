#include "stdafx.h"
#include "IPixelTune.h"
#include "UniImage.h"
#include "IHistogram.h"
#include "UniDataBox.h"
#include "UserProfile.h"

extern void drawHist(int histogram[], int nDepth, CString str);
CIPixelTune::CIPixelTune()
{
	m_nType = IP_PIXEL_TUNE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_pHist = NULL;
	m_nWidth = 0, m_nHeight = 0, m_dBitDepth = 0;
	m_nMinHist = 65536; m_nMaxHist = 0;
	m_nMaxVal = 0, m_nMinVal = 65536;
	m_nThreshold = 1;
	m_nBkNum = 0;
	m_nBkMax = 8000;
	m_nStMinPt = 40;
	m_nStMin = 0;
	m_nThresholdNum = 0;
	m_pStretch = NULL;
}


CIPixelTune::~CIPixelTune()
{
	Clean();
}
void SaveToFilePixel(void* data, int byteSize)
{
	FILE *fp = nullptr;
	CStringA strPathA;
	COleDateTime Datetime;
	CString strDateTime, strPath;
	Datetime = COleDateTime::GetCurrentTime();
	strDateTime.Format(_T("%04d%02d%02d_%02d%02d%02d.raw"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strPath = L"D:\\TestImage\\HABIZ\\AEDLINE\\" + strDateTime;
	strPathA = strPath;
	//strPath.Format("D:\\LGEDXD_TEST%10ld%02d.raw",GetTickCount(), 	g_nWriteFileNum++);
	//const char* path = "D:\\LGEDXD_TEST.raw";

	const char* path = strPathA;
	fopen_s(&fp, path, "w+b");

	if (fp == nullptr)
		return;

	fwrite(data, 1, byteSize, fp);
	fclose(fp);
}
void CIPixelTune::Run(CUniImage* pImage)
{
	Mat matDest;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{

			//vector<int> vLine;
			//vLine.push_back(1301);
			//vLine.push_back(1401);
			//vLine.push_back(1501);
			//vLine.push_back(1601);
			//vLine.push_back(1701);
			//vLine.push_back(1801);
			//AverageLine(vLine, pImage);

			double dMin = 0.0;
			double dMax = 0.0;
			double dRatio = 0.0;
			int nMaxValue = 32765, nLevelComp = 0, nWidthComp = 0;
			if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 0)
			{
				//nMaxValue = 8192;
				nMaxValue = 4096;
				nLevelComp = 1000;
				nWidthComp = 2000;
			}
			else if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 1)
			{
				nMaxValue = 8192;
				//nMaxValue = 16382;
				nLevelComp = 2000;
				nWidthComp = 4000;
			}
			else
			{
				nMaxValue = 16382;
				//nMaxValue = 32765;
				nLevelComp = 4000;
				nWidthComp = 7000;
			}
			// 1. Inverse & check min/max
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);

			Invert(pImage, dMin, dMax);

			dMax = dMax - dMin;
			dMin = 0;
			//minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			//bitwise_not(pImage->m_matRawBackup, pImage->m_matRaw);
			//pImage->m_matRaw.copyTo(pImage->m_matRawBackup);
			minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			pImage->m_nMaxValue = dMax;
			pImage->m_nMinValue = dMin;

			if (dMax > nMaxValue)
			{
				dRatio = nMaxValue / dMax;
				Mat matDest;
				pImage->m_matRaw.convertTo(matDest, -1, dRatio, 0);
				pImage->m_matRaw = matDest;
				pImage->m_nMaxValue = nMaxValue;
				pImage->m_nMinValue = 0;
			}
			pImage->SetAutoWindowWidthLevel();
//			//pImage->m_nWWidth -= nWidthComp;
			//pImage->m_nWLevel += nLevelComp;
			//int nLow = ReverseFindZero(pImage->m_matRaw.data, 16, pImage->m_nOriWidth, pImage->m_nOriHeight, dMax);



			//int nSaturation = GetSaturation(pImage->m_matRaw.data, 16, pImage->m_nOriWidth, pImage->m_nOriHeight);

			//Mat matDest;
			//pImage->m_matRaw.convertTo(matDest, -1, 1.0, -nSaturation);
			//pImage->m_matRaw = matDest;

	//		BuildHistogram(pImage->m_matRaw.data, 16, pImage->m_nOriWidth, pImage->m_nOriHeight);
	////		drawHist(m_pHist, 32767, L"Before");
	////		int nBk = CheckBkInv(0, 10000, 15);
			//int nBk = 0;
			//CreateStretch(pImage, 15, 0, 32767, nBk);

			//matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);

			//LUT16(pImage->m_matRaw, matDest, m_pStretch);
			//pImage->m_matRaw = matDest;

			//minMaxLoc(pImage->m_matRaw, &dMin, &dMax);
			//pImage->m_nMaxValue = dMax;
			//pImage->m_nMinValue = dMin;

			//BuildHistogram(pImage->m_matRaw.data, 16, pImage->m_nOriWidth, pImage->m_nOriHeight);
			//drawHist(m_pHist, 32767, L"After");
			//
			//pImage->m_matRaw = matDest.clone();
			//matDest.release();

			if (m_strProc.GetLength())
			{
				CUniDataBox* pBox = CUniDataBox::GetInstance();

				int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
				for (int i = 0; i < nSize; i++)
				{
					CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
					if (en != NULL)
					{
						if (en->IsProcExist(m_strProc))
						{
							if (en->nAutoPositioningIndex == 0)
							{
								if (en->bAutoFlip)
								{
									pImage->FlipRaw(IP_RAW_ORIGINAL);
									//pImage->FlipImage();
								}
								if (en->bAutoReverse)
								{
									pImage->ReverseRaw(IP_RAW_ORIGINAL);
									//pImage->ReverseImage();
								}
								if (en->bAutoRotate)
								{
									pImage->RotateRaw(IP_RAW_ORIGINAL);
									//pImage->Rotate90();
								}
								if (en->bAutoRotateC)
								{
									pImage->RotateCRaw(IP_RAW_ORIGINAL);
									//pImage->Rotate90C();
								}
							}
							else
							{
								if (en->nAutoPositioningIndex == 1) // 90
								{
									pImage->RotateRaw(IP_RAW_ORIGINAL);
									//pImage->Rotate90();
								}
								else if (en->nAutoPositioningIndex == 2) // 180
								{
									pImage->RotateRaw(IP_RAW_ORIGINAL);
									pImage->RotateRaw(IP_RAW_ORIGINAL);
									//pImage->Rotate90();
									//pImage->Rotate90();
								}
								else if (en->nAutoPositioningIndex == 3) // 270
								{
									pImage->RotateCRaw(IP_RAW_ORIGINAL);
									//pImage->Rotate90C();
								}
								else if (en->nAutoPositioningIndex == 4) // Reverse 270
								{
									//pImage->ReverseImage();
									//pImage->Rotate90();
									pImage->ReverseRaw(IP_RAW_ORIGINAL);
									pImage->RotateCRaw(IP_RAW_ORIGINAL);
								}
								else if (en->nAutoPositioningIndex == 5) // Reverse 180
								{
									//pImage->ReverseImage();
									//pImage->Rotate90C();
									//pImage->Rotate90C();
									pImage->ReverseRaw(IP_RAW_ORIGINAL);
									pImage->RotateRaw(IP_RAW_ORIGINAL);
									pImage->RotateRaw(IP_RAW_ORIGINAL);
								}
								else if (en->nAutoPositioningIndex == 6) // Reverse 90
								{
									//pImage->ReverseImage();
									//pImage->Rotate90C();
									pImage->ReverseRaw(IP_RAW_ORIGINAL);
									pImage->RotateRaw(IP_RAW_ORIGINAL);
								}
								pImage->m_RotateAngle.SetAngle(0);
								pImage->ApplyImageManipulation();
							}

							if (en->nMarkingIndex > 0)
							{
								CString strText;
								int nSize = pBox->m_pUserProfile->m_arrMarking.GetSize();
								if (nSize > 0)
								{
									strText = pBox->m_pUserProfile->m_arrMarking[en->nMarkingIndex - 1];
								}
								//pImage->AddMarking(strText, en->rtMarkingPos, FALSE);
								pImage->AddMarkingFixed(strText, en->nAutoMarkingPos);
								if (pImage != NULL)
								{
									pImage->m_AnnotManager.ClearSelection();
								}
							}
							break; // block several setting apply 220218 by paul
						}
					}
				}
			}
			m_bUse = FALSE;
		}
	}
}

void CIPixelTune::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

void CIPixelTune::Invert(CUniImage* pImage, double dMin, double dMax)
{
	if (pImage != NULL)
	{
		int nWidth = pImage->m_matRaw.cols, nHeight = pImage->m_matRaw.rows;
		if(nWidth > 0 && nHeight > 0)
		{
			int nSize = nWidth * nHeight;
			unsigned short* pData = (unsigned short*) pImage->m_matRaw.data, usData = 0;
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

int CIPixelTune::ReverseFindZero(unsigned char* pImage, double dBitDepth, int nWidth, int nHeight, double dMax)
{
	if (pImage != NULL)
	{
		if (nWidth > 0 && nHeight > 0 && dBitDepth > 0)
		{
			int nDepth = 0;

			nDepth = pow(2.0, dBitDepth) - 1;

			m_pHist = new int[nDepth];

			memset(m_pHist, 0, sizeof(int)* nDepth);

			int nSize = nWidth * nHeight;
			m_nMaxVal = 0; m_nMinVal = 65535;
			for (int i = 0; i < nSize; i++)
			{
				unsigned short block = 0;
				memcpy(&block, &pImage[i * 2], 2);
				m_pHist[block] += 1;
				if (block > m_nMaxVal) m_nMaxVal = block;
				if (block < m_nMinVal) m_nMinVal = block;
			}

			int nMaxIndex = dMax, nLowPeakLimit = 0, nInterval = 0, nAccumulated = 0;
			for (int i = 0; i < nDepth; i++)
			{
				if (m_pHist[i] > m_nMaxHist)
				{
					m_nMaxHist = m_pHist[i];
					nMaxIndex = i;
				}
				if (m_pHist[i] < m_nMinHist)		m_nMinHist = m_pHist[i];
				CString str;
				str.Format(L"HISTOGRAM [%05d] : %09d\n",i, m_pHist[i]);
				UniTrace(str);
				//if (m_pHist[i] < 100) m_pHist[i] = 0;
			}
			// Find 0
			for (int i = 0; i < m_nMaxVal; i++)
			{
				if (m_pHist[i] > 50)
					nAccumulated += 1;
				else
					nAccumulated = 0;

				if (nAccumulated > 300)
				{
					nLowPeakLimit = i;
					break;
				}

				//if (nInterval > 1000)
				//{
				//	nInterval = 0;
				//	if (nAccumulated < 1000)
				//	{
				//		nLowPeakLimit = i;
				//		break;
				//	}
				//	nAccumulated = 0;
				//}
				//else
				//{
				//	nInterval += 1;
				//}
				//if (m_pHist[i] == 0)
				//{
				//	nLowPeakLimit = i;
				//	break;
				//}
			}
			delete[] m_pHist;	m_pHist = NULL;

			return nLowPeakLimit;
		}
	}
	return 0;
}

CIPixelTune& CIPixelTune::operator=(const CIPixelTune& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_strProc = ip.m_strProc;
	return *this;
}
void CIPixelTune::Assign(const CImageProcessing& ip)
{
	CIPixelTune* pIP = (CIPixelTune*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_strProc = pIP->m_strProc;
}
void CIPixelTune::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_strProc = msg.m_strProc;
}

void CIPixelTune::SetInfo(double dBitDepth, int nWidth, int nHeight, int nThreshold)
{
	m_dBitDepth = dBitDepth;
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nThreshold = nThreshold;
}
int CIPixelTune::GetSaturation(unsigned char* pImage, double dBitDepth, int nWidth, int nHeight)
{
	if (nWidth == 0 || nHeight == 0)
	{
		nWidth = m_nWidth;
		nHeight = m_nHeight;
		dBitDepth = m_dBitDepth;
	}
	else
	{
		m_nWidth = nWidth;
		m_nHeight = nHeight;
		m_dBitDepth = dBitDepth;
	}

	if (nWidth > 0 && nHeight > 0 && dBitDepth > 0)
	{
		int nDepth = 0;

		nDepth = pow(2.0, dBitDepth) - 1;
		
		m_pHist = new int[nDepth];
		
		memset(m_pHist, 0, sizeof(int)* nDepth);

		int nSize = nWidth * nHeight;

		for (int i = 0; i < nSize; i++)
		{
			unsigned short block = 0;
			memcpy(&block, &pImage[i * 2], 2);
			//m_pHist[pImage[i]] += 1;
			if (block > 100)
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

			//if (m_pHist[i] < 100) m_pHist[i] = 0;
		}
		// Find 0
		for (int i = nMaxIndex; i < nMaxIndex + 3000; i++)
		{
			if (m_pHist[i] == 0)
				nLowPeakLimit = i;

		}
		int nMaxUpperLimit = nMaxIndex + nLowPeakLimit;

		delete[] m_pHist;	m_pHist = NULL;

		return nMaxUpperLimit;
	}
}

BOOL CIPixelTune::BuildHistogram(unsigned char* pImage, double dBitDepth, int nWidth, int nHeight, int nThreshold)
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
		int nDepth = pow(2.0, dBitDepth);

		m_pHist = new int[nDepth];
		memset(m_pHist, 0, sizeof(int)* nDepth);

		int nSize = nWidth * nHeight;
		m_nBkNum = 0;
		for (int i = 0; i < nSize; i++)
		{
			unsigned short block = 0;
			memcpy(&block, &pImage[i * 2], 2);
			//m_pHist[pImage[i]] += 1;
			//if (block > 100)
			m_pHist[block] += 1;
			if(block < m_nBkMax)
				m_nBkNum++;
			//if (block > m_nMaxVal) m_nMaxVal = block;
			//if (block < m_nMinVal) m_nMinVal = block;
		}
		/*for (int i = 0; i < nDepth; i++)
		{
			if (m_pHist[i] > m_nMaxHist)		m_nMaxHist = m_pHist[i];
			if (m_pHist[i] < m_nMinHist)		m_nMinHist = m_pHist[i];
		}*/
	}
	return TRUE;
}
BOOL CIPixelTune::CreateStretch(CUniImage* pImage, double dBitDepth, int nStMin, int nStMax, int nBk)
{
	
	int nDepth = pow(2.0, dBitDepth);

	m_pStretch = new unsigned short[nDepth];
	memset(m_pStretch, 0, sizeof(unsigned short)* nDepth);


	double nMaxRe = pImage->m_nMaxValue, nMinRe = nBk;
	double nMaxSt = 32767, nMinSt = 0;
	int nSize = nDepth;
	for (int i = 0; i < nSize; i++)
	{
		float result = 0.0;
		if ((0 <= i && i <= nMinRe))
		{
			//result = nMaxSt / nMinRe * i;
			result = 0;
		}
		else if (nMinRe < i && i <= nMaxRe)
		{
			result = ((nMaxSt - nMinSt) / (nMaxRe - nMinRe))* (i - nMinRe) + nMinSt;
		}
		else if (nMaxSt < i && i < 65535)
		{
			//result = ((65535 - nMaxSt) / (65535 - nMaxRe)) * (i - nMaxRe) + nMaxSt;
			result = nMaxSt;
		}
		m_pStretch[i] = result;
	}
	return TRUE;
}

void CIPixelTune::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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

void CIPixelTune::Clean()
{
	m_nWidth = 0, m_nHeight = 0, m_dBitDepth = 0.0;
	m_nMinVal = 65535; m_nMaxVal = 0;
	m_nMinHist = 65535; m_nMaxHist = 0;

	m_nThreshold = 1;
	m_nBkNum = 0;
	m_nBkMax = 5000;
	m_nStMinPt = 5;
	m_nStMin = 0;
	m_nThresholdNum = 0;
	if (m_pHist != NULL)
	{
		delete[] m_pHist;
		m_pHist = NULL;
	}
	if (m_pStretch != NULL)
	{
		delete[] m_pStretch;
		m_pStretch = NULL;
	}
}



int CIPixelTune::CheckBkInv(int nThreshold, int nValue, int nBitDepth)
{
	int nDepth = pow(2.0, nBitDepth);
	if (m_pHist != NULL)
	{
		int nCount = 0, nIndex = 0;
		for (int i = 0; i < nDepth; i++)
		{
			if (nDepth - i - 1 < nValue)
			{
				int nTemp = m_pHist[nDepth - i - 1];
				if (nTemp < 100)
				{
					nCount++;
				}
			}
			if (nCount > 300)
			{
				nIndex = nDepth - i - 1 + 300;
				break;
			}
				
		}
		return nIndex;
	}
}

BOOL CIPixelTune::AverageLine(vector<int>& vLineNo, CUniImage* pImage)
{
	if (pImage != NULL)
	{
		int nSize = vLineNo.size();
		
		int nWidth = pImage->m_nOriWidth;
		int nHeight = pImage->m_nOriHeight;
		unsigned char* pData = pImage->m_matRaw.data;
		Mat matRawTemp;
		matRawTemp.create(nHeight, nWidth, CV_16UC1);
		matRawTemp = pImage->m_matRaw.clone();
		unsigned char* pDataFrom = matRawTemp.data;
		unsigned short usBefore = 0, usData=0, usAfter = 0;

		////////////////////////////////////////////////////////////////////////////////////
		//for (int i = 0; i < nSize; i++)
		//{
		//	int nLine = vLineNo[i];
		//	//nLine -= 500;
		//	int nBeforeStart		= nWidth*	2		*	(nLine -1);
		//	int nDataStart		= nWidth* 2		*	(nLine);
		//	int nAfterStart		= nWidth* 2		*	(nLine + 1 );
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usBefore, pData + (nBeforeStart + (k * 2)), 2);
		//		//ucBefore = pData[nBeforeStart+k];
		//		memcpy(&usAfter, pData + (nAfterStart + (k * 2)), 2);
		//		//ucAfter = pData[nAfterStart+k];
		//		memcpy(&usData, pData + (nDataStart + (k * 2)), 2);
		//		usData = (usBefore + usAfter) / 2;
		//		usData = 0;
		//		
		//		//memcpy(pData + (nDataStart + (k * 2)), &usData, 2);
		//		memcpy(pData + (nDataStart + (k * 2)), &usBefore, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}
		////////////////////////////////////////////////////////////////////////////////////
		//for (int i = 0; i < 99; i++)
		//{
		//	int nLine = 1301;
		//	int nDataStart = nWidth * 2 * (nLine + i); // 1301
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		if (k == 2422)
		//			int a = 1;
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		//usAfter = 2000;
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}
		//for (int i = 0; i < 99; i++)
		//{
		//	int nLine = 1400;
		//	int nDataStart = nWidth * 2 * (nLine + i - 1); // 1400
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		//usAfter = 3000;
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}
		//for (int i = 0; i < 99; i++)
		//{
		//	int nLine = 1499;
		//	int nDataStart = nWidth * 2 * (nLine + i - 2); // 1499
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}
		//for (int i = 0; i < 99; i++)
		//{
		//	int nLine = 1601;
		//	int nDataStart = nWidth * 2 * (nLine + i - 3);
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}		
		//for (int i = 0; i < 99; i++)
		//{
		//	int nLine = 1701;
		//	int nDataStart = nWidth * 2 * (nLine + i - 4);
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}
		//for (int i = 0; i < 1270; i++)
		//{
		//	int nLine = 1801;
		//	int nDataStart = nWidth * 2 * (nLine + i - 5);
		//	int nAfterStart = nWidth * 2 * (nLine + 1 + i);
		//	for (int k = 0; k < nWidth; k++)
		//	{
		//		memcpy(&usAfter, pDataFrom + (nAfterStart + (k * 2)), 2);
		//		memcpy(pData + (nDataStart + (k * 2)), &usAfter, 2);
		//		//pData[nDataStart + k] = ucData;
		//	}
		//}

		matRawTemp.release();
		SaveToFilePixel(pData, nWidth*nHeight * 2);
		return TRUE;
	}
	return FALSE;
}