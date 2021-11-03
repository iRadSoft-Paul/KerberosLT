#include "stdafx.h"
#include "IEnhanceFilter.h"
#include "UniDataBox.h"
#include "UserProfile.h"

extern CRITICAL_SECTION g_CritSetFilter;
extern CString g_strIPMapFolder;
extern int g_nBuildFilterRefCount;
UINT WINAPI InitialBuildFilter(void* pArgument);

CIEnhanceFilter::CIEnhanceFilter()
{
	m_bFilterCreated = FALSE;
	m_bFilterCreating = FALSE;
	m_nLifeInitial = 100;
	m_nDiff = 10;
	m_nLife = m_nLifeInitial;	
}


CIEnhanceFilter::~CIEnhanceFilter()
{
	//if (m_matEnFilter.empty() == FALSE)
	//{
	//	m_matEnFilter.release();
	//}
}
CIEnhanceFilter::CIEnhanceFilter(CEnhanceDataSet* pParent)
{
	m_bFilterCreated = FALSE;
	m_bFilterCreating = FALSE;
	m_pParent = pParent;
	m_nLifeInitial = 100;
	m_nDiff = 10;
	m_nLife = m_nLifeInitial;
}

void CIEnhanceFilter::Initialize()
{


}

void CIEnhanceFilter::Clean()
{
	if(m_matEnFilter.empty()==FALSE)
		m_matEnFilter.release();
	m_bFilterCreating = FALSE;
}
BOOL CIEnhanceFilter::CleanRegistered()
{
	m_bFilterCreating = FALSE;
	if (g_nBuildFilterRefCount < 1)
	{
		if (m_matEnFilter.empty() == FALSE)
		{
			m_matEnFilter.release();
			return TRUE;
		}
	}
	return FALSE;
}
// Pass more than diameter.
Mat CIEnhanceFilter::CreateHighPassFilter(cv::Size size, double dDistance, double dGradient, double dStrength)
{
	CString strLog;
	Mat tmp = Mat(size, CV_32F), filter;
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistance; // Pass Freq.
	double n = dGradient; // Gradiant.
	UINT nStart = GetTickCount();
	strLog.Format(L"[CreateFilter] %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
	UniTrace(strLog);
	if ((dDistance > 0 && dDistance < 1000) && (dGradient >= 1.0 && dGradient <= 8.0) && (dStrength >= 0.1 && dStrength <= 10.0))
	{

		strLog.Format(L"[CreateFilter] Creating Routine :  %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
		UniTrace(strLog);

		D = dDistance; // Pass Freq.
		//n = dGradient/2; // Gradiant.
		n = 1;
					   // Reverse butterworth. (1 - butterworth)
		for (int i = 0; i < tmp.rows; i++)
		{
			for (int j = 0; j < tmp.cols; j++)
			{
				if (dStrength != 1.0)
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					//tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
					tmp.at<float>(i, j) = dStrength * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				}
				else
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				}
			}
		}
		Mat toMerge[] = { tmp, tmp };
		cv::merge(toMerge, 2, filter);
		//if(dStrength != 1.0)
		//	filter =	filter.mul(dStrength);
	}
	UINT nEnd = GetTickCount();
	CString strProcessingTime;
	strProcessingTime.Format(L"Filter Creation Time: %d msec\n",  nEnd - nStart);
	return filter;
}

//Mat CIEnhanceFilter::CreateBandPassFilter(cv::Size size, double dDiameter, double dRejectBand, double dGradient, double dStrength)
Mat CIEnhanceFilter::CreateBandRejectFilter(cv::Size size, double dFreqStart, double dFreqEnd, double dGradient, double dStrength)
{
	double dMax = 0.0, dMin = 0.0;
	Mat HighPass = CreateHighPassFilter(size, dFreqEnd, dGradient, dStrength);
	minMaxLoc(HighPass, &dMin, &dMax);
	Mat LowPass = GetButterWorthFilter(size, dFreqStart, dGradient, dStrength), result;
	minMaxLoc(LowPass, &dMin, &dMax);
	//subtract(butter, filter, result);
	add(HighPass, LowPass, result);
	minMaxLoc(result, &dMin, &dMax);
	return result;
}

Mat CIEnhanceFilter::CreateBandPassFilter(cv::Size size, double dFreqStart, double dFreqEnd, double dGradient , double dStrength )
{
	Mat BandReject = CreateBandRejectFilter(size, dFreqStart, dFreqEnd, dGradient, dStrength);
	Mat image_array[2] = { Mat::zeros(size , CV_32F), Mat::zeros(size , CV_32F) };
	split(BandReject, image_array);
	int nSize = BandReject.rows * BandReject.cols;
	for (int i = 0; i < BandReject.rows; i++)
	{
		for (int j = 0; j < BandReject.cols; j++)
		{
			image_array[0].at<float>(i,j) = 1.0 - image_array[0].at<float>(i, j);
			image_array[1].at<float>(i, j) = 1.0 - image_array[1].at<float>(i, j);
		}
	}
	Mat BandPass;
	cv::merge(image_array, 2, BandPass);
	return BandPass;
}

Mat CIEnhanceFilter::GetButterWorthFilter(Size size, double dDistance, double dGradient, double dStrength)
{
	Mat tmp = Mat(size, CV_32F);
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistance;
	double n = dGradient; // initial 2.

	for (int i = 0; i < tmp.rows; i++)
	{
		for (int j = 0; j < tmp.cols; j++)
		{
			if (dStrength == 1.0)
			{
				radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
				tmp.at<float>(i, j) = (float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))));
			}
			else
			{
				radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
				tmp.at<float>(i, j) = dStrength * (float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))));
			}
		}
	}
	Mat toMerge[] = { tmp, tmp }, filter;
	merge(toMerge, 2, filter);
	return filter;
}

void CIEnhanceFilter::BuildRegisteredFilter()
{
	UINT dwThreadID;
	HANDLE hThread = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation == 1)
	{
		m_nLifeInitial = 10;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation == 2)
	{
		m_nLifeInitial = 100;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation == 3)
	{
		m_nLifeInitial = 200;
	}

	hThread = (HANDLE)_beginthreadex(NULL, 0, InitialBuildFilter, (void*)this, 0, &dwThreadID);
	CloseHandle(hThread);	
}

UINT WINAPI InitialBuildFilter(void* pArgument)
{
	CIEnhanceFilter* pEn = (CIEnhanceFilter*)pArgument;
	BOOL bUseFFT = pEn->m_pParent->bUse[CEnhanceDataSet::FFT];
	//Sleep(200);
	if (bUseFFT == TRUE)
	{
		int nWaitCount = 0;
		while (pEn->m_bFilterCreating == TRUE)
		{
			if (nWaitCount > 10) break;

			Sleep(300);
			nWaitCount++;
		}
		CString strLog;
		EnterCriticalSection(&g_CritSetFilter);
		g_nBuildFilterRefCount += 1;
		LeaveCriticalSection(&g_CritSetFilter);
		
		strLog.Format(L"InitialBuildFilter [%s] Start, Ref Count is [%d]\n", pEn->m_pParent->strAlias, g_nBuildFilterRefCount);
		UniTrace(strLog);

		if (pEn->m_matEnFilter.empty())
		{
			pEn->SetEnhanceFilter(*pEn->m_pParent);
			pEn->m_nLife = pEn->m_nLifeInitial;
		}
		EnterCriticalSection(&g_CritSetFilter);
		g_nBuildFilterRefCount -= 1;
		LeaveCriticalSection(&g_CritSetFilter);
		strLog.Format(L"InitialBuildFilter [%s] End , Ref Count is [%d]\n", pEn->m_pParent->strAlias, g_nBuildFilterRefCount);
		UniTrace(strLog);
	}
	return 0;
}

Mat CIEnhanceFilter::GetEnhanceFilter(CEnhanceDataSet& en)
{
	int nIndex = 0;
	CString strTrace;
	//while (m_matEnFilter.empty() == TRUE)
	//{
	//	Sleep(300);
	//	if (nIndex++ > 10)
	//		break;
	//	strTrace.Format(L"Wait to build En Filter in While : %d", nIndex * 300);
	//	UniTrace(strTrace);
	//}
	//int nWaitCount = 0;
	//while (m_bFilterCreating == TRUE)
	//{
	//	if (nWaitCount > 20) break;

	//	Sleep(200);
	//	nWaitCount++;
	//}
	if(m_nLife < 300) // 1 and half hour.
		m_nLife += m_nDiff;

	if (m_matEnFilter.empty() == TRUE)
	{
		strTrace.Format(L"En Filter is empty. So need to build.");
		UniTrace(strTrace);

		return SetEnhanceFilter(en);
	}
	else
	{
		strTrace.Format(L"En Filter is not empty. So do not need to build.");
		UniTrace(strTrace);
		return m_matEnFilter;
	}
		
}

Mat CIEnhanceFilter::SetEnhanceFilter(CEnhanceDataSet& en, BOOL bSave)
{
	CString strLog;
	BOOL bSame = IsSameParamenters(en.ef);

	try
	{
		//EnterCriticalSection(&g_CritSetFilter);

		m_bFilterCreating = TRUE;
		CUniDataBox* pBox = CUniDataBox::GetInstance();

		Mat filter;
		cv::Size size(_tstoi(en.strWidth), _tstoi(en.strHeight));
		double dFreqStart = _tstof(en.strFreqStart);
		double dFreqEnd = _tstof(en.strFreqEnd);
		double dStrength = 1.0;
		double dGradient = _tstof(en.strGradient);

		dStrength = dFreqEnd / 2;
		//dStrength = dFreqEnd ;

		if (bSame)
		{
			strLog.Format(L"[Image Processing : SetEnhanceFilter] Same Parameter");
			UniTrace(strLog);
			if (m_matEnFilter.empty() == TRUE)
			{
				strLog.Format(L"[Image Processing : SetEnhanceFilter] Same Parameter - Empty. Need to create");
				UniTrace(strLog);
				filter = CreateHighPassFilter(size, dFreqStart, dGradient, dStrength);
			}
			else
			{
				strLog.Format(L"[Image Processing : SetEnhanceFilter] Same Parameter - Pre built. Just return");
				UniTrace(strLog);
				m_bFilterCreating = FALSE;
				//LeaveCriticalSection(&g_CritSetFilter);
				return m_matEnFilter;
			}
		}
		else
		{
			strLog.Format(L"[Image Processing : SetEnhanceFilter] Different Parameter. Need to create");
			UniTrace(strLog);
			filter = CreateHighPassFilter(size, dFreqStart, dGradient, dStrength);
		}

		if (bSave == TRUE)
		{
			strLog.Format(L"[Image Processing : SetEnhanceFilter] Save Filter\n");
			UniTrace(strLog);

			if (m_matEnFilter.empty() == FALSE)
				m_matEnFilter.release();

			m_matEnFilter = filter;

			if (m_matEnFilter.empty() == TRUE)
			{
				filter = CreateHighPassFilter(size, dFreqStart, dGradient, dStrength);
				m_matEnFilter = filter;
			}
			m_bFilterCreating = FALSE;
			//LeaveCriticalSection(&g_CritSetFilter);
			return m_matEnFilter;
		}
		else
		{
			strLog.Format(L"[Image Processing : SetEnhanceFilter] Not Save. Just Return");
			UniTrace(strLog);
			m_bFilterCreating = FALSE;
			//LeaveCriticalSection(&g_CritSetFilter);
			return filter;
		}
	}
	catch (...)
	{
		//LeaveCriticalSection(&g_CritSetFilter);
		return m_matEnFilter;
	}
}

BOOL CIEnhanceFilter::CheckAliasExist(CString strAlias)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* pEn = pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(i);
		if (pEn != NULL)
		{
			if (pEn->strAlias.MakeUpper() == strAlias.MakeUpper())
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CIEnhanceFilter::LoadFilterFromFile(CEnhanceDataSet& en)
{
	int nWidth = 3072, nHeight = 3072, nDepth = 5, nLength = 0;
	nWidth = _tstoi(en.strWidth);
	nHeight = _tstoi(en.strHeight);

	Mat tmp = Mat(cv::Size(nWidth, nHeight), CV_32F), filter;
	return FALSE;
}

void CIEnhanceFilter::displayDFT(Mat& src, cv::String strDisp)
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

	imshow(strDisp, display);
	waitKey(0);
}

void CIEnhanceFilter::SetParameters(int nWidth, int nHeight, int nFreqStart, int nFreqEnd, int nGradient)
{
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	m_nFreqStart = nFreqStart;
	m_nFreqEnd = nFreqEnd;
	m_nGradient = nGradient;
}

BOOL CIEnhanceFilter::IsSameParamenters(CIEnhanceFilter* ef)
{
	if (m_nWidth == ef->m_nWidth &&
		m_nHeight == ef->m_nHeight &&
		m_nFreqStart == ef->m_nFreqStart &&
		m_nFreqEnd == ef->m_nFreqEnd &&
		m_nGradient == ef->m_nGradient)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}


// Writing Sample
//CString strFile, strFile2;
//CStringA strFileA;
//strFile = g_strIPMapFolder + en.strAlias + L"1.filter";
//strFile2 = g_strIPMapFolder + en.strAlias + L"2.filter";
//strFileA = strFile;
////cv::FileStorage fs(strFileA.GetBuffer(0), cv::FileStorage::WRITE);
////fs << "filter" << filter;
////fs.release();
//// fs_w << "matImage" << matImage << "변수명" << 변수 <<... // 만약 변수가 더있다면
//Mat image_array[2] = { Mat::zeros(filter.size(), CV_32FC1), Mat::zeros(filter.size(), CV_32FC1) };
//split(filter, image_array);
//
////FILE *fp, *fpBase;
////if (_wfopen_s(&fp, strFile.GetBuffer(0), L"wb") == 0)
////{
////	unsigned char *temp;
////	DWORD tkStart = 0, tkEnd = 0, tkElapse = 0;
////	tkStart = GetTickCount();
////	int nDepth = filter.depth();
////	int nLength = filter.cols * filter.rows;
////	int nWriteSize = fwrite(filter.data, sizeof(unsigned char)*nDepth, nLength, fp);
////	fclose(fp);
////}
//FILE *fp, *fp2;
//if (_wfopen_s(&fp, strFile.GetBuffer(0), L"wb") == 0)
//{
//	int nDepth = image_array[0].depth();
//	int nLength = image_array[0].cols * image_array[0].rows;
//	int nWriteSize = fwrite(image_array[0].data, sizeof(unsigned char)*nDepth, nLength, fp);
//	fclose(fp);
//}
//
//if (_wfopen_s(&fp2, strFile2.GetBuffer(0), L"wb") == 0)
//{
//	int nDepth = image_array[1].depth();
//	int nLength = image_array[1].cols * image_array[1].rows;
//	int nWriteSize = fwrite(image_array[1].data, sizeof(unsigned char)*nDepth, nLength, fp2);
//	fclose(fp2);
//}
////merge(image_array, 2, filter);


// Loading Sample
//CString strFile, strFile2;
//CStringA strFileA;
//strFile = g_strIPMapFolder + en.strAlias + L"1.filter";
//strFile2 = g_strIPMapFolder + en.strAlias + L"2.filter";
//strFileA = strFile;
////cv::FileStorage fs(strFileA.GetBuffer(0), cv::FileStorage::READ);
////if (fs.isOpened() == TRUE)
////{
////	fs["filter"] >> filter;
////	fs.release();
////	m_matEnFilter = filter.clone();
////	filter.release();
////	return TRUE;
////}
////else
////	return FALSE;
//Mat image_array[2] = { Mat::zeros(cv::Size(nWidth, nHeight), CV_32FC1), Mat::zeros(cv::Size(nWidth, nHeight), CV_32FC1) };
//nDepth = image_array[0].depth();
//FILE *fp = NULL, *fp2;
//if (_wfopen_s(&fp, strFile.GetBuffer(0), L"rb") == 0)
//{
//	int nReadSize = fread(image_array[0].data, sizeof(unsigned char)*nDepth, nLength, fp);
//	if (nReadSize == nLength)
//	{
//		if (_wfopen_s(&fp2, strFile2.GetBuffer(0), L"rb") == 0)
//		{
//			int nReadSize = fread(image_array[1].data, sizeof(unsigned char)*nDepth, nLength, fp);
//			if (nReadSize == nLength)
//			{
//				merge(image_array, 2, filter);
//				displayDFT(filter, "LoadFilterFromFile:After Read");
//				//cv::merge(toMerge, 2, m_matEnFilter);
//				m_matEnFilter = filter.clone();
//				filter.release();
//				//m_matEnFilter = filter;
//				fclose(fp);
//				fclose(fp2);
//				return TRUE;
//			}
//			else
//				return FALSE;
//		}
//		else
//			return FALSE;
//	}
//	else
//		return FALSE;
//}
//else
//return FALSE;
////FILE *fp=NULL, *fpBase;
////if (_wfopen_s(&fp, strFile.GetBuffer(0), L"rb") == 0)
////{
////	unsigned char *temp;
////	//DWORD tkStart = 0, tkEnd = 0, tkElapse = 0;
////	//tkStart = GetTickCount();
////	int nReadSize = fread(filter.data, sizeof(unsigned char)*nDepth, nLength, fp);
////	if (nReadSize == nLength)
////	{
////		displayDFT(filter, "LoadFilterFromFile:After Read");
////		//cv::merge(toMerge, 2, m_matEnFilter);
////		m_matEnFilter = filter.clone();
////		filter.release();
////		//m_matEnFilter = filter;
////		fclose(fp);
////		return TRUE;
////	}
////}
////else
////{
////	filter.release();
////}