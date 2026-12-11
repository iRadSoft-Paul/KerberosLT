#pragma once

#include "DemographicManager.h"
#include "Detector.h"
#include "DetectorManager.h"
#include "UserProfile.h"
#include "ProcedureManager.h"
#include "StudyQueueSend.h"
#include "Dlib_Intf.h"
#include "VADAVIntf.h"
#include "DFutuRayDXD.h"

class CUserProfile;
class CSystemProfile;
class CStudy;
class CStudyManager;
class COrderManager;
class CPatient;
class CPatientManager;
class CStitchingManager;

enum EXAM_TYPE
{
	EXAM = 100,
	MWL = 101,
	EDITL = 102,
	EDITR = 103,
	ACT = 104,
	ORDER = 105
};

enum PAT_TYPE
{
	PACT = 100
};

#include <vector>
using namespace std;
//class CDemographicManager;
//class CUserManager;
//class CVsInteg;
//CUniDcmPsPrt;
class CImageSpecific
{
public:
	CImageSpecific() {
		m_strPhotometricInterpret = L"MONOCHROME2";
		m_nWindowCenter = 2048;
		m_nWindowWidth = 4096;
		m_fPixelSpacingX = 0.1;
		m_fPixelSpacingY = 0.1;
		m_nBitAllocated = 16;
		m_nBitStored = 12;
		m_nHighBit = 12;
		m_nSamplePerPixel = 2;
	};

	~CImageSpecific() {};
	CString m_strPhotometricInterpret;
	int m_nWindowCenter;
	int m_nWindowWidth;
	float m_fPixelSpacingX;
	float m_fPixelSpacingY;
	int m_nBitAllocated;
	int m_nBitStored;
	int m_nHighBit;
	int m_nSamplePerPixel;
};

class CDetectorManager;
class CPatient;
class CUniDcmPsPrt;
class CIEnhanceFilter;
class CEnhanceDataSet;
class CIGridFilter;
class CIGridFilterManager;
class CIGridUnit;
class CIGridUnitManager;
class CDHADManager;
class CDRYManager;
class CDFutuRayManager;
class CUniDataBox
{
public:
	CUniDataBox();
	virtual ~CUniDataBox();

	static CUniDataBox *m_pInstance;
	static CUniDataBox *CreateInstance();
	static CUniDataBox *GetInstance();

	CStudyManager* m_pExamList;
	CStudyManager* m_pMWL;
	CStudyManager* m_pEditLeft;
	CStudyManager* m_pEditRight;
	CStudyManager* m_pActiveExamList;
	CPatientManager* m_pActivePatientList;
	COrderManager* m_pOrderList;
	CProcedureManager* m_pProcedureList;
	DWORD m_StrTbType;
	
	CDetectorManager* m_pDetectorManager;
	CDetector* m_pCurDetector;
	CUserProfile* m_pUserProfile;
	CSystemProfile* m_pSystemProfile;
	CDetectorProfile* m_pDetProfile;
	CIGridFilterManager* m_pGridFilter;
	CStitchingManager* m_pStMan;
	//CIEnhanceFilter* m_pEnhanceFilter;

	CString m_strLicenseType;
	CString m_strUserID;
	CString m_strUserPwd;
	CString m_strUserName;
	__int64 m_nUserKey;
	__int64 m_nIndexStudyKey;
	__int64 m_nIndexSeriesKey;
	__int64 m_nIndexObjectKey;
	__int64 m_nIndexImageKey;
	
	__int64 m_nIndexStudyOpenKey;
	
	int m_nToolType;
	int m_nDemoSaveLimit;

	int m_nDetectorStatusInterval;
	int m_bStopDetectorStatusCheck;

	BOOL m_bLocalDB;
	HCURSOR m_hCurCursor;
	HCURSOR m_hOldCursor;
	CString m_strPrefix, m_strPostfix, m_strCountryCode, m_strOrgCode;
	CString m_strModality;
	CImageSpecific m_ImageSpec;

	BOOL m_bBatteryAlarm;

	//  Demographic
	CDemographicManager* m_pDemographicManager;

	CPatient* m_pDummyPatient;
	CStudy* m_pDummyStudy;

	//	Print
	int m_nImagePrintRow;
	int m_nImagePrintCol;
	CUniDcmPsPrt* m_DcmPrint;
	vector<__int64> m_vDcmSendList;
	vector<CString> m_vEnAlias;

	CStudyQueueSend m_StudyQueueSend;

	BOOL m_bStandAlone;
	BOOL m_bLGDXDStart;
	BOOL m_bEchoStorageResult;
	BOOL m_bEchoWorklistResult;

	CIGridUnitManager* m_pGridUnitManager;
	BOOL m_bMultiOpenMWL;

	// HABIZ Interface
	CDHADManager* m_pHADManager;
	CDHADManager* GetHADMan() { return m_pHADManager; };
	tDlib_InterfaceRec Dlib_InterfaceRec;
	tDlib_InterfaceRec* GetDlibInterface() {
		return &Dlib_InterfaceRec;
	}
	// Rayence Interface
	CDRYManager* m_pRyManager;
	CDRYManager* GetRyMan() { return m_pRyManager; };
	tVADAV_InterfaceRec VADAV_InterfaceRec;
	tVADAV_InterfaceRec* GetDavInterface() { return &VADAV_InterfaceRec; };
	// Futuray
	CDFutuRayManager* m_pFRDManager;
	CDFutuRayManager* GetFRDMan() { return m_pFRDManager; };

public:
	CUserProfile* GetUserProfile() {	if(m_pUserProfile != NULL)	return m_pUserProfile; };
	CSystemProfile* GetSystemProfile() { if (m_pSystemProfile != NULL) return m_pSystemProfile;  };
	CDetectorProfile* GetDetProfile() { if (m_pDetProfile != NULL) return m_pDetProfile; };

	CString LS(int nStrID);

	CStudyManager* GetExamList(int nType); // define EXAM_LIST and EXAM_HISTORY
	COrderManager* GetOrderList(int nType);
	CPatientManager* GetPatientList(int nType);
	void Initialize();
	void Clean();

	CString GenStudyInstanceUID();
	CString GenSeriesInstanceUID(CString strStudyInstanceUID);
	CString GenSOPInstanceUID(CString strSeriesInstanceUID, int nIndex =  -1);
	void SetTool(int nToolType);
	int GetCurTool();
	HCURSOR GetCurCursor() { return m_hCurCursor; };
	HCURSOR GetOldCursor() { return m_hOldCursor; };
	void SetCurCursor(HCURSOR hCursor) { m_hCurCursor = hCursor; }
	void SetOldCursor(HCURSOR hCursor) { m_hOldCursor = hCursor; }

	CString CalAge(CString strBirthdate, int nYearStandForChild = -1);
	BOOL AccessFile(CString strPath);
	BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
	BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
	BOOL RemoveAllDirectoryWrap(CString strPath);
	//CString GetDttmStr(CString strDate, CString strTime);
	BOOL CheckAgeStr(CString strAge);
	BOOL CheckBDateStr(CString& strBDate);

	vector<CDetector*> GetDetectorInstances(int nManufacturer);
	CDetector* GetDetectorInstance(CString strModelName);
	CDetector* GetDetectorInstance(int nIndex);
	CDetector* GetDetectorAlias(CString strAlias);
	int GetUseDetectorNum();
	int GetDetectorNum();
	int GetRegDetectorSize();
	BOOL AddDetector(CDetector* pDet);
	CDetector* GetCurrentDetector();
	BOOL SetCurrentDetector(CDetector* pDet);
	
	CProcedureManager* GetProcM();
	CIEnhanceFilter* GetEnFilter(CEnhanceDataSet* en);
	BOOL AddEnAlias(CString strAlias);
	BOOL DelEnAlias(CString strAlias);
	int GetEnAliasNum();
	CString GetEnAlias(int nIndex);
	BOOL CheckEnAliasExist(CString strAlias);
	
	CString GetLicenseType() { return m_strLicenseType; };
	void SetLicenseType(CString strLicenseType) { m_strLicenseType = strLicenseType; };
	int GetDemoSaveLimit() { return m_nDemoSaveLimit; };
	void SetDemoSaveLimit(int nLimit) { m_nDemoSaveLimit = nLimit; };
	CStitchingManager* GetStMan() { return m_pStMan; };
	void ShowMat(Mat& matDisp, double dDivider, char* strTitle);
	void display16UC1(Mat& src, CStringA strTitle, int nResize);
};

