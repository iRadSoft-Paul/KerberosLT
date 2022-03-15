#include "stdafx.h"
#include "IFFT.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "IEnhanceFilter.h"
#include "IGridFilter.h"
CIFFT::CIFFT()
{
	m_nType = IP_FFT;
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
	m_dDepth = pow(2, 16);
	m_dGamma = 4;
	
	m_nShiftLeft = 0;
	// Blocked - do not use
	//m_dTable = NULL;
	//m_dTable = new double[m_dDepth];
	//ZeroMemory(m_dTable, sizeof(double)*m_dDepth);
	//double dIndex = 0.0, dGammaValue = 0.0;
	//for (int i = 0; i < m_dDepth; i++)
	//{
	//	dIndex = i;
	//	dGammaValue =  (pow(dIndex / m_dDepth, m_dGamma)*m_dDepth);
	//	m_dTable[i] = 1 - (dGammaValue/65536);
	//}
	// Blocked - do not use

	//m_nShiftLeft = m_dDepth *0.3;
	//double* dTemp = new double[m_dDepth];
	//ZeroMemory(dTemp, sizeof(double)*m_dDepth);
	//for (int i = 0; i < m_dDepth; i++)
	//{
	//	if (i + m_nShiftLeft < m_dDepth)
	//		dTemp[i] = m_dTable[i + m_nShiftLeft];
	//	else
	//		dTemp[i] = 0;
	//}
	//delete[] m_dTable;
	//m_dTable = dTemp;
}

CIFFT::~CIFFT()
{
	// Blocked - do not use
	//if(m_dTable != NULL)
	//	delete[] m_dTable;
	// Blocked - do not use
}
void CIFFT::Clean()
{

}
void CIFFT::Run(CUniImage* pImage)
{

	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			if(m_nGradient == 2)
				HighPassEnhance(pImage);
			else
				HighPassEnhance2(pImage);

			//Mat matDest;
			//cv::Size cvSize;
			//
			//cvSize.width = m_nGradient*2+1;
			//cvSize.height = cvSize.width;
			//GaussianBlur(pImage->m_matRaw, matDest, cvSize, 2);
			//pImage->m_matRaw = matDest;
			//matDest.release();
		}
	}

}

void CIFFT::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIFFT& CIFFT::operator=(const CIFFT& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_nFreqStart = ip.m_nFreqStart;
	m_nFreqEnd = ip.m_nFreqEnd;
	m_nGradient = ip.m_nGradient;
	m_nBandPassReject = ip.m_nBandPassReject;
	return *this;
}

void CIFFT::Assign(const CImageProcessing& ip)
{
	CIFFT* pIP = (CIFFT*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_strProc = pIP->m_strProc;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	
	m_nFreqStart = pIP->m_nFreqStart;
	m_nFreqEnd = pIP->m_nFreqEnd;
	m_nGradient = pIP->m_nGradient;
	m_nBandPassReject = pIP->m_nBandPassReject;
	m_bUseGrid = pIP->m_bUseGrid;
	m_strGridAlias = pIP->m_strGridAlias;
}

void CIFFT::SetVariable(CIPMsg msg)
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
}



Mat CIFFT::getEnhance(Size size)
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

Mat CIFFT::getHighPassFilter(Size size, double dDistReject, double dGradient, double dStrength)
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
			if(dStrength != 1.0)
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

Mat CIFFT::getButterWorthFilter(Size size, double dDist, double dGradient)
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

Mat CIFFT::getBandPassFilter(Size size, double dDist, double dGradient, double dDistReject)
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

Mat CIFFT::getCrossFilter(Size size)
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

Mat CIFFT::getIdealGridFilter(Size size, int nDistX, int nDistY, int nRadius)
{
	Mat filter(size, CV_32FC2, Vec2f(1, 1));
	
	Size szRight = Size(size.width / 2 + nDistX, size.height / 2 + nDistY);
	Size szLeft = Size(size.width / 2 - nDistX, size.height / 2 + nDistY);

	circle(filter, szRight, nRadius, Vec2f(0, 0), -1);
	circle(filter, szLeft, nRadius, Vec2f(0, 0), -1);

	return filter;
}

Mat CIFFT::getIdealLowPassFilter(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	circle(filter, size / 2, 500, Vec2f(1, 1), -1);
	return filter;
}

Mat CIFFT::getEnhance(Size size, float fValueR, float fValueV)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	rectangle(filter, Point(0, 0), Point(size.width, size.height), Vec2f(fValueR, fValueV), -1);
	return filter;
}

void CIFFT::displayDFT(Mat& src)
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

void CIFFT::shuffleDFT(Mat& src)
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

void CIFFT::GridRemove(CUniImage* pImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Mat src_float;
	Mat dft_image, dft_image_grid, inversedft;


	//CEnhanceDataSet en;
	m_en.strAlias = m_strAlias;
	m_en.strGridAlias = m_strGridAlias;
	_itow(m_nFreqStart, m_en.strFreqStart.GetBuffer(0), 10);
	_itow(m_nFreqEnd, m_en.strFreqEnd.GetBuffer(0), 10);
	_itow(m_nGradient, m_en.strGradient.GetBuffer(0), 10);
	_itow(pImage->m_nOriWidth, m_en.strWidth.GetBuffer(0), 10);
	_itow(pImage->m_nOriHeight, m_en.strHeight.GetBuffer(0), 10);
	m_en.nBandPassReject = m_nBandPassReject;
	m_en.strProc = m_strProc;

	pImage->m_matRaw.convertTo(src_float, CV_32FC2, 1.0 / 65535);

	cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
	shuffleDFT(dft_image);

	CIGridFilter gf = pBox->m_pGridFilter->GetGridFilter(m_en.strGridAlias);
	if (gf.IsEmpty() == FALSE)
	{
		Mat gridFilter = getIdealGridFilter(Size(_tstoi(m_en.strWidth), _tstoi(m_en.strHeight)), _tstoi(gf.strPosX), _tstoi(gf.strPosY), _tstoi(gf.strRadius));
		multiply(dft_image, gridFilter, dft_image_grid);
		dft_image = dft_image_grid.clone();
		dft_image_grid.release();
	}

	shuffleDFT(dft_image);
	cv::idft(dft_image, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
	inversedft.convertTo(inversedft, CV_16UC1, 65535);

	pImage->m_matRaw = inversedft.clone();
}
void CIFFT::HighPassEnhance(CUniImage* pImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strProcessingTime, strLog;

	Mat src_float, result, resultBase, result1, result2;
	Mat dft_image, inversedft, enhanced, enhanced2, inversedft2, filter, matDest, matTemp, matEmpty, matTemp2, matTemp3;
	int nOriWidth = pImage->m_matRaw.cols;
	int nOriHeight = pImage->m_matRaw.rows;
	matTemp = pImage->m_matRaw.clone();
	matEmpty = Mat::zeros(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	UINT nStart = GetTickCount();
	//cv::resize(matTemp, matTemp, cv::Size(matTemp.cols - (96 * 2), matTemp.rows - (96 * 2)),0.0, 0.0, INTER_LINEAR );
	cv::resize(matTemp, matTemp, cv::Size(matTemp.cols - (24 * 2), matTemp.rows - (24 * 2)), 0.0, 0.0, INTER_LANCZOS4);
	UINT nEnd = GetTickCount();

	//int nWidth = matEmpty.cols - (96 * 2);
	//int nHeight = matEmpty.rows - (96 * 2);
	//Mat imROI = matEmpty(cv::Rect(96, 96, nWidth, nHeight));
	int nWidth = matEmpty.cols - (24 * 2);
	int nHeight = matEmpty.rows - (24 * 2);
	Mat imROI = matEmpty(cv::Rect(24, 24, nWidth, nHeight));
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	cv::addWeighted(imROI, 1.0, matTemp, 1.0, 0.0, imROI);
	matTemp.release();
	//SetHighPassMargin(matEmpty); 
	SetHighPassMargin(matEmpty, 24);

	//CEnhanceDataSet en;
	m_en.strAlias = m_strAlias;
	m_en.strGridAlias = m_strGridAlias;
	_itow(m_nFreqStart, m_en.strFreqStart.GetBuffer(0), 10);
	_itow(m_nFreqEnd, m_en.strFreqEnd.GetBuffer(0), 10);
	_itow(m_nGradient, m_en.strGradient.GetBuffer(0), 10);
	_itow(pImage->m_nOriWidth, m_en.strWidth.GetBuffer(0), 10);
	_itow(pImage->m_nOriHeight, m_en.strHeight.GetBuffer(0), 10);
	m_en.nBandPassReject = m_nBandPassReject;
	m_en.strProc = m_strProc;

	matEmpty.convertTo(src_float, CV_32FC2, 1.0 / 65535);

	cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
	shuffleDFT(dft_image);

	nStart = GetTickCount();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nIndex = 0;
	for (int i = 0; i < nSize; i++)
	{
		if (pBox->m_pUserProfile->m_ID.m_vIEnhance[i]->IsProcExist(m_strProc) == TRUE) // To distingushi detector, need row, col size..
			break;
		nIndex++;
	}

	CIEnhanceFilter* ef = pBox->GetEnFilter(&m_en);
	if (ef != NULL)
	{
		int nWaitCount = 0;
		while (ef->m_bFilterCreating == TRUE) // prevent confliction between buildregister filter and this.
		{
			if (nWaitCount > 15)
			{
				break;
			}
			Sleep(100);
			nWaitCount++;
			strLog.Format(L"[Image Processing : Waiting Filter Creation for %s]", ef->m_strAlias);
			UniTrace(strLog);
		} // prevent confliction between buildregister filter and this.

		strLog.Format(L"[Image Processing : Find filter has same condition made previously]");
		UniTrace(strLog);
		if (nIndex < pBox->m_pUserProfile->m_ID.m_vIEnhance.size())
		{
			if (pBox->m_pUserProfile->m_ID.m_vIEnhance[nIndex]->IsSameOption(m_en) == TRUE)
			{
				strLog.Format(L"[Image Processing : Found filter has same condition]");
				UniTrace(strLog);
				filter = ef->GetEnhanceFilter(m_en);
			}
			else
			{
				strLog.Format(L"[Image Processing : Cannot find filter has same condition]");
				UniTrace(strLog);
				// In case of True, need to save other options in CEnhanceDataSet.
				filter = ef->SetEnhanceFilter(m_en, FALSE);
			}
		}
		else
		{
			filter = ef->SetEnhanceFilter(m_en, FALSE);
		}
	}
	else
	{
		AfxMessageBox(L"There is no default filter.");
		return;
		//filter = ef->SetEnhanceFilter(m_en, FALSE);
	}
	/////////////////////////////////////////////////////////////////
	//CEnhanceDataSet en;
	//en.strAlias = m_strAlias;
	//en.strGridAlias = m_strGridAlias;
	//_itow(25, en.strFreqStart.GetBuffer(0), 10);
	//_itow(2, en.strFreqEnd.GetBuffer(0), 10);
	//_itow(m_nGradient, en.strGradient.GetBuffer(0), 10);
	//_itow(pImage->m_nOriWidth, en.strWidth.GetBuffer(0), 10);
	//_itow(pImage->m_nOriHeight, en.strHeight.GetBuffer(0), 10);
	//en.nBandPassReject = m_nBandPassReject;
	//en.strProc = m_strProc;
	//Mat filterBase = ef->SetEnhanceFilter(m_en, FALSE);
	/////////////////////////////////////////////////////////////////
	nEnd = GetTickCount();
	strProcessingTime.Format(L"[Image Processing : Filter Creation Time] takes %d msec\n", nEnd - nStart);
	UniTrace(strProcessingTime);

	// To Analize Grid Removal Point.
	//displayDFT(dft_image);

	if (filter.empty() == TRUE)
	{
		//enhanced = dft_image.clone();
		AfxMessageBox(L"Fail to create filter");
		return;
	}
	else
	{
		// More Enhance
		//multiply(dft_image, filter, enhanced2);
		/////////////////////////////////////////////////////////////////////////////
		if (dft_image.rows == filter.rows && dft_image.cols == filter.cols)
		{

			multiply(dft_image, filter, result);
			cv::add(dft_image, result, enhanced);
			///////////////////////////////////////////////////////////////
			//multiply(dft_image, filter, result);

			//int nCount = _tstoi(m_en.strGradient);
			//for (int i = 0; i < nCount; i++)
			//{
			//	cv::add(dft_image, result, enhanced);
			//	dft_image = enhanced;
			//}
			//enhanced = dft_image;
			///*enhanced2 = result;*/
			///////////////////////////////////////////////////////////////
			//multiply(dft_image, filter, result);
			//result1 = result.mul(_tstoi(m_en.strGradient));
			//cv::add(dft_image, result1, enhanced);
			////////////////////////////////
			//multiply(dft_image, filterBase, resultBase);
			//cv::add(dft_image, result, matTemp);
			//cv::add(matTemp, result, matTemp2);
			//cv::add(matTemp2, result, enhanced);
			//////////////////////////////////////////////////
			//multiply(dft_image, filter, result);
			//int nCount = _tstoi(m_en.strGradient);
			//for (int i = 0; i < nCount; i++)
			//{
			//	cv::add(dft_image, result, enhanced);
			//	dft_image = enhanced;
			//}
			//enhanced = dft_image;
		}
		else
			return;

	}
	//displayDFT(enhanced);

	// Enhance 1
	shuffleDFT(enhanced);
	cv::idft(enhanced, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
	inversedft.convertTo(inversedft, CV_16UC1, 65535);

	// Enhance 2
	//shuffleDFT(enhanced2);
	//cv::idft(enhanced2, inversedft2, DFT_SCALE | DFT_REAL_OUTPUT);
	//inversedft2.convertTo(inversedft2, CV_16UC1, 65535);
	//cv::addWeighted(inversedft, 1, inversedft2, m_nFreqEnd, 0.0, inversedft);
	/////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////
	//Block
	nWidth = inversedft.cols, nHeight = inversedft.rows;
	//int nLeft = 96;
	//int nTop = 96;
	//Rect rect( nLeft, nTop, nWidth - (192), nHeight - (192)); // left, top, width, height
	int nLeft = 24;
	int nTop = 24;
	Rect rect(nLeft, nTop, nWidth - (48), nHeight - (48)); // left, top, width, height
	Mat subImage = inversedft(rect);

	subImage.copyTo(pImage->m_matRaw);

	cv::resize(pImage->m_matRaw, pImage->m_matRaw, cv::Size(nOriWidth, nOriHeight), 0.0, 0.0, INTER_LANCZOS4);
	//Block End
	//////////////////////////////////////////////////////////////////////////////

	// More Enhance
	//Mat subImage2 = inversedft2(rect);

	//subImage2.copyTo(matDest);

	//cv::resize(matDest, matDest, cv::Size(nOriWidth, nOriHeight), 0.0, 0.0, INTER_LINEAR);

	//cv::add(pImage->m_matRaw, matDest, pImage->m_matRaw);
	/////////////////////////////////////////////////////////////////////////////
}
void CIFFT::HighPassEnhance2(CUniImage* pImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strProcessingTime, strLog;

	Mat src_float, src_float2, result, resultBase, result1, result2;
	Mat dft_image, dft_image2, inversedft, enhanced, enhanced2,inversedft2, filter, matDest, matTemp, matEmpty, matTemp2, matTemp3;
	int nOriWidth = pImage->m_matRaw.cols;
	int nOriHeight = pImage->m_matRaw.rows;
	matTemp = pImage->m_matRaw.clone();
	matEmpty = Mat::zeros(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	UINT nStart = GetTickCount();
	//cv::resize(matTemp, matTemp, cv::Size(matTemp.cols - (96 * 2), matTemp.rows - (96 * 2)),0.0, 0.0, INTER_LINEAR );
	cv::resize(matTemp, matTemp, cv::Size(matTemp.cols - (24 * 2), matTemp.rows - (24 * 2)), 0.0, 0.0, INTER_LANCZOS4);
	UINT nEnd = GetTickCount();

	//int nWidth = matEmpty.cols - (96 * 2);
	//int nHeight = matEmpty.rows - (96 * 2);
	//Mat imROI = matEmpty(cv::Rect(96, 96, nWidth, nHeight));
	int nWidth = matEmpty.cols - (24 * 2);
	int nHeight = matEmpty.rows - (24 * 2);
	Mat imROI = matEmpty(cv::Rect(24, 24, nWidth, nHeight));
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	cv::addWeighted(imROI, 1.0, matTemp, 1.0, 0.0, imROI);
	matTemp.release();
	//SetHighPassMargin(matEmpty); 
	SetHighPassMargin(matEmpty, 24);

	//CEnhanceDataSet en;
	m_en.strAlias = m_strAlias;
	m_en.strGridAlias = m_strGridAlias;
	_itow(m_nFreqStart, m_en.strFreqStart.GetBuffer(0), 10);
	_itow(m_nFreqEnd, m_en.strFreqEnd.GetBuffer(0), 10);
	_itow(m_nGradient, m_en.strGradient.GetBuffer(0), 10);
	_itow(pImage->m_nOriWidth, m_en.strWidth.GetBuffer(0), 10);
	_itow(pImage->m_nOriHeight, m_en.strHeight.GetBuffer(0), 10);
	m_en.nBandPassReject = m_nBandPassReject;
	m_en.strProc = m_strProc;

	matEmpty.convertTo(src_float, CV_32FC2, 1.0 / 65535);

	int nSearchWindowSize = 3;
	if (m_nGradient >= 3 && m_nGradient <= 4)
	{
		if (m_nGradient == 3) nSearchWindowSize = 5;
		if (m_nGradient == 4)
		{
			nSearchWindowSize = 5;
			medianBlur(matEmpty, matEmpty, 3);
		}
	}
	if (m_nGradient >= 5 && m_nGradient <= 6)
	{
		if (m_nGradient == 5) nSearchWindowSize = 5;
		if (m_nGradient == 6)
		{
			nSearchWindowSize = 5;
			medianBlur(matEmpty, matEmpty, 3);
		}
		medianBlur(matEmpty, matEmpty, 5);
	}
	else if(m_nGradient > 5)
	{
		if (m_nGradient == 7) nSearchWindowSize = 5;
		if (m_nGradient == 8)
		{
			medianBlur(matEmpty, matEmpty, 5);
			nSearchWindowSize = 5;
		}
		medianBlur(matEmpty, matEmpty, 5);
		medianBlur(matEmpty, matEmpty, 5);
	}
	
	std::vector<float> h;
	h.push_back(20);
	fastNlMeansDenoising(matEmpty, matEmpty, h, 20, nSearchWindowSize, NORM_L1);

	matEmpty.convertTo(src_float2, CV_32FC2, 1.0 / 65535);
	
	cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
	cv::dft(src_float2, dft_image2, DFT_COMPLEX_OUTPUT);
	shuffleDFT(dft_image);
	shuffleDFT(dft_image2);

	nStart = GetTickCount();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nIndex = 0;
	for (int i = 0; i < nSize; i++)
	{
		if (pBox->m_pUserProfile->m_ID.m_vIEnhance[i]->IsProcExist(m_strProc) == TRUE) // To distingushi detector, need row, col size..
			break;
		nIndex++;
	}

	CIEnhanceFilter* ef = pBox->GetEnFilter(&m_en);	
	if (ef != NULL)
	{
		int nWaitCount = 0;
		while (ef->m_bFilterCreating == TRUE) // prevent confliction between buildregister filter and this.
		{
			if (nWaitCount > 15)
			{
				break;
			}
			Sleep(100);
			nWaitCount++;
			strLog.Format(L"[Image Processing : Waiting Filter Creation for %s]", ef->m_strAlias);
			UniTrace(strLog);
		} // prevent confliction between buildregister filter and this.

		strLog.Format(L"[Image Processing : Find filter has same condition made previously]");
		UniTrace(strLog);
		if (nIndex < pBox->m_pUserProfile->m_ID.m_vIEnhance.size())
		{
			if (pBox->m_pUserProfile->m_ID.m_vIEnhance[nIndex]->IsSameOption(m_en) == TRUE)
			{
				strLog.Format(L"[Image Processing : Found filter has same condition]");
				UniTrace(strLog);
				filter = ef->GetEnhanceFilter(m_en);
			}
			else
			{
				strLog.Format(L"[Image Processing : Cannot find filter has same condition]");
				UniTrace(strLog);
				// In case of True, need to save other options in CEnhanceDataSet.
				filter = ef->SetEnhanceFilter(m_en, FALSE);
			}
		}
		else
		{
			filter = ef->SetEnhanceFilter(m_en, FALSE);
		}
	}
	else
	{
		AfxMessageBox(L"There is no default filter.");
		return;
		//filter = ef->SetEnhanceFilter(m_en, FALSE);
	}
	/////////////////////////////////////////////////////////////////
	//CEnhanceDataSet en;
	//en.strAlias = m_strAlias;
	//en.strGridAlias = m_strGridAlias;
	//_itow(25, en.strFreqStart.GetBuffer(0), 10);
	//_itow(2, en.strFreqEnd.GetBuffer(0), 10);
	//_itow(m_nGradient, en.strGradient.GetBuffer(0), 10);
	//_itow(pImage->m_nOriWidth, en.strWidth.GetBuffer(0), 10);
	//_itow(pImage->m_nOriHeight, en.strHeight.GetBuffer(0), 10);
	//en.nBandPassReject = m_nBandPassReject;
	//en.strProc = m_strProc;
	//Mat filterBase = ef->SetEnhanceFilter(m_en, FALSE);
	/////////////////////////////////////////////////////////////////
	nEnd = GetTickCount();
	strProcessingTime.Format(L"[Image Processing : Filter Creation Time] takes %d msec\n", nEnd - nStart);
	UniTrace(strProcessingTime);

	// To Analize Grid Removal Point.
	//displayDFT(dft_image2);

	if (filter.empty() == TRUE)
	{
		//enhanced = dft_image.clone();
		AfxMessageBox(L"Fail to create filter");
		return;
	}
	else
	{
		// More Enhance
		//multiply(dft_image, filter, enhanced2);
		/////////////////////////////////////////////////////////////////////////////
		if (dft_image.rows == filter.rows && dft_image.cols == filter.cols)
		{

			multiply(dft_image2, filter, result);
			cv::add(dft_image, result, enhanced);
			//multiply(dft_image2, filter, enhanced);
			///////////////////////////////////////////////////////////////
			//multiply(dft_image, filter, result);

			//int nCount = _tstoi(m_en.strGradient);
			//for (int i = 0; i < nCount; i++)
			//{
			//	cv::add(dft_image, result, enhanced);
			//	dft_image = enhanced;
			//}
			//enhanced = dft_image;
			///*enhanced2 = result;*/
			///////////////////////////////////////////////////////////////
			//multiply(dft_image, filter, result);
			//result1 = result.mul(_tstoi(m_en.strGradient));
			//cv::add(dft_image, result1, enhanced);
			////////////////////////////////
			//multiply(dft_image, filterBase, resultBase);
			//cv::add(dft_image, result, matTemp);
			//cv::add(matTemp, result, matTemp2);
			//cv::add(matTemp2, result, enhanced);
			//////////////////////////////////////////////////
			//multiply(dft_image, filter, result);
			//int nCount = _tstoi(m_en.strGradient);
			//for (int i = 0; i < nCount; i++)
			//{
			//	cv::add(dft_image, result, enhanced);
			//	dft_image = enhanced;
			//}
			//enhanced = dft_image;
		}
		else
			return;
		
	}
	//displayDFT(enhanced);
	
	// Enhance 1
	shuffleDFT(enhanced);
	cv::idft(enhanced, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
	inversedft.convertTo(inversedft, CV_16UC1, 65535);

	// Enhance 2
	//shuffleDFT(enhanced2);
	//cv::idft(enhanced2, inversedft2, DFT_SCALE | DFT_REAL_OUTPUT);
	//inversedft2.convertTo(inversedft2, CV_16UC1, 65535);
	//cv::addWeighted(inversedft, 1, inversedft2, m_nFreqEnd, 0.0, inversedft);
	/////////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////////
	//Block
	nWidth = inversedft.cols, nHeight = inversedft.rows;
	//int nLeft = 96;
	//int nTop = 96;
	//Rect rect( nLeft, nTop, nWidth - (192), nHeight - (192)); // left, top, width, height
	int nLeft = 24;
	int nTop = 24;
	Rect rect(nLeft, nTop, nWidth - (48), nHeight - (48)); // left, top, width, height
	Mat subImage = inversedft(rect);

	subImage.copyTo(pImage->m_matRaw);

	cv::resize(pImage->m_matRaw, pImage->m_matRaw, cv::Size(nOriWidth, nOriHeight), 0.0, 0.0, INTER_LANCZOS4);
	//Block End
	//////////////////////////////////////////////////////////////////////////////

	// More Enhance
	//Mat subImage2 = inversedft2(rect);

	//subImage2.copyTo(matDest);

	//cv::resize(matDest, matDest, cv::Size(nOriWidth, nOriHeight), 0.0, 0.0, INTER_LINEAR);

	//cv::add(pImage->m_matRaw, matDest, pImage->m_matRaw);
	/////////////////////////////////////////////////////////////////////////////
}

void CIFFT::LUT_DOUBLE(Mat& src, Mat& dest, double* dTable)
{
	int nWidth = src.cols, nHeight = src.rows;
	int nLength = nWidth * nHeight;
	BYTE* pData = src.data;
	for (int i = 0; i < nLength; i++)
	{
		double dLookup = 0.0;
		unsigned short pBlock = 0, Lookup = 0;
		memcpy(&pBlock, &pData[i * 2], 2);
		dLookup = dTable[pBlock];
		//Lookup = (int) (dLookup * pBlock);
		Lookup = (int)(dLookup);
		memcpy(&dest.data[i * 2], &Lookup, 2);
	}
}

void CIFFT::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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

void CIFFT::SetHighPassMargin(Mat& src, int nMargin)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	int nWidth = src.cols;
	int nHeight = src.rows;
	
	int nFill = nMargin + 1; // CropWidth == CropHeight

	unsigned short* pData = (unsigned short*)src.data, usData = 0;
	// Up
	for (int i = 0; i < nFill; i++)
	{
		for (int j = 0; j < src.cols; j++)
		{
			usData = *(pData + ((src.cols * (nFill+1)) + j));
			*(pData + (src.cols * i + j)) = usData;
		}
	}
	// Bottom
	for (int i = src.rows - nFill; i < src.rows; i++)
	{
		for (int j = 0; j < src.cols; j++)
		{
			usData = *(pData + ((src.cols*(src.rows - (nFill+1)) + j)));
			*(pData + (src.cols * i + j)) = usData;
		}
	}
	// Left
	for (int i = 0; i < src.rows; i++)
	{
		for (int j = 0; j < nFill; j++)
		{
			usData = *(pData + ((src.cols * i) + (nFill+1)));
			*(pData + (src.cols * i + j)) = usData;
		}
	}
	// Right
	for (int i = 0; i < src.rows; i++)
	{
		for (int j = src.cols - nFill; j < src.cols; j++)
		{
			usData = *(pData + ((src.cols * i) + (src.cols - (nFill+1))));
			*(pData + (src.cols * i + j)) = usData;
		}
	}
}