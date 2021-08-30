#pragma once

#include "ibpp.h"
#include <vector>
#include "Cipher.h"
#include "CryptAPI.h"

using namespace std;

class CUserInfo
{
public:
	CUserInfo();
	virtual ~CUserInfo();
public:
	__int64 m_nUserKey;
	__int64 m_nGroupKey;
	CString m_strUserID;
	CString m_strFullName;
	CString m_strFirstName;
	CString m_strMiddleName;
	CString m_strLastName;
	CString m_strPassword;
	CString m_strDesc;
	CString m_strGroup;
	CString m_strMedicalID;
	CString m_strUserLicense;
	CUserInfo& operator=(CUserInfo& u);
};
class CSystemInfo
{
public:
	CSystemInfo();
	~CSystemInfo();

	__int64 m_nSystemKey;
	CString m_strProfile;
	CString m_strSystemValue;

public:
	CSystemInfo& operator=(CSystemInfo& sys);
};

class CStudyManager;
class CGeneralDcmInfo;
class CStudy;
class CSeries;
class CImageObject;
class CProcedure;
class CUniFBManager
{
public:
	CUniFBManager();
	virtual ~CUniFBManager();

	static CUniFBManager *m_pInstance;
	static CUniFBManager *CreateInstance();
	static CUniFBManager *GetInstance();

	IBPP::Database m_DB;
	enum ProductType
	{
		Workstation = 0,
		PACS = 1,
	};
	int m_nProductType;
	
	vector<CUserInfo>   m_vUser;

	CString m_strLastError;
	CStringA m_strHostAddress;
	CStringA m_strDBFileName;
	CStringA m_strUser;
	CStringA m_strPWD;
	CStringA m_strAlias;
	__int64  m_nUserKey;
	CCryptAPI m_cryptAPI;
	CCipher m_cipher;

	BOOL InitializeDB();
	void SetProductType(int nType) { m_nProductType = nType; };

	BOOL SetDBInfo(CString strHostAddress, CString strAlias, CString strDBFileName/*Full Path*/, CString strUser, CString strPWD, int nType = 0);
	BOOL ConnectLocalDB();
	BOOL Login(CString strUserID, CString strPwd);
	BOOL CheckLogin(CString strUserID, CString strPassword);
	__int64 GetUserKey(CString strUserID);
	BOOL ProcessException(IBPP::SQLException& ex);

	BOOL RegisterImage(CGeneralDcmInfo* pGenDcmInfo);
	BOOL CheckPatient(CString strPatientID, IBPP::Transaction* tr);
	BOOL InsertPatient(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);

	BOOL CheckStudy(CString strStudyInstanceUID, IBPP::Transaction* tr);
	// Use for only completed images not for orders becasue of procedure code. procedure code will be set as null.
	BOOL InsertStudy(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);

	BOOL CheckSeries(CString strSeriesInstanceUID, IBPP::Transaction* tr);
	BOOL InsertSeries(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);

	BOOL CheckImageObject(CString strSOPInstanceUID, IBPP::Transaction* tr);
	BOOL InsertImageObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);
	BOOL InsertObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);
	BOOL InsertImageAttribute(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);

	BOOL UpdateImageObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);
	BOOL UpdateImageAttribute(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);
	BOOL UpdateObject(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);

	CString GetMoveDestination(CString strSOPInstanceUID);
	CString SetStoragePath(CString strVolumeCode, CString strPath);
	CString CheckStoragePath(CString strVolumeCode, IBPP::Transaction* tr);
	BOOL UpdateStoragePath(CString strVolumeCode, CString strPath);

	//BOOL SearchStudyList(CString strQuery);
	BOOL SearchStudyList(CString strQuery /* in */, CStudyManager* pStudyManager/* out */, IBPP::Transaction* tr, int nLimit = 100);
	BOOL SearchStudyListDeleted(CString strQuery /* in */, CStudyManager* pStudyManager/* out */, IBPP::Transaction* tr, int nLimit = 100);
	CString GetDttmStr(IBPP::Timestamp dttm);

	BOOL GetScheduledProcedureCode(CString strWhere, BOOL bLike = TRUE);
	BOOL GetScheduledProcedureCodebyDesc(CString strWhere, BOOL bLike = TRUE);
	BOOL GetScheduledProcedureCode(CString strProcedureCode, __int64& nSPCKey);
	BOOL GetScheduledProcedureCodeByDesc(CString strProcDesc, __int64& nSPCKey);

	CString GetScheduledProcedureCodebyDescR(CString strWhere);

	BOOL InsertAllSPC();
	BOOL InsertScheduledProcedureCode(CString strProcedureCodeName, CString strProcedureDesc = L"", CString strBodyPart = L"");
	BOOL UpdateScheduledProcedureCode(CString strProcedureCodeName, CString strProcedureDesc = L"", CString strBodyPart = L"");

	BOOL DeleteScheduleProcedureCode(__int64 nSPCKey);
	BOOL GetBodyPart(CString strWhere);
	BOOL InsertBodyPart(CString strBodyPart, __int64 nSubGroup = -1);
	BOOL DeleteBodyPart(__int64 nBodyPartKey);
	BOOL GetProcedureLinkedBP(__int64 nBP, BOOL bRenew = 1);	
	BOOL InsertProcedure(CString strProcedure);
	
	BOOL GetProcKey(CString strProc, __int64* nKey);
	BOOL DeleteProcedure(__int64 nProcKey);
	BOOL InsertLinkBPProc(__int64 nBP, __int64 nProc);
	BOOL InsertLinkSPCProc(__int64 nSPC, __int64 nProc, int nIndex);
	BOOL GetProcedureLinkedSPC(__int64 nSPC);
	BOOL GetProcedureLinkedSPC(__int64 nSPC, vector<pair<__int64, CString>>&proc);
	BOOL DeleteProcedureInLinkedSPC(__int64 nSPC, __int64 nProc);
	BOOL DeleteAllProcedureInLinkedSPC(__int64 nSPC);

	BOOL BuildStudy(CStudy* pStudy);
	BOOL BuildSeries(CString strStudyKey, CStudy* pStudy);
	BOOL BuildImageObject(CString strSeriesKey, CSeries* pSeries);

	BOOL BuildImageAttribute(__int64 nImageObjectKey, CImageObject* pImageObject);
	BOOL BuildImageAttribute(CString strSeriesKey, CObList* pImageObjectList);

	BOOL BuildImagePresentation(__int64 nImageKey, CImageObject* pImageObject);
	BOOL BuildImagePresentation(CString strSeriesKey, CObList* pImageObjectList);

	BOOL DeleteImageObject(__int64 nObjectKey);
	BOOL DeleteSeries(__int64 nSeriesKey);

	BOOL UpdateSeries(CSeries* pSeries);
	BOOL UpdateSeries(CSeries* pSeries, IBPP::Transaction* tr);
	BOOL UpdateAllSeries(CStudy* pStudy);
	BOOL AddSeries(CString strStudyInstanceUID, CSeries* pSeries);
	BOOL GetSeriesKey(CString strSeriesInstanceUID, __int64* nKey);

	BOOL DeleteStudy(__int64 nStudyKey);
	BOOL UpdateUserPassword(CString strUserID, CString strNewPwd);
	BOOL UpdateUserProfile(CString strFilename);
	BOOL SaveUserProfile(CString strFilename);

	BOOL UpdateStudyDelete(__int64 nStudyKey, BOOL bDelete);
	BOOL UpdateStudyInfo(CStudy* pStudy);
	BOOL UpdateSeriesImageNo(CStudy* pStudy);

	BOOL BuildProcedureList();
	BOOL GetImageProcessingList(CProcedure* pProc);
	BOOL GetProcList(vector<CString>& vProcList);

	BOOL GetSubBodyPartList(__int64 nKey);

	BOOL CheckStudyAcn(CString strAcn, IBPP::Transaction* tr);
	BOOL InsertStudy(CStudy* pStudy, IBPP::Transaction* tr);
	BOOL RegisterOrder(CStudy* pStudy);
	BOOL UpdateStudyLevel(__int64 nStudyKey, int nStatus);
	CStudy* SearchStudy(CString strStudyInstanceUID);

	BOOL InsertNewUser(CUserInfo* user);
	BOOL CheckUserIDExist(CString strUserID, __int64& nUserKey);
	BOOL GetUsers(CString strPatientName);
	BOOL DeleteUser(CString strUserID);
	BOOL UpdateNewUser(CUserInfo user);
	CString GetUserPassword(CString strUserID);

	BOOL InsertNewSystemProfile(CSystemInfo sys);
	BOOL DeleteSystemProfile(CString strProfile);
	BOOL UpdateSystemProfile(CSystemInfo sys);
	BOOL GetSystemInfo(CString strProfile, CString* pStrValue);
	int  CheckStudyCount();
	
	CString GetSentDest(CString strStudyInstanceUID);
	CString GetSentDest(__int64 nStudyKey);
	BOOL UpdateSentDest(CString strStudyInstanceUID, CString strDestination);
	BOOL UpdateSentDest(__int64 nStudyKey, CString strDestination);
	BOOL UpdateSentObject(CString strSOPInstanceUID, BOOL bSent);

	BOOL UpdateSentStatus(__int64 nStudyKey);
	BOOL UpdateSeries(CGeneralDcmInfo* pGenDcmInfo, IBPP::Transaction* tr);
	CString GetObjectLocation(CString strSOPInstanceUID);
};

