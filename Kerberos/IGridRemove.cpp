#include "stdafx.h"
#include "IGridRemove.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "IEnhanceFilter.h"
#include "IGridFilter.h"
#include "Detector.h"

CIGridRemove::CIGridRemove()
{
	m_nType = IP_GRID_REMOVE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;

	m_nFreqStart = 100;
	m_nFreqEnd = 1;
	m_nGradient = 2;
	m_nBandPassReject = 0;
	m_strAlias = L"DEFAULT";
	m_strProc = L"";
}


CIGridRemove::~CIGridRemove()
{
}

void CIGridRemove::Clean()
{
	int a = 1;
}

void CIGridRemove::Run(CUniImage* pImage)
{
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			GridRemove(pImage);

			//vector<int> vLine;
			//vLine.push_back(1301);
			//vLine.push_back(1401);
			//vLine.push_back(1501);
			//vLine.push_back(1601);
			//vLine.push_back(1701);
			//vLine.push_back(1801);
			//AverageLine(vLine, pImage);
		}
	}
}

void CIGridRemove::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIGridRemove& CIGridRemove::operator=(const CIGridRemove& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_bUseGrid = ip.m_bUseGrid;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_nFreqStart = ip.m_nFreqStart;
	m_nFreqEnd = ip.m_nFreqEnd;
	m_nGradient = ip.m_nGradient;
	m_nBandPassReject = ip.m_nBandPassReject;
	m_strGridAlias = ip.m_strGridAlias;
	return *this;
}
void CIGridRemove::Assign(const CImageProcessing& ip)
{
	CIGridRemove* pIP = (CIGridRemove*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	
	m_bUseGrid = pIP->m_bUseGrid;
	m_nFreqStart = pIP->m_nFreqStart;
	m_nFreqEnd = pIP->m_nFreqEnd;
	m_nGradient = pIP->m_nGradient;
	m_nBandPassReject = pIP->m_nBandPassReject;
	m_strGridAlias = pIP->m_strGridAlias;
	m_strAlias = pIP->m_strAlias;
}
void CIGridRemove::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_strProc = msg.m_strProc;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nFreqStart = msg.m_nFreqStart;
	m_nFreqEnd = msg.m_nFreqEnd;
	m_nGradient = msg.m_nGradientN;
	m_nBandPassReject = msg.m_nBandPassReject;
	m_bUseGrid = msg.m_bUseGrid;
	m_strGridAlias = msg.m_strGridAlias;

	CString strLog;
	strLog.Format(L"[CIGridRemove] SetVariable - Alias : %s, From : %s \n", m_strGridAlias, msg.m_strGridAlias);
	UniTrace(strLog);

}



Mat CIGridRemove::getEnhance(Size size)
{
	//Mat tmp = Mat(size, CV_32F);
	//Mat filter(size, CV_32FC2, Vec2f(1, 1));
	Mat filter(size, CV_32FC2, Vec2f(2, 2));
	Point center = Point(filter.rows / 2, filter.cols / 2);
	int nRadius = 1500, nFactor = 150;

	//for (int i = 0; i < 10; i++)

	//circle(filter, size / 2, 1500, Vec2f(0, 0), -1);
	//circle(filter, size / 2, 1350, Vec2f(1, 1), -1);
	//circle(filter, size / 2, 1200, Vec2f(1, 1), -1);
	//circle(filter, size / 2, 1050, Vec2f(1, 1), -1);
	//circle(filter, size / 2, 900,   Vec2f(0, 0), -1);
	//circle(filter, size / 2, 750,   Vec2f(1, 1), -1);
	//circle(filter, size / 2, 600,   Vec2f(1, 1), -1);
	//circle(filter, size / 2, 450,   Vec2f(1, 1), -1);
	//circle(filter, size / 2, 300,   Vec2f(0, 0), -1);
	//circle(filter, size / 2, 150,   Vec2f(1.0, 1.0), -1);
	//circle(filter, size / 2, 100, Vec2f(0, 0), -1);
	//circle(filter, size / 2, 90, Vec2f(1.1, 1.1), -1);
	//circle(filter, size / 2, 80, Vec2f(1.2, 1.2), -1);
	//circle(filter, size / 2, 70, Vec2f(0.0, 0.0), -1);
	//circle(filter, size / 2, 60, Vec2f(1.4, 1.4), -1);
	//circle(filter, size / 2, 50, Vec2f(1.5, 1.5), -1);
	circle(filter, size / 2, 40, Vec2f(0, 0), -1);
	//circle(filter, size / 2, 30, Vec2f(1, 1), -1);
	//circle(filter, size / 2, 20, Vec2f(0, 0), -1);
	//circle(filter, size / 2, 10, Vec2f(0, 0), -1);
	return filter;
}

Mat CIGridRemove::getHighPassFilter(Size size, double dDistReject, double dGradient, double dStrength)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistReject; // Pass Freq.
	double n = dGradient; // Gradiant.

						  // Reverse butterworth. (1 - butterworth)
	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
			if (dStrength != 1.0)
				tmp.at<float>(i, j) = dStrength * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
			else
				tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;
	merge(toMerge, 2, filter);
	return filter;
}

Mat CIGridRemove::getButterWorthFilter(Size size, double dDist, double dGradient)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDist;
	double n = dGradient;

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
			tmp.at<float>(i, j) = (float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))));
		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;
	merge(toMerge, 2, filter);
	return filter;
}

Mat CIGridRemove::getBandPassFilter(Size size, double dDist, double dGradient, double dDistReject)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDist;
	double n = dGradient;

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
			tmp.at<float>(i, j) = ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n)))));
		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;
	merge(toMerge, 2, filter);

	if (dDistReject > 0)
	{
		Mat butter = getButterWorthFilter(size, dDistReject, dGradient), result;
		subtract(butter, filter, result);
		return result;
	}
	else
		return filter;
}

Mat CIGridRemove::getCrossFilter(Size size)
{
	Mat tmp = Mat(size, CV_32F);

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			if ((j > tmp.cols / 2 - 10) && j < (tmp.cols / 2 + 10) && i >(tmp.rows / 2 + 10))
			{
				tmp.at<float>(i, j) = 0;
			}
			else if (j >(tmp.cols / 2 - 10) && j < (tmp.cols / 2 + 10) && i < (tmp.rows / 2 - 10))
			{
				tmp.at<float>(i, j) = 0;
			}
			else
				tmp.at<float>(i, j) = 1;

			if ((i > tmp.rows / 2 - 10) && i < (tmp.rows / 2 + 10) && j >(tmp.cols / 2 + 300))
			{
				tmp.at<float>(i, j) = 0;
			}
			else if (i >(tmp.rows / 2 - 10) && i < (tmp.rows / 2 + 10) && j < (tmp.cols / 2 - 300))
			{
				tmp.at<float>(i, j) = 0;
			}

		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;

	merge(toMerge, 2, filter);
	return filter;
}

Mat CIGridRemove::getIdealGridFilter(Size size, int nDistX, int nDistY, int nRadius)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	Size szRight = Size(size.width / 2 + nDistX, size.height / 2 + nDistY);
	Size szLeft = Size(size.width / 2 - nDistX, size.height / 2 + nDistY);

	circle(filter, szRight, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeft, nRadius, Vec2f(0, 0), -1);

	return filter;
}

Mat CIGridRemove::getIdealGridFilter85(Size size, int nDistX, int nDistY, int nRadius)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	Size szRight = Size(size.width / 2 + nDistX, size.height / 2 + nDistY);
	Size szLeft = Size(size.width / 2 - nDistX, size.height / 2 + nDistY);

	Size szRightV = Size(size.width / 2 + nDistY, size.height / 2 + nDistX);
	Size szLeftV = Size(size.width / 2 - nDistY, size.height / 2 - nDistX);

	Size szRight1 = Size(size.width / 2 + 350, size.height / 2 + nDistY);
	Size szLeft1 = Size(size.width / 2 - 350, size.height / 2 + nDistY);

	Size szRight1V = Size(size.width / 2 + nDistY, size.height / 2 + 350);
	Size szLeft1V = Size(size.width / 2 - nDistY, size.height / 2 - 350);

	Size szRight2 = Size(size.width / 2 + 450, size.height / 2 + nDistY);
	Size szLeft2 = Size(size.width / 2 - 450, size.height / 2 + nDistY);

	Size szRight2V = Size(size.width / 2 + nDistY, size.height / 2 + 450);
	Size szLeft2V = Size(size.width / 2 - nDistY, size.height / 2 - 450);
	
	circle(filter, szRight, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeft, nRadius, Vec2f(0, 0), -1);

	circle(filter, szRightV, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeftV, nRadius, Vec2f(0, 0), -1);

	circle(filter, szRight1,60, Vec2f(0, 0), -1);
	circle(filter, szLeft1, 60, Vec2f(0, 0), -1);

	circle(filter, szRight1V, 60, Vec2f(0, 0), -1);
	circle(filter, szLeft1V, 60, Vec2f(0, 0), -1);

	circle(filter, szRight2, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft2, 80, Vec2f(0, 0), -1);

	circle(filter, szRight2V, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft2V, 80, Vec2f(0, 0), -1);

	return filter;
}

Mat CIGridRemove::getIdealGridFilter103(Size size, int nDistX, int nDistY, int nRadius)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	Size szRight = Size(size.width / 2 + nDistX, size.height / 2 + nDistY);
	Size szLeft = Size(size.width / 2 - nDistX, size.height / 2 + nDistY);

	Size szRightV = Size(size.width / 2 + nDistY, size.height / 2 + nDistX);
	Size szLeftV = Size(size.width / 2 - nDistY, size.height / 2 - nDistX);

	Size szRight1 = Size(size.width / 2 + 300, size.height / 2 + nDistY);
	Size szLeft1 = Size(size.width / 2 - 300, size.height / 2 + nDistY);

	Size szRight1V = Size(size.width / 2 + nDistY, size.height / 2 + 300);
	Size szLeft1V = Size(size.width / 2 - nDistY, size.height / 2 - 300);

	Size szRight2 = Size(size.width / 2 + 420, size.height / 2 + nDistY);
	Size szLeft2 = Size(size.width / 2 - 420, size.height / 2 + nDistY);

	Size szRight2V = Size(size.width / 2 + nDistY, size.height / 2 + 420);
	Size szLeft2V = Size(size.width / 2 - nDistY, size.height / 2 - 420);

	circle(filter, szRight, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeft, nRadius, Vec2f(0, 0), -1);

	circle(filter, szRightV, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeftV, nRadius, Vec2f(0, 0), -1);

	circle(filter, szRight1, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft1, 80, Vec2f(0, 0), -1);

	circle(filter, szRight1V, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft1V, 80, Vec2f(0, 0), -1);

	circle(filter, szRight2, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft2, 80, Vec2f(0, 0), -1);

	circle(filter, szRight2V, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft2V, 80, Vec2f(0, 0), -1);

	return filter;
}

Mat CIGridRemove::getIdealGridFilter85Rect(Size size, int nDistX, int nDistY, int nRadius)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	Point center(size.width / 2, size.height / 2);

	int nDist = 300, nHeight = 100;

	cv::Rect rtLeft(0, center.y - nHeight/2, size.width/2 - nDist, nHeight);
	cv::Rect rtRight(center.x + 300, center.y - nHeight / 2, size.width/2 - nDist, nHeight);
	//cv::Rect rtUp(center.x - nHeight / 2, 0, nHeight, size.height - nDist);
	//cv::Rect rtDown(center.x - nHeight / 2, nDist, nHeight, size.height - nDist);

	rectangle(filter, rtLeft, Vec2f(0, 0), -1);
	rectangle(filter, rtRight, Vec2f(0, 0), -1);
	//rectangle(filter, rtUp, Vec2f(0, 0), -1);
	//rectangle(filter, rtDown, Vec2f(0, 0), -1);

	return filter;
}

Mat CIGridRemove::getIdealLowPassFilter(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	circle(filter, size / 2, 500, Vec2f(1, 1), -1);
	return filter;
}

Mat CIGridRemove::getEnhance(Size size, float fValueR, float fValueV)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	rectangle(filter, Point(0, 0), Point(size.width, size.height), Vec2f(fValueR, fValueV), -1);
	return filter;
}

void CIGridRemove::displayDFT(Mat& src)
{
	Mat image_array[2] = { Mat::zeros(src.size(), CV_32FC1), Mat::zeros(src.size(), CV_32FC1) };
	split(src, image_array);

	Mat mag_image, display;

	magnitude(image_array[0], image_array[1], mag_image);

	mag_image += Scalar::all(1);
	log(mag_image, mag_image);

	normalize(mag_image, mag_image, 0, 255, NORM_MINMAX, CV_8UC1);
	//mag_image.convertTo(display, CV_8UC1);

	resize(mag_image, display, Size(mag_image.cols / 4, mag_image.rows / 4), 0, 0, INTER_AREA);

	imshow("DFT", display);
	waitKey(0);
}

void CIGridRemove::shuffleDFT(Mat& src)
{
	int cX = src.cols / 2;
	int cY = src.rows / 2;

	Mat q1(src, Rect(0, 0, cX, cY));
	Mat q2(src, Rect(cX, 0, cX, cY));
	Mat q3(src, Rect(0, cY, cX, cY));
	Mat q4(src, Rect(cX, cY, cX, cY));

	Mat tmp;
	q1.copyTo(tmp);
	q4.copyTo(q1);
	tmp.copyTo(q4);
	q2.copyTo(tmp);
	q3.copyTo(q2);
	tmp.copyTo(q3);
}

void CIGridRemove::GridRemove(CUniImage* pImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Mat src_float;
	Mat dft_image, dft_image_grid, inversedft;

	//CEnhanceDataSet en;
	//m_en.strAlias = m_strAlias;
	//m_en.strGridAlias = m_strGridAlias;
	//_itow(m_nFreqStart, m_en.strFreqStart.GetBuffer(0), 10);
	//_itow(m_nFreqEnd, m_en.strFreqEnd.GetBuffer(0), 10);
	//_itow(m_nGradient, m_en.strGradient.GetBuffer(0), 10);
	//_itow(pImage->m_nOriWidth, m_en.strWidth.GetBuffer(0), 10);
	//_itow(pImage->m_nOriHeight, m_en.strHeight.GetBuffer(0), 10);
	//m_en.nBandPassReject = m_nBandPassReject;
	//m_en.strProc = m_strProc;

	pImage->m_matRaw.convertTo(src_float, CV_32FC2, 1.0 / 65535);

	cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
	shuffleDFT(dft_image);

	UINT nStart = GetTickCount();
	CString strLog, strGridAlias;
	strLog.Format(L"[CIGridRemove] GridRemove - Alias : %s\n", m_strGridAlias);
	UniTrace(strLog);
	strGridAlias = m_strGridAlias;
	CIGridFilter gf = pBox->m_pGridFilter->GetGridFilter(m_strGridAlias);
	if (gf.IsEmpty() == FALSE)
	{
		strGridAlias.Replace(L" ", NULL);
		if (strGridAlias.MakeUpper() == L"DEFAULT")
		{
			Mat gridFilter = getGridFilterDefault(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));
			//displayDFT(gridFilter);
			if (gridFilter.cols > 0 && gridFilter.rows > 0)
			{
				strLog.Format(L"[CIGridRemove] Grid Filtering : %s\n", m_strGridAlias);
				UniTrace(strLog);
				multiply(dft_image, gridFilter, dft_image_grid);
				dft_image = dft_image_grid.clone();
				dft_image_grid.release();
			}

		}
		else if (strGridAlias.MakeUpper() == L"85LINE")
		{
			Mat gridFilter;
			if (pBox->m_pUserProfile->m_ID.m_bUseRough85LineGridFilter == TRUE)
			{
				gridFilter = getGridFilter85Rough(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));
			}
			else
			{
				gridFilter = getGridFilter85(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));
			}

			//displayDFT(gridFilter);
			if (gridFilter.cols > 0 && gridFilter.rows > 0)
			{
				strLog.Format(L"[CIGridRemove] Grid Filtering : %s\n", m_strGridAlias);
				UniTrace(strLog);

				multiply(dft_image, gridFilter, dft_image_grid);
				dft_image = dft_image_grid.clone();
				dft_image_grid.release();
			}
		}
		else if (strGridAlias.MakeUpper() == L"103LINE")
		{
			Mat gridFilter = getGridFilter103(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));

			//displayDFT(gridFilter);
			if (gridFilter.cols > 0 && gridFilter.rows > 0)
			{
				strLog.Format(L"[CIGridRemove] Grid Filtering : %s\n", m_strGridAlias);
				UniTrace(strLog);

				multiply(dft_image, gridFilter, dft_image_grid);
				dft_image = dft_image_grid.clone();
				dft_image_grid.release();
			}
		}
		//else if (strGridAlias.MakeUpper() == L"85LINE_H")
		//{
		//	//Mat gridFilter = getIdealGridFilter85(Size(pImage->m_nOriWidth, pImage->m_nOriHeight), _tstoi(gf.strPosX), _tstoi(gf.strPosY), _tstoi(gf.strRadius));
		//	Mat gridFilter = getGridFilter85H(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));

		//	//displayDFT(gridFilter);
		//	if (gridFilter.cols > 0 && gridFilter.rows > 0)
		//	{
		//		strLog.Format(L"[CIGridRemove] Grid Filtering : %s\n", m_strGridAlias);
		//		UniTrace(strLog);

		//		multiply(dft_image, gridFilter, dft_image_grid);
		//		dft_image = dft_image_grid.clone();
		//		dft_image_grid.release();
		//	}
		//}
		//else if (strGridAlias.MakeUpper() == L"103LINE_H")
		//{
		//	Mat gridFilter = getGridFilter103H(Size(pImage->m_nOriWidth, pImage->m_nOriHeight));

		//	//displayDFT(gridFilter);
		//	if (gridFilter.cols > 0 && gridFilter.rows > 0)
		//	{
		//		strLog.Format(L"[CIGridRemove] Grid Filtering : %s\n", m_strGridAlias);
		//		UniTrace(strLog);

		//		multiply(dft_image, gridFilter, dft_image_grid);
		//		dft_image = dft_image_grid.clone();
		//		dft_image_grid.release();
		//	}
		//}
	}
	else
	{
		UniTrace(L"[CIGridRemove] FAILT TO CREATE GRID FILTER because of empty grid filter option\n");
	}
	UINT nEnd = GetTickCount();

	CString strProcessingTime;
	strProcessingTime.Format(L"[CIGridRemove] Grid Filter Creation Time: %d msec\n", nEnd - nStart);
	UniTrace(strProcessingTime);

	shuffleDFT(dft_image);
	cv::idft(dft_image, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
	inversedft.convertTo(inversedft, CV_16UC1, 65535);

	pImage->m_matRaw = inversedft.clone();
	//cv::threshold(inversedft, pImage->m_matRaw, 32700,32700, THRESH_TRUNC);
	//pImage->m_matRaw = inversedft;
}

void CIGridRemove::HighPassEnhance(CUniImage* pImage)
{
	//CUniDataBox* pBox = CUniDataBox::GetInstance();

	//Mat src_float, result;
	//Mat dft_image, inversedft, enhanced, filter;

	////CEnhanceDataSet en;
	//m_en.strAlias = m_strAlias;
	//m_en.strGridAlias = m_strGridAlias;
	//_itow(m_nFreqStart, m_en.strFreqStart.GetBuffer(0), 10);
	//_itow(m_nFreqEnd, m_en.strFreqEnd.GetBuffer(0), 10);
	//_itow(m_nGradient, m_en.strGradient.GetBuffer(0), 10);
	//_itow(pImage->m_nOriWidth, m_en.strWidth.GetBuffer(0), 10);
	//_itow(pImage->m_nOriHeight, m_en.strHeight.GetBuffer(0), 10);
	//m_en.nBandPassReject = m_nBandPassReject;
	//m_en.strProc = m_strProc;

	//pImage->m_matRaw.convertTo(src_float, CV_32FC2, 1.0 / 65535);

	//cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
	//shuffleDFT(dft_image);


	//int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nIndex = 0;
	//for (int i = 0; i < nSize; i++)
	//{
	//	if (pBox->m_pUserProfile->m_ID.m_vIEnhance[i]->IsProcExist(m_strProc) == TRUE)
	//		break;
	//	nIndex++;
	//}

	//CIEnhanceFilter* ef = pBox->GetEnFilter(&m_en);
	//if (ef != NULL)
	//{
	//	if (pBox->m_pUserProfile->m_ID.m_vIEnhance[nIndex]->IsSameOption(m_en) == TRUE)
	//	{
	//		filter = ef->GetEnhanceFilter(m_en);
	//	}
	//	else
	//	{
	//		filter = ef->SetEnhanceFilter(m_en);
	//	}
	//}
	//else
	//	filter = ef->SetEnhanceFilter(m_en, FALSE);

	////displayDFT(dft_image);

	//if (filter.empty() == TRUE)
	//{
	//	//enhanced = dft_image.clone();
	//	AfxMessageBox(L"Fail to create filter");
	//	return;
	//}
	//else
	//{
	//	multiply(dft_image, filter, result);
	//	cv::add(dft_image, result, enhanced);
	//}

	//shuffleDFT(enhanced);
	//cv::idft(enhanced, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
	//inversedft.convertTo(inversedft, CV_16UC1, 65535);

	//pImage->m_matRaw = inversedft.clone();
}

Mat CIGridRemove::getGridFilterDefault(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Point center(size.width / 2, size.height / 2);

	CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(850);
	pUnitBase->m_matGridUnit;

	auto pDec = pBox->m_pDetectorManager->GetDetector(0);
	int nHeight = _tstoi(pDec->m_strRow);
	int nWidth = _tstoi(pDec->m_strCol);
	int nMove = ((nWidth / 2) -  20);
	//cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
	// test 14X17
	cv::Rect rtLeftBase(center.x - (nMove), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);

	Mat matROILeftBase(filter, rtLeftBase);
	pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
	matROILeftBase.release();

	return filter;
}

Mat CIGridRemove::getGridFilter103(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Point center(size.width / 2, size.height / 2);

	CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(590);
	pUnitBase->m_matGridUnit;
	// test 14X17
	auto pDec = pBox->m_pDetectorManager->GetDetector(0);
	int nHeight = _tstoi(pDec->m_strRow);
	int nWidth = _tstoi(pDec->m_strCol);
	int nMove = ((nWidth / 2) - 20);
	//cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
	cv::Rect rtLeftBase(center.x - (nMove), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);

	Mat matROILeftBase(filter, rtLeftBase);
	pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
	matROILeftBase.release();

	return filter;
}

Mat CIGridRemove::getGridFilter85(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Point center(size.width / 2, size.height / 2);

	CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(300);
	pUnitBase->m_matGridUnit;
	// test 14X17
	auto pDec = pBox->m_pDetectorManager->GetDetector(0);
	int nHeight = _tstoi(pDec->m_strRow);
	int nWidth = _tstoi(pDec->m_strCol);
	int nMove = ((nWidth / 2) - 20);
	//cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
	cv::Rect rtLeftBase(center.x - (nMove), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);

	Mat matROILeftBase(filter, rtLeftBase);
	pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
	matROILeftBase.release();

	return filter;
}
Mat CIGridRemove::getGridFilter85Rough(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Point center(size.width / 2, size.height / 2);

	CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(850);
	pUnitBase->m_matGridUnit;
	// test 14X17
	auto pDec = pBox->m_pDetectorManager->GetDetector(0);
	int nHeight = _tstoi(pDec->m_strRow);
	int nWidth = _tstoi(pDec->m_strCol);
	int nMove = ((nWidth / 2) - 20);
	//cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
	cv::Rect rtLeftBase(center.x - (nMove), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);

	Mat matROILeftBase(filter, rtLeftBase);
	pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
	matROILeftBase.release();

	/////////////////////////////////////////////////////////////
	// 85 Cirtle Remove L/R
	Size szRight1 = Size(size.width / 2 + 350, size.height / 2 + 0);
	Size szLeft1 = Size(size.width / 2 - 350, size.height / 2 + 0);

	Size szRight2 = Size(size.width / 2 + 450, size.height / 2 + 0);
	Size szLeft2 = Size(size.width / 2 - 450, size.height / 2 + 0);

	circle(filter, szRight1, 60, Vec2f(0, 0), -1);
	circle(filter, szLeft1, 60, Vec2f(0, 0), -1);

	circle(filter, szRight2, 80, Vec2f(0, 0), -1);
	circle(filter, szLeft2, 80, Vec2f(0, 0), -1);
	/////////////////////////////////////////////////////////////
	return filter;
}


//Mat CIGridRemove::getGridFilterDefault(Size size)
//{
//	Mat filter(size, CV_32FC2, Vec2f(0, 0));
//
//	CString strLog;
//	strLog.Format(L"[getGridFilterDefault] GridRemove - Alias : %s\n", m_strGridAlias);
//	UniTrace(strLog);
//
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(1200);
//
//	pUnit->m_matGridUnit;
//	Point center(size.width / 2, size.height / 2);
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	/*cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);*/
//
//	// 350 * 6 = 2100
//	//cv::Rect rtLeft1(center.x -(1050), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	// 600 * 4 = 2400
//	cv::Rect rtLeft1(center.x - (1530), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	Mat matROILeft1(filter, rtLeft1);
//	pUnit->m_matGridUnit.copyTo(matROILeft1);
//	matROILeft1.release();
//
//	//Mat matROIRight1(filter, rtRight1);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1);
//	//matROIRight1.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300 H
//	//cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft1V(filter, rtLeft1V);
//	//pUnit->m_matGridUnit.copyTo(matROILeft1V);
//	//matROILeft1V.release();
//
//	//Mat matROIRight1V(filter, rtRight1V);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1V);
//	//matROIRight1V.release();
//
//	return filter;
//}
//Mat CIGridRemove::getGridFilterDefault(Size size)
//{
//	Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//	CString strLog;
//	strLog.Format(L"[getGridFilterDefault] GridRemove - Alias : %s\n", m_strGridAlias);
//	UniTrace(strLog);
//
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(300);
//
//	pUnit->m_matGridUnit;
//	Point center(size.width / 2, size.height / 2);
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	Mat matROILeft1(filter, rtLeft1);
//	pUnit->m_matGridUnit.copyTo(matROILeft1);
//	matROILeft1.release();
//
//	Mat matROIRight1(filter, rtRight1);
//	pUnit->m_matGridUnit.copyTo(matROIRight1);
//	matROIRight1.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300 H
//	//cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft1V(filter, rtLeft1V);
//	//pUnit->m_matGridUnit.copyTo(matROILeft1V);
//	//matROILeft1V.release();
//
//	//Mat matROIRight1V(filter, rtRight1V);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1V);
//	//matROIRight1V.release();
//
//	return filter;
//}
//Mat CIGridRemove::getGridFilter85(Size size)
//{
//	Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(300);
//	CIGridUnit* pUnit70 = pBox->m_pGridUnitManager->GetGridUnit(70);
//	pUnit->m_matGridUnit;
//
//	Point center(size.width / 2, size.height / 2);
//	int nDistX =440; // end 300
//
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 1
//	cv::Rect rtLeftExtend(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	cv::Rect rtRightExtend(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	Mat matROILeftExtend(filter, rtLeftExtend);
//	pUnit70->m_matGridUnit.copyTo(matROILeftExtend);
//	matROILeftExtend.release();
//
//	Mat matROIRightExtend(filter, rtRightExtend);
//	pUnit70->m_matGridUnit.copyTo(matROIRightExtend);
//	matROIRightExtend.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 1 V
//	/*cv::Rect rtLeftExtendV(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	cv::Rect rtRightExtendV(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	Mat matROILeftExtendV(filter, rtLeftExtendV);
//	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV);
//	matROILeftExtendV.release();
//
//	Mat matROIRightExtendV(filter, rtRightExtendV);
//	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV);
//	matROIRightExtendV.release();*/
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 2
//	nDistX = 550;
//	cv::Rect rtLeftExtend2(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	cv::Rect rtRightExtend2(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	Mat matROILeftExtend2(filter, rtLeftExtend2);
//	pUnit70->m_matGridUnit.copyTo(matROILeftExtend2);
//	matROILeftExtend2.release();
//
//	Mat matROIRightExtend2(filter, rtRightExtend2);
//	pUnit70->m_matGridUnit.copyTo(matROIRightExtend2);
//	matROIRightExtend2.release();
//
//	//cv::Rect rtLeftExtendV2(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtendV2(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtendV2(filter, rtLeftExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtendV2);
//	//matROILeftExtendV2.release();
//
//	//Mat matROIRightExtendV2(filter, rtRightExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtendV2);
//	//matROIRightExtendV2.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 3
//	nDistX = 660;
//	cv::Rect rtLeftExtend3(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	cv::Rect rtRightExtend3(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	Mat matROILeftExtend3(filter, rtLeftExtend3);
//	pUnit70->m_matGridUnit.copyTo(matROILeftExtend3);
//	matROILeftExtend3.release();
//
//	Mat matROIRightExtend3(filter, rtRightExtend3);
//	pUnit70->m_matGridUnit.copyTo(matROIRightExtend3);
//	matROIRightExtend3.release();
//
//	//cv::Rect rtLeftExtendV2(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtendV2(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtendV2(filter, rtLeftExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtendV2);
//	//matROILeftExtendV2.release();
//
//	//Mat matROIRightExtendV2(filter, rtRightExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtendV2);
//	//matROIRightExtendV2.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	Mat matROILeft1(filter, rtLeft1);
//	pUnit->m_matGridUnit.copyTo(matROILeft1);
//	matROILeft1.release();
//
//	Mat matROIRight1(filter, rtRight1);
//	pUnit->m_matGridUnit.copyTo(matROIRight1);
//	matROIRight1.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300 H
//	//cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft1V(filter, rtLeft1V);
//	//pUnit->m_matGridUnit.copyTo(matROILeft1V);
//	//matROILeft1V.release();
//
//	//Mat matROIRight1V(filter, rtRight1V);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1V);
//	//matROIRight1V.release();
//
//	//displayDFT(filter);
//
//	return filter;
//}


Mat CIGridRemove::getGridFilter85H(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));


	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(300);
	CIGridUnit* pUnit70 = pBox->m_pGridUnitManager->GetGridUnit(70);
	pUnit->m_matGridUnit;

	Point center(size.width / 2, size.height / 2);
	int nDistX = 440; // end 300

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 1
	//cv::Rect rtLeftExtend(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
	//cv::Rect rtRightExtend(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);

	//Mat matROILeftExtend(filter, rtLeftExtend);
	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend);
	//matROILeftExtend.release();

	//Mat matROIRightExtend(filter, rtRightExtend);
	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend);
	//matROIRightExtend.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 1 V
	cv::Rect rtLeftExtendV(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
	cv::Rect rtRightExtendV(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);

	Mat matROILeftExtendV(filter, rtLeftExtendV);
	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV);
	matROILeftExtendV.release();

	Mat matROIRightExtendV(filter, rtRightExtendV);
	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV);
	matROIRightExtendV.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 2
	nDistX = 550;
	//cv::Rect rtLeftExtend2(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
	//cv::Rect rtRightExtend2(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);

	//Mat matROILeftExtend2(filter, rtLeftExtend2);
	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend2);
	//matROILeftExtend2.release();

	//Mat matROIRightExtend2(filter, rtRightExtend2);
	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend2);
	//matROIRightExtend2.release();

	cv::Rect rtLeftExtendV2(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
	cv::Rect rtRightExtendV2(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);

	Mat matROILeftExtendV2(filter, rtLeftExtendV2);
	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV2);
	matROILeftExtendV2.release();

	Mat matROIRightExtendV2(filter, rtRightExtendV2);
	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV2);
	matROIRightExtendV2.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 3
	nDistX = 660;
	//cv::Rect rtLeftExtend3(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
	//cv::Rect rtRightExtend3(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);

	//Mat matROILeftExtend3(filter, rtLeftExtend3);
	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend3);
	//matROILeftExtend3.release();

	//Mat matROIRightExtend3(filter, rtRightExtend3);
	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend3);
	//matROIRightExtend3.release();

	cv::Rect rtLeftExtendV3(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
	cv::Rect rtRightExtendV3(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);

	Mat matROILeftExtendV3(filter, rtLeftExtendV3);
	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV3);
	matROILeftExtendV3.release();

	Mat matROIRightExtendV3(filter, rtRightExtendV3);
	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV3);
	matROIRightExtendV3.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// 300
	cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);

	Mat matROILeft1(filter, rtLeft1);
	pUnit->m_matGridUnit.copyTo(matROILeft1);
	matROILeft1.release();

	Mat matROIRight1(filter, rtRight1);
	pUnit->m_matGridUnit.copyTo(matROIRight1);
	matROIRight1.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// 300 H
	cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
	cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);

	Mat matROILeft1V(filter, rtLeft1V);
	pUnit->m_matGridUnit.copyTo(matROILeft1V);
	matROILeft1V.release();

	Mat matROIRight1V(filter, rtRight1V);
	pUnit->m_matGridUnit.copyTo(matROIRight1V);
	matROIRight1V.release();

	//displayDFT(filter);

	return filter;
}



//Mat CIGridRemove::getGridFilter103(Size size)
//{
//	Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(300);
//	CIGridUnit* pUnit70 = pBox->m_pGridUnitManager->GetGridUnit(70);
//	pUnit->m_matGridUnit;
//
//	Point center(size.width / 2, size.height / 2);
//	int nDistX = 340; // end 200
//
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(590);
//	pUnitBase->m_matGridUnit;
//
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	/*cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);*/
//
//	// 350 * 6 = 2100
//	//cv::Rect rtLeft1(center.x -(1050), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	// 600 * 4 = 2400
//	cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
//	//cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	Mat matROILeftBase(filter, rtLeftBase);
//	pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
//	matROILeftBase.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 1
//	//cv::Rect rtLeftExtend(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtend(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtend(filter, rtLeftExtend);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend);
//	//matROILeftExtend.release();
//
//	//Mat matROIRightExtend(filter, rtRightExtend);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend);
//	//matROIRightExtend.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 1 V
//	//cv::Rect rtLeftExtendV(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtendV(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtendV(filter, rtLeftExtendV);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtendV);
//	//matROILeftExtendV.release();
//
//	//Mat matROIRightExtendV(filter, rtRightExtendV);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtendV);
//	//matROIRightExtendV.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 2
//	//nDistX = 460;
//	//cv::Rect rtLeftExtend2(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtend2(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtend2(filter, rtLeftExtend2);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend2);
//	//matROILeftExtend2.release();
//
//	//Mat matROIRightExtend2(filter, rtRightExtend2);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend2);
//	//matROIRightExtend2.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// Inner 2 V
//	//cv::Rect rtLeftExtendV2(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
//	//cv::Rect rtRightExtendV2(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);
//
//	//Mat matROILeftExtendV2(filter, rtLeftExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROILeftExtendV2);
//	//matROILeftExtendV2.release();
//
//	//Mat matROIRightExtendV2(filter, rtRightExtendV2);
//	//pUnit70->m_matGridUnit.copyTo(matROIRightExtendV2);
//	//matROIRightExtendV2.release();
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300
//	//cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft1(filter, rtLeft1);
//	//pUnit->m_matGridUnit.copyTo(matROILeft1);
//	//matROILeft1.release();
//
//	//Mat matROIRight1(filter, rtRight1);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1);
//	//matROIRight1.release();
//
//	//cv::Rect rtLeft2(center.x - (size.width / 2 - 510), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight2(center.x + ((size.width / 2 - 510) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft2(filter, rtLeft2);
//	//pUnit->m_matGridUnit.copyTo(matROILeft2);
//	//matROILeft2.release();
//
//	//Mat matROIRight2(filter, rtRight2);
//	//pUnit->m_matGridUnit.copyTo(matROIRight2);
//	//matROIRight2.release();
//
//	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//	// 300 H
//	//cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft1V(filter, rtLeft1V);
//	//pUnit->m_matGridUnit.copyTo(matROILeft1V);
//	//matROILeft1V.release();
//
//	//Mat matROIRight1V(filter, rtRight1V);
//	//pUnit->m_matGridUnit.copyTo(matROIRight1V);
//	//matROIRight1V.release();
//
//	//cv::Rect rtLeft2V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 510), pUnit->m_nWidth, pUnit->m_nHeight);
//	//cv::Rect rtRight2V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 510) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);
//
//	//Mat matROILeft2V(filter, rtLeft2V);
//	//pUnit->m_matGridUnit.copyTo(matROILeft2V);
//	//matROILeft2V.release();
//
//	//Mat matROIRight2V(filter, rtRight2V);
//	//pUnit->m_matGridUnit.copyTo(matROIRight2V);
//	//matROIRight2V.release();
//
//	//displayDFT(filter);
//
//	return filter;
//}

Mat CIGridRemove::getGridFilter103H(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));


	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CIGridUnit* pUnit = pBox->m_pGridUnitManager->GetGridUnit(300);
	CIGridUnit* pUnit70 = pBox->m_pGridUnitManager->GetGridUnit(70);
	pUnit->m_matGridUnit;

	Point center(size.width / 2, size.height / 2);
	int nDistX = 340; // end 200

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 1
	//cv::Rect rtLeftExtend(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
	//cv::Rect rtRightExtend(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);

	//Mat matROILeftExtend(filter, rtLeftExtend);
	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend);
	//matROILeftExtend.release();

	//Mat matROIRightExtend(filter, rtRightExtend);
	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend);
	//matROIRightExtend.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 1 V
	cv::Rect rtLeftExtendV(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
	cv::Rect rtRightExtendV(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);

	Mat matROILeftExtendV(filter, rtLeftExtendV);
	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV);
	matROILeftExtendV.release();

	Mat matROIRightExtendV(filter, rtRightExtendV);
	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV);
	matROIRightExtendV.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Inner 2
	nDistX = 460;
	//cv::Rect rtLeftExtend2(center.x - nDistX, center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);
	//cv::Rect rtRightExtend2(center.x + (nDistX - pUnit70->m_nWidth), center.y - pUnit70->m_nHeight / 2, pUnit70->m_nWidth, pUnit70->m_nHeight);

	//Mat matROILeftExtend2(filter, rtLeftExtend2);
	//pUnit70->m_matGridUnit.copyTo(matROILeftExtend2);
	//matROILeftExtend2.release();

	//Mat matROIRightExtend2(filter, rtRightExtend2);
	//pUnit70->m_matGridUnit.copyTo(matROIRightExtend2);
	//matROIRightExtend2.release();

	cv::Rect rtLeftExtendV2(center.x - pUnit70->m_nHeight / 2, center.y - nDistX, pUnit70->m_nWidth, pUnit70->m_nHeight);
	cv::Rect rtRightExtendV2(center.x - pUnit70->m_nHeight / 2, center.y + nDistX - pUnit70->m_nHeight, pUnit70->m_nWidth, pUnit70->m_nHeight);

	Mat matROILeftExtendV2(filter, rtLeftExtendV2);
	pUnit70->m_matGridUnit.copyTo(matROILeftExtendV2);
	matROILeftExtendV2.release();

	Mat matROIRightExtendV2(filter, rtRightExtendV2);
	pUnit70->m_matGridUnit.copyTo(matROIRightExtendV2);
	matROIRightExtendV2.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// 300
	cv::Rect rtLeft1(center.x - (size.width / 2 - 10), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);
	cv::Rect rtRight1(center.x + ((size.width / 2 - 10) - pUnit->m_nWidth), center.y - pUnit->m_nHeight / 2, pUnit->m_nWidth, pUnit->m_nHeight);

	Mat matROILeft1(filter, rtLeft1);
	pUnit->m_matGridUnit.copyTo(matROILeft1);
	matROILeft1.release();

	Mat matROIRight1(filter, rtRight1);
	pUnit->m_matGridUnit.copyTo(matROIRight1);
	matROIRight1.release();
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// 300 H
	cv::Rect rtLeft1V(center.x - pUnit->m_nHeight / 2, center.y - (size.width / 2 - 10), pUnit->m_nWidth, pUnit->m_nHeight);
	cv::Rect rtRight1V(center.x - pUnit->m_nHeight / 2, center.y + ((size.width / 2 - 10) - pUnit->m_nHeight), pUnit->m_nWidth, pUnit->m_nHeight);

	Mat matROILeft1V(filter, rtLeft1V);
	pUnit->m_matGridUnit.copyTo(matROILeft1V);
	matROILeft1V.release();

	Mat matROIRight1V(filter, rtRight1V);
	pUnit->m_matGridUnit.copyTo(matROIRight1V);
	matROIRight1V.release();

	//displayDFT(filter);

	return filter;
}

BOOL CIGridRemove::AverageLine(vector<int>& vLineNo, CUniImage* pImage)
{
	if (pImage != NULL)
	{
		int nSize = vLineNo.size();

		int nWidth = pImage->m_nOriWidth;
		int nHeight = pImage->m_nOriHeight;
		unsigned char* pData = pImage->m_matRaw.data;
		unsigned short usBefore = 0, usData = 0, usAfter = 0;
		//for (int i = 0; i < nSize; i++)
		//{
		//	int nLine = vLineNo[i];
		//	for (int j = 0; j < nHeight; j++)
		//	{
		//		ucBefore = pData[nLine - 1 + (nWidth*j)];
		//		ucAfter = pData[nLine + 1 + (nWidth*j)];
		//		ucData = (ucBefore + ucAfter) / 2;
		//		pData[nLine + (nWidth*j)] = ucData;
		//	}
		//}

		for (int i = 0; i < nSize; i++)
		{
			int nLine = vLineNo[i];
			//nLine -= 500;
			int nBeforeStart = nWidth * 2 * (nLine - 2);
			int nDataStart = nWidth * 2 * (nLine - 1);
			int nAfterStart = nWidth * 2 * (nLine);
			for (int k = 0; k < nWidth; k++)
			{
				memcpy(&usBefore, pData + (nBeforeStart + (k * 2)), 2);
				//ucBefore = pData[nBeforeStart+k];
				memcpy(&usAfter, pData + (nAfterStart + (k * 2)), 2);
				//ucAfter = pData[nAfterStart+k];
				memcpy(&usData, pData + (nDataStart + (k * 2)), 2);
				usData = (usBefore + usAfter) / 2;
				usData = 0;

				memcpy(pData + (nDataStart + (k * 2)), &usData, 2);
				//pData[nDataStart + k] = ucData;
			}
		}
		return TRUE;
	}
	return FALSE;
}