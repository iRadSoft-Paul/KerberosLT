#include "stdafx.h"
#include "UniCipherManager.h"
#include <comdef.h>
#include <WbemIdl.h> 
#pragma comment(lib, "wbemuuid.lib")
#include <iphlpapi.h>
#pragma comment(lib, "IPHLPAPI.lib")

extern CString g_strPackageBuildDate;

CUniCipherManager* CUniCipherManager::m_pInstance = NULL;

CUniCipherManager::CUniCipherManager()
{
	Initialize();
}

CUniCipherManager::~CUniCipherManager()
{
	m_arrayIP.RemoveAll();
	m_arrMac.RemoveAll();
	m_arrLicenseSplit.RemoveAll();
	m_bUseRockey = FALSE;
}

void CUniCipherManager::Clean()
{

}

CUniCipherManager* CUniCipherManager::CreateInstance()
{
	if (m_pInstance == NULL)
	{
		m_pInstance = new CUniCipherManager;
		return m_pInstance;
	}
	return m_pInstance;
}

CUniCipherManager* CUniCipherManager::GetInstance()
{
	if (m_pInstance != NULL)
	{
		return m_pInstance;
	}
	return NULL;
}

void CUniCipherManager::Initialize()
{
	m_strProductCodeOrigin = L"UW";
	m_strUserKeyOrign = L"WONDERFUL";
	m_strSpecialKeyOrign = L"ghkdgksthf";
	m_strSpecialKeyOrign.MakeUpper();
	m_cryptAPI.Initialize();
}

CString CUniCipherManager::GetSystemKey()
{
	m_strMainboardSerial = GetMainboardSerial();
	m_strMemorySerial = GetMemorySerial();
	if (m_strMainboardSerial.IsEmpty())
	{
		m_strMainboardSerial = GetOsInstallDate();
	}
	if (m_strMemorySerial.IsEmpty())
	{
		m_strMemorySerial = GetOsInstallDate();
	}
	CString strSystemKey = m_strMainboardSerial + L"|" + m_strMemorySerial + L"|";
	CString strEncryptSystemKey;
	strEncryptSystemKey = m_cryptAPI.Encrypt(strSystemKey);

	return strEncryptSystemKey;
}

CString CUniCipherManager::GetMainboardSerial()
{
	CString strMainboardSerial;

	// Step 1: --------------------------------------------------
	// Initialize COM. ------------------------------------------
	HRESULT hres;
	//hres = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
	hres = CoInitialize(NULL);
	if (FAILED(hres))
	{
		return strMainboardSerial;                  // Program has failed.
	}

	// Step 2: --------------------------------------------------
	// Set general COM security levels --------------------------

	//hres = CoInitializeSecurity(
	//	NULL,
	//	-1,                          // COM authentication
	//	NULL,                        // Authentication services
	//	NULL,                        // Reserved
	//	RPC_C_AUTHN_LEVEL_DEFAULT,   // Default authentication 
	//	RPC_C_IMP_LEVEL_IMPERSONATE, // Default Impersonation  
	//	NULL,                        // Authentication info
	//	EOAC_NONE,                   // Additional capabilities 
	//	NULL                         // Reserved
	//);


	//if (FAILED(hres))
	//{
	//	CoUninitialize();
	//	return strMainboardSerial;                    // Program has failed.
	//}

	// Step 3: ---------------------------------------------------
	// Obtain the initial locator to WMI -------------------------

	IWbemLocator *pLoc = NULL;

	hres = CoCreateInstance(
		CLSID_WbemLocator,
		0,
		CLSCTX_INPROC_SERVER,
		IID_IWbemLocator, (LPVOID *)&pLoc);

	if (FAILED(hres))
	{
		CoUninitialize();
		return strMainboardSerial;                 // Program has failed.
	}

	// Step 4: -----------------------------------------------------
	// Connect to WMI through the IWbemLocator::ConnectServer method

	IWbemServices *pSvc = NULL;

	// Connect to the root\cimv2 namespace with
	// the current user and obtain pointer pSvc
	// to make IWbemServices calls.
	hres = pLoc->ConnectServer(
		_bstr_t(L"ROOT\\CIMV2"), // Object path of WMI namespace		
		NULL,                    // User name. NULL = current user
		NULL,                    // User password. NULL = current
		0,                       // Locale. NULL indicates current
		NULL,                    // Security flags.
		0,                       // Authority (for example, Kerberos)
		0,                       // Context object 
		&pSvc                    // pointer to IWbemServices proxy
	);

	if (FAILED(hres))
	{
		pLoc->Release();
		CoUninitialize();
		return strMainboardSerial;                // Program has failed.
	}

	//cout << "Connected to ROOT\\CIMV2 WMI namespace" << endl;

	// Step 5: --------------------------------------------------
	// Set security levels on the proxy -------------------------

	hres = CoSetProxyBlanket(
		pSvc,                        // Indicates the proxy to set
		RPC_C_AUTHN_WINNT,           // RPC_C_AUTHN_xxx
		RPC_C_AUTHZ_NONE,            // RPC_C_AUTHZ_xxx
		NULL,                        // Server principal name 
		RPC_C_AUTHN_LEVEL_CALL,      // RPC_C_AUTHN_LEVEL_xxx 
		RPC_C_IMP_LEVEL_IMPERSONATE, // RPC_C_IMP_LEVEL_xxx
		NULL,                        // client identity
		EOAC_NONE                    // proxy capabilities 
	);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strMainboardSerial;               // Program has failed.
	}

	// Step 6: --------------------------------------------------
	// Use the IWbemServices pointer to make requests of WMI ----

	// For example, get the name of the operating system
	IEnumWbemClassObject* pEnumerator = NULL;
	hres = pSvc->ExecQuery(
		bstr_t("WQL"),
		//bstr_t("SELECT * FROM Win32_OperatingSystem"),
		bstr_t("SELECT SerialNumber FROM WIN32_BaseBoard"),
		//bstr_t("SELECT SerialNumber FROM Win32_PhysicalMemory"),
		//bstr_t("SELECT SerialNumber FROM Win32_DiskDrive"),
		//bstr_t("SELECT InterfaceType FROM Win32_DiskDrive"),
		WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
		NULL,
		&pEnumerator);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strMainboardSerial;               // Program has failed.
	}

	// Step 7: -------------------------------------------------
	// Get the data from the query in step 6 -------------------

	IWbemClassObject *pclsObj = NULL;
	ULONG uReturn = 0;

	while (pEnumerator)
	{
		HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1,
			&pclsObj, &uReturn);

		if (0 == uReturn)
		{
			break;
		}

		VARIANT vtProp;

		// Get the value of the Name property
		hr = pclsObj->Get(L"SerialNumber", 0, &vtProp, 0, 0);
		VariantClear(&vtProp);
		CString str;
		strMainboardSerial = vtProp.bstrVal;
		//AfxMessageBox(str);
		pclsObj->Release();
	}

	// Cleanup
	// ========

	pSvc->Release();
	pLoc->Release();
	pEnumerator->Release();
	CoUninitialize();

	if (strMainboardSerial.GetLength() > 16)
	{
		strMainboardSerial = strMainboardSerial.Left(16);
	}

	return strMainboardSerial;
}

CString CUniCipherManager::GetMemorySerial()
{
	CString strMemorySerial;

	// Step 1: --------------------------------------------------
	// Initialize COM. ------------------------------------------
	HRESULT hres;
	//hres = CoInitializeEx(0, COINIT_APARTMENTTHREADED);
	hres = CoInitialize(NULL);
	if (FAILED(hres))
	{
		return strMemorySerial;                  // Program has failed.
	}

	// Step 2: --------------------------------------------------
	// Set general COM security levels --------------------------

	//hres = CoInitializeSecurity(
	//	NULL,
	//	-1,                          // COM authentication
	//	NULL,                        // Authentication services
	//	NULL,                        // Reserved
	//	RPC_C_AUTHN_LEVEL_DEFAULT,   // Default authentication 
	//	RPC_C_IMP_LEVEL_IMPERSONATE, // Default Impersonation  
	//	NULL,                        // Authentication info
	//	EOAC_NONE,                   // Additional capabilities 
	//	NULL                         // Reserved
	//);


	//if (FAILED(hres))
	//{
	//	CoUninitialize();
	//	return strMemorySerial;                    // Program has failed.
	//}

	// Step 3: ---------------------------------------------------
	// Obtain the initial locator to WMI -------------------------

	IWbemLocator *pLoc = NULL;

	hres = CoCreateInstance(
		CLSID_WbemLocator,
		0,
		CLSCTX_INPROC_SERVER,
		IID_IWbemLocator, (LPVOID *)&pLoc);

	if (FAILED(hres))
	{
		CoUninitialize();
		return strMemorySerial;                 // Program has failed.
	}

	// Step 4: -----------------------------------------------------
	// Connect to WMI through the IWbemLocator::ConnectServer method

	IWbemServices *pSvc = NULL;

	// Connect to the root\cimv2 namespace with
	// the current user and obtain pointer pSvc
	// to make IWbemServices calls.
	hres = pLoc->ConnectServer(
		_bstr_t(L"ROOT\\CIMV2"), // Object path of WMI namespace		
		NULL,                    // User name. NULL = current user
		NULL,                    // User password. NULL = current
		0,                       // Locale. NULL indicates current
		NULL,                    // Security flags.
		0,                       // Authority (for example, Kerberos)
		0,                       // Context object 
		&pSvc                    // pointer to IWbemServices proxy
	);

	if (FAILED(hres))
	{
		pLoc->Release();
		CoUninitialize();
		return strMemorySerial;                // Program has failed.
	}

	//cout << "Connected to ROOT\\CIMV2 WMI namespace" << endl;

	// Step 5: --------------------------------------------------
	// Set security levels on the proxy -------------------------

	hres = CoSetProxyBlanket(
		pSvc,                        // Indicates the proxy to set
		RPC_C_AUTHN_WINNT,           // RPC_C_AUTHN_xxx
		RPC_C_AUTHZ_NONE,            // RPC_C_AUTHZ_xxx
		NULL,                        // Server principal name 
		RPC_C_AUTHN_LEVEL_CALL,      // RPC_C_AUTHN_LEVEL_xxx 
		RPC_C_IMP_LEVEL_IMPERSONATE, // RPC_C_IMP_LEVEL_xxx
		NULL,                        // client identity
		EOAC_NONE                    // proxy capabilities 
	);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strMemorySerial;               // Program has failed.
	}

	// Step 6: --------------------------------------------------
	// Use the IWbemServices pointer to make requests of WMI ----

	// For example, get the name of the operating system
	IEnumWbemClassObject* pEnumerator = NULL;
	hres = pSvc->ExecQuery(
		bstr_t("WQL"),
		//bstr_t("SELECT * FROM Win32_OperatingSystem"),
		//bstr_t("SELECT SerialNumber FROM WIN32_BaseBoard"),
		bstr_t("SELECT SerialNumber FROM Win32_PhysicalMemory"),
		//bstr_t("SELECT SerialNumber FROM Win32_DiskDrive"),
		//bstr_t("SELECT InterfaceType FROM Win32_DiskDrive"),
		WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
		NULL,
		&pEnumerator);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strMemorySerial;               // Program has failed.
	}

	// Step 7: -------------------------------------------------
	// Get the data from the query in step 6 -------------------

	IWbemClassObject *pclsObj = NULL;
	ULONG uReturn = 0;

	CString str;
	while (pEnumerator)
	{
		HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1,
			&pclsObj, &uReturn);

		if (0 == uReturn)
		{
			break;
		}

		VARIANT vtProp;

		// Get the value of the Name property
		hr = pclsObj->Get(L"SerialNumber", 0, &vtProp, 0, 0);
		VariantClear(&vtProp);

		strMemorySerial += vtProp.bstrVal;
		//AfxMessageBox(str);
		pclsObj->Release();
	}

	// Cleanup
	// ========

	pSvc->Release();
	pLoc->Release();
	pEnumerator->Release();
	CoUninitialize();

	if (strMemorySerial.GetLength() > 16)
	{
		strMemorySerial = strMemorySerial.Left(16);
	}

	return strMemorySerial;
}


CString CUniCipherManager::GetOsInstallDate()
{
	CString strOsInstallDate;

	// Step 1: --------------------------------------------------
	// Initialize COM. ------------------------------------------
	HRESULT hres;
	hres = CoInitialize(NULL);
	//hres = CoInitializeEx(0, COINIT_MULTITHREADED);
	if (FAILED(hres))
	{
		return strOsInstallDate;                  // Program has failed.
	}

	// Step 2: --------------------------------------------------
	// Set general COM security levels --------------------------

	//hres = CoInitializeSecurity(
	//	NULL,
	//	-1,                          // COM authentication
	//	NULL,                        // Authentication services
	//	NULL,                        // Reserved
	//	RPC_C_AUTHN_LEVEL_DEFAULT,   // Default authentication 
	//	RPC_C_IMP_LEVEL_IMPERSONATE, // Default Impersonation  
	//	NULL,                        // Authentication info
	//	EOAC_NONE,                   // Additional capabilities 
	//	NULL                         // Reserved
	//);


	//if (FAILED(hres))
	//{
	//	CoUninitialize();
	//	return strOsInstallDate;                    // Program has failed.
	//}

	// Step 3: ---------------------------------------------------
	// Obtain the initial locator to WMI -------------------------

	IWbemLocator *pLoc = NULL;

	hres = CoCreateInstance(
		CLSID_WbemLocator,
		0,
		CLSCTX_INPROC_SERVER,
		IID_IWbemLocator, (LPVOID *)&pLoc);

	if (FAILED(hres))
	{
		CoUninitialize();
		return strOsInstallDate;                 // Program has failed.
	}

	// Step 4: -----------------------------------------------------
	// Connect to WMI through the IWbemLocator::ConnectServer method

	IWbemServices *pSvc = NULL;

	// Connect to the root\cimv2 namespace with
	// the current user and obtain pointer pSvc
	// to make IWbemServices calls.
	hres = pLoc->ConnectServer(
		_bstr_t(L"ROOT\\CIMV2"), // Object path of WMI namespace		
		NULL,                    // User name. NULL = current user
		NULL,                    // User password. NULL = current
		0,                       // Locale. NULL indicates current
		NULL,                    // Security flags.
		0,                       // Authority (for example, Kerberos)
		0,                       // Context object 
		&pSvc                    // pointer to IWbemServices proxy
	);

	if (FAILED(hres))
	{
		pLoc->Release();
		CoUninitialize();
		return strOsInstallDate;                // Program has failed.
	}

	//cout << "Connected to ROOT\\CIMV2 WMI namespace" << endl;

	// Step 5: --------------------------------------------------
	// Set security levels on the proxy -------------------------

	hres = CoSetProxyBlanket(
		pSvc,                        // Indicates the proxy to set
		RPC_C_AUTHN_WINNT,           // RPC_C_AUTHN_xxx
		RPC_C_AUTHZ_NONE,            // RPC_C_AUTHZ_xxx
		NULL,                        // Server principal name 
		RPC_C_AUTHN_LEVEL_CALL,      // RPC_C_AUTHN_LEVEL_xxx 
		RPC_C_IMP_LEVEL_IMPERSONATE, // RPC_C_IMP_LEVEL_xxx
		NULL,                        // client identity
		EOAC_NONE                    // proxy capabilities 
	);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strOsInstallDate;               // Program has failed.
	}

	// Step 6: --------------------------------------------------
	// Use the IWbemServices pointer to make requests of WMI ----

	// For example, get the name of the operating system
	IEnumWbemClassObject* pEnumerator = NULL;
	hres = pSvc->ExecQuery(
		bstr_t("WQL"),
		//bstr_t("SELECT * FROM Win32_OperatingSystem"),
		//bstr_t("SELECT SerialNumber FROM WIN32_BaseBoard"),
		bstr_t("SELECT InstallDate FROM Win32_OperatingSystem"),
		//bstr_t("SELECT SerialNumber FROM Win32_PhysicalMemory"),
		//bstr_t("SELECT SerialNumber FROM Win32_DiskDrive"),
		//bstr_t("SELECT InterfaceType FROM Win32_DiskDrive"),
		WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY,
		NULL,
		&pEnumerator);

	if (FAILED(hres))
	{
		pSvc->Release();
		pLoc->Release();
		CoUninitialize();
		return strOsInstallDate;               // Program has failed.
	}

	// Step 7: -------------------------------------------------
	// Get the data from the query in step 6 -------------------

	IWbemClassObject *pclsObj = NULL;
	ULONG uReturn = 0;

	CString str;
	while (pEnumerator)
	{
		HRESULT hr = pEnumerator->Next(WBEM_INFINITE, 1,
			&pclsObj, &uReturn);

		if (0 == uReturn)
		{
			break;
		}

		VARIANT vtProp;

		// Get the value of the Name property
		hr = pclsObj->Get(L"InstallDate", 0, &vtProp, 0, 0);
		VariantClear(&vtProp);

		strOsInstallDate += vtProp.bstrVal;
		strOsInstallDate = strOsInstallDate.Left(14);
		//AfxMessageBox(str);
		pclsObj->Release();
	}

	// Cleanup
	// ========

	pSvc->Release();
	pLoc->Release();
	pEnumerator->Release();
	CoUninitialize();

	if (strOsInstallDate.GetLength() > 16)
	{
		strOsInstallDate = strOsInstallDate.Left(16);
	}

	return strOsInstallDate;
}

BOOL CUniCipherManager::GetIP(CStringArray& strIPArray)
{
	CStringA strIPAddress;

	PIP_ADAPTER_INFO pAdapterInfo;
	PIP_ADAPTER_INFO pAdapter = NULL;
	DWORD dwRetVal = 0;

	ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
	pAdapterInfo = new IP_ADAPTER_INFO[ulOutBufLen];

	if (pAdapterInfo == NULL)
		return FALSE;

	if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
	{
		delete pAdapterInfo;
		pAdapterInfo = new IP_ADAPTER_INFO[ulOutBufLen];
		if (pAdapterInfo == NULL)
			return FALSE;
	}

	if ((dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen)) == NO_ERROR)
	{
		pAdapter = pAdapterInfo;
		while (pAdapter)
		{
			strIPAddress.Format("%s", pAdapter->IpAddressList.IpAddress.String);
			strIPArray.Add(CA2T(strIPAddress));
			pAdapter = pAdapter->Next;
		}
	}

	delete pAdapterInfo;
	pAdapterInfo = NULL;
	return TRUE;
}

BOOL CUniCipherManager::GetMacAddress(CStringArray& strMacArray, CString strSpecifiedIP)
{
	PIP_ADAPTER_INFO pAdapterInfo;
	PIP_ADAPTER_INFO pAdapter = NULL;
	DWORD dwRetVal = 0;

	ULONG ulOutBufLen = sizeof(IP_ADAPTER_INFO);
	pAdapterInfo = new IP_ADAPTER_INFO[ulOutBufLen];

	if (pAdapterInfo == NULL)
		return FALSE;

	if (GetAdaptersInfo(pAdapterInfo, &ulOutBufLen) == ERROR_BUFFER_OVERFLOW)
	{
		delete pAdapterInfo;
		pAdapterInfo = new IP_ADAPTER_INFO[ulOutBufLen];
		if (pAdapterInfo == NULL)
			return FALSE;
	}

	if ((dwRetVal = GetAdaptersInfo(pAdapterInfo, &ulOutBufLen)) == NO_ERROR)
	{
		pAdapter = pAdapterInfo;
		while (pAdapter)
		{
			CStringA strMacAddress;
			//strMacAddress.Format("%02X:%02X:%02X:%02X:%02X:%02X",
			strMacAddress.Format("%02X%02X%02X%02X%02X%02X",
				pAdapter->Address[0],
				pAdapter->Address[1],
				pAdapter->Address[2],
				pAdapter->Address[3],
				pAdapter->Address[4],
				pAdapter->Address[5]);

			CStringA strIPAddress;
			strIPAddress.Format("%s", pAdapter->IpAddressList.IpAddress.String);

			//if (strSpecifiedIP.GetLength() > 0)
			{
				//if (strIPAddress.Find(CT2A(strSpecifiedIP)) >= 0)
				{
					if (strMacAddress.CompareNoCase("000000000000") != 0)
					{
						strMacArray.Add(CA2T(strMacAddress));
					}
					//break;
				}
			}
			/*
			else
			{
			if (strIPAddress.Left(1) != L"0")
			{
			strMacArray.Add(CA2T(strMacAddress));
			}
			}
			*/
			pAdapter = pAdapter->Next;
		}
	}

	delete pAdapterInfo;
	pAdapterInfo = NULL;
	return TRUE;
}


BOOL CUniCipherManager::SplitLicenseData(CString strLicense)
{
	m_arrLicenseSplit.RemoveAll();

	if (strLicense.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		strPos = strLicense;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				m_arrLicenseSplit.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
		if (m_arrLicenseSplit.GetCount() > 0)
			return TRUE;
	}
	return FALSE;
}

BOOL CUniCipherManager::LicenseVerify(CString strLicense)
{
	// TODO: Add your control notification handler code here
	CString strDecodedLicense, strTemp;

	CString strEncryptMainboardSerial, strEncryptMemorySerial, strEncryptSpecialKey;
	CString strMainboardSerial, strMemorySerial;

	CString strComplexDecoded;

	m_strMainboardSerial = GetMainboardSerial();
	m_strMemorySerial = GetMemorySerial();
	if (m_strMainboardSerial.IsEmpty())
	{
		m_strMainboardSerial = GetOsInstallDate();
		//AfxMessageBox(m_strMainboardSerial);
	}
	if (m_strMemorySerial.IsEmpty())
	{
		m_strMemorySerial = GetOsInstallDate();
		//AfxMessageBox(m_strMemorySerial);
	}

	strDecodedLicense = m_cryptAPI.Decrypt(strLicense);
	
	strComplexDecoded = m_cipher.ComplexSubstitutionDecrypt(strDecodedLicense);

	if (SplitLicenseData(strDecodedLicense) == TRUE)
	{
		//if (m_arrLicenseSplit.GetCount() < 11)
		//{
		//	//AfxMessageBox(L"FAIL to split");
		//	return FALSE;
		//}

		strEncryptMainboardSerial = m_arrLicenseSplit.GetAt(0);
		strEncryptMemorySerial = m_arrLicenseSplit.GetAt(1);

		strMainboardSerial = m_cipher.ComplexSubstitutionDecrypt(strEncryptMainboardSerial);
		strMemorySerial = m_cipher.ComplexSubstitutionDecrypt(strEncryptMemorySerial);

		if (m_strMainboardSerial != strMainboardSerial) m_strMainboardSerial.Empty();
		if (m_strMemorySerial != strMemorySerial)		m_strMemorySerial.Empty();

		//		m_strMacAddress = m_arrLicenseSplit.GetAt(0);
		m_strLicenseType = m_arrLicenseSplit.GetAt(2);
		m_strProductCode = m_arrLicenseSplit.GetAt(3);
		m_strVersion = m_arrLicenseSplit.GetAt(4);
		m_strStart = m_arrLicenseSplit.GetAt(5);
		m_strEnd = m_arrLicenseSplit.GetAt(6);
		m_strUserKey = m_arrLicenseSplit.GetAt(7);
		m_strLicenseNum = m_arrLicenseSplit.GetAt(8);
		m_strExamNum = m_arrLicenseSplit.GetAt(9);
		strEncryptSpecialKey = m_arrLicenseSplit.GetAt(10);
		m_strSpecialKey = m_cipher.ComplexSubstitutionDecrypt(strEncryptSpecialKey);
	}

	BOOL bSame = TRUE;
	/*	m_strMacAddress.Remove(L'*');
	for (int i = 0; i < m_arrMac.GetCount(); i++)
	{
	if (m_strMacAddress == m_arrMac.GetAt(i))
	{
	bMacMatched = TRUE;
	break;
	}
	}
	*/
	if (m_strMainboardSerial.IsEmpty() || strMemorySerial.IsEmpty())
	{
		//AfxMessageBox(L"Fail get mainboard");
		bSame = FALSE;
	}
	if (m_strProductCodeOrigin != m_strProductCode)
	{
		//AfxMessageBox(L"Fail get product code");
		bSame = FALSE;
	}
	if (m_strUserKeyOrign != m_strUserKey)
	{
		//AfxMessageBox(L"Fail get User Key");
		bSame = FALSE;
	}
	if (m_strSpecialKeyOrign != m_strSpecialKey)
	{
		//AfxMessageBox(L"S Key");
		bSame = FALSE;
	}

	if (bSame == TRUE)
	{
		//		((CLogInDlg*)GetParent())->m_bSiteLicense = FALSE;
		return TRUE;
	}
	else
	{
		//AfxMessageBox(L"Anyway Fail");
		//		((CLogInDlg*)GetParent())->m_bSiteLicense = TRUE;
		return FALSE;
	}
}
BOOL CUniCipherManager::LicenseVerifyDetector(CString strLicense)
{
	// TODO: Add your control notification handler code here
	CString strDecodedLicense, strComplexDecodedLicense, strTemp, strLog;

	CString strEncryptMainboardSerial, strEncryptMemorySerial, strEncryptSpecialKey;
	CString strMainboardSerial, strMemorySerial, strSerial1, strSerial2, strSerial3, strDetType, strVersion, strModule;
	//AfxMessageBox(L"");
	m_strMainboardSerial = GetMainboardSerial();
	m_strMemorySerial = GetMemorySerial();
	if (m_strMainboardSerial.IsEmpty())
	{
		m_strMainboardSerial = GetOsInstallDate();
		//AfxMessageBox(m_strMainboardSerial);
	}
	if (m_strMemorySerial.IsEmpty())
	{
		m_strMemorySerial = GetOsInstallDate();
		//AfxMessageBox(m_strMemorySerial);
	}
	//m_arrMac.RemoveAll();
	//GetMacAddress(m_arrMac, strTemp);
	strDecodedLicense = m_cryptAPI.Decrypt(strLicense);
	strComplexDecodedLicense = m_cipher.ComplexSubstitutionDecrypt(strDecodedLicense);
	//AfxMessageBox(strDecodedLicense);
	if (SplitLicenseData(strComplexDecodedLicense) == TRUE)
	{
		if (m_arrLicenseSplit.GetCount() != 10)
		{
			strLog.Format(L"LicenseVerifyDetector::FAIL to split\n");
			UniTrace(strLog);
			//AfxMessageBox(L"LicenseVerifyDetector::FAIL to split");
			return FALSE;
		}
		m_strLicenseType = m_arrLicenseSplit.GetAt(0);
		m_strLicenseType = m_strLicenseType.Right(1);
		strEncryptMainboardSerial = m_arrLicenseSplit.GetAt(1);
		strEncryptMemorySerial = m_arrLicenseSplit.GetAt(2);

		strMainboardSerial = m_cipher.ComplexSubstitutionDecrypt(strEncryptMainboardSerial);
		strMemorySerial = m_cipher.ComplexSubstitutionDecrypt(strEncryptMemorySerial);

		if (m_strMainboardSerial != strMainboardSerial)
		{
			m_strMainboardSerial.Empty();
		}
		if (m_strMemorySerial != strMemorySerial)
		{
			m_strMemorySerial.Empty();
		}

		//		m_strMacAddress = m_arrLicenseSplit.GetAt(0);
		strSerial1 = m_arrLicenseSplit.GetAt(3);
		m_strSerial1 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial1));

		strSerial2 = m_arrLicenseSplit.GetAt(4);
		m_strSerial2 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial2));

		strSerial3 = m_arrLicenseSplit.GetAt(5);
		m_strSerial3 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial3));

		m_strExamNum = m_arrLicenseSplit.GetAt(6);

		m_strVersion = m_arrLicenseSplit.GetAt(7);
		m_strLicenseIssueDate = m_arrLicenseSplit.GetAt(8);
		m_strModule = m_arrLicenseSplit.GetAt(9);
		m_strModule = m_strModule.Left(1);
	}

	BOOL bSame = TRUE;
	strLog.Format(L"[LICENSE VERIFY] TYPE: %s, MainBoard: %s, Memory:%s, Serial1:%s, Serial2:%s, Serial3:%s, ExamNo:%s\n", m_strLicenseType, m_strMainboardSerial, strMemorySerial, m_strSerial1, m_strSerial2, m_strSerial3, m_strExamNum);
	UniTrace(strLog);

	if (m_strMainboardSerial.IsEmpty() || strMemorySerial.IsEmpty())
	{
		bSame = FALSE;
	}
	if (CheckLicenseVersionCompatible() == FALSE)
	{
		bSame = FALSE;
	}
	if (bSame == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
BOOL CUniCipherManager::LicenseVerifyRockeyDetector(CString strLicense)
{
	// TODO: Add your control notification handler code here
	CString strDecodedLicense, strComplexDecodedLicense, strTemp, strLog;

	CString strHIDinLicense, strHIDinLicenseReverse, strEncryptSpecialKey, strHIDinLicenseEncrypted, strHIDinLicenseReverseEncrypted;
	CString strMainboardSerial, strMemorySerial, strSerial1, strSerial2, strSerial3, strDetType, strVersion, strModule;

	strDecodedLicense = m_cryptAPI.Decrypt(strLicense);
	strComplexDecodedLicense = m_cipher.ComplexSubstitutionDecrypt(strDecodedLicense);

	if (SplitLicenseData(strComplexDecodedLicense) == TRUE)
	{
		if (m_arrLicenseSplit.GetCount() != 10)
		{
			strLog.Format(L"LicenseVerifyDetector::FAIL to split\n");
			UniTrace(strLog);
			//AfxMessageBox(L"LicenseVerifyDetector::FAIL to split");
			return FALSE;
		}
		m_strLicenseType = m_arrLicenseSplit.GetAt(0);
		m_strLicenseType = m_strLicenseType.Right(1);
		strHIDinLicenseEncrypted = m_arrLicenseSplit.GetAt(1);
		strHIDinLicenseReverseEncrypted = m_arrLicenseSplit.GetAt(2);

		strHIDinLicense = m_cipher.ComplexSubstitutionDecrypt(strHIDinLicenseEncrypted);
		strHIDinLicenseReverse = m_cipher.ComplexSubstitutionDecrypt(strHIDinLicenseReverseEncrypted);

		if (m_strRockeyHID != strHIDinLicense)
		{
			m_strRockeyHID.Empty();
		}
		if (m_strRockeyHIDReverse != strHIDinLicenseReverse)
		{
			m_strRockeyHIDReverse.Empty();
		}

		//		m_strMacAddress = m_arrLicenseSplit.GetAt(0);
		strSerial1 = m_arrLicenseSplit.GetAt(3);
		m_strSerial1 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial1));

		strSerial2 = m_arrLicenseSplit.GetAt(4);
		m_strSerial2 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial2));

		strSerial3 = m_arrLicenseSplit.GetAt(5);
		m_strSerial3 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial3));

		m_strExamNum = m_arrLicenseSplit.GetAt(6);

		m_strVersion = m_arrLicenseSplit.GetAt(7);
		m_strLicenseIssueDate = m_arrLicenseSplit.GetAt(8);
		m_strModule = m_arrLicenseSplit.GetAt(9);
		m_strModule = m_strModule.Left(1);
	}

	BOOL bSame = TRUE;
	strLog.Format(L"[LICENSE VERIFY] TYPE: %s, MainBoard: %s, Memory:%s, Serial1:%s, Serial2:%s, Serial3:%s, ExamNo:%s\n", m_strLicenseType, m_strMainboardSerial, strMemorySerial, m_strSerial1, m_strSerial2, m_strSerial3, m_strExamNum);
	UniTrace(strLog);

	if (m_strRockeyHID.IsEmpty() || m_strRockeyHIDReverse.IsEmpty())
	{
		bSame = FALSE;
	}
	if (CheckLicenseVersionCompatible() == FALSE)
	{
		bSame = FALSE;
	}

	if (bSame == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}
}
CString CUniCipherManager::InternalEncrypt(CString str)
{
	CString strReturn;
	
	strReturn = m_cryptAPI.Encrypt(str);
	
	return strReturn;
}

CString CUniCipherManager::InternalDecrypt(CString str)
{
	CString strReturn;
	
	strReturn = m_cryptAPI.Decrypt(str);
	
	return strReturn;
}
BOOL CUniCipherManager::CheckRockey(int nIndex)
{
	DWORD HID = m_rockey.FindKey(nIndex);
	if (HID)
	{
		if (m_rockey.OpenKey(nIndex) == TRUE)
		{
			m_strRockeyHID.Format(L"%x",HID);
			m_strRockeyHIDReverse = m_strRockeyHID;
			m_strRockeyHIDReverse.MakeReverse();
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;
}

int CUniCipherManager::CheckModule(int nModule, int nIndex)
{
	int nModlueNo = 0;
	if (m_rockey.GetHandleIndex() >= nIndex)
	{
		nModlueNo = m_rockey.ReadModuleCount(nModule, nIndex);
	}
	return nModlueNo;
}

CString CUniCipherManager::ReadUserData(int nUDZ, int nIndex)
{
	CString strReturn;
	if (m_rockey.GetHandleIndex() >= nIndex)
	{
		if(nUDZ == 0)
			strReturn = m_rockey.ReadUDZ(nIndex, 0, 499);
		else if(nUDZ==1)
			strReturn = m_rockey.ReadUDZ(nIndex, 500, 499);
	}
	return strReturn;
}

CString CUniCipherManager::ReadHID(int nIndex)
{
	CString strReturn;
	if (m_rockey.GetHandleIndex() >= nIndex)
	{
		DWORD dwHID = 0;
		dwHID = m_rockey.FindKey(nIndex);
		strReturn.Format(L"%08X", dwHID);
	}
	return strReturn;
}

CString CUniCipherManager::ReadUserID(int nIndex)
{
	CString strReturn;
	if (m_rockey.GetHandleIndex() >= nIndex)
	{
		DWORD dwUserID = 0;
		strReturn = m_rockey.ReadUserID(nIndex);
	}
	return strReturn;
}


BOOL CUniCipherManager::CheckRockeyLicense(CString strUserData)
{
	CString strTemp;
	CStringArray arrTemp;

	if (strUserData.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		if (strUserData.Find('|', 0) < 0)
		{
			strUserData += L"|";
		}
		strPos = strUserData;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);

		if (arrTemp.GetCount() >= 3)
		{
			strTemp = arrTemp[0];
			if (strTemp.MakeUpper() != L"WINELTECH") return FALSE;
			strTemp = arrTemp[1];
			if (strTemp.MakeUpper() != L"UNIWORKS") return FALSE;
			strTemp = arrTemp[2];
			m_strRockeyLicensedVersion = strTemp.Right(strTemp.GetLength() - 1);
			return TRUE;
		}
	}
	return FALSE;
}

CString CUniCipherManager::SerialBack(CString strSerialComplex)
{
	CString strReturn;
	for (int i = 0; i < strSerialComplex.GetLength(); i++)
	{
		if (i % 2 == 0)
		{
			strReturn += strSerialComplex[i];
		}
	}
	return strReturn;
}

BOOL CUniCipherManager::ValidateRockeyUpdate(CString strLic)
{
	CString strDecodedLicense, strComplexDecodedLicense, strTemp, strLog;

	CString strHIDinLicense, strHIDinLicenseReverse, strEncryptSpecialKey, strHIDinLicenseEncrypted, strHIDinLicenseReverseEncrypted;
	CString strLicenseType, strMainboardSerial, strMemorySerial, strSerial1, strSerial2, strSerial3, strDetType, strVersion, strModule;
	CStringArray arrLicenseSplit;

	strDecodedLicense = m_cryptAPI.Decrypt(strLic);
	strComplexDecodedLicense = m_cipher.ComplexSubstitutionDecrypt(strDecodedLicense);

	if (SplitLicenseData(strComplexDecodedLicense) == TRUE)
	{
		if (m_arrLicenseSplit.GetCount() != 10)
		{
			strLog.Format(L"LicenseVerifyDetector::FAIL to split\n");
			UniTrace(strLog);
			//AfxMessageBox(L"LicenseVerifyDetector::FAIL to split");
			return FALSE;
		}
		strLicenseType = m_arrLicenseSplit.GetAt(0);
		strLicenseType = strLicenseType.Right(1);

		strHIDinLicenseEncrypted = m_arrLicenseSplit.GetAt(1);

		strHIDinLicenseReverseEncrypted = m_arrLicenseSplit.GetAt(2);

		strHIDinLicense = m_cipher.ComplexSubstitutionDecrypt(strHIDinLicenseEncrypted);
		strHIDinLicenseReverse = m_cipher.ComplexSubstitutionDecrypt(strHIDinLicenseReverseEncrypted);

		if (m_strRockeyHID != strHIDinLicense)
		{
			return FALSE;
		}
		if (m_strRockeyHIDReverse != strHIDinLicenseReverse)
		{
			return FALSE;
		}
		//strSerial1 = m_arrLicenseSplit.GetAt(3);
		//strSerial1 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial1));

		//strSerial2 = m_arrLicenseSplit.GetAt(4);
		//strSerial2 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial2));

		//strSerial3 = m_arrLicenseSplit.GetAt(5);
		//strSerial3 = SerialBack(m_cipher.ComplexSubstitutionDecrypt(strSerial3));

		//strExamNum = m_arrLicenseSplit.GetAt(6);

		//strVersion = m_arrLicenseSplit.GetAt(7);
		//strLicenseIssueDate = m_arrLicenseSplit.GetAt(8);
		//m_strModule = m_arrLicenseSplit.GetAt(9);
		//m_strModule = m_strModule.Left(1);
	}
	return TRUE;
}


BOOL CUniCipherManager::UpdateRockey(CString strLic, int nIndex)
{
	DWORD HID = 0;
	HID = m_rockey.FindKey(nIndex);
	//CString strRockeyHID;
	if (HID > 0)
	{
		if (m_rockey.OpenKey(nIndex) == TRUE)
		{
			//strRockeyHID.Format(L"%x", HID);
			m_rockey.WriteUDZ(strLic, nIndex, 500, 499);
			return TRUE;
		}
		else
			return FALSE;
	}
	else
	{
		return FALSE;
	}
}

CString CUniCipherManager::GenSystemKeyFromHID()
{
	CString strKey, strEncryptedKey;
	if (m_strRockeyHID.GetLength() > 0 && m_strRockeyHIDReverse.GetLength() > 0)
	{
		strKey = m_strRockeyHID + L"|" + m_strRockeyHIDReverse + L"|";
		strEncryptedKey = m_cryptAPI.Encrypt(strKey);
		return strEncryptedKey;
	}
	return strEncryptedKey;
}


BOOL CUniCipherManager::CheckLicenseVersionCompatible()
{
	CString strLicenseIssueDate, strTemp, strLicenseExpiredYear, strLicenseExpiredMonth, strLicenseExpiredDate;
	int nLicIssueDate = 0, nLicExpireDate = 0, nTempYear = 0, nTempMonth = 0, nPackageBuildDate = 0;

	strTemp = m_strLicenseIssueDate.Left(4);
	strLicenseIssueDate = m_strLicenseIssueDate.Right(4);
	strLicenseExpiredYear = strTemp.Right(2);
	strLicenseExpiredMonth = strLicenseIssueDate.Left(2);

	nTempYear = _tstoi(strLicenseExpiredYear);
	nTempYear += 1; // Basic Maintenance Year in Korea.

	nTempMonth = _tstoi(strLicenseExpiredMonth);
	nTempMonth += 12; // Margin

	if (nTempMonth > 12)
	{
		nTempMonth -= 12;
		nTempYear += 1;
	}

	strLicenseExpiredDate.Format(L"%02d%02d", nTempYear, nTempMonth);

	//nLicIssueDate = _tstoi(strLicenseIssueDate);
	nLicExpireDate = _tstoi(strLicenseExpiredDate);
	nPackageBuildDate = _tstoi(g_strPackageBuildDate);
	if (nPackageBuildDate > nLicExpireDate)
	{
		AfxMessageBox(L"Please update license based on maintenance contract to use this new package");
		return FALSE;
	}
	else
		return TRUE;
}