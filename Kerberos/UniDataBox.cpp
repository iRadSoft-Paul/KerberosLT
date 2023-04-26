#include "stdafx.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "definition.h"
#include "Study.h"
#include "StudyManager.h"
#include "OrderManager.h"
#include "Patient.h"
#include "DemographicManager.h"
#include "DetectorManager.h"
#include "UniDcmPsPrt.h"
#include "MsgBox.h"
#include "resource.h"
#include "IEnhanceFilter.h"
#include "IGridFilter.h"
#include "DHAD.h"
#include "StitchingManager.h"
#include "DRYDXD.h"
#include "DFutuRayDXD.h"
CUniDataBox* CUniDataBox::m_pInstance = NULL;
UINT WINAPI InitializeTimeConsuming(void* pArgument);

CUniDataBox::CUniDataBox()
{
	m_StrTbType = LANG_KOREAN;
	m_pExamList = NULL;
	m_pMWL = NULL;
	m_pEditLeft = NULL;
	m_pEditRight = NULL;
	m_pActiveExamList = NULL;
	m_pOrderList = NULL;
	m_pUserProfile = NULL;
	m_pSystemProfile = NULL;
	m_strCountryCode = L"410";
	m_strOrgCode = L"10008";
	m_strModality = L"DX";
	m_nIndexStudyKey = 1;
	m_nIndexSeriesKey = 1;
	m_nIndexObjectKey = 1;
	m_nIndexImageKey = 1;
	m_nIndexStudyOpenKey = 0;
	m_pDummyPatient = NULL;
	m_pDummyStudy = NULL;
	m_pDetectorManager = NULL;
	m_pActivePatientList = NULL;
	m_pDemographicManager = NULL;
	m_DcmPrint = NULL;
	m_pDetProfile = NULL;
	m_pCurDetector = NULL;
	m_pProcedureList = NULL;
	m_pGridFilter = NULL;
	m_nDemoSaveLimit = 3000;
	m_nDetectorStatusInterval = 3000;
	m_bStopDetectorStatusCheck = FALSE;
	m_bStandAlone = FALSE;
	m_bBatteryAlarm = TRUE;
	m_pGridUnitManager = NULL;
	m_bMultiOpenMWL = FALSE;
	m_pHADManager = NULL;
	m_bLGDXDStart = FALSE;
	m_pStMan = NULL;
	m_pRyManager = NULL;
	m_pFRDManager = NULL;
	//m_pEnhanceFilter = NULL;
}


CUniDataBox::~CUniDataBox()
{
	Clean();
}

void CUniDataBox::Initialize()
{
	m_pExamList = new CStudyManager;
	m_pMWL = new CStudyManager;
	m_pEditLeft = new CStudyManager;
	m_pEditRight = new CStudyManager;
	m_pActiveExamList = new CStudyManager;
	m_pOrderList = new COrderManager;
	m_pUserProfile = new CUserProfile;
	m_pSystemProfile = new CSystemProfile;
	m_pDetProfile = new CDetectorProfile;
	m_pActivePatientList = new CPatientManager; // do not need initialize.
	m_pDemographicManager = new CDemographicManager;
	m_pDetectorManager = new CDetectorManager;
	m_DcmPrint = new CUniDcmPsPrt;
	m_pProcedureList = new CProcedureManager;
	m_pGridFilter = new CIGridFilterManager;
	m_pGridUnitManager = new CIGridUnitManager;
	m_pHADManager = new CDHADManager;
	m_pStMan = new CStitchingManager;
	m_pRyManager = new CDRYManager;
	m_pFRDManager = new CDFutuRayManager;
	//m_pEnhanceFilter = new CIEnhanceFilter;

	m_pExamList->Initialize();
	m_pMWL->Initialize();
	m_pEditLeft->Initialize();
	m_pEditRight->Initialize();
	m_pActiveExamList->Initialize();
	m_pOrderList->Initialize();
	m_pDemographicManager->Initialize();
	m_DcmPrint->Initialize();
	m_pProcedureList->Initialize();
	m_pGridFilter->Initialize();
	m_pStMan->Initialize();
	m_pFRDManager->Initialize();
	//m_pEnhanceFilter->Initialize();

	UINT dwThreadID = 0;
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, InitializeTimeConsuming, (void*)m_pGridUnitManager, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}

	m_bEchoStorageResult = FALSE;
	m_bEchoWorklistResult = FALSE;
}

UINT WINAPI InitializeTimeConsuming(void* pArgument)
{
	CIGridUnitManager* pUnitM = (CIGridUnitManager*)pArgument;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pUnitM != NULL)
	{
		for (int i = 0; i < 5; i++)
		{
			if (pBox->m_pDetectorManager->m_bLoadSetting == TRUE)
			{
				break;
			}
			Sleep(500);
		}
		auto pDec = pBox->m_pDetectorManager->GetDetector(0);
		int nHeight = _tstoi(pDec->m_strRow);
		int nWidth = _tstoi(pDec->m_strCol);
		int nMove = ((nWidth / 2) - 40);
		pUnitM->Initialize(nWidth, nHeight);
	}
	return 0;
}

void CUniDataBox::Clean()
{
	if (m_pExamList)
	{
		m_pExamList->Clean();
		delete m_pExamList;
	}
	if (m_pMWL)
	{
		m_pMWL->Clean();
		delete m_pMWL;
	}
	if (m_pEditLeft)
	{
		m_pEditLeft->Clean();
		delete m_pEditLeft;
	}
	if (m_pEditRight)
	{
		m_pEditRight->Clean();
		delete m_pEditRight;
	}
	if (m_pActiveExamList)
	{
		m_pActiveExamList->Clean();
		delete m_pActiveExamList;
	}
	if (m_pOrderList)
	{
		m_pOrderList->Clean();
		delete m_pOrderList;
	}
	if (m_pUserProfile)
	{
		m_pUserProfile->Clean();
		delete m_pUserProfile;
	}
	if (m_pSystemProfile)
	{
		m_pSystemProfile->Clean();
		delete m_pSystemProfile;
	}
	if (m_pDetProfile)
	{
		m_pDetProfile->Clean();
		delete m_pDetProfile;
	}
	if (m_pActivePatientList)
	{
		m_pActivePatientList->Clean();
		delete m_pActivePatientList;
	}
	if (m_pDummyStudy)
	{
		m_pDummyStudy->Clean();
		delete m_pDummyStudy;
	}
	if (m_pDummyPatient)
	{
		m_pDummyPatient->Clean();
		delete m_pDummyPatient;
	}
	if (m_pDemographicManager)
	{
		m_pDemographicManager->Clean();
		delete m_pDemographicManager;
	}
	if (m_pDetectorManager)
	{
		m_pDetectorManager->Clean();
		delete m_pDetectorManager;
	}
	if (m_DcmPrint)
	{
		m_DcmPrint->Clean();
		delete m_DcmPrint;
	}
	if (m_pProcedureList)
	{
		m_pProcedureList->Clean();
		delete m_pProcedureList;
	}
	if (m_pGridFilter)
	{
		m_pGridFilter->Clean();
		delete m_pGridFilter;
	}
	if (m_pGridUnitManager)
	{
		m_pGridUnitManager->Clean();
		delete m_pGridUnitManager;
	}
	if (m_pHADManager)
	{
		//m_pHADManager->
			delete m_pHADManager;
	}
	if (m_pStMan)
	{
		m_pStMan->Clean();
		delete m_pStMan;
	}
	if (m_pRyManager)
	{
		//m_pHADManager->
		delete m_pRyManager;
	}
	if (m_pFRDManager)
	{
		delete m_pFRDManager;
	}
	//if (m_pEnhanceFilter)
	//{
	//	m_pEnhanceFilter->Clean();
	//	delete m_pEnhanceFilter;
	//}
}
CUniDataBox* CUniDataBox::CreateInstance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CUniDataBox;
		return m_pInstance;
	}
	return m_pInstance;
}

CUniDataBox* CUniDataBox::GetInstance()
{
	if (m_pInstance != NULL)
	{
		return m_pInstance;
	}
	return NULL;
}

CString CUniDataBox::LS(int nStrID)
{
	CString str;
	str.LoadStringW(NULL, nStrID, m_StrTbType);
	return str;
}


CStudyManager* CUniDataBox::GetExamList(int nType) // define EXAM_LIST and EXAM_HISTORY
{
	if (nType == EXAM)
	{
		if (m_pExamList != NULL) return m_pExamList;
	}
	if (nType == MWL)
	{
		if (m_pMWL != NULL) return m_pMWL;
	}
	if (nType == EDITL)
	{
		if (m_pEditLeft != NULL) return m_pEditLeft;
	}
	if (nType == EDITR)
	{
		if (m_pEditRight != NULL) return m_pEditRight;
	}
	if (nType == ACT)
	{
		if (m_pActiveExamList != NULL) return m_pActiveExamList;
	}
	return NULL;
}

COrderManager* CUniDataBox::GetOrderList(int nType)
{
	if (nType == ORDER)
	{
		if (m_pOrderList != NULL) return m_pOrderList;
	}
	else
		return NULL;
}
CPatientManager* CUniDataBox::GetPatientList(int nType)
{
	if (nType == PAT_TYPE::PACT)
	{
		if (m_pActivePatientList != NULL)
			return m_pActivePatientList;
	}
}

CString CUniDataBox::GenStudyInstanceUID()
{
	CString strStudyInstanceUID, strPrefix, strPostfix, strCountryOrgCode;
	// prefix: 1.2.xxx.xxxxxx.
	// postfix: yyyymmddhhmmss.srand(currenttime)
	int nRand1, nRand2;
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();

	srand(GetTickCount());
	nRand1 = rand();

	Sleep(200);

	srand(GetTickCount());
	nRand2 = rand();
	
	strPrefix = L"1.2." + m_strCountryCode + L"." + m_strOrgCode +L".";
	strPostfix.Format(L"%d.%04d%02d%02d%02d%02d%02d.%d", nRand1, dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond(), nRand2);
	
	strStudyInstanceUID = strPrefix + strPostfix;

	return strStudyInstanceUID;
}

CString CUniDataBox::GenSeriesInstanceUID(CString strStudyInstanceUID)
{
	CString strSeriesInstanceUID, strPrefix, strPostfix, strLog;
	
	Sleep(10);

	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	srand(GetTickCount());

	//strPrefix = strStudyInstanceUID + L".";
	strPrefix = GenStudyInstanceUID() + L".";
	strPostfix.Format(L"%d", rand());
	strLog.Format(L"[GenSeriesInstanceUID] strPostFix : %s\n", strPostfix);
	UniTrace(strLog);
	///strPostfix = L"9";
	//strPostfix.Format(L"%d", 9);

	strSeriesInstanceUID = strPrefix + strPostfix;
	
	if (strSeriesInstanceUID.GetLength() > 54)
	{
		UniTrace(L"Generated Series Instance UID is longer than 54 %s", strSeriesInstanceUID);
		strSeriesInstanceUID = strSeriesInstanceUID.Left(54);
		strSeriesInstanceUID = strSeriesInstanceUID.TrimRight('.');
	}

	return strSeriesInstanceUID;
}

CString CUniDataBox::GenSOPInstanceUID(CString strSeriesInstanceUID, int nIndex)
{
	CString strSOPInstanceUID, strPrefix, strPostfix, strLog;

	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	
	Sleep(10);
	srand(GetTickCount());

	strPrefix = strSeriesInstanceUID + L".";
	if (nIndex > -1)
	{
		strPostfix.Format(L"%d.%d", rand(), nIndex + 1);
	}
	else
	{
		strPostfix.Format(L"%d.%d", rand(), 1);
	}

	strLog.Format(L"[GenSOPInstanceUID] strPostFix : %s", strPostfix);
	UniTrace(strLog);

	strSOPInstanceUID = strPrefix + strPostfix;

	if (strSOPInstanceUID.GetLength() > 64)
	{
		UniTrace(L"Generated SOP Instance UID is longer than 64 %s", strSOPInstanceUID);
		strSOPInstanceUID = strSOPInstanceUID.Left(64);
		strSOPInstanceUID = strSOPInstanceUID.TrimRight('.');
	}
	return strSOPInstanceUID;
}


int CUniDataBox::GetCurTool()
{
	return m_nToolType;
}

void CUniDataBox::SetTool(int nToolType)
{
	m_nToolType = nToolType;
}

CString CUniDataBox::CalAge(CString strBirthdate, int nYearStandForChild)
{
	CString strAge;
	if (strBirthdate.GetLength() == 8)
	{
		int nYear = 0, nMon = 0, nDay = 0, nYearC = 0, nMonC = 0, nDayC = 0, nAge = 0, nMonAdd = 0;

		nYear = _tstoi(strBirthdate.Left(4));
		nMon = _tstoi(strBirthdate.Mid(4, 2));
		nDay = _tstoi(strBirthdate.Right(2));

		COleDateTime Datetime;

		Datetime = COleDateTime::GetCurrentTime();

		nYearC = Datetime.GetYear();
		nMonC = Datetime.GetMonth();
		nDayC = Datetime.GetDay();

		nAge = nYearC - nYear;
		if (nMonC - nMon < 0) // not yet nAge
		{
			nAge -= 1; 
			nMonAdd = nAge * 12 + nMon;
		}
		else if (nMonC - nMon == 0)
		{
			if (nDayC - nDay < 0)
			{
				nAge -= 1; 
				nMonAdd = nAge * 12;
			}
		}
		else if (nMonC - nMon > 0)
		{
			nMonAdd = (nAge * 12) + (nMonC - nMon);
		}
		if (nYearStandForChild < 0)
		{
			if (nAge > -1)
			{
				strAge.Format(L"%dY", nAge);
			}
		}
		else
		{
			if(nAge <= nYearStandForChild)
				strAge.Format(L"%dM", nMonAdd);
			else
				strAge.Format(L"%dY", nAge);
		}
	}
	return strAge;
}

BOOL CUniDataBox::RemoveAllDirectoryWrap(CString strPath)
{
	// Delete all directory except strPath directory
	RemoveAllDirectory(strPath, strPath);
	return TRUE;
}

// Delete all file and directory; need to insert same path to 2 parameter.
BOOL CUniDataBox::RemoveAllDirectory(CString strPath, CString strOriginPath)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do {
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					RemoveAllDirectory(strPath2, strOriginPath);
				}
				else
				{
					if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					{
						SetFileAttributes(strPath + _T("\\") + stFindFileBuf.cFileName, FILE_ATTRIBUTE_NORMAL);
					}
					DeleteFile((LPCTSTR)(strPath + _T("\\") + stFindFileBuf.cFileName));
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	if (strPath != strOriginPath) RemoveDirectory(strPath);
	return TRUE;
}

BOOL CUniDataBox::ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	strExtension.MakeLower();

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do {
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString str = strPath + _T("\\") + stFindFileBuf.cFileName;
					if (strExtension == _T("*"))
					{
						strPathArray->Add(str);
					}
					else
					{
						if (AccessFile(str)) // available to read.
						{
							CString strFileExtension = str.Right(4);
							if (strFileExtension.Left(1) == _T("."))
							{
								strFileExtension = strFileExtension.Right(3);
								strFileExtension.MakeLower();
								if (strFileExtension == strExtension)
								{
									strPathArray->Add(str);
								}
							}
							else
							{
								continue;
							}
						}
					}
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

BOOL CUniDataBox::AccessFile(CString strPath) // full path
{
	if (strPath.GetLength())
	{
		HANDLE hFile = NULL;
		hFile = CreateFile(strPath.GetBuffer(0), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return FALSE;
		}
		CloseHandle(hFile);
	}
	return TRUE;
}

BOOL CUniDataBox::CheckAgeStr(CString strAge)
{
	int nLength = 0;
	CString strValidChar, strChar, strMsg;
	strValidChar = L"1234567890YM";

	nLength = strAge.GetLength();
	for (int i = 0; i < nLength; i++)
	{
		strChar = strAge[i];
		if (strValidChar.Find(strChar, 0) < 0)
		{
			CMsgBox dlg;
			strMsg = LS(MSG_AGE_WRONG);
			int nRet = dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);

			return FALSE;
		}
	}
	return TRUE;
}
BOOL CUniDataBox::CheckBDateStr(CString& strBDate)
{
	CString strValidChar, strChar, strTemp, strMsg;
	CMsgBox dlg;
	strMsg = LS(MSG_BDATE_WRONG);
	strValidChar = L"1234567890-. /";
	int nLength = strBDate.GetLength();
	for (int i = 0; i < nLength; i++)
	{
		strChar = strBDate[i];
		if (strValidChar.Find(strChar, 0) < 0)
		{
			int nRet = dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);
			return FALSE;
		}
	}

	if (strBDate.GetLength() == 8 || strBDate.GetLength() == 10) //1980.01.24 (1980-01-24 etc) or 19800124
	{
		if (strBDate.GetLength() == 10)
		{
			strTemp.Format(L"%s%s%s", strBDate.Left(4), strBDate.Mid(5, 2), strBDate.Right(2));
			strBDate = strTemp;
		}
		strTemp = strBDate.Left(4);
		int nYear = _tstoi(strTemp);
		
		if (nYear < 1900)
		{
			dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);
			return FALSE;
		}

		strTemp = strBDate.Mid(4, 2);
		int nMonth = _tstoi(strTemp);

		if (nMonth < 1 || nMonth > 12) 
		{
			dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);
			return FALSE;
		}
		strTemp = strBDate.Right(2);
		int nDay = _tstoi(strTemp);

		if (nDay < 1 || nDay > 31) 
		{
			dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);
			return FALSE;
		}
		return TRUE;
	}
	else
	{
		dlg.MessageBoxW(strMsg, L"Warning", 0, MB_OK, FALSE);
		return FALSE;
	}
	return FALSE;
}

vector<CDetector*> CUniDataBox::GetDetectorInstances(int nManufacturer)
{
	vector<CDetector*> vpDetector;
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();

		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDec = m_pDetectorManager->GetDetector(i);
			if (pDec != NULL)
			{
				if (pDec->GetManufacturerIndex() == nManufacturer)
				{
					vpDetector.push_back(pDec);
				}
			}
		}
	}
	return vpDetector;
}

CDetector* CUniDataBox::GetDetectorInstance(CString strModelName)
{
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();

		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDec = m_pDetectorManager->GetDetector(i);
			if (pDec != NULL)
			{
				if (pDec->m_strDetectorManufacturerModelName == strModelName)
				{
					return pDec;
				}
			}
		}
	}
	return NULL;
}

CDetector* CUniDataBox::GetDetectorInstance(int nIndex)
{
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();

		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDec = m_pDetectorManager->GetDetector(i);
			if (pDec != NULL)
			{
				if (i == nIndex)
				{
					return pDec;
				}
			}
		}
	}
	return NULL;
}
CDetector* CUniDataBox::GetDetectorAlias(CString strAlias)
{
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();

		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDec = m_pDetectorManager->GetDetector(i);
			if (pDec->m_strAlias == strAlias)
			{
					return pDec;
			}
		}
	}
	return NULL;
}
int CUniDataBox::GetRegDetectorSize()
{
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();
		return nSize;
	}
}

BOOL CUniDataBox::AddDetector(CDetector* pDet)
{
	if (m_pDetectorManager != NULL)
	{
		m_pDetectorManager->AddDetector(pDet);
		return TRUE;
	}
}
int CUniDataBox::GetDetectorNum()
{
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();
		return nSize;
	}
}
int CUniDataBox::GetUseDetectorNum()
{
	int nUse = 0;
	if (m_pDetectorManager != NULL)
	{
		int nSize = m_pDetectorManager->GetSize();
		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDet = NULL;
			pDet = m_pDetectorManager->GetDetector(i);
			if (pDet->m_bUse == TRUE)
			{
				nUse++;
			}
		}
	}
	return nUse;
}

CDetector* CUniDataBox::GetCurrentDetector()
{
	if (m_pCurDetector != NULL)
		return m_pCurDetector;
	else
		return NULL;
}

BOOL CUniDataBox::SetCurrentDetector(CDetector* pDet)
{
	if (pDet != NULL)
	{
		m_pCurDetector = pDet;
		return TRUE;
	}
	else
	{
		m_pCurDetector = NULL;
		return FALSE;
	}
}

CProcedureManager* CUniDataBox::GetProcM()
{
	if (m_pProcedureList != NULL)
	{
		return m_pProcedureList;
	}
}

CIEnhanceFilter* CUniDataBox::GetEnFilter(CEnhanceDataSet* en)
{
	if (en != NULL)
	{
		int nSize = m_pUserProfile->m_ID.m_vIEnhance.size();
		for (int i = 0; i < nSize; i++)
		{
			if (m_pUserProfile->m_ID.m_vIEnhance[i]->IsProcExist(en->strProc) == TRUE)
			{
				return (m_pUserProfile->m_ID.m_vIEnhance[i]->ef);
			}
		}
		CString strProc;
		strProc = L"DEFAULT";
		for (int i = 0; i < nSize; i++)
		{
			if (m_pUserProfile->m_ID.m_vIEnhance[i]->IsProcExist(strProc) == TRUE)
			{
				return (m_pUserProfile->m_ID.m_vIEnhance[i]->ef);
			}
		}
	}
	return NULL;
}

BOOL CUniDataBox::AddEnAlias(CString strAlias)
{
	m_vEnAlias.push_back(strAlias);
	return TRUE;
}

BOOL CUniDataBox::DelEnAlias(CString strAlias)
{
	int nCount = m_vEnAlias.size();
	for (int i = 0; i < nCount; i++)
	{
		CString strEnAliasStored = m_vEnAlias[i];
		if (strEnAliasStored == strAlias)
		{
			m_vEnAlias.erase(m_vEnAlias.begin() + i);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CUniDataBox::CheckEnAliasExist(CString strAlias)
{
	int nCount = m_vEnAlias.size();
	for (int i = 0; i < nCount; i++)
	{
		CString strEnAliasStored = m_vEnAlias[i];
		if (strEnAliasStored == strAlias)
		{
			return TRUE;
		}
	}
	return FALSE;
}

int CUniDataBox::GetEnAliasNum()
{
	int nCount = m_vEnAlias.size();
	return nCount;
}

CString CUniDataBox::GetEnAlias(int nIndex)
{
	CString strEnAliasStored = m_vEnAlias[nIndex];
	return strEnAliasStored;
}

void CUniDataBox::ShowMat(Mat& matDisp, double dDivider, char* strTitle)
{
	Mat matShow;

	resize(matDisp, matShow, cv::Size(matDisp.cols / 4, matDisp.rows / 4));
	
	cv::String cvStrTitle(strTitle);

	cv::imshow(cvStrTitle, matShow);

	cv:waitKey(0);

	matShow.release();
}

void CUniDataBox::display16UC1(Mat& src, CStringA strTitle, int nResize)
{
	Mat mag_image, display;

	mag_image = src;

	normalize(mag_image, mag_image, 0, 255, NORM_MINMAX, CV_8UC1);
	//mag_image.convertTo(display, CV_8UC1);

	resize(mag_image, display, Size(mag_image.cols / nResize, mag_image.rows / nResize), 0, 0, INTER_AREA);

	imshow(strTitle.GetBuffer(0), display);


	waitKey(0);
}