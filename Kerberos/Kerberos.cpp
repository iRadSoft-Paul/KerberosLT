
// Kerberos.cpp : 응용 프로그램에 대한 클래스 동작을 정의합니다.
//

#include "stdafx.h"
#include "afxwinappex.h"
#include "afxdialogex.h"
#include "Kerberos.h"
#include "MainFrm.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include "LoginDlg.h"
#include "definition.h"
#include "examloader.h"
#include "ExamBuilder.h"
#include "UniCipherManager.h"
#include "LoginLicenseDlg.h"
#include "SelfDump.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CRITICAL_SECTION g_CritSend;
CRITICAL_SECTION g_CritSendQueue;
CRITICAL_SECTION g_CritMWL;
CRITICAL_SECTION g_CritMWLSearch;
CRITICAL_SECTION g_CritFBM;
CRITICAL_SECTION g_CritSetFilter;
CRITICAL_SECTION g_CritGetRawImage;

CRITICAL_SECTION g_CritTrace;
CRITICAL_SECTION g_CritTraceA;
// CKerberosApp

BEGIN_MESSAGE_MAP(CKerberosApp, CWinApp)
	ON_COMMAND(ID_APP_ABOUT, &CKerberosApp::OnAppAbout)
END_MESSAGE_MAP()


// CKerberosApp 생성

CKerberosApp::CKerberosApp() : m_nCurSel(CB_ERR)
, m_nTheme(xtpControlThemeDefault)
, m_clrText(COLORREF_NULL)
, m_clrBack(COLORREF_NULL)
, m_clrEdge(COLORREF_NULL)
{
	// TODO: 아래 응용 프로그램 ID 문자열을 고유 ID 문자열로 바꾸십시오(권장).
	// 문자열에 대한 서식: CompanyName.ProductName.SubProduct.VersionInformation
	SetAppID(_T("Kerberos.AppID.NoVersion"));

	// TODO: 여기에 생성 코드를 추가합니다.
	// InitInstance에 모든 중요한 초기화 작업을 배치합니다.

	m_bInitialLicenseCheck = FALSE;


}

// 유일한 CKerberosApp 개체입니다.

CKerberosApp theApp;


// CKerberosApp 초기화

// For Dump Test
VOID Crash()
{
	INT *p = NULL;

	// ********  
	// crash it  
	// ********  
	(*p) = 10;
}

BOOL CKerberosApp::InitInstance()
{
	// 응용 프로그램 매니페스트가 ComCtl32.dll 버전 6 이상을 사용하여 비주얼 스타일을
	// 사용하도록 지정하는 경우, Windows XP 상에서 반드시 InitCommonControlsEx()가 필요합니다. 
	// InitCommonControlsEx()를 사용하지 않으면 창을 만들 수 없습니다.
//	INITCOMMONCONTROLSEX InitCtrls;
//	InitCtrls.dwSize = sizeof(InitCtrls);
	// 응용 프로그램에서 사용할 모든 공용 컨트롤 클래스를 포함하도록
	// 이 항목을 설정하십시오.
//	InitCtrls.dwICC = ICC_WIN95_CLASSES;
//	InitCommonControlsEx(&InitCtrls);

	CWinApp::InitInstance();

	CSelfDump cDump;

	// Debugger 등록  
	cDump.RegisterExceptionFilter();


	m_hMutex = NULL;
	XTPPaintManager()->SetTheme(xtpThemeVisualStudio2012Dark);
	// GDI Plus Initialization
	Gdiplus::GdiplusStartupInput gdiplusStartupInput;
	Gdiplus::GdiplusStartup(&m_gdiplusToken, &gdiplusStartupInput, NULL);

	//EnableTaskbarInteraction(FALSE);

	// RichEdit 컨트롤을 사용하려면  AfxInitRichEdit2()가 있어야 합니다.	
	// AfxInitRichEdit2();

	// 표준 초기화
	// 이들 기능을 사용하지 않고 최종 실행 파일의 크기를 줄이려면
	// 아래에서 필요 없는 특정 초기화
	// 루틴을 제거해야 합니다.
	// 해당 설정이 저장된 레지스트리 키를 변경하십시오.
	// TODO: 이 문자열을 회사 또는 조직의 이름과 같은
	// 적절한 내용으로 수정해야 합니다.
	SetRegistryKey(_T("로컬 응용 프로그램 마법사에서 생성된 응용 프로그램"));

	InitializeCriticalSection(&g_CritSend);
	InitializeCriticalSection(&g_CritSendQueue);
	InitializeCriticalSection(&g_CritMWL);
	InitializeCriticalSection(&g_CritFBM);
	InitializeCriticalSection(&g_CritSetFilter);
	InitializeCriticalSection(&g_CritMWLSearch);
	InitializeCriticalSection(&g_CritTrace);
	InitializeCriticalSection(&g_CritTraceA);
	InitializeCriticalSection(&g_CritGetRawImage);
	
	g_bOutputDebug = TRUE;

	BOOL bFound = FALSE;
	m_hMutex = ::CreateMutex(NULL, TRUE, L"KERBEROS");

	DWORD dwErr = ::GetLastError();
	if (dwErr == ERROR_ALREADY_EXISTS) {
		bFound = TRUE;
	}
	if (bFound == TRUE) {
		return FALSE;
	}
	AfxOleInit();
	AfxInitRichEdit();
	AfxEnableControlContainer();
	
	CUniFBManager::CreateInstance();
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
		
	CUniCipherManager::CreateInstance();
	CUniCipherManager * pCipher = NULL;
	pCipher = CUniCipherManager::GetInstance();
	CUniDataBox::CreateInstance();
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->m_StrTbType = LANG_KOREAN;
	pBox->Initialize();

	//CExamLoader::CreateInstance();
	//CExamLoader* pExamLoader = NULL;
	//pExamLoader = CExamLoader::GetInstance();

	//CExamBuilder::CreateInstance();
	//CExamBuilder* pExamBuilder = NULL;
	//pExamBuilder = CExamBuilder::GetInstance();

	LoadSettingXML();

	if (pFBM->ConnectLocalDB() == FALSE)
	{
		AfxMessageBox(MSG_DB_002);
		return FALSE;
	}
	pCipher->m_rockey.SetRockeyPassword(L"ghkdrywnsghkdrygus");
	//ushort P3 = 0x19ef, P4 = 0xe9e6;
	//pCipher->m_rockey.SetRockeyPrivateKey(P3, P4);

	if (CheckRegularLicense() == FALSE)
	{
		if (pCipher->CheckRockey() == FALSE)
		{
			if (CheckDemoLicense() == FALSE)
			{
				CLoginLicenseDlg dlg;
				dlg.DoModal();
				if (pBox->GetLicenseType() != L"DEMO")
				{
					return FALSE;
				}
			}
		}
		else
		{
			CString strUserData;

			//pCipher->m_rockey.WriteUDZ(L"HANSOL HWANG", 0, 500, 500);
			//pCipher->m_strRockeyHID = pCipher->ReadHID(); // nee to reopen.
			pCipher->m_strRockeyUserID = pCipher->ReadUserData();

			strUserData = pCipher->ReadUserData(1);
			//if (pCipher->CheckRockeyLicense(strUserData) == FALSE)
			if (pCipher->LicenseVerifyRockeyDetector(strUserData) == FALSE)
			{
				return FALSE;
			}
			else
			{
				pCipher->m_bUseRockey = TRUE;
			}
		}
	}

	m_bInitialLicenseCheck = TRUE;

	pFBM->BuildProcedureList();
	//pBox->m_pUserProfile->BuildEnhanceFilter();
//#ifndef _DEBUG
	CLoginDlg dlg;
	if (dlg.DoModal() == IDCANCEL)
	{
		return FALSE;
	}

	//LoadDetectorXML();

//#else
//	if (pFBM->CheckLogin(L"admin", L"1") == false)
//	{
//		AfxMessageBox(L"auto login fail (by admin)  in debug mode");
//	}
//#endif

	// 주 창을 만들기 위해 이 코드에서는 새 프레임 창 개체를
	// 만든 다음 이를 응용 프로그램의 주 창 개체로 설정합니다.
	CMainFrame* pFrame = new CMainFrame;
	if (!pFrame)
		return FALSE;

	m_pMainWnd = pFrame;
	// 프레임을 만들어 리소스와 함께 로드합니다.
	pFrame->LoadFrame(IDR_MAINFRAME,
		WS_OVERLAPPEDWINDOW | FWS_ADDTOTITLE, NULL,
		NULL);

//	AfxOleInit();
//	AfxInitRichEdit();

	// 창 하나만 초기화되었으므로 이를 표시하고 업데이트합니다.
	pFrame->ShowWindow(SW_SHOW);
	pFrame->UpdateWindow();
	return TRUE;
}

int CKerberosApp::ExitInstance()
{
	//TODO: 추가한 추가 리소스를 처리합니다.
	if (m_bInitialLicenseCheck)
	{
		WriteSettingXML();

		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		delete pBox;
	}

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	delete pFBM;

	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();
	pCipher->Clean();
	delete pCipher;

	Gdiplus::GdiplusShutdown(m_gdiplusToken);
	
	DeleteCriticalSection(&g_CritSend);
	DeleteCriticalSection(&g_CritSendQueue);
	DeleteCriticalSection(&g_CritMWL);
	DeleteCriticalSection(&g_CritFBM);
	DeleteCriticalSection(&g_CritSetFilter);
	DeleteCriticalSection(&g_CritMWLSearch);
	DeleteCriticalSection(&g_CritTrace);
	DeleteCriticalSection(&g_CritTraceA);
	DeleteCriticalSection(&g_CritGetRawImage);

	if (m_hMutex)
	{
		::ReleaseMutex(m_hMutex);
		::CloseHandle(m_hMutex);
	}

	return CWinApp::ExitInstance();
}

// CKerberosApp 메시지 처리기
CString CKerberosApp::GetCurrentDirectory()
{
	CString str;
	UINT uLen = 0;
	str.SetString(m_pszHelpFilePath);
	uLen = str.GetLength();
	// UNICODE SAMPLE
	// uLen = MultiByteToWideChar(CP_ACP, 0, m_pszHelpFilePath, -1, 0, 0);
	// lv_Len = MultiByteToWideChar(CP_ACP, 0, in_Src, -1, out_Dst, in_MaxLen);
	int m = 0;
	for (int i = 0; i <uLen; i++)
	{
		if (str.GetAt(uLen - i - 1) == '\\')
			break;
		m++;
	}
	return str.Left(str.GetLength() - m);
}


BOOL CKerberosApp::WriteSettingXML()
{
	//	CRect rt;
	//	this->GetWindowRect(&rt);

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CStringA strRight, strBottom, strScreenPosX, strScreenPosY, strXMLPath;
	CStringW strCurrentPathW, strXMLPathW;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());

	strCurrentPathW = pApp->GetCurrentDirectoryW();

	// Get user profile
	strXMLPath = strCurrentPathW + _T("Setting.xml");

	tinyxml2::XMLDocument docUser, docSystem;
	tinyxml2::XMLNode* pRoot;
	pRoot = docUser.NewElement("root");
	tinyxml2::XMLDeclaration* decl = docUser.NewDeclaration();

	docUser.InsertFirstChild(decl);
	//doc.InsertFirstChild(pRoot);
	docUser.InsertAfterChild(decl, pRoot);
	pBox->GetUserProfile()->Save(&docUser, pRoot);

	docUser.SaveFile(strXMLPath);

	// Download User Profile from DB ////////////////////////////
	//strXMLPathW = strXMLPath;
	//pFBM->UpdateUserProfile(strXMLPathW);
	/////////////////////////////////////////////////////////////

	// Get System Profile
	strXMLPath = strCurrentPathW + _T("SystemProfile.xml");
	pRoot = docSystem.NewElement("root");
	tinyxml2::XMLDeclaration* decl2 = docSystem.NewDeclaration();

	docSystem.InsertFirstChild(decl2);
	//doc.InsertFirstChild(pRoot);
	docSystem.InsertAfterChild(decl2, pRoot);
	pBox->GetSystemProfile()->Save(&docSystem, pRoot);

	docSystem.SaveFile(strXMLPath);

	return TRUE;
}

BOOL CKerberosApp::LoadSettingXML()
{
	tinyxml2::XMLDocument docUser, docSystem;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CRect rtScreen;
	CStringA strRight, strBottom, strScreenPosX, strScreenPosY, strXMLPath;
	CStringW strCurrentPathW, strXMLPathW;
	int iOutInt = 0;
	tinyxml2::XMLError eResult;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("Setting.xml");

	// Download User Profile from DB ////////////////////////////
	/*BOOL bFirstStart = FALSE;
	if (pBox->m_pUserProfile->m_bEmergencyLogin == FALSE)
	{
	strXMLPathW = strXMLPath;
	if (pFBM->SaveUserProfile(strXMLPathW) == FALSE)
	{
	bFirstStart = TRUE;
	}
	}*/
	/////////////////////////////////////////////////////////////
	if (tinyxml2::XML_SUCCESS != docUser.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("Setting.bak");
		if (tinyxml2::XML_SUCCESS != docUser.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	tinyxml2::XMLNode * pRoot = docUser.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->GetUserProfile()->Load(&docUser, pRoot);

	docUser.Clear();

	// Load System Profile
	strXMLPath = strCurrentPathW + _T("SystemProfile.xml");
	if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("SystemProfile.bak");
		if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	pRoot = docSystem.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->GetSystemProfile()->Load(&docSystem, pRoot);

	// Load Detector Profile
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("DetectorProfile.xml");
	if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("DetectorProfile.bak");
		if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	pRoot = docSystem.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->GetDetProfile()->Load(&docSystem, pRoot);

	docSystem.Clear();

	return TRUE;
}


BOOL CKerberosApp::LoadDetectorXML()
{
	tinyxml2::XMLDocument docUser, docSystem;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CRect rtScreen;
	CStringA strRight, strBottom, strScreenPosX, strScreenPosY, strXMLPath;
	CStringW strCurrentPathW, strXMLPathW;
	int iOutInt = 0;
	tinyxml2::XMLError eResult;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());

	// Load Detector Profile
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("DetectorProfile.xml");
	if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("DetectorProfile.bak");
		if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	tinyxml2::XMLNode * pRoot = NULL;
	pRoot = docSystem.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->GetDetProfile()->Load(&docSystem, pRoot);

	docSystem.Clear();

	return TRUE;
}
BOOL CKerberosApp::CheckRegularLicense()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	CString strValue, strLog;
	pFBM->GetSystemInfo(L"REGULAR_LICENSE", &strValue);
	strLog.Format(L"[LICENSE CHECK] Regular License : %s", strValue);
	UniTrace(strLog);

	if (strValue.GetLength() > 0)
	{
		if (pCipher->LicenseVerifyDetector(strValue) == TRUE)
		{
			pBox->SetLicenseType(L"REGULAR");
			//AfxMessageBox(L"Demo License is enabled");
			return TRUE;
		}
		else
			pBox->SetLicenseType(L"");
	}

	return FALSE;
}

BOOL CKerberosApp::CheckDemoLicense()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	CString strValue;
	pFBM->GetSystemInfo(L"DEMO_LICENSE", &strValue);
	if (strValue.GetLength() > 0)
	{
		if (pCipher->LicenseVerifyDetector(strValue) == TRUE)
		{
			int nExamNo = _tstoi(pCipher->m_strExamNum);
			if (nExamNo > 0)
			{
				pBox->SetLicenseType(L"DEMO");
				int nExamNo = _tstoi(pCipher->m_strExamNum);
				pBox->SetDemoSaveLimit(nExamNo);
				AfxMessageBox(L"Demo License is enabled");
				return TRUE;
			}
			else
			{
				pBox->SetLicenseType(L"");
				return FALSE;
			}
			// If license is verified.
		}
		else
			pBox->SetLicenseType(L"");
	}
	return FALSE;
}
// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()

// 대화 상자를 실행하기 위한 응용 프로그램 명령입니다.
void CKerberosApp::OnAppAbout()
{
	CAboutDlg aboutDlg;
	aboutDlg.DoModal();
}

// CKerberosApp 메시지 처리기

