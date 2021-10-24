#include "stdafx.h"

#include "Kerberos.h"
#include "UniFBManager.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "UTF8Conv.h"
#include "UniDcmHeader.h"
#include "StudyManager.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "definition.h"
#include <WinBase.h>
#include "Procedure.h"
#include "ProcedureManager.h"
#include "ImageProcessing.h"
#include "ImageProcessingManager.h"
#include "AddUserDlg.h"

extern CString g_strImage;;
extern CRITICAL_SECTION g_CritFBM;
CUniFBManager* CUniFBManager::m_pInstance = NULL;

CUserInfo::CUserInfo()
{
	m_nUserKey = -1;
	m_nGroupKey = -1;
}

CUserInfo::~CUserInfo()
{
}

CUserInfo& CUserInfo::operator = (CUserInfo& u)
{
	if (this == &u) return *this;

	m_nUserKey = u.m_nUserKey;
	m_nGroupKey = u.m_nGroupKey;
	m_strUserID = u.m_strUserID;
	m_strFullName = u.m_strFullName;
	m_strFirstName = u.m_strFirstName;
	m_strMiddleName = u.m_strMiddleName;
	m_strLastName = u.m_strLastName;
	m_strPassword = u.m_strPassword;
	m_strDesc = u.m_strDesc;
	m_strGroup = u.m_strGroup;
	m_strMedicalID = u.m_strMedicalID;
	m_strUserLicense = u.m_strUserLicense;

	return *this;
}
CSystemInfo::CSystemInfo()
{
	m_nSystemKey = -1;
}


CSystemInfo::~CSystemInfo()
{
}

CSystemInfo& CSystemInfo::operator = (CSystemInfo& sys)
{
	if (this == &sys) return *this;

	m_nSystemKey = sys.m_nSystemKey;
	m_strProfile = sys.m_strProfile;
	m_strSystemValue = sys.m_strSystemValue;

	return *this;
}

CUniFBManager::CUniFBManager()
{
}

CUniFBManager::~CUniFBManager()
{
}

CUniFBManager* CUniFBManager::CreateInstance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CUniFBManager;
		return m_pInstance;
	}
	return m_pInstance;
}

CUniFBManager* CUniFBManager::GetInstance()
{
	if (m_pInstance != NULL)
	{
		return m_pInstance;
	}
	return NULL;
}


BOOL CUniFBManager::InitializeDB()
{
	if (m_nProductType == ProductType::Workstation)
	{
		try {
			//m_DB = IBPP::DatabaseFactory("localhost", "C:\\UNELSOFT\\Database\\UNIDB1.FDB", "sysdba", "masterkey"); 
			m_DB = IBPP::DatabaseFactory("", m_strDBFileName.GetBuffer(0), "sysdba", "");
			m_DB->Connect(); // use defualt port no : 3050 which located in firebird.conf
		}
		catch (IBPP::SQLException& e)
		{
			ProcessException(e);
			return FALSE;
		}
	}
	else
	{
		try {
			//m_DB = IBPP::DatabaseFactory("127.0.0.1", "UNIDB1.FDB" , "sysdba", "masterkey");
			//m_DB = IBPP::DatabaseFactory("localhost", "C:\\UNELSOFT\\Database\\UNIDB1.FDB", "sysdba", "masterkey"); 
			if (m_strAlias.IsEmpty())
			{
				m_DB = IBPP::DatabaseFactory(m_strHostAddress.GetBuffer(0), m_strDBFileName.GetBuffer(0), m_strUser.GetBuffer(0), m_strPWD.GetBuffer(), "", "UTF-8", "");
			}
			else
			{
				m_DB = IBPP::DatabaseFactory(m_strHostAddress.GetBuffer(0), m_strAlias.GetBuffer(0), m_strUser.GetBuffer(0), m_strPWD.GetBuffer(), "", "UTF-8", "");
			}

			//m_DB = IBPP::DatabaseFactory(m_strHostAddress.GetBuffer(0), m_strDBFileName.GetBuffer(0), m_strUser.GetBuffer(0), m_strPWD.GetBuffer());
			m_DB->Connect(); // use defualt port no : 3050 which located in firebird.conf
		}
		catch (IBPP::SQLException& e)
		{
			ProcessException(e);
			AfxMessageBox(m_strLastError);
			UniTraceA(e.ErrorMessage());
			return FALSE;
		}
	}
	return TRUE;
}
CString CUniFBManager::SetStoragePath(CString strVolumeCode, CString strPath)
{
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();

	CString strCurPath;
	strCurPath = CheckStoragePath(strVolumeCode, &tr);
	//if (strCurPath.GetLength() > 0)
	//{
	//	return strCurPath;
	//}
	//else // update volume location.
	{
		if (UpdateStoragePath(strVolumeCode, strPath) == TRUE)
		{
			return strPath;
		}
		else
		{
			return L"";
		}
	}
}
BOOL CUniFBManager::UpdateStoragePath(CString strVolumeCode, CString strPath)
{
	CStringA strQueryA, strVolumeCodeA, strPathA;
	int nReturn = -1;
	strVolumeCodeA = strVolumeCode; strPathA = strPath;
	strQueryA.Format("update volume set volume_location = '%s' where volume_type = 'M' and volume_code = '%s'", strPathA, strVolumeCodeA);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		EnterCriticalSection(&g_CritFBM);

		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));

		LeaveCriticalSection(&g_CritFBM);
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	tr->Commit();
	return TRUE;
}
BOOL CUniFBManager::ProcessException(IBPP::SQLException& ex)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nErrCode = ex.EngineCode();
	if (nErrCode >= 335544721 && nErrCode <= 335544727)
	{
		CString str;
		str = ex.ErrorMessage();
		AfxMessageBox(str);
		AfxMessageBox(pBox->LS(MSG_DB_001), MB_OK);
	}
	return TRUE;
}

BOOL CUniFBManager::SetDBInfo(CString strHostAddress, CString strAlias, CString strDBFileName/*Full Path*/, CString strUser, CString strPWD,  int nType)
{
	if (nType == 1)
	{
		if ((strHostAddress.IsEmpty() || strUser.IsEmpty() || strPWD.IsEmpty() || (strDBFileName.IsEmpty() && strAlias.IsEmpty())))
		{
			m_strLastError = _T("Error on SetDBInfo : All DB arguments are not filled");
			return FALSE;
		}
	}

	m_strHostAddress = strHostAddress;
	m_strDBFileName = strDBFileName;
	m_strUser = strUser;
	m_strPWD = strPWD;
	m_nProductType = nType;
	m_strAlias = strAlias;

	return TRUE;
}

BOOL CUniFBManager::ConnectLocalDB()
{
	CString strLocalDBPath, strAppPath;
	
	SetProductType(0);
	CKerberosApp* pKbs = static_cast<CKerberosApp*>(AfxGetApp());
	strAppPath = pKbs->GetCurrentDirectoryW();
	strLocalDBPath = strAppPath + L"LocalDB\\DB\\KBDB.FDB";
	SetDBInfo(L"", L"", strLocalDBPath, L"sysdba", L"", 0);
	
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	try
	{
		if (InitializeDB() == TRUE)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}
	catch(IBPP::LogicException& e)
	{
		//ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
}

BOOL CUniFBManager::Login(CString strUserID, CString strPwd)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	BOOL bLogIn = FALSE;

	bLogIn = CheckLogin(strUserID, strPwd);

	if (bLogIn == TRUE)
	{
		pBox->m_strUserID = strUserID;
		pBox->m_strUserPwd = strPwd;
		pBox->m_nUserKey = GetUserKey(strUserID);
		m_strUser = strUserID;

		pBox->m_bLocalDB = TRUE;

		//WriteProfile();
	}
	else
	{
		AfxMessageBox(pBox->LS(MSG_LOGIN_001));
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::CheckLogin(CString strUserID, CString strPassword)
{
	UTF8_CONVERSION_EX;

	int nReturn = -1;
	char UTF8_UserID[128];		ZeroMemory(UTF8_UserID, sizeof(UTF8_UserID));
	char UTF8_Password[96];		ZeroMemory(UTF8_Password, sizeof(UTF8_Password));

	strcpy(UTF8_UserID, T2UTF8_EX(strUserID.GetBufferSetLength(sizeof(UTF8_UserID))));
	strcpy(UTF8_Password, T2UTF8_EX(strPassword.GetBufferSetLength(sizeof(UTF8_Password))));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		EnterCriticalSection(&g_CritFBM);

		tr->Start();
		st->Prepare("execute procedure check_login ?, ?;");
		st->Set(1, UTF8_UserID);
		st->Set(2, UTF8_Password);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			m_nUserKey = GetUserKey(strUserID);
			tr->Commit();
			LeaveCriticalSection(&g_CritFBM);
			return TRUE;
		}
		else
		{
			tr->Rollback();
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
}


__int64 CUniFBManager::GetUserKey(CString strUserID)
{
	// Select
	CString strQuery;
	CStringA strQueryA;

	__int64 user_key = -1;
	strQuery.Format(_T("select user_key from users where user_id = '%s'"), strUserID);
	strQueryA = strQuery;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		EnterCriticalSection(&g_CritFBM);

		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, user_key);
		}
		LeaveCriticalSection(&g_CritFBM);
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		LeaveCriticalSection(&g_CritFBM);
		return -1;
	}
	if (user_key == -1)
	{
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return -1;
	}
	tr->Commit();
	return user_key;
}


BOOL CUniFBManager::RegisterImage(CGeneralDcmInfo* pGenDcmInfo)
{

	// transaction 을 위한 함수를 공유하고 commit 및 rollback을 한번에 할 수 있도록. 추후 수정.
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	CString strLog;
	EnterCriticalSection(&g_CritFBM);
	try
	{
		// patient check
		if (!CheckPatient(pGenDcmInfo->m_strPatientID, &tr))
		{
			if (InsertPatient(pGenDcmInfo, &tr) == FALSE)
			{
				LeaveCriticalSection(&g_CritFBM);
				//strLog.Format(L"Insert Patient Fail. Patient ID is (%s)");
				//g_LogManager.WriteLogEntry(1, strLog);
				return FALSE;
			}
		}

		// study check
		if (!CheckStudy(pGenDcmInfo->m_strStudyInstanceUID, &tr))
		{
			if (InsertStudy(pGenDcmInfo, &tr) == FALSE)
			{
				LeaveCriticalSection(&g_CritFBM);
				//strLog.Format(L"Insert Study Fail. Study Instance UID is (%s)", pGenDcmInfo->m_strStudyInstanceUID);
				//g_LogManager.WriteLogEntry(1, strLog);
				return FALSE;
			}
		}

		// series check
		if (!CheckSeries(pGenDcmInfo->m_strSeriesInstanceUID, &tr))
		{
			if (InsertSeries(pGenDcmInfo, &tr) == FALSE)
			{
				LeaveCriticalSection(&g_CritFBM);
				//strLog.Format(L"Insert Series Fail. Series Instance UID is (%s)", pGenDcmInfo->m_strSeriesInstanceUID);
				//g_LogManager.WriteLogEntry(1, strLog);
				return FALSE;
			}
		}
		else
		{
			if (UpdateSeries(pGenDcmInfo, &tr) == FALSE)
			{
				LeaveCriticalSection(&g_CritFBM);
				return FALSE;
			}

		}

		// image check
		if (!CheckImageObject(pGenDcmInfo->m_strSOPInstanceUID, &tr))
		{
			if (InsertImageObject(pGenDcmInfo, &tr) == FALSE)
			{
				//strLog.Format(L"Insert Image Object Fail. SOP Instance UID is (%s)", pGenDcmInfo->m_strSOPInstanceUID);
				//g_LogManager.WriteLogEntry(1, strLog);
				LeaveCriticalSection(&g_CritFBM);
				return FALSE;
			}
		}
		else
		{
			if (UpdateImageObject(pGenDcmInfo, &tr) == FALSE)
			{
				LeaveCriticalSection(&g_CritFBM);
				return FALSE;
			}
		}
		tr->Commit();
		LeaveCriticalSection(&g_CritFBM);
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}

	return TRUE;
}

BOOL CUniFBManager::CheckPatient(CString strPatientID, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Check Patient : %s", strPatientID);
	UniTrace(strLog);

	// Select
	CString strQuery;
	CStringA strQueryA, strResultA;

	__int64 patient_key = -1;
	int nReturn = -1;

	UTF8_CONVERSION_EX;
	char UTF8_PatientID[32];	ZeroMemory(UTF8_PatientID, sizeof(UTF8_PatientID));
	strcpy(UTF8_PatientID, T2UTF8_EX(strPatientID.GetBufferSetLength(32)));

	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
	try {
		// Trnansaction Start, must.
		//tr->Start();

		st->Prepare("execute procedure check_patient ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_PatientID);

		st->Execute();
		// Return 값이 있을 경우
		//while (st->Fetch()) // fetch 는 selectable procedure or select에 사용
		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			CString strLog;
			strLog.Format(L"Check Patient fail (%s)", strPatientID);
			UniTrace(strLog);
			return FALSE;
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Check Patient: %ld\n", TICK_END - TICK_START);
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check Patient fail (%s) : Error Msg(%s)", strPatientID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::InsertPatient(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Insert Patient : %s", pGenDcmInfo->m_strPatientID);
	UniTrace(strLog);

	int nReturn = 1;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;
	char UTF8_PatientID[32];	ZeroMemory(UTF8_PatientID, sizeof(UTF8_PatientID));
	char UTF8_PatientName[64];	ZeroMemory(UTF8_PatientName, sizeof(UTF8_PatientName));
	char UTF8_Sex[8];			ZeroMemory(UTF8_Sex, sizeof(UTF8_Sex));
	char UTF8_Age[6];			ZeroMemory(UTF8_Age, sizeof(UTF8_Age));

	strcpy(UTF8_PatientID, T2UTF8_EX(pGenDcmInfo->m_strPatientID.GetBufferSetLength(32)));
	strcpy(UTF8_PatientName, T2UTF8_EX(pGenDcmInfo->m_strPatientName.GetBufferSetLength(64)));
	strcpy(UTF8_Sex, T2UTF8_EX(pGenDcmInfo->m_strSex.GetBufferSetLength(8)));
	strcpy(UTF8_Age, T2UTF8_EX(pGenDcmInfo->m_strAge.GetBufferSetLength(6)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
	try {
		// Trnansaction Start, must.
		//tr->Start();

		st->Prepare("execute procedure insert_patient ?, ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_PatientID);
		st->Set(2, UTF8_PatientName);
		st->Set(3, UTF8_Age);
		st->Set(4, UTF8_Sex);
		IBPP::Timestamp ibTimestamp;
		ibTimestamp.Clear();
		if (pGenDcmInfo->m_strPatientBirthDate.GetLength())
		{
			ibTimestamp.SetDate(_tstoi(pGenDcmInfo->m_strPatientBirthDate.Left(4)), _tstoi(pGenDcmInfo->m_strPatientBirthDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strPatientBirthDate.Right(2)));
			st->Set(5, ibTimestamp);
		}
		else
		{
			st->SetNull(5);
		}

		st->Set(6, "");
		st->Set(7, "");
		st->Set(8, "");
		st->Set(9, "");
		st->Set(10, "");
		st->Execute();
		// Return 값이 있을 경우
		//while (st->Fetch()) // fetch 는 selectable procedure or select에 사용
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Patient: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Patient fail (%s)", pGenDcmInfo->m_strPatientID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Patient fail (%s) : Error Msg(%s)", pGenDcmInfo->m_strPatientID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::CheckStudy(CString strStudyInstanceUID, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Check Study : %s", strStudyInstanceUID);
	UniTrace(strLog);

	// Select
	CString strQuery;
	CStringA strQueryA, strResultA;
	char studyInstanceUID[64];  ZeroMemory(studyInstanceUID, 64);
	__int64 study_key = -1;

	strQuery.Format(_T("select study_key from study where study_instance_uid = '%s'"), strStudyInstanceUID.GetBufferSetLength(64));
	strQueryA = strQuery;

	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try {
		//tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, study_key);
		}
		if (study_key == -1)
		{
			CString strLog;
			strLog.Format(L"Check Study fail (%s)", strStudyInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check Study fail Study Instance UId is (%s) : Error Msg (%s)", strStudyInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	DWORD TICK_END = GetTickCount();
	TRACE(L"Check Study: %ld\n", TICK_END - TICK_START);
	return TRUE;
}

BOOL CUniFBManager::InsertStudy(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();
	CString strLog;
	strLog.Format(L"[START] Insert Study : %s", pGenDcmInfo->m_strStudyInstanceUID);
	UniTrace(strLog);

	int nReturn = 0;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;
	char UTF8_PatientID[32];				ZeroMemory(UTF8_PatientID, sizeof(UTF8_PatientID));
	char UTF8_PatientName[64];			ZeroMemory(UTF8_PatientName, sizeof(UTF8_PatientName));
	char UTF8_Age[6];						ZeroMemory(UTF8_Age, sizeof(UTF8_Age));
	char UTF8_Sex[8];						ZeroMemory(UTF8_Sex, sizeof(UTF8_Sex));
	IBPP::Timestamp tsBirthdate;
	char UTF8_StudyInstanceUID[64];	ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	IBPP::Timestamp tsStudydttm;
	char UTF8_AccessNo[32];				ZeroMemory(UTF8_AccessNo, sizeof(UTF8_AccessNo));
	char UTF8_StudyDesc[64];			ZeroMemory(UTF8_StudyDesc, sizeof(UTF8_StudyDesc));
	char UTF8_Modality[16];				ZeroMemory(UTF8_Modality, sizeof(UTF8_Modality));
	char UTF8_Bodypart[32];				ZeroMemory(UTF8_Bodypart, sizeof(UTF8_Bodypart));
	char UTF8_AETitle[16];					ZeroMemory(UTF8_AETitle, sizeof(UTF8_AETitle));
	char UTF8_Institution[32];				ZeroMemory(UTF8_Institution, sizeof(UTF8_Institution));
	char UTF8_ProcedureCode[64];		ZeroMemory(UTF8_ProcedureCode, sizeof(UTF8_ProcedureCode));

	strcpy(UTF8_PatientID, T2UTF8_EX(pGenDcmInfo->m_strPatientID.GetBufferSetLength(32)));
	strcpy(UTF8_PatientName, T2UTF8_EX(pGenDcmInfo->m_strPatientName.GetBufferSetLength(64)));
	strcpy(UTF8_Age, T2UTF8_EX(pGenDcmInfo->m_strAge.GetBufferSetLength(6)));
	strcpy(UTF8_Sex, T2UTF8_EX(pGenDcmInfo->m_strSex.GetBufferSetLength(8)));
	if (pGenDcmInfo->m_strPatientBirthDate.GetLength())
		tsBirthdate.SetDate(_tstoi(pGenDcmInfo->m_strPatientBirthDate.Left(4)), _tstoi(pGenDcmInfo->m_strPatientBirthDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strPatientBirthDate.Right(2)));
	else
		tsBirthdate.SetDate(1900, 1, 1);
	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strStudyInstanceUID.GetBufferSetLength(64)));
	if (pGenDcmInfo->m_strStudyDate.GetLength())
		tsStudydttm.SetDate(_tstoi(pGenDcmInfo->m_strStudyDate.Left(4)), _tstoi(pGenDcmInfo->m_strStudyDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strStudyDate.Right(2)));
	else
		tsStudydttm.SetDate(1900, 1, 1);
	if (pGenDcmInfo->m_strStudyTime.GetLength())
		tsStudydttm.SetTime(_tstoi(pGenDcmInfo->m_strStudyTime.Left(2)), _tstoi(pGenDcmInfo->m_strStudyTime.Mid(3, 2)), _tstoi(pGenDcmInfo->m_strStudyTime.Right(2)));
	strcpy(UTF8_AccessNo, T2UTF8_EX(pGenDcmInfo->m_strAccessionNo.GetBufferSetLength(32)));
	strcpy(UTF8_StudyDesc, T2UTF8_EX(pGenDcmInfo->m_strStudyDescription.GetBufferSetLength(64)));
	strcpy(UTF8_Modality, T2UTF8_EX(pGenDcmInfo->m_strModality.GetBufferSetLength(16)));
	strcpy(UTF8_Bodypart, T2UTF8_EX(pGenDcmInfo->m_strBodypartExamined.GetBufferSetLength(32)));
	strcpy(UTF8_AETitle, T2UTF8_EX(pGenDcmInfo->m_strSourceAETitle.GetBufferSetLength(16)));
	strcpy(UTF8_Institution, T2UTF8_EX(pGenDcmInfo->m_strInstitutionName.GetBufferSetLength(32)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure insert_study ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_PatientID);
		st->Set(2, UTF8_PatientName);
		st->Set(3, UTF8_Age);
		st->Set(4, UTF8_Sex);
		if (tsBirthdate.GetDate() != tsNoDate.GetDate())
		{
			st->Set(5, tsBirthdate);
		}
		else
		{
			st->SetNull(5);
		}
		st->Set(6, UTF8_StudyInstanceUID);
		if (tsStudydttm.GetDate() != tsNoDate.GetDate())
			st->Set(7, tsStudydttm);
		else
			st->SetNull(5);
		st->Set(8, UTF8_AccessNo);
		st->Set(9, UTF8_StudyDesc);
		st->Set(10, UTF8_Modality);
		st->Set(11, UTF8_Bodypart);
		st->Set(12, UTF8_AETitle);
		st->Set(13, UTF8_Institution);
		st->Set(14, UTF8_ProcedureCode);
		st->Set(15, 200);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Study: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();

			CString strLog;
			strLog.Format(L"Insert Study fail (%s)", pGenDcmInfo->m_strStudyInstanceUID);
			UniTrace(strLog);

			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();

		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Study fail Study Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strStudyInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::CheckSeries(CString strSeriesInstanceUID, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Check Series : %s", strSeriesInstanceUID);
	UniTrace(strLog);

	// Select
	CString strQuery;
	CStringA strQueryA, strResultA;
	char seriesInstanceUID[64];  ZeroMemory(seriesInstanceUID, 64);
	__int64 series_key = -1;

	strQuery.Format(_T("select series_key from series where series_instance_uid = '%s'"), strSeriesInstanceUID.GetBufferSetLength(64));
	strQueryA = strQuery;

	try
	{
		//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
		//tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, series_key);
		}
		if (series_key == -1)
		{
			CString strLog;
			strLog.Format(L"Check Series fail (%s)", strSeriesInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check Series fail Series Instance UID is (%s) : Error Msg (%s)", strSeriesInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	DWORD TICK_END = GetTickCount();
	TRACE(L"Check Series: %ld\n", TICK_END - TICK_START);
	return TRUE;
}

BOOL CUniFBManager::InsertSeries(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Insert Series : %s", pGenDcmInfo->m_strSeriesInstanceUID);
	UniTrace(strLog);

	int nReturn = 0;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;


	char UTF8_StudyInstanceUID[64];	ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	char UTF8_SeriesInstanceUID[64];	ZeroMemory(UTF8_SeriesInstanceUID, sizeof(UTF8_SeriesInstanceUID));
	CStringA strSeriesNo;
	CStringA strSeriesNoA;
	IBPP::Timestamp tsSeriesdttm;
	char UTF8_SeriesDesc[64];			ZeroMemory(UTF8_SeriesDesc, sizeof(UTF8_SeriesDesc));

	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strStudyInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SeriesInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSeriesInstanceUID.GetBufferSetLength(64)));
	strSeriesNo.Format(("%d"), pGenDcmInfo->m_uSeriesNumber);
	if (pGenDcmInfo->m_strSeriesDate.GetLength())
		tsSeriesdttm.SetDate(_tstoi(pGenDcmInfo->m_strSeriesDate.Left(4)), _tstoi(pGenDcmInfo->m_strSeriesDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strSeriesDate.Right(2)));
	else
		tsSeriesdttm.SetDate(1900, 1, 1);

	if (pGenDcmInfo->m_strSeriesTime.GetLength())
		tsSeriesdttm.SetTime(_tstoi(pGenDcmInfo->m_strSeriesTime.Left(2)), _tstoi(pGenDcmInfo->m_strSeriesTime.Mid(3, 2)), _tstoi(pGenDcmInfo->m_strSeriesTime.Right(2)));

	strcpy(UTF8_SeriesDesc, T2UTF8_EX(pGenDcmInfo->m_strSeriesDescription.GetBufferSetLength(64)));


	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure insert_series ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_StudyInstanceUID);
		st->Set(2, UTF8_SeriesInstanceUID);
		//st->Set(3, strSeriesNo.GetBuffer(0));
		st->Set(3, (int)pGenDcmInfo->m_uSeriesNumber);
		if (tsSeriesdttm.GetDate() != tsNoDate.GetDate())
			st->Set(4, tsSeriesdttm);
		else
			st->SetNull(4);
		st->Set(5, UTF8_SeriesDesc);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Series: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Series fail (%s)", pGenDcmInfo->m_strSeriesInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();

		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Series fail Series Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strSeriesInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::CheckImageObject(CString strSOPInstanceUID, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Check Image Object : %s", strSOPInstanceUID);
	UniTrace(strLog);

	// Select
	CString strQuery;
	CStringA strQueryA, strResultA;
	char SOPInstanceUID[64];  ZeroMemory(SOPInstanceUID, 64);
	__int64 object_key = -1;

	strQuery.Format(_T("select object_key from object where sop_instance_uid = '%s'"), strSOPInstanceUID.GetBufferSetLength(64));
	strQueryA = strQuery;

	try
	{
		//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
		//tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, object_key);
		}
		if (object_key == -1)
		{
			CString strLog;
			strLog.Format(L"Check Image Object fail (%s)", strSOPInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check Image Object fail SOP Instance UID is (%s) : Error Msg (%s)", strSOPInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	DWORD TICK_END = GetTickCount();
	TRACE(L"Check ImageObject: %ld\n", TICK_END - TICK_START);
	return TRUE;
}
CString CUniFBManager::CheckStoragePath(CString strVolumeCode, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	// Select
	CString strQuery, strVolumeLoc;;
	CStringA strQueryA, strResultA;

	UTF8_CONVERSION_EX;
	char UTF8_VolumeLoc[128];  ZeroMemory(UTF8_VolumeLoc, sizeof(UTF8_VolumeLoc));
	__int64 object_key = -1;

	strQuery.Format(_T("select volume_location from volume where volume_code = '%s' and volume_type = 'M' and volume_active = 1"), strVolumeCode.GetBufferSetLength(strVolumeCode.GetLength()));
	strQueryA = strQuery;

	try
	{
		//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
		//tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, UTF8_VolumeLoc);
		}
		strVolumeLoc = UTF82W_EX(UTF8_VolumeLoc);
		if (strVolumeLoc.GetLength() < 1)
		{
			CString strLog;
			strLog.Format(L"Check Image Object fail (%s)", strVolumeCode);
			UniTrace(strLog);
			return strVolumeLoc;
		}
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check volume location fail. Volume Code is (%s) : Error Msg (%s)", strVolumeCode, strError);
		UniTrace(strLog);
		return strVolumeLoc;
	}
	DWORD TICK_END = GetTickCount();
	TRACE(L"Check ImageObject: %ld\n", TICK_END - TICK_START);
	return strVolumeLoc;
}

BOOL CUniFBManager::InsertImageObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	if (InsertObject(pGenDcmInfo, tr) == TRUE)
	{
		if (InsertImageAttribute(pGenDcmInfo, tr) == TRUE)
		{
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;
	return TRUE;
}
BOOL CUniFBManager::UpdateImageObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	if (UpdateObject(pGenDcmInfo, tr) == TRUE)
	{
		if (UpdateImageAttribute(pGenDcmInfo, tr) == TRUE)
		{
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;
	return TRUE;
}

BOOL CUniFBManager::UpdateImageAttribute(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Update Image Attribute : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);

	int nReturn = -1, nCount = 0;
	CString str;
	// UTF8 변환
	UTF8_CONVERSION_EX;

	char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_IMAGE_POSITION[96];		ZeroMemory(UTF8_IMAGE_POSITION, sizeof(UTF8_IMAGE_POSITION));
	char UTF8_IMAGE_ORIENTATION[96];	ZeroMemory(UTF8_IMAGE_ORIENTATION, sizeof(UTF8_IMAGE_ORIENTATION));
	char UTF8_PHOTO_INTERPRET[16];		ZeroMemory(UTF8_PHOTO_INTERPRET, sizeof(UTF8_PHOTO_INTERPRET));

	strcpy(UTF8_SOPInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSOPInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPClassUID, T2UTF8_EX(pGenDcmInfo->m_strSopClassUID.GetBufferSetLength(64)));
	strcpy(UTF8_IMAGE_POSITION, T2UTF8_EX(pGenDcmInfo->m_strImagePositionPatient.GetBufferSetLength(96)));
	strcpy(UTF8_IMAGE_ORIENTATION, T2UTF8_EX(pGenDcmInfo->m_strImageOrientationPatient.GetBufferSetLength(96)));
	strcpy(UTF8_PHOTO_INTERPRET, T2UTF8_EX(pGenDcmInfo->m_strPhotoInterp.GetBufferSetLength(16)));

	IBPP::Timestamp tsImageDttm;

	if (pGenDcmInfo->m_strImageDate.GetLength())
	{
		tsImageDttm.SetDate(_tstoi(pGenDcmInfo->m_strImageDate.Left(4)), _tstoi(pGenDcmInfo->m_strImageDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strImageDate.Right(2)));
		tsImageDttm.SetTime(_tstoi(pGenDcmInfo->m_strImageTime.Left(2)), _tstoi(pGenDcmInfo->m_strImageTime.Mid(3, 2)), _tstoi(pGenDcmInfo->m_strImageTime.Right(2)));
	}

	else
		tsImageDttm.SetDate(1900, 1, 1);

	int nImageNo = 0;
	int nWindowCenter = 0;
	int nWindowWidth = 0;
	float fPixelSpacingX = 0.0;
	float fPixelSpacingY = 0.0;
	int nBitAllocated = 0;
	int nBitStored = 0;
	int nHighBit = 0;
	int nSamplePerPixel = 0;
	int nNoFrame = 0;
	float fSliceThickness = 0.0;

	nImageNo = pGenDcmInfo->m_uImageNo;
	nWindowCenter = pGenDcmInfo->m_nWindowCenter;
	nWindowWidth = pGenDcmInfo->m_nWindowWidth;
	fPixelSpacingX = pGenDcmInfo->m_fRealPixelXSpacing;
	fPixelSpacingY = pGenDcmInfo->m_fRealPixelYSpacing;
	nBitAllocated = pGenDcmInfo->m_nBitsAllocated;
	nBitStored = pGenDcmInfo->m_nBitsStored;
	nHighBit = pGenDcmInfo->m_nHighBit;
	nSamplePerPixel = pGenDcmInfo->m_nSamplePerPixel;
	nNoFrame = pGenDcmInfo->m_uNoOfMultiFrame;
	fSliceThickness = pGenDcmInfo->m_fSliceThickness;

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure update_image ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_SOPInstanceUID);
		st->Set(2, UTF8_SOPClassUID);
		st->Set(3, nImageNo);
		st->Set(4, tsImageDttm);
		st->Set(5, UTF8_PHOTO_INTERPRET);
		st->Set(6, nWindowCenter);
		st->Set(7, nWindowWidth);
		st->Set(8, fPixelSpacingX);
		st->Set(9, fPixelSpacingY);
		st->Set(10, nBitAllocated);
		st->Set(11, nBitStored);
		st->Set(12, nHighBit);
		st->Set(13, nSamplePerPixel);
		st->Set(14, nNoFrame);
		st->Set(15, UTF8_IMAGE_POSITION);
		st->Set(16, UTF8_IMAGE_ORIENTATION);
		st->Set(17, fSliceThickness);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Update ImageAttribute: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Update Image Attribute fail (%s)", pGenDcmInfo->m_strSOPInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		//tr->Rollback();
		(*tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Update Image Attribute fail SOP Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strSOPInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	strLog.Format(L"[START] Update Image Attribute Successful : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);
	return TRUE;
}

BOOL CUniFBManager::UpdateObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Update Object : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);

	int nReturn = 0, nCount = 0;
	CString str;
	// UTF8 변환
	UTF8_CONVERSION_EX;


	char UTF8_StudyInstanceUID[64];		ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	char UTF8_SeriesInstanceUID[64];	ZeroMemory(UTF8_SeriesInstanceUID, sizeof(UTF8_SeriesInstanceUID));
	char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_ObjectType[8];			ZeroMemory(UTF8_ObjectType, sizeof(UTF8_ObjectType));
	char UTF8_ObjectFilename[96];		ZeroMemory(UTF8_ObjectFilename, sizeof(UTF8_ObjectFilename));


	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strStudyInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SeriesInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSeriesInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSOPInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPClassUID, T2UTF8_EX(pGenDcmInfo->m_strSopClassUID.GetBufferSetLength(64)));
	strcpy(UTF8_ObjectType, T2UTF8_EX(_T("IMAGE")));

	nCount = pGenDcmInfo->m_strFileFullPath.ReverseFind(_T('\\'));
	str = pGenDcmInfo->m_strFileFullPath.Right(pGenDcmInfo->m_strFileFullPath.GetLength() - (nCount + 1));
	strcpy(UTF8_ObjectFilename, T2UTF8_EX(str.GetBufferSetLength(96)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure update_object ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_StudyInstanceUID);
		st->Set(2, UTF8_SeriesInstanceUID);
		st->Set(3, UTF8_SOPInstanceUID);
		st->Set(4, UTF8_SOPClassUID);
		st->Set(5, UTF8_ObjectType);
		st->Set(6, UTF8_ObjectFilename);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Update Object: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Update Object fail (%s)", pGenDcmInfo->m_strSOPInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Update Object fail SOP Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strSOPInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	catch (...)
	{
		strLog.Format(L"[START] Update Object Exception : %s", pGenDcmInfo->m_strSOPInstanceUID);
		UniTrace(strLog);
	}
	strLog.Format(L"[START] Update Object Successful : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);
	return TRUE;
}

BOOL CUniFBManager::InsertObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Insert Image Object : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);

	int nReturn = 0, nCount = 0;
	CString str;
	// UTF8 변환
	UTF8_CONVERSION_EX;


	char UTF8_StudyInstanceUID[64];		ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	char UTF8_SeriesInstanceUID[64];	ZeroMemory(UTF8_SeriesInstanceUID, sizeof(UTF8_SeriesInstanceUID));
	char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_ObjectType[8];			ZeroMemory(UTF8_ObjectType, sizeof(UTF8_ObjectType));
	char UTF8_ObjectFilename[96];		ZeroMemory(UTF8_ObjectFilename, sizeof(UTF8_ObjectFilename));


	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strStudyInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SeriesInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSeriesInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSOPInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPClassUID, T2UTF8_EX(pGenDcmInfo->m_strSopClassUID.GetBufferSetLength(64)));
	strcpy(UTF8_ObjectType, T2UTF8_EX(_T("IMAGE")));

	nCount = pGenDcmInfo->m_strFileFullPath.ReverseFind(_T('\\'));
	str = pGenDcmInfo->m_strFileFullPath.Right(pGenDcmInfo->m_strFileFullPath.GetLength() - (nCount + 1));
	strcpy(UTF8_ObjectFilename, T2UTF8_EX(str.GetBufferSetLength(96)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure insert_object ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_StudyInstanceUID);
		st->Set(2, UTF8_SeriesInstanceUID);
		st->Set(3, UTF8_SOPInstanceUID);
		st->Set(4, UTF8_SOPClassUID);
		st->Set(5, UTF8_ObjectType);
		st->Set(6, UTF8_ObjectFilename);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Object: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Object fail (%s)", pGenDcmInfo->m_strSOPInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Object fail SOP Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strSOPInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::InsertImageAttribute(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Insert Image Attribute : %s", pGenDcmInfo->m_strSOPInstanceUID);
	UniTrace(strLog);

	int nReturn = 0, nCount = 0;
	CString str;
	// UTF8 변환
	UTF8_CONVERSION_EX;

	char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_IMAGE_POSITION[96];		ZeroMemory(UTF8_IMAGE_POSITION, sizeof(UTF8_IMAGE_POSITION));
	char UTF8_IMAGE_ORIENTATION[96];	ZeroMemory(UTF8_IMAGE_ORIENTATION, sizeof(UTF8_IMAGE_ORIENTATION));
	char UTF8_PHOTO_INTERPRET[16];		ZeroMemory(UTF8_PHOTO_INTERPRET, sizeof(UTF8_PHOTO_INTERPRET));

	strcpy(UTF8_SOPInstanceUID, T2UTF8_EX(pGenDcmInfo->m_strSOPInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SOPClassUID, T2UTF8_EX(pGenDcmInfo->m_strSopClassUID.GetBufferSetLength(64)));
	strcpy(UTF8_IMAGE_POSITION, T2UTF8_EX(pGenDcmInfo->m_strImagePositionPatient.GetBufferSetLength(96)));
	strcpy(UTF8_IMAGE_ORIENTATION, T2UTF8_EX(pGenDcmInfo->m_strImageOrientationPatient.GetBufferSetLength(96)));
	strcpy(UTF8_PHOTO_INTERPRET, T2UTF8_EX(pGenDcmInfo->m_strPhotoInterp.GetBufferSetLength(16)));

	IBPP::Timestamp tsImageDttm;

	if (pGenDcmInfo->m_strImageDate.GetLength())
	{
		tsImageDttm.SetDate(_tstoi(pGenDcmInfo->m_strImageDate.Left(4)), _tstoi(pGenDcmInfo->m_strImageDate.Mid(5, 2)), _tstoi(pGenDcmInfo->m_strImageDate.Right(2)));
		tsImageDttm.SetTime(_tstoi(pGenDcmInfo->m_strImageTime.Left(2)), _tstoi(pGenDcmInfo->m_strImageTime.Mid(3, 2)), _tstoi(pGenDcmInfo->m_strImageTime.Right(2)));
	}

	else
		tsImageDttm.SetDate(1900, 1, 1);

	int nImageNo = 0;
	int nWindowCenter = 0;
	int nWindowWidth = 0;
	float fPixelSpacingX = 0.0;
	float fPixelSpacingY = 0.0;
	int nBitAllocated = 0;
	int nBitStored = 0;
	int nHighBit = 0;
	int nSamplePerPixel = 0;
	int nNoFrame = 0;
	float fSliceThickness = 0.0;

	nImageNo = pGenDcmInfo->m_uImageNo;
	nWindowCenter = pGenDcmInfo->m_nWindowCenter;
	nWindowWidth = pGenDcmInfo->m_nWindowWidth;
	fPixelSpacingX = pGenDcmInfo->m_fRealPixelXSpacing;
	fPixelSpacingY = pGenDcmInfo->m_fRealPixelYSpacing;
	nBitAllocated = pGenDcmInfo->m_nBitsAllocated;
	nBitStored = pGenDcmInfo->m_nBitsStored;
	nHighBit = pGenDcmInfo->m_nHighBit;
	nSamplePerPixel = pGenDcmInfo->m_nSamplePerPixel;
	nNoFrame = pGenDcmInfo->m_uNoOfMultiFrame;
	fSliceThickness = pGenDcmInfo->m_fSliceThickness;

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure insert_image ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_SOPInstanceUID);
		st->Set(2, UTF8_SOPClassUID);
		st->Set(3, nImageNo);
		st->Set(4, tsImageDttm);
		st->Set(5, UTF8_PHOTO_INTERPRET);
		st->Set(6, nWindowCenter);
		st->Set(7, nWindowWidth);
		st->Set(8, fPixelSpacingX);
		st->Set(9, fPixelSpacingY);
		st->Set(10, nBitAllocated);
		st->Set(11, nBitStored);
		st->Set(12, nHighBit);
		st->Set(13, nSamplePerPixel);
		st->Set(14, nNoFrame);
		st->Set(15, UTF8_IMAGE_POSITION);
		st->Set(16, UTF8_IMAGE_ORIENTATION);
		st->Set(17, fSliceThickness);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert ImageAttribute: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Image Attribute fail (%s)", pGenDcmInfo->m_strSOPInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		//tr->Rollback();
		(*tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Image Attribute fail SOP Instance UID is (%s) : Error Msg (%s)", pGenDcmInfo->m_strSOPInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}


CString CUniFBManager::GetMoveDestination(CString strSOPInstanceUID)
{
	EnterCriticalSection(&g_CritFBM);
	// Select
	CString strQuery, strResult;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	char SOPInstanceUID[64];  ZeroMemory(SOPInstanceUID, 64);
	char ObjectFullPath[92];  ZeroMemory(ObjectFullPath, 92);
	char ObjectFileName[128]; ZeroMemory(ObjectFileName, 64);

	strQuery.Format(_T("select object_fullpath, object_filename from object where sop_instance_uid = '%s'"), strSOPInstanceUID.GetBufferSetLength(64));
	strQueryA = strQuery;

	try
	{
		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, ObjectFullPath);
			st->Get(2, ObjectFileName);
		}
		strObjectFullPathA = ObjectFullPath;
		strObjectFileNameA = ObjectFileName;
		strResultA = strObjectFullPathA + strObjectFileNameA;
		strResult = strResultA;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		LeaveCriticalSection(&g_CritFBM);
		return strResult;
	}
	LeaveCriticalSection(&g_CritFBM);
	return strResult;
}


BOOL CUniFBManager::SearchStudyList(CString strQuery /* in */, CStudyManager* pStudyManager/* out */, IBPP::Transaction* tr, int nLimit)
{
	CString strQueryA, strQueryWhereA;
	__int64 nStudyKey = -1;

	try
	{
		//EnterCriticalSection(&g_CritFBM);
		UTF8_CONVERSION_EX;
		char Query[4095];			ZeroMemory(Query, 4095);
		char PatientID[40];			ZeroMemory(PatientID, 40);
		char Patientname[70];		ZeroMemory(Patientname, 70);
		char PatientSex[10];		ZeroMemory(PatientSex, 10);
		char PatientAge[10];		ZeroMemory(PatientAge, 10);
		char StudyInstanceUID[70];	ZeroMemory(StudyInstanceUID, 70);
		char AccessNo[40];			ZeroMemory(AccessNo, 40);
		char StudyDesc[70];			ZeroMemory(StudyDesc, 70);
		int SeriesCount = 0;
		int ImageCount = 0;
		int StudyLevel = 0;
		char Modality[20];			ZeroMemory(Modality, 20);
		char BodyPart[40];			ZeroMemory(BodyPart, 40);
		char AETitle[20];			ZeroMemory(AETitle, 20);
		char Institution[40];		ZeroMemory(Institution, 40);

		// new
		__int64 nOrderKey = -1;
		__int64 nMergeKey = -1;
		__int64 nMemoKey = -1;
		__int64 nAssignedUserkey = -1;
		__int64 nReferDoctorKey = -1;
		__int64 nConsultDoctorKey = -1;
		__int64 nAttendDoctorKey = -1;
		__int64 nPriority = 1;
		char RegistrationNo[32];		ZeroMemory(RegistrationNo, 32);
		char RequestDepartment[32];		ZeroMemory(RequestDepartment, 32);
		char AssignedUserName[32];		ZeroMemory(AssignedUserName, 32);
		char ReferDoctorName[32];		ZeroMemory(ReferDoctorName, 32);
		char ConsultDoctorName[32];		ZeroMemory(ConsultDoctorName, 32);
		char AttendDoctorName[32];		ZeroMemory(AttendDoctorName, 32);
		char Specialty[32];				ZeroMemory(Specialty, 32);
		char SpecialNeeds[128];			ZeroMemory(SpecialNeeds, 128);
		char Comments[128];				ZeroMemory(Comments, 128);
		char Reserved1[32];				ZeroMemory(Reserved1, 32);
		char Reserved2[12];				ZeroMemory(Reserved2, 12);
		char Reserved3[12];				ZeroMemory(Reserved3, 12);
		char ProcedureCode[48];			ZeroMemory(ProcedureCode, 48);
		char Destination[256];			ZeroMemory(Destination, 256);
		IBPP::Timestamp UpdateDttm;
		UpdateDttm.Clear();

		IBPP::Timestamp PatientBirthDttm;
		IBPP::Timestamp StudyDttm;
		PatientBirthDttm.Clear();
		StudyDttm.Clear();
		strQueryWhereA = strQuery;

		strQueryWhereA.TrimRight(';');

			if (strQuery.IsEmpty())
			{
				strQueryA.Format(L"select study_key, patient_id, patient_name, patient_sex, patient_age, patient_birthdate, \
study_instance_uid, study_dttm, access_no, study_desc, series_count, image_count, modality, \
bodypart, aetitle, institution, study_level, \
order_key, merge_key, registration_no, assigned_user_key, assigned_user, priority, memo_key, request_department, refer_doctor, refer_doctor_name, \
consult_doctor, consult_doctor_name, attend_doctor, attend_doctor_name, specialty, special_needs, comments, \
reserved1, reserved2, reserved3, update_dttm, procedure_code, destination \
from study where (user_deleted = 0 or user_deleted is null) order by study_dttm desc rows %d;", nLimit);
			}
			else
			{
				strQueryA.Format(L"select study_key, patient_id, patient_name, patient_sex, patient_age, patient_birthdate, \
study_instance_uid, study_dttm, access_no, study_desc, series_count, image_count, modality, \
bodypart, aetitle, institution, study_level, \
order_key, merge_key, registration_no, assigned_user_key, assigned_user, priority, memo_key, request_department, refer_doctor, refer_doctor_name, \
consult_doctor, consult_doctor_name, attend_doctor, attend_doctor_name, specialty, special_needs, comments, \
reserved1, reserved2, reserved3, update_dttm, procedure_code, destination \
from study where %s and (user_deleted = 0 or user_deleted is null) order by study_dttm desc rows %d;", strQueryWhereA, nLimit);
			}

		//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
		//tr->Start();

		DWORD TICK_START = GetTickCount();

		//memcpy(Query, (void*)T2UTF8_EX(strQueryA), 4095);
		
		st->Execute(T2UTF8_EX(strQueryA));
		//st->Execute(strQueryA.GetBuffer(0));

		DWORD TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - EXECUTE LIST: %ld\n", TICK_END - TICK_START);

		TICK_START = GetTickCount();
		while (st->Fetch())
		{

			CStudy* pStudy;
			pStudy = new CStudy;
			pStudy->Initialize();
			CStudyContent studyContent;

			st->Get(1, nStudyKey);
			st->Get(2, PatientID);
			st->Get(3, Patientname);
			st->Get(4, PatientSex);
			st->Get(5, PatientAge);
			st->Get(6, PatientBirthDttm);
			st->Get(7, StudyInstanceUID);
			st->Get(8, StudyDttm);
			st->Get(9, AccessNo);
			st->Get(10, StudyDesc);
			st->Get(11, SeriesCount);
			st->Get(12, ImageCount);
			st->Get(13, Modality);
			st->Get(14, BodyPart);
			st->Get(15, AETitle);
			st->Get(16, Institution);
			st->Get(17, StudyLevel);
			//new
			st->Get(18, nOrderKey);
			st->Get(19, nMergeKey);
			st->Get(20, RegistrationNo);
			st->Get(21, nAssignedUserkey);
			st->Get(22, AssignedUserName);
			st->Get(23, nPriority);
			st->Get(24, nMemoKey);
			st->Get(25, RequestDepartment);
			st->Get(26, nReferDoctorKey);
			st->Get(27, ReferDoctorName);
			st->Get(28, nConsultDoctorKey);
			st->Get(29, ConsultDoctorName);
			st->Get(30, nAttendDoctorKey);
			st->Get(31, AttendDoctorName);
			st->Get(32, Specialty);
			st->Get(33, SpecialNeeds);
			st->Get(34, Comments);
			st->Get(35, Reserved1);
			st->Get(36, Reserved2);
			st->Get(37, Reserved3);
			st->Get(38, UpdateDttm);
			st->Get(39, ProcedureCode);
			st->Get(40, Destination);


			studyContent.m_nStudyKey = nStudyKey;
			studyContent.m_strPatientID = UTF82W_EX(PatientID);
			studyContent.m_strPatientName = UTF82W_EX(Patientname);
			studyContent.m_strPatientSex = UTF82W_EX(PatientSex);
			studyContent.m_strPatientAge = UTF82W_EX(PatientAge);

			if (PatientBirthDttm.GetDate() > 0)
			{
				studyContent.m_strPatientBirthDate = GetDttmStr(PatientBirthDttm);
				studyContent.m_strPatientBirthDate = studyContent.m_strPatientBirthDate.Left(10);
			}

			studyContent.m_strStudyInstanceUID = UTF82W_EX(StudyInstanceUID);

			if (StudyDttm.GetDate() > 0)
				studyContent.m_strStudyDttm = GetDttmStr(StudyDttm);

			studyContent.m_strAccessNo = UTF82W_EX(AccessNo);
			studyContent.m_strStudyDesc = UTF82W_EX(StudyDesc);
			studyContent.m_nSeriesCount = SeriesCount;
			studyContent.m_nImageCount = ImageCount;
			studyContent.m_strModality = UTF82W_EX(Modality);
			studyContent.m_strBodyPart = UTF82W_EX(BodyPart);
			studyContent.m_strAETitle = UTF82W_EX(AETitle);
			studyContent.m_strInstitution = UTF82W_EX(Institution);
			studyContent.m_nStudyLevel = StudyLevel;
			studyContent.TransStudyLevel();
			// new
			studyContent.m_nOrderKey = nOrderKey;
			studyContent.m_nMergeKey = nMergeKey;
			studyContent.m_strRegistrationNo = UTF82W_EX(RegistrationNo);
			studyContent.m_nAssignedUserKey = nAssignedUserkey;
			studyContent.m_strAssignedUserName = UTF82W_EX(AssignedUserName);
			studyContent.m_nPriority = nPriority;
			studyContent.m_nMemoKey = nMemoKey;
			studyContent.m_strRequestDepartment = UTF82W_EX(RequestDepartment);
			studyContent.m_nReferDoctorKey = nReferDoctorKey;
			studyContent.m_strReferDoctorName = UTF82W_EX(ReferDoctorName);
			studyContent.m_nConsultDoctorKey = nConsultDoctorKey;
			studyContent.m_strConsultDoctorName = UTF82W_EX(ConsultDoctorName);
			studyContent.m_nAttendDoctorKey = nAttendDoctorKey;
			studyContent.m_strAttendDoctorName = UTF82W_EX(AttendDoctorName);
			studyContent.m_strSpecialty = UTF82W_EX(Specialty);
			studyContent.m_strSpecialNeeds = UTF82W_EX(SpecialNeeds);
			studyContent.m_strComments = UTF82W_EX(Comments);
			studyContent.m_strReserved1 = UTF82W_EX(Reserved1);
			studyContent.m_strReserved2 = UTF82W_EX(Reserved2);
			studyContent.m_strReserved3 = UTF82W_EX(Reserved3);
			if (UpdateDttm.GetDate() > 0)
				studyContent.m_strUpdateDttm = GetDttmStr(UpdateDttm);

			studyContent.m_strProcedureCode = UTF82W_EX(ProcedureCode);
			studyContent.m_strDestination = UTF82W_EX(Destination);

			nStudyKey = -1;
			ZeroMemory(PatientID, 40);
			ZeroMemory(Patientname, 70);
			ZeroMemory(PatientSex, 10);
			ZeroMemory(PatientAge, 10);
			PatientBirthDttm.Clear();
			ZeroMemory(StudyInstanceUID, 70);
			StudyDttm.Clear();
			ZeroMemory(AccessNo, 40);
			ZeroMemory(StudyDesc, 70);
			int SeriesCount = 0;
			int ImageCount = 0;
			ZeroMemory(Modality, 20);
			ZeroMemory(BodyPart, 40);
			ZeroMemory(AETitle, 20);
			ZeroMemory(Institution, 40);

			nOrderKey = -1;
			nMergeKey = -1;
			nMemoKey = -1;
			nAssignedUserkey = -1;
			nReferDoctorKey = -1;
			nConsultDoctorKey = -1;
			nAttendDoctorKey = -1;
			nPriority = 1;
			ZeroMemory(RegistrationNo, 32);
			ZeroMemory(RequestDepartment, 32);
			ZeroMemory(AssignedUserName, 32);
			ZeroMemory(ReferDoctorName, 32);
			ZeroMemory(ConsultDoctorName, 32);
			ZeroMemory(AttendDoctorName, 32);
			ZeroMemory(Specialty, 32);
			ZeroMemory(SpecialNeeds, 128);
			ZeroMemory(Comments, 128);
			ZeroMemory(Reserved1, 32);
			ZeroMemory(Reserved2, 12);
			ZeroMemory(Reserved3, 12);
			ZeroMemory(ProcedureCode, 48);
			ZeroMemory(Destination, 256);
			UpdateDttm.Clear();

			pStudy->m_StudyContent = studyContent;
			pStudyManager->AddStudy(pStudy);
		}
		TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - BUILD LIST: %ld\n", TICK_END - TICK_START);
		//if (nStudyKey == -1) return FALSE;
	}
	catch (IBPP::SQLException& e)
	{
		//LeaveCriticalSection(&g_CritFBM);
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	//LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}


CStudy* CUniFBManager::SearchStudy(CString strStudyInstanceUID)
{
	CString strQueryA, strQueryWhereA;
	__int64 nStudyKey = -1;
	CStudy* pStudy = NULL;
	try
	{
		EnterCriticalSection(&g_CritFBM);
		UTF8_CONVERSION_EX;
		char Query[4095];			ZeroMemory(Query, 4095);
		char PatientID[40];			ZeroMemory(PatientID, 40);
		char Patientname[70];		ZeroMemory(Patientname, 70);
		char PatientSex[10];		ZeroMemory(PatientSex, 10);
		char PatientAge[10];		ZeroMemory(PatientAge, 10);
		char StudyInstanceUID[70];	ZeroMemory(StudyInstanceUID, 70);
		char AccessNo[40];			ZeroMemory(AccessNo, 40);
		char StudyDesc[70];			ZeroMemory(StudyDesc, 70);
		int SeriesCount = 0;
		int ImageCount = 0;
		int StudyLevel = 0;
		char Modality[20];			ZeroMemory(Modality, 20);
		char BodyPart[40];			ZeroMemory(BodyPart, 40);
		char AETitle[20];			ZeroMemory(AETitle, 20);
		char Institution[40];		ZeroMemory(Institution, 40);

		// new
		__int64 nOrderKey = -1;
		__int64 nMergeKey = -1;
		__int64 nMemoKey = -1;
		__int64 nAssignedUserkey = -1;
		__int64 nReferDoctorKey = -1;
		__int64 nConsultDoctorKey = -1;
		__int64 nAttendDoctorKey = -1;
		__int64 nPriority = 1;
		char RegistrationNo[32];		ZeroMemory(RegistrationNo, 32);
		char RequestDepartment[32];		ZeroMemory(RequestDepartment, 32);
		char AssignedUserName[32];		ZeroMemory(AssignedUserName, 32);
		char ReferDoctorName[32];		ZeroMemory(ReferDoctorName, 32);
		char ConsultDoctorName[32];		ZeroMemory(ConsultDoctorName, 32);
		char AttendDoctorName[32];		ZeroMemory(AttendDoctorName, 32);
		char Specialty[32];				ZeroMemory(Specialty, 32);
		char SpecialNeeds[128];			ZeroMemory(SpecialNeeds, 128);
		char Comments[128];				ZeroMemory(Comments, 128);
		char Reserved1[32];				ZeroMemory(Reserved1, 32);
		char Reserved2[12];				ZeroMemory(Reserved2, 12);
		char Reserved3[12];				ZeroMemory(Reserved3, 12);
		IBPP::Timestamp UpdateDttm;
		UpdateDttm.Clear();

		IBPP::Timestamp PatientBirthDttm;
		IBPP::Timestamp StudyDttm;
		PatientBirthDttm.Clear();
		StudyDttm.Clear();
		strQueryWhereA = strStudyInstanceUID;

		strQueryWhereA.TrimRight(';');


			strQueryA.Format(L"select study_key, patient_id, patient_name, patient_sex, patient_age, patient_birthdate, \
study_instance_uid, study_dttm, access_no, study_desc, series_count, image_count, modality, \
bodypart, aetitle, institution, study_level, \
order_key, merge_key, registration_no, assigned_user_key, assigned_user, priority, memo_key, request_department, refer_doctor, refer_doctor_name, \
consult_doctor, consult_doctor_name, attend_doctor, attend_doctor_name, specialty, special_needs, comments, \
reserved1, reserved2, reserved3, update_dttm \
from study where study_instance_uid = '%s' and (user_deleted = 0 or user_deleted is null) order by study_dttm desc;", strQueryWhereA);


		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();

		DWORD TICK_START = GetTickCount();

		//memcpy(Query, (void*)T2UTF8_EX(strQueryA), 4095);

		st->Execute(T2UTF8_EX(strQueryA));
		//st->Execute(strQueryA.GetBuffer(0));

		DWORD TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - EXECUTE LIST: %ld\n", TICK_END - TICK_START);

		TICK_START = GetTickCount();
		while (st->Fetch())
		{
			pStudy = new CStudy;
			pStudy->Initialize();
			CStudyContent studyContent;

			st->Get(1, nStudyKey);
			st->Get(2, PatientID);
			st->Get(3, Patientname);
			st->Get(4, PatientSex);
			st->Get(5, PatientAge);
			st->Get(6, PatientBirthDttm);
			st->Get(7, StudyInstanceUID);
			st->Get(8, StudyDttm);
			st->Get(9, AccessNo);
			st->Get(10, StudyDesc);
			st->Get(11, SeriesCount);
			st->Get(12, ImageCount);
			st->Get(13, Modality);
			st->Get(14, BodyPart);
			st->Get(15, AETitle);
			st->Get(16, Institution);
			st->Get(17, StudyLevel);
			//new
			st->Get(18, nOrderKey);
			st->Get(19, nMergeKey);
			st->Get(20, RegistrationNo);
			st->Get(21, nAssignedUserkey);
			st->Get(22, AssignedUserName);
			st->Get(23, nPriority);
			st->Get(24, nMemoKey);
			st->Get(25, RequestDepartment);
			st->Get(26, nReferDoctorKey);
			st->Get(27, ReferDoctorName);
			st->Get(28, nConsultDoctorKey);
			st->Get(29, ConsultDoctorName);
			st->Get(30, nAttendDoctorKey);
			st->Get(31, AttendDoctorName);
			st->Get(32, Specialty);
			st->Get(33, SpecialNeeds);
			st->Get(34, Comments);
			st->Get(35, Reserved1);
			st->Get(36, Reserved2);
			st->Get(37, Reserved3);
			st->Get(38, UpdateDttm);

			studyContent.m_nStudyKey = nStudyKey;
			studyContent.m_strPatientID = UTF82W_EX(PatientID);
			studyContent.m_strPatientName = UTF82W_EX(Patientname);
			studyContent.m_strPatientSex = UTF82W_EX(PatientSex);
			studyContent.m_strPatientAge = UTF82W_EX(PatientAge);

			if (PatientBirthDttm.GetDate() > 0)
			{
				studyContent.m_strPatientBirthDate = GetDttmStr(PatientBirthDttm);
				studyContent.m_strPatientBirthDate = studyContent.m_strPatientBirthDate.Left(10);
			}

			studyContent.m_strStudyInstanceUID = UTF82W_EX(StudyInstanceUID);

			if (StudyDttm.GetDate() > 0)
				studyContent.m_strStudyDttm = GetDttmStr(StudyDttm);

			studyContent.m_strAccessNo = UTF82W_EX(AccessNo);
			studyContent.m_strStudyDesc = UTF82W_EX(StudyDesc);
			studyContent.m_nSeriesCount = SeriesCount;
			studyContent.m_nImageCount = ImageCount;
			studyContent.m_strModality = UTF82W_EX(Modality);
			studyContent.m_strBodyPart = UTF82W_EX(BodyPart);
			studyContent.m_strAETitle = UTF82W_EX(AETitle);
			studyContent.m_strInstitution = UTF82W_EX(Institution);
			studyContent.m_nStudyLevel = StudyLevel;
			studyContent.TransStudyLevel();
			// new
			studyContent.m_nOrderKey = nOrderKey;
			studyContent.m_nMergeKey = nMergeKey;
			studyContent.m_strRegistrationNo = UTF82W_EX(RegistrationNo);
			studyContent.m_nAssignedUserKey = nAssignedUserkey;
			studyContent.m_strAssignedUserName = UTF82W_EX(AssignedUserName);
			studyContent.m_nPriority = nPriority;
			studyContent.m_nMemoKey = nMemoKey;
			studyContent.m_strRequestDepartment = UTF82W_EX(RequestDepartment);
			studyContent.m_nReferDoctorKey = nReferDoctorKey;
			studyContent.m_strReferDoctorName = UTF82W_EX(ReferDoctorName);
			studyContent.m_nConsultDoctorKey = nConsultDoctorKey;
			studyContent.m_strConsultDoctorName = UTF82W_EX(ConsultDoctorName);
			studyContent.m_nAttendDoctorKey = nAttendDoctorKey;
			studyContent.m_strAttendDoctorName = UTF82W_EX(AttendDoctorName);
			studyContent.m_strSpecialty = UTF82W_EX(Specialty);
			studyContent.m_strSpecialNeeds = UTF82W_EX(SpecialNeeds);
			studyContent.m_strComments = UTF82W_EX(Comments);
			studyContent.m_strReserved1 = UTF82W_EX(Reserved1);
			studyContent.m_strReserved2 = UTF82W_EX(Reserved2);
			studyContent.m_strReserved3 = UTF82W_EX(Reserved3);
			if (UpdateDttm.GetDate() > 0)
				studyContent.m_strUpdateDttm = GetDttmStr(UpdateDttm);

			nStudyKey = -1;
			ZeroMemory(PatientID, 40);
			ZeroMemory(Patientname, 70);
			ZeroMemory(PatientSex, 10);
			ZeroMemory(PatientAge, 10);
			PatientBirthDttm.Clear();
			ZeroMemory(StudyInstanceUID, 70);
			StudyDttm.Clear();
			ZeroMemory(AccessNo, 40);
			ZeroMemory(StudyDesc, 70);
			int SeriesCount = 0;
			int ImageCount = 0;
			ZeroMemory(Modality, 20);
			ZeroMemory(BodyPart, 40);
			ZeroMemory(AETitle, 20);
			ZeroMemory(Institution, 40);

			nOrderKey = -1;
			nMergeKey = -1;
			nMemoKey = -1;
			nAssignedUserkey = -1;
			nReferDoctorKey = -1;
			nConsultDoctorKey = -1;
			nAttendDoctorKey = -1;
			nPriority = 1;
			ZeroMemory(RegistrationNo, 32);
			ZeroMemory(RequestDepartment, 32);
			ZeroMemory(AssignedUserName, 32);
			ZeroMemory(ReferDoctorName, 32);
			ZeroMemory(ConsultDoctorName, 32);
			ZeroMemory(AttendDoctorName, 32);
			ZeroMemory(Specialty, 32);
			ZeroMemory(SpecialNeeds, 128);
			ZeroMemory(Comments, 128);
			ZeroMemory(Reserved1, 32);
			ZeroMemory(Reserved2, 12);
			ZeroMemory(Reserved3, 12);
			UpdateDttm.Clear();

			pStudy->m_StudyContent = studyContent;

		}
		
		TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - BUILD LIST: %ld\n", TICK_END - TICK_START);
		//if (nStudyKey == -1) return FALSE;
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return NULL;
		LeaveCriticalSection(&g_CritFBM);
	}
	LeaveCriticalSection(&g_CritFBM);
	return pStudy;
}
BOOL CUniFBManager::SearchStudyListDeleted(CString strQuery /* in */, CStudyManager* pStudyManager/* out */, IBPP::Transaction* tr, int nLimit)
{
	CString strQueryA, strQueryWhereA;
	__int64 nStudyKey = -1;
	EnterCriticalSection(&g_CritFBM);
	try
	{
		UTF8_CONVERSION_EX;
		char Query[4095];			ZeroMemory(Query, 4095);
		char PatientID[40];			ZeroMemory(PatientID, 40);
		char Patientname[70];		ZeroMemory(Patientname, 70);
		char PatientSex[10];		ZeroMemory(PatientSex, 10);
		char PatientAge[10];		ZeroMemory(PatientAge, 10);
		char StudyInstanceUID[70];	ZeroMemory(StudyInstanceUID, 70);
		char AccessNo[40];			ZeroMemory(AccessNo, 40);
		char StudyDesc[70];			ZeroMemory(StudyDesc, 70);
		int SeriesCount = 0;
		int ImageCount = 0;
		int StudyLevel = 0;
		char Modality[20];			ZeroMemory(Modality, 20);
		char BodyPart[40];			ZeroMemory(BodyPart, 40);
		char AETitle[20];			ZeroMemory(AETitle, 20);
		char Institution[40];		ZeroMemory(Institution, 40);

		// new
		__int64 nOrderKey = -1;
		__int64 nMergeKey = -1;
		__int64 nMemoKey = -1;
		__int64 nAssignedUserkey = -1;
		__int64 nReferDoctorKey = -1;
		__int64 nConsultDoctorKey = -1;
		__int64 nAttendDoctorKey = -1;
		__int64 nPriority = 1;
		char RegistrationNo[32];		ZeroMemory(RegistrationNo, 32);
		char RequestDepartment[32];		ZeroMemory(RequestDepartment, 32);
		char AssignedUserName[32];		ZeroMemory(AssignedUserName, 32);
		char ReferDoctorName[32];		ZeroMemory(ReferDoctorName, 32);
		char ConsultDoctorName[32];		ZeroMemory(ConsultDoctorName, 32);
		char AttendDoctorName[32];		ZeroMemory(AttendDoctorName, 32);
		char Specialty[32];				ZeroMemory(Specialty, 32);
		char SpecialNeeds[128];			ZeroMemory(SpecialNeeds, 128);
		char Comments[128];				ZeroMemory(Comments, 128);
		char Reserved1[32];				ZeroMemory(Reserved1, 32);
		char Reserved2[12];				ZeroMemory(Reserved2, 12);
		char Reserved3[12];				ZeroMemory(Reserved3, 12);
		IBPP::Timestamp UpdateDttm;
		UpdateDttm.Clear();

		IBPP::Timestamp PatientBirthDttm;
		IBPP::Timestamp StudyDttm;
		PatientBirthDttm.Clear();
		StudyDttm.Clear();
		strQueryWhereA = strQuery;

		strQueryWhereA.TrimRight(';');

		if (strQuery.IsEmpty())
		{
			strQueryA.Format(L"select study_key, patient_id, patient_name, patient_sex, patient_age, patient_birthdate, \
study_instance_uid, study_dttm, access_no, study_desc, series_count, image_count, modality, \
bodypart, aetitle, institution, study_level, \
order_key, merge_key, registration_no, assigned_user_key, assigned_user, priority, memo_key, request_department, refer_doctor, refer_doctor_name, \
consult_doctor, consult_doctor_name, attend_doctor, attend_doctor_name, specialty, special_needs, comments, \
reserved1, reserved2, reserved3, update_dttm \
from study where (user_deleted = 1 ) order by study_dttm desc rows %d;", nLimit);
		}
		else
		{
			strQueryA.Format(L"select study_key, patient_id, patient_name, patient_sex, patient_age, patient_birthdate, \
study_instance_uid, study_dttm, access_no, study_desc, series_count, image_count, modality, \
bodypart, aetitle, institution, study_level, \
order_key, merge_key, registration_no, assigned_user_key, assigned_user, priority, memo_key, request_department, refer_doctor, refer_doctor_name, \
consult_doctor, consult_doctor_name, attend_doctor, attend_doctor_name, specialty, special_needs, comments, \
reserved1, reserved2, reserved3, update_dttm \
from study where %s and (user_deleted = 1) order by study_dttm desc rows %d;", strQueryWhereA, nLimit);
		}

		//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
		//tr->Start();

		DWORD TICK_START = GetTickCount();

		//memcpy(Query, (void*)T2UTF8_EX(strQueryA), 4095);

		st->Execute(T2UTF8_EX(strQueryA));
		//st->Execute(strQueryA.GetBuffer(0));

		DWORD TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - EXECUTE LIST: %ld\n", TICK_END - TICK_START);

		TICK_START = GetTickCount();
		while (st->Fetch())
		{

			CStudy* pStudy;
			pStudy = new CStudy;
			pStudy->Initialize();
			CStudyContent studyContent;

			st->Get(1, nStudyKey);
			st->Get(2, PatientID);
			st->Get(3, Patientname);
			st->Get(4, PatientSex);
			st->Get(5, PatientAge);
			st->Get(6, PatientBirthDttm);
			st->Get(7, StudyInstanceUID);
			st->Get(8, StudyDttm);
			st->Get(9, AccessNo);
			st->Get(10, StudyDesc);
			st->Get(11, SeriesCount);
			st->Get(12, ImageCount);
			st->Get(13, Modality);
			st->Get(14, BodyPart);
			st->Get(15, AETitle);
			st->Get(16, Institution);
			st->Get(17, StudyLevel);
			//new
			st->Get(18, nOrderKey);
			st->Get(19, nMergeKey);
			st->Get(20, RegistrationNo);
			st->Get(21, nAssignedUserkey);
			st->Get(22, AssignedUserName);
			st->Get(23, nPriority);
			st->Get(24, nMemoKey);
			st->Get(25, RequestDepartment);
			st->Get(26, nReferDoctorKey);
			st->Get(27, ReferDoctorName);
			st->Get(28, nConsultDoctorKey);
			st->Get(29, ConsultDoctorName);
			st->Get(30, nAttendDoctorKey);
			st->Get(31, AttendDoctorName);
			st->Get(32, Specialty);
			st->Get(33, SpecialNeeds);
			st->Get(34, Comments);
			st->Get(35, Reserved1);
			st->Get(36, Reserved2);
			st->Get(37, Reserved3);
			st->Get(38, UpdateDttm);

			studyContent.m_nStudyKey = nStudyKey;
			studyContent.m_strPatientID = UTF82W_EX(PatientID);
			studyContent.m_strPatientName = UTF82W_EX(Patientname);
			studyContent.m_strPatientSex = UTF82W_EX(PatientSex);
			studyContent.m_strPatientAge = UTF82W_EX(PatientAge);

			if (PatientBirthDttm.GetDate() > 0)
			{
				studyContent.m_strPatientBirthDate = GetDttmStr(PatientBirthDttm);
				studyContent.m_strPatientBirthDate = studyContent.m_strPatientBirthDate.Left(10);
			}

			studyContent.m_strStudyInstanceUID = UTF82W_EX(StudyInstanceUID);

			if (StudyDttm.GetDate() > 0)
				studyContent.m_strStudyDttm = GetDttmStr(StudyDttm);

			studyContent.m_strAccessNo = UTF82W_EX(AccessNo);
			studyContent.m_strStudyDesc = UTF82W_EX(StudyDesc);
			studyContent.m_nSeriesCount = SeriesCount;
			studyContent.m_nImageCount = ImageCount;
			studyContent.m_strModality = UTF82W_EX(Modality);
			studyContent.m_strBodyPart = UTF82W_EX(BodyPart);
			studyContent.m_strAETitle = UTF82W_EX(AETitle);
			studyContent.m_strInstitution = UTF82W_EX(Institution);
			studyContent.m_nStudyLevel = StudyLevel;
			studyContent.TransStudyLevel();
			// new
			studyContent.m_nOrderKey = nOrderKey;
			studyContent.m_nMergeKey = nMergeKey;
			studyContent.m_strRegistrationNo = UTF82W_EX(RegistrationNo);
			studyContent.m_nAssignedUserKey = nAssignedUserkey;
			studyContent.m_strAssignedUserName = UTF82W_EX(AssignedUserName);
			studyContent.m_nPriority = nPriority;
			studyContent.m_nMemoKey = nMemoKey;
			studyContent.m_strRequestDepartment = UTF82W_EX(RequestDepartment);
			studyContent.m_nReferDoctorKey = nReferDoctorKey;
			studyContent.m_strReferDoctorName = UTF82W_EX(ReferDoctorName);
			studyContent.m_nConsultDoctorKey = nConsultDoctorKey;
			studyContent.m_strConsultDoctorName = UTF82W_EX(ConsultDoctorName);
			studyContent.m_nAttendDoctorKey = nAttendDoctorKey;
			studyContent.m_strAttendDoctorName = UTF82W_EX(AttendDoctorName);
			studyContent.m_strSpecialty = UTF82W_EX(Specialty);
			studyContent.m_strSpecialNeeds = UTF82W_EX(SpecialNeeds);
			studyContent.m_strComments = UTF82W_EX(Comments);
			studyContent.m_strReserved1 = UTF82W_EX(Reserved1);
			studyContent.m_strReserved2 = UTF82W_EX(Reserved2);
			studyContent.m_strReserved3 = UTF82W_EX(Reserved3);
			if (UpdateDttm.GetDate() > 0)
				studyContent.m_strUpdateDttm = GetDttmStr(UpdateDttm);

			nStudyKey = -1;
			ZeroMemory(PatientID, 40);
			ZeroMemory(Patientname, 70);
			ZeroMemory(PatientSex, 10);
			ZeroMemory(PatientAge, 10);
			PatientBirthDttm.Clear();
			ZeroMemory(StudyInstanceUID, 70);
			StudyDttm.Clear();
			ZeroMemory(AccessNo, 40);
			ZeroMemory(StudyDesc, 70);
			int SeriesCount = 0;
			int ImageCount = 0;
			ZeroMemory(Modality, 20);
			ZeroMemory(BodyPart, 40);
			ZeroMemory(AETitle, 20);
			ZeroMemory(Institution, 40);

			nOrderKey = -1;
			nMergeKey = -1;
			nMemoKey = -1;
			nAssignedUserkey = -1;
			nReferDoctorKey = -1;
			nConsultDoctorKey = -1;
			nAttendDoctorKey = -1;
			nPriority = 1;
			ZeroMemory(RegistrationNo, 32);
			ZeroMemory(RequestDepartment, 32);
			ZeroMemory(AssignedUserName, 32);
			ZeroMemory(ReferDoctorName, 32);
			ZeroMemory(ConsultDoctorName, 32);
			ZeroMemory(AttendDoctorName, 32);
			ZeroMemory(Specialty, 32);
			ZeroMemory(SpecialNeeds, 128);
			ZeroMemory(Comments, 128);
			ZeroMemory(Reserved1, 32);
			ZeroMemory(Reserved2, 12);
			ZeroMemory(Reserved3, 12);
			UpdateDttm.Clear();

			pStudy->m_StudyContent = studyContent;
			pStudyManager->AddStudy(pStudy);
		}
		TICK_END = GetTickCount();
		TRACE(L"SEARCH STUDY - BUILD LIST: %ld\n", TICK_END - TICK_START);

		LeaveCriticalSection(&g_CritFBM);
		//if (nStudyKey == -1) return FALSE;
	}
	catch (IBPP::SQLException& e)
	{
		LeaveCriticalSection(&g_CritFBM);
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

CString CUniFBManager::GetDttmStr(IBPP::Timestamp dttm)
{
	CString strDttm;
	int nYear = 0, nMonth = 0, nDay = 0, nHour = 0, nMin = 0, nSec = 0;

	dttm.GetDate(nYear, nMonth, nDay);
	dttm.GetTime(nHour, nMin, nSec);
	if (nYear != 0 && nMonth != 0 && nDay != 0)
	{
		strDttm.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), nYear, nMonth, nDay, nHour, nMin, nSec);
	}
	return strDttm;
}

BOOL CUniFBManager::GetScheduledProcedureCode(CString strWhere, BOOL bLike)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQueryA, strSPC, strBodyPart, strDesc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nSPCKey = -1;
	char UTF8_ProcdeureCode[48]; ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	char UTF8_ProcdeureDesc[256]; ZeroMemory(UTF8_ProcdeureDesc, sizeof(UTF8_ProcdeureDesc));
	char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();
		if (strWhere == L"")
		{
			strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code order by procedure_code asc;");
		}
		else
		{
			if (bLike == TRUE)
			{
				strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code where procedure_code like '%s", strWhere);
				strQueryA += L"%' order by procedure_code asc;";
			}
			else
			{
				strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code where procedure_code = '%s' order by procedure_code asc;", strWhere);
			}
		}
		
		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairSPC.clear();
		while (st->Fetch())
		{
			st->Get(1, nSPCKey);
			st->Get(2, UTF8_ProcdeureCode);
			st->Get(3, UTF8_ProcdeureDesc);
			st->Get(4, UTF8_BodyPart);

			strSPC = UTF82W_EX(UTF8_ProcdeureCode);
			strDesc = UTF82W_EX(UTF8_ProcdeureDesc);
			strBodyPart = UTF82W_EX(UTF8_BodyPart);

			//pair<__int64, CString> spc;
			//spc.first = nSPCKey;
			//spc.second = strSPC;
			CSpc spc;
			spc.m_nKey = nSPCKey;
			spc.m_strBodyPart = strBodyPart;
			spc.m_strSPC = strSPC;
			spc.m_strDesc = strDesc;

			pBox->m_pUserProfile->m_vPairSPC.push_back(spc);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
CString CUniFBManager::GetScheduledProcedureCodebyDescR(CString strWhere)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQueryA, strSPC, strBodyPart, strDesc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nSPCKey = -1;
	char UTF8_ProcdeureCode[48]; ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	char UTF8_ProcdeureDesc[256]; ZeroMemory(UTF8_ProcdeureDesc, sizeof(UTF8_ProcdeureDesc));
	char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code where procedure_desc = '%s' order by procedure_code asc;", strWhere);

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairSPC.clear();
		while (st->Fetch())
		{
			st->Get(1, nSPCKey);
			st->Get(2, UTF8_ProcdeureCode);
			st->Get(3, UTF8_ProcdeureDesc);
			st->Get(4, UTF8_BodyPart);

			strSPC = UTF82W_EX(UTF8_ProcdeureCode);
			strDesc = UTF82W_EX(UTF8_ProcdeureDesc);
			strBodyPart = UTF82W_EX(UTF8_BodyPart);

			break;
		}
		tr->Commit();
		LeaveCriticalSection(&g_CritFBM);
		return strDesc;
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return strDesc;
	}
	LeaveCriticalSection(&g_CritFBM);
	return strDesc;
}

BOOL CUniFBManager::GetScheduledProcedureCodebyDesc(CString strWhere, BOOL bLike)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQueryA, strSPC, strBodyPart, strDesc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nSPCKey = -1;
	char UTF8_ProcdeureCode[48]; ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	char UTF8_ProcdeureDesc[256]; ZeroMemory(UTF8_ProcdeureDesc, sizeof(UTF8_ProcdeureDesc));
	char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();
		if (strWhere == L"")
		{
			strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code order by procedure_code asc;");
		}
		else
		{
			if (bLike == TRUE)
			{
				strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code where procedure_desc like '%s", strWhere);
				strQueryA += L"%' order by procedure_code asc;";
			}
			else
			{
				strQueryA.Format(L"select procedure_key, procedure_code, procedure_desc, body_part from procedure_code where procedure_desc = '%s' order by procedure_code asc;", strWhere);
			}
		}

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairSPC.clear();
		while (st->Fetch())
		{
			st->Get(1, nSPCKey);
			st->Get(2, UTF8_ProcdeureCode);
			st->Get(3, UTF8_ProcdeureDesc);
			st->Get(4, UTF8_BodyPart);

			strSPC = UTF82W_EX(UTF8_ProcdeureCode);
			strDesc = UTF82W_EX(UTF8_ProcdeureDesc);
			strBodyPart = UTF82W_EX(UTF8_BodyPart);

			//pair<__int64, CString> spc;
			//spc.first = nSPCKey;
			//spc.second = strSPC;
			CSpc spc;
			spc.m_nKey = nSPCKey;
			spc.m_strBodyPart = strBodyPart;
			spc.m_strSPC = strSPC;
			spc.m_strDesc = strDesc;

			pBox->m_pUserProfile->m_vPairSPC.push_back(spc);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::GetScheduledProcedureCode(CString strProcedureCode, __int64& nSPCKey)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQuery, strSPC, strBodyPart;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	//__int64 nSPCKey = -1;
	//char UTF8_ProcdeureCode[48]; ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();

		strQuery.Format(L"select procedure_key from procedure_code where procedure_code = '%s'", strProcedureCode);
		
		st->Execute(T2UTF8_EX(strQuery));

		pBox->m_pUserProfile->m_vPairSPC.clear();
		while (st->Fetch())
		{
			st->Get(1, nSPCKey);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::GetScheduledProcedureCodeByDesc(CString strProcDesc, __int64& nSPCKey)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQuery, strSPC, strBodyPart;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	//__int64 nSPCKey = -1;
	//char UTF8_ProcdeureCode[48]; ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();

		strQuery.Format(L"select procedure_key from procedure_code where procedure_desc = '%s'", strProcDesc);

		st->Execute(T2UTF8_EX(strQuery));

		pBox->m_pUserProfile->m_vPairSPC.clear();
		while (st->Fetch())
		{
			st->Get(1, nSPCKey);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::InsertScheduledProcedureCode(CString strProcedureCodeName, CString strProcedureDesc, CString strBodyPart)
{
	EnterCriticalSection(&g_CritFBM);
	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

	char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	char UTF8_ProcdeureDesc[256];		ZeroMemory(UTF8_ProcdeureDesc, sizeof(UTF8_ProcdeureDesc));
	char UTF8_BodyPart[48];		ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strProcedureCodeName.GetBufferSetLength(48)));
	strcpy(UTF8_ProcdeureDesc, T2UTF8_EX(strProcedureDesc.GetBufferSetLength(256)));
	strcpy(UTF8_BodyPart, T2UTF8_EX(strBodyPart.GetBufferSetLength(48)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_procedure_code ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_ProcdeureCode);
		st->Set(2, UTF8_ProcdeureDesc);
		st->Set(3, UTF8_BodyPart);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Procedure Fail (%s)", strProcedureCodeName);
			UniTrace(strLog);
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Insert Procedure Fail(%s), Error Message is (%s)", strProcedureCodeName, strError);
		UniTrace(strLog);
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::UpdateScheduledProcedureCode(CString strProcedureCodeName, CString strProcedureDesc, CString strBodyPart)
{

	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

	char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	char UTF8_ProcdeureDesc[256];		ZeroMemory(UTF8_ProcdeureDesc, sizeof(UTF8_ProcdeureDesc));
	char UTF8_BodyPart[48];		ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strProcedureCodeName.GetBufferSetLength(48)));
	strcpy(UTF8_ProcdeureDesc, T2UTF8_EX(strProcedureDesc.GetBufferSetLength(256)));
	strcpy(UTF8_BodyPart, T2UTF8_EX(strBodyPart.GetBufferSetLength(48)));
	
	EnterCriticalSection(&g_CritFBM);
	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure update_procedure_code ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_ProcdeureCode);
		st->Set(2, UTF8_ProcdeureDesc);
		st->Set(3, UTF8_BodyPart);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Update Procedure Fail (%s)", strProcedureCodeName);
			UniTrace(strLog);
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();

	}
	catch (IBPP::Exception& e)
	{
		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Update Procedure Fail(%s), Error Message is (%s)", strProcedureCodeName, strError);
		UniTrace(strLog);
		return FALSE;
		LeaveCriticalSection(&g_CritFBM);
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
// Delete all (in procedure) even though get nSPCKey.
BOOL CUniFBManager::DeleteScheduleProcedureCode(__int64 nSPCKey)
{
	if (nSPCKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;
	__int64 nCodeKey = -1;
	
	nCodeKey = nSPCKey;
	//char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strSPC.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_procedure_code ?;");
		st->Set(1, nCodeKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::InsertAllSPC()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	//vector<pair<__int64, CString>>* pSpc = &pBox->m_pUserProfile->m_vPairSPC;
	vector<CSpc>* pSPC = &pBox->m_pUserProfile->m_vPairSPC;
	if (pSPC != NULL)
	{
		int nCount = pSPC->size();

		for (int i = 0; i < nCount; i++)
		{
			CString strCodeName = pSPC->at(i).m_strSPC;
			CString strBodyPart = pSPC->at(i).m_strBodyPart;
			InsertScheduledProcedureCode(strCodeName, strBodyPart);
		}
	}
	return TRUE;
}
BOOL CUniFBManager::GetBodyPart(CString strWhere)
{
	CString strQueryA, strBP;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nBodyPartKey = -1;
	char UTF8_BodyPart[48]; ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();
		if (strWhere == L"")
		{
			strQueryA.Format(L"select body_part_key, body_part from body_part where (sub_group is null or sub_group < 0) order by body_part asc;");
		}
		else
		{
			strQueryA.Format(L"select body_part_key, body_part from body_part where body_part like '%s", strWhere);
			strQueryA += L"%' and  (sub_group is null or sub_group < 0) order by body_part asc;";
		}

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairBP.clear();
		while (st->Fetch())
		{
			st->Get(1, nBodyPartKey);
			st->Get(2, UTF8_BodyPart);

			strBP = UTF82W_EX(UTF8_BodyPart);

			pair<__int64, CString> bp;
			bp.first = nBodyPartKey;
			bp.second = strBP;

			pBox->m_pUserProfile->m_vPairBP.push_back(bp);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::InsertBodyPart(CString strBodyPart, __int64 nSubGroup)
{
	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

	char UTF8_BodyPart[48];		ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));

	strcpy(UTF8_BodyPart, T2UTF8_EX(strBodyPart.GetBufferSetLength(48)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_bodypart ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_BodyPart);
		st->Set(2, nSubGroup);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert BodyPart Fail");
			UniTrace(strLog);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Insert BodyPart Fail, Error Message is (%s)", strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::DeleteBodyPart(__int64 nBodyPartKey)
{
	if (nBodyPartKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	//char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strSPC.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_bodypart ?;");
		st->Set(1, nBodyPartKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::GetProcedureLinkedBP(__int64 nBP, BOOL bRenew)
{
	CString strQueryA, strProc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nProcKey = -1;
	char UTF8_ProcName[48]; ZeroMemory(UTF8_ProcName, sizeof(UTF8_ProcName));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();

			strQueryA.Format(L"select procedure_key, procedure_name from procedures p join link_bp_proc l \
on p.procedure_key = l.proc_key and l.bp_key = %lld order by procedure_name asc;", nBP);

		st->Execute(T2UTF8_EX(strQueryA));
		if (bRenew == TRUE)
		{
			pBox->m_pUserProfile->m_vPairPC.clear();
		}
		while (st->Fetch())
		{
			st->Get(1, nProcKey);
			st->Get(2, UTF8_ProcName);

			strProc = UTF82W_EX(UTF8_ProcName);

			pair<__int64, CString> proc;
			proc.first = nProcKey;
			proc.second = strProc;

			pBox->m_pUserProfile->m_vPairPC.push_back(proc);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::GetSubBodyPartList(__int64 nKey)
{
	CString strQueryA, strSubBodyPart;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nBodyPartKey = -1;
	char UTF8_SUB_BODYPART[48]; ZeroMemory(UTF8_SUB_BODYPART, sizeof(UTF8_SUB_BODYPART));
	UTF8_CONVERSION_EX;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();
		strQueryA.Format(L"select body_part_key, body_part from body_part where (sub_group is not null or sub_group > -1) \
 and sub_group = %lld order by body_part asc;", nKey);

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairSBP.clear();

		while (st->Fetch())
		{
			st->Get(1, nBodyPartKey);
			st->Get(2, UTF8_SUB_BODYPART);

			strSubBodyPart = UTF82W_EX(UTF8_SUB_BODYPART);

			pair<__int64, CString> sbp;
			sbp.first = nBodyPartKey;
			sbp.second = strSubBodyPart;

			pBox->m_pUserProfile->m_vPairSBP.push_back(sbp);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::InsertProcedure(CString strProcedure)
{
	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

	char UTF8_ProcName[48];		ZeroMemory(UTF8_ProcName, sizeof(UTF8_ProcName));
	//char UTF8_BodyPart[48];		ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	strcpy(UTF8_ProcName, T2UTF8_EX(strProcedure.GetBufferSetLength(48)));
	//strcpy(UTF8_BodyPart, T2UTF8_EX(strBodyPart.GetBufferSetLength(48)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_procedure ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_ProcName);
		//st->Set(2, UTF8_BodyPart);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Procedure Fail");
			UniTrace(strLog);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Insert Procedure Fail, Error Message is (%s)", strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}


BOOL CUniFBManager::DeleteProcedure(__int64 nProcKey)
{
	if (nProcKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	//char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strSPC.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_procedure ?;");
		st->Set(1, nProcKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::InsertLinkBPProc(__int64 nBP, __int64 nProc)
{
	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_link_bp_proc ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, nBP);
		st->Set(2, nProc);

		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Link BP Procedure Fail");
			UniTrace(strLog);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Insert Link BP Procedure Fail, Error Message is (%s)", strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::GetProcKey(CString strProc, __int64* nKey)
{
	EnterCriticalSection(&g_CritFBM);

	CString strQueryA;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nProcKey = -1;
	
	UTF8_CONVERSION_EX;// UTF8 변환 

	char UTF8_ProcName[48]; ZeroMemory(UTF8_ProcName, sizeof(UTF8_ProcName));
	strcpy(UTF8_ProcName, T2UTF8_EX(strProc.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();

		strQueryA.Format(L"select procedure_key from procedures where procedure_name = '%s' ;", strProc);

		st->Execute(T2UTF8_EX(strQueryA));

		while (st->Fetch())
		{
			st->Get(1, nProcKey);
			(*nKey) = nProcKey;
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::InsertLinkSPCProc(__int64 nSPC, __int64 nProc,  int nIndex)
{
	EnterCriticalSection(&g_CritFBM);
	CString str, strLog;
	int nReturn = 0, nCount = 0;
	UTF8_CONVERSION_EX;// UTF8 변환 

					   // Transaction 설정, write 모드
					   //IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_link_spc_proc ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, nSPC);
		st->Set(2, nProc);
		st->Set(3, nIndex);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Link SPC Procedure Fail");
			UniTrace(strLog);
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{

		(tr)->Rollback();
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"Insert Link SPC Procedure Fail, Error Message is (%s)", strError);
		UniTrace(strLog);
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::GetProcedureLinkedSPC(__int64 nSPC)
{
	CString strQueryA, strProc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nProcKey = -1;
	int nIndex = -1;
	char UTF8_ProcName[48]; ZeroMemory(UTF8_ProcName, sizeof(UTF8_ProcName));
	UTF8_CONVERSION_EX;

	EnterCriticalSection(&g_CritFBM);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();

		strQueryA.Format(L"select procedure_key, procedure_name, l.proc_index from procedures p join link_spc_proc l \
on p.procedure_key = l.proc_key and l.spc_key = %lld order by l.proc_index asc;", nSPC);

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairPS.clear();
		while (st->Fetch())
		{
			st->Get(1, nProcKey);
			st->Get(2, UTF8_ProcName);
			st->Get(3, nIndex);

			strProc = UTF82W_EX(UTF8_ProcName);

			pair<__int64, CString> proc;
			proc.first = nProcKey;
			proc.second = strProc;

			pBox->m_pUserProfile->m_vPairPS.push_back(proc);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::GetProcedureLinkedSPC(__int64 nSPC, vector<pair<__int64, CString>> &proc)
{
	CString strQueryA, strProc;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	__int64 nProcKey = -1;
	int nIndex = -1;
	char UTF8_ProcName[48]; ZeroMemory(UTF8_ProcName, sizeof(UTF8_ProcName));
	UTF8_CONVERSION_EX;
	EnterCriticalSection(&g_CritFBM);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();

		strQueryA.Format(L"select procedure_key, procedure_name, l.proc_index from procedures p join link_spc_proc l \
on p.procedure_key = l.proc_key and l.spc_key = %lld order by l.proc_index asc;", nSPC);

		st->Execute(T2UTF8_EX(strQueryA));

		pBox->m_pUserProfile->m_vPairPS.clear();
		while (st->Fetch())
		{
			st->Get(1, nProcKey);
			st->Get(2, UTF8_ProcName);
			st->Get(3, nIndex);

			strProc = UTF82W_EX(UTF8_ProcName);

			pair<__int64, CString> step;
			step.first = nProcKey;
			step.second = strProc;

			proc.push_back(step);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::DeleteProcedureInLinkedSPC(__int64 nSPC, __int64 nProc)
{
	if (nSPC < 0 || nProc < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	//char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strSPC.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_link_spc_proc ?, ?;");
		st->Set(1, nSPC);
		st->Set(2, nProc);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::DeleteAllProcedureInLinkedSPC(__int64 nSPC)
{
	if (nSPC < 0 ) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	//char UTF8_ProcdeureCode[48];		ZeroMemory(UTF8_ProcdeureCode, sizeof(UTF8_ProcdeureCode));
	//strcpy(UTF8_ProcdeureCode, T2UTF8_EX(strSPC.GetBufferSetLength(48)));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_link_spc_all_proc ?;");
		st->Set(1, nSPC);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::BuildStudy(CStudy* pStudy)
{
	__int64 nStudyKey = 0;
	CString strValue;
	strValue = pStudy->GetStudyContent(STUDY_KEY);
	nStudyKey = _tstoi64(strValue);
	if (pStudy->m_pSeriesList->GetCount() == 0)
	{
		CString strLog;

		if (BuildSeries(strValue, pStudy) == FALSE)
			return FALSE;

		return TRUE;
	}
	else
		return FALSE;
}

BOOL CUniFBManager::BuildSeries(CString strStudyKey, CStudy* pStudy)
{
	EnterCriticalSection(&g_CritFBM);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (strStudyKey.IsEmpty() || pStudy == NULL)
		return FALSE;
	CObList* pSeriesList = NULL;
	CString strResult;
	CStringA strQueryA, strStudyKeyA;
	CSeries* pSeries = NULL;

	pSeriesList = pStudy->m_pSeriesList;
	__int64 nSeriesKey = -1;
	__int64 nStudyKey = -1;
	int		nSeriesNo = 0;
	int		nImageCount = 0;
	IBPP::Timestamp SeriesDttm; SeriesDttm.Clear();

	UTF8_CONVERSION_EX;
	char SeriesInstanceUID[70];	ZeroMemory(SeriesInstanceUID, 70);
	char SeriesDesc[70];		ZeroMemory(SeriesDesc, 70);

	strStudyKeyA = strStudyKey;
	strQueryA.Format("select series_key, study_key, series_instance_uid, series_no, series_dttm, series_desc, image_count from series \
 where study_key = %s order by series_no asc", strStudyKeyA);

	CString strLog, strQuery;
	strQuery = strQueryA;
	//	strLog.Format(_T("Build Series (1/2) : Query is %s"), strQuery);
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{

		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, nSeriesKey);
			st->Get(2, nStudyKey);
			st->Get(3, SeriesInstanceUID);
			st->Get(4, nSeriesNo);
			st->Get(5, SeriesDttm);
			st->Get(6, SeriesDesc);
			st->Get(7, nImageCount);

			pSeries = new CSeries;
			pSeries->Initialize();

			pSeries->m_SeriesContent.m_nSeriesKey = nSeriesKey;
			pSeries->m_SeriesContent.m_nSeriesNo = nSeriesNo;
			pSeries->m_SeriesContent.m_nStudyKey = nStudyKey;
			if (SeriesDttm.GetDate() > 0)
			{
				pSeries->m_SeriesContent.m_strSeriesDttm = GetDttmStr(SeriesDttm);
			}
			pSeries->m_SeriesContent.m_strSeriesInstanceUID = UTF82W_EX(SeriesInstanceUID);
			pSeries->m_SeriesContent.m_nImageCount = nImageCount;
			pSeries->m_SeriesContent.m_strSeriesDesc = UTF82W_EX(SeriesDesc);
			pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
			CProcedure* pProc = pBox->GetProcM()->GetProc(pSeries->m_SeriesContent.m_strSeriesDesc);
			if (pProc != NULL)
			{
				*(pSeries->m_pProc) = *pProc;
			}
			else
			{
				CString strMsg = pBox->LS(MSG_UNREG_SERIES_DESC);
				LeaveCriticalSection(&g_CritFBM);
				AfxMessageBox(strMsg);
				return FALSE;
			}

			pSeries->SetImageProcessingParameters();

			pSeriesList->AddTail(pSeries);

			//strLog.Format(_T("Build Series (2/2) : Series Key - %lld, Study Key - %lld, S UID - %s"), nSeriesKey, nStudyKey, pSeries->m_SeriesContent.m_strSeriesInstanceUID);
			//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

			TCHAR seriesKey[32];  ZeroMemory(seriesKey, 32);
			_itow(nSeriesKey, seriesKey, 10);

			DWORD TICK_START = GetTickCount();

			BuildImageObject(seriesKey, pSeries);

			BuildImageAttribute(seriesKey, pSeries->m_pImageObjectList);

			BuildImagePresentation(seriesKey, pSeries->m_pImageObjectList);

			DWORD TICK_END = GetTickCount();
			TRACE(L"GetImageObject: %ld\n", TICK_END - TICK_START);
			//Initialize variable
			pSeries = NULL;
			nSeriesKey = -1;
			nStudyKey = -1;
			nSeriesNo = 0;
			nImageCount = 0;
			SeriesDttm.Clear();
			ZeroMemory(SeriesInstanceUID, 70);
			ZeroMemory(SeriesDesc, 70);
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}
BOOL CUniFBManager::BuildImageObject(CString strSeriesKey, CSeries* pSeries)
{
	if (strSeriesKey.IsEmpty() || pSeries == NULL)
		return FALSE;

	CString strResult;
	CStringA strQueryA, strSeriesKeyA;
	CObList* pImageObjectList = NULL;
	CImageObject* pImageObject = NULL;

	pImageObjectList = pSeries->m_pImageObjectList;

	__int64 nObjectKey = -1;
	__int64 nStudyKey = -1;
	__int64 nSeriesKey = -1;
	__int64 nImageKey = -1;
	UTF8_CONVERSION_EX;
	char SOPInstanceUID[70]; ZeroMemory(SOPInstanceUID, 70);
	char ObjectFullPath[70]; ZeroMemory(ObjectFullPath, 70);
	char ObjectFileName[140]; ZeroMemory(ObjectFileName, 140);
	char ObjectPath[70]; ZeroMemory(ObjectPath, 70);
	char VolumeCode[12]; ZeroMemory(VolumeCode, 12);
	char Sent[16]; ZeroMemory(Sent, 16);
	strSeriesKeyA = strSeriesKey;
	strQueryA.Format("select object_key, study_key, series_key, image_key, sop_instance_uid, object_fullpath, object_filename, object_path, volume_code, sent from object \
where series_key = %s", strSeriesKeyA);

	CString strLog, strQuery;
	strQuery = strQueryA;
	//	strLog.Format(_T("Build Image Object (1/2) : Query is %s"), strQuery);
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{

		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, nObjectKey);
			st->Get(2, nStudyKey);
			st->Get(3, nSeriesKey);
			st->Get(4, nImageKey);
			st->Get(5, SOPInstanceUID);
			st->Get(6, ObjectFullPath);
			st->Get(7, ObjectFileName);
			st->Get(8, ObjectPath);
			st->Get(9, VolumeCode);
			st->Get(10, Sent);

			pImageObject = new CImageObject;

			pImageObject->m_ObjectContent.m_nObjectKey = nObjectKey;
			pImageObject->m_ObjectContent.m_nStudyKey = nStudyKey;
			pImageObject->m_ObjectContent.m_nSeriesKey = nSeriesKey;
			pImageObject->m_ObjectContent.m_nImageKey = nImageKey;
			pImageObject->m_ObjectContent.m_strSOPInstanceUID = UTF82W_EX(SOPInstanceUID);
			pImageObject->m_ObjectContent.m_strFullPath = UTF82W_EX(ObjectFullPath);
			pImageObject->m_ObjectContent.m_strFilename = UTF82W_EX(ObjectFileName);
			pImageObject->m_ObjectContent.m_strObjectPath = UTF82W_EX(ObjectPath);
			pImageObject->m_ObjectContent.m_strVolumeCode = UTF82W_EX(VolumeCode);
			pImageObject->m_ObjectContent.m_nVolCode = _tstoi(pImageObject->m_ObjectContent.m_strVolumeCode);
			pImageObject->m_ObjectContent.m_strModality = pSeries->m_SeriesContent.m_strModality;
			pImageObject->m_ObjectContent.m_strSent = UTF82W_EX(Sent);

			//Free Path Under Installation.
			pImageObject->m_ObjectContent.m_strFullPath = g_strImage + pImageObject->m_ObjectContent.m_strObjectPath;
			//if (m_bNetwork == TRUE)
			//{
			//	pImageObject->m_ObjectContent.m_strFullPath = L"\\\\" + pImageObject->m_ObjectContent.m_strFullPath;
			//}

			pImageObjectList->AddTail(pImageObject);
			//			DWORD TICK_START = GetTickCount();

			//		BuildImageAttribute(nObjectKey, pImageObject);

			//			DWORD TICK_END = GetTickCount();
			//			TRACE(L"GetImageObject: %ld\n", TICK_END - TICK_START);


			//			strLog.Format(_T("Build Image Object (2/2) : Object key - %lld, SeriesKey - %lld, S UID - %s, "), nObjectKey, nSeriesKey, pImageObject->m_ObjectContent.m_strSOPInstanceUID);
			//	/		((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

			//Initialize variable
			pImageObject = NULL;
			nObjectKey = -1;
			nStudyKey = -1;
			nSeriesKey = -1;
			nImageKey = -1;

			ZeroMemory(SOPInstanceUID, 70);
			ZeroMemory(ObjectFullPath, 70);
			ZeroMemory(ObjectFileName, 140);
			ZeroMemory(ObjectPath, 70);
			ZeroMemory(VolumeCode, 12);
			ZeroMemory(Sent, 16);
		}
		tr->Commit();

	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::BuildImageAttribute(__int64 nImageObjectKey, CImageObject* pImageObject)
{
	if (nImageObjectKey < 1 || pImageObject == NULL)
		return FALSE;

	CString strResult, strImageObjectKey;
	CStringA strQueryA, strImageObjectKeyA;
	UTF8_CONVERSION_EX;
	//char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	//char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_IMAGE_POSITION[96];		ZeroMemory(UTF8_IMAGE_POSITION, sizeof(UTF8_IMAGE_POSITION));
	char UTF8_IMAGE_ORIENTATION[96];	ZeroMemory(UTF8_IMAGE_ORIENTATION, sizeof(UTF8_IMAGE_ORIENTATION));
	char UTF8_PHOTO_INTERPRET[16];		ZeroMemory(UTF8_PHOTO_INTERPRET, sizeof(UTF8_PHOTO_INTERPRET));
	char UTF8_ANNOTATION[32000];		ZeroMemory(UTF8_ANNOTATION, sizeof(UTF8_ANNOTATION));
	IBPP::Timestamp tsImageDttm;
	int nImageKey = -1;
	int nImageNo = 0;
	int nWindowCenter = 0;
	int nWindowWidth = 0;
	float fPixelSpacingX = 0.0;
	float fPixelSpacingY = 0.0;
	int nBitAllocated = 0;
	int nBitStored = 0;
	int nHighBit = 0;
	int nSamplePerPixel = 0;
	int nNoFrame = 0;
	float fSliceThickness = 0.0;
	int nKeyMark = 0;
	int nUserControl = 0;

	strImageObjectKey.Format(_T("%lld"), nImageObjectKey);
	strImageObjectKeyA = strImageObjectKey;
	strQueryA.Format("select image_key, image_no, image_dttm, photometric_interpret, window_center, window_width,\
pixelspacing_x, pixelspacing_y, bit_allocated, bit_stored, high_bit, sample_per_pixel, no_frame, image_position,\
image_orientation, slice_thickness, annotation, key_mark, user_control from image where object_key=%s", strImageObjectKeyA);

	CString strLog, strQuery;
	strQuery = strQueryA;
	//	strLog.Format(_T("Build Image Attribute (1/2) : Query is %s"), strQuery);
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	//IBPP::Blob b1 = IBPP::BlobFactory(st->DatabasePtr(), st->TransactionPtr());
	//b1->Create();
	//b1->Write();
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, nImageKey);
			st->Get(2, nImageNo);
			st->Get(3, tsImageDttm);
			st->Get(4, UTF8_PHOTO_INTERPRET);
			st->Get(5, nWindowCenter);
			st->Get(6, nWindowWidth);
			st->Get(7, fPixelSpacingX);
			st->Get(8, fPixelSpacingY);
			st->Get(9, nBitAllocated);
			st->Get(10, nBitStored);
			st->Get(11, nHighBit);
			st->Get(12, nSamplePerPixel);
			st->Get(13, nNoFrame);
			st->Get(14, UTF8_IMAGE_POSITION);
			st->Get(15, UTF8_IMAGE_ORIENTATION);
			st->Get(16, fSliceThickness);
			st->Get(17, UTF8_ANNOTATION);
			st->Get(18, nKeyMark);
			st->Get(19, nUserControl);

			pImageObject->m_ObjectContent.m_nImageKey = nImageKey;
			pImageObject->m_ObjectContent.m_nImageNo = nImageNo;
			if (tsImageDttm.GetDate() > 0) pImageObject->m_ObjectContent.m_strImageDttm = GetDttmStr(tsImageDttm);
			pImageObject->m_ObjectContent.m_strPhotometricInterpret = UTF82W_EX(UTF8_PHOTO_INTERPRET);
			pImageObject->m_ObjectContent.m_nWindowCenter = nWindowCenter;
			pImageObject->m_ObjectContent.m_nWindowWidth = nWindowWidth;
			pImageObject->m_ObjectContent.m_fPixelSpacingX = fPixelSpacingX;
			pImageObject->m_ObjectContent.m_fPixelSpacingY = fPixelSpacingY;
			pImageObject->m_ObjectContent.m_nBitAllocated = nBitAllocated;
			pImageObject->m_ObjectContent.m_nBitStored = nBitStored;
			pImageObject->m_ObjectContent.m_nHighBit = nHighBit;
			pImageObject->m_ObjectContent.m_nSamplePerPixel = nSamplePerPixel;
			pImageObject->m_ObjectContent.m_nNoFrame = nNoFrame;
			pImageObject->m_ObjectContent.m_strImagePosition = UTF82W_EX(UTF8_IMAGE_POSITION);
			pImageObject->m_ObjectContent.m_strImageOrientation = UTF82W_EX(UTF8_IMAGE_ORIENTATION);
			pImageObject->m_ObjectContent.m_fSliceThickness = fSliceThickness;
			pImageObject->m_ObjectContent.m_strAnnotation = UTF82W_EX(UTF8_ANNOTATION);
			pImageObject->m_ObjectContent.m_nKeyMark = nKeyMark;
			pImageObject->m_ObjectContent.m_nUserControl = nUserControl;
			if (nUserControl > 0)
			{
				BuildImagePresentation(nImageKey, pImageObject);
			}
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::BuildImageAttribute(CString strSeriesKey, CObList* pImageObjectList)
{
	if (strSeriesKey.IsEmpty() || pImageObjectList == NULL)
		return FALSE;

	CString strResult, strImageObjectKey;
	CStringA strQueryA, strImageObjectKeyA, strSeriesKeyA;
	UTF8_CONVERSION_EX;
	//char UTF8_SOPInstanceUID[64];		ZeroMemory(UTF8_SOPInstanceUID, sizeof(UTF8_SOPInstanceUID));
	//char UTF8_SOPClassUID[64];			ZeroMemory(UTF8_SOPClassUID, sizeof(UTF8_SOPClassUID));
	char UTF8_IMAGE_POSITION[96];		ZeroMemory(UTF8_IMAGE_POSITION, sizeof(UTF8_IMAGE_POSITION));
	char UTF8_IMAGE_ORIENTATION[96];	ZeroMemory(UTF8_IMAGE_ORIENTATION, sizeof(UTF8_IMAGE_ORIENTATION));
	char UTF8_PHOTO_INTERPRET[16];		ZeroMemory(UTF8_PHOTO_INTERPRET, sizeof(UTF8_PHOTO_INTERPRET));
	char UTF8_ANNOTATION[32000];		ZeroMemory(UTF8_ANNOTATION, sizeof(UTF8_ANNOTATION));
	IBPP::Timestamp tsImageDttm;
	int nImageKey = -1;
	int nImageNo = 0;
	int nWindowCenter = 0;
	int nWindowWidth = 0;
	float fPixelSpacingX = 0.0;
	float fPixelSpacingY = 0.0;
	int nBitAllocated = 0;
	int nBitStored = 0;
	int nHighBit = 0;
	int nSamplePerPixel = 0;
	int nNoFrame = 0;
	float fSliceThickness = 0.0;
	int nKeyMark = 0;
	int nUserControl = 0;

	//__int64 nSeriesKey = 0;
	//nSeriesKey = _tstoll(strSeriesKey);
	//strSeriesKeyA.Format("%lld", nSeriesKey);

	strSeriesKeyA = strSeriesKey;
	
	/*
	strQueryA.Format("select image_key, image_no, image_dttm, photometric_interpret, window_center, window_width,\
	pixelspacing_x, pixelspacing_y, bit_allocated, bit_stored, high_bit, sample_per_pixel, no_frame, image_position,\
	image_orientation, slice_thickness, annotation, key_mark, user_control from image where object_key in \
	(select object_key from object where series_key = %s)", strSeriesKeyA);
	*/
	strQueryA.Format("select i.image_key, i.image_no, i.image_dttm, i.photometric_interpret, i.window_center, i.window_width,\
i.pixelspacing_x, i.pixelspacing_y, i.bit_allocated, i.bit_stored, i.high_bit, i.sample_per_pixel, i.no_frame, i.image_position,\
i.image_orientation, i.slice_thickness, i.annotation, i.key_mark, i.user_control \
from image i join object o on i.object_key = o.object_key join series s on o.series_key = s.series_key where s.series_key = %s", strSeriesKeyA);


	CString strLog, strQuery;
	strQuery = strQueryA;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	CImageObject* pImageObject = NULL;

	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, nImageKey);
			st->Get(2, nImageNo);
			st->Get(3, tsImageDttm);
			st->Get(4, UTF8_PHOTO_INTERPRET);
			st->Get(5, nWindowCenter);
			st->Get(6, nWindowWidth);
			st->Get(7, fPixelSpacingX);
			st->Get(8, fPixelSpacingY);
			st->Get(9, nBitAllocated);
			st->Get(10, nBitStored);
			st->Get(11, nHighBit);
			st->Get(12, nSamplePerPixel);
			st->Get(13, nNoFrame);
			st->Get(14, UTF8_IMAGE_POSITION);
			st->Get(15, UTF8_IMAGE_ORIENTATION);
			st->Get(16, fSliceThickness);
			st->Get(17, UTF8_ANNOTATION);
			st->Get(18, nKeyMark);
			st->Get(19, nUserControl);

			POSITION pos = pImageObjectList->GetHeadPosition();
			while (pos)
			{
				pImageObject = (CImageObject*)pImageObjectList->GetNext(pos);
				if (pImageObject->m_ObjectContent.m_nImageKey == nImageKey)
				{
					break;
				}
			}

			pImageObject->m_ObjectContent.m_nImageKey = nImageKey;
			pImageObject->m_ObjectContent.m_nImageNo = nImageNo;
			if (tsImageDttm.GetDate() > 0) pImageObject->m_ObjectContent.m_strImageDttm = GetDttmStr(tsImageDttm);
			pImageObject->m_ObjectContent.m_strPhotometricInterpret = UTF82W_EX(UTF8_PHOTO_INTERPRET);
			pImageObject->m_ObjectContent.m_nWindowCenter = nWindowCenter;
			pImageObject->m_ObjectContent.m_nWindowWidth = nWindowWidth;
			pImageObject->m_ObjectContent.m_fPixelSpacingX = fPixelSpacingX;
			pImageObject->m_ObjectContent.m_fPixelSpacingY = fPixelSpacingY;
			pImageObject->m_ObjectContent.m_nBitAllocated = nBitAllocated;
			pImageObject->m_ObjectContent.m_nBitStored = nBitStored;
			pImageObject->m_ObjectContent.m_nHighBit = nHighBit;
			pImageObject->m_ObjectContent.m_nSamplePerPixel = nSamplePerPixel;
			pImageObject->m_ObjectContent.m_nNoFrame = nNoFrame;
			pImageObject->m_ObjectContent.m_strImagePosition = UTF82W_EX(UTF8_IMAGE_POSITION);
			pImageObject->m_ObjectContent.m_strImageOrientation = UTF82W_EX(UTF8_IMAGE_ORIENTATION);
			pImageObject->m_ObjectContent.m_fSliceThickness = fSliceThickness;
			pImageObject->m_ObjectContent.m_strAnnotation = UTF82W_EX(UTF8_ANNOTATION);
			pImageObject->m_ObjectContent.m_nKeyMark = nKeyMark;
			pImageObject->m_ObjectContent.m_nUserControl = nUserControl;
			//if (nUserControl > 0)
			//{
			//	BuildImagePresentation(nImageKey, pImageObject);
			//}
			ZeroMemory(UTF8_IMAGE_POSITION, sizeof(UTF8_IMAGE_POSITION));
			ZeroMemory(UTF8_IMAGE_ORIENTATION, sizeof(UTF8_IMAGE_ORIENTATION));
			ZeroMemory(UTF8_PHOTO_INTERPRET, sizeof(UTF8_PHOTO_INTERPRET));
			ZeroMemory(UTF8_ANNOTATION, sizeof(UTF8_ANNOTATION));
			tsImageDttm.Clear();
			nImageKey = -1;
			nImageNo = 0;
			nWindowCenter = 0;
			nWindowWidth = 0;
			fPixelSpacingX = 0.0;
			fPixelSpacingY = 0.0;
			nBitAllocated = 0;
			nBitStored = 0;
			nHighBit = 0;
			nSamplePerPixel = 0;
			nNoFrame = 0;
			fSliceThickness = 0.0;
			nKeyMark = 0;
			nUserControl = 0;

			pImageObject = NULL;
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}


BOOL CUniFBManager::BuildImagePresentation(__int64 nImageKey, CImageObject* pImageObject)
{
	if (nImageKey < 1 || pImageObject == NULL)
		return FALSE;

	CString strResult, strImageKey;
	CStringA strQueryA, strImageKeyA;

	float fDisplayRate = 0;
	float fZoomRate = 0;
	int nZoomDiffX = 0;
	int nZoomDiffY = 0;
	int nRotateAngle = 0;
	int nFlip = 0;
	int nReverse = 0;
	int nImageCenterX = 0;
	int nImageCenterY = 0;
	//	int nDisplayL = 0;
	//	int nDisplayT = 0;
	//	int nDisplayR = 0;
	//	int nDisplayB = 0;
	//	int nClientL = 0;
	//	int nClientT = 0;
	//	int nClientR = 0;
	//	int nClientB = 0;
	int nZDiffX = 0;
	int nZDiffY = 0;
	int nPanMoveX = 0;
	int nPanMoveY = 0;
	int nInverse = 0;
	int nClickStartX = 0;
	int nClickStartY = 0;
	int nFitRotate = 0;
	int nFitOffsetX = 0;
	int nFitOffsetY = 0;

	strImageKey.Format(_T("%lld"), nImageKey);
	strImageKeyA = strImageKey;
	strQueryA.Format("select display_rate, zoom_rate, zoom_diffx, zoom_diffy, rotate_angle, flip, reverse, image_centerx, image_centery,\
zdiffx, zdiffy, pan_movex, pan_movey, inverse, zoomclickx, zoomclicky, fit_rotate, fit_offsetx, fit_offsety from image_presentation_status where image_key=%s", strImageKeyA);

	CString strLog, strQuery;
	strQuery = strQueryA;
	//	strLog.Format(_T("Build Image Presentation Status (1/2) : Query is %s"), strQuery);
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, fDisplayRate);
			st->Get(2, fZoomRate);
			st->Get(3, nZoomDiffX);
			st->Get(4, nZoomDiffY);
			st->Get(5, nRotateAngle);
			st->Get(6, nFlip);
			st->Get(7, nReverse);
			st->Get(8, nImageCenterX);
			st->Get(9, nImageCenterY);
			//	st->Get(10, nDisplayL);
			//	st->Get(11, nDisplayT);
			//	st->Get(12, nDisplayR);
			//	st->Get(13, nDisplayB);
			//	st->Get(14, nClientL);
			//	st->Get(15, nClientT);
			//	st->Get(16, nClientR);
			//	st->Get(17, nClientB);
			st->Get(10, nZDiffX);
			st->Get(11, nZDiffY);
			st->Get(12, nPanMoveX);
			st->Get(13, nPanMoveY);
			st->Get(14, nInverse);
			st->Get(15, nClickStartX);
			st->Get(16, nClickStartY);
			st->Get(17, nFitRotate);
			st->Get(18, nFitOffsetX);
			st->Get(19, nFitOffsetY);

			pImageObject->m_CoordinateMsg.m_fDisplayRate = fDisplayRate;
			pImageObject->m_CoordinateMsg.m_fZoomRate = fZoomRate;
			pImageObject->m_CoordinateMsg.m_nZoomDiffX = nZoomDiffX;
			pImageObject->m_CoordinateMsg.m_nZoomDiffY = nZoomDiffY;
			pImageObject->m_CoordinateMsg.m_nRotateAngle = nRotateAngle;
			pImageObject->m_CoordinateMsg.m_bFlip = nFlip;
			pImageObject->m_CoordinateMsg.m_bReverse = nReverse;
			pImageObject->m_CoordinateMsg.m_ptImageCenter.x = nImageCenterX;
			pImageObject->m_CoordinateMsg.m_ptImageCenter.y = nImageCenterY;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.left = nDisplayL;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.top = nDisplayT;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.right = nDisplayR;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.bottom = nDisplayB;
			//pImageObject->m_CoordinateMsg.m_rtClient.left = nClientL;
			//pImageObject->m_CoordinateMsg.m_rtClient.top = nClientT;
			//pImageObject->m_CoordinateMsg.m_rtClient.right = nClientR;
			//pImageObject->m_CoordinateMsg.m_rtClient.bottom = nClientB;
			pImageObject->m_CoordinateMsg.m_nZDiffX = nZDiffX;
			pImageObject->m_CoordinateMsg.m_nZDiffY = nZDiffY;
			pImageObject->m_CoordinateMsg.m_fPanMoveX = (float)nPanMoveX;
			pImageObject->m_CoordinateMsg.m_fPanMoveY = (float)nPanMoveY;
			pImageObject->m_CoordinateMsg.m_bInverse = nInverse;
			pImageObject->m_CoordinateMsg.m_ptClickStart.x = nClickStartX;
			pImageObject->m_CoordinateMsg.m_ptClickStart.y = nClickStartY;
			pImageObject->m_CoordinateMsg.m_bFitRotate = nFitRotate;
			pImageObject->m_CoordinateMsg.m_nFitOffsetX = nFitOffsetX;
			pImageObject->m_CoordinateMsg.m_nFitOffsetY = nFitOffsetY;

		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::BuildImagePresentation(CString strSeriesKey, CObList* pImageObjectList)
{
	if (strSeriesKey.IsEmpty() || pImageObjectList == NULL)
		return FALSE;

	CString strResult, strImageKey;
	CStringA strQueryA, strImageKeyA, strSeriesKeyA;

	float fDisplayRate = 0;
	float fZoomRate = 0;
	int nZoomDiffX = 0;
	int nZoomDiffY = 0;
	int nRotateAngle = 0;
	int nFlip = 0;
	int nReverse = 0;
	int nImageCenterX = 0;
	int nImageCenterY = 0;
	//	int nDisplayL = 0;
	//	int nDisplayT = 0;
	//	int nDisplayR = 0;
	//	int nDisplayB = 0;
	//	int nClientL = 0;
	//	int nClientT = 0;
	//	int nClientR = 0;
	//	int nClientB = 0;
	int nZDiffX = 0;
	int nZDiffY = 0;
	int nPanMoveX = 0;
	int nPanMoveY = 0;
	int nInverse = 0;
	int nClickStartX = 0;
	int nClickStartY = 0;
	int nFitRotate = 0;
	int nFitOffsetX = 0;
	int nFitOffsetY = 0;
	__int64 nImageKey = -1;
	strSeriesKeyA = strSeriesKey;


	//strQueryA.Format("select display_rate, zoom_rate, zoom_diffx, zoom_diffy, rotate_angle, flip, reverse, image_centerx, image_centery,\
	//zdiffx, zdiffy, pan_movex, pan_movey, inverse, zoomclickx, zoomclicky, fit_rotate, fit_offsetx, fit_offsety, image_key from image_presentation_status where image_key in (select image_key from object where series_key = %s)", strSeriesKeyA);

	strQueryA.Format("select ps.display_rate, ps.zoom_rate, ps.zoom_diffx, ps.zoom_diffy, ps.rotate_angle, ps.flip, ps.reverse, ps.image_centerx, ps.image_centery, \
ps.zdiffx, ps.zdiffy, ps.pan_movex, ps.pan_movey, ps.inverse, ps.zoomclickx, ps.zoomclicky, ps.fit_rotate, ps.fit_offsetx, ps.fit_offsety, ps.image_key from image_presentation_status ps join object o on ps.image_key = o.image_key where o.series_key = %s", strSeriesKeyA);
	CString strLog, strQuery;
	strQuery = strQueryA;
	//	strLog.Format(_T("Build Image Presentation Status (1/2) : Query is %s"), strQuery);
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(4, strLog);

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, fDisplayRate);
			st->Get(2, fZoomRate);
			st->Get(3, nZoomDiffX);
			st->Get(4, nZoomDiffY);
			st->Get(5, nRotateAngle);
			st->Get(6, nFlip);
			st->Get(7, nReverse);
			st->Get(8, nImageCenterX);
			st->Get(9, nImageCenterY);
			//	st->Get(10, nDisplayL);
			//	st->Get(11, nDisplayT);
			//	st->Get(12, nDisplayR);
			//	st->Get(13, nDisplayB);
			//	st->Get(14, nClientL);
			//	st->Get(15, nClientT);
			//	st->Get(16, nClientR);
			//	st->Get(17, nClientB);
			st->Get(10, nZDiffX);
			st->Get(11, nZDiffY);
			st->Get(12, nPanMoveX);
			st->Get(13, nPanMoveY);
			st->Get(14, nInverse);
			st->Get(15, nClickStartX);
			st->Get(16, nClickStartY);
			st->Get(17, nFitRotate);
			st->Get(18, nFitOffsetX);
			st->Get(19, nFitOffsetY);
			st->Get(20, nImageKey);

			CImageObject* pImageObject = NULL;
			POSITION pos = pImageObjectList->GetHeadPosition();
			while (pos)
			{
				pImageObject = (CImageObject*)pImageObjectList->GetNext(pos);
				if (pImageObject->m_ObjectContent.m_nImageKey == nImageKey)
				{
					break;
				}
			}

			pImageObject->m_CoordinateMsg.m_fDisplayRate = fDisplayRate;
			pImageObject->m_CoordinateMsg.m_fZoomRate = fZoomRate;
			pImageObject->m_CoordinateMsg.m_nZoomDiffX = nZoomDiffX;
			pImageObject->m_CoordinateMsg.m_nZoomDiffY = nZoomDiffY;
			pImageObject->m_CoordinateMsg.m_nRotateAngle = nRotateAngle;
			pImageObject->m_CoordinateMsg.m_bFlip = nFlip;
			pImageObject->m_CoordinateMsg.m_bReverse = nReverse;
			pImageObject->m_CoordinateMsg.m_ptImageCenter.x = nImageCenterX;
			pImageObject->m_CoordinateMsg.m_ptImageCenter.y = nImageCenterY;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.left = nDisplayL;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.top = nDisplayT;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.right = nDisplayR;
			//pImageObject->m_CoordinateMsg.m_rtDisplay.bottom = nDisplayB;
			//pImageObject->m_CoordinateMsg.m_rtClient.left = nClientL;
			//pImageObject->m_CoordinateMsg.m_rtClient.top = nClientT;
			//pImageObject->m_CoordinateMsg.m_rtClient.right = nClientR;
			//pImageObject->m_CoordinateMsg.m_rtClient.bottom = nClientB;
			pImageObject->m_CoordinateMsg.m_nZDiffX = nZDiffX;
			pImageObject->m_CoordinateMsg.m_nZDiffY = nZDiffY;
			pImageObject->m_CoordinateMsg.m_fPanMoveX = (float)nPanMoveX;
			pImageObject->m_CoordinateMsg.m_fPanMoveY = (float)nPanMoveY;
			pImageObject->m_CoordinateMsg.m_bInverse = nInverse;
			pImageObject->m_CoordinateMsg.m_ptClickStart.x = nClickStartX;
			pImageObject->m_CoordinateMsg.m_ptClickStart.y = nClickStartY;
			pImageObject->m_CoordinateMsg.m_bFitRotate = nFitRotate;
			pImageObject->m_CoordinateMsg.m_nFitOffsetX = nFitOffsetX;
			pImageObject->m_CoordinateMsg.m_nFitOffsetY = nFitOffsetY;

		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::DeleteImageObject(__int64 nObjectKey)
{
	if (nObjectKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_object ?;");
		st->Set(1, nObjectKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::DeleteSeries(__int64 nSeriesKey)
{
	if (nSeriesKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_series ?;");
		st->Set(1, nSeriesKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::UpdateAllSeries(CStudy* pStudy)
{
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	if (pStudy != NULL)
	{
		int nCount = pStudy->GetSeriesNum();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			if (UpdateSeries(pSeries, &tr) == FALSE)
			{
				tr->Rollback();
				return FALSE;
			}
		}
		UpdateSeriesImageNo(pStudy);
	}
	tr->Commit();
	return TRUE;
}

BOOL CUniFBManager::UpdateSeries(CSeries* pSeries)
{
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	if (pSeries != NULL)
	{
		if (UpdateSeries(pSeries, &tr) == FALSE)
		{
			tr->Rollback();
			return FALSE;
		}
	}
	tr->Commit();
	return TRUE;
}

BOOL CUniFBManager::UpdateSeries(CSeries* pSeries, IBPP::Transaction* tr)
{

	int nReturn = 0;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;

	char UTF8_SeriesDesc[64];			ZeroMemory(UTF8_SeriesDesc, sizeof(UTF8_SeriesDesc));
	strcpy(UTF8_SeriesDesc, T2UTF8_EX(pSeries->m_SeriesContent.m_strSeriesDesc.GetBufferSetLength(64)));
	/*IBPP::Timestamp tsSeriesdttm;
	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();

	strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	if (pSeries->m_SeriesContent.m_strSeriesDttm.GetLength())
		tsSeriesdttm.SetDate(_tstoi(strDate.Left(4)), _tstoi(strDate.Mid(5, 2)), _tstoi(strDate.Right(2)));
	else
		tsSeriesdttm.SetDate(1900, 1, 1);

	if (strTime.GetLength())
		tsSeriesdttm.SetTime(_tstoi(strTime.Left(2)), _tstoi(strTime.Mid(2, 2)), _tstoi(strTime.Right(2)));*/

	

	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);
	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure update_series_info ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, pSeries->m_SeriesContent.m_nSeriesKey);
		st->Set(2, (int)pSeries->m_SeriesContent.m_nSeriesNo);
		//if (tsSeriesdttm.GetDate() != tsNoDate.GetDate())
		//	st->Set(3, tsSeriesdttm);
		//else
		//	st->SetNull(4);
		st->Set(3, UTF8_SeriesDesc);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		if (nReturn < 0)
		{
			(*tr)->Rollback();
			CString strLog;
			strLog.Format(L"Update Series fail (%s)", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();

		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Update Series fail Series Instance UID is (%s) : Error Msg (%s)", pSeries->m_SeriesContent.m_strSeriesInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::AddSeries(CString strStudyInstanceUID, CSeries* pSeries)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Insert Series : %s", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
	UniTrace(strLog);

	int nReturn = 0;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;


	char UTF8_StudyInstanceUID[64];	ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	char UTF8_SeriesInstanceUID[64];	ZeroMemory(UTF8_SeriesInstanceUID, sizeof(UTF8_SeriesInstanceUID));
	CStringA strSeriesNo;
	CStringA strSeriesNoA;
	IBPP::Timestamp tsSeriesdttm;
	char UTF8_SeriesDesc[64];			ZeroMemory(UTF8_SeriesDesc, sizeof(UTF8_SeriesDesc));
	
	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(strStudyInstanceUID.GetBufferSetLength(64)));
	strcpy(UTF8_SeriesInstanceUID, T2UTF8_EX(pSeries->m_SeriesContent.m_strSeriesInstanceUID.GetBufferSetLength(64)));
	strSeriesNo.Format(("%d"), pSeries->m_SeriesContent.m_nSeriesNo);

	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();
	//strDate.Fromat(Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());


	if (pSeries->m_SeriesContent.m_strSeriesDttm.GetLength())
		tsSeriesdttm.SetDate(_tstoi(strDate.Left(4)), _tstoi(strDate.Mid(5, 2)), _tstoi(strDate.Right(2)));
	else
		tsSeriesdttm.SetDate(1900, 1, 1);

	if (strTime.GetLength())
		tsSeriesdttm.SetTime(_tstoi(strTime.Left(2)), _tstoi(strTime.Mid(2, 2)), _tstoi(strTime.Right(2)));

	strcpy(UTF8_SeriesDesc, T2UTF8_EX(pSeries->m_SeriesContent.m_strSeriesDesc.GetBufferSetLength(64)));


	// Transaction 설정, write 모드
//	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure insert_series ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_StudyInstanceUID);
		st->Set(2, UTF8_SeriesInstanceUID);
		//st->Set(3, strSeriesNo.GetBuffer(0));
		st->Set(3, (int)pSeries->m_SeriesContent.m_nSeriesNo);
		if (tsSeriesdttm.GetDate() != tsNoDate.GetDate())
			st->Set(4, tsSeriesdttm);
		else
			st->SetNull(4);
		st->Set(5, UTF8_SeriesDesc);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Series: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			//(*tr)->Rollback();
			(tr)->Rollback();
			CString strLog;
			strLog.Format(L"Insert Series fail (%s)", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
			UniTrace(strLog);
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		//(*tr)->Rollback();
		(tr)->Rollback();

		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Series fail Series Instance UID is (%s) : Error Msg (%s)", pSeries->m_SeriesContent.m_strSeriesInstanceUID, strError);
		UniTrace(strLog);
		return FALSE;
	}
	catch (...)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::GetSeriesKey(CString strSeriesInstanceUID, __int64* nKey)
{
	CString strQuery;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	__int64 nSeriesKey = -1;

	UTF8_CONVERSION_EX;// UTF8 변환 

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();

		strQuery.Format(L"select series_key from series where series_instance_uid = '%s' ;", strSeriesInstanceUID);

		st->Execute(T2UTF8_EX(strQuery));

		while (st->Fetch())
		{
			st->Get(1, nSeriesKey);
			(*nKey) = nSeriesKey;
		}
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		tr->Rollback();
		return FALSE;
	}
	return TRUE;
}


BOOL CUniFBManager::DeleteStudy(__int64 nStudyKey)
{
	if (nStudyKey < 0) return FALSE;

	UTF8_CONVERSION_EX;

	int nReturn = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_study ?;");
		st->Set(1, nStudyKey);
		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);
		if (nReturn > 0)
		{
			tr->Commit();
			return TRUE;
		}
		else
		{
			tr->Rollback();
			return FALSE;
		}
	}
	catch (IBPP::SQLException& e)
	{
		tr->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::UpdateStudyDelete(__int64 nStudyKey, BOOL bDelete)
{
	int nReturn = 0;

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure update_study_delete ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, nStudyKey);
		st->Set(2, bDelete);

		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			(tr)->Rollback();
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}
BOOL CUniFBManager::UpdateUserPassword(CString strUserID, CString strNewPwd)
{
	CStringA strQueryA, strPatnentNameA;
	__int64 nReturn = -1;
	try
	{
		UTF8_CONVERSION_EX;
		char UserID[32];		ZeroMemory(UserID, 32);
		char Password[24];		ZeroMemory(Password, 24);

		strcpy(UserID, T2UTF8_EX(strUserID.GetBufferSetLength(32)));
		strcpy(Password, T2UTF8_EX(strNewPwd.GetBufferSetLength(24)));


		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

		tr->Start();
		st->Prepare("execute procedure update_user_pwd ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UserID);
		st->Set(2, Password);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			return FALSE;
		}

		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}

	return TRUE;
}
BOOL CUniFBManager::UpdateUserProfile(CString strFilename)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CString strQuery;	CStringA strQueryA;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	strQuery.Format(L"update users set user_profile=? where user_key = %ld;", pBox->m_nUserKey);
	strQueryA = strQuery;

	try
	{
		tr->Start();
		st->Prepare(strQueryA.GetBuffer(0));
		IBPP::Blob b = BlobFactory(m_DB, tr);
		b->Create();
		CFile file;
		file.Open(strFilename, CFile::modeRead | CFile::typeBinary, 0);
		//CFile::typeBinary CFile::typeUnicode
		BYTE buffer[4096];
		DWORD dwRead;

		// Read in 4096-byte blocks, 
		do
		{
			dwRead = file.Read(buffer, 4096);
			if (dwRead > 0)
			{
				b->Write(buffer, dwRead);
			}
		} while (dwRead > 0);

		file.Close();
		b->Close();
		st->Set(1, b);
		st->Execute();
		tr->Commit();
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::SaveUserProfile(CString strFilename)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CString strQuery;	CStringA strQueryA;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	IBPP::Blob b = BlobFactory(m_DB, tr);
	strQuery.Format(L"select user_profile from users where user_key = %ld", pBox->m_nUserKey);
	strQueryA = strQuery;
	BYTE buffer[4096];
	DWORD dwRead;
	CFile file;
	BOOL bFileOpen = FALSE;
	try
	{
		tr->Start();

		st->Prepare(strQueryA.GetBuffer(0));
		st->Execute();

		// Change location of file open because have problem erasing file as 0 byte when db doesn't have data (first start)
		//file.Open(strFilename, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary, 0);
		while (st->Fetch()) {

			st->Get(1, b);
			b->Open();
			while ((dwRead = b->Read(buffer, 4096)) != 0) {
				if (bFileOpen == FALSE)
				{
					file.Open(strFilename, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary, 0);
					bFileOpen = TRUE;
				}

				file.Write(buffer, dwRead);
			}
			b->Close();
		}
		file.Close();
	}
	catch (IBPP::SQLException& e)
	{
		b->Close();
		file.Close();
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	catch (IBPP::LogicException& e)
	{
		b->Close();
		if (bFileOpen)	file.Close();
		(tr)->Rollback();
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::UpdateStudyInfo(CStudy* pStudy)
{
	int nReturn = 0;

	UTF8_CONVERSION_EX;
	char UTF8_PatientID[32];		ZeroMemory(UTF8_PatientID, sizeof(UTF8_PatientID));
	char UTF8_PatientName[64];		ZeroMemory(UTF8_PatientName, sizeof(UTF8_PatientName));
	char UTF8_AccessNo[32];		ZeroMemory(UTF8_AccessNo, sizeof(UTF8_AccessNo));
	char UTF8_PatientSex[8];		ZeroMemory(UTF8_PatientSex, sizeof(UTF8_PatientSex));
	char UTF8_PatientAge[6];		ZeroMemory(UTF8_PatientAge, sizeof(UTF8_PatientAge));
	char UTF8_BodyPart[32];		ZeroMemory(UTF8_BodyPart, sizeof(UTF8_BodyPart));
	char UTF8_StudyDesc[64];		ZeroMemory(UTF8_StudyDesc, sizeof(UTF8_StudyDesc));

	strcpy(UTF8_PatientID, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientID.GetBufferSetLength(sizeof(UTF8_PatientID))));
	strcpy(UTF8_PatientName, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientName.GetBufferSetLength(sizeof(UTF8_PatientName))));
	strcpy(UTF8_AccessNo, T2UTF8_EX(pStudy->m_StudyContent.m_strAccessNo.GetBufferSetLength(sizeof(UTF8_AccessNo))));
	strcpy(UTF8_PatientSex, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientSex.GetBufferSetLength(sizeof(UTF8_PatientSex))));
	strcpy(UTF8_PatientAge, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientAge.GetBufferSetLength(sizeof(UTF8_PatientAge))));
	strcpy(UTF8_BodyPart, T2UTF8_EX(pStudy->m_StudyContent.m_strBodyPart.GetBufferSetLength(sizeof(UTF8_BodyPart))));
	strcpy(UTF8_StudyDesc, T2UTF8_EX(pStudy->m_StudyContent.m_strStudyDesc.GetBufferSetLength(sizeof(UTF8_StudyDesc))));

	IBPP::Timestamp tsPatientBirthdate;
	if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 10)
		tsPatientBirthdate.SetDate(_tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Left(4)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Right(2)));
	else if(pStudy->m_StudyContent.m_strPatientBirthDate.GetLength() == 8)
		tsPatientBirthdate.SetDate(_tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Left(4)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Mid(4, 2)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Right(2)));
	else
		tsPatientBirthdate.SetDate(1900, 1, 1);

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure update_study_info ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, pStudy->m_StudyContent.m_nStudyKey);
		st->Set(2, UTF8_PatientID);
		st->Set(3, UTF8_PatientName);
		st->Set(4, tsPatientBirthdate);
		st->Set(5, UTF8_AccessNo);
		st->Set(6, UTF8_PatientSex);
		st->Set(7, UTF8_PatientAge);
		st->Set(8, UTF8_BodyPart);
		st->Set(9, UTF8_StudyDesc);


		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			(tr)->Rollback();
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::UpdateSeriesImageNo(CStudy* pStudy)
{
	int nReturn = 0;

	UTF8_CONVERSION_EX;

	int nSeriesNo = 0;
	int nImageNo = 0;

	nSeriesNo = pStudy->GetSeriesNum();
	nImageNo = nSeriesNo;	// 1 procedure(series) has 1 image.

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure update_study_series_image_no ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, pStudy->m_StudyContent.m_nStudyKey);
		st->Set(2, nSeriesNo);
		st->Set(3, nImageNo);


		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			(tr)->Rollback();
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::BuildProcedureList()
{
	int nReturn = 0;
	__int64 nIPKey = -1;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	UTF8_CONVERSION_EX;
	char UTF8_PROCEDURE_NAME[48];		ZeroMemory(UTF8_PROCEDURE_NAME, sizeof(UTF8_PROCEDURE_NAME));

	EnterCriticalSection(&g_CritFBM);

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	
	pBox->GetProcM()->Clean();
	pBox->GetProcM()->Initialize();

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		CString strQuery;	CStringA strQueryA;
		strQuery.Format(L"select procedure_name, image_process_key from procedures");
		strQueryA = strQuery;
		st->Prepare(strQueryA.GetBuffer(0));
		st->Execute();

		while (st->Fetch()) {

			CProcedure* pProc = new CProcedure;

			st->Get(1, UTF8_PROCEDURE_NAME);
			st->Get(2, nIPKey);

			pProc->m_strProcName = UTF82W_EX(UTF8_PROCEDURE_NAME);
			pProc->m_nIPKey = nIPKey;
			
			//GetImageProcessingList(pProc);
			
			pBox->GetProcM()->AddProc(pProc);
		}
		CProcedure* pProc = new CProcedure;
		pProc->m_strProcName = L"SAVED";
		pProc->m_nIPKey = 99999;
		pBox->GetProcM()->AddProc(pProc); // for dummy importc
		
		pProc = new CProcedure;
		pProc->m_strProcName = L"STITCHING";
		pProc->m_nIPKey = 999999;
		pBox->GetProcM()->AddProc(pProc); // for dummy import
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::GetImageProcessingList(CProcedure* pProc)
{
	int nReturn = 0;
	__int64 nIPKey = -1;

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	UTF8_CONVERSION_EX;
	char UTF8_PROCEDURE_NAME[48];		ZeroMemory(UTF8_PROCEDURE_NAME, sizeof(UTF8_PROCEDURE_NAME));

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		CString strQuery;	CStringA strQueryA;
		//strQuery.Format(L"select procedure_name, image_process_key from procedures");
		strQueryA = strQuery;
		st->Prepare(strQueryA.GetBuffer(0));
		st->Execute();

		while (st->Fetch()) {

			//CProcedure* pProc = new CProcedure;

			//st->Get(1, UTF8_PROCEDURE_NAME);
			//st->Get(2, nIPKey);

			//pProc->m_strProcName = UTF82W_EX(UTF8_PROCEDURE_NAME);
			//pProc->m_nIPKey = nIPKey;

		}
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::GetProcList(vector<CString>& vProcList)
{
	int nReturn = 0;
	__int64 nIPKey = -1;

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	UTF8_CONVERSION_EX;
	char UTF8_PROCEDURE_NAME[48];		ZeroMemory(UTF8_PROCEDURE_NAME, sizeof(UTF8_PROCEDURE_NAME));

	EnterCriticalSection(&g_CritFBM);

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);
	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		CString strQuery;	CStringA strQueryA;
		strQuery.Format(L"select procedure_name from procedures");
		strQueryA = strQuery;
		st->Prepare(strQueryA.GetBuffer(0));
		st->Execute();

		while (st->Fetch()) {
			st->Get(1, UTF8_PROCEDURE_NAME);
			vProcList.push_back(UTF82W_EX(UTF8_PROCEDURE_NAME));
			ZeroMemory(UTF8_PROCEDURE_NAME, sizeof(UTF8_PROCEDURE_NAME));
		}
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::CheckStudyAcn(CString strAcn, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();

	CString strLog;
	strLog.Format(L"[START] Check Study ACN: %s", strAcn);
	UniTrace(strLog);

	// Select
	CString strQuery;
	CStringA strQueryA, strResultA;
	char ACN[32];  ZeroMemory(ACN, 32);
	__int64 study_key = -1;

	strQuery.Format(_T("select study_key from study where access_no = '%s'"), strAcn.GetBufferSetLength(32));
	strQueryA = strQuery;

	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try {
		//tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, study_key);
		}
		if (study_key == -1)
		{
			CString strLog;
			strLog.Format(L"Check Study fail : There is same ACN(%s)", strAcn);
			UniTrace(strLog);
			return FALSE;
		}
	}
	catch (IBPP::Exception& e)
	{
		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Check Study fail ACN is (%s) : Error Msg (%s)", strAcn, strError);
		UniTrace(strLog);
		return FALSE;
	}
	DWORD TICK_END = GetTickCount();
	TRACE(L"Check Study: %ld\n", TICK_END - TICK_START);
	return TRUE;
}

BOOL CUniFBManager::InsertStudy(CStudy* pStudy, IBPP::Transaction* tr)
{
	DWORD TICK_START = GetTickCount();
	CString strLog;
	strLog.Format(L"[START] Insert Study : Access No is %s", pStudy->m_StudyContent.m_strAccessNo);
	UniTrace(strLog);

	int nReturn = 0;
	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	// UTF8 변환
	UTF8_CONVERSION_EX;
	char UTF8_PatientID[32];				ZeroMemory(UTF8_PatientID, sizeof(UTF8_PatientID));
	char UTF8_PatientName[64];			ZeroMemory(UTF8_PatientName, sizeof(UTF8_PatientName));
	char UTF8_Age[6];						ZeroMemory(UTF8_Age, sizeof(UTF8_Age));
	char UTF8_Sex[8];						ZeroMemory(UTF8_Sex, sizeof(UTF8_Sex));
	IBPP::Timestamp tsBirthdate;
	char UTF8_StudyInstanceUID[64];	ZeroMemory(UTF8_StudyInstanceUID, sizeof(UTF8_StudyInstanceUID));
	IBPP::Timestamp tsStudydttm;
	char UTF8_AccessNo[32];				ZeroMemory(UTF8_AccessNo, sizeof(UTF8_AccessNo));
	char UTF8_StudyDesc[64];			ZeroMemory(UTF8_StudyDesc, sizeof(UTF8_StudyDesc));
	char UTF8_Modality[16];				ZeroMemory(UTF8_Modality, sizeof(UTF8_Modality));
	char UTF8_Bodypart[32];				ZeroMemory(UTF8_Bodypart, sizeof(UTF8_Bodypart));
	char UTF8_AETitle[16];					ZeroMemory(UTF8_AETitle, sizeof(UTF8_AETitle));
	char UTF8_Institution[32];				ZeroMemory(UTF8_Institution, sizeof(UTF8_Institution));
	char UTF8_ProcedureCode[64];		ZeroMemory(UTF8_ProcedureCode, sizeof(UTF8_ProcedureCode));

	strcpy(UTF8_PatientID, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientID.GetBufferSetLength(32)));
	strcpy(UTF8_PatientName, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientName.GetBufferSetLength(64)));
	strcpy(UTF8_Age, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientAge.GetBufferSetLength(6)));
	strcpy(UTF8_Sex, T2UTF8_EX(pStudy->m_StudyContent.m_strPatientSex.GetBufferSetLength(8)));
	if (pStudy->m_StudyContent.m_strPatientBirthDate.GetLength())
		tsBirthdate.SetDate(_tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Left(4)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2)), _tstoi(pStudy->m_StudyContent.m_strPatientBirthDate.Right(2)));
	else
		tsBirthdate.SetDate(1900, 1, 1);
	strcpy(UTF8_StudyInstanceUID, T2UTF8_EX(pStudy->m_StudyContent.m_strStudyInstanceUID.GetBufferSetLength(64)));

	CString strDate, strTime;
	strDate = pStudy->m_StudyContent.m_strStudyDttm.Left(10);
	strTime = pStudy->m_StudyContent.m_strStudyDttm.Right(5);

	if (strDate.GetLength())
		tsStudydttm.SetDate(_tstoi(strDate.Left(4)), _tstoi(strDate.Mid(5, 2)), _tstoi(strDate.Right(2)));
	else
		tsStudydttm.SetDate(1900, 1, 1);
	if (strTime.GetLength())
		tsStudydttm.SetTime(_tstoi(strDate.Left(2)), _tstoi(strDate.Right(2)), 00);

	strcpy(UTF8_AccessNo, T2UTF8_EX(pStudy->m_StudyContent.m_strAccessNo.GetBufferSetLength(32)));
	strcpy(UTF8_StudyDesc, T2UTF8_EX(pStudy->m_StudyContent.m_strStudyDesc.GetBufferSetLength(64)));
	strcpy(UTF8_Modality, T2UTF8_EX(pStudy->m_StudyContent.m_strModality.GetBufferSetLength(16)));
	strcpy(UTF8_Bodypart, T2UTF8_EX(pStudy->m_StudyContent.m_strBodyPart.GetBufferSetLength(32)));
	strcpy(UTF8_AETitle, T2UTF8_EX(pStudy->m_StudyContent.m_strAETitle.GetBufferSetLength(16)));
	strcpy(UTF8_Institution, T2UTF8_EX(pStudy->m_StudyContent.m_strInstitution.GetBufferSetLength(32)));

	// Transaction 설정, write 모드
	//IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		// Trnansaction Start, must.
		//tr->Start();
		st->Prepare("execute procedure insert_study ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UTF8_PatientID);
		st->Set(2, UTF8_PatientName);
		st->Set(3, UTF8_Age);
		st->Set(4, UTF8_Sex);
		if (tsBirthdate.GetDate() != tsNoDate.GetDate())
		{
			st->Set(5, tsBirthdate);
		}
		else
		{
			st->SetNull(5);
		}
		st->Set(6, UTF8_StudyInstanceUID);
		if (tsStudydttm.GetDate() != tsNoDate.GetDate())
			st->Set(7, tsStudydttm);
		else
			st->SetNull(5);
		st->Set(8, UTF8_AccessNo);
		st->Set(9, UTF8_StudyDesc);
		st->Set(10, UTF8_Modality);
		st->Set(11, UTF8_Bodypart);
		st->Set(12, UTF8_AETitle);
		st->Set(13, UTF8_Institution);
		st->Set(14, UTF8_ProcedureCode);
		st->Set(15, pStudy->m_StudyContent.m_nStudyLevel);
		st->Execute();

		// Return 값이 있을 경우
		//while (st->Fetch())
		{
			st->Get(1, nReturn);
		}

		DWORD TICK_END = GetTickCount();
		TRACE(L"Insert Study: %ld\n", TICK_END - TICK_START);

		if (nReturn < 0)
		{
			(*tr)->Rollback();

			CString strLog;
			strLog.Format(L"Insert Study fail. Acn is (%s)", pStudy->m_StudyContent.m_strAccessNo);
			UniTrace(strLog);

			return FALSE;
		}
		//tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::Exception& e)
	{
		(*tr)->Rollback();

		CString strLog, strError;
		CStringA str = e.ErrorMessage();
		strError = str;
		strLog.Format(L"[Exception] Insert Study fail ACN is (%s) : Error Msg (%s)", pStudy->m_StudyContent.m_strAccessNo, strError);
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}

BOOL CUniFBManager::RegisterOrder(CStudy* pStudy)
{
	UniTrace(L"RegisterOrder");
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	tr->Start();
	CString strLog;

	EnterCriticalSection(&g_CritFBM);
	try
	{
		// study check
		if (!CheckStudy(pStudy->m_StudyContent.m_strStudyInstanceUID, &tr))
		{
			if (!CheckStudyAcn(pStudy->m_StudyContent.m_strAccessNo, &tr))
			{
				if (InsertStudy(pStudy, &tr) == FALSE)
				{
					//strLog.Format(L"Insert Study Fail. Study Instance UID is (%s)", pGenDcmInfo->m_strStudyInstanceUID);
					//g_LogManager.WriteLogEntry(1, strLog);
					LeaveCriticalSection(&g_CritFBM);

					return FALSE;
				}
			}
		}
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritFBM);

		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);

	tr->Commit();
	return TRUE;
}


BOOL CUniFBManager::UpdateStudyLevel(__int64 nStudyKey, int nStatus)
{
	//EnterCriticalSection(&g_CritFBM);
	int nReturn = 0;
	CString strTemp;
	strTemp = m_strUser;

	// UTF8 변환
	UTF8_CONVERSION_EX;

	// Transaction 설정, write 모드
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB, IBPP::amWrite, IBPP::ilConcurrency, IBPP::lrWait);

	// Statement 설정
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		// Trnansaction Start, must.
		tr->Start();
		st->Prepare("execute procedure update_study_level ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, nStudyKey);
		st->Set(2, m_nUserKey);
		st->Set(3, nStatus);


		st->Execute();
		// Return 값이 있을 경우
		// while (st->Fetch())
		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			//LeaveCriticalSection(&g_CritFBM);
			(tr)->Rollback();
			return FALSE;
		}
		tr->Commit();    // Or tr->Rollback();
	}
	catch (IBPP::SQLException& e)
	{
		(tr)->Rollback();
		ProcessException(e);
		UniTraceA(e.ErrorMessage());
		//LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	//LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::InsertNewUser(CUserInfo* user)
{
	EnterCriticalSection(&g_CritFBM);
	CStringA strQueryA, strPatnentNameA;

	__int64 nStudyKey = -1;
	__int64 nReturn = -1;
	try
	{
		__int64 nUserKey = -1;
		__int64 nGroupKey = -1;

		UTF8_CONVERSION_EX;
		char UserID[32];		ZeroMemory(UserID, 32);
		char FullName[72];		ZeroMemory(FullName, 72);
		char FirstName[24];		ZeroMemory(FirstName, 24);
		char MiddleName[24];	ZeroMemory(MiddleName, 24);
		char LastName[24];		ZeroMemory(LastName, 24);
		char Password[24];		ZeroMemory(Password, 24);
		char Desc[64];			ZeroMemory(Desc, 64);
		char MedicalID[64];		ZeroMemory(MedicalID, 64);
		char UserLicense[128];	ZeroMemory(UserLicense, 128);
		char GroupName[32];		ZeroMemory(GroupName, 32);


		nUserKey = user->m_nUserKey;
		nGroupKey = user->m_nGroupKey;

		strcpy(UserID, T2UTF8_EX(user->m_strUserID));
		strcpy(FullName, T2UTF8_EX(user->m_strFullName));
		strcpy(FirstName, T2UTF8_EX(user->m_strFirstName));
		strcpy(MiddleName, T2UTF8_EX(user->m_strMiddleName));
		strcpy(LastName, T2UTF8_EX(user->m_strLastName));
		strcpy(Password, T2UTF8_EX(user->m_strPassword));
		strcpy(Desc, T2UTF8_EX(user->m_strDesc));
		strcpy(MedicalID, T2UTF8_EX(user->m_strMedicalID));

		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();
		st->Prepare("execute procedure insert_user ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UserID);
		st->Set(2, FullName);
		st->Set(3, FirstName);
		st->Set(4, MiddleName);
		st->Set(5, LastName);
		st->Set(6, Password);
		st->Set(7, Desc);
		st->Set(8, MedicalID);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}

		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::CheckUserIDExist(CString strUserID, __int64& nUserKey)
{
	CStringA strQueryA, strUserIDA;
	__int64 nStudyKey = -1;
	EnterCriticalSection(&g_CritFBM);
	try
	{
		nUserKey = -1;

		//m_vUser.clear();
		strUserIDA = strUserID;

		strQueryA.Format("select user_key from users where user_id = '%s';", strUserIDA);

		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));

		while (st->Fetch())
		{
			st->Get(1, nUserKey);
		}
		tr->Commit();
		LeaveCriticalSection(&g_CritFBM);
		if (nUserKey == -1) return FALSE;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}


BOOL CUniFBManager::GetUsers(CString strPatientName)
{
	CStringA strQueryA, strPatnentNameA;
	__int64 nStudyKey = -1;
	EnterCriticalSection(&g_CritFBM);
	try
	{
		UTF8_CONVERSION_EX;
		char UserID[32];		ZeroMemory(UserID, 32);
		char FullName[72];		ZeroMemory(FullName, 72);
		char FirstName[24];		ZeroMemory(FirstName, 24);
		char MiddleName[24];	ZeroMemory(MiddleName, 24);
		char LastName[24];		ZeroMemory(LastName, 24);
		char Password[24];		ZeroMemory(Password, 24);
		char Desc[64];			ZeroMemory(Desc, 64);
		char MedicalID[64];		ZeroMemory(MedicalID, 64);
		char UserLicense[128];	ZeroMemory(UserLicense, 128);
		char GroupName[32];		ZeroMemory(GroupName, 32);
		__int64 nUserKey = -1;
		__int64 nGroupKey = -1;

		m_vUser.clear();
		strPatnentNameA = strPatientName;
		if (strPatientName.IsEmpty())
		{
			/*strQueryA.Format("select u.user_key, u.user_id, u.fullname, u.first_name, u.middle_name, u.last_name, u.pwd, g.group_name, u.description, u.medical_id, u.user_license \
from users u, user_group g where u.group_key = g.group_key;");*/
			strQueryA.Format("select user_key, user_id, fullname, pwd from users;");
		}
		else
		{
//			strQueryA.Format("select u.user_key, u.user_id, u.fullname, u.first_name, u.middle_name, u.last_name, u.pwd, g.group_name, u.description, u.medical_id, u.user_license \
//from users u, user_group g where u.group_key = g.group_key and u.fullname like '%s", strPatnentNameA);
			strQueryA.Format("select user_key, user_id, fullname, pwd from users where fullname like '%s", strPatnentNameA);
			strQueryA += ("%';");
		}

		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));

		while (st->Fetch())
		{
			st->Get(1, nUserKey);
			st->Get(2, UserID);
			st->Get(3, FullName);
			st->Get(4, Password);

			CUserInfo user;
			user.m_nUserKey = nUserKey;
			user.m_strUserID = UTF82A_EX(UserID);
			user.m_strFullName = UTF82A_EX(FullName);
			user.m_strPassword = UTF82A_EX(Password);

			m_vUser.push_back(user);

			nUserKey = -1;
			ZeroMemory(UserID, 32);
			ZeroMemory(FullName, 72);
			ZeroMemory(Password, 24);
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::DeleteUser(CString strUserID)
{
	int nReturn = -1;
	EnterCriticalSection(&g_CritFBM);

	try
	{
		UTF8_CONVERSION_EX;
		char UserID[32];		ZeroMemory(UserID, 32);
		strcpy(UserID, T2UTF8_EX(strUserID));

		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

		tr->Start();
		st->Prepare("execute procedure delete_user ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, UserID);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}


BOOL CUniFBManager::UpdateNewUser(CUserInfo user)
{
	CStringA strQueryA, strPatnentNameA;
	__int64 nStudyKey = -1;
	__int64 nReturn = -1;
	try
	{
		__int64 nUserKey = -1;
		__int64 nGroupKey = -1;

		UTF8_CONVERSION_EX;
		//		char UserID[32];		ZeroMemory(UserID, 32);
		char FullName[72];		ZeroMemory(FullName, 72);
		char FirstName[24];		ZeroMemory(FirstName, 24);
		char MiddleName[24];	ZeroMemory(MiddleName, 24);
		char LastName[24];		ZeroMemory(LastName, 24);
		char Password[24];		ZeroMemory(Password, 24);
		char Desc[64];			ZeroMemory(Desc, 64);
		char MedicalID[64];		ZeroMemory(MedicalID, 64);
		char UserLicense[128];	ZeroMemory(UserLicense, 128);
		char GroupName[32];		ZeroMemory(GroupName, 32);


		nUserKey = user.m_nUserKey;
		nGroupKey = user.m_nGroupKey;

		//		strcpy(UserID, T2UTF8_EX(user.m_strUserID));
		strcpy(FullName, T2UTF8_EX(user.m_strFullName));
		strcpy(FirstName, T2UTF8_EX(user.m_strFirstName));
		strcpy(MiddleName, T2UTF8_EX(user.m_strMiddleName));
		strcpy(LastName, T2UTF8_EX(user.m_strLastName));
		strcpy(Password, T2UTF8_EX(user.m_strPassword));
		strcpy(Desc, T2UTF8_EX(user.m_strDesc));
		strcpy(MedicalID, T2UTF8_EX(user.m_strMedicalID));
		strcpy(UserLicense, T2UTF8_EX(user.m_strUserLicense));

		IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
		IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
		tr->Start();
		st->Prepare("execute procedure update_user ?, ?, ?, ?, ?, ?, ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, nUserKey);
		st->Set(2, FullName);
		st->Set(3, FirstName);
		st->Set(4, MiddleName);
		st->Set(5, LastName);
		st->Set(6, Password);
		st->Set(7, Desc);
		st->Set(8, MedicalID);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			return FALSE;
		}

		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		return FALSE;
	}

	return TRUE;
}

CString CUniFBManager::GetUserPassword(CString strUserID)
{
	CString strReturn;
	int nCount = m_vUser.size();
	for (int i = 0; i < nCount; i++)
	{
		CUserInfo user = m_vUser[i];
		if (user.m_strUserID == strUserID)
		{
			strReturn = user.m_strPassword;
			return strReturn;
		}
	}
	return strReturn;
}

BOOL CUniFBManager::InsertNewSystemProfile(CSystemInfo sys)
{
	CStringA strQueryA;
	__int64 nStudyKey = -1, nReturn = -1;
	UTF8_CONVERSION_EX;

	EnterCriticalSection(&g_CritFBM);


	char	Profile[32];			ZeroMemory(Profile, 32);
	char	SystemValue[256];			ZeroMemory(SystemValue, 256);

	strcpy(Profile, T2UTF8_EX(sys.m_strProfile));
	strcpy(SystemValue, T2UTF8_EX(sys.m_strSystemValue));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		st->Prepare("execute procedure insert_system_profile ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, Profile);
		st->Set(2, SystemValue);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			return FALSE;
		}

		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		tr->Rollback();
		AfxMessageBox(m_strLastError);
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::UpdateSystemProfile(CSystemInfo sys)
{
	CStringA strQueryA;
	__int64 nStudyKey = -1, nReturn = -1;

	UTF8_CONVERSION_EX;

	EnterCriticalSection(&g_CritFBM);

	__int64 nSysKey = -1;
	char	Profile[32];			ZeroMemory(Profile, 32);
	char	SystemValue[128];			ZeroMemory(SystemValue, 128);

	nSysKey = sys.m_nSystemKey;
	strcpy(Profile, T2UTF8_EX(sys.m_strProfile));
	strcpy(SystemValue, T2UTF8_EX(sys.m_strSystemValue));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure update_system_profile ?, ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, Profile);
		st->Set(2, SystemValue);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			LeaveCriticalSection(&g_CritFBM);
			return FALSE;
		}

		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		tr->Rollback();
		AfxMessageBox(m_strLastError);
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}

BOOL CUniFBManager::DeleteSystemProfile(CString strProfile)
{
	int nReturn = -1, nCode = -1;
	UTF8_CONVERSION_EX;

	char	strSysProfile[32];		ZeroMemory(strSysProfile, 32);
	strcpy(strSysProfile, T2UTF8_EX(strProfile));

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure delete_profile ?;");

		// UTF8의 경우 변환된 변수 할당 필요 - DB Column의 Language 설정과 일치해야 함
		st->Set(1, strSysProfile);

		st->Execute();

		st->Get(1, nReturn);

		if (nReturn < 0)
		{
			tr->Rollback();
			return FALSE;
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		m_strLastError = str;
		tr->Rollback();
		return FALSE;
	}

	return TRUE;
}

BOOL CUniFBManager::GetSystemInfo(CString strProfile, CString* pStrValue)
{
	// Select
	CString strQuery, strResult;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	UTF8_CONVERSION_EX;

	char Value[512]; ZeroMemory(Value, 512);

	EnterCriticalSection(&g_CritFBM);

	strQuery.Format(_T("select system_value from system where profile = '%s'"), strProfile);
	strQueryA = strQuery;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, Value);
			(*pStrValue) = strResult = UTF82A_EX(Value);
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		//		(*tr)->Rollback();
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
	LeaveCriticalSection(&g_CritFBM);
	return TRUE;
}


int  CUniFBManager::CheckStudyCount()
{
	EnterCriticalSection(&g_CritFBM);
	// Select
	CString strQuery, strResult;
	CStringA strQueryA, strResultA;

	__int64 nStudyNo = 0;

	strQuery.Format(_T("select count(study_key) from study"));
	strQueryA = strQuery;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Prepare("execute procedure check_study_count ?;");
		st->Set(1, 0);
		st->Execute();
		//		while (st->Fetch())
		{
			st->Get(1, nStudyNo);
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		//		(*tr)->Rollback();
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return 0;
	}
	LeaveCriticalSection(&g_CritFBM);
	return nStudyNo;
}

CString CUniFBManager::GetSentDest(CString strStudyInstanceUID)
{
	CString strQuery, strResult;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	UTF8_CONVERSION_EX;

	EnterCriticalSection(&g_CritFBM);

	char Value[128]; ZeroMemory(Value, 128);

	strQuery.Format(_T("select destination from study where study_instance_uid = '%s'"), strStudyInstanceUID);
	strQueryA = strQuery;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, Value);
			strResult = UTF82A_EX(Value);
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Rollback();
		//		(*tr)->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return strResult;
	}
	LeaveCriticalSection(&g_CritFBM);
	return strResult;
}

CString CUniFBManager::GetSentDest(__int64 nStudyKey)
{
	CString strQuery, strResult;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	UTF8_CONVERSION_EX;

	EnterCriticalSection(&g_CritFBM);

	char Value[128]; ZeroMemory(Value, 128);

	strQuery.Format(_T("select destination from study where study_key = %lld"), nStudyKey);
	strQueryA = strQuery;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, Value);
			strResult = UTF82A_EX(Value);
		}
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Rollback();
		//		(*tr)->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return strResult;
	}
	LeaveCriticalSection(&g_CritFBM);
	return strResult;
}

BOOL CUniFBManager::UpdateSentDest(CString strStudyInstanceUID, CString strDestination)
{
	//EnterCriticalSection(&g_CritFBM);
	CString strQuery, strResult;
	CStringA strQueryA, strResultA;

	int nObjectNo = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	strQuery.Format(_T("update study set destination='%s' where study_instance_uid = '%s'"), strDestination, strStudyInstanceUID);
	strQueryA = strQuery;
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		tr->Commit();
		//LeaveCriticalSection(&g_CritFBM);
		return TRUE;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Rollback();
		//LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
}
BOOL CUniFBManager::UpdateSentDest(__int64 nStudyKey, CString strDestination)
{
	//EnterCriticalSection(&g_CritFBM);
	CString strQuery, strResult;
	CStringA strQueryA, strResultA;

	int nObjectNo = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	strQuery.Format(_T("update study set destination='%s' where study_key = %lld"), strDestination, nStudyKey);
	strQueryA = strQuery;
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		tr->Commit();
		//LeaveCriticalSection(&g_CritFBM);

		return TRUE;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Rollback();
		//LeaveCriticalSection(&g_CritFBM);

		return FALSE;
	}
}
BOOL CUniFBManager::UpdateSentObject(CString strSOPInstanceUID, BOOL bSent)
{
	EnterCriticalSection(&g_CritFBM);
	CString strQuery, strResult;
	CStringA strQueryA, strResultA;

	int nObjectNo = -1;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	strQuery.Format(_T("update object set sent='%s' where sop_instance_uid = '%s'"), bSent?L"T":L"F", strSOPInstanceUID);
	strQueryA = strQuery;
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		tr->Commit();
		LeaveCriticalSection(&g_CritFBM);
		return TRUE;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return FALSE;
	}
}

BOOL CUniFBManager::UpdateSentStatus(__int64 nStudyKey)
{
	EnterCriticalSection(&g_CritFBM);
	BOOL bAllSent = TRUE;
	CString strQuery, strResult;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	UTF8_CONVERSION_EX;

	char Value[32]; ZeroMemory(Value, 32);

	strQuery.Format(_T("select sent from object where study_key = %lld"), nStudyKey);
	strQueryA = strQuery;

	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);

	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, Value);
			strResult = UTF82A_EX(Value);

			if (strResult != L"T")
			{
				bAllSent = FALSE;
				break;
			}
			ZeroMemory(Value, 32);
			strResult.Empty();
		}
		tr->Commit();
		LeaveCriticalSection(&g_CritFBM);
		return bAllSent;
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		//		(*tr)->Rollback();
		tr->Rollback();
		bAllSent = FALSE;
		LeaveCriticalSection(&g_CritFBM);
		return bAllSent;
	}
}

BOOL CUniFBManager::UpdateSeries(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr)
{
	UTF8_CONVERSION_EX;
	CString str, strLog;
	CStringA strQueryA, strTempA, strDttmA, strDateA, strTimeA, strSUIDA;
	int nReturn = -1;

	IBPP::Timestamp tsNoDate;
	tsNoDate.SetDate(1900, 1, 1);
	IBPP::Timestamp tsStudydttm;

	if (pGenDcmInfo->m_strSeriesDate.IsEmpty())
	{
		strDateA = pGenDcmInfo->m_strStudyDate;
		strTimeA = pGenDcmInfo->m_strStudyTime;
	}
	else
	{
		strDateA = pGenDcmInfo->m_strSeriesDate;
		strTimeA = pGenDcmInfo->m_strSeriesTime;
	}
	strDttmA = strDateA + " " + strTimeA;
	strSUIDA = pGenDcmInfo->m_strSeriesInstanceUID;

	strQueryA.Format("update series set series_dttm = '%s', series_no = %u where series_instance_uid = '%s' ", strDttmA, pGenDcmInfo->m_uSeriesNumber, strSUIDA);
	UniTraceA(strQueryA);

	IBPP::Statement st = IBPP::StatementFactory(m_DB, *tr);

	try
	{
		st->Execute(strQueryA.GetBuffer(0));
	}
	catch (IBPP::SQLException& e)
	{
		UniTraceA(e.ErrorMessage());

		CStringA strA = e.ErrorMessage();
		str = strA;
		strLog.Format(L"[Exception] UpdateFindingAndScore: %s", str);
		UniTrace(strLog);
		return FALSE;
	}

	return TRUE;
}


CString CUniFBManager::GetObjectLocation(CString strSOPInstanceUID)
{
	EnterCriticalSection(&g_CritFBM);
	
	CString strQuery, strResult, strLoc, strFullPath, strFilename;
	CStringA strQueryA, strObjectFullPathA, strObjectFileNameA, strResultA;
	UTF8_CONVERSION_EX;

	char ObjectFullPath[256]; ZeroMemory(ObjectFullPath, 256);
	char ObjectFilename[256]; ZeroMemory(ObjectFilename, 256);

	strQuery.Format(_T("select object_fullpath, object_filename from object where sop_instance_uid = '%s'"), strSOPInstanceUID);
	strQueryA = strQuery;
	IBPP::Transaction tr = IBPP::TransactionFactory(m_DB);
	IBPP::Statement st = IBPP::StatementFactory(m_DB, tr);
	try
	{
		tr->Start();
		st->Execute(strQueryA.GetBuffer(0));
		while (st->Fetch())
		{
			st->Get(1, ObjectFullPath);
			st->Get(2, ObjectFilename);
			
		}
		strFullPath = UTF82A_EX(ObjectFullPath);
		strFilename = UTF82A_EX(ObjectFilename);

		strLoc = strFullPath + strFilename;
		tr->Commit();
	}
	catch (IBPP::Exception& e)
	{
		CStringA str = e.ErrorMessage();
		tr->Commit();
		//		(*tr)->Rollback();
		LeaveCriticalSection(&g_CritFBM);
		return strLoc;
	}
	LeaveCriticalSection(&g_CritFBM);
	return strLoc;

}