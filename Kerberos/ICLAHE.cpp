#include "stdafx.h"
#include "ICLAHE.h"
#include "IGridFilter.h"
#include "UniDataBox.h"
void drawHist(int histogram[], int nDepth, CString str);
void drawCDF(__int64 histogram[], int nDepth, CString str);
void ShowImage16(Mat& matOrigin, CStringA strA, int nSizeDiv = 4);

CICLAHE::CICLAHE()
{
	m_nType = IP_CLAHE_DEFAULT;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nClahe = 5;
	m_nClaheBox = 1;
}
void CICLAHE::shuffleDFT(Mat& src)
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
void CICLAHE::displayDFT(Mat& src)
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
CICLAHE::~CICLAHE()
{
}

void CICLAHE::Clean()
{

}
void CICLAHE::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
//void CICLAHE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matDest4, matDest5;
//	Mat src_float;
//	Mat dft_image, dft_image_grid, inversedft, dft_image_high, dft_image_low, ori_high, ori_low;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
//		{
//			Mat grad_x, grad_y, grad_x1, grad_y1, abs_xy, diff_xy;
//			Mat abs_grad_x, abs_grad_y, abs_grad_diff_xy;
//
//			pImage->m_matRaw.convertTo(src_float, CV_32FC2, 1.0 / 65535);
//
//			cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
//			shuffleDFT(dft_image);
//
//			displayDFT(dft_image);
//			////////////////////////////
//			CUniDataBox* pBox = CUniDataBox::GetInstance();
//			Size size(3072, 3072);
//			Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//			CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(300);
//			Point center(size.width / 2, size.height / 2);
//			cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
//
//			Mat matROILeftBase(filter, rtLeftBase);
//			pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
//			matROILeftBase.release();
//
//			displayDFT(filter);
//
//			//multiply(dft_image, filter, dft_image_high);
//
//			Mat filter2(size, CV_32FC2, Vec2f(0, 0));
//			CIGridUnit* pUnitBase2 = pBox->m_pGridUnitManager->GetGridUnit(600);
//			cv::Rect rtLeftBase2(center.x - (1500), center.y - pUnitBase2->m_nHeight / 2, pUnitBase2->m_nWidth, pUnitBase2->m_nHeight);
//
//			Mat matROILeftBase2(filter2, rtLeftBase2);
//			pUnitBase2->m_matGridUnit.copyTo(matROILeftBase2);
//			matROILeftBase2.release();
//
//			displayDFT(filter2);
//
//			//multiply(dft_image, filter2, dft_image_low);
//			addWeighted(filter, 1, filter2, 1, 0, filter);
//
//			displayDFT(filter);
//
//			Mat filter3(size, CV_32FC2, Vec2f(0, 0));
//			CIGridUnit* pUnitBase3 = pBox->m_pGridUnitManager->GetGridUnit(1000);
//			cv::Rect rtLeftBase3(center.x - (1500), center.y - pUnitBase3->m_nHeight / 2, pUnitBase3->m_nWidth, pUnitBase3->m_nHeight);
//
//			Mat matROILeftBase3(filter3, rtLeftBase3);
//			pUnitBase3->m_matGridUnit.copyTo(matROILeftBase3);
//			matROILeftBase3.release();
//
//			displayDFT(filter3);
//
//			multiply(filter, filter3, filter);
//
//			displayDFT(filter);
//
//			multiply(dft_image, filter, dft_image_high);
//
//			displayDFT(dft_image_high);
//			
//			////////////////////////////
//			shuffleDFT(dft_image_high);
//			cv::idft(dft_image_high, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
//			inversedft.convertTo(inversedft, CV_16UC1, 65535);
//
//			matDest = inversedft.clone();
//
//			pImage->m_matRaw = matDest.clone();
//
//			matDest.release();
//		}
//	}
//}
//void CICLAHE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matDest4, matDest5;
//	Mat src_float;
//	Mat dft_image, dft_image_grid, inversedft, dft_image_high, dft_image_low, ori_high, ori_low;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
//		{
//			Mat grad_x, grad_y, grad_x1, grad_y1, abs_xy, diff_xy;
//			Mat abs_grad_x, abs_grad_y, abs_grad_diff_xy;
//			//Sobel(pImage->m_matRaw, grad_x, CV_16UC1, 1, 0, 3, 1, 0, BORDER_DEFAULT);
//			//Sobel(pImage->m_matRaw, grad_y, CV_16UC1, 0, 1, 3, 1, 0, BORDER_DEFAULT);
//			//convertScaleAbs(grad_x, abs_grad_x);
//			//convertScaleAbs(grad_y, abs_grad_y);
//			//cv::resize(abs_grad_x, matDest2, cv::Size(abs_grad_x.cols / 4, abs_grad_x.rows / 4), 0, 0, INTER_AREA);
//			//cv::resize(abs_grad_y, matDest3, cv::Size(abs_grad_y.cols / 4, abs_grad_y.rows / 4), 0, 0, INTER_AREA);
//			//imshow("Sobel X", matDest2);
//			//waitKey();
//			//imshow("Sobel Y", matDest3);
//			//waitKey();
//			////cv::subtract(grad_x, grad_y, diff_xy);
//			//addWeighted(grad_x, 1, grad_y, -1, 0, diff_xy);
//
//			pImage->m_matRaw.convertTo(src_float, CV_32FC2, 1.0 / 65535);
//
//			cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
//			shuffleDFT(dft_image);
//
//			displayDFT(dft_image);
//			////////////////////////////
//			CUniDataBox* pBox = CUniDataBox::GetInstance();
//			Size size(3072, 3072);
//			Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//			CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(300);
//			Point center(size.width / 2, size.height / 2);
//			cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
//
//			Mat matROILeftBase(filter, rtLeftBase);
//			pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
//			matROILeftBase.release();
//
//			displayDFT(filter);
//
//			multiply(dft_image, filter, dft_image_high);
//
//			Mat filter2(size, CV_32FC2, Vec2f(0, 0));
//			CIGridUnit* pUnitBase2 = pBox->m_pGridUnitManager->GetGridUnit(320);
//			cv::Rect rtLeftBase2(center.x - (1500), center.y - pUnitBase2->m_nHeight / 2, pUnitBase2->m_nWidth, pUnitBase2->m_nHeight);
//
//			Mat matROILeftBase2(filter2, rtLeftBase2);
//			pUnitBase2->m_matGridUnit.copyTo(matROILeftBase2);
//			matROILeftBase2.release();
//
//			displayDFT(filter2);
//
//			multiply(dft_image, filter2, dft_image_low);
//
//		
//			// Filtering. Average?
//			//GaussianBlur(dft_image, dft_image, cv::Size(5, 5), 2);
//			Mat avg_kernel = Mat::ones(5, 5, CV_32F) / 25.0;
//			filter2D(dft_image_high, dft_image_high, -1, avg_kernel);
//			displayDFT(dft_image_high);
//			////////////////////////////
//			shuffleDFT(dft_image_high);
//			cv::idft(dft_image_high, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
//			inversedft.convertTo(inversedft, CV_16UC1, 65535);
//
//			ori_high = inversedft.clone();
//
//			convertScaleAbs(ori_high, abs_grad_x);
//			
//			cv::resize(abs_grad_x, matDest4, cv::Size(abs_grad_x.cols / 4, abs_grad_x.rows / 4), 0, 0, INTER_AREA);
//			imshow("Highpass average", matDest4);
//			waitKey();
//
//
//			shuffleDFT(dft_image_low);
//			cv::idft(dft_image_low, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
//			inversedft.convertTo(inversedft, CV_16UC1, 65535);
//
//			ori_low = inversedft.clone();
//
//			convertScaleAbs(ori_low, abs_grad_y);
//
//			cv::resize(abs_grad_y, matDest5, cv::Size(abs_grad_y.cols / 4, abs_grad_y.rows / 4), 0, 0, INTER_AREA);
//			imshow("Lowpass", matDest5);
//			waitKey();
//
//
//			addWeighted(ori_high, 1, ori_low, 1, 0, matDest);
//
//			pImage->m_matRaw = matDest.clone();
//
//			matDest.release();
//		}
//	}
//}
//void CICLAHE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matDest4;
//	Mat src_float;
//	Mat dft_image, dft_image_grid, inversedft;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
//		{
//			// CLAHE
//			//cv::Size tileGridSize = cv::Size(m_nClaheBox, m_nClaheBox);
//			//double dClahe = m_nClahe;
//			//dClahe = dClahe / 5; // 1 ~ 20
//			//Ptr<cv::CLAHE> clahe = createCLAHE(dClahe, tileGridSize);
//			//clahe->setClipLimit(dClahe); // 0.1 ~ 2.0
//			//clahe->apply(pImage->m_matRaw, matDest);
//
//			Mat grad_x, grad_y, grad_x1, grad_y1, abs_xy, diff_xy;
//			Mat abs_grad_x, abs_grad_y, abs_grad_diff_xy;
//			Sobel(pImage->m_matRaw, grad_x, CV_16UC1, 1, 0, 3, 1, 0, BORDER_DEFAULT);
//			Sobel(pImage->m_matRaw, grad_y, CV_16UC1, 0, 1, 3, 1, 0, BORDER_DEFAULT);
//			convertScaleAbs(grad_x, abs_grad_x);
//			convertScaleAbs(grad_y, abs_grad_y);
//			cv::resize(abs_grad_x, matDest2, cv::Size(abs_grad_x.cols / 4, abs_grad_x.rows / 4), 0, 0, INTER_AREA);
//			cv::resize(abs_grad_y, matDest3, cv::Size(abs_grad_y.cols / 4, abs_grad_y.rows / 4), 0, 0, INTER_AREA);
//			imshow("Sobel X", matDest2);
//			waitKey();
//			imshow("Sobel Y", matDest3);
//			waitKey();
//			//cv::subtract(grad_x, grad_y, diff_xy);
//			addWeighted(grad_x, 1, grad_y, -1, 0, diff_xy);
//
//
//			diff_xy.convertTo(src_float, CV_32FC2, 1.0 / 65535);
//
//			cv::dft(src_float, dft_image, DFT_COMPLEX_OUTPUT);
//			shuffleDFT(dft_image);
//			
//			displayDFT(dft_image);
//			////////////////////////////
//			CUniDataBox* pBox = CUniDataBox::GetInstance();
//			Size size(3072, 3072);
//			Mat filter(size, CV_32FC2, Vec2f(1, 1));
//
//			CIGridUnit* pUnitBase = pBox->m_pGridUnitManager->GetGridUnit(300);
//			Point center(size.width / 2, size.height / 2);
//			cv::Rect rtLeftBase(center.x - (1500), center.y - pUnitBase->m_nHeight / 2, pUnitBase->m_nWidth, pUnitBase->m_nHeight);
//
//			Mat matROILeftBase(filter, rtLeftBase);
//			pUnitBase->m_matGridUnit.copyTo(matROILeftBase);
//			matROILeftBase.release();
//
//			displayDFT(filter);
//
//			multiply(dft_image, filter, dft_image_grid);
//			dft_image = dft_image_grid.clone();
//			dft_image_grid.release();
//			filter.release();
//
//			displayDFT(dft_image);
//			////////////////////////////
//			shuffleDFT(dft_image);
//			cv::idft(dft_image, inversedft, DFT_SCALE | DFT_REAL_OUTPUT);
//			inversedft.convertTo(inversedft, CV_16UC1, 65535);
//
//			diff_xy = inversedft.clone();
//
//
//			//convertScaleAbs(diff_xy, matDest4);
//			convertScaleAbs(diff_xy, abs_grad_diff_xy);
//			cv::resize(abs_grad_diff_xy, matDest4, cv::Size(abs_grad_diff_xy.cols / 4, abs_grad_diff_xy.rows / 4), 0, 0, INTER_AREA);
//			imshow("Sobel DIFF", matDest4);
//			waitKey();
//
//			//Mat avg_kernel = Mat::ones(5, 5, CV_32F) / 25.0;
//			//filter2D(grad_y, matDest, -1, avg_kernel);
//			//GaussianBlur(abs_grad_y, matDest, cv::Size(5, 5), 2);
//			//convertScaleAbs(matDest, abs_grad_x);
//			//cv::resize(abs_grad_x, matDest3, cv::Size(grad_y.cols / 4, grad_y.rows / 4), 0, 0, INTER_AREA);
//			//imshow("Gaussian Horizontal", matDest3);
//			//waitKey();
//			//matDest.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16UC1);
//			
//			//cv::subtract(pImage->m_matRaw, matDest, matDest4);
//			addWeighted(pImage->m_matRaw, 1, diff_xy, -1, 0, matDest);
//
//			pImage->m_matRaw = matDest.clone();
//			matDest.release();
//		}
//	}
//}
void CICLAHE::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matDest3, matDest4;

	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			// CLAHE
			int nBox = m_nClaheBox;
			cv::Size tileGridSize = cv::Size(nBox, nBox);
			double dClahe = m_nClahe;
			dClahe = dClahe / 5.5; // 1 ~ 20
			Ptr<cv::CLAHE> clahe = createCLAHE(dClahe, tileGridSize);
			clahe->setClipLimit(dClahe); // 0.1 ~ 2.0
			clahe->apply(pImage->m_matRaw, matDest);
			//matDest = equalizeHistogram(pImage);
			pImage->m_matRaw = matDest.clone();


			
			//matDest = equalizeHistogramExceptBk(pImage);
			//matDest = equalizeHistogramEnhanceGradiant(pImage);
			//matDest = equalizeHistogramAverage(pImage);
			//matDest = equalizeHistogram(pImage);
			//matDest = BBHE(pImage);
		}
	}
}
// Sobel
//void CICLAHE::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2, matDest3, matDest4;
//
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL)
//		{
//			Mat grad_x, grad_y, grad_x1, grad_y1, abs_xy;
//			Mat abs_grad_x, abs_grad_y;
//			Sobel(pImage->m_matRaw, grad_x, CV_16S, 1, 0, 3, 1, 0, BORDER_DEFAULT);
//			Sobel(pImage->m_matRaw, grad_y, CV_16S, 0, 1, 3, 1, 0, BORDER_DEFAULT);
//			convertScaleAbs(grad_x, abs_grad_x);
//			convertScaleAbs(grad_y, abs_grad_y);
//			addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, abs_xy);
//			cv::resize(abs_xy, matDest2, cv::Size(abs_xy.cols / 4, abs_xy.rows / 4), 0, 0, INTER_AREA);
//			imshow("Sobel1", matDest2);
//			waitKey();
//
//			Sobel(abs_xy, grad_x1, CV_16S, 1, 0, 3, 1, 0, BORDER_DEFAULT);
//			Sobel(abs_xy, grad_y1, CV_16S, 0, 1, 3, 1, 0, BORDER_DEFAULT);
//
//			convertScaleAbs(grad_x1, abs_grad_x);
//			convertScaleAbs(grad_y1, abs_grad_y);
//			addWeighted(abs_grad_x, 0.5, abs_grad_y, 0.5, 0, matDest4);
//			//boxFilter(matDest4, matDest, -1, cv::Size(8, 8));
//
//			GaussianBlur(matDest4, matDest, cv::Size(5, 5), 2);
//
//
//			cv::resize(matDest, matDest2, cv::Size(matDest.cols / 4, matDest.rows / 4), 0, 0, INTER_AREA);
//			imshow("Laplacian", matDest2);
//			waitKey();
//			matDest3.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
//			for (int i = 0; i < pImage->m_matRaw.cols*pImage->m_matRaw.rows; i++)
//			{
//				unsigned short brick = 0;
//				memcpy(&brick, &matDest.data[i], sizeof(unsigned char));
//				memcpy(&matDest3.data[i * 2], &brick, sizeof(unsigned short));
//			}
//			//boxFilter(matDest3, matDest4, -1, cv::Size(12, 12));
//
//			addWeighted(pImage->m_matRaw, 1.0, matDest3, 6.0, 0, matDest);
//			pImage->m_matRaw = matDest.clone();
//
//			// CLAHE
//			//cv::Size tileGridSize = cv::Size(8, 8);
//			////Ptr<cv::CLAHE> clahe = createCLAHE(m_nClahe, tileGridSize);
//			//Ptr<cv::CLAHE> clahe = createCLAHE(1000, tileGridSize);
//			////clahe->setClipLimit(m_nClahe);
//			//clahe->apply(pImage->m_matRaw, matDest);
//
//			//matDest = equalizeHistogram(pImage);
//			//pImage->m_matRaw = matDest.clone();
//
//			/*add(pImage->m_matRaw, matDest, matDest2);
//			pImage->m_matRaw = matDest2.clone();*/
//			pImage->m_matRaw = matDest.clone();
//
//			matDest2.release();
//			matDest3.release();
//			matDest4.release();
//			grad_x.release(); grad_y.release();
//			abs_grad_x.release(); abs_grad_y.release();
//		}
//		matDest.release();
//	}
//}
CICLAHE& CICLAHE::operator=(const CICLAHE& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nClahe = ip.m_nClahe;
	m_nClaheBox = ip.m_nClaheBox;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}
void CICLAHE::Assign(const CImageProcessing& ip)
{
	CICLAHE* pIP = (CICLAHE*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_nClahe = pIP->m_nClahe;
	m_nClaheBox = pIP->m_nClaheBox;
}
void CICLAHE::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;

	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nClahe = msg.m_nClahe;
	m_nClaheBox = msg.m_nClaheBox;
}

Mat CICLAHE::equalizeHistogramEnhanceGradiant(CUniImage* pImage)
{
	Mat equalized;
	// Create Histogram
	int nDepth = pow(2.0, 15);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	__int64* pCDF2 = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	memset(pCDF2, 0, sizeof(__int64)* nDepth);
	memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = pImage->m_nOriWidth * pImage->m_nOriHeight;

	unsigned char* pData = pImage->m_matRaw.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		//if (nBkLimit < block)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}
	//drawHist(pHist, nDepth);
	//////////////////////////////////////////////////////////////////////////////
	__int64 nCumArray[20];
	for (int i = 0; i < 20; i++)
	{
		__int64 nCum = 0;
		for (int j = 0; j < 500; j++)
		{
			nCum += pHist[(i * 500) + j];
		}
		nCumArray[i] = nCum;
	}
	// Check most cumulated range.
	int nBkMostIndex = 0, nBkMostVal = 0, nMaxCum = 0, nValueCum;
	nMaxCum = nCumArray[0];
	for (int i = 0; i < 20; i++)
	{
		nValueCum = nCumArray[i];
		if (nMaxCum <= nValueCum)
		{
			nMaxCum = nValueCum;
			nBkMostIndex = i;
		}
	}
	int nCumBk = 0;
	for (int i = 0; i <= nBkMostIndex; i++)
		nCumBk += nCumArray[i];
	//////////////////////////////////////////////////////////////////////////////
	// Create CDF
	int nNewStartIndex = 0;
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 0)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
			pCDF[i] += pHist[i];
	}
	
	//drawCDF(pCDF, nDepth, L"CDF");

	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] > nCumBk)
		{
			nNewStartIndex = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] < nCumBk)
		{
			pCDF[i] = 0;
		}
	}
	////////////////////////////////////////////////////////////////////
	int* pGradient = NULL;
	pGradient = new int[nDepth];
	memset(pGradient, 0, sizeof(int)*nDepth);
	for (int i = 0; i < nDepth-1; i++)
	{
		pGradient[i] = pCDF[i + 1] - pCDF[i];
	}
	__int64 nSum = 0, nCount2 = 0;
	for (int i = 0; i < nDepth - 1; i++)
	{
		if (pGradient[i] > 0)
		{
			nSum += pGradient[i];
			nCount2++;
		}
	}
	int nAveGradient = nSum / nCount2;
	drawHist(pGradient, 15, L"Gradient");
	// Cal Histogram Equalized.
	int nCount3 = 0;
	
	pCDF2[0] = pCDF[0];
	for (int i = 0; i < nDepth; i++)
	{
		if (pGradient[i] > nAveGradient)
		{
			pCDF2[i] = pCDF[i] - nAveGradient;
			nCount3++;
		}
		else
			pCDF2[i] = pCDF[i];
		//if (pGradient[i] < nAveGradient)
		//{
		//	pCDF2[i + 1] = pCDF[i] + nAveGradient;
		//	nCount3++;
		//	if (pGradient[i] > 28000)
		//	{
		//		int a = 1;
		//	}
		//}
		//else
		//	pCDF2[i + 1] = pCDF[i];

	}
	//drawCDF(pCDF2, nDepth, L"CDF-AVE UP");
	// Cal Histogram Equalized.
	for (int i = 0; i < nDepth; i++)
	{
		pLK[i] = (nDepth-1) * pCDF2[i] / (nCount - nCumBk);
	}

	equalized.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	LUT16(pImage->m_matRaw, equalized, pLK);

	delete[] pHist;
	delete[] pCDF;
	delete[] pCDF2;
	delete[] pLK;
	delete[] pGradient;

	return equalized;
}
Mat CICLAHE::BBHE(CUniImage* pImage)
{
	Mat equalized;
	// Create Histogram
	int nBitDepth = 15;
	int nDepth = pow(2.0, nBitDepth);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);

	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = pImage->m_nOriWidth * pImage->m_nOriHeight;

	unsigned char* pData = pImage->m_matRaw.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}
	// Cal average cotrast.
	__int64 nSum = 0;
	for (int i = 0; i < nDepth; i++)
	{
		nSum += (pHist[i] * i);
	}
	int nAveContrast = (nSum / nSize) * 0.7;

	Mat matUnderAve, matOverAve, matDest, matUnderResult, matOverResult, matUnder, matOver;
	cv::threshold(pImage->m_matRaw, matUnderAve, nAveContrast,0, THRESH_TOZERO_INV);
	
	cv::threshold(pImage->m_matRaw, matOverAve, nAveContrast, 0, THRESH_TOZERO);

	matUnderResult = equalizeHistogram(matUnderAve, pImage->m_nOriWidth, pImage->m_nOriHeight, nBitDepth);
	matOverResult = equalizeHistogram(matOverAve, pImage->m_nOriWidth, pImage->m_nOriHeight, nBitDepth);
	
	//bitwise_and(matUnderResult, matUnderAve, matUnder);
	//bitwise_and(matOverResult, matOverAve, matOver);
	addWeighted(matUnderResult, 0.5, matOverResult, 0.5, 1, matDest);
	//add(matUnder, matOver, matDest);
	//add(matUnderAve, matOverAve, matDest);
	//matDest = matUnderAve;

	delete[] pHist;

	return matDest;
}

Mat CICLAHE::equalizeHistogramExceptBk(CUniImage* pImage)
{
	Mat equalized;
	// Create Histogram
	int nDepth = pow(2.0, 15);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = pImage->m_nOriWidth * pImage->m_nOriHeight;

	unsigned char* pData = pImage->m_matRaw.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		//if (nBkLimit < block)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}
	__int64 nCumArray[20];
	for (int i = 0; i < 20; i++)
	{
		__int64 nCum = 0;
		for (int j = 0; j < 500; j++)
		{
			nCum += pHist[(i*500) + j];
		}
		nCumArray[i] = nCum;
	}
	// Check most cumulated range.
	int nBkMostIndex = 0, nBkMostVal = 0, nMaxCum = 0, nValueCum;
	nMaxCum = nCumArray[0];
	for (int i = 0; i < 20; i++)
	{
		nValueCum = nCumArray[i];
		if (nMaxCum <= nValueCum)
		{
			nMaxCum = nValueCum;
			nBkMostIndex = i;
		}
	}
	int nCumBk = 0;
	for(int i=0; i <= nBkMostIndex; i++)
		nCumBk += nCumArray[i];
	//nAverageBk *= 1.1;

	// Create CDF
	int nNewStartIndex = 0;
	for (int i = 0; i < nDepth; i++)
	{
		if(i > 0)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
			pCDF[i] += pHist[i];
	}

	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] > nCumBk)
		{
			nNewStartIndex = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] < nCumBk)
		{
			pCDF[i] = 0;
		}
	}
	// Cal Histogram Equalized.
	for (int i = 0; i < nDepth; i++)
	{
		//pLK[i] = (nDepth-1) * pCDF[i] / nCount;
		if (pCDF[i] > 0)
			pLK[i] = (nDepth - 1) * pCDF[i] / (nCount - nCumBk);
		else
			pLK[i] = 0;
	}

	equalized.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	LUT16(pImage->m_matRaw, equalized, pLK);

	delete[] pHist;
	delete[] pCDF;
	delete[] pLK;

	return equalized;
}
Mat CICLAHE::equalizeHistogram(Mat& matSrc, int nWidth, int nHeight, int nBitDepth)
{
	Mat equalized;
	// Create Histogram
	int nDepth = pow(2.0, nBitDepth);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = nWidth * nHeight;

	unsigned char* pData = matSrc.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}

	// Create CDF
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 0)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
			pCDF[i] += pHist[i];
	}
	// Cal Histogram Equalized.
	for (int i = 0; i < nDepth; i++)
	{
		pLK[i] = (nDepth - 1) * pCDF[i] / nCount;
	}

	equalized.create(nHeight, nWidth, CV_16U);
	LUT16(matSrc, equalized, pLK);

	delete[] pHist;
	delete[] pCDF;
	delete[] pLK;

	return equalized;
}

Mat CICLAHE::equalizeHistogram(CUniImage* pImage)
{
	Mat equalized;
	// Create Histogram
	double dMax, dMin;
	dMax = 0;
	dMin = 0;
	minMaxLoc(pImage->m_matRaw, &dMin, &dMax);

//	int nDepth = pow(2.0, 15);
	int nDepth = dMax + 10;

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = pImage->m_nOriWidth * pImage->m_nOriHeight;

	unsigned char* pData = pImage->m_matRaw.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}

	// Create CDF
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 0)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
			pCDF[i] += pHist[i];

		CString str;
		str.Format(L"[CDF Value: %d] %d\n",i,  pCDF[i]);
		UniTrace(str);
	}
	float fMaxCDF = 0, fThresholdCDF =0;
	fMaxCDF = pCDF[nDepth - 1];
	fThresholdCDF = fMaxCDF * 0.8;
	int nIndex = 0;
	for (int i = nDepth - 1; i > 0; i--)
	{
		if (pCDF[i] < fThresholdCDF)
		{
			nIndex = i;
			break;
		}
	}
	// Cal Histogram Equalized.
	for (int i = 0; i < nDepth; i++)
	{
		//pLK[i] = (nDepth-1) * pCDF[i] / nCount;
		pLK[i] = pCDF[i] / (nIndex - 1);
		CString str;
		str.Format(L"[Equalized Value: %d] %d\n", i, pLK[i]);
		UniTrace(str);
	}

	equalized.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	LUT16(pImage->m_matRaw, equalized, pLK);

	delete[] pHist;
	delete[] pCDF;
	delete[] pLK;

	return equalized;
}

void CICLAHE::LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax)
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
			if (pBlock >= nMax) pBlock = nMax -1;
		}
		else
			if (pBlock > 65535) pBlock = 65535;
		Lookup = usTable[pBlock];
		memcpy(&dest.data[i * 2], &Lookup, 2);
	}
}

Mat CICLAHE::equalizeHistogramAverage(CUniImage* pImage)
{
	Mat equalized;
	// Create Histogram
	int nDepth = pow(2.0, 15);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	__int64* pCDF2 = new __int64[nDepth];
	unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	memset(pCDF2, 0, sizeof(__int64)* nDepth);
	memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = pImage->m_nOriWidth * pImage->m_nOriHeight;

	unsigned char* pData = pImage->m_matRaw.data;
	int nBkLimit = 10000, nCount = 0;
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		//if (nBkLimit < block)
		{
			pHist[block] += 1;
			nCount += 1;
		}
	}
	drawHist(pHist, nDepth, L"eq");
	//////////////////////////////////////////////////////////////////////////////
	__int64 nCumArray[30];
	for (int i = 0; i < 30; i++)
	{
		__int64 nCum = 0;
		for (int j = 0; j < 300; j++)
		{
			nCum += pHist[(i * 300) + j];
		}
		nCumArray[i] = nCum;
	}
	// Check most cumulated range.
	int nBkMostIndex = 0, nBkMostVal = 0, nMaxCum = 0, nValueCum;
	nMaxCum = nCumArray[0];
	for (int i = 0; i < 30; i++)
	{
		nValueCum = nCumArray[i];
		if (nMaxCum <= nValueCum)
		{
			nMaxCum = nValueCum;
			nBkMostIndex = i;
		}
	}
	int nCumBk = 0;
	for (int i = 0; i <= nBkMostIndex; i++)
		nCumBk += nCumArray[i];
	//////////////////////////////////////////////////////////////////////////////
	// Create CDF
	int nNewStartIndex = 0;
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 0)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
			pCDF[i] += pHist[i];
	}

	drawCDF(pCDF, nDepth, L"CDF");

	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] > nCumBk)
		{
			nNewStartIndex = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		if (pCDF[i] < nCumBk)
		{
			pCDF[i] = 0;
		}
	}
	////////////////////////////////////////////////////////////////////
	int* pGradient = NULL;
	pGradient = new int[nDepth];
	memset(pGradient, 0, sizeof(int)*nDepth);
	for (int i = 0; i < nDepth - 1; i++)
	{
		pGradient[i] = pCDF[i + 1] - pCDF[i];
	}
	__int64 nSum = 0, nCount2 = 0;
	for (int i = 0; i < nDepth - 1; i++)
	{
		if (pGradient[i] > 0)
		{
			nSum += pGradient[i];
			nCount2++;
		}
	}
	int nAveGradient = nSum / nCount2;
	// Cal Histogram Equalized.
	int nCount3 = 0;
	for (int i = 0; i < nDepth ; i++)
	{
		if (i == 0)
			pCDF2[i] = pCDF[i];
		else
			pCDF2[i] = pCDF2[i - 1] + nAveGradient;
	}
	drawCDF(pCDF2, nDepth, L"CDF-AVE UP");
	// Cal Histogram Equalized.
	for (int i = 0; i < nDepth; i++)
	{
		pLK[i] = (nDepth - 1) * pCDF2[i] / (nCount - nCumBk);
	}

	equalized.create(pImage->m_matRaw.rows, pImage->m_matRaw.cols, CV_16U);
	LUT16(pImage->m_matRaw, equalized, pLK);

	delete[] pHist;
	delete[] pCDF;
	delete[] pCDF2;
	delete[] pLK;
	delete[] pGradient;

	return equalized;
}
void drawHist(int histogram[], int nDepth, CString str)
{
	int hist_w = nDepth;
	int hist_h = nDepth/4;
	
	Mat histImage(hist_h, hist_w, CV_8UC3, Scalar(0, 0, 0)), histResize;

	for (int i = 0; i < nDepth; i++)
	{
		line(histImage, Point(i, hist_h), Point(i, hist_h-(histogram[i] /4)), Scalar(0, 0, 255));
	}
 	cv::resize(histImage, histResize, Size(1024, 512));
	//histImage.release();
	CStringA strA;
	strA = str;
	imshow(strA.GetBuffer(0), histResize);
	waitKey(0);
}
void drawCDF(__int64 histogram[], int nDepth, CString str)
{
	int hist_w = nDepth;
	int hist_h = nDepth/4;

	Mat histImage(hist_h, hist_w, CV_8UC3, Scalar(0, 0, 0)), histResize;

	for (int i = 0; i < nDepth; i++)
	{
		line(histImage, Point(i, hist_h), Point(i, hist_h - (histogram[i] / (nDepth/16+1))), Scalar(0, 255, 0));
	}
 	cv::resize(histImage, histResize, Size(1024, 512));
	//histImage.release();
	CStringA strA;
	strA = str;
	imshow(strA.GetBuffer(0), histResize);
	waitKey(0);
}

Mat CICLAHE::LaplacianPyramid(CUniImage* pImage, int nLevel)
{
	const int nMaxLevel = 10;
	Mat pyrDownMat[nMaxLevel], pyrUpMat[nMaxLevel], cvLaplacian[nMaxLevel], LaplacianPy[nMaxLevel];
	Mat Laplacian, Tmp, TopLayer;
	if (nLevel > 10) nLevel = 10;
	
	pyrDownMat[0] = pImage->m_matRaw;
	for (int i = 0; i < nLevel-1; i++)
	{
		cv::pyrDown(pyrDownMat[i], pyrDownMat[i+1], Size(pyrDownMat[i].cols / 2, pyrDownMat[i].rows / 2));
	}
	pyrUpMat[nLevel - 1] = pyrDownMat[nLevel - 1];
	for (int i = nLevel-1; i > 0; i--)
	{
		//cv::pyrUp(pyrUpMat[i], pyrUpMat[i-1]);
		cv::pyrUp(pyrDownMat[i], pyrUpMat[i - 1], Size(pyrDownMat[i].cols * 2, pyrDownMat[i].rows * 2));
	}
	for (int i = 0; i < nLevel-1 ; i++)
	{
		CStringA str;
		str.Format("Laplacian %d Level", i);
		subtract(pyrDownMat[i], pyrUpMat[i], LaplacianPy[i]);
		ShowImage16(LaplacianPy[i], str, 1);
	}
	Tmp = pyrUpMat[nLevel-1];
	Mat mulValue(pImage->m_nOriWidth, pImage->m_nOriHeight, CV_16UC1,Scalar(2.0));
	for (int i = nLevel - 1; i > 0 ; i--)
	{
		TopLayer = Tmp;

		cv::pyrUp(TopLayer, Tmp);
		if (i == 1)
		{
			Tmp = Tmp.mul(1.3);
			LaplacianPy[i - 1] = LaplacianPy[i - 1].mul(5);
		}

		add(Tmp, LaplacianPy[i-1], Tmp);
	}
	Laplacian = Tmp;
	//Laplacian = L
	return Laplacian;
}
//if (i == nLevel - 1)
//if (i == 1 && i == 2)
//{
//	//cv::multiply(2, Tmp, TopLayer);			
//	cv::multiply(10, LaplacianPy[i - 1], LaplacianPy[i - 1]);
//}

void ShowImage16(Mat& matOrigin, CStringA strA, int nSizeDiv)
{
	Mat matShow;
	matOrigin.convertTo(matShow, CV_8U, 0.00769);
	cv::resize(matShow, matShow, cv::Size(matShow.cols / nSizeDiv, matShow.rows / nSizeDiv), 0, 0, INTER_AREA);
	imshow(strA.GetBuffer(0), matShow);
	//waitKey(0);
}
unsigned short* CICLAHE::CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse)
{
	double dBitDepth = dMax - dMin + 1;
	unsigned short* usTable = new unsigned short[dBitDepth];
	unsigned short* usTable2 = new unsigned short[dBitDepth];
	double dGammaUse = 1.0;
	if (bReverse == TRUE) // Gaussian
	{
		dGammaUse = dGamma;
		for (int i = 0; i < dBitDepth; i++)
		{
			usTable[i] =  (saturate_cast<unsigned short> (pow(i / dBitDepth, dGammaUse)*dBitDepth));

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
			usTable2[i] =  usTable[nReverse];

			//int nShare = i % 100;
			//if (nShare == 0)
			//{
			//	CString strPrint;
			//	strPrint.Format(L"Index is %d, nReverse : %d, Reverse Gamma Curve is %d\n", i, nReverse, usTable2[i]);
			//	UniTrace(strPrint);
			//}
		}
		//drawHist((int*)usTable, 15, L"Reverse");
		for (int i = 0; i < dBitDepth; i++)
		{
			double dGammaValue = usTable2[i], dResult = 0.0;
			dGammaValue /= dMax;
			dResult = (i * dGammaValue * 10);
			usTable[i] = dResult;
			int nShare = i % 100;
			//if (nShare == 0)
			//{
			//	CString strPrint;
			//	strPrint.Format(L"Index is %d, GammaValue is %.04f, Reverse Curve : %d\n", i , dGammaValue, usTable[i]);
			//	UniTrace(strPrint);
			//}
		}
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

	return usTable;
}