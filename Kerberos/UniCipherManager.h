#pragma once
#include "Cipher.h"
#include "CryptAPI.h"
#include "Rockey.h"
using namespace std;
class CUniCipherManager
{
public:
	CUniCipherManager();
	~CUniCipherManager();

	static CUniCipherManager *m_pInstance;
	static CUniCipherManager *CreateInstance();
	static CUniCipherManager *GetInstance();

	CCryptAPI m_cryptAPI;
	CCipher m_cipher;
	CRockey m_rockey;
	BOOL m_bUseRockey;
	CString m_strRockeyUserID;
	CString m_strRockeyHID;
	CString m_strRockeyHIDReverse;
	CString m_strRockeyLicensedVersion;

	CStringArray m_arrayIP;
	CStringArray m_arrMac;
	CStringArray m_arrLicenseSplit;

	CString m_strProductCodeOrigin;
	CString m_strUserKeyOrign;
	CString m_strSpecialKeyOrign;

	CString m_strMacAddress;
	CString m_strProductCode;
	CString m_strVersion;
	CString m_strStart;
	CString m_strEnd;
	CString m_strUserKey;
	CString m_strLicenseNum;
	CString m_strExamNum;
	CString m_strSpecialKey;
	
	// New License
	CString m_strMainboardSerial;
	CString m_strMemorySerial;
	CString m_strEncryptSystemKey;
	CString m_strLicenseType;
	CString m_strLicenseIssueDate;

	// For Detector
	CString m_strSerial1, m_strSerial2, m_strSerial3, m_strDetType, m_strModule;

	// Rockey License
	CString m_strRockeyUserString;
	

	CString GetMainboardSerial();
	CString GetMemorySerial();
	CString GetOsInstallDate();

	BOOL GetIP(CStringArray& strIPArray);
	BOOL GetMacAddress(CStringArray& strMacArray, CString strSpecifiedIP);
	BOOL SplitLicenseData(CString strLicense);
	BOOL LicenseVerify(CString strLicense);
	BOOL LicenseVerifyDetector(CString strLicense);
	BOOL LicenseVerifyRockeyDetector(CString strLicense);
	void Initialize();
	CString InternalEncrypt(CString str);
	CString InternalDecrypt(CString str);

	BOOL CheckRockey(int nIndex = 0);
	CString ReadUserData(int nUDZ=0, int nIndex = 0);
	CString ReadHID(int nIndex = 0);
	CString ReadUserID(int nIndex = 0);
	
	
	int CheckModule(int nModule, int nIndex = 0);

	BOOL CheckRockeyLicense(CString strUserData);
	void Clean();
	CString GetSystemKey();

	CString SerialBack(CString strSerialComplex);
	BOOL ValidateRockeyUpdate(CString strLic);
	BOOL UpdateRockey(CString strLic, int nIndex = 0);
	CString GenSystemKeyFromHID();
	BOOL CheckLicenseVersionCompatible();
};

