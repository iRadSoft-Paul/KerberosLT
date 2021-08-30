#include "stdafx.h"
#include "ExamLoader.h"
#include "UniFBManager.h"
#include "UniDataBox.h"
#include "StudyManager.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "UniDcmHeader.h"
#include "Definition.h"
#include "UniImage.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "UserProfile.h"
#include "ObjectContent.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "ProcessWnd.h"
#include "CaptureImageProcessView.h"
#include "Patient.h"
#include "PatientWnd.h"

extern CString g_strTempImage;
CExamLoader* CExamLoader::m_pInstance = NULL;


BOOL LoadSeriesImageObject(CImageObject* pImageObject, CString strFullPath);
BOOL LoadPreviewSeriesImageObject(CImageObject* pImageObject, CString strFullPath);
BOOL MakeAllDirectory(CString strFullPath);

UINT WINAPI LoadSeries(void* pArgument);
UINT WINAPI LoadSelectedPreviewSeries(void* pArgument);
UINT WINAPI DownloadStudyFromWeb(void* pArgument);
UINT WINAPI DownloadSeriesFromWeb(void* pArgument);
UINT WINAPI DownloadImageFromWeb(void* pArgument);

//CRITICAL_SECTION csExamLoad;
SYSTEMTIME curTime;

BOOL g_bPreviewLoadingStop;
volatile LONGLONG  g_nPreviewLoading;

BOOL g_bPreviewThumbLoadingStop;
volatile LONGLONG  g_nPreviewThumbLoading;

CExamLoader::CExamLoader()
{
	m_pInstance = NULL;
	g_bPreviewLoadingStop = FALSE;
	g_nPreviewLoading = 0;
	g_bPreviewThumbLoadingStop = FALSE;
	g_nPreviewThumbLoading = 0;
}


CExamLoader::~CExamLoader()
{
	Clean();
}


CExamLoader* CExamLoader::CreateInstance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CExamLoader;
		//InitializeCriticalSection(&csExamLoad);
		return m_pInstance;
	}
	return m_pInstance;
}

CExamLoader* CExamLoader::GetInstance()
{
	if (m_pInstance != NULL)
	{
		return m_pInstance;
	}
	return NULL;
}

BOOL CompareAsc(CVolume* prev, CVolume* next);
void CExamLoader::Initialize()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	//POSITION pos = pBox->m_VolList.GetHeadPosition();
	//while (pos)
	//{
	//	CVolume* pVol = (CVolume*)pBox->m_VolList.GetNext(pos);
	//	m_vVolPointer.push_back(pVol);

	//}
	//sort(m_vVolPointer.begin(), m_vVolPointer.end(), CompareAsc);
}

BOOL CompareAsc(CVolume* prev, CVolume* next)
{
	BOOL bResult = FALSE;


	//if (prev->m_nVolCode > next->m_nVolCode)
	//{
	//	bResult = FALSE;
	//}
	//else if (prev->m_nVolCode < next->m_nVolCode)
	//{
	//	bResult = TRUE;
	//}
	//else // same
	//{
	//	bResult = FALSE;
	//}
	return bResult;
}

void CExamLoader::Clean()
{
	//if (m_vVolPointer.size() > 0)
	//{
	//	m_vVolPointer.clear();
	//}
	////DeleteCriticalSection(&csExamLoad);
}

BOOL CExamLoader::OpenExam(__int64 nStudyKey, int nFrom)
{
	//check exam on databox and get the pointer
	CString strQueryContent;
	CUniFBManager* pFBM = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pStudyList = NULL;
	CStudyManager* pActiveStudyList = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();

	CWinApp* pApp = AfxGetApp();
	CMainFrame* pMainFrm = (CMainFrame*)pApp->GetMainWnd();

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	pStudyList = pBox->GetExamList(nFrom);

	//pActiveStudyList = pBox->GetExamList(EXAM_Activated);

	// Close Dummy Exam
	//int nStudyCount = pActiveStudyList->GetSize();
	//for (int i = 0; i < nStudyCount; i++)
	//{
	//	CStudy* pStudy = pActiveStudyList->GetStudy(i);
	//	if (pStudy->IsDummyStudy() == TRUE)
	//	{
	//		__int64 nStudyKey = pStudy->GetStudyKey();
	//		pBox->m_pDummyStudy = NULL;
	//	}
	//}// Close Dummy Exam

	//copy it to opened exam list
	CStudy* pStudy = pStudyList->GetStudy(nStudyKey);
	CStudy*pCopyStudy = new CStudy;

	pCopyStudy->Initialize();

	(*pCopyStudy) = (*pStudy);

	pCopyStudy->ResetToLoad(); // sort series & images

	// load exam
	LoadExamImages(pCopyStudy);

	//pActiveStudyList->AddStudy(pCopyStudy);
	CPatient* pPatient = new CPatient;
	CPatient* pPatExist = NULL;

	pPatient->m_strAge = pCopyStudy->m_StudyContent.m_strPatientAge;
	pPatient->m_strBirthdate = pCopyStudy->m_StudyContent.m_strPatientBirthDate;
	pPatient->m_strPatientID = pCopyStudy->m_StudyContent.m_strPatientID;
	pPatient->m_strPatientName = pCopyStudy->m_StudyContent.m_strPatientName;
	pPatient->m_strSex = pCopyStudy->m_StudyContent.m_strPatientSex;

	// Add to Patient Manager
	CPatientManager* pPatMan = NULL;
	pPatMan = pBox->GetPatientList(PAT_TYPE::PACT);
	if (pPatMan->AddPatient(pPatient) == TRUE)
	{
		// Link CPatient and CStudy
		// Added
		pPatient->AddStudy(pCopyStudy);
		pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pPatient);
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}
	else
	{
		// Link CPatient and CStudy
		pPatExist = pPatMan->GetPatient(pPatient->m_strPatientID);
		pPatExist->AddStudy(pCopyStudy);
		delete pPatient;
		pPatient = pPatExist;
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}
	pCapWnd->m_pCaptureStatusWnd->SetStudy(pCopyStudy);
	pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pCopyStudy->GetSeries(0));


	// open dicom, get the bitmap, and set to image wnd.
	//	ViewExam(pCopyStudy);

	// Close Dummy
	pCapWnd->m_pCaptureBaseWnd->ClosePatient(L"DUMMY");
	//((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_HIDE);
	return TRUE;
}

BOOL CExamLoader::OpenExam(CStudy* pStudy, int nLoadType) // nLoadType = 1 means open image on local storage by drag & drop
{
	CUniDataBox* pBox = NULL;
	CStudyManager* pStudyList = NULL;
	CStudyManager* pActiveStudyList = NULL;
	pBox = CUniDataBox::GetInstance();
	pActiveStudyList = pBox->GetExamList(EXAM_Activated);

	// Close Dummy Exam
	if (nLoadType != 1) // not local open
	{
		int nStudyCount = pActiveStudyList->GetSize();
		for (int i = 0; i < nStudyCount; i++)
		{
			CStudy* pStudy = pActiveStudyList->GetStudy(i);
			if (pStudy->IsDummyStudy() == TRUE)
			{
				__int64 nStudyKey = pStudy->GetStudyKey();
				pBox->m_pDummyStudy = NULL;
			}
		}// Close Dummy Exam
	}
	
	CStudy*pCopyStudy = new CStudy;

	pCopyStudy->Initialize();

	(*pCopyStudy) = (*pStudy);

	pCopyStudy->ResetToLoad(); // sort series & images

	pActiveStudyList->AddStudy(pCopyStudy);

	// load exam
	LoadExamImages(pCopyStudy, nLoadType); // 0 network, 1 local?

										   // open dicom, get the bitmap, and set to image wnd.
	ViewExam(pCopyStudy);

	return TRUE;
}

BOOL CExamLoader::CompareExam(vector<__int64>& vStudyKey, vector<__int64>& vHistoryStudyKey)
{
	CUniDataBox* pBox = NULL;
	CStudyManager* pStudyList = NULL, *pStudyHistory = NULL;
	CStudyManager* pActiveStudyList = NULL;
	pBox = CUniDataBox::GetInstance();

	pStudyList = pBox->GetExamList(EXAM_LIST);
	pStudyHistory = pBox->GetExamList(EXAM_HISTORY);
	pActiveStudyList = pBox->GetExamList(EXAM_Activated);

	// Close Dummy Exam
	// if (nLoadType != 1) // not local open
	{
		int nStudyCount = pActiveStudyList->GetSize();
		for (int i = 0; i < nStudyCount; i++)
		{
			CStudy* pStudy = pActiveStudyList->GetStudy(i);
			if (pStudy->IsDummyStudy() == TRUE)
			{
				__int64 nStudyKey = pStudy->GetStudyKey();
				pBox->m_pDummyStudy = NULL;
			}
		}// Close Dummy Exam
	}

	vector<CStudy*> vStudyP;
	int nSize = vStudyKey.size();
	for (int i = 0; i < nSize; i++)
	{
		__int64 nStudyKey = vStudyKey[i];
		CStudy* pStudy = pStudyList->GetStudy(nStudyKey);
		if (pStudy == NULL)
		{
			continue;
		}
		CStudy*pCopyStudy = new CStudy;

		pCopyStudy->Initialize();

		(*pCopyStudy) = (*pStudy);

		pCopyStudy->ResetToLoad(); // sort series & images

		pActiveStudyList->AddStudy(pCopyStudy);

		// load exam
		LoadExamImages(pCopyStudy);

		vStudyP.push_back(pCopyStudy); // Only pushh study pointer on Exam Activated.
	}

	nSize = vHistoryStudyKey.size();
	for (int i = 0; i < nSize; i++)
	{
		__int64 nStudyKey = vHistoryStudyKey[i];
		CStudy* pStudy = pStudyHistory->GetStudy(nStudyKey);
		if (pStudy == NULL)
		{
			continue;
		}
		CStudy*pCopyStudy = new CStudy;

		pCopyStudy->Initialize();

		(*pCopyStudy) = (*pStudy);

		pCopyStudy->ResetToLoad(); // sort series & images

		pActiveStudyList->AddStudy(pCopyStudy);
		// load exam
		LoadExamImages(pCopyStudy);

		vStudyP.push_back(pCopyStudy); // Only pushh study pointer on Exam Activated.
	}

	CompareExam(vStudyP);

	return TRUE;
}

BOOL CExamLoader::LoadExamImages(CStudy* pStudy, int nLoadType)
{
	int preLoad = 4;
	int nSeries = pStudy->GetSeriesNum();

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CString strFullPath, strFilename;
	for (int i = 0; i < nSeries; i++)
	{
		int j = 0;
		CSeries* pSeries = pStudy->GetSeries(i);

		CArgPack* pArgPack = NULL;

		int nImage = pSeries->GetImageNum();

		for (j = 0; j < nImage; j++)
		{
			CImageObject* pImageObject = pSeries->GetImageObject(j);

			strFullPath = pImageObject->m_ObjectContent.m_strFullPath;

			strFilename = pImageObject->m_ObjectContent.m_strFilename;

			LoadImageObject(pStudy, pImageObject, strFullPath + strFilename);

			MoveOriginaltoTemp(strFullPath + strFilename);

			//if (i == 0)
			//{
			//	// set the number will be loaded by thread next time.
			//	if (j < preLoad)
			//	{
			//		CImageObject* pImageObject = pSeries->GetImageObject(j);

			//		strFullPath = pImageObject->m_ObjectContent.m_strFullPath;
			//	
			//		strFilename = pImageObject->m_ObjectContent.m_strFilename;
			//		
			//		LoadImageObject(pImageObject, strFullPath + strFilename);
			//	}
			//	else
			//	{
			//		pArgPack = new CArgPack;
			//		pArgPack->m_pExamLoader = this;
			//		pArgPack->m_pSeries = pSeries;
			//		pArgPack->m_nLoadType = nLoadType;

			//		UINT dwThreadID;
			//		HANDLE hThread = NULL;
			//		pSeries->SetLoadCount(j);
			//		hThread = (HANDLE)_beginthreadex(NULL, 0, LoadSeries, (void*)pArgPack, 0, &dwThreadID);
			//		CloseHandle(hThread);
			//		break;
			//	}
			//}
			//else
			//{
			//	if (j < 1) // load image to create thumbnail
			//	{
			//		CImageObject* pImageObject = pSeries->GetImageObject(j);

			//		strFullPath = pImageObject->m_ObjectContent.m_strFullPath;

			//		strFilename = pImageObject->m_ObjectContent.m_strFilename;

			//		LoadImageObject(pImageObject, strFullPath + strFilename);
			//	}
			//	else
			//	{
			//		pArgPack = new CArgPack;
			//		pArgPack->m_pExamLoader = this;
			//		pArgPack->m_pSeries = pSeries;
			//		pArgPack->m_nLoadType = nLoadType;

			//		UINT dwThreadID;
			//		HANDLE hThread = NULL;
			//		pSeries->SetLoadCount(j);
			//		hThread = (HANDLE)_beginthreadex(NULL, 0, LoadSeries, (void*)pArgPack, 0, &dwThreadID);
			//		CloseHandle(hThread);

			//		break;
			//	}
			//}
		}

		if (nImage <= preLoad && j <= preLoad) // because j increased after loop.
		{
			pSeries->SetLoadComplete(TRUE);
		}
		/////////////////////////////////////////////
	}

	return TRUE;
}
BOOL CExamLoader::MoveOriginaltoTemp(CString strFilePath)
{
	CString strLog;
	if (strFilePath.GetLength() > 0)
	{
		CString strFilename = strFilePath.Right(strFilePath.GetLength() - (strFilePath.ReverseFind('\\') + 1));
		CString strFilenameOnly = strFilename.Left(strFilename.GetLength() - 4);
		strFilenameOnly = strFilenameOnly + L"_O.dcm";
		
		CString strOriginalPath = strFilePath.Left(strFilePath.ReverseFind('\\') + 1);
		CString strOriginal = strOriginalPath + strFilenameOnly;
		CString strNewDest = g_strTempImage + L"\\" + strFilenameOnly;

		if (CopyFile(strOriginal, strNewDest, FALSE) == FALSE)
		{
			DWORD dwError = GetLastError();
			strLog.Format(L"Original image copying fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strOriginal, strNewDest);
			UniTrace(strLog);
		}
	}
	return TRUE;
}


BOOL CExamLoader::LoadImageObject(CStudy* pStudy, CImageObject* pImageObject, CString strFullPath, BOOL bKeepInfo)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pImageObject->m_pUniImage->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}

	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		pImageObject->m_bDCMLoadFail = TRUE;
		//AfxMessageBox(str);
		return FALSE;
	}
	pDcmImage->setWindow(nWindowCenter, nWindowWidth);

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay



	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	//pImageObject->m_pUniImage->m_pFontDemographic = pImageObject->m_pFontDemographic;
	//pImageObject->m_pUniImage->m_pFontImagePos = pImageObject->m_pFontImagePos;
	//pImageObject->m_pUniImage->m_pFontRuler = pImageObject->m_pFontRuler;

	pImageObject->m_pUniImage->CreateImage();

	{
		pImageObject->m_pUniImage->m_nWLevel = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidth = nWindowWidth;
		pImageObject->m_pUniImage->m_nWLevelOriginal = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidthOriginal = nWindowWidth;
	}
	pImageObject->m_pUniImage->m_nFrameCount = pDcmImage->getFrameCount();


	pImageObject->m_pUniImage->SetObjectContent(&pImageObject->m_ObjectContent);
	pImageObject->m_pUniImage->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
	pImageObject->m_pUniImage->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;

	//if (pImageObject->m_pUniImage->GetImagePositionNOrientation() == TRUE)
	//{
	//	pImageObject->m_pUniImage->CalPosition();
	//}

	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		pImageObject->m_ObjectContent.m_nWindowWidth = width;
		pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniImage->m_nWLevel = center;
		pImageObject->m_pUniImage->m_nWWidth = width;
		pImageObject->m_pUniImage->m_nWLevelOriginal = center;
		pImageObject->m_pUniImage->m_nWWidthOriginal = width;
	}
	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniImage->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniImage->m_nWLevel = 127;
		pImageObject->m_pUniImage->m_nWWidth = 255;
		pImageObject->m_pUniImage->m_nWLevelOriginal = 127;
		pImageObject->m_pUniImage->m_nWWidthOriginal = 255;
		pImageObject->m_pUniImage->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniImage->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pImageObject->m_pUniImage->m_nOriWidth = nWidth;
	pImageObject->m_pUniImage->m_nOriHeight = nHeight;

	// Allocate space for an image
	nLength = pImageObject->m_pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);
	if (nLength > 0)
	{
		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
		pImageObject->m_pUniImage->CreateRawFromDcm();
		pImageObject->m_pUniImage->m_bLoadFromDCM = TRUE;
		if (pImageObject->m_pUniImage->m_bLoadFromDCM == TRUE)
		{
			pImageObject->m_pUniImage->CreateRawTemp();
		}
		DcmFileFormat fileformat;// (strFullPathA);
		fileformat.loadFile(strFullPathA.GetBuffer(0), EXS_LittleEndianExplicit);

		DcmDataset* pDSet = NULL;
		pDSet = fileformat.getDataset();
		pImageObject->m_pUniImage->m_pDSet = (DcmDataset*)pDSet->clone();

		fileformat.clear();
		if (bKeepInfo == TRUE)
		{
			;
		}
	}

	//delete pDcmImage;
	// set demographic
	pImageObject->m_pUniImage->SetDemographicInfo(pStudy); // after setting object content pointer.

													 //	if (pImageObject->m_pUniImage->m_nFrameCount == 1)
													 //		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
													 //	else

	//if (pBox->m_pUserProfile->m_VD.m_bDcmKeepInMemory == FALSE)
	//	delete pDcmImage;
	//else
	{
	//	if (pImageObject->m_pUniImage->m_nFrameCount == 1)

	}

	return TRUE;
}
BOOL CExamLoader::ReLoadImageObject(CImageObject* pImageObject, CString strFullPath, BOOL bKeepInfo)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pImageObject->m_pUniImage->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}

	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}
	pDcmImage->setWindow(nWindowCenter, nWindowWidth);

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay



	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	//pImageObject->m_pUniImage->m_pFontDemographic = pImageObject->m_pFontDemographic;
	//pImageObject->m_pUniImage->m_pFontImagePos = pImageObject->m_pFontImagePos;
	//pImageObject->m_pUniImage->m_pFontRuler = pImageObject->m_pFontRuler;

	pImageObject->m_pUniImage->CreateImage();

	{
		pImageObject->m_pUniImage->m_nWLevel = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidth = nWindowWidth;
		pImageObject->m_pUniImage->m_nWLevelOriginal = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidthOriginal = nWindowWidth;
	}
	pImageObject->m_pUniImage->m_nFrameCount = pDcmImage->getFrameCount();


	pImageObject->m_pUniImage->SetObjectContent(&pImageObject->m_ObjectContent);
	pImageObject->m_pUniImage->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
	pImageObject->m_pUniImage->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;

	//if (pImageObject->m_pUniImage->GetImagePositionNOrientation() == TRUE)
	//{
	//	pImageObject->m_pUniImage->CalPosition();
	//}

	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		pImageObject->m_ObjectContent.m_nWindowWidth = width;
		pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniImage->m_nWLevel = center;
		pImageObject->m_pUniImage->m_nWWidth = width;
		pImageObject->m_pUniImage->m_nWLevelOriginal = center;
		pImageObject->m_pUniImage->m_nWWidthOriginal = width;
	}
	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniImage->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniImage->m_nWLevel = 127;
		pImageObject->m_pUniImage->m_nWWidth = 255;
		pImageObject->m_pUniImage->m_nWLevelOriginal = 127;
		pImageObject->m_pUniImage->m_nWWidthOriginal = 255;
		pImageObject->m_pUniImage->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniImage->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pImageObject->m_pUniImage->m_nOriWidth = nWidth;
	pImageObject->m_pUniImage->m_nOriHeight = nHeight;

	// Allocate space for an image
	nLength = pImageObject->m_pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);
	if (nLength > 0)
	{
		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
		pImageObject->m_pUniImage->CreateRawFromDcm();
		pImageObject->m_pUniImage->m_bLoadFromDCM = TRUE;
		DcmFileFormat fileformat;// (strFullPathA);
		fileformat.loadFile(strFullPathA.GetBuffer(0), EXS_LittleEndianExplicit);

		DcmDataset* pDSet = NULL;
		pDSet = fileformat.getDataset();

		pImageObject->m_pUniImage->m_pDSet = (DcmDataset*)pDSet->clone();

		fileformat.clear();
		if (bKeepInfo == FALSE)
		{
			;
		}
	}

	//delete pDcmImage;
	// set demographic
	//pImageObject->m_pUniImage->SetDemographicInfo(pStudy); // after setting object content pointer.

														   //	if (pImageObject->m_pUniImage->m_nFrameCount == 1)
														   //		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
														   //	else

														   //if (pBox->m_pUserProfile->m_VD.m_bDcmKeepInMemory == FALSE)
														   //	delete pDcmImage;
														   //else
	{
		//	if (pImageObject->m_pUniImage->m_nFrameCount == 1)

	}

	return TRUE;
}
BOOL CExamLoader::LoadImageObject(CImageObject* pImageObject, CString strFullPath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pImageObject->m_pUniImage->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}

	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}
	pDcmImage->setWindow(nWindowCenter, nWindowWidth);

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay



	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	//pImageObject->m_pUniImage->m_pFontDemographic = pImageObject->m_pFontDemographic;
	//pImageObject->m_pUniImage->m_pFontImagePos = pImageObject->m_pFontImagePos;
	//pImageObject->m_pUniImage->m_pFontRuler = pImageObject->m_pFontRuler;

	pImageObject->m_pUniImage->CreateImage();
	
	{
		pImageObject->m_pUniImage->m_nWLevel = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidth = nWindowWidth;
		pImageObject->m_pUniImage->m_nWLevelOriginal = nWindowCenter;
		pImageObject->m_pUniImage->m_nWWidthOriginal = nWindowWidth;
	}
	pImageObject->m_pUniImage->m_nFrameCount = pDcmImage->getFrameCount();


	pImageObject->m_pUniImage->SetObjectContent(&pImageObject->m_ObjectContent);
	pImageObject->m_pUniImage->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
	pImageObject->m_pUniImage->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;

	//if (pImageObject->m_pUniImage->GetImagePositionNOrientation() == TRUE)
	//{
	//	pImageObject->m_pUniImage->CalPosition();
	//}

	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		pImageObject->m_ObjectContent.m_nWindowWidth = width;
		pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniImage->m_nWLevel = center;
		pImageObject->m_pUniImage->m_nWWidth = width;
		pImageObject->m_pUniImage->m_nWLevelOriginal = center;
		pImageObject->m_pUniImage->m_nWWidthOriginal = width;
	}
	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniImage->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniImage->m_nWLevel = 127;
		pImageObject->m_pUniImage->m_nWWidth = 255;
		pImageObject->m_pUniImage->m_nWLevelOriginal = 127;
		pImageObject->m_pUniImage->m_nWWidthOriginal = 255;
		pImageObject->m_pUniImage->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniImage->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pImageObject->m_pUniImage->m_nOriWidth = nWidth;
	pImageObject->m_pUniImage->m_nOriHeight = nHeight;

	// Allocate space for an image
	pImageObject->m_pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);

	//delete pDcmImage;
	// set demographic
	pImageObject->m_pUniImage->SetDemographicInfo(); // after setting object content pointer.

													 //	if (pImageObject->m_pUniImage->m_nFrameCount == 1)
													 //		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
													 //	else

	if (pBox->m_pUserProfile->m_VD.m_bDcmKeepInMemory == FALSE)
		delete pDcmImage;
	else
	{
		if (pImageObject->m_pUniImage->m_nFrameCount == 1)
			pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
	}

	return TRUE;
}
//BOOL CExamLoader::LoadImageObjectMatch(CImageObject* pImageObject, CString strFullPath)
//{
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//
//	if (pImageObject->m_pUniImage->m_pDcmImage != NULL)
//	{
//		TRACE(_T("Already Loaded"));
//		return 0; // already loaded
//	}
//
//	CUniDcmHeader UniDcm;
//	CDcmElement DcmElement;
//	int nWindowWidth = 0, nWindowCenter = 0;
//
//	CStringA strFullPathA;
//	strFullPathA = strFullPath;
//
//	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
//	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;
//
//	//EnterCriticalSection(&csExamLoad);
//	DicomImage* pDcmImage = new DicomImage(strFullPathA);
//	//LeaveCriticalSection(&csExamLoad);
//	if (pDcmImage->getStatus() != EIS_Normal)
//	{
//		CString str;
//		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
//		//AfxMessageBox(str);
//		return FALSE;
//	}
//	pDcmImage->setWindow(nWindowCenter, nWindowWidth);
//
//	pDcmImage->showOverlay(0, EMO_Default); // show all overlay
//
//
//
//	void* pData = NULL;
//	int nWidth = 0, nHeight = 0, nLength = 0;
//
//	//pImageObject->m_pUniImage->m_pFontDemographic = pImageObject->m_pFontDemographic;
//	//pImageObject->m_pUniImage->m_pFontImagePos = pImageObject->m_pFontImagePos;
//	//pImageObject->m_pUniImage->m_pFontRuler = pImageObject->m_pFontRuler;
//
//	pImageObject->m_pUniImage->CreateImage();
//
//	{
//		pImageObject->m_pUniImage->m_nWLevel = nWindowCenter;
//		pImageObject->m_pUniImage->m_nWWidth = nWindowWidth;
//		pImageObject->m_pUniImage->m_nWLevelOriginal = nWindowCenter;
//		pImageObject->m_pUniImage->m_nWWidthOriginal = nWindowWidth;
//	}
//	pImageObject->m_pUniImage->m_nFrameCount = pDcmImage->getFrameCount();
//
//
//	pImageObject->m_pUniImage->SetObjectContent(&pImageObject->m_ObjectContent);
//	pImageObject->m_pUniImage->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
//	pImageObject->m_pUniImage->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;
//
//	//if (pImageObject->m_pUniImage->GetImagePositionNOrientation() == TRUE)
//	//{
//	//	pImageObject->m_pUniImage->CalPosition();
//	//}
//
//	if (nWindowCenter == 0 && nWindowWidth == 0)
//	{
//		double center = 0, width = 0;
//		pDcmImage->setMinMaxWindow();
//		pDcmImage->getWindow(center, width);
//		pImageObject->m_ObjectContent.m_nWindowWidth = width;
//		pImageObject->m_ObjectContent.m_nWindowCenter = center;
//		pImageObject->m_pUniImage->m_nWLevel = center;
//		pImageObject->m_pUniImage->m_nWWidth = width;
//		pImageObject->m_pUniImage->m_nWLevelOriginal = center;
//		pImageObject->m_pUniImage->m_nWWidthOriginal = width;
//	}
//	CString strPhotometric;
//	strPhotometric = pImageObject->m_pUniImage->m_pObjectContent->m_strPhotometricInterpret;
//	strPhotometric.MakeUpper();
//	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
//	{
//		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
//		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
//		pImageObject->m_pUniImage->m_nWLevel = 127;
//		pImageObject->m_pUniImage->m_nWWidth = 255;
//		pImageObject->m_pUniImage->m_nWLevelOriginal = 127;
//		pImageObject->m_pUniImage->m_nWWidthOriginal = 255;
//		pImageObject->m_pUniImage->m_bMonochrome = FALSE;
//	}
//
//	imgdes* pImgDes = pImageObject->m_pUniImage->GetImageDes();
//
//	nWidth = pDcmImage->getWidth();
//	nHeight = pDcmImage->getHeight();
//
//	pImageObject->m_pUniImage->m_nOriWidth = nWidth;
//	pImageObject->m_pUniImage->m_nOriHeight = nHeight;
//
//	// Allocate space for an image
//	pImageObject->m_pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);
//
//	//delete pDcmImage;
//	// set demographic
//	pImageObject->m_pUniImage->SetDemographicInfo(); // after setting object content pointer.
//
//													 //	if (pImageObject->m_pUniImage->m_nFrameCount == 1)
//													 //		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
//													 //	else
//
//	pDcmImage->getInterData()
//
//	if (pBox->m_pUserProfile->m_VD.m_bDcmKeepInMemory == FALSE)
//		delete pDcmImage;
//	else
//	{
//		if (pImageObject->m_pUniImage->m_nFrameCount == 1)
//			pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
//	}
//
//	return TRUE;
//}
BOOL CExamLoader::ViewExam(CStudy* pStudy)
{
	CWinApp* pApp = AfxGetApp();
	CMainFrame* pMainFrm = (CMainFrame*)pApp->GetMainWnd();
	vector<int> vTab;
	if (pStudy != NULL)
	{
		int nCurSlave = 0, nSlaveNo = 0, nTab = 0;

		//nSlaveNo = pMainFrm->GetMasterWnd()->GetSlaveWndNum();
		//for (int i = 0; i < nSlaveNo; i++)
		//{
		//	//CSlaveWnd* pSlaveWnd = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetSlaveWnd(i);
		//	CSlaveWnd* pSlaveWnd = pMainFrm->GetMasterWnd()->GetSlaveWnd(i);
		//	if (i == 0)
		//	{
		//		pSlaveWnd->AddStudy(pStudy);
		//	}
		//	else
		//	{
		//		nTab = pSlaveWnd->AddStudy(pStudy, FALSE);
		//	}
		//	vTab.push_back(nTab);
		//}
		//for (int i = 0; i < nSlaveNo; i++)
		//{
		//	if (i > 0)
		//	{
		//		CSlaveWnd* pSlaveWnd = pMainFrm->GetMasterWnd()->GetSlaveWnd(i);
		//		pSlaveWnd->m_wndTabCtrl.SetCurSel(vTab[i]);
		//	}
		//}
		//for (int i = 0; i < nSlaveNo; i++)
		//{
		//	if (i > 0)
		//	{
		//		CSlaveWnd* pSlaveWnd = pMainFrm->GetMasterWnd()->GetSlaveWnd(i);
		//		pSlaveWnd->m_wndTabCtrl.ShowWindow(SW_SHOW);
		//	}
		//}
		//pMainFrm->GetMasterWnd()->Invalidate(TRUE);
		return TRUE;
	}
	return FALSE;
}

BOOL CExamLoader::CompareExam(vector<CStudy*>& vStudyP)
{
	if (vStudyP.size() > 0)
	{
		//__int64 nMasterStudyKey = -1;
		//int nCurSlave = 0, nSlaveNo = 0;
		//nSlaveNo = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetSlaveWndNum();
		//for (int i = 0; i < nSlaveNo; i++)
		//{
		//	CSlaveWnd* pSlaveWnd = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetSlaveWnd(i);
		//	pSlaveWnd->CompareExam(vStudyP, nMasterStudyKey);
		//}

		return TRUE;
	}
	return FALSE;
}

UINT WINAPI LoadSeries(void* pArgument)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CArgPack* pArg = (CArgPack*)pArgument;
	CSeries* pSeries = (CSeries*)pArg->m_pSeries;
	CString strFullPath, strFilename;
	int nImage = pSeries->GetImageNum();

	int j = 0;
	
	for (j = pSeries->GetLoadCount(); j < nImage; j++)
	{
		CImageObject* pImageObject = pSeries->GetImageObject(j);

		strFullPath = pImageObject->m_ObjectContent.m_strFullPath;

		strFilename = pImageObject->m_ObjectContent.m_strFilename;
		LoadSeriesImageObject(pImageObject, strFullPath + strFilename);
	}
	
	pSeries->SetLoadComplete();
	delete pArg;
	return 0;
}

BOOL LoadSeriesImageObject(CImageObject* pImageObject, CString strFullPath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pImageObject->m_pUniImage->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}

	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}

	pDcmImage->setWindow(nWindowCenter, nWindowWidth);

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay

	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	pImageObject->m_pUniImage->CreateImage();

	pImageObject->m_pUniImage->m_nWLevel = nWindowCenter;
	pImageObject->m_pUniImage->m_nWWidth = nWindowWidth;
	pImageObject->m_pUniImage->m_nWLevelOriginal = nWindowCenter;
	pImageObject->m_pUniImage->m_nWWidthOriginal = nWindowWidth;

	pImageObject->m_pUniImage->m_nFrameCount = pDcmImage->getFrameCount();

	pImageObject->m_pUniImage->SetObjectContent(&pImageObject->m_ObjectContent);
	pImageObject->m_pUniImage->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
	pImageObject->m_pUniImage->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;

	//if (pImageObject->m_pUniImage->GetImagePositionNOrientation() == TRUE)
	//{
	//	pImageObject->m_pUniImage->CalPosition();
	//}
	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		pImageObject->m_ObjectContent.m_nWindowWidth = width;
		pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniImage->m_nWLevel = center;
		pImageObject->m_pUniImage->m_nWWidth = width;
		pImageObject->m_pUniImage->m_nWLevelOriginal = center;
		pImageObject->m_pUniImage->m_nWWidthOriginal = width;
	}

	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniImage->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniImage->m_nWLevel = 127;
		pImageObject->m_pUniImage->m_nWWidth = 255;
		pImageObject->m_pUniImage->m_nWLevelOriginal = 127;
		pImageObject->m_pUniImage->m_nWWidthOriginal = 255;
		pImageObject->m_pUniImage->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniImage->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();
	pImageObject->m_pUniImage->m_nOriWidth = nWidth;
	pImageObject->m_pUniImage->m_nOriHeight = nHeight;
	// Allocate space for an image
	pImageObject->m_pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);

	// set demographic
	//pImageObject->m_pUniImage->CalPosition();
	pImageObject->m_pUniImage->SetDemographicInfo(); // after setting object content pointer.

													 //	if (pImageObject->m_pUniImage->m_nFrameCount == 1)
													 //		pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
													 //	else

	if (pBox->m_pUserProfile->m_VD.m_bDcmKeepInMemory == FALSE)
		delete pDcmImage;
	else
	{
		if (pImageObject->m_pUniImage->m_nFrameCount == 1)
			pImageObject->m_pUniImage->m_pDcmImage = pDcmImage;
	}

	return 0;
}

BOOL CExamLoader::LoadThumbImages(CStudy* pStudy, BOOL bOnlyFirst)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	int preLoad = 4;
	int nSeries = pStudy->GetSeriesNum();

	CString strFullPath, strFilename;

	int i = InterlockedIncrement64(&g_nPreviewThumbLoading);
	TRACE(L"Increased as %02d\n", i);
	for (int i = 0; i < nSeries; i++)
	{
		//int j = 0;
		CSeries* pSeries = pStudy->GetSeries(i);
		CImageObject* pImageObject = pSeries->GetImageObject(0);

		CArgPack* pArgPack = NULL;
		pArgPack = new CArgPack;
		pArgPack->m_pExamLoader = this;
		pArgPack->m_pIO = pImageObject;
		pArgPack->m_bThumb = TRUE;


		CString strFullPath;// = pImageObject->m_ObjectContent.m_strFullPath;

		strFullPath = pImageObject->m_ObjectContent.m_strFullPath;

		CString strFilename = pImageObject->m_ObjectContent.m_strFilename;

		LoadThumbImageObject(pImageObject, strFullPath + strFilename + L".thumb");


	}

	return TRUE;
}

BOOL CExamLoader::LoadThumbImageObject(CImageObject* pImageObject, CString strFullPath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pImageObject->m_pUniThumb->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}
	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	nWindowWidth = pImageObject->m_ObjectContent.m_nWindowWidth;
	nWindowCenter = pImageObject->m_ObjectContent.m_nWindowCenter;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}
	pDcmImage->setWindow(nWindowCenter, nWindowWidth);

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay



	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	pImageObject->m_pUniThumb->CreateImage();

	pImageObject->m_pUniThumb->m_nWLevel = nWindowCenter;
	pImageObject->m_pUniThumb->m_nWWidth = nWindowWidth;
	pImageObject->m_pUniThumb->m_nWLevelOriginal = nWindowCenter;
	pImageObject->m_pUniThumb->m_nWWidthOriginal = nWindowWidth;


	pImageObject->m_pUniThumb->m_nFrameCount = pDcmImage->getFrameCount();

	pImageObject->m_pUniThumb->SetObjectContent(&pImageObject->m_ObjectContent);
	pImageObject->m_pUniThumb->m_fPixelSpacingX = pImageObject->m_ObjectContent.m_fPixelSpacingX;
	pImageObject->m_pUniThumb->m_fPixelSpacingY = pImageObject->m_ObjectContent.m_fPixelSpacingY;

	//pImageObject->m_pUniThumb->GetImagePositionNOrientation();

	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		pImageObject->m_ObjectContent.m_nWindowWidth = width;
		pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniThumb->m_nWLevel = center;
		pImageObject->m_pUniThumb->m_nWWidth = width;
		pImageObject->m_pUniThumb->m_nWLevelOriginal = center;
		pImageObject->m_pUniThumb->m_nWWidthOriginal = width;
	}
	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniThumb->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniThumb->m_nWLevel = 127;
		pImageObject->m_pUniThumb->m_nWWidth = 255;
		pImageObject->m_pUniThumb->m_nWLevelOriginal = 127;
		pImageObject->m_pUniThumb->m_nWWidthOriginal = 255;
		pImageObject->m_pUniThumb->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniThumb->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pImageObject->m_pUniThumb->m_nOriWidth = nWidth;
	pImageObject->m_pUniThumb->m_nOriHeight = nHeight;

	// Allocate space for an image
	pImageObject->m_pUniThumb->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);

	// set demographic
	//pImageObject->m_pUniThumb->SetDemographicInfo(); // after setting object content pointer.

	//delete pDcmImage;

	//	if (pImageObject->m_pUniThumb->m_nFrameCount == 1)
	//		pImageObject->m_pUniThumb->m_pDcmImage = pDcmImage;
	//	else
	delete pDcmImage;

	return TRUE;
}

BOOL CExamLoader::LoadPreviewSeries(CStudy* pStudy, int nSeriesNo, BOOL bOnlyFirst)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CSeries* pSeries = NULL;

	if (pStudy != NULL)
	{
		pSeries = pStudy->GetSeries(nSeriesNo);
		if (pSeries == NULL)
			return FALSE;
	}

	CArgPack* pArgPack = NULL, *pArgPack2 = NULL;

	pArgPack = new CArgPack;
	pArgPack->m_pExamLoader = this;
	pArgPack->m_pSeries = pSeries;
	pArgPack->m_bOnlyFirst = bOnlyFirst;

	UINT dwThreadID;
	HANDLE hThread = NULL;
	hThread = (HANDLE)_beginthreadex(NULL, 0, LoadSelectedPreviewSeries, (void*)pArgPack, 0, &dwThreadID);
	CloseHandle(hThread);

	return TRUE;
}

BOOL CExamLoader::LoadPreviewSeries(CStudy* pStudy, __int64 nSeriesKey, BOOL bOnlyFirst)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CSeries* pSeries = NULL;

	if (pStudy != NULL)
	{
		pSeries = pStudy->GetSeries(nSeriesKey);
		if (pSeries == NULL)
			return FALSE;
	}

	CArgPack* pArgPack = NULL, *pArgPack2 = NULL;
	pArgPack = new CArgPack;

	pArgPack->m_pExamLoader = this;
	pArgPack->m_pSeries = pSeries;
	pArgPack->m_bOnlyFirst = bOnlyFirst;

	UINT dwThreadID;
	HANDLE hThread = NULL;
	hThread = (HANDLE)_beginthreadex(NULL, 0, LoadSelectedPreviewSeries, (void*)pArgPack, 0, &dwThreadID);
	CloseHandle(hThread);

	return TRUE;
}

UINT WINAPI LoadSelectedPreviewSeries(void* pArgument)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CArgPack* pArg = (CArgPack*)pArgument;

	CSeries* pSeries = (CSeries*)pArg->m_pSeries;
	CString strFullPath, strFilename;
	int nImage = pSeries->GetImageNum();

	int i = InterlockedIncrement64(&g_nPreviewLoading);
	TRACE(L"Increased as %02d\n", i);

	for (int j = 0; j < nImage; j++) // after thumbnail.
	{
		CImageObject* pImageObject = pSeries->GetImageObject(j);

		if (pImageObject->m_pUniImage->m_pImageDes != NULL)
		{
			continue;
		}

		pImageObject->m_ObjectContent.m_strFullPath = strFullPath = pImageObject->m_ObjectContent.m_strFullPath;

		strFilename = pImageObject->m_ObjectContent.m_strFilename;

		LoadPreviewSeriesImageObject(pImageObject, strFullPath + strFilename + L".thumb");
	}

	pSeries->SetLoadComplete();
	delete pArg;
	return 0;
}


BOOL LoadPreviewSeriesImageObject(CImageObject* pImageObject, CString strFullPath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pImageObject->m_pUniThumb->m_pDcmImage != NULL)
	{
		TRACE(_T("Already Loaded"));
		return 0; // already loaded
	}
	CUniDcmHeader UniDcm;
	CDcmElement DcmElement;
	int nWindowWidth = 0, nWindowCenter = 0;

	CStringA strFullPathA;
	strFullPathA = strFullPath;

	pImageObject->m_pUniThumb->m_bThumbnail = TRUE;

	//EnterCriticalSection(&csExamLoad);
	DicomImage* pDcmImage = new DicomImage(strFullPathA);
	//LeaveCriticalSection(&csExamLoad);
	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strFullPath, pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}

	pDcmImage->showOverlay(0, EMO_Default); // show all overlay
	
	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;

	pImageObject->m_pUniThumb->CreateImage();

	pImageObject->m_pUniThumb->m_nWLevel = nWindowCenter;
	pImageObject->m_pUniThumb->m_nWWidth = nWindowWidth;
	pImageObject->m_pUniThumb->m_nWLevelOriginal = nWindowCenter;
	pImageObject->m_pUniThumb->m_nWWidthOriginal = nWindowWidth;


	pImageObject->m_pUniThumb->m_nFrameCount = pDcmImage->getFrameCount();

	pImageObject->m_pUniThumb->SetObjectContent(&pImageObject->m_ObjectContent);

	//UniDcm.GetHeaderInfo(strFullPath, UNI_DCM_PIXEL_SPACING, &DcmElement);// Dicom
	UniDcm.GetHeaderInfo(strFullPath, DCM_PixelSpacing, &DcmElement);// Dicom
	int nCenter = DcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strImagerPixelXSpacing = DcmElement.strValue.Left(nCenter);
		CString strImagerPixelYSpacing = DcmElement.strValue.Right(DcmElement.strValue.GetLength() - (nCenter + 1));
		float fImagerPixelXSpacing = _tstof(strImagerPixelXSpacing);
		float fImagerPixelYSpacing = _tstof(strImagerPixelYSpacing);
		pImageObject->m_pUniThumb->m_fPixelSpacingX = fImagerPixelXSpacing;
		pImageObject->m_pUniThumb->m_fPixelSpacingY = fImagerPixelYSpacing;
	}
	else
	{
		pImageObject->m_pUniThumb->m_fPixelSpacingX = 0;
		pImageObject->m_pUniThumb->m_fPixelSpacingY = 0;
	}


//	pImageObject->m_pUniThumb->GetImagePositionNOrientation();

	if (nWindowCenter == 0 && nWindowWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(center, width);
		//pImageObject->m_ObjectContent.m_nWindowWidth = width;
		//pImageObject->m_ObjectContent.m_nWindowCenter = center;
		pImageObject->m_pUniThumb->m_nWLevel = center;
		pImageObject->m_pUniThumb->m_nWWidth = width;
		pImageObject->m_pUniThumb->m_nWLevelOriginal = center;
		pImageObject->m_pUniThumb->m_nWWidthOriginal = width;
	}
	CString strPhotometric;
	strPhotometric = pImageObject->m_pUniThumb->m_pObjectContent->m_strPhotometricInterpret;
	strPhotometric.MakeUpper();
	if (strPhotometric.Find(_T("MONO")) < 0) // RGB or others
	{
		//pImageObject->m_ObjectContent.m_nWindowWidth = 255;
		//pImageObject->m_ObjectContent.m_nWindowCenter = 127;
		pImageObject->m_pUniThumb->m_nWLevel = 127;
		pImageObject->m_pUniThumb->m_nWWidth = 255;
		pImageObject->m_pUniThumb->m_nWLevelOriginal = 127;
		pImageObject->m_pUniThumb->m_nWWidthOriginal = 255;
		pImageObject->m_pUniThumb->m_bMonochrome = FALSE;
	}

	imgdes* pImgDes = pImageObject->m_pUniThumb->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pImageObject->m_pUniThumb->m_nOriWidth = nWidth;
	pImageObject->m_pUniThumb->m_nOriHeight = nHeight;

	// Allocate space for an image
	pImageObject->m_pUniThumb->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight);

	// set demographic
	pImageObject->m_pUniThumb->SetDemographicInfoPreview(); // after setting object content pointer.
															//delete pDcmImage;

															//	if (pImageObject->m_pUniThumb->m_nFrameCount == 1)
															//		pImageObject->m_pUniThumb->m_pDcmImage = pDcmImage;
															//	else
	delete pDcmImage;
}

BOOL CExamLoader::WebDownload(CStudy* pStudy)
{
	return TRUE;
}

void CExamLoader::PathChange(CStudy* pStudy)
{
	//CUniDataBox* pBox = NULL;
	//pBox = CUniDataBox::GetInstance();

	//if (pStudy != NULL)
	//{
	//	POSITION pos = pBox->m_VolList.GetHeadPosition();

	//	int nSeriesNo = pStudy->GetSeriesNum();
	//	for (int i = 0; i < nSeriesNo; i++)
	//	{
	//		CSeries* pSeries = pStudy->GetSeries(i);
	//		int nImageNo = pSeries->GetImageNum();
	//		for (int j = 0; j < nImageNo; j++)
	//		{
	//			CImageObject* pIO = pSeries->GetImageObject(j);
	//			pIO->m_ObjectContent.m_strFullPath = pIO->m_ObjectContent.m_strLocalFile;
	//		}
	//	}
	//}
}

BOOL CExamLoader::MakeAllDirectory(CString strFullPath)
{
	CString strRoot, strPath, strTemp;
	CStringArray strArrayEach;

	strFullPath.TrimRight(_T("\\"));
	strRoot = strFullPath.Left(3);
	strPath = strFullPath.Right(strFullPath.GetLength() - 3);
	strPath += _T("\\");
	try {
		do
		{
			strTemp = strPath.Right(strPath.GetLength() - strPath.Find(_T("\\"), 0) - 1);
			strArrayEach.Add(strPath.Left(strPath.Find(_T("\\"), 0)));
			strPath = strTemp;
		} while (strPath.GetLength() > 0);

		strPath = strRoot;
		for (int i = 0; i < strArrayEach.GetSize(); i++)
		{
			strPath += strArrayEach.GetAt(i) + _T("\\");
			if (_tmkdir(strPath) != 0)
			{
				DWORD nErr = 0;
				nErr = GetLastError();
				if (nErr == ERROR_ALREADY_EXISTS)
				{
					// 마지막으로 만들려는 폴더가 존재하면 Return false.
					if (i + 1 == strArrayEach.GetSize())
					{
						return FALSE;
					}
					;// 존재하면 다음 루틴으로 간다.
				}
				else if (nErr == ERROR_INVALID_NAME)
				{
					AfxThrowUserException();
				}
				else if (nErr == ERROR_PATH_NOT_FOUND)
				{
					AfxThrowUserException();
				}
				else
				{
					AfxThrowUserException();
				}
			}
		}
	}
	catch (...)
	{
		return FALSE;
	}
	return TRUE;
}

UINT WINAPI DownloadStudyFromWeb(void* pArgument)
{
	//CUniDataBox* pBox = NULL;
	//pBox = CUniDataBox::GetInstance();
	//CString strWebDown, strVirtualDirectory;

	//CStudy* pStudy = ((CArgPack*)pArgument)->m_pStudy;
	//CExamLoader* pLoader = ((CArgPack*)pArgument)->m_pExamLoader;
	//CDownloadProgDlg* pProgDlg = ((CArgPack*)pArgument)->m_pProgressDlg;
	//HRESULT hr(FACILITY_NULL);

	//// Path creation
	//POSITION pos = pStudy->m_pSeriesList->GetHeadPosition();
	//int nIndex = 0;
	//while (!pProgDlg->m_bInitialized)
	//{
	//	Sleep(50);
	//}
	//CBindTransferStatus bindtransferstatus;
	//bindtransferstatus.SetDownloadProgDlgPointer(pProgDlg);
	//pProgDlg->SetFileStatus(nIndex, pStudy->m_StudyContent.m_nImageCount);
	//pProgDlg->SetFileRange(nIndex, pStudy->m_StudyContent.m_nImageCount);
	//pProgDlg->SetFilePos(nIndex);

	//if (pStudy != NULL && pProgDlg != NULL)
	//{
	//	while (pos)
	//	{
	//		CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(pos);
	//		if (pSeries != NULL)
	//		{
	//			POSITION posIM = NULL;
	//			posIM = pSeries->m_pImageObjectList->GetHeadPosition();
	//			while (posIM)
	//			{
	//				CImageObject* pIO = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posIM);
	//				if (pIO != NULL)
	//				{
	//					if (pBox->m_pUserProfile->m_ND.m_bDefaultSmallImageDownWeb == TRUE)
	//					{
	//						CString strFilename;
	//						strFilename = pIO->m_ObjectContent.m_strFilename;
	//						strFilename.MakeUpper();
	//						if (strFilename.Find(L"THUMB") < 0)
	//						{
	//							pIO->m_ObjectContent.m_strFilename += L".thumb";
	//						}
	//					}

	//					//if (pIO->m_ObjectContent.m_strWebAddr.IsEmpty())
	//					{
	//						strVirtualDirectory = pLoader->m_vVolPointer[pIO->m_ObjectContent.m_nVolCode - 1]->m_strVolVirtualDirectory;
	//						strWebDown =
	//							L"http://"
	//							+ pBox->m_pUserProfile->m_strWebServerIP
	//							+ L":"
	//							+ pBox->m_pUserProfile->m_strWebServerPort
	//							+ L"/" + strVirtualDirectory + L"/"
	//							+ pIO->m_ObjectContent.m_strObjectPath
	//							+ pIO->m_ObjectContent.m_strFilename;

	//						strWebDown.Replace(L"\\", L"/");

	//						pIO->m_ObjectContent.m_strWebAddr = strWebDown;
	//						pIO->m_ObjectContent.m_strLocalFile = pBox->m_pUserProfile->m_ND.m_strDownloadFolder + "\\"
	//							+ pIO->m_ObjectContent.m_strObjectPath;

	//						MakeAllDirectory(pIO->m_ObjectContent.m_strLocalFile);
	//					}

	//					if (_waccess(pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 00) != 0) // not exist
	//					{
	//						//hr = URLDownloadToFile(NULL, pIO->m_ObjectContent.m_strWebAddr, pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 0, &pLoader->bindtransferstatus);
	//						hr = URLDownloadToFile(NULL, pIO->m_ObjectContent.m_strWebAddr, pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 0, &bindtransferstatus);
	//					}

	//					pIO->m_ObjectContent.m_strFullPath = pIO->m_ObjectContent.m_strLocalFile;
	//					pProgDlg->SetFilePos(++nIndex);
	//					pProgDlg->SetFileStatus(nIndex, pStudy->m_StudyContent.m_nImageCount);
	//				}
	//				if (pProgDlg->m_bStop == TRUE)
	//				{
	//					((CArgPack*)pArgument)->m_bStop = TRUE;
	//					pProgDlg->PostMessageW(WM_CLOSE, 0, 0);
	//					Sleep(500);
	//					//delete pArgument;
	//					//pArgument = NULL;
	//					return 1;
	//				}
	//			}
	//		}
	//	}
	//	//pProgDlg->DestroyWindow();
	//	//pProgDlg->OnOK();
	//	//pProgDlg->SendMessage(WM_CLOSE, 0, 0);
	//	pProgDlg->PostMessageW(WM_CLOSE, 0, 0);

	//	//pProgDlg->EndDialog(IDOK);
	//	Sleep(500);
	//	delete pArgument;
	//	pArgument = NULL;
	//	return 1;
	//}
	return 1;
}

UINT WINAPI DownloadSeriesFromWeb(void* pArgument)
{
	//CUniDataBox* pBox = NULL;
	//pBox = CUniDataBox::GetInstance();
	//CString strWebDown, strVirtualDirectory;

	//CStudy* pStudy = ((CArgPack*)pArgument)->m_pStudy;
	//CSeries* pSeries = ((CArgPack*)pArgument)->m_pSeries;
	//CExamLoader* pLoader = ((CArgPack*)pArgument)->m_pExamLoader;
	//CDownloadProgDlg* pProgDlg = ((CArgPack*)pArgument)->m_pProgressDlg;
	//BOOL bOnlyFirst = ((CArgPack*)pArgument)->m_bOnlyFirst;
	//HRESULT hr(FACILITY_NULL);

	//// Path creation

	//int nIndex = 0;
	////	while (!pProgDlg->m_bInitialized)
	//{
	//	//		Sleep(50);
	//}
	////	pProgDlg->SetFilePos(nIndex);
	////	pProgDlg->SetFileStatus(nIndex, pSeries->m_SeriesContent.m_nImageCount);
	//if (pSeries != NULL && pProgDlg != NULL)
	//{
	//	POSITION posIM = NULL;
	//	posIM = pSeries->m_pImageObjectList->GetHeadPosition();
	//	while (posIM)
	//	{
	//		CImageObject* pIO = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posIM);
	//		if (pIO != NULL)
	//		{
	//			//pIO->m_pFontDemographic = ((CArgPack*)pArgument)->m_pFontDemographic;
	//			//pIO->m_pFontImagePos = ((CArgPack*)pArgument)->m_pFontImagePos;
	//			//pIO->m_pFontRuler = ((CArgPack*)pArgument)->m_pFontRuler;
	//			if (pIO->m_ObjectContent.m_strWebAddr.IsEmpty())
	//			{
	//				if (pIO->m_ObjectContent.m_nVolCode - 1 > -1)
	//					strVirtualDirectory = pLoader->m_vVolPointer[pIO->m_ObjectContent.m_nVolCode - 1]->m_strVolVirtualDirectory;
	//				else
	//					return 0;
	//				strWebDown =
	//					L"http://"
	//					+ pBox->m_pUserProfile->m_strWebServerIP
	//					+ L":"
	//					+ pBox->m_pUserProfile->m_strWebServerPort
	//					+ L"/" + strVirtualDirectory + L"/"
	//					+ pIO->m_ObjectContent.m_strObjectPath
	//					+ pIO->m_ObjectContent.m_strFilename;

	//				strWebDown.Replace(L"\\", L"/");

	//				pIO->m_ObjectContent.m_strWebAddr = strWebDown;
	//				pIO->m_ObjectContent.m_strLocalFile = pBox->m_pUserProfile->m_ND.m_strDownloadFolder + "\\"
	//					+ pIO->m_ObjectContent.m_strObjectPath;

	//				MakeAllDirectory(pIO->m_ObjectContent.m_strLocalFile);
	//			}

	//			if (_waccess(pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename + L".thumb", 00) != 0) // not exist
	//			{
	//				hr = URLDownloadToFile(NULL, pIO->m_ObjectContent.m_strWebAddr + L".thumb", pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename + L".thumb", 0, &pLoader->bindtransferstatus);
	//			}
	//			pIO->m_ObjectContent.m_strFullPath = pIO->m_ObjectContent.m_strLocalFile;
	//			//				pProgDlg->SetFilePos(++nIndex);
	//			//				pProgDlg->SetFileStatus(nIndex, pSeries->m_SeriesContent.m_nImageCount);
	//		}
	//		if (bOnlyFirst == TRUE)
	//		{
	//			break;
	//		}
	//	}
	//}

	//LoadSelectedPreviewSeries(pArgument);

	return 1;
}

UINT WINAPI DownloadImageFromWeb(void* pArgument)
{
	//CUniDataBox* pBox = NULL;
	//pBox = CUniDataBox::GetInstance();
	//CString strWebDown, strVirtualDirectory;

	//CImageObject* pIO = ((CArgPack*)pArgument)->m_pIO;
	//CExamLoader* pLoader = ((CArgPack*)pArgument)->m_pExamLoader;
	//BOOL bThumb = ((CArgPack*)pArgument)->m_bThumb;
	//HRESULT hr(FACILITY_NULL);

	//int nCount = pLoader->m_vVolPointer.size();
	//for (int i = 0; i < nCount; i++)
	//{
	//	TRACE(L"[%d] %s : %s\n", i, pLoader->m_vVolPointer[i]->m_strVolCode, pLoader->m_vVolPointer[i]->m_strVolVirtualDirectory);
	//}

	//if (pIO != NULL)
	//{
	//	if (pIO->m_ObjectContent.m_strWebAddr.IsEmpty())
	//	{
	//		if (pIO->m_ObjectContent.m_nVolCode - 1 > -1)
	//			strVirtualDirectory = pLoader->m_vVolPointer[pIO->m_ObjectContent.m_nVolCode - 1]->m_strVolVirtualDirectory;
	//		else
	//			return 0;
	//		if (bThumb == TRUE)
	//		{
	//			strWebDown =
	//				L"http://"
	//				+ pBox->m_pUserProfile->m_strWebServerIP
	//				+ L":"
	//				+ pBox->m_pUserProfile->m_strWebServerPort
	//				+ L"/" + strVirtualDirectory + L"/"
	//				+ pIO->m_ObjectContent.m_strObjectPath
	//				+ pIO->m_ObjectContent.m_strFilename + L".thumb";
	//		}
	//		else
	//		{
	//			strWebDown =
	//				L"http://"
	//				+ pBox->m_pUserProfile->m_strWebServerIP
	//				+ L":"
	//				+ pBox->m_pUserProfile->m_strWebServerPort
	//				+ L"/" + strVirtualDirectory + L"/"
	//				+ pIO->m_ObjectContent.m_strObjectPath
	//				+ pIO->m_ObjectContent.m_strFilename;
	//		}
	//		strWebDown.Replace(L"\\", L"/");

	//		pIO->m_ObjectContent.m_strWebAddr = strWebDown;
	//		pIO->m_ObjectContent.m_strLocalFile = pBox->m_pUserProfile->m_ND.m_strDownloadFolder + "\\"
	//			+ pIO->m_ObjectContent.m_strObjectPath;

	//		MakeAllDirectory(pIO->m_ObjectContent.m_strLocalFile);
	//	}
	//	if (bThumb == TRUE)
	//	{
	//		if (_waccess(pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 00) != 0) // not exist
	//		{
	//			hr = URLDownloadToFile(NULL, pIO->m_ObjectContent.m_strWebAddr, pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename + L".thumb", 0, &pLoader->bindtransferstatus);
	//		}
	//	}
	//	else
	//	{
	//		if (_waccess(pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 00) != 0) // not exist
	//		{
	//			hr = URLDownloadToFile(NULL, pIO->m_ObjectContent.m_strWebAddr, pIO->m_ObjectContent.m_strLocalFile + pIO->m_ObjectContent.m_strFilename, 0, &pLoader->bindtransferstatus);
	//		}
	//	}

	//	pIO->m_ObjectContent.m_strFullPath = pIO->m_ObjectContent.m_strLocalFile;
	//}
	//delete pArgument;

	return 1;
}

BOOL MakeAllDirectory(CString strFullPath)
{
	CString strRoot, strPath, strTemp;
	CStringArray strArrayEach;

	strFullPath.TrimRight(_T("\\"));
	strRoot = strFullPath.Left(3);
	strPath = strFullPath.Right(strFullPath.GetLength() - 3);
	strPath += _T("\\");
	try {
		do
		{
			strTemp = strPath.Right(strPath.GetLength() - strPath.Find(_T("\\"), 0) - 1);
			strArrayEach.Add(strPath.Left(strPath.Find(_T("\\"), 0)));
			strPath = strTemp;
		} while (strPath.GetLength() > 0);

		strPath = strRoot;
		for (int i = 0; i < strArrayEach.GetSize(); i++)
		{
			strPath += strArrayEach.GetAt(i) + _T("\\");
			if (_tmkdir(strPath) != 0)
			{
				DWORD nErr = 0;
				nErr = GetLastError();
				if (nErr == ERROR_ALREADY_EXISTS)
				{
					// 마지막으로 만들려는 폴더가 존재하면 Return false.
					if (i + 1 == strArrayEach.GetSize())
					{
						return FALSE;
					}
					;// 존재하면 다음 루틴으로 간다.
				}
				else if (nErr == ERROR_INVALID_NAME)
				{
					AfxThrowUserException();
				}
				else if (nErr == ERROR_PATH_NOT_FOUND)
				{
					AfxThrowUserException();
				}
				else
				{
					AfxThrowUserException();
				}
			}
		}
	}
	catch (...)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL CExamLoader::BuildStudy(CStudyManager* pStudyM, CString strFilePath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pStudyM != NULL && strFilePath.GetLength() > 0)
	{
		CGeneralDcmInfo* pGeneralDcmInfo = NULL;
		CUniDcmHeader DcmHeader;
		pGeneralDcmInfo = new CGeneralDcmInfo;
		DcmHeader.GetGeneralHeaderInfo(strFilePath, pGeneralDcmInfo);
		CStudy* pStudy = pStudyM->GetStudy(pGeneralDcmInfo->m_strStudyInstanceUID);
		if (pStudy == NULL)
		{
			pStudy = new CStudy;
			pStudy->Initialize();
			pStudy->m_StudyContent.m_nStudyKey = 1000000000 + (++pBox->m_nIndexStudyOpenKey);
			pStudy->m_StudyContent.m_strPatientID = pGeneralDcmInfo->m_strPatientID;
			pStudy->m_StudyContent.m_strPatientName = pGeneralDcmInfo->m_strPatientName;
			pStudy->m_StudyContent.m_strPatientSex = pGeneralDcmInfo->m_strSex;
			pStudy->m_StudyContent.m_strPatientBirthDate = pGeneralDcmInfo->m_strPatientBirthDate;
			pStudy->m_StudyContent.m_strPatientAge = pGeneralDcmInfo->m_strAge;
			pStudy->m_StudyContent.m_strModality = pGeneralDcmInfo->m_strModality;
			pStudy->m_StudyContent.m_strBodyPart = pGeneralDcmInfo->m_strBodypartExamined;
			pStudy->m_StudyContent.m_strStudyInstanceUID = pGeneralDcmInfo->m_strStudyInstanceUID;
			pStudy->m_StudyContent.m_strAccessNo = pGeneralDcmInfo->m_strAccessionNo;
			pStudy->m_StudyContent.m_strStudyDesc = pGeneralDcmInfo->m_strStudyDescription;
			pStudy->m_StudyContent.m_strStudyDttm = pGeneralDcmInfo->m_strStudyDate + pGeneralDcmInfo->m_strStudyTime;
			pStudy->m_StudyContent.m_nImageCount++;
			pStudy->m_StudyContent.m_nSeriesCount++;
			pStudy->m_StudyContent.m_nStudyLevel = 200;

			BuildSeries(pStudy, strFilePath, pGeneralDcmInfo);

			pStudyM->AddStudy(pStudy);
			return TRUE;
		}
		else
		{
			pStudy->m_StudyContent.m_nImageCount++;
			//pStudy->m_StudyContent.m_nStudyLevel = 200;
			if (BuildSeries(pStudy, strFilePath, pGeneralDcmInfo) == TRUE)
			{
				pStudy->m_StudyContent.m_nSeriesCount++;
			}
		}

	}
	return TRUE;
}

BOOL CExamLoader::BuildSeries(CStudy* pStudy, CString strFilePath, CGeneralDcmInfo* pGeneralDcmInfo)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pStudy != NULL && pGeneralDcmInfo != NULL)
	{
		CSeries* pSeries = pStudy->GetSeries(pGeneralDcmInfo->m_strSeriesInstanceUID);
		if (pSeries == NULL) // new
		{
			pSeries = new CSeries;
			pSeries->Initialize();
			pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
			pSeries->m_SeriesContent.m_nSeriesKey = 1500000000 + (++pBox->m_nIndexStudyOpenKey);
			pSeries->m_SeriesContent.m_strSeriesInstanceUID = pGeneralDcmInfo->m_strSeriesInstanceUID;
			pSeries->m_SeriesContent.m_strSeriesDttm = pGeneralDcmInfo->m_strSeriesDate + pGeneralDcmInfo->m_strSeriesTime;
			pSeries->m_SeriesContent.m_strSeriesDesc = pGeneralDcmInfo->m_strSeriesDescription;
			pSeries->m_SeriesContent.m_nImageCount++;
			pSeries->m_SeriesContent.m_nSeriesNo = pGeneralDcmInfo->m_uSeriesNumber;
			//pSeries->m_SeriesContent.m_bLoadedFromDCM = TRUE;
			BuildImages(pSeries, strFilePath, pGeneralDcmInfo);
			pStudy->AddSeries(pSeries);
			return TRUE;
		}
		else // exist
		{
			if (BuildImages(pSeries, strFilePath, pGeneralDcmInfo) == TRUE)
			{
				pSeries->m_SeriesContent.m_nImageCount++;
			}
			return FALSE;
		}
	}
	return FALSE;
}

BOOL CExamLoader::BuildImages(CSeries* pSeries, CString strFilePath, CGeneralDcmInfo* pGeneralDcmInfo)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pSeries != NULL && pGeneralDcmInfo != NULL)
	{
		CImageObject* pIO = pSeries->GetImageObject(pGeneralDcmInfo->m_strSOPInstanceUID);
		if (pIO == NULL)
		{
			pIO = new CImageObject;
			pIO->m_ObjectContent.m_nStudyKey = pSeries->m_SeriesContent.m_nStudyKey;
			pIO->m_ObjectContent.m_nObjectKey = 2000000000 + (++pBox->m_nIndexStudyOpenKey);
			pIO->m_ObjectContent.m_strSOPInstanceUID = pGeneralDcmInfo->m_strSOPInstanceUID;
			pIO->m_ObjectContent.m_fPixelSpacingX = pGeneralDcmInfo->m_fRealPixelXSpacing;
			pIO->m_ObjectContent.m_fPixelSpacingY = pGeneralDcmInfo->m_fRealPixelYSpacing;
			pIO->m_ObjectContent.m_fSliceThickness = pGeneralDcmInfo->m_fSliceThickness;
			pIO->m_ObjectContent.m_nBitAllocated = pGeneralDcmInfo->m_nBitsAllocated;
			pIO->m_ObjectContent.m_nBitStored = pGeneralDcmInfo->m_nBitsStored;
			pIO->m_ObjectContent.m_nHighBit = pGeneralDcmInfo->m_nHighBit;
			pIO->m_ObjectContent.m_nImageNo = pGeneralDcmInfo->m_uImageNo;
			pIO->m_ObjectContent.m_nNoFrame = pGeneralDcmInfo->m_uNoOfMultiFrame;
			pIO->m_ObjectContent.m_nSamplePerPixel = pGeneralDcmInfo->m_nSamplePerPixel;
			pIO->m_ObjectContent.m_nWindowCenter = pGeneralDcmInfo->m_nWindowCenter;
			pIO->m_ObjectContent.m_nWindowWidth = pGeneralDcmInfo->m_nWindowWidth;
			pIO->m_ObjectContent.m_strFilename = strFilePath.Right(8);
			pIO->m_ObjectContent.m_strFullPath = strFilePath.Left(strFilePath.GetLength() - 8);
			pIO->m_ObjectContent.m_strImageDttm = pGeneralDcmInfo->m_strImageDate + pGeneralDcmInfo->m_strImageTime;
			pIO->m_ObjectContent.m_strImageOrientation = pGeneralDcmInfo->m_strImageOrientationPatient;
			pIO->m_ObjectContent.m_strImagePosition = pGeneralDcmInfo->m_strImagePositionPatient;
			pIO->m_ObjectContent.m_strPhotometricInterpret = pGeneralDcmInfo->m_strPhotoInterp;
			pSeries->AddImageObject(pIO);
			return TRUE;
		}
		else // added image. Do not need to add.
		{
			return FALSE;
		}
	}
	return FALSE;
}


void CExamLoader::CreateThumbnail(CString strDest)
{
	CStringA str;
	DcmFileFormat fileformat;
	str = strDest; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;
	double dWidth = 0.0, dCenter = 0.0;
	CUniImage* pUniImage = new CUniImage;
	DicomImage* pDcmImage = new DicomImage(filename);

	if (pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("%s, Error : %d"), strDest, pDcmImage->getStatus());
		if (pUniImage != NULL)
		{
			pUniImage->DeleteImage();
			delete pUniImage;
		}
		if (pDcmImage != NULL)
		{
			delete pDcmImage;
		}
		//AfxMessageBox(str);
		return;
	}
	pDcmImage->getWindow(dCenter, dWidth);
	pDcmImage->setWindow(dCenter, dWidth);
	pDcmImage->showOverlay(0, EMO_Default); // show all overlay
	void* pData = NULL;
	int nWidth = 0, nHeight = 0, nLength = 0;


	pUniImage->CreateImage();
	pUniImage->m_nFrameCount = pDcmImage->getFrameCount();
	if (dCenter == 0 && dWidth == 0)
	{
		double center = 0, width = 0;
		pDcmImage->setMinMaxWindow();
		pDcmImage->getWindow(dCenter, dWidth);
	}
	pUniImage->m_nWLevel = dCenter;
	pUniImage->m_nWWidth = dWidth;
	pUniImage->m_nWLevelOriginal = dCenter;
	pUniImage->m_nWWidthOriginal = dWidth;

	imgdes* pImgDes = pUniImage->GetImageDes();

	nWidth = pDcmImage->getWidth();
	nHeight = pDcmImage->getHeight();

	pUniImage->m_nOriWidth = nWidth;
	pUniImage->m_nOriHeight = nHeight;
	pUniImage->m_pDcmImage = pDcmImage;

	if (pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight) > 0)
	{
		CString strDirectory;
		strDirectory = strDest.Left(strDest.GetLength() - 3);
		strDirectory += L"jpg";
		ResizeImageByInterp(pUniImage->m_pImageDes);
		savejpg(strDirectory, pUniImage->m_pImageDes, 30);
	}
	if (pUniImage != NULL)
	{
		pUniImage->DeleteImage();
		delete pUniImage;
	}
	if (pDcmImage != NULL)
	{
		delete pDcmImage;
	}
}

void CExamLoader::ResizeImageByInterp(imgdes *image)
{
	imgdes timage;
	int dx, dy, rcode, pct = 20; // 50% reduction
	int mode = RESIZEBILINEAR; // Bilinear interpolation

							   // Allocate space for the new DIB
	dx = (int)(((long)(image->endx - image->stx + 1)) * pct / 100);
	dy = (int)(((long)(image->endy - image->sty + 1)) * pct / 100);

	if ((rcode = allocimage(&timage, dx, dy,
		image->bmh->biBitCount)) == NO_ERROR) {
		// Resize Image into timage
		if ((rcode = resizeex(image, &timage, mode)) == NO_ERROR) {
			// Success, free source image
			freeimage(image);
			// Assign timage to image
			copyimgdes(&timage, image);
		}
		else // Error in resizing image, release timage memory
			freeimage(&timage);
	}
}