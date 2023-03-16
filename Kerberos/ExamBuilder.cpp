#include "stdafx.h"
#include "ExamBuilder.h"
#include "ImageInfo.h"
#include "UniImage.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "Detector.h"
#include "DetectorManager.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include "Patient.h"
#include "LangCode.h"
#include "UniDcmHeader.h"
#include "ExamLoader.h"
#include "StudyWnd.h"
#include "SeriesWnd.h"
#include "ImageWnd.h"
#include "ProcessWnd.h"
#include "CaptureImageProcessView.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureBaseWnd.h"
#include "MainFrm.h"
#include "StitchingObject.h"
#include "LaplacianBlending.h"
extern CString g_strTempImage;




Mat getEnhance(Size size)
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

Mat getHighPassFilter(Size size)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = 30;
	double n = 2;

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
			tmp.at<float>(i, j) = 1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n)))));
		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;
	merge(toMerge, 2, filter);
	return filter;
}

Mat getButterWorthFilter(Size size)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = 50;
	double n = 2;

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			radius = (double) sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
			tmp.at<float>(i, j) = (float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))));
		}
	}
	Mat toMerge[] = { tmp, tmp };
	Mat filter;
	merge(toMerge, 2, filter);
	return filter;
}

Mat getBandPassFilter(Size size)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = 30;
	double n = 2;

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

	Mat butter = getButterWorthFilter(size), result;
	subtract(butter, filter, result);

	return result;
}
Mat getCrossFilter(Size size)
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
			else if (j > (tmp.cols / 2 - 10) && j < (tmp.cols / 2 + 10) && i < (tmp.rows / 2 - 10))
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

Mat getIdealLowPassFilter(Size size)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	circle(filter, size / 2, 500, Vec2f(1, 1), -1);
	return filter;
}

Mat getEnhance(Size size, float fValueR, float fValueV)
{
	Mat filter(size, CV_32FC2, Vec2f(0, 0));
	rectangle(filter, Point(0, 0), Point(size.width, size.height), Vec2f(fValueR, fValueV), -1);
	return filter;
}

void displayDFT(Mat& src)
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

void shuffleDFT(Mat& src)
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

CExamBuilder* CExamBuilder::m_pInstance = NULL;

CExamBuilder::CExamBuilder()
{
}


CExamBuilder::~CExamBuilder()
{

}

CExamBuilder* CExamBuilder::CreateInstance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CExamBuilder;
		//InitializeCriticalSection(&csExamLoad);
		return m_pInstance;
	}
	return m_pInstance;
}

CExamBuilder* CExamBuilder::GetInstance()
{
	if (m_pInstance != NULL)
	{
		return m_pInstance;
	}
	return NULL;
}
//CUniImage* CExamBuilder::GetImageOnMem(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector)
//{
//	CUniImage* pUniImage = NULL;
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	CLangCode lang;
//	CString strLog;
//	try
//	{
//		if (pDetector != NULL)
//		{
//			//strLog.Format(L"CExamBuilder::GetImageOnMem() - Detector : %s", pDetector->m_strAlias);
//			//UniTrace(strLog);
//
//			//int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;
//
//			//nWidth = _tstoi(pDetector->m_strCol);
//			//nHeight = _tstoi(pDetector->m_strRow);
//			//nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;
//
//			//CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series
//
//			//if (pDetector->m_pBufAcquired == NULL)
//			//{
//			//	strLog.Format(L"CExamBuilder::GetImageOnMem() - NO BUFFER ACQUIRED");
//			//	UniTrace(strLog);
//
//			//	return NULL;
//			//}
//			//strLog.Format(L"CExamBuilder::GetRawImage() - START");
//			//UniTrace(strLog);
//
//			//pUniImage = GetRawImage(pDetector->m_pBufAcquired, pIO, nWidth, nHeight, nDepth);
//
//			//strLog.Format(L"CExamBuilder::GetRawImage() - END");
//			//UniTrace(strLog);
//
//			//pDetector->m_pBufAcquired = NULL;
//			int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;
//			if (pDetector->m_strFilePath.GetLength() < 1)
//			{
//				return NULL;
//			}
//			nWidth = _tstoi(pDetector->m_strCol);
//			nHeight = _tstoi(pDetector->m_strRow);
//			nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;
//
//			CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series
//
//			pUniImage = GetRawImage(pDetector->m_strFilePath, pIO, nWidth, nHeight, nDepth);
//
//			// Crop
//			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
//			{
//				if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
//				{
//					cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LINEAR);
//				}
//			}
//			//else if(pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
//			//{
//			//	int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
//			//	if (pUniImage->OutlineRaw(nWidth, nHeight, nLineWidth));
//			//}
//			strLog.Format(L"CExamBuilder::CreateRawOriginal()");
//			UniTrace(strLog);
//
//			pUniImage->CreateRawOriginal();
//
//			strLog.Format(L"CExamBuilder::RunFirstImageProcessing()");
//			UniTrace(strLog);
//
//			pSeries->RunFirstImageProcessing(pUniImage);
//
//			strLog.Format(L"CExamBuilder::CreateRawBackup()");
//			UniTrace(strLog);
//
//			pUniImage->CreateRawBackup();
//
//			strLog.Format(L"CExamBuilder::RunImageProcessing()");
//			UniTrace(strLog);
//
//			pSeries->RunImageProcessing(pUniImage);
//
//			pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.
//
//														//nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
//														//nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);
//			nWWidth = pUniImage->m_nWWidth;
//			nWCenter = pUniImage->m_nWLevel;
//			//pSeries->RunImageProcessing(pUniImage);
//
//			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingX);
//			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY);
//			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
//			{
//				pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f; // Crop 8 or 16pixel.
//				pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f;
//			}
//			pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
//			pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
//			pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
//			pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
//			pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
//			pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
//			pIO->m_pUniImage->m_nOriWidth = nWidth;
//			pIO->m_pUniImage->m_nOriHeight = nHeight;
//			pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = pIO->m_ObjectContent.m_nWindowCenter;
//			pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = pIO->m_ObjectContent.m_nWindowWidth;
//			pUniImage->SetObjectContent(&pIO->m_ObjectContent);
//
//			CImageInfo info;
//			CString strSpecificCharactor;
//			strSpecificCharactor = L"ISO_IR 6";
//			strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
//			info.SetGeneralInfo(strSpecificCharactor,
//				pDetector->m_strCompany, L"INVIZ Co., Ltd", L"", pDetector->m_strDetectorManufacturerModelName);
//
//			CString strPatientBirthDate;
//			if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
//				strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
//			else if (strPatientBirthDate.GetLength() == 8)
//				strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;
//
//			info.SetPatientInfo(
//				pStudy->m_StudyContent.m_strPatientName,
//				pStudy->m_StudyContent.m_strPatientID,
//				strPatientBirthDate,
//				pStudy->m_StudyContent.m_strPatientSex,
//				pStudy->m_StudyContent.m_strPatientAge);
//			CString strStudyDate, strStudyTime;
//			strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
//			strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));
//
//			strLog.Format(L"CExamBuilder::SetStudyInfo()");
//			UniTrace(strLog);
//
//			info.SetStudyInfo(
//				pStudy->m_StudyContent.m_strStudyInstanceUID,
//				strStudyDate,
//				strStudyTime,
//				pStudy->m_StudyContent.m_strReferDoctorName,
//				L"1",
//				pStudy->m_StudyContent.m_strAccessNo,
//				pStudy->m_StudyContent.m_strStudyDesc);
//
//			CString strSeriesDate, strSeriesTime;
//			strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
//			strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));
//
//			strLog.Format(L"CExamBuilder::SetSeriesInfo()");
//			UniTrace(strLog);
//
//			info.SetSeriesInfo(
//				pSeries->m_SeriesContent.m_strModality,
//				pSeries->m_SeriesContent.m_strSeriesInstanceUID,
//				GetString(pSeries->m_SeriesContent.m_nSeriesNo),
//				L"",
//				strSeriesDate,
//				strSeriesTime,
//				L"",
//				pSeries->m_SeriesContent.m_strSeriesDesc,
//				pSeries->m_SeriesContent.m_strSeriesDesc,
//				pBox->m_strUserName,
//				pSeries->m_SeriesContent.m_strSeriesDesc,
//				pSeries->m_SeriesContent.m_strSeriesDesc);
//			//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
//			//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"
//
//			CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;
//			strWidth.Format(L"%d", nWidth);
//			strHeight.Format(L"%d", nHeight);
//			strWCenter.Format(L"%d", nWCenter);
//			strWWidth.Format(L"%d", nWWidth);
//			strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
//			strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);
//
//			strLog.Format(L"CExamBuilder::SetImageInfo()");
//			UniTrace(strLog);
//
//			info.SetImageInfo(
//				L"1.2.840.10008.5.1.4.1.1.1.1.1",
//				pIO->m_ObjectContent.m_strSOPInstanceUID,
//				L"1",
//				L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
//				L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
//				L"0", L"", L"U", strWCenter, strWWidth,
//				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
//				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
//			);
//
//			info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;
//
//			strLog.Format(L"CExamBuilder::CreateDcmData()");
//			UniTrace(strLog);
//
//			if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
//			{
//				CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";
//
//				strLog.Format(L"CExamBuilder::WriteDcmDataOriginal() - %s", strFullPathOriginal);
//				UniTrace(strLog);
//
//				pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);
//
//				strLog.Format(L"CExamBuilder::SetDemographicInfoCapture()");
//				UniTrace(strLog);
//
//				pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
//				return pUniImage;
//			}
//			else
//				return NULL;
//
//		}
//	}
//	catch (...)
//	{
//		return NULL;
//	}
//
//	return NULL;
//}
CUniImage* CExamBuilder::GetImageOnMem(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CLangCode lang;
	CString strLog;
	try
	{
		if (pDetector != NULL)
		{
			strLog.Format(L"CExamBuilder::GetImageOnMem() - Detector : %s", pDetector->m_strAlias);
			UniTrace(strLog);

			int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;

			nWidth = _tstoi(pDetector->m_strCol);
			nHeight = _tstoi(pDetector->m_strRow);
			nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;

			CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series

			if (pDetector->m_pBufAcquired == NULL)
			{
				strLog.Format(L"CExamBuilder::GetImageOnMem() - NO BUFFER ACQUIRED");
				UniTrace(strLog);

				return NULL;
			}
			strLog.Format(L"CExamBuilder::GetRawImage() - START");
			UniTrace(strLog);

			pUniImage = GetRawImage(pDetector->m_pBufAcquired, pIO, nWidth, nHeight, nDepth);

			strLog.Format(L"CExamBuilder::GetRawImage() - END");
			UniTrace(strLog);

			pDetector->m_pBufAcquired = NULL;

			// Crop
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
			{
				if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
				{
					cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
				}
			}
			//else if(pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
			//{
			//	int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
			//	if (pUniImage->OutlineRaw(nWidth, nHeight, nLineWidth));
			//}
			strLog.Format(L"CExamBuilder::CreateRawOriginal()");
			UniTrace(strLog);

			pUniImage->CreateRawOriginal();

			strLog.Format(L"CExamBuilder::RunFirstImageProcessing()");
			UniTrace(strLog);

			pSeries->RunFirstImageProcessing(pUniImage);

			strLog.Format(L"CExamBuilder::CreateRawBackup()");
			UniTrace(strLog);

			pUniImage->CreateRawBackup();

			strLog.Format(L"CExamBuilder::RunImageProcessing()");
			UniTrace(strLog);

			// Preview Function : Blocked to show preview initially. And, CMainFrame::OnTimer call OnBtnApply to process image.
			// pSeries->RunImageProcessing(pUniImage);
			// End
			pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.

														//nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
														//nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);
			nWWidth = pUniImage->m_nWWidth;
			nWCenter = pUniImage->m_nWLevel;
			//pSeries->RunImageProcessing(pUniImage);

			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingX);
			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY);
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
			{
				pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f; // Crop 8 or 16pixel.
				pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f;
			}
			pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
			pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
			pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
			pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
			pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
			pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
			pIO->m_pUniImage->m_nOriWidth = nWidth;
			pIO->m_pUniImage->m_nOriHeight = nHeight;
			pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = pIO->m_ObjectContent.m_nWindowCenter;
			pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = pIO->m_ObjectContent.m_nWindowWidth;
			pUniImage->SetObjectContent(&pIO->m_ObjectContent);

			CImageInfo info;
			CString strSpecificCharactor;
			strSpecificCharactor = L"ISO_IR 6";
			strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
			info.SetGeneralInfo(strSpecificCharactor,
				pDetector->m_strCompany, L"INVIZ Co., Ltd", L"VisionMaker", pDetector->m_strDetectorManufacturerModelName);

			CString strPatientBirthDate;
			if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
				strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
			else if (strPatientBirthDate.GetLength() == 8)
				strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

			info.SetPatientInfo(
				pStudy->m_StudyContent.m_strPatientName,
				pStudy->m_StudyContent.m_strPatientID,
				strPatientBirthDate,
				pStudy->m_StudyContent.m_strPatientSex,
				pStudy->m_StudyContent.m_strPatientAge);
			CString strStudyDate, strStudyTime;
			strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
			strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));

			strLog.Format(L"CExamBuilder::SetStudyInfo()");
			UniTrace(strLog);

			info.SetStudyInfo(
				pStudy->m_StudyContent.m_strStudyInstanceUID,
				strStudyDate,
				strStudyTime,
				pStudy->m_StudyContent.m_strReferDoctorName,
				L"1",
				pStudy->m_StudyContent.m_strAccessNo,
				pStudy->m_StudyContent.m_strStudyDesc);

			CString strSeriesDate, strSeriesTime;
			strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
			strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));

			strLog.Format(L"CExamBuilder::SetSeriesInfo()");
			UniTrace(strLog);

			if (pStudy->m_StudyContent.m_strBodyPart == L"")
			{
				CString strBodyPartOnly;
				int nFind = pSeries->m_SeriesContent.m_strSeriesDesc.Find(L' ');
				if (nFind > 0)
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc.Left(nFind);
				else
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc;
			}

			info.SetSeriesInfo(
				pSeries->m_SeriesContent.m_strModality,
				pSeries->m_SeriesContent.m_strSeriesInstanceUID,
				GetString(pSeries->m_SeriesContent.m_nSeriesNo),
				L"",
				strSeriesDate,
				strSeriesTime,
				L"",
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pBox->m_strUserName,
				pStudy->m_StudyContent.m_strBodyPart == L"" ? pSeries->m_SeriesContent.m_strSeriesDesc : pStudy->m_StudyContent.m_strBodyPart,
				pSeries->m_SeriesContent.m_strSeriesDesc);
			//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
			//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

			CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;
			strWidth.Format(L"%d", nWidth);
			strHeight.Format(L"%d", nHeight);
			strWCenter.Format(L"%d", nWCenter);
			strWWidth.Format(L"%d", nWWidth);
			strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
			strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);

			strLog.Format(L"CExamBuilder::SetImageInfo()");
			UniTrace(strLog);

			info.SetImageInfo(
				L"1.2.840.10008.5.1.4.1.1.1.1.1",
				pIO->m_ObjectContent.m_strSOPInstanceUID,
				L"1",
				L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
				L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
				L"0", L"", L"U", strWCenter, strWWidth,
				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
			);

			info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

			strLog.Format(L"CExamBuilder::CreateDcmData()");
			UniTrace(strLog);

			if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
			{
				CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";

				strLog.Format(L"CExamBuilder::WriteDcmDataOriginal() - %s", strFullPathOriginal);
				UniTrace(strLog);

				pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);

				strLog.Format(L"CExamBuilder::SetDemographicInfoCapture()");
				UniTrace(strLog);

				pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
				return pUniImage;
			}
			else
				return NULL;

		}
	}
	catch (...)
	{
		return NULL;
	}

	return NULL;
}
/*
CUniImage* CExamBuilder::GetImageOnMem(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector)
{
CUniImage* pUniImage = NULL;
CUniDataBox* pBox = CUniDataBox::GetInstance();
CLangCode lang;
CString strLog;
try
{
if (pDetector != NULL)
{
strLog.Format(L"CExamBuilder::GetImageOnMem() - Detector : %s", pDetector->m_strAlias);
UniTrace(strLog);

int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;

nWidth = _tstoi(pDetector->m_strCol);
nHeight = _tstoi(pDetector->m_strRow);
nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;

CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series

if (pDetector->m_pBufAcquired == NULL)
{
strLog.Format(L"CExamBuilder::GetImageOnMem() - NO BUFFER ACQUIRED");
UniTrace(strLog);

return NULL;
}
strLog.Format(L"CExamBuilder::GetRawImage() - START");
UniTrace(strLog);

pUniImage = GetRawImage(pDetector->m_pBufAcquired, pIO, nWidth, nHeight, nDepth);

strLog.Format(L"CExamBuilder::GetRawImage() - END");
UniTrace(strLog);

pDetector->m_pBufAcquired = NULL;

// Crop
if (pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
{
if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
{
cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
}
}
//else if(pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
//{
//	int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
//	if (pUniImage->OutlineRaw(nWidth, nHeight, nLineWidth));
//}
strLog.Format(L"CExamBuilder::CreateRawOriginal()");
UniTrace(strLog);

pUniImage->CreateRawOriginal();

strLog.Format(L"CExamBuilder::RunFirstImageProcessing()");
UniTrace(strLog);

pSeries->RunFirstImageProcessing(pUniImage);

strLog.Format(L"CExamBuilder::CreateRawBackup()");
UniTrace(strLog);

pUniImage->CreateRawBackup();

strLog.Format(L"CExamBuilder::RunImageProcessing()");
UniTrace(strLog);

pSeries->RunImageProcessing(pUniImage);

pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.

//nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
//nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);
nWWidth = pUniImage->m_nWWidth;
nWCenter = pUniImage->m_nWLevel;
//pSeries->RunImageProcessing(pUniImage);

pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingX);
pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY);
if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
{
pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f; // Crop 8 or 16pixel.
pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f;
}
pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
pIO->m_pUniImage->m_nOriWidth = nWidth;
pIO->m_pUniImage->m_nOriHeight = nHeight;
pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = pIO->m_ObjectContent.m_nWindowCenter;
pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = pIO->m_ObjectContent.m_nWindowWidth;
pUniImage->SetObjectContent(&pIO->m_ObjectContent);

CImageInfo info;
CString strSpecificCharactor;
strSpecificCharactor = L"ISO_IR 6";
strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
info.SetGeneralInfo(strSpecificCharactor,
pDetector->m_strCompany, L"INVIZ Co., Ltd", L"", pDetector->m_strDetectorManufacturerModelName);

CString strPatientBirthDate;
if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
else if (strPatientBirthDate.GetLength() == 8)
strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

info.SetPatientInfo(
pStudy->m_StudyContent.m_strPatientName,
pStudy->m_StudyContent.m_strPatientID,
strPatientBirthDate,
pStudy->m_StudyContent.m_strPatientSex,
pStudy->m_StudyContent.m_strPatientAge);
CString strStudyDate, strStudyTime;
strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));

strLog.Format(L"CExamBuilder::SetStudyInfo()");
UniTrace(strLog);

info.SetStudyInfo(
pStudy->m_StudyContent.m_strStudyInstanceUID,
strStudyDate,
strStudyTime,
pStudy->m_StudyContent.m_strReferDoctorName,
L"1",
pStudy->m_StudyContent.m_strAccessNo,
pStudy->m_StudyContent.m_strStudyDesc);

CString strSeriesDate, strSeriesTime;
strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));

strLog.Format(L"CExamBuilder::SetSeriesInfo()");
UniTrace(strLog);

if (pStudy->m_StudyContent.m_strBodyPart == L"")
{
CString strBodyPartOnly;
int nFind = pSeries->m_SeriesContent.m_strSeriesDesc.Find(L' ');
if (nFind > 0)
pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc.Left(nFind);
else
pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc;
}

info.SetSeriesInfo(
pSeries->m_SeriesContent.m_strModality,
pSeries->m_SeriesContent.m_strSeriesInstanceUID,
GetString(pSeries->m_SeriesContent.m_nSeriesNo),
L"",
strSeriesDate,
strSeriesTime,
L"",
pSeries->m_SeriesContent.m_strSeriesDesc,
pSeries->m_SeriesContent.m_strSeriesDesc,
pBox->m_strUserName,
pStudy->m_StudyContent.m_strBodyPart == L"" ? pSeries->m_SeriesContent.m_strSeriesDesc : pStudy->m_StudyContent.m_strBodyPart,
pSeries->m_SeriesContent.m_strSeriesDesc);
//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;
strWidth.Format(L"%d", nWidth);
strHeight.Format(L"%d", nHeight);
strWCenter.Format(L"%d", nWCenter);
strWWidth.Format(L"%d", nWWidth);
strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);

strLog.Format(L"CExamBuilder::SetImageInfo()");
UniTrace(strLog);

info.SetImageInfo(
L"1.2.840.10008.5.1.4.1.1.1.1.1",
pIO->m_ObjectContent.m_strSOPInstanceUID,
L"1",
L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
L"0", L"", L"U", strWCenter, strWWidth,
pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
);

info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

strLog.Format(L"CExamBuilder::CreateDcmData()");
UniTrace(strLog);

if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
{
CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";

strLog.Format(L"CExamBuilder::WriteDcmDataOriginal() - %s", strFullPathOriginal);
UniTrace(strLog);

pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);

strLog.Format(L"CExamBuilder::SetDemographicInfoCapture()");
UniTrace(strLog);

pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
return pUniImage;
}
else
return NULL;

}
}
catch (...)
{
return NULL;
}

return NULL;
}
*/
CUniImage* CExamBuilder::ImportSavedImage(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CLangCode lang;
	if (pDetector != NULL)
	{
		int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;
		if (pDetector->m_strFilePath.GetLength() < 1)
		{
			return NULL;
		}
		nWidth = _tstoi(pDetector->m_strCol);
		nHeight = _tstoi(pDetector->m_strRow);
		nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;

		CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series

		pUniImage = GetRawImage(pDetector->m_strFilePath, pIO, nWidth, nHeight, nDepth);

		// Crop
		if (pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
		{
			if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
			{
				cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
			}
		}

		pUniImage->CreateRawOriginal();

		//pSeries->RunFirstImageProcessing(pUniImage);

		pUniImage->CreateRawBackup();

		//pSeries->RunImageProcessing(pUniImage);

		pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.

		nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
		nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);

		pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingX);
		pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY);
		if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
		{
			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.001f; // Crop 8 or 16pixel.
			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.001f;
		}
		pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
		pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
		pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
		pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
		pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
		pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
		pIO->m_pUniImage->m_nOriWidth = nWidth;
		pIO->m_pUniImage->m_nOriHeight = nHeight;
		pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = nWCenter;
		pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = nWWidth;
		pUniImage->SetObjectContent(&pIO->m_ObjectContent);

		CImageInfo info;
		CString strSpecificCharactor;
		strSpecificCharactor = L"ISO_IR 6";
		strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
		info.SetGeneralInfo(strSpecificCharactor,
			pDetector->m_strCompany, L"WINELTECH", L"VisionMaker", pDetector->m_strDetectorManufacturerModelName);
		CString strPatientBirthDate;
		strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;
		if (strPatientBirthDate.GetLength() == 10)
			strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
		else if (strPatientBirthDate.GetLength() == 8)
			strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

		info.SetPatientInfo(
			pStudy->m_StudyContent.m_strPatientName,
			pStudy->m_StudyContent.m_strPatientID,
			strPatientBirthDate,
			pStudy->m_StudyContent.m_strPatientSex,
			pStudy->m_StudyContent.m_strPatientAge);
		CString strStudyDate, strStudyTime;
		strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
		strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));
		info.SetStudyInfo(
			pStudy->m_StudyContent.m_strStudyInstanceUID,
			strStudyDate,
			strStudyTime,
			pStudy->m_StudyContent.m_strReferDoctorName,
			L"1",
			pStudy->m_StudyContent.m_strAccessNo,
			pStudy->m_StudyContent.m_strStudyDesc);

		CString strSeriesDate, strSeriesTime;
		strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
		strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));
		info.SetSeriesInfo(
			pSeries->m_SeriesContent.m_strModality,
			pSeries->m_SeriesContent.m_strSeriesInstanceUID,
			GetString(pSeries->m_SeriesContent.m_nSeriesNo),
			L"",
			strSeriesDate,
			strSeriesTime,
			L"",
			pSeries->m_SeriesContent.m_strSeriesDesc,
			pSeries->m_SeriesContent.m_strSeriesDesc,
			L"",
			pSeries->m_SeriesContent.m_strSeriesDesc,
			pSeries->m_SeriesContent.m_strSeriesDesc);
		//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
		//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

		CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;

		strWidth.Format(L"%d", nWidth);
		strHeight.Format(L"%d", nHeight);
		strWCenter.Format(L"%d", nWCenter);
		strWWidth.Format(L"%d", nWWidth);
		strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
		strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);
		info.SetImageInfo(
			L"1.2.840.10008.5.1.4.1.1.1.1.1",
			pIO->m_ObjectContent.m_strSOPInstanceUID,
			L"1",
			L"", strSeriesDate, strSeriesTime, L"", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
			L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
			L"0", L"", L"", strWCenter, strWWidth,
			pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
			pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
		);

		info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

		if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
		{
			CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";
			pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);
			pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
			return pUniImage;
		}
		else
			return NULL;

	}
	return NULL;
}

CUniImage* CExamBuilder::GetImageOnDisk(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CLangCode lang;
	if (pDetector != NULL)
	{
		int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;
		if (pDetector->m_strFilePath.GetLength() < 1)
		{
			return NULL;
		}
		nWidth = _tstoi(pDetector->m_strCol);
		nHeight = _tstoi(pDetector->m_strRow);
		nDepth = _tstoi(pDetector->m_strBitsAllocated) / 8;
		
		CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series
		
		pUniImage = GetRawImage(pDetector->m_strFilePath, pIO, nWidth, nHeight, nDepth);
		
		// Crop
		if(pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
		{
			if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
			{
				cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
			}
		}
		//else if(pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
		//{
		//	int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
		//	if (pUniImage->OutlineRaw(nWidth, nHeight, nLineWidth));
		//}

		pUniImage->CreateRawOriginal();

		pSeries->RunFirstImageProcessing(pUniImage);

		pUniImage->CreateRawBackup();

		pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.

		/*nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
		nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);*/
		nWWidth = pUniImage->m_nWWidth;
		nWCenter = pUniImage->m_nWLevel;

		//pSeries->RunImageProcessing(pUniImage);
		
		pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingX);
		pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY);
		if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
		{
			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f; // Crop 8 or 16pixel.
			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f;
		}
		pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
		pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
		pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
		pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
		pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
		pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
		pIO->m_pUniImage->m_nOriWidth = nWidth;
		pIO->m_pUniImage->m_nOriHeight = nHeight;
		pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = nWCenter;
		pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = nWWidth;
		pUniImage->SetObjectContent(&pIO->m_ObjectContent);

		CImageInfo info;
		CString strSpecificCharactor;
		strSpecificCharactor = L"ISO_IR 6";
		strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
		info.SetGeneralInfo(strSpecificCharactor,
			pDetector->m_strCompany, L"WINELTECH", L"VisionMaker", pDetector->m_strDetectorManufacturerModelName);
		CString strPatientBirthDate;
		if(pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
			strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
		else if(strPatientBirthDate.GetLength() == 8)
			strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

		info.SetPatientInfo(
			pStudy->m_StudyContent.m_strPatientName, 
			pStudy->m_StudyContent.m_strPatientID, 
			strPatientBirthDate,
			pStudy->m_StudyContent.m_strPatientSex, 
			pStudy->m_StudyContent.m_strPatientAge);
		CString strStudyDate, strStudyTime;
		strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
		strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));
		info.SetStudyInfo(
			pStudy->m_StudyContent.m_strStudyInstanceUID, 
			strStudyDate,
			strStudyTime,
			pStudy->m_StudyContent.m_strReferDoctorName, 
			L"1", 
			pStudy->m_StudyContent.m_strAccessNo, 
			pStudy->m_StudyContent.m_strStudyDesc);

		CString strSeriesDate, strSeriesTime;
		strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
		strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));

		if (pStudy->m_StudyContent.m_strBodyPart == L"")
		{
			CString strBodyPartOnly;
			int nFind = pSeries->m_SeriesContent.m_strSeriesDesc.Find(L' ');
			if (nFind > 0)
				pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc.Left(nFind);
			else
				pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc;
		}

		info.SetSeriesInfo(
			pSeries->m_SeriesContent.m_strModality, 
			pSeries->m_SeriesContent.m_strSeriesInstanceUID,
			GetString(pSeries->m_SeriesContent.m_nSeriesNo), 
			L"",
			strSeriesDate,
			strSeriesTime,
			L"", 
			pSeries->m_SeriesContent.m_strSeriesDesc,
			pSeries->m_SeriesContent.m_strSeriesDesc,
			pBox->m_strUserName, // Operator's name.
			//pSeries->m_SeriesContent.m_strSeriesDesc, // bodyPart
			pStudy->m_StudyContent.m_strBodyPart == L"" ? pSeries->m_SeriesContent.m_strSeriesDesc : pStudy->m_StudyContent.m_strBodyPart,
			pSeries->m_SeriesContent.m_strSeriesDesc);
		//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
		//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

		CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;
		
		strWidth.Format(L"%d", nWidth);
		strHeight.Format(L"%d", nHeight);
		strWCenter.Format(L"%d", nWCenter);
		strWWidth.Format(L"%d", nWWidth);
		strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
		strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);
		info.SetImageInfo(
			L"1.2.840.10008.5.1.4.1.1.1.1.1",
			pIO->m_ObjectContent.m_strSOPInstanceUID,
			L"1",
			L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
			L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
			L"0", L"", L"U", strWCenter, strWWidth,
			pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
			pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
		);

		info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;
		
		//////////////////////////////
		if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
		{
			//if(pUniImage->RecreateDcmData()==TRUE)
			//{
				CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";
				pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);
				pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
				return pUniImage;
		//	}
		//	else
		//		return NULL;
		}
		else
			return NULL;
		
	}
	return NULL;
}


CUniImage* CExamBuilder::GetImageOnDcm(CStudy* pStudy, CSeries* pSeries, CString strFilePath)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CLangCode lang;
	if (strFilePath.GetLength() > 0)
	{
		int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;

		CUniDcmHeader DcmHeader;
		CGeneralDcmInfo GeneralDcmInfo;;
		DcmHeader.GetGeneralHeaderInfo(strFilePath, &GeneralDcmInfo);

		nWidth = GeneralDcmInfo.m_nImageWidth; // _tstoi(pDetector->m_strCol);
		nHeight = GeneralDcmInfo.m_nImageHeight;// _tstoi(pDetector->m_strRow);
		nDepth = GeneralDcmInfo.m_nBitsAllocated / 8;//_tstoi(pDetector->m_strBitsAllocated) / 8;

		CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series

		if (pIO != NULL)
		{
			//CExamLoader ExamLoader;
			//if (ExamLoader.LoadImageObjectMatch(pIO, strFilePath) == TRUE)
			//{
			//	pUniImage = pIO->m_pUniImage;
			//}
			//else
			//	return FALSE;

			pUniImage = GetRawImage(strFilePath, pIO, nWidth, nHeight, nDepth);

			// Crop
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1) // Crop Outline to remove noise.
			{
				if (pUniImage->CropRaw(nWidth, nHeight, pBox->m_pUserProfile->m_ID.m_nCropWidth, pBox->m_pUserProfile->m_ID.m_nCropHeight) == TRUE)
				{
					cv::resize(pUniImage->m_matRaw, pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
				}
			}
			//else if(pBox->m_pUserProfile->m_ID.m_nCrop == 2) // Draw Outline to remove noise at outline.
			//{
			//	int nLineWidth = pBox->m_pUserProfile->m_ID.m_nCropWidth;
			//	if (pUniImage->OutlineRaw(nWidth, nHeight, nLineWidth));
			//}

			pUniImage->CreateRawOriginal();

			pSeries->RunFirstImageProcessing(pUniImage);

			pUniImage->CreateRawBackup();

			//////////////////////////////

			CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
			if (pCapWnd != NULL)
			{
				// Get current window pointer.
				CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
				if (pStudyWnd != NULL)
				{
					pStudyWnd->SetCurImgFit();
				}
			}
			//////////////////////////////

			pSeries->RunImageProcessing(pUniImage);

			pSeries->m_bInitialImageProcessing = FALSE; // To run other of image processing at first when image is loaded.

			nWWidth = pUniImage->m_nMaxValue - pUniImage->m_nMinValue;
			nWCenter = pUniImage->m_nMinValue + (nWWidth / 2);
			
			//pSeries->RunImageProcessing(pUniImage);

			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = GeneralDcmInfo.m_fRealPixelXSpacing;// _tstof(pDetector->m_strPixelSpacingX);
			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = GeneralDcmInfo.m_fRealPixelYSpacing;// _tstof(pDetector->m_strPixelSpacingY);
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
			{
				pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f; // Crop 8 or 16pixel.
				pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f;
			}
			pIO->m_ObjectContent.m_nBitAllocated = GeneralDcmInfo.m_nBitsAllocated;// _tstoi(pDetector->m_strBitsAllocated);
			pIO->m_ObjectContent.m_nBitStored = GeneralDcmInfo.m_nBitsStored;// _tstoi(pDetector->m_strBitsStored);
			pIO->m_ObjectContent.m_nHighBit = GeneralDcmInfo.m_nHighBit;// _tstoi(pDetector->m_strHighBit);
			pIO->m_ObjectContent.m_nSamplePerPixel = GeneralDcmInfo.m_nSamplePerPixel;// _tstoi(pDetector->m_strSamplesPerPixel);
			pIO->m_ObjectContent.m_nWindowCenter = GeneralDcmInfo.m_nWindowCenter;// nWCenter;
			pIO->m_ObjectContent.m_nWindowWidth = GeneralDcmInfo.m_nWindowWidth;// nWWidth;
			pIO->m_pUniImage->m_nOriWidth = GeneralDcmInfo.m_nImageWidth;// nWidth;
			pIO->m_pUniImage->m_nOriHeight = GeneralDcmInfo.m_nImageHeight;// nHeight;
			pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = nWCenter;
			pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = nWWidth;
			pUniImage->SetObjectContent(&pIO->m_ObjectContent);

			CImageInfo info;
			CString strSpecificCharactor;
			strSpecificCharactor = L"ISO_IR 6";
			strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
			info.SetGeneralInfo(strSpecificCharactor,
				GeneralDcmInfo.m_strManufacturer, GeneralDcmInfo.m_strInstitutionName, L"VisionMaker", GeneralDcmInfo.m_strManufacturerModelName);
			CString strPatientBirthDate;
			if (strPatientBirthDate.GetLength() == 10)
				strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
			else if (strPatientBirthDate.GetLength() == 8)
				strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

			info.SetPatientInfo(
				pStudy->m_StudyContent.m_strPatientName,
				pStudy->m_StudyContent.m_strPatientID,
				strPatientBirthDate,
				pStudy->m_StudyContent.m_strPatientSex,
				pStudy->m_StudyContent.m_strPatientAge);
			CString strStudyDate, strStudyTime;
			strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
			strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));
			info.SetStudyInfo(
				pStudy->m_StudyContent.m_strStudyInstanceUID,
				strStudyDate,
				strStudyTime,
				pStudy->m_StudyContent.m_strReferDoctorName,
				L"1",
				pStudy->m_StudyContent.m_strAccessNo,
				pStudy->m_StudyContent.m_strStudyDesc);

			if (pStudy->m_StudyContent.m_strBodyPart == L"")
			{
				CString strBodyPartOnly;
				int nFind = pSeries->m_SeriesContent.m_strSeriesDesc.Find(L' ');
				if (nFind > 0)
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc.Left(nFind);
				else
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc;
			}

			CString strSeriesDate, strSeriesTime;
			strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
			strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));
			info.SetSeriesInfo(
				pSeries->m_SeriesContent.m_strModality,
				pSeries->m_SeriesContent.m_strSeriesInstanceUID,
				GetString(pSeries->m_SeriesContent.m_nSeriesNo),
				L"",
				strSeriesDate,
				strSeriesTime,
				L"",
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pBox->m_strUserName, // operator.
				pStudy->m_StudyContent.m_strBodyPart == L"" ? pSeries->m_SeriesContent.m_strSeriesDesc : pStudy->m_StudyContent.m_strBodyPart,
				pSeries->m_SeriesContent.m_strSeriesDesc);
			//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
			//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

			CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY, strBitAllocated, strBitsStored, strHighBit;

			strWidth.Format(L"%d", nWidth);
			strHeight.Format(L"%d", nHeight);
			strWCenter.Format(L"%d", nWCenter);
			strWWidth.Format(L"%d", nWWidth);
			strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
			strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);
			strBitAllocated.Format(L"%d", pIO->m_ObjectContent.m_nBitAllocated);
			strBitsStored.Format(L"%d", pIO->m_ObjectContent.m_nBitStored);
			strHighBit.Format(L"%d", pIO->m_ObjectContent.m_nHighBit);
			info.SetImageInfo(
				L"1.2.840.10008.5.1.4.1.1.1.1.1",
				pIO->m_ObjectContent.m_strSOPInstanceUID,
				L"1",
				L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
				L"1", L"MONOCHROME2", strHeight, strWidth, strBitAllocated, strBitsStored, strHighBit,
				L"0", L"", L"U", strWCenter, strWWidth,
				strPixelSpacingX + L"\\" + strPixelSpacingY,
				strPixelSpacingX + L"\\" + strPixelSpacingY
			);

			info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

			if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
			{
				//CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";
				//pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth);
				pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
				return pUniImage;
			}
			else
				return NULL;
		}
	}
	return NULL;
}

CUniImage* CExamBuilder::GetRawImage(CString strFilePath, int nSizeX, int nSizeY, int nDepth)
{
	CUniImage* pUniImage = NULL;
	pUniImage = new CUniImage;
	pUniImage->CreateImage();
	pUniImage->AllocRaw(IP_RAW_ORIGINAL, nSizeX, nSizeY, CV_16UC1);
	//pUniImage->AllocRaw(IP_TEMP, nSizeX, nSizeY, CV_16UC1);
	ReadRawImg(strFilePath, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, &pUniImage->m_matRawTemp );

	return pUniImage;
}

CUniImage* CExamBuilder::GetRawImage(CString strFilePath, CImageObject* pIO, int nSizeX, int nSizeY, int nDepth)
{
	CUniImage* pUniImage = NULL;
	pUniImage = pIO->m_pUniImage;
	pUniImage->CreateImage();
	
	pUniImage->AllocRaw(IP_RAW_ORIGINAL, nSizeX, nSizeY, CV_16UC1);
	//pUniImage->AllocRaw(IP_TEMP, nSizeX, nSizeY, CV_16UC1);
	//ReadRawImg(strFilePath, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, &pUniImage->m_matRawTemp);
	CString strExtension = strFilePath.Right(3);
	strExtension = strExtension.MakeUpper();

	if (strExtension == L"DCM")
	{
		ReadDcmImg(strFilePath, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, NULL);
	}
	else if (strExtension == L"RAW")
	{
		ReadRawImg(strFilePath, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, NULL);
	}
	else
		return NULL;

	pUniImage->m_nOriWidth = nSizeX;
	pUniImage->m_nOriHeight = nSizeY;
	//pUniImage->CLAHE(nSizeX, nSizeY, CV_16UC1, 20);
	return pUniImage;
}
// For image from Detector
CUniImage* CExamBuilder::GetRawImage(BYTE* pData, CImageObject* pIO, int nSizeX, int nSizeY, int nDepth)
{
	CUniImage* pUniImage = NULL;
	pUniImage = pIO->m_pUniImage;
	pUniImage->CreateImage();

	pUniImage->AllocRaw(0, nSizeX, nSizeY, CV_16UC1);
	//pUniImage->AllocRaw(IP_TEMP, nSizeX, nSizeY, CV_16UC1);

	//ReadRawImg(pData, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, &pUniImage->m_matRawTemp);
	ReadRawImg(pData, nSizeX, nSizeY, nDepth, &pUniImage->m_matRaw, NULL);

	pUniImage->m_nOriWidth = nSizeX;
	pUniImage->m_nOriHeight = nSizeY;
	return pUniImage;
}

BOOL CExamBuilder::ReadRawImg(CString strInFileName, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage)
{
	FILE *fp, *fpBase;
	int i, j, k, d;
	Mat matBase, matCal, dft_imageBase, inversedftBase;
	__int64 nTotal = 0, nAve = 0;

	if (_wfopen_s(&fp, strInFileName.GetBuffer(0), L"rb") == 0)
	{
		unsigned char *temp;
		DWORD tkStart = 0, tkEnd = 0, tkElapse = 0;
		tkStart = GetTickCount();
		/*temp = (unsigned char *)calloc(sizeof(unsigned char), nSizeX*nSizeY*nDepth);

		int nReadSize = fread(temp, sizeof(unsigned char), nSizeX* nSizeY* nDepth, fp);*/
		int nReadSize = fread(outImage->data, sizeof(unsigned char), nSizeX* nSizeY* nDepth, fp);

		//	tkEnd = GetTickCount();
		//	tkElapse = tkEnd - tkStart;
	
		CString str;
		str.Format(L"Image Loading time : %d \n", tkElapse);
		OutputDebugString(str);
		//free(temp);
	}
	fclose(fp);
	matBase.release();
	return TRUE;
}
BOOL CExamBuilder::ReadDcmImg(CString strInFileName, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage)
{
	CStringA strFullPathA;
	strFullPathA = strInFileName;

	//DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//if (pDcmImage->getStatus() != EIS_Normal)
	//{
	//	return FALSE;
	//}
	//int nByteLong = pDcmImage->getOutputDataSize();
	//BYTE* pData = (BYTE*)pDcmImage->getOutputData();

	DcmFileFormat fileformat;
	fileformat.loadFile(strFullPathA.GetBuffer(0));
	DcmDataset* pDSet = fileformat.getDataset();
	const void* pData;
	const Uint8* pData8 = NULL;
	unsigned long nStoredItemNum = 0;
	pDSet->findAndGetUint8Array(DCM_PixelData, pData8, &nStoredItemNum);
	//OFreinterpret_cast(Uint8*, pData)
	int nByteLong = nSizeX*nSizeY*nDepth;
	//int nByteLong = pDcmImage->getInterData()->getCount();
	//BYTE* pData = (BYTE*)pDcmImage->getInterData()->getData();
	if (nByteLong == nStoredItemNum)
	{
		memcpy(outImage->data, pData8, nByteLong);
		return TRUE;
	}
	else
		return FALSE;
	
}

BOOL CExamBuilder::ReadRawImg(BYTE* pData, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage)
{

	unsigned char *temp;
	DWORD tkStart = 0, tkEnd = 0, tkElapse = 0;
	tkStart = GetTickCount();

	memcpy(outImage->data, pData, nSizeX*nSizeY*nDepth);
	//int nMin = 10, nMax = 16384, nMinOver = 0, nMaxOver = 0, nHighBitOver = 0;
	//for (int i = 0; i < nSizeX* nSizeY; i += 1)
	//{
	//	unsigned short pBlock = NULL;
	//	memcpy(&pBlock, &pData[i * 2], 2);
	//	if (pBlock < 10)
	//	{
	//		nMin = pBlock;
	//		//nMinOver++;
	//	}
	//	if (pBlock > nMax)
	//	{
	//		nMax = pBlock;
	//		//nMaxOver++;
	//	}
	//	memcpy(&tempImage->data[i * 2], &pBlock, 2);
	//}
	//
	////bitwise_not(*tempImage, *outImage);
	//*outImage = tempImage->clone();
	//tkEnd = GetTickCount();
	//tkElapse = tkEnd - tkStart;

	//CString str;
	//str.Format(L"Image Loading time : %d \n", tkElapse);
	//OutputDebugString(str);

	//tempImage->release();
	delete[] pData;
	pData = NULL;

	return TRUE;
}
// Accession NO, Study Desc, Series Countj, BodyPart, Each Series need to be set IN CStudy pStudyData.
CStudy* CExamBuilder::BuildStudy(CPatient*  pPatient, CStudy* pStudyData)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStudy* pStudy = new CStudy;
	CString strAcn;

	//m_edACN.GetWindowTextW(strAcn);

	pStudy->Initialize();

	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();
	//strDate.Fromat(Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	pStudy->m_StudyContent.m_nStudyKey = 100000000 + (pBox->m_nIndexStudyKey++);
	pStudy->m_StudyContent.m_strPatientID = pPatient->m_strPatientID;
	pStudy->m_StudyContent.m_strPatientName = pPatient->m_strPatientName;
	pStudy->m_StudyContent.m_strPatientSex = pPatient->m_strSex;
	pStudy->m_StudyContent.m_strPatientBirthDate = pPatient->m_strBirthdate;
	pStudy->m_StudyContent.m_strPatientAge = pPatient->m_strAge;
	pStudy->m_StudyContent.m_strModality = pBox->m_strModality;
	pStudy->m_StudyContent.m_strBodyPart = pStudyData->m_StudyContent.m_strBodyPart;
	pStudy->m_StudyContent.m_strStudyInstanceUID = pBox->GenStudyInstanceUID();
	pStudy->m_StudyContent.m_strAccessNo = pStudyData->m_StudyContent.m_strAccessNo;
	pStudy->m_StudyContent.m_strStudyDesc = pStudyData->m_StudyContent.m_strStudyDesc; // proc code
	pStudy->m_StudyContent.m_strStudyDttm = strDateTime;
	int nSeriesNum = pStudyData->m_StudyContent.m_nSeriesCount;
	pStudy->m_StudyContent.m_nImageCount = nSeriesNum;
	pStudy->m_StudyContent.m_nSeriesCount = nSeriesNum;
	pStudy->m_StudyContent.m_nStudyLevel = STS_MWL;

	if (nSeriesNum == 0 || pPatient->m_strPatientID.IsEmpty() || strAcn.IsEmpty() || pPatient->m_strPatientName.IsEmpty()
		|| pPatient->m_strSex.IsEmpty() || pPatient->m_strAge.IsEmpty())
	{
		AfxMessageBox(L"필요 정보가 누락되었습니다.");
		delete pStudy;
		return NULL;
	}

	return pStudy;
}

CStudy*	CExamBuilder::CreateDummyStudy(CString strFilename)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStudy* pStudy = new CStudy;
	CString strAcn;

	//m_edACN.GetWindowTextW(strAcn);

	pStudy->Initialize();

	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();
	//strDate.Fromat(Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	pStudy->m_StudyContent.m_nStudyKey = 500000000 + (pBox->m_nIndexStudyKey++);
	pStudy->m_StudyContent.m_strPatientID = L"SAVED_IMAGE";
	pStudy->m_StudyContent.m_strPatientName = strFilename.Right(strFilename.GetLength() - strFilename.ReverseFind(L'\\')-1);
	pStudy->m_StudyContent.m_strPatientSex = L"O";
	pStudy->m_StudyContent.m_strPatientBirthDate = L"19800124";
	pStudy->m_StudyContent.m_strPatientAge = L"40Y";
	pStudy->m_StudyContent.m_strModality = L"DR";
	pStudy->m_StudyContent.m_strBodyPart = L"BODYPART";
	pStudy->m_StudyContent.m_strStudyInstanceUID = pBox->GenStudyInstanceUID();
	pStudy->m_StudyContent.m_strAccessNo.Format(L"%lld", pStudy->m_StudyContent.m_nStudyKey);
	pStudy->m_StudyContent.m_strStudyDesc = L"SAVED"; // proc code
	pStudy->m_StudyContent.m_strStudyDttm = strDateTime;
	int nSeriesNum = 1;
	pStudy->m_StudyContent.m_nImageCount = nSeriesNum;
	pStudy->m_StudyContent.m_nSeriesCount = nSeriesNum;
	pStudy->m_StudyContent.m_nStudyLevel = STS_EXAM;

	//if (nSeriesNum == 0 || pPatient->m_strPatientID.IsEmpty() || strAcn.IsEmpty() || pPatient->m_strPatientName.IsEmpty()
	//	|| pPatient->m_strSex.IsEmpty() || pPatient->m_strAge.IsEmpty())
	//{
	//	AfxMessageBox(L"필요 정보가 누락되었습니다.");
	//	delete pStudy;
	//	return NULL;
	//}

	return pStudy;
}

CSeries* CExamBuilder::BuildSeries(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSeries* pSeries = NULL, *pSeriesData = NULL;
	CString strUID;
	int nCount = pStudy->GetSeriesNum();
	for (int i = 0; i < nCount; i++)
	{
		pSeries = new CSeries;
		pSeries->Initialize();

		pSeriesData = pStudy->GetSeries(i);

		pSeries->m_SeriesContent.m_nSeriesKey = 200000000 + (pBox->m_nIndexSeriesKey++);
		pSeries->m_SeriesContent.m_nSeriesNo = 100 * (i+1);
		pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
		pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
		strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), i + 1);
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
		pSeries->m_SeriesContent.m_nImageCount = 1;
		pSeries->m_SeriesContent.m_strSeriesDesc = pSeriesData->m_SeriesContent.m_strSeriesDesc;
		pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
		pSeries->m_pProc = pBox->GetProcM()->GetProc(pSeries->m_SeriesContent.m_strSeriesDesc);
		//pSeries->m_pProc->m_strProcName = pSeries->m_SeriesContent.m_strSeriesDesc;
		pSeries->SetImageProcessingParameters();
		if (i == 0)
		{
			pSeries->m_bCurImageReceive = TRUE;
		}
		CImageObject* pIO = BuildImageObject(pSeries, i);
		BuildImageAttribute(pIO, i);
		pStudy->AddSeries(pSeries);
	}
	return pSeries;
}

CSeries* CExamBuilder::BuildDummySeries(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSeries* pSeries = NULL, *pSeriesData = NULL;
	CString strUID;
	int nCount = pStudy->m_StudyContent.m_nSeriesCount;
	for (int i = 0; i < nCount; i++)
	{
		pSeries = new CSeries;
		pSeries->Initialize();

		pSeriesData = pStudy->GetSeries(i);

		pSeries->m_SeriesContent.m_nSeriesKey = 200000000 + (pBox->m_nIndexSeriesKey++);
		pSeries->m_SeriesContent.m_nSeriesNo = 100 + i;
		pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
		pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
		strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), i + 1);
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
		pSeries->m_SeriesContent.m_nImageCount = 1;
		pSeries->m_SeriesContent.m_strSeriesDesc = L"SAVED";
		pSeries->m_SeriesContent.m_strModality = L"DR";
		*(pSeries->m_pProc) = *(pBox->GetProcM()->GetProc(pSeries->m_SeriesContent.m_strSeriesDesc));
		pSeries->SetImageProcessingParameters();
		//pSeries->m_pProc->m_strProcName = pSeries->m_SeriesContent.m_strSeriesDesc;
		//pSeries->SetImageProcessingParameters();
		if (i == 0)
		{
			pSeries->m_bCurImageReceive = FALSE;
		}
		CImageObject* pIO = BuildImageObject(pSeries, i);
		BuildImageAttribute(pIO, i);
		pStudy->AddSeries(pSeries);
	}
	return pSeries;
}

CImageObject*		CExamBuilder::BuildImageObject(CSeries* pSeries, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = NULL;
	pImageObject = new CImageObject;

	pImageObject->m_ObjectContent.m_nObjectKey = 300000000 + (pBox->m_nIndexObjectKey++);
	pImageObject->m_ObjectContent.m_nStudyKey = pSeries->m_SeriesContent.m_nStudyKey;
	pImageObject->m_ObjectContent.m_nSeriesKey = pSeries->m_SeriesContent.m_nSeriesKey;
	pImageObject->m_ObjectContent.m_nImageKey = 400000000 + (pBox->m_nIndexImageKey++);;
	pImageObject->m_ObjectContent.m_strSOPInstanceUID = pBox->GenSOPInstanceUID(pSeries->m_SeriesContent.m_strSeriesInstanceUID, nIndex);
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_strFilename = L"";
	pImageObject->m_ObjectContent.m_strObjectPath = L"";
	pImageObject->m_ObjectContent.m_strVolumeCode = L"";
	pImageObject->m_ObjectContent.m_nVolCode = 0;
	pImageObject->m_ObjectContent.m_strModality = pSeries->m_SeriesContent.m_strModality;
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_nImageNo = 1;

	pSeries->AddImageObject(pImageObject);

	return pImageObject;
}

CImageObject*		CExamBuilder::BuildImageAttribute(CImageObject* pIO, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = pIO;

	//pImageObject->m_ObjectContent.m_nImageKey = pImageObject->m_ObjectContent.m_nImageKey;
	pImageObject->m_ObjectContent.m_nImageNo = nIndex;
	pImageObject->m_ObjectContent.m_strImageDttm = L"";
	pImageObject->m_ObjectContent.m_strPhotometricInterpret = pBox->m_ImageSpec.m_strPhotometricInterpret;
	pImageObject->m_ObjectContent.m_nWindowCenter = pBox->m_ImageSpec.m_nWindowCenter;
	pImageObject->m_ObjectContent.m_nWindowWidth = pBox->m_ImageSpec.m_nWindowWidth;
	pImageObject->m_ObjectContent.m_fPixelSpacingX = pBox->m_ImageSpec.m_fPixelSpacingX;
	pImageObject->m_ObjectContent.m_fPixelSpacingY = pBox->m_ImageSpec.m_fPixelSpacingY;
	pImageObject->m_ObjectContent.m_nBitAllocated = pBox->m_ImageSpec.m_nBitAllocated;
	pImageObject->m_ObjectContent.m_nBitStored = pBox->m_ImageSpec.m_nBitStored;
	pImageObject->m_ObjectContent.m_nHighBit = pBox->m_ImageSpec.m_nHighBit;
	pImageObject->m_ObjectContent.m_nSamplePerPixel = pBox->m_ImageSpec.m_nSamplePerPixel;
	pImageObject->m_ObjectContent.m_nNoFrame = 1;
	pImageObject->m_ObjectContent.m_strImagePosition = L"";
	pImageObject->m_ObjectContent.m_strImageOrientation = L"";
pImageObject->m_ObjectContent.m_fSliceThickness = 0.0;
pImageObject->m_ObjectContent.m_strAnnotation = L"";
pImageObject->m_ObjectContent.m_nKeyMark = 0;
pImageObject->m_ObjectContent.m_nUserControl = 0;

return pImageObject;
}

BOOL CExamBuilder::ApplyImageProcessing(CSeries* pSeries)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pIO = pSeries->GetImageObject(0); // only 1 image for 1 series

	pSeries->RunImageProcessing(pIO->m_pUniImage);

	pIO->m_ObjectContent.m_nWindowCenter = 30000;
	pIO->m_ObjectContent.m_nWindowWidth = 25000;
	pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = 30000;
	pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = 25000;

	if (pIO->m_pUniImage->RecreateDcmData(
		pIO->m_pUniImage->m_nOriWidth,
		pIO->m_pUniImage->m_nOriHeight,
		pIO->m_pUniImage->m_nBytePerPixel,
		pIO->m_ObjectContent.m_nWindowWidth,
		pIO->m_ObjectContent.m_nWindowCenter) == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}

BOOL CExamBuilder::SaveStudy(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pStudy != NULL)
	{
		int nSeries = pStudy->GetSeriesNum();

		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
		}


		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			if (pSeries != NULL && pSeries->m_bDeleted == FALSE)
			{
				CImageObject* pIO = pSeries->GetImageObject(0); // 1 Series has 1 Image.
				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->ApplyImageManipulation() == TRUE)
						{
							pIO->m_pUniImage->RefreshDataset();
						}
						if (pIO->m_pUniImage->m_pDSet != NULL)
						{
							CString strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
							CStringA strFullPathA;
							const char * filename;

							strFullPathA = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
							filename = strFullPathA;

							// Below argument of 'FALSE' means that fileformat will not copy the data but only use.(pointer)
							//DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, FALSE);
							DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, TRUE);
							OFCondition cond;
							cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

							if (cond.bad())
							{
								UniTrace(L"Save File Fail : %s \n", strFullPath);
							}

							// Do not use clear because only use pointer not copy of memory
							fileformat.clear();
						}
					}
				}
			}
		}
	}
	return TRUE;
}

BOOL CExamBuilder::BuildStitchingObject(vector<CStitchingObject*> &pvStObjects, CStitchingObject* pStObTarget)
{
	int nTotal = pvStObjects.size(), nWidth=0, nHeight=0;

	for (int i = 0; i < nTotal; i++)
	{
		CImageObject* pIO = pvStObjects[i]->m_pIO;
		if (pIO)
		{
			if (pIO->m_pUniImage)
			{
				if (nWidth < pIO->m_pUniImage->m_nOriWidth)
					nWidth = pIO->m_pUniImage->m_nOriWidth;
				if (nHeight < pIO->m_pUniImage->m_nOriHeight)
					nHeight = pIO->m_pUniImage->m_nOriHeight;
			}
		}
	}

	nWidth = (nWidth + nWidth * 3/5);
	nHeight = nHeight * nTotal;
	
	// Create Big Mat for Target
	pStObTarget->m_pIO->m_pUniImage->CreateImage();
	pStObTarget->m_pIO->m_pUniImage->AllocRaw(0, nWidth, nHeight, CV_16UC1);
	pStObTarget->m_pIO->m_pUniImage->m_nOriWidth = nWidth;
	pStObTarget->m_pIO->m_pUniImage->m_nOriHeight = nHeight;
	//pStObTarget->m_pIO->m_pUniImage->m_matRaw.zeros(Size(nWidth, nHeight), CV_16UC1);
	pStObTarget->m_pIO->m_pUniImage->m_matRaw *= 0;
	for (int i = 0; i < nTotal; i++)
	{
		CImageObject* pIO = pvStObjects[i]->m_pIO;
		if (pIO)
		{
			if (pIO->m_pUniImage)
			{
				if (pIO->m_pUniImage->m_pImageDes == NULL)
				{
					pIO->m_pUniImage->CreateImage();
				}
				// Use mat.
				if (pIO->m_pUniImage->m_matRaw.rows > 0 && pIO->m_pUniImage->m_matRaw.cols > 0)
				{
					pIO->m_pUniImage;
				}
				else
				{
					// Load DICOM
					ExtractRawFromDcm(pIO);
				}
			}
		}
	}
	
	//// Crop



	CalStitchingPosition(pStObTarget, pvStObjects, nTotal);

	return TRUE;
}

BOOL CExamBuilder::CalStitchingPosition(CStitchingObject* pStObTarget, vector<CStitchingObject*> &pvStObjects, int nTotal)
{
	double dDestWidth = 0, dDestHeight = 0, dTargetWidth = 0, dTargetHeight = 0, dRealTotalHeight = 0;
	double dZoomRate = 0.0, dZoomWidth = 0.0, dZoomHeight = 0.0, dZoomRateX = 0.0, dZoomRateY = 0.0;

	int nSize = pvStObjects.size();

	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStObDest = pvStObjects[i];
		// Background(Dest)
		dDestWidth = pStObDest->m_pIO->m_pUniImage->m_nOriWidth;
		dDestHeight = pStObDest->m_pIO->m_pUniImage->m_nOriHeight;
		// Src
		dTargetWidth = pStObTarget->m_pIO->m_pUniImage->m_nOriWidth;
		dTargetHeight = pStObTarget->m_pIO->m_pUniImage->m_nOriHeight;

		int nLeft = 0;
		nLeft = (dTargetWidth - dDestWidth) / 2;

		pStObDest->m_rtDisplay = CRect(0, 0, 0, 0);
		for (int j = 0; j < i; j++)
		{
			pStObDest->m_rtTarget.top += pvStObjects[j]->m_pIO->m_pUniImage->m_nOriHeight;
		}
		pStObDest->m_rtTarget.left = nLeft;
		pStObDest->m_rtTarget.right = nLeft + dDestWidth;
		pStObDest->m_rtTarget.bottom = pStObDest->m_rtTarget.top + dDestHeight;
	}
	return TRUE;
}

BOOL CExamBuilder::UpdateStitchingObject(CStitchingObject* pStObTarget, vector<CStitchingObject*> &pvStObjects, int nTotal)
{
	Mat matDest, matEmpty, matTemp, matTemp2, matTemp3;
	int nSize = pvStObjects.size();
	pStObTarget->m_pIO->m_pUniImage->m_matRaw *= 0;

	pStObTarget->CreateMatColorFromRaw();

	for (int i = 0; i < nSize; i++)
	{
		for (int j = 0; j < nSize; j++)
		{
			CStitchingObject* pStOb = NULL;
			CStitchingObject* pStObDest = pvStObjects[j];
			if (pStObDest != NULL)
			{
				if (pStObDest->m_nIndex == i)
				{
					cv::Rect rtDisplay(pStObDest->m_rtTarget.left, pStObDest->m_rtTarget.top, pStObDest->m_rtTarget.Width(), pStObDest->m_rtTarget.Height());

					rtDisplay.x = rtDisplay.x + pStObDest->m_ptMove.x;
					rtDisplay.y = rtDisplay.y + pStObDest->m_ptMove.y;

					//pStObDest->m_pIO->m_pUniImage->ChangeRawAs8Bit();

					pStObDest->m_matColor = pStObDest->m_pIO->m_pUniImage->GetMatFromBitmap();

					//pStObDest->m_pIO->m_pUniImage->SetAutoWindowWidthLevel();

					//pStObDest->m_pIO->m_pUniImage->m_matRaw.copyTo(pStObTarget->m_pIO->m_pUniImage->m_matRaw(rtDisplay));

					pStObDest->m_matColor.copyTo(pStObTarget->m_matColor(rtDisplay));
				}
			}
		}
	}


	///////////////////////////////////////////////////////////////////////////////////////////////////////
	//// Auto Crop
	//CPoint ptLeftTop;
	//int nHeightTotal = 0, nWidthTotal = 0, nFirstMove = 0;
	//for (int i = 0; i < nSize; i++)
	//{
	//	CStitchingObject* pStObDest = pvStObjects[i];
	//	if(i==0)
	//	{
	//		ptLeftTop.x = pStObDest->m_rtTarget.left+ pStObDest->m_ptMove.x;
	//		ptLeftTop.y = pStObDest->m_rtTarget.top + pStObDest->m_ptMove.y;
	//		nWidthTotal = pStObDest->m_pIO->m_pUniImage->m_nOriWidth;
	//		nFirstMove = pStObDest->m_ptMove.y;
	//	}
	//	if (i == nSize - 1)
	//	{
	//		nHeightTotal = pStObDest->m_rtTarget.bottom + pStObDest->m_ptMove.y - nFirstMove;
	//	}
	//}

	//Rect rect(ptLeftTop.x, ptLeftTop.y, nWidthTotal, nHeightTotal); // left, top, width, height

	//Mat subImage = pStObTarget->m_pIO->m_pUniImage->m_matRaw(rect);

	//subImage.copyTo(pStObTarget->m_pIO->m_pUniImage->m_matRaw);
	//
	//pStObTarget->m_pIO->m_pUniImage->m_nOriWidth = nWidthTotal;
	//pStObTarget->m_pIO->m_pUniImage->m_nOriHeight = nHeightTotal;
	///////
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//Mat mag_image, display;

	//mag_image = pStObTarget->m_pIO->m_pUniImage->m_matRaw.clone();

	//normalize(mag_image, mag_image, 0, 255, NORM_MINMAX, CV_8UC1);

	//resize(mag_image, display, Size(mag_image.cols / 6, mag_image.rows / 6), 0, 0, INTER_AREA);

	//imshow("Stitching", display);
	//waitKey(0);
	//mag_image.release();
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	return TRUE;
}

CUniImage* CExamBuilder::CreateStitcihngDcm(CStudy* pStudy, CSeries* pSeries, CStitchingObject* pStObTarget)
{
	CUniImage* pUniImage = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CLangCode lang;
	CString strLog;
	try
	{
		//if (pDetector != NULL)
		{
			//strLog.Format(L"CExamBuilder::GetImageOnMem() - Detector : %s", pDetector->m_strAlias);
			//UniTrace(strLog);
			CDetector* pDetector = pBox->GetCurrentDetector();
			int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0;

			nWidth = pStObTarget->m_pIO->m_pUniImage->m_nOriWidth;
			nHeight = pStObTarget->m_pIO->m_pUniImage->m_nOriHeight;
			nDepth = 2;
			pUniImage = pStObTarget->m_pIO->m_pUniImage;
			CImageObject* pIO = pStObTarget->m_pIO; // only 1 image for 1 series
			

			strLog.Format(L"CExamBuilder::CreateStitcihngDcm() - START");
			UniTrace(strLog);

			pUniImage->CreateRawOriginal();

			pUniImage->SetAutoWindowWidthLevel();

			nWWidth = pUniImage->m_nWWidth;
			nWCenter = pUniImage->m_nWLevel;
			//pSeries->RunImageProcessing(pUniImage);

			pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX = _tstof(pDetector->m_strPixelSpacingY) * 2.0;
			pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY = _tstof(pDetector->m_strPixelSpacingY) * 2.0;
			if (pBox->m_pUserProfile->m_ID.m_nCrop == 1)
			{
				pIO->m_ObjectContent.m_fPixelSpacingX = pUniImage->m_fPixelSpacingX += 0.003f * 2.0; // Crop 8 or 16pixel.
				pIO->m_ObjectContent.m_fPixelSpacingY = pUniImage->m_fPixelSpacingY += 0.003f * 2.0;
			}
			// Becasue of decrease of size.
			//pIO->m_ObjectContent.m_fPixelSpacingX = pIO->m_ObjectContent.m_fPixelSpacingX;
			//pIO->m_ObjectContent.m_fPixelSpacingY = pIO->m_ObjectContent.m_fPixelSpacingY;

			pIO->m_ObjectContent.m_nBitAllocated = _tstoi(pDetector->m_strBitsAllocated);
			pIO->m_ObjectContent.m_nBitStored = _tstoi(pDetector->m_strBitsStored);
			pIO->m_ObjectContent.m_nHighBit = _tstoi(pDetector->m_strHighBit);
			pIO->m_ObjectContent.m_nSamplePerPixel = _tstoi(pDetector->m_strSamplesPerPixel);
			pIO->m_ObjectContent.m_nWindowCenter = nWCenter;
			pIO->m_ObjectContent.m_nWindowWidth = nWWidth;
			pIO->m_pUniImage->m_nOriWidth = nWidth;
			pIO->m_pUniImage->m_nOriHeight = nHeight;
			pIO->m_pUniImage->m_nWLevel = pIO->m_pUniImage->m_nWLevelOriginal = pIO->m_ObjectContent.m_nWindowCenter;
			pIO->m_pUniImage->m_nWWidth = pIO->m_pUniImage->m_nWWidthOriginal = pIO->m_ObjectContent.m_nWindowWidth;
			pUniImage->SetObjectContent(&pIO->m_ObjectContent);

			CImageInfo info;
			CString strSpecificCharactor;
			strSpecificCharactor = L"ISO_IR 6";
			strSpecificCharactor = lang.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
			info.SetGeneralInfo(strSpecificCharactor,
				pDetector->m_strCompany, L"INVIZ Co., Ltd", L"VisionMaker", pDetector->m_strDetectorManufacturerModelName);

			CString strPatientBirthDate;
			if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
				strPatientBirthDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(8, 2));
			else if (strPatientBirthDate.GetLength() == 8)
				strPatientBirthDate = pStudy->m_StudyContent.m_strPatientBirthDate;

			info.SetPatientInfo(
				pStudy->m_StudyContent.m_strPatientName,
				pStudy->m_StudyContent.m_strPatientID,
				strPatientBirthDate,
				pStudy->m_StudyContent.m_strPatientSex,
				pStudy->m_StudyContent.m_strPatientAge);
			CString strStudyDate, strStudyTime;
			strStudyDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Left(4), pStudy->m_StudyContent.m_strStudyDttm.Mid(5, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(8, 2));
			strStudyTime.Format(L"%s%s%s", pStudy->m_StudyContent.m_strStudyDttm.Mid(11, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(14, 2), pStudy->m_StudyContent.m_strStudyDttm.Mid(17, 2));

			strLog.Format(L"CExamBuilder::SetStudyInfo()");
			UniTrace(strLog);

			info.SetStudyInfo(
				pStudy->m_StudyContent.m_strStudyInstanceUID,
				strStudyDate,
				strStudyTime,
				pStudy->m_StudyContent.m_strReferDoctorName,
				L"1",
				pStudy->m_StudyContent.m_strAccessNo,
				pStudy->m_StudyContent.m_strStudyDesc);

			CString strSeriesDate, strSeriesTime;
			strSeriesDate.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Left(4), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(5, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(8, 2));
			strSeriesTime.Format(L"%s%s%s", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(17, 2));

			strLog.Format(L"CExamBuilder::SetSeriesInfo()");
			UniTrace(strLog);

			if (pStudy->m_StudyContent.m_strBodyPart == L"")
			{
				CString strBodyPartOnly;
				int nFind = pSeries->m_SeriesContent.m_strSeriesDesc.Find(L' ');
				if (nFind > 0)
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc.Left(nFind);
				else
					pStudy->m_StudyContent.m_strBodyPart = pSeries->m_SeriesContent.m_strSeriesDesc;
			}

			info.SetSeriesInfo(
				pSeries->m_SeriesContent.m_strModality,
				pSeries->m_SeriesContent.m_strSeriesInstanceUID,
				GetString(pSeries->m_SeriesContent.m_nSeriesNo),
				L"",
				strSeriesDate,
				strSeriesTime,
				L"",
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pSeries->m_SeriesContent.m_strSeriesDesc,
				pBox->m_strUserName,
				pStudy->m_StudyContent.m_strBodyPart == L"" ? pSeries->m_SeriesContent.m_strSeriesDesc : pStudy->m_StudyContent.m_strBodyPart,
				pSeries->m_SeriesContent.m_strSeriesDesc);
			//info.SetImageInfo(L"1.2.840.10001", L"1.2.840.10008.123.1.1", L"1", L"", L"20190102", L"140101", L"", L"", L"20190102", L"140101", L"", L"", L"00",
			//	L"1", L"MONOCHROME2", L"3016", L"1776", L"16", L"15", L"14", L"0", L"", L"", L"2048", L"4096", L"0.20\\0.20", L"0.20\\0.20"

			CString strWidth, strHeight, strWCenter, strWWidth, strPixelSpacingX, strPixelSpacingY;
			strWidth.Format(L"%d", nWidth);
			strHeight.Format(L"%d", nHeight);
			strWCenter.Format(L"%d", nWCenter);
			strWWidth.Format(L"%d", nWWidth);
			strPixelSpacingX.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingX);
			strPixelSpacingY.Format(L"%f", pIO->m_ObjectContent.m_fPixelSpacingY);

			strLog.Format(L"CExamBuilder::SetImageInfo()");
			UniTrace(strLog);

			info.SetImageInfo(
				L"1.2.840.10008.5.1.4.1.1.1.1.1",
				pIO->m_ObjectContent.m_strSOPInstanceUID,
				L"1",
				L"", strSeriesDate, strSeriesTime, L"ORIGINAL\\PRIMARY", L"", strSeriesDate, strSeriesTime, L"", L"", L"00",
				L"1", L"MONOCHROME2", strHeight, strWidth, pDetector->m_strBitsAllocated, pDetector->m_strBitsStored, pDetector->m_strHighBit,
				L"0", L"", L"U", strWCenter, strWWidth,
				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY,
				pDetector->m_strPixelSpacingX + L"\\" + pDetector->m_strPixelSpacingY
			);

			info.m_strInfoArray[InstitutionName] = pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

			strLog.Format(L"CExamBuilder::CreateDcmData()");
			UniTrace(strLog);

			if (pUniImage->CreateDcmData(&info, nWidth, nHeight, nDepth) == TRUE)
			{
				CString strFullPathOriginal = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L"_O.dcm";

				strLog.Format(L"CExamBuilder::WriteDcmDataOriginal() - %s", strFullPathOriginal);
				UniTrace(strLog);

				if (pUniImage->WriteDcmDataOriginal(strFullPathOriginal, &info, nWidth, nHeight, nDepth) == FALSE)
				{
					return FALSE;
				}

				strLog.Format(L"CExamBuilder::SetDemographicInfoCapture()");
				UniTrace(strLog);

				pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
				return pUniImage;
			}
			else
				return NULL;

		}
	}
	catch (...)
	{
		return NULL;
	}

	return NULL;
}
BOOL CExamBuilder::ExtractRawFromDcm(CImageObject* pIO)
{
	CUniImage* pUniImage = pIO->m_pUniImage;
	pUniImage->AllocRaw(IP_RAW_ORIGINAL, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, CV_16UC1);

	int nDepth = 2;
	if (pUniImage->m_pDSet != NULL)
	{
		const void* pData;
		const Uint8* pData8 = NULL;
		unsigned long nStoredItemNum = 0;
		if (pUniImage->m_pDSet != NULL)
		{
			pUniImage->m_pDSet->findAndGetUint8Array(DCM_PixelData, pData8, &nStoredItemNum);

			int nByteLong = pUniImage->m_nOriWidth * pUniImage->m_nOriHeight * nDepth;

			if (nByteLong == nStoredItemNum)
			{
				memcpy(pUniImage->m_matRaw.data, pData8, nByteLong);
				return TRUE;
			}
			else
				return FALSE;
		}
		else
			return FALSE;
	}
}