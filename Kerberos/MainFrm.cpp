
// MainFrm.cpp : CMainFrame 클래스의 구현
//

#include "stdafx.h"
#include "Kerberos.h"
#include "resource.h"
#include "MainFrm.h"
#include "WorklistFrame.h"

#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include "UniDcmHeader.h"
#include "UniImage.h"
#include <TlHelp32.h>
#include "api.h"
#include "DLGDXD.h"

#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "UniImage.h"
#include "Patient.h"
#include "ExamBuilder.h"
#include "Detector.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "ProcessWnd.h"
#include "CaptureBaseWnd.h"
#include "StudyWnd.h"
#include "ImageObject.h"
#include "UniDcmHeader.h"
#include "IEnhanceFilter.h"
#include "UniCipherManager.h"
#include "UniDcmStorageSCU.h"
#include "libxl.h"
#include "Dlib_Intf.h"
#include "CaptureImageProcessView.h"
#include "CaptureStatusWnd.h"
#include "CaptureDetectorStatusWnd.h"
#include "CaptureWnd.h"
#include "DRYDXD.h"
using namespace libxl;

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

CString g_strPackageBuildDate = L"2112"; // yymm

DWORD  g_NowState;
BOOL     g_bStop = FALSE;

CString g_strSpoolDirectory;
CString g_strImageSpool;
CString g_strErrorDirectory;
CString g_strLogDirectory;
CString g_strTempDirectory;
CString g_strTempImage;
CString g_strCurDirectory;
CString g_strImage;
CString g_strMWLDirectory;
CString g_strLGDXDMapFile;
CString g_strRawFileLoc;
CString g_strIPMapFolder;
CString g_strHAD;
CString g_strRAY;
CString g_strDavinci;

int g_nScanInterval = 4;
int g_nCompressionType = 0; // 0 no comp, 1 lossless, 2 lossy ...
int g_nLogLevel = 0;
int g_nLossyCompRate = 90;
int g_nThumbLossyCompRate = 50;
int g_nStorageCheckDuration = 10;

BOOL g_bLicenseEnabled = FALSE;
BOOL g_bMakeThumbnail = TRUE;

int g_nDemoStudyNo = 1000;
int g_nDelayCheckStorageSizeDuration = 0;
int g_nBuildFilterRefCount = 0;
int g_nSendRefCount = 0;

BOOL g_bStopAcq = FALSE;
BOOL g_bEnterGetRawImage = FALSE;
// For Local Update
UINT WINAPI ProcessSpool(void* pArgument);
UINT WINAPI ProcessImageSpool(void* pArgument);
UINT WINAPI DetectorStatusChecker(void* pArgument);
UINT WINAPI SendObjectWatcher(void* pArgument);
UINT WINAPI DcmSendStudyQueue(void* pArgument);
UINT WINAPI CheckDetectorStatus(void* pArgument);
//UINT WINAPI CleanupFilter(void* pArgument);
void CreateThumbnail(CString strDest);
void MoveOriginal(CString strDest);
void ResizeImageByInterp(imgdes *image);
extern void ResizeImageByInterpToDest(imgdes *image, imgdes*timage);

extern CRITICAL_SECTION g_CritSend;
extern CRITICAL_SECTION g_CritMWL;
extern CRITICAL_SECTION g_CritSetFilter;

BOOL CALLBACK MonitorEnumProcMainFrame(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData);
int  CALLBACK BrowseCallbackProc(HWND hwnd, UINT uMsg, LPARAM lParam, LPARAM lpData)
{
	switch (uMsg) {
		// 폴더선택 다이얼로그의 초기화가 끝난 경우
	case BFFM_INITIALIZED:
		SendMessage(hwnd, BFFM_SETSELECTION, TRUE, lpData);
		break;
	}
	return 0;
}

void CheckSuccess(lgdxd_error_t error, int idx)
{
	//labelReturnValue[idx]->Text = "T";
	if (LGDXD_SUCCEEDED(error) || (idx == 12 && error != 0))
	{
		//WriteMessageOnConsole(labelAPIs[idx]->Text + " : Success");
		////labelTestPass[idx]->Text = "OK";
		//printResultsLog(idx, LDRET_SUCCESS, nullptr);
		//enableTestButton(idx);
	}
	else
	{
		//WriteMessageOnConsole(labelAPIs[idx]->Text + " : Fail" + "(" + error + ")");
		//printResultsLog(idx, LDRET_FAIL, nullptr);
		////labelTestPass[idx]->Text = "NG";
	}
}

LGDXD_PARAM imgAcqParam;
LGDXD_SYSTEM_INFO systemInfo;
LGDXD_CAL_MAP calMap;
LGDXD_IMAGE inputImage;
LGDXD_IMAGE frame;
LGDXD_IMAGE outputImage;


void Notify(int msg, void *data)
{
	switch (msg)
	{
	case NOTIFY_CHECK_TRIGGER:		// AED signal trigger in AED mode
									//			WriteMessageOnConsole("Check trigger");
		//printf("Notify, NOTIFY_CHECK_TRIGGER \n");
		break;
	case NOTIFY_PREPARE_SIGNAL:		// prepare signal detect in Manual mode
									//			WriteMessageOnConsole("Prepare signal");
		//printf("Notify, NOTIFY_PREPARE_SIGNAL \n");
		break;
	case NOTIFY_EXPOSURE_SIGNAL:	// exposure signal detect in Manual mode
									//			WriteMessageOnConsole("Exposure signal");
		//printf("Notify, NOTIFY_EXPOSURE_SIGNAL \n");
		break;
	case NOTIFY_IMAGE_ACQUIRED:		// image acquired from DXD
									//			WriteMessageOnConsole("image acquired signal");
		//printf("Notify, NOTIFY_IMAGE_ACQUIRED \n");
		break;
	default:
		break;
	}
}
void SaveToFile(CString str, void* data, int byteSize)
{

	FILE *fp = nullptr;
	CStringA strPath;
	strPath = str;
	//fopen_s(&fp, strPath, "wb");
	const char* path = "D:\\LGEDXD_TEST.raw";
	fopen_s(&fp, path, "w+b");
	if (fp == nullptr)
		return;

	fwrite(data, 1, byteSize, fp);
	fclose(fp);
}

BOOL MakeAllDirectory(CString strFullPath, BOOL bNetwork);
BOOL RemoveAllDirectoryWrap(CString strPath);
BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
BOOL ScanDirectoryN(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
BOOL ScanDirectoryToDelete(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
BOOL AccessFile(CString strPath);

int GetDirSizeMB(CString strPath); // this func use below GetDirectorySize and get result.
__int64 GetDirectorySize(CString strPath, CString strOriginPath, __int64* nSize);

CString MakeThumbnail(CString strOriginal);

CString CheckLastDoubleBackSlash(CString strPath, BOOL bExist = TRUE);
BOOL CheckStorageAvailable();

BOOL RemoveEmptyDirectory(CString strPath, CString strOriginPath);
BOOL CleanMemoryFilter(int nDiff = 10);
//void Clean();

// CMainFrame

IMPLEMENT_DYNAMIC(CMainFrame, CFrameWnd)

BEGIN_MESSAGE_MAP(CMainFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_SETFOCUS()
	ON_COMMAND_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnApplicationLook)
	ON_UPDATE_COMMAND_UI_RANGE(ID_VIEW_APPLOOK_WIN_2000, ID_VIEW_APPLOOK_WINDOWS_7, &CMainFrame::OnUpdateApplicationLook)

	ON_WM_CLOSE()
	ON_WM_NCPAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_SYSCOMMAND()
END_MESSAGE_MAP()

static UINT indicators[] =
{
	ID_SEPARATOR,           // 상태 줄 표시기
	ID_INDICATOR_CAPS,
	ID_INDICATOR_NUM,
	ID_INDICATOR_SCRL,
};

// CMainFrame 생성/소멸

CMainFrame::CMainFrame()
{
	// TODO: 여기에 멤버 초기화 코드를 추가합니다.
	m_pWorklistFrame = NULL;
	m_bInitialized = FALSE;
	// Hide Taskbar ////////////////////////////////////////////////////////
	APPBARDATA stAppBarData;
	ZeroMemory(&stAppBarData, sizeof(stAppBarData));
	stAppBarData.cbSize = sizeof(stAppBarData);
	stAppBarData.hWnd = (HWND)FindWindow(_T("Shell_TrayWnd"), NULL);
	stAppBarData.lParam |= ABS_AUTOHIDE;
	SHAppBarMessage(ABM_SETSTATE, &stAppBarData);
	////////////////////////////////////////////////////////////////////////
	//LoadSettingXML();  // Called on InitInstance()
	/////////////////////////////////////////////////
	
	// Decompression codes registration
	E_DecompressionColorSpaceConversion opt_decompCSconversion = EDC_photometricInterpretation;
	E_UIDCreation opt_uidcreation = EUC_default;
	E_PlanarConfiguration opt_planarconfig = EPC_default;
	OFBool opt_predictor6WorkaroundEnable = OFFalse;

	// register global decompression codecs
	///*
	DJDecoderRegistration::registerCodecs(
		opt_decompCSconversion,
		opt_uidcreation,
		opt_planarconfig,
		opt_predictor6WorkaroundEnable);

	DcmRLEDecoderRegistration::registerCodecs();
	DJLSDecoderRegistration::registerCodecs();
	m_bForceDelete = FALSE;
	m_bLoadDAV = FALSE;
	m_nDetType = LGDXD;
}

CMainFrame::~CMainFrame()
{
	//WriteSettingXML();

	// Show Toolbar
	APPBARDATA stAppBarData;
	ZeroMemory(&stAppBarData, sizeof(stAppBarData));
	stAppBarData.cbSize = sizeof(stAppBarData);
	stAppBarData.hWnd = (HWND)FindWindow(_T("Shell_TrayWnd"), NULL);
	stAppBarData.lParam |= ABS_ALWAYSONTOP;

	SHAppBarMessage(ABM_SETSTATE, &stAppBarData);
	if (m_pWorklistFrame != NULL)
	{
		//m_pWorklistFrame->DestroyWindow();
		//delete m_pWorklistFrame;
	}
	m_vMD.clear();
	m_wndView.ClearTabWnd();
	m_wndView.DestroyWindow();
	DJDecoderRegistration::cleanup();
	DcmRLEDecoderRegistration::cleanup();
	DJLSDecoderRegistration::cleanup();
}

int CMainFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CString strLog;
	strLog.Format(L">>>>> Kerberos Start <<<<<\n");
	UniTrace(strLog);


	// 프레임의 클라이언트 영역을 차지하는 뷰를 만듭니다.
	if (!m_wndView.Create(NULL, NULL, AFX_WS_DEFAULT_VIEW, CRect(0, 0, 0, 0), this, AFX_IDW_PANE_FIRST, NULL))
	{
		TRACE0("뷰 창을 만들지 못했습니다.\n");
		return -1;
	}
	/*
	if (!m_wndStatusBar.Create(this))
	{
		TRACE0("상태 표시줄을 만들지 못했습니다.\n");
		return -1;      // 만들지 못했습니다.
	}
	m_wndStatusBar.SetIndicators(indicators, sizeof(indicators)/sizeof(UINT));
	*/
	//UniTrace(L"2");
	CRect rtWorklist;
	GetClientRect(&rtWorklist);
	m_pWorklistFrame = new CWorklistFrame(this, CRect(0,0,0,0), 1);
	//UniTrace(L"3");
	InitializeMonitor();

	
	///////////////////////////////////////////////////////
	// Run Local Update
	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());

	g_strCurDirectory		= pApp->GetCurrentDirectory();
	g_strSpoolDirectory	= g_strCurDirectory + L"Spool";
	g_strErrorDirectory	= g_strCurDirectory + L"ERROR\\";
	g_strLogDirectory		= g_strCurDirectory + L"LOG\\";
	g_strTempDirectory	= g_strCurDirectory + L"TEMP\\";
	g_strTempImage		= g_strCurDirectory + L"TEMP\\TempImage";
	g_strImage				= g_strCurDirectory + L"Image\\";
	g_strMWLDirectory		= g_strCurDirectory + L"MWL\\";
	g_strLGDXDMapFile	= g_strCurDirectory + L"LGDXD_MAP\\";
	g_strRawFileLoc			= g_strCurDirectory + L"RawFile\\";
	g_strIPMapFolder		= g_strCurDirectory + L"IPMap\\";
	g_strImageSpool = g_strCurDirectory + L"TEMP\\ImageSpool\\";
	g_strHAD = g_strCurDirectory + L"HAD\\";
	g_strRAY = g_strCurDirectory + L"RAY\\";
	if (pBox->m_pUserProfile->m_BD.m_strImageFolder.GetLength() > 0)
		g_strImage = (pBox->m_pUserProfile->m_BD.m_strImageFolder + L"\\");

	if (pBox->m_pUserProfile->m_BD.m_strRawFolder.GetLength() > 0)
		g_strRawFileLoc = (pBox->m_pUserProfile->m_BD.m_strRawFolder + L"\\");

	CString strTemp;
	strTemp = pFBM->SetStoragePath(L"01", g_strImage);
	g_strImage = strTemp;

	CreateDirectory(g_strLogDirectory.GetBuffer(0), NULL);
	CreateDirectory(g_strSpoolDirectory.GetBuffer(0), NULL);
	CreateDirectory(g_strErrorDirectory.GetBuffer(0), NULL);
	CreateDirectory(g_strTempDirectory.GetBuffer(0), NULL);
	CreateDirectory(g_strTempImage.GetBuffer(0), NULL);
	CreateDirectory(g_strImage.GetBuffer(0), NULL);
	CreateDirectory(g_strMWLDirectory.GetBuffer(0), NULL);
	CreateDirectory(g_strMWLDirectory + L"Query\\", NULL);
	CreateDirectory(g_strMWLDirectory + L"Result\\", NULL);
	CreateDirectory(g_strLGDXDMapFile.GetBuffer(0), NULL);
	CreateDirectory(g_strRawFileLoc.GetBuffer(0), NULL);
	CreateDirectory(g_strIPMapFolder.GetBuffer(0), NULL);
	CreateDirectory(g_strImageSpool.GetBuffer(0), NULL);
	CreateDirectory(g_strRAY.GetBuffer(0), NULL);
	CreateDirectory(g_strHAD.GetBuffer(0), NULL);

	//UniTrace(L"4");
	LoadDemographicXML();
	//UniTrace(L"5");
	UINT dwThreadID = 0;
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, ProcessSpool, (void*)this, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}

	// 타이틀바 제거 - 버튼 생성후 사용
	ModifyStyle(WS_CAPTION, 0);
	ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);

	SetTimer(1000, 1000, NULL);
	m_bInitialized = TRUE;
#ifdef VISION_MAKER
	this->SetWindowTextW(L"VisionMaker");
#else
	this->SetWindowTextW(L"UniWorks");
#endif

	BOOL bDLL = DlibDllLoad(g_strCurDirectory);

	int nDet = pBox->GetDetectorNum();
	for (int i = 0; i < nDet; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);
		if (pDet->m_strDetectorManufacturerName == L"RAYENCE" && pDet->m_strSDKLoc.GetLength() > 0)
		{
			CString strVADAV;
			strVADAV = pDet->m_strSDKLoc + L"\\";
			m_bLoadDAV = VADAVDllLoad(strVADAV);
			break;
		}
	}

	OnApplicationLook(ID_VIEW_APPLOOK_WIN_2000);

	SetWindowTheme(this->GetSafeHwnd(),NULL, NULL);

	ChangeTheme();

	if (pBox->GetLicenseType() == L"DEMO")
	{
		SetTimer(10000, 900000, NULL); // License Keep, check per 15min
		//SetTimer(10000, 6000, NULL); // License Keep
	}
	else
	{
		SetTimer(10001, 900000, NULL); // License Keep, check per 30min
		//SetTimer(10001, 15000, NULL); // License Keep
	}

	dwThreadID = 0;
	hThread = NULL;
	hThread = (HANDLE)_beginthreadex(NULL, 0, CheckDetectorStatus, (void*)this, 0, &dwThreadID);
	CloseHandle(hThread);

	//SetTimer(20000, 15000, NULL); // Check Detector Status

	CreateSendObjectWatcherThread();
}

int CMainFrame::DlibDllLoad(CString pBasePath)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString m_DllPath;
	BOOL res = FALSE;
	m_DllPath.Format(_T("%sDlib.dll"), pBasePath);
	res = DLib_MapDLL(m_DllPath, &pBox->Dlib_InterfaceRec);	//DLL Load
	return res;
}

int CMainFrame::VADAVDllLoad(CString pBasePath)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString m_DllPath;
	BOOL res = FALSE;
	m_DllPath.Format(_T("%sVADAV.dll"), pBasePath);
	res = pBox->GetRyMan()->VADAV_MapDLL(m_DllPath, pBox->GetDavInterface());
	return res;
}

BOOL CMainFrame::PreCreateWindow(CREATESTRUCT& cs)
{
	cs.hMenu = NULL; // Take menu out.
	WNDCLASS wndcls;     ::ZeroMemory(&wndcls, sizeof(WNDCLASS));
	wndcls.style = CS_DBLCLKS | CS_HREDRAW | CS_VREDRAW;
	wndcls.lpfnWndProc = ::DefWindowProc;
	wndcls.hInstance = ::AfxGetInstanceHandle();
	//wndcls.hIcon = ::AfxGetApp()->LoadIcon(IDI_WINEL);
	wndcls.hIcon = LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDR_MAINFRAME));

	wndcls.hCursor = ::AfxGetApp()->LoadCursor(IDC_ARROW); // icon     
	wndcls.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
	wndcls.lpszMenuName = _T("VisionMaker");
	wndcls.lpszClassName = _T("CUniworks");

	::AfxRegisterClass(&wndcls);

	// Prevent changing the size of mainframe by mouse

	cs.style &= ~WS_THICKFRAME | WS_EX_LEFT;
	if( !CFrameWnd::PreCreateWindow(cs) )
		return FALSE;
	// TODO: CREATESTRUCT cs를 수정하여 여기에서
	//  Window 클래스 또는 스타일을 수정합니다.

	//cs.dwExStyle &= ~WS_EX_CLIENTEDGE;
	//cs.lpszClass = AfxRegisterWndClass(0);
	return TRUE;
}

BOOL CMainFrame::WriteSettingXML()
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

BOOL CMainFrame::LoadSettingXML()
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
		strXMLPath = strCurrentPathW + _T("Setting.bak");
		if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	pRoot = docSystem.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->GetSystemProfile()->Load(&docSystem, pRoot);

	docSystem.Clear();

	return TRUE;
}
// CMainFrame 진단

#ifdef _DEBUG
void CMainFrame::AssertValid() const
{
	CFrameWnd::AssertValid();
}

void CMainFrame::Dump(CDumpContext& dc) const
{
	CFrameWnd::Dump(dc);
}
#endif //_DEBUG


// CMainFrame 메시지 처리기

void CMainFrame::OnSetFocus(CWnd* /*pOldWnd*/)
{
	// 뷰 창으로 포커스를 이동합니다.
	m_wndView.SetFocus();
}

BOOL CMainFrame::OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo)
{
	// 뷰에서 첫째 크랙이 해당 명령에 나타나도록 합니다.
	if (m_wndView.OnCmdMsg(nID, nCode, pExtra, pHandlerInfo))
		return TRUE;

	// 그렇지 않으면 기본 처리합니다.
	return CFrameWnd::OnCmdMsg(nID, nCode, pExtra, pHandlerInfo);
}


void CMainFrame::OnApplicationLook(UINT id)
{
	CWaitCursor wait;

	theApp.m_nAppLook = id;

	switch (theApp.m_nAppLook)
	{
	case ID_VIEW_APPLOOK_WIN_2000:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManager));
		break;

	case ID_VIEW_APPLOOK_OFF_XP:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOfficeXP));
		break;

	case ID_VIEW_APPLOOK_WIN_XP:
		CMFCVisualManagerWindows::m_b3DTabsXPTheme = TRUE;
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows));
		break;

	case ID_VIEW_APPLOOK_OFF_2003:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2003));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2005:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2005));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_VS_2008:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerVS2008));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	case ID_VIEW_APPLOOK_WINDOWS_7:
		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerWindows7));
		CDockingManager::SetDockingMode(DT_SMART);
		break;

	default:
		switch (theApp.m_nAppLook)
		{
		case ID_VIEW_APPLOOK_OFF_2007_BLUE:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_LunaBlue);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_BLACK:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_ObsidianBlack);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_SILVER:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Silver);
			break;

		case ID_VIEW_APPLOOK_OFF_2007_AQUA:
			CMFCVisualManagerOffice2007::SetStyle(CMFCVisualManagerOffice2007::Office2007_Aqua);
			break;
		}

		CMFCVisualManager::SetDefaultManager(RUNTIME_CLASS(CMFCVisualManagerOffice2007));
		CDockingManager::SetDockingMode(DT_SMART);
	}

	RedrawWindow(NULL, NULL, RDW_ALLCHILDREN | RDW_INVALIDATE | RDW_UPDATENOW | RDW_FRAME | RDW_ERASE);

}

void CMainFrame::OnUpdateApplicationLook(CCmdUI* pCmdUI)
{
	pCmdUI->SetRadio(theApp.m_nAppLook == pCmdUI->m_nID);
}

BOOL CMainFrame::InitializeMonitor()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	APPBARDATA abd;
	abd.cbSize = sizeof(APPBARDATA);
	abd.hWnd = GetSafeHwnd();
	SHAppBarMessage(ABM_GETTASKBARPOS, &abd);

	// taskbar 위치
	UINT nTaskBarPos = abd.uEdge;
	
	// taskbar 가 위치한 모니터의 핸들 얻어옴
	HMONITOR hMonitor = MonitorFromRect(&(abd.rc), MONITOR_DEFAULTTOPRIMARY);
	
	// 모니터의 정보 (Working area)
	MONITORINFO monitorinfo;
	monitorinfo.cbSize = sizeof(MONITORINFO);
	GetMonitorInfo(hMonitor, &monitorinfo);
	
	// desktop working area
	CRect rtDesktop = monitorinfo.rcWork;
	//rtDesktop.bottom += 10;
	
	CRect rtViewer, rtWorklist, rtPrimary, rtOther;

	if (GetMonitorNum() == 1)
	{
		rtWorklist = rtDesktop;
		rtViewer = rtDesktop;
	}
	else // only 2 monitor will be supported.
	{
		EnumDisplayMonitors(NULL, NULL, MonitorEnumProcMainFrame, (LPARAM)&m_vMD);
		// Get the setting of position
		int nSize = m_vMD.size();
		for (int i = 0; i < nSize; i++)
		{
			if (m_vMD[i].m_bPrimary == TRUE)
			{
				rtPrimary = m_vMD[i].m_rtMonitorPosition;
			}
		}		
		for (int i = 0; i < nSize; i++)
		{
			if (m_vMD[i].m_bPrimary == FALSE)
			{
				rtOther = m_vMD[i].m_rtMonitorPosition;
				break;
			}
		}
		int nPos = pBox->GetUserProfile()->m_BD.m_n2MonWls;
		if (nPos == 0) // Primary
		{
			rtWorklist = rtPrimary;
		}
		else if (nPos == 1) // Other
		{
			rtWorklist = rtOther;
		}
		nPos = pBox->GetUserProfile()->m_BD.m_n2MonView;
		if (nPos == 0) // Primary
		{
			rtViewer = rtPrimary;
		}
		else if (nPos == 1) // Other
		{
			rtViewer = rtOther;
		}
	}

	MoveWindow(rtViewer);
	ShowWindow(SW_SHOWMAXIMIZED);
	if (m_pWorklistFrame)
	{
		m_pWorklistFrame->MoveWindow(rtWorklist);
		m_pWorklistFrame->ShowWindow(SW_SHOWMAXIMIZED);
	}
	pBox->GetUserProfile()->m_rtWorklist = rtWorklist;
	pBox->GetUserProfile()->m_rtViewer = rtViewer;

	return TRUE;
}

int  CMainFrame::GetMonitorNum()
{
	int nMonitorCount = GetSystemMetrics(SM_CMONITORS);
	return nMonitorCount;
}


BOOL CALLBACK MonitorEnumProcMainFrame(HMONITOR hMonitor, HDC hdcMonitor, LPRECT lprcMonitor, LPARAM dwData)
{
	MONITORINFOEX mi;
	mi.cbSize = sizeof(MONITORINFOEX);

	GetMonitorInfo(hMonitor, &mi);
	vector<CMonitorData>* pVec = (vector<CMonitorData>*)dwData;

	CMonitorData MD;
	if (mi.dwFlags & MONITORINFOF_PRIMARY) // TRUE means primary monitor
		MD.m_bPrimary = TRUE;

	MD.m_rtMonitorPosition.left = lprcMonitor->left;
	MD.m_rtMonitorPosition.top = lprcMonitor->top;
	MD.m_rtMonitorPosition.right = lprcMonitor->right;
	MD.m_rtMonitorPosition.bottom = lprcMonitor->bottom;

	MD.m_strDevice = mi.szDevice; // DISPLAY1, 2..
	//MD.m_bUse = TRUE;
	// 구성된 모니터 정보를 리스트박스에 추가한다.
	pVec->push_back(MD);

	return TRUE;
}

void CMainFrame::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	g_bStop = TRUE;

	CString strLog;
	strLog.Format(L"CMainFrame::Program normally closed\n");
	UniTrace(strLog);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nDetNum = pBox->GetUseDetectorNum();
	for (int i = 0; i < nDetNum; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);
		//if (pDet->Initialize() == TRUE)
		{
			pDet->Finalize();;
		}
	}

	if (m_bLoadDAV == true)
	{
		pBox->GetRyMan()->VADAV_ReleaseDLL(pBox->GetDavInterface());
	}

	RemoveAllDirectoryWrap(g_strTempImage);

	if (pBox->m_pUserProfile->m_VD.m_bDelRawWhenProClose == TRUE)
	{
		DeleteRawFile();
	}
	

	WriteDemographicXML();

	for (int i = 0; i < 6; i++)
	{
		if (g_bStop == FALSE)
			break;
		else
			Sleep(500);
	}

	CFrameWnd::OnClose();
}


void CMainFrame::OnNcPaint()
{
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	// 그리기 메시지에 대해서는 CFrameWnd::OnNcPaint()을(를) 호출하지 마십시오.
	/*
	Default();

	// To accesses the entire screen area of a CWnd 
	// (both client and nonclient areas).
	CWindowDC dc(this);

	CRect rc;
	GetWindowRect(rc);

	// Size of menu bar (non-client area) is smaller
	rc.bottom = GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYFRAME);

	// Compute color increment
	double decrement = (double)(255 - 100) / rc.Width();

	// Draw menu bar
	for (int i = 2; i < rc.Width() - 2; i++)
	{
		double color;
		CPen* oldPen;
		color = 255 - decrement * (double)i;
		CPen pen(PS_SOLID, 1, RGB(0, 0, (int)color));
		dc.MoveTo(i, 1);
		oldPen = dc.SelectObject(&pen);
		dc.LineTo(i, rc.bottom - 1);
		dc.SelectObject(oldPen);
	}

	// Area for buttons
	CRect closeRect;
	closeRect.left = rc.right - rc.left - 20;
	closeRect.top = GetSystemMetrics(SM_CYFRAME);
	closeRect.right = rc.right - rc.left - 5;
	closeRect.bottom = GetSystemMetrics(SM_CYSIZE);

	// Put the close button on the caption
	dc.DrawFrameControl(closeRect,
		DFC_CAPTION,
		DFCS_CAPTIONCLOSE);

	// Save button position
	m_rcClose = closeRect;
	*/
}



UINT WINAPI ProcessSpool(void* pArgument)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = NULL;
	BOOL bNetwork = FALSE;
	pFBM = CUniFBManager::GetInstance();

	int nDelayNo = 0, nDelayIndex = 0, nDelayCheckStorageSizeDuration = 0;

	strLog = L"Starting of Process Spool";


	CMainFrame* pMainFrm = (CMainFrame*)pArgument;

	CString strBackupHost, strWebHost;

	Sleep(5000);

	while (1)
	{
		CGeneralDcmInfo* pGeneralDcmInfo = NULL;
		CStringArray csaList, csaListDestToMove, csaListDestDirectory;
		CString strDest, strDirectory;

		int nCount = 0;
		BOOL bCheck = TRUE;
		if (pBox->GetLicenseType() == L"DEMO")
		{
			int nStudyCount = pFBM->CheckStudyCount();
			if (nStudyCount > pBox->GetDemoSaveLimit())
			{
				UniTrace(L"Demo License only save until 100 exams");
				break;
			}
		}

		// 1. scan directory & listing
		RemoveEmptyDirectory(g_strSpoolDirectory, g_strSpoolDirectory);
		ScanDirectory(g_strSpoolDirectory, &csaList, _T("dcm"), TRUE);

		nCount = csaList.GetCount();
		if (nCount > 0)
		{
			strLog.Format(L"ScanDirectory scanned %d exams", nCount);
			UniTrace(strLog);
		}

		// 2. read & update
		for (int i = 0; i < nCount; i++)
		{
			CUniDcmHeader DcmHeader;
			pGeneralDcmInfo = new CGeneralDcmInfo;
			CString strSpoolFile = csaList.GetAt(i);
			DcmHeader.GetGeneralHeaderInfo(strSpoolFile, pGeneralDcmInfo);
			if (pGeneralDcmInfo->m_strStudyInstanceUID.GetLength() > 0 &&
				pGeneralDcmInfo->m_strSeriesInstanceUID.GetLength() > 0 &&
				pGeneralDcmInfo->m_strSOPInstanceUID.GetLength() > 0
				)
			{
				if (pFBM->RegisterImage(pGeneralDcmInfo) == TRUE)
				{
					strDest = pFBM->GetMoveDestination(pGeneralDcmInfo->m_strSOPInstanceUID);
					csaListDestToMove.Add(strDest);
					csaListDestDirectory.Add(strDest.Left(strDest.ReverseFind('\\')));
					// strDest = object full path : 127.0.0.1\Image01\2018-08-09\10139\  + Filename

					strLog.Format(L"Register image is successful, SOP Instance UID is '%s' and Destination : %s", pGeneralDcmInfo->m_strSOPInstanceUID, strDest);
					delete pGeneralDcmInfo;
					strDest.Empty();
				}
				else
				{
					strLog.Format(L"Register image is fail, SOP Instance UID is '%s'", pGeneralDcmInfo->m_strSOPInstanceUID);
					UniTrace(strLog);
					if (!g_strErrorDirectory.IsEmpty())
					{
						CString strFilename = strSpoolFile.Right(strSpoolFile.GetLength() - (strSpoolFile.ReverseFind('\\') + 1));
						if (MoveFileEx(strSpoolFile, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
						{
							DWORD dwError = GetLastError();
							strLog.Format(L"Original image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strSpoolFile, g_strErrorDirectory);
							UniTrace(strLog);
						}
						else
						{
							strLog.Format(L"Original image moved to Error Folder: src-'%s' dest-'%s'", strSpoolFile, g_strErrorDirectory);
							UniTrace(strLog);
						}
					}
					// because of fail
					strDest.Empty();
					csaListDestToMove.Add(strDest);
					csaListDestDirectory.Add(strDest);
					delete pGeneralDcmInfo;
				}
			}
			else
			{
				strLog.Format(L"Please check one of UID (study/series/sop) missing");
				UniTrace(strLog);
				if (!g_strErrorDirectory.IsEmpty())
				{
					CString strFilename = strSpoolFile.Right(strSpoolFile.GetLength() - (strSpoolFile.ReverseFind('\\') + 1));
					if (MoveFileEx(strSpoolFile, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					{
						DWORD dwError = GetLastError();
						strLog.Format(L"Original image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strSpoolFile, g_strErrorDirectory);
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"Original image moved to Error Folder: src-'%s' dest-'%s'", strSpoolFile, g_strErrorDirectory);
						UniTrace(strLog);
					}
				}
				strDest.Empty();
				csaListDestToMove.Add(strDest);
				csaListDestDirectory.Add(strDest);
				delete pGeneralDcmInfo;
			}
		}
		// 3. move file
		for (int i = 0; i < nCount; i++)
		{
			CString strComp, strBackup, strThumb, strPre, strThumbDest, strWeb, strWebDest; strPre = L"\\\\";
			strDirectory = csaListDestDirectory.GetAt(i);
			if (!strDirectory.IsEmpty())
			{
				MakeAllDirectory(strDirectory, bNetwork); // need to consider network drive connection later.
				strDest = strBackup = csaListDestToMove.GetAt(i);
				if (bNetwork == TRUE)
					strDest = strPre + strDest;
				strThumbDest = strDest;
				strWebDest = strBackup;
				strDirectory = csaList.GetAt(i);

				if (MoveFileEx(strDirectory, strDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
				{
					DWORD dwError = GetLastError();
					strLog.Format(L"Uncompressed image moving fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDirectory, strDest);
					UniTrace(strLog);
					if (!g_strErrorDirectory.IsEmpty())
					{
						CString strFilename = strDirectory.Right(strDirectory.GetLength() - (strDirectory.ReverseFind('\\') + 1));
						if (MoveFileEx(strDirectory, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
						{
							DWORD dwError = GetLastError();
							strLog.Format(L"Uncompressed image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDirectory, g_strErrorDirectory);
							UniTrace(strLog);
						}
						else
						{
							strLog.Format(L"Uncompressed image moved to Error Folder: src-'%s' dest-'%s'", strDirectory, g_strErrorDirectory);
							UniTrace(strLog);
						}
					}
				}
				else
				{
					strLog.Format(L"Moving Uncompressed image is successful from %s to %s", strDirectory, strDest);
					UniTrace(strLog);
					// Create Thumbnail Image.
					CreateThumbnail(strDest);

					// Move Original Image from Temp to Destination
					MoveOriginal(strDest);
				}

			}
		}
		csaList.RemoveAll();
		csaListDestToMove.RemoveAll();
		csaListDestDirectory.RemoveAll();

		if (g_nScanInterval < 1) g_nScanInterval = 1;

		Sleep(g_nScanInterval * 500);

		if (g_bStop == TRUE)
		{
			g_bStop = FALSE;
			break;
		}
	}

	return 0;
}

UINT WINAPI ProcessImageSpool(void* pArgument)
{
	CString strLog;
	CUniFBManager* pFBM = NULL;
	BOOL bNetwork = FALSE;
	pFBM = CUniFBManager::GetInstance();

	int nDelayNo = 0, nDelayIndex = 0, nDelayCheckStorageSizeDuration = 0;

	strLog = L"Starting of Process Spool";

		CString strBackupHost, strWebHost;


		CGeneralDcmInfo* pGeneralDcmInfo = NULL;
		CStringArray csaList, csaListDestToMove, csaListDestDirectory;
		CString strDest, strDirectory;

		int nCount = 0;
		BOOL bCheck = TRUE;

		CUniDataBox* pBox = CUniDataBox::GetInstance();
		if (pBox->GetLicenseType() == L"DEMO")
		{
			int nStudyCount = pFBM->CheckStudyCount();
			if (nStudyCount > pBox->GetDemoSaveLimit())
			{
				UniTrace(L"Demo License only save until 100 exams");
				return 0;
			}
		}

		// 1. scan directory & listing
		RemoveEmptyDirectory(g_strImageSpool, g_strImageSpool);
		ScanDirectory(g_strImageSpool, &csaList, _T("dcm"), TRUE);

		nCount = csaList.GetCount();
		if (nCount > 0)
		{
			strLog.Format(L"Scan Image Spool Directory scanned %d exams", nCount);
			UniTrace(strLog);
		}

		// 2. read & update
		for (int i = 0; i < nCount; i++)
		{
			CUniDcmHeader DcmHeader;
			pGeneralDcmInfo = new CGeneralDcmInfo;
			CString strSpoolFile = csaList.GetAt(i);
			DcmHeader.GetGeneralHeaderInfo(strSpoolFile, pGeneralDcmInfo);
			if (pGeneralDcmInfo->m_strStudyInstanceUID.GetLength() > 0 &&
				pGeneralDcmInfo->m_strSeriesInstanceUID.GetLength() > 0 &&
				pGeneralDcmInfo->m_strSOPInstanceUID.GetLength() > 0
				)
			{
				if (pFBM->RegisterImage(pGeneralDcmInfo) == TRUE)
				{
					strDest = pFBM->GetMoveDestination(pGeneralDcmInfo->m_strSOPInstanceUID);
					csaListDestToMove.Add(strDest);
					csaListDestDirectory.Add(strDest.Left(strDest.ReverseFind('\\')));
					// strDest = object full path : 127.0.0.1\Image01\2018-08-09\10139\  + Filename

					strLog.Format(L"Register image is successful, SOP Instance UID is '%s' and Destination : %s", pGeneralDcmInfo->m_strSOPInstanceUID, strDest);
					delete pGeneralDcmInfo;
					strDest.Empty();
				}
				else
				{
					strLog.Format(L"Register image is fail, SOP Instance UID is '%s'", pGeneralDcmInfo->m_strSOPInstanceUID);
					UniTrace(strLog);
					if (!g_strErrorDirectory.IsEmpty())
					{
						CString strFilename = strSpoolFile.Right(strSpoolFile.GetLength() - (strSpoolFile.ReverseFind('\\') + 1));
						if (MoveFileEx(strSpoolFile, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
						{
							DWORD dwError = GetLastError();
							strLog.Format(L"Original image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strSpoolFile, g_strErrorDirectory);
							UniTrace(strLog);
						}
						else
						{
							strLog.Format(L"Original image moved to Error Folder: src-'%s' dest-'%s'", strSpoolFile, g_strErrorDirectory);
							UniTrace(strLog);
						}
					}
					// because of fail
					strDest.Empty();
					csaListDestToMove.Add(strDest);
					csaListDestDirectory.Add(strDest);
					delete pGeneralDcmInfo;
				}
			}
			else
			{
				strLog.Format(L"Please check one of UID (study/series/sop) missing");
				UniTrace(strLog);
				if (!g_strErrorDirectory.IsEmpty())
				{
					CString strFilename = strSpoolFile.Right(strSpoolFile.GetLength() - (strSpoolFile.ReverseFind('\\') + 1));
					if (MoveFileEx(strSpoolFile, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					{
						DWORD dwError = GetLastError();
						strLog.Format(L"Original image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strSpoolFile, g_strErrorDirectory);
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"Original image moved to Error Folder: src-'%s' dest-'%s'", strSpoolFile, g_strErrorDirectory);
						UniTrace(strLog);
					}
				}
				strDest.Empty();
				csaListDestToMove.Add(strDest);
				csaListDestDirectory.Add(strDest);
				delete pGeneralDcmInfo;
			}
		}
		// 3. move file
		for (int i = 0; i < nCount; i++)
		{
			CString strComp, strBackup, strThumb, strPre, strThumbDest, strWeb, strWebDest; strPre = L"\\\\";
			strDirectory = csaListDestDirectory.GetAt(i);
			if (!strDirectory.IsEmpty())
			{
				MakeAllDirectory(strDirectory, bNetwork); // need to consider network drive connection later.
				strDest = strBackup = csaListDestToMove.GetAt(i);
				if (bNetwork == TRUE)
					strDest = strPre + strDest;
				strThumbDest = strDest;
				strWebDest = strBackup;
				strDirectory = csaList.GetAt(i);

				if (MoveFileEx(strDirectory, strDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
				{
					DWORD dwError = GetLastError();
					strLog.Format(L"Uncompressed image moving fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDirectory, strDest);
					UniTrace(strLog);
					if (!g_strErrorDirectory.IsEmpty())
					{
						CString strFilename = strDirectory.Right(strDirectory.GetLength() - (strDirectory.ReverseFind('\\') + 1));
						if (MoveFileEx(strDirectory, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
						{
							DWORD dwError = GetLastError();
							strLog.Format(L"Uncompressed image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDirectory, g_strErrorDirectory);
							UniTrace(strLog);
						}
						else
						{
							strLog.Format(L"Uncompressed image moved to Error Folder: src-'%s' dest-'%s'", strDirectory, g_strErrorDirectory);
							UniTrace(strLog);
						}
					}
				}
				else
				{
					//CString strDirectory2, strDest2;

					//strDirectory2 = strDirectory.Left(strDirectory.GetLength() - 3) + L"raw";
					//strDest2 = strDest.Left(strDest.GetLength() - 3) + L"raw";
					//if (MoveFileEx(strDirectory2, strDest2, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					//{
					//	strLog.Format(L"Moving raw image is fail from %s to %s", strDirectory2, strDest2);
					//	UniTrace(strLog);
					//}

					strLog.Format(L"Moving Uncompressed image is successful from %s to %s", strDirectory, strDest);
					UniTrace(strLog);
					// Create Thumbnail Image.
					CreateThumbnail(strDest);

					// Move Original Image from Temp to Destination
					MoveOriginal(strDest);
				}

			}
		}
		csaList.RemoveAll();
		csaListDestToMove.RemoveAll();
		csaListDestDirectory.RemoveAll();

	return 0;
}


CString MakeThumbnail(CString strOriginal)
{
	DcmFileFormat fileformat;
	CString strReturn, strLog;
	CStringA strFile, strThumb, strDecomp;

	strFile = strOriginal;
	strThumb = strOriginal + L".thumb";
	strDecomp = strOriginal + L".decomp";

	const char* file = strFile;
	const char* thumb = strThumb;
	const char* decomp = strDecomp;

	double scaleX = 0.5;

	if (fileformat.loadFile(file).good())
	{
		DcmDataset *dataset = fileformat.getDataset();
		DcmItem *metaInfo = fileformat.getMetaInfo();

		CUniDcmHeader dcmHeader;
		CDcmElement dcmElement;
		BOOL bCanCompress = FALSE;

		// meta elements
		//dcmHeader.GetHeaderInfo(&fileformat, UNI_DCM_PHOTOMETRIC_INTERPRETATION, &dcmElement);
		//CString strMonochrome = dcmElement.strValue;

		dcmHeader.GetHeaderInfo(&fileformat, DCM_TransferSyntaxUID, &dcmElement);

		strLog.Format(L"Trnasfer Syntax of %s : %s", strOriginal, dcmElement.strValue);
		UniTrace(strLog);

		if (dcmElement.strValue == L"1.2.840.10008.1.2.5")
		{
			//DcmRLEDecoderRegistration::registerCodecs();
			// decompress data set if compressed
			OFCondition ofCond = dataset->chooseRepresentation(EXS_LittleEndianExplicit, NULL);

			//DcmRLEDecoderRegistration::cleanup();

			if (ofCond.bad())
			{
				strLog.Format(L"(MakeThumbnail) RLE - Decompression fail: %s", strOriginal);
				UniTrace(strLog);

				fileformat.clear();

				strReturn = strOriginal;
				return strReturn;
			}
		}
		else if (dcmElement.strValue == L"1.2.840.10008.1.2.4.80" || dcmElement.strValue == L"1.2.840.10008.1.2.4.81") // JPEG LS
		{
			//DJLSDecoderRegistration::registerCodecs();
			OFCondition ofCond = dataset->chooseRepresentation(EXS_LittleEndianExplicit, NULL);
			//DJLSDecoderRegistration::cleanup();
			if (ofCond.bad())
			{
				strLog.Format(L"(MakeThumbnail) JPEG LS - Decompression fail: %s", strOriginal);
				UniTrace(strLog);

				fileformat.clear();

				strReturn = strOriginal;
				return strReturn;
			}
		}
		else
		{
			if (!((dcmElement.strValue == L"1.2.840.10008.1.2.1") || (dcmElement.strValue == L"1.2.840.10008.1.2"))) 				// 0002,0010
			{
				//DJDecoderRegistration::registerCodecs();

				DcmDataset *dataset = fileformat.getDataset();
				// decompress data set if compressed
				OFCondition ofCond = dataset->chooseRepresentation(EXS_LittleEndianExplicit, NULL);
				//DJDecoderRegistration::cleanup(); // deregister JPEG codecs

				if (ofCond.bad())
				{
					strLog.Format(L"(MakeThumbnail) JPEG - Decompression fail: %s", strOriginal);
					UniTrace(strLog);

					fileformat.clear();

					strReturn = strOriginal;
					return strReturn;
				}
			}
		}

		dcmHeader.GetHeaderInfo(&fileformat, DCM_Rows, &dcmElement);
		int nRow = _tstoi(dcmElement.strValue);
		dcmHeader.GetHeaderInfo(&fileformat, DCM_Columns, &dcmElement);
		int nCol = _tstoi(dcmElement.strValue);

		scaleX = 0.6;
		if (nRow * nCol > 1200000 && nRow * nCol <= 2000000) scaleX = 0.4;
		if (nRow * nCol > 2000000 && nRow * nCol <= 3000000) scaleX = 0.35;
		if (nRow * nCol > 3000000 && nRow * nCol <= 4000000) scaleX = 0.3;
		if (nRow * nCol > 4000000 && nRow * nCol <= 5000000) scaleX = 0.3;
		if (nRow * nCol > 5000000) scaleX = 0.3;

		if (nRow * nCol > 1200000) // normally cr, dr, others.
		{
			DJ_RPLossy params(10);
			dataset->chooseRepresentation(EXS_JPEGProcess2_4, &params);

			if (dataset->canWriteXfer(EXS_JPEGProcess2_4))
			{
				// force the meta-header UIDs to be re-generated when storing the file
				// since the UIDs in the data set may have changed
				delete metaInfo->remove(DCM_MediaStorageSOPClassUID);
				delete metaInfo->remove(DCM_MediaStorageSOPInstanceUID);

				// store in lossy JPEG format
				OFCondition ofCond = fileformat.saveFile(thumb, EXS_JPEGProcess2_4);
				if (ofCond.bad())
				{
					CString strText;
					CStringA strTextA;
					strText = strTextA = ofCond.text();
					strLog.Format(L"(MakeThumbnail) Fail to save File JPEG Extended Sequential (lossy, 8/12 bit): %s, %s", strOriginal, strText);

					UniTrace(strLog);
					fileformat.clear();
					strReturn = strOriginal;
					return strReturn;
				}
			}
			else
			{
				strLog.Format(L"(MakeThumbnail) Fail to write transfer systax JPEG Extended Sequential (lossy, 8/12 bit): %s", strOriginal);
				UniTrace(strLog);
				fileformat.clear();
				strReturn = strOriginal;
				return strReturn;
			}
		}
		else // ct, mr, xa, us.. and so on. most of this image has low resoluthan less than x * y = 1,200,000 / MR mostly 512*512. CT mostly 512*512 US 640*480.
		{
			DJ_RPLossy params(10);
			dataset->chooseRepresentation(EXS_JPEGProcess2_4, &params);

			if (dataset->canWriteXfer(EXS_JPEGProcess2_4))
			{
				// force the meta-header UIDs to be re-generated when storing the file
				// since the UIDs in the data set may have changed
				delete metaInfo->remove(DCM_MediaStorageSOPClassUID);
				delete metaInfo->remove(DCM_MediaStorageSOPInstanceUID);

				// store in lossy JPEG format
				OFCondition ofCond = fileformat.saveFile(thumb, EXS_JPEGProcess2_4);
				if (ofCond.bad())
				{
					CString strText;
					CStringA strTextA;
					strText = strTextA = ofCond.text();
					strLog.Format(L"(MakeThumbnail) Fail to save File JPEG Extended Sequential (lossy, 8/12 bit): %s, %s", strOriginal, strText);

					UniTrace(strLog);
					fileformat.clear();
					strReturn = strOriginal;
					return strReturn;
				}
			}
			else
			{
				strLog.Format(L"(MakeThumbnail) Fail to write transfer systax JPEG Extended Sequential (lossy, 8/12 bit): %s", strOriginal);
				UniTrace(strLog);
				fileformat.clear();
				strReturn = strOriginal;
				return strReturn;
			}
		}
	}

	fileformat.clear();

	strReturn = strThumb;
	return strReturn;
}

BOOL MakeAllDirectory(CString strFullPath, BOOL bNetwork)
{
	CString strRoot, strPath, strTemp;
	CStringArray strArrayEach;

	strFullPath.TrimRight(_T("\\"));
	strFullPath.TrimLeft(_T("\\\\"));
	if (bNetwork)
	{
		strRoot = strFullPath.Left(strFullPath.Find(L"\\") + 1);
		strPath = strFullPath.Right(strFullPath.GetLength() - (strFullPath.Find(L"\\") + 1));

	}
	else
	{
		strRoot = strFullPath.Left(3);
		strPath = strFullPath.Right(strFullPath.GetLength() - 3);
	}
	strPath += _T("\\");
	try {
		do
		{
			strTemp = strPath.Right(strPath.GetLength() - strPath.Find(_T("\\"), 0) - 1);
			strArrayEach.Add(strPath.Left(strPath.Find(_T("\\"), 0)));
			strPath = strTemp;
		} while (strPath.GetLength() > 0);

		if (bNetwork == TRUE)
			strPath = L"\\\\" + strRoot;
		else
			strPath = strRoot;

		for (int i = 0; i < strArrayEach.GetSize(); i++)
		{
			strPath += strArrayEach.GetAt(i) + _T("\\");
			if (CreateDirectory(strPath, 0) == ERROR_ALREADY_EXISTS)
			{
				continue;
			}
		}
	}
	catch (...)
	{
		return FALSE;
	}
	return TRUE;
}

BOOL RemoveAllDirectoryWrap(CString strPath)
{
	// Delete all directory except strPath directory
	RemoveAllDirectory(strPath, strPath);
	return TRUE;
}

// Delete all file and directory; need to insert same path to 2 parameter.
BOOL RemoveAllDirectory(CString strPath, CString strOriginPath)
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

BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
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

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString strFile = stFindFileBuf.cFileName;
					if (strFile.Find(L"_") > -1) // In case of other file like _O, _F is not the file to send.
					{
						continue;
					}
					else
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
			}
			if (strPathArray->GetCount() > 200)
			{
				break;
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

BOOL ScanDirectoryN(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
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

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString strFile = stFindFileBuf.cFileName;
					//if (strFile.Find(L"_") > -1) // In case of other file like _O, _F is not the file to send.
					//{
					//	continue;
					//}
					//else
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
			}
			if (strPathArray->GetCount() > 200)
			{
				break;
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}
BOOL AccessFile(CString strPath) // full path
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
	else
		return FALSE;

	return TRUE;
}
BOOL ScanDirectoryToDelete(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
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

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString strFile = stFindFileBuf.cFileName;
					//if (strFile.Find(L"_") > -1) // In case of other file like _O, _F is not the file to send.
					//{
					//	continue;
					//}
					//else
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
			}
			//if (strPathArray->GetCount() > 5000)
			//{
			//	break;
			//}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

int GetDirSizeMB(CString strPath)
{
	__int64 nSize = 0;
	GetDirectorySize(strPath, strPath, &nSize);
	int nMBSize = nSize >> 20;
	return nMBSize;
}

// Delete all file and directory; need to insert same path to 2 parameter.
__int64 GetDirectorySize(CString strPath, CString strOriginPath, __int64* nSize)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");
	//__int64 nDirectorySize = 0;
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
					GetDirectorySize(strPath2, strOriginPath, nSize);
				}
				else
				{
					if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					{
						SetFileAttributes(strPath + _T("\\") + stFindFileBuf.cFileName, FILE_ATTRIBUTE_NORMAL);
					}
					(*nSize) += ((stFindFileBuf.nFileSizeHigh * (MAXDWORD + 1)) + stFindFileBuf.nFileSizeLow);
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	//	if (strPath != strOriginPath) RemoveDirectory(strPath);
	return TRUE;
}

CString CheckLastDoubleBackSlash(CString strPath, BOOL bExist)
{
	CString strCheck = strPath.Right(1);
	if (strCheck == L"\\")
	{
		if (bExist == TRUE)
		{
			return strPath;
		}
		else
		{
			CString strRemove = strPath.Left(strPath.GetLength() - 1);
			return strRemove;
		}
	}
	else
	{
		if (bExist == TRUE)
		{
			return strPath + L"\\";
		}
		else
		{
			return strPath;
		}
	}
}

BOOL CheckStorageAvailable()
{
	CString strLog;
	BOOL bFind = FALSE;

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	if (g_nStorageCheckDuration != 0) // min, Check the storage capacity is available or not
	{
		//nDelayCheckStorageSizeDuration++;
		int nDelayTime = g_nStorageCheckDuration * 50;
		//int nDelayTime = g_nStorageCheckDuration / 2;
		int nCheck = g_nDelayCheckStorageSizeDuration++ % nDelayTime;
		if (nCheck == 0)
		{
			g_nDelayCheckStorageSizeDuration = 0;
			CString strDirectoryName;

			long long lFreeBytesAvailable = 0;
			long long lTotalNumberOfBytes = 0;
			long long lTotalNumberOfFreeBytes = 0;

			lFreeBytesAvailable = 0;
			lTotalNumberOfBytes = 0;
			lTotalNumberOfFreeBytes = 0;
			//lpDirectoryName = vol.m_strVolHost + vol.m_strVolLocation;
			strDirectoryName = g_strImage;
			if (GetDiskFreeSpaceEx(strDirectoryName, (PULARGE_INTEGER)&lFreeBytesAvailable, (PULARGE_INTEGER)&lTotalNumberOfBytes, (PULARGE_INTEGER)&lTotalNumberOfFreeBytes) != 0)
			{
				int nAvPercent = (lFreeBytesAvailable * 100) / lTotalNumberOfBytes;

				strLog.Format(L"Free MBytes Available : %lld MB, Total Number of MBytes : %lld MB", lFreeBytesAvailable / 1048576, lTotalNumberOfBytes / 1048576);
				UniTrace(strLog);

				if (nAvPercent < 5) // 5 means allow 95% of store.
				{
					strLog.Format(L"Free Main storage (%d percent) is smaller than threshold (%d percent)", nAvPercent, 100 - 5);
					UniTrace(strLog);
				}
			}
			else
			{
				DWORD dwError = GetLastError();
				strLog.Format(L"Fail to get disk free space information (Error Code: %d)", dwError);
				UniTrace(strLog);
			}
		}
	}
	return TRUE;
}


BOOL RemoveEmptyDirectory(CString strPath, CString strOriginPath)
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
					if (RemoveEmptyDirectory(strPath2, strOriginPath) == TRUE)
					{
						RemoveDirectory(strPath2);
					}
				}
				else
				{
					return FALSE;
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	if (strPath != strOriginPath) RemoveDirectory(strPath);
	return TRUE;
}


void CMainFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rtClient;
		GetClientRect(rtClient);
		m_wndView.MoveWindow(rtClient);
	}
}


BOOL CMainFrame::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.


	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE)
		{
			CUniDataBox* pBox = NULL;
			pBox = CUniDataBox::GetInstance();
			pBox->SetTool(0);
			//SetCursor(pBox->GetOldCursor());

			SetCursor(LoadCursor(NULL, IDC_ARROW));
			ShowCursor(SW_SHOW);
			ReleaseCapture();
		}
		if (pMsg->wParam == VK_DELETE)
		{
			GetMasterWnd()->OnDeleteKeyIn();
		}
		if (pMsg->wParam == VK_DOWN)
		{
			//m_pMasterWnd->PageUpDown(FALSE);
		}
		if (pMsg->wParam == VK_UP)
		{
			//m_pMasterWnd->PageUpDown(TRUE);
		}
		if (pMsg->wParam == VK_SPACE)
		{
			//m_pMasterWnd->ChangeImageLayout(1, 1, TRUE);
		}
		if (pMsg->wParam == VK_F11)
		{
			//OnViewFullscreen();
		}
		//if (pMsg->wParam == L'W' || pMsg->wParam == L'w')
		//{
		//	OnTools(IDT_WORKLIST);
		//}
		//if (pMsg->wParam == L'R' || pMsg->wParam == L'r')
		//{
		//	OnTools(IDT_REPORT);
		//}
		//if (pMsg->wParam == L'P' || pMsg->wParam == L'p')
		//{
		//	OnTools(IDT_PRINT);
		//}
		//if (pMsg->wParam == L'C' || pMsg->wParam == L'c')
		//{
		//	SetTimer(101, 200, 0);
		//}
	}
	if (pMsg->message == WM_SYSKEYDOWN)
	{
		if (pMsg->wParam == VK_F10)
		{
			;// OnViewFullscreen();
		}
	}
	return CFrameWnd::PreTranslateMessage(pMsg);
}

BOOL CMainFrame::LoadDemographicXML()
{
	tinyxml2::XMLDocument doc;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CRect rtScreen;
	CStringA strRight, strBottom, strScreenPosX, strScreenPosY, strXMLPath;
	CStringW strCurrentPathW;

	int iOutInt = 0;
	tinyxml2::XMLError eResult;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("DemographicInfo.xml");

	if (tinyxml2::XML_SUCCESS != doc.LoadFile(strXMLPath))
	{
		return FALSE;
	}
	tinyxml2::XMLNode * pRoot = doc.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	pBox->m_pDemographicManager->Load(&doc, pRoot);

}


BOOL CMainFrame::WriteDemographicXML()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CStringA strXMLPath;
	CStringW strCurrentPathW;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("DemographicInfo.xml");

	tinyxml2::XMLDocument doc;
	tinyxml2::XMLNode* pRoot;
	pRoot = doc.NewElement("root");
	tinyxml2::XMLDeclaration* decl = doc.NewDeclaration();

	doc.InsertFirstChild(decl);
	doc.InsertAfterChild(decl, pRoot);

	pBox->m_pDemographicManager->Save(&doc, pRoot);

	doc.SaveFile(strXMLPath);
	//CStringA strErr = doc.get.GetErrorStr();
	return TRUE;
}

void CreateThumbnail(CString strDest)
{
	CStringA str;
	DcmFileFormat fileformat;
	CDcmElement dcmElement;
	CUniDcmHeader DcmHeader;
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
		//AfxMessageBox(str);
		return ;
	}

	fileformat.loadFile(filename);

	DcmHeader.GetHeaderInfo(&fileformat, DCM_WindowCenter, &dcmElement);
	dCenter = _tstof(dcmElement.strValue);		// UNI_DCM_WINDOW_CENTER

	DcmHeader.GetHeaderInfo(&fileformat, DCM_WindowWidth, &dcmElement);
	dWidth = _tstof(dcmElement.strValue);			// UNI_DCM_WINDOW_WIDTH

	fileformat.clear();

//	BOOL bReturn = pDcmImage->getWindow(dCenter, dWidth);
//	bReturn = pDcmImage->setWindow(dCenter, dWidth);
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
//	CUniImage* pUniImageScaled = pUniImage->GetScaledCopy(20);
	pDcmImage->setWindow(dCenter, dWidth);
	if (pUniImage->GetWinDIB(pDcmImage, pImgDes, nWidth, nHeight) > 0)
	{
		CString strDirectory;
		strDirectory = strDest.Left(strDest.GetLength() - 3);
		strDirectory += L"jpg";
		ResizeImageByInterp(pUniImage->m_pImageDes);
		savejpg(strDirectory, pUniImage->m_pImageDes, 30);
	}
	pUniImage->DeleteImage();
//	pUniImageScaled->DeleteImage();
	delete pUniImage;
//	delete pUniImageScaled;
}

void ResizeImageByInterp(imgdes *image)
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
void CMainFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 1000)
	{
		KillTimer(1000);
		SetCursor(LoadCursor(0, IDC_ARROW));
	}

	if (nIDEvent == 1001)
	{
		KillTimer(1001);
		SetAcqRawImage();
		
		// Preview Function
		SetTimer(10011, 50, NULL);
		// End
	}
	if (nIDEvent == 10011)
	{
		KillTimer(10011);
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		if (pCapWnd != NULL)
		{
			// Get current window pointer.
			if (pCapWnd->m_pProcessWnd != NULL &&pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame != NULL && pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView != NULL)
			{
				CCaptureImageProcessView* pIPView = pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView;
				pIPView->OnBtnApply();
				// For Auto Crop
				SetTimer(20001, 50, NULL);

			}
		}
	}	
	if (nIDEvent == 20001)
	{
		KillTimer(20001);
		SetAutoCrop();

		if (m_nDetType == RAY_DXD)
		{
			SetTimer(300, 50, NULL);
		}
	}
	if (nIDEvent == 300)
	{
		KillTimer(300);
		CString strLog;
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		strLog.Format(L"CMainFrame::OnTimer - SetAcqRawImage() call set detector because of Rayence Detector.");
		UniTrace(strLog);
		pStudyWnd->FindandSetCurImgRecv(FALSE);
	}
	if (nIDEvent == 1002)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		KillTimer(1002);
		CDetector* pDet = pBox->GetCurrentDetector();
		if(pDet != NULL)
		{
			if (pDet->m_nDetType == LGDXD)
			{
				((CDLGDXD*)pDet)->RunAcquisition2(this, pDet);
			}
			else
				pDet->RunAcquisition(this, pDet);
		}
	}
	if (nIDEvent == 10000) // Demo License Check
	{
		CUniCipherManager* pCipher = CUniCipherManager::GetInstance();
		CUniDataBox* pBox = CUniDataBox::GetInstance();
		CString strLog;
		strLog.Format(L"[CMainframe] Event == 10000 \n");
		UniTrace(strLog);

		pBox->SetLicenseType(L"DEMO");
		int nExamNo = _tstoi(pCipher->m_strExamNum);
		pBox->SetDemoSaveLimit(nExamNo);
		strLog.Format(L"[LICENSE CHECK] Decmo License Check: Valid Exam Limitation is %d\n", nExamNo);
		UniTrace(strLog);
	}

	if (nIDEvent == 10001) // Regular License Check
	{
		CString strLog;
		CUniCipherManager* pCipher = CUniCipherManager::GetInstance();
		BOOL bLicense = FALSE;

		strLog.Format(L"[CMainframe] Event == 10001 \n");
		UniTrace(strLog);

		CKerberosApp* pApp = (CKerberosApp*)AfxGetApp();

		if (pApp->CheckRegularLicense() == FALSE)
		{
			strLog.Format(L"[LICENSE CHECK] Regular License verifying is fail\n");
			UniTrace(strLog);

			if (pCipher->CheckRockey() == TRUE)
			{
				strLog.Format(L"[LICENSE CHECK] Rockey Found.\n");
				UniTrace(strLog);
				CString strUserData;
				pCipher->m_strRockeyUserID = pCipher->ReadUserData();
				strUserData = pCipher->ReadUserData(1);

				if (pCipher->LicenseVerifyRockeyDetector(strUserData) == FALSE)
				{
					strLog.Format(L"[LICENSE CHECK] Verify Rockey License Fail. Program will be terminated\n");
					UniTrace(strLog);
					bLicense = FALSE;
				}
				else
				{
					strLog.Format(L"[LICENSE CHECK]Verify Rockey License Successful.\n");
					UniTrace(strLog);
					bLicense = TRUE;
				}
			}
		}
		else
		{
			strLog.Format(L"[LICENSE CHECK] Regular License verifying is OK. Serial 1(%s), Serial2(%s), Serial3(%s) is in License\n", pCipher->m_strSerial1, pCipher->m_strSerial2, pCipher->m_strSerial3);
			UniTrace(strLog);
			CUniDataBox* pBox = CUniDataBox::GetInstance();

			bLicense = TRUE;

			int nDet = pBox->GetDetectorNum();
			for (int i = 0; i < nDet; i++)
			{
				CDetector* pDet = pBox->GetDetectorInstance(i);
				if (pDet->m_strSerialNo.GetLength() > 0)
				{
					if (pDet->m_strSerialNo == pCipher->m_strSerial1)
					{
						strLog.Format(L"[Det %d] has %s serial number and same with stored serial [%s]\n", i, pDet->m_strSerialNo, pCipher->m_strSerial1);
						UniTrace(strLog);
						bLicense = TRUE; continue;
					}
					else if (pDet->m_strSerialNo == pCipher->m_strSerial2)
					{
						strLog.Format(L"[Det %d] has %s serial number and same with stored serial [%s]\n", i, pDet->m_strSerialNo, pCipher->m_strSerial2);
						UniTrace(strLog);
						bLicense = TRUE; continue;
					}
					else if (pDet->m_strSerialNo == pCipher->m_strSerial3)
					{
						strLog.Format(L"[Det %d] has %s serial number and same with stored serial [%s]\n", i, pDet->m_strSerialNo, pCipher->m_strSerial3);
						UniTrace(strLog);
						bLicense = TRUE; continue;
					}
					else
					{
						bLicense = FALSE;
						strLog.Format(L"[Det %d] has %s serial number and different with stored serials \n", i, pDet->m_strSerialNo);
						UniTrace(strLog);
						AfxMessageBox(L"There is no detector serial in license.");
						break;
					}
				}
			}
		}
		if (bLicense == FALSE)
		{
			// Program Termination.
			m_bForceDelete = TRUE;
			KillTimer(10001);
			AfxMessageBox(L"No Rockey or Regular license was detected. Program will be terminated soon or please insert key within 1 min");
			SetTimer(10002, 60000, NULL);
		}
	}
	if (nIDEvent == 10002)
	{
		CKerberosApp* pApp = (CKerberosApp*)AfxGetApp();
		CUniCipherManager* pCipher = CUniCipherManager::GetInstance();
		BOOL bLicense = FALSE;
		CString strLog;
		strLog.Format(L"[CMainframe] Event == 10002 \n");
		UniTrace(strLog);

		if (m_bForceDelete == FALSE)
		{
			if (pApp->CheckRegularLicense() == FALSE)
			{
				if (pCipher->CheckRockey() == TRUE)
				{
					CString strUserData;
					pCipher->m_strRockeyUserID = pCipher->ReadUserData();
					strUserData = pCipher->ReadUserData(1);

					if (pCipher->CheckRockeyLicense(strUserData) == FALSE)
						bLicense = FALSE;
					else
						bLicense = TRUE;
				}
			}
			else
			{
				bLicense = TRUE;
			}
		}

		if (bLicense == FALSE)
		{
			// Program Termination.
			KillTimer(10002);
			this->SendMessage(WM_CLOSE, 0, 0);
			return;
		}
		KillTimer(10002);
	}
	if (nIDEvent == 20000)
	{
		//CUniDataBox* pBox = CUniDataBox::GetInstance();
		//int nDetNum = pBox->GetUseDetectorNum(), nInitialized = 0;
		//for (int i = 0; i < nDetNum; i++)
		//{
		//	CDetector* pDet = pBox->GetDetectorInstance(i);

		//	if (pDet->m_bInitialized == TRUE)
		//	{
		//		pDet->GetSystemInfo();
		//		pDet->GetDetectorInfo();
		//	}
		//}
	}

	CFrameWnd::OnTimer(nIDEvent);
}

void CMainFrame::ShowWorklist(BOOL bShow)
{
	if (m_pWorklistFrame != NULL)
	{
		if (bShow == TRUE)
		{
			//m_pWorklistFrame->ShowWindow(SW_SHOW);
			m_pWorklistFrame->ShowWindow(SW_SHOWMAXIMIZED);
		}
		else
		{
			m_pWorklistFrame->ShowWindow(SW_HIDE);
		}
	}
}

// Delete all file and directory; need to insert same path to 2 parameter.
BOOL CMainFrame::RemoveAllDirectory(CString strPath, CString strOriginPath)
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
	if (strPath != strOriginPath)
	{
		DeleteFileRecycleBin(strPath, FALSE);
		/*
		if (_waccess(strPath, 06) == 0)
		{
		RemoveDirectory(strPath);
		}
		else
		{
		int a = 1;
		}*/
	}
	return TRUE;
}

BOOL CMainFrame::RemoveAllDirectory(CString strPath, CString strOriginPath, __int64* nSizeDelete, __int64* nSizeDeleted)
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
					RemoveAllDirectory(strPath2, strOriginPath, nSizeDelete, nSizeDeleted);
				}
				else
				{
					if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					{
						SetFileAttributes(strPath + _T("\\") + stFindFileBuf.cFileName, FILE_ATTRIBUTE_NORMAL);
					}
					DeleteFile((LPCTSTR)(strPath + _T("\\") + stFindFileBuf.cFileName));

					(*nSizeDeleted) += ((stFindFileBuf.nFileSizeHigh * (MAXDWORD + 1)) + stFindFileBuf.nFileSizeLow);

					if ((*nSizeDeleted) > (*nSizeDelete))
					{
						return TRUE;
					}
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	if (strPath != strOriginPath) RemoveDirectory(strPath);
	return TRUE;
}


HRESULT CMainFrame::DeleteFileRecycleBin(CString strFilename, BOOL useRecycleBin)
{
	//if (szFilename == NULL)
	if (strFilename.GetLength() > 0)
		return E_POINTER;
	// Unicode UTF-16 로 문자열 변경  
	//CT2W wszFileToDelete(szFilename);

	// Initialize COM engine  
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	if (SUCCEEDED(hr))
	{
		// Create COM instance of IFileOperation  
		IFileOperation *pfo = NULL;
		hr = CoCreateInstance(CLSID_FileOperation, NULL, CLSCTX_ALL, IID_PPV_ARGS(&pfo));

		if (SUCCEEDED(hr))
		{
			DWORD flags = FOF_SILENT |    // do not display progress dialog-box  
				FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR |
				FOF_NOERRORUI;   // do not display error message to the user  

			if (useRecycleBin) flags |= FOF_ALLOWUNDO;

			// Set parameters for current operation  
			hr = pfo->SetOperationFlags(flags);

			if (SUCCEEDED(hr))
			{
				// Create IShellItem instance associated to file to delete  
				IShellItem *psiFileToDelete = NULL;
				//hr = SHCreateItemFromParsingName(wszFileToDelete, NULL, IID_PPV_ARGS(&psiFileToDelete));
				hr = SHCreateItemFromParsingName(strFilename, NULL, IID_PPV_ARGS(&psiFileToDelete));
				if (SUCCEEDED(hr))
				{
					// Declare this shell item (file) to be deleted  
					hr = pfo->DeleteItem(psiFileToDelete, NULL);
				}
				// Cleanup file-to-delete shell item  
				psiFileToDelete->Release();
			}
			if (SUCCEEDED(hr))
			{
				// Perform the deleting operation  
				hr = pfo->PerformOperations();
			}
		}
		// Cleanup file operation object  
		pfo->Release();
	}
	// Cleanup COM  
	CoUninitialize();
	return hr;
}


void CMainFrame::SetAcqRawImage()
{
	CStudy* pStudy = NULL;
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	if (pStudyWnd != NULL)
	{
		pStudy = pStudyWnd->m_pStudy;
	}
	else
		return;

	if (pStudy != NULL)
	{
		CDetector *pDec = pBox->GetCurrentDetector();
		//pDec->m_strFilePath = pathName;
		strLog.Format(L"CMainFrame::SetAcqRawImage() Get Cur Detector: %s", pDec->m_strAlias);
		UniTrace(strLog);
		CSeries* pSeries = NULL;
		if (pDec->GetDetType() == RAY_DXD)
		{
			strLog.Format(L"CMainFrame::SetAcqRawImage() - GetCurProcedure(FALSE) called");
			UniTrace(strLog);
			pSeries = pStudyWnd->GetCurProcedure(FALSE); // Get Current Series has (m_bCurImageReceive == TRUE)
		}
		else
		{
			pSeries = pStudyWnd->GetCurProcedure(); // Get Current Series has (m_bCurImageReceive == TRUE)
		}
		if (pSeries == NULL)
		{
			strLog.Format(L"CMainFrame::SetAcqRawImage() - Error to find current procedure set");
			UniTrace(strLog);
			pStudyWnd->ResetThumbImgSelection();
		}
		CUniImage* pUniImage = NULL;
		if (pSeries != NULL && pStudy != NULL)
		{
			CImageObject* pIO = pSeries->GetImageObject(0);

			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage->m_pImageDes != NULL && pIO->m_pUniImage->m_pImageDes->ibuff == NULL)
					{
						pIO->m_pUniImage->DeleteImage();
						strLog.Format(L"CMainFrame::SetAcqRawImage() - Wrong Acq preparation, UniImage->DeleteImage() Called to prepare");
						UniTrace(strLog);
					}

					if (pIO->m_pUniImage->m_pImageDes == NULL)
					{
						//pUniImage = pEB->GetImageOnMem(pStudy, pSeries, pBox->GetCurrentDetector());
						strLog.Format(L"CMainFrame::SetAcqRawImage() - Enter GetImageOnMem");
						UniTrace(strLog);
						pUniImage = pEB->GetImageOnMem(pStudy, pSeries, pDec);
						if (pUniImage != NULL)
						{
							//pSeries->SaveSeries();
							strLog.Format(L"CMainFrame::SetAcqRawImage() - Successful to get UniImage");
							UniTrace(strLog);

							pStudyWnd->Invalidate(FALSE);
							pStudyWnd->RefreshImageWnd();
							pStudyWnd->AddMarking(pUniImage);
							pIO->m_pUniThumb->CreateThumbImage();
							ResizeImageByInterpToDest(pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
							pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
							pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;

							strLog.Format(L"CMainFrame::SetAcqRawImage() - Update Thumbnail Status");
							UniTrace(strLog);

							pStudyWnd->UpdateThumbnailStatus(pSeries);

							strLog.Format(L"CMainFrame::SetAcqRawImage() - IMAGE LOADING COMPLETED!!!");
							UniTrace(strLog);
						}
						else
						{
							strLog.Format(L"CMainFrame::SetAcqRawImage() - FAIL TO GET UNIIMAGE");
							UniTrace(strLog);

							AfxMessageBox(L"Image Loading Fail(exception) from Detector. Please retake image or load from raw data");
						}
					}
				}
			}
		}
		
		m_nDetType = pDec->GetDetType(); // to call FindandSetCurImgRecv in OnTimer just for raydxd now.

	}
	else
	{
		CDetector* pDet = pBox->GetCurrentDetector();
		if (pDet->m_pBufAcquired != NULL)
		{
			delete[] pDet->m_pBufAcquired;
			pDet->m_pBufAcquired = NULL;
		}
	}
}
void CMainFrame::SetAutoCrop()
{
	CStudy* pStudy = NULL;
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	if (pStudyWnd != NULL)
	{
		pStudy = pStudyWnd->m_pStudy;
		pStudyWnd->SetCropOnImageWndAuto();
	}
	else
		return;

}

void CMainFrame::ChangeTheme()
{
	theApp.m_nCurSel =9;

	if (theApp.m_nCurSel != CB_ERR)
	{
		//theApp.m_nTheme = (XTPControlTheme)m_comboTheme.GetItemData(theApp.m_nCurSel);
		theApp.m_nTheme = xtpControlThemeVisualStudio2012Dark;
		theApp.m_clrText = ::GetSysColor(COLOR_BTNTEXT);
		theApp.m_clrBack = ::GetSysColor(COLOR_BTNFACE);
		theApp.m_clrEdge = theApp.m_clrBack;

		switch (theApp.m_nCurSel)
		{
		case 6:
			XTPThemeDLL()->SetHandle(xtpIniOffice2007Blue);
			break;
		case 7:
			XTPThemeDLL()->SetHandle(xtpIniOffice2013Word);
			theApp.m_clrText = RGB(68, 68, 68);
			theApp.m_clrBack = RGB(255, 255, 255);
			theApp.m_clrEdge = RGB(171, 171, 171);
			break;
		case 8:
			XTPThemeDLL()->SetHandle(xtpIniVisualStudio2015Light);
			theApp.m_clrText = RGB(30, 30, 30);
			theApp.m_clrBack = RGB(245, 245, 245);
			theApp.m_clrEdge = RGB(171, 171, 171);
			break;
		case 9:
			XTPThemeDLL()->SetHandle(xtpIniVisualStudio2015Dark);
			theApp.m_clrText = RGB(241, 241, 241);
			theApp.m_clrBack = RGB(33, 36, 33);
			theApp.m_clrEdge = RGB(67, 67, 70);
			break;
		case 10:
			XTPThemeDLL()->SetHandle(xtpIniVisualStudio2015Blue);
			theApp.m_clrText = RGB(241, 241, 241);
			theApp.m_clrBack = RGB(54, 78, 111);
			theApp.m_clrEdge = RGB(133, 145, 162);
			break;
		}

		theApp.m_brBack.DeleteObject();
		theApp.m_brBack.CreateSolidBrush(theApp.m_clrBack);

		SendMessageToDescendants(WM_XTP_SETCONTROLTHEME, theApp.m_nTheme, theApp.m_nCurSel);
		RedrawWindow(0, 0, RDW_ALLCHILDREN | RDW_INVALIDATE | RDW_ERASE);
	}
}
void CMainFrame::DeleteTempImage()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pBox->m_pUserProfile->m_VD.m_bDeleteTempWhenClose == TRUE)
	{
		CString strDownload = g_strRawFileLoc;

		int nSizeDownload = GetDirSizeMB(strDownload); // this func use below GetDirectorySize and get result.
		if (nSizeDownload > (pBox->m_pUserProfile->m_VD.m_nDeleteOverSize * 1000))
		{
			//RemoveAllDirectory(strDownload, strDownload);
			__int64 nDeleted = 0, nDelete = ((nSizeDownload << 20) - (pBox->m_pUserProfile->m_VD.m_nDeleteUnderSize << 30));
			RemoveAllDirectory(strDownload, strDownload, &nDelete, &nDeleted);
		}
	}
}
void MoveOriginal(CString strDest)
{
	CString strLog;
	if (strDest.GetLength() > 0)
	{
		CString strFilename = strDest.Right(strDest.GetLength() - (strDest.ReverseFind('\\') + 1));
		CString strFilenameOnly = strFilename.Left(strFilename.GetLength() - 4);
		strFilenameOnly = strFilenameOnly + L"_O.dcm";
		CString strNewDest = strDest.Left(strDest.GetLength() - (strDest.GetLength() - (strDest.ReverseFind('\\') + 1))) + strFilenameOnly;
		CString strOriginal = g_strTempImage+L"\\" + strFilenameOnly;
		CopyFile(strOriginal, strNewDest, FALSE);
		//if (MoveFileEx(strOriginal, strNewDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
		//{
		//	DWORD dwError = GetLastError();
		//	strLog.Format(L"Original image moving fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strOriginal, strNewDest);
		//	UniTrace(strLog);
		//}
	}
}

UINT WINAPI DetectorStatusChecker(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	while (1)
	{
		int nSize = pBox->GetDetectorNum();
		for (int i = 0; i < nSize; i++)
		{
			CDetector *pDec = pBox->GetDetectorInstance(i);
			if (pDec != NULL)
			{
				if (pDec->m_bUse == TRUE)
				{
					// Check Status : Battery, Wifi / ethernet, Detector Status
					pDec->GetDetectorInfo();
				}
			}
		}
		UniTrace(strLog);
		Sleep(pBox->m_nDetectorStatusInterval);
		if (pBox->m_bStopDetectorStatusCheck == TRUE)
		{
			strLog.Format(L"DetectorStatusChecker:: Stop Thread");
			UniTrace(strLog);
			break;
		}
	}
	
	return 0;
}

void CMainFrame::CreateSendObjectWatcherThread()
{
	UINT dwThreadID = 0;
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, SendObjectWatcher, (void*)this, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}
}

UINT WINAPI SendObjectWatcher(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	while (1)
	{
		pBox->m_StudyQueueSend.RemoveOverTry();

		int nObSize = pBox->m_StudyQueueSend.GetCount();
		for (int i = 0; i < nObSize; i++)
		{
			CStudyQueueObject* sq = pBox->m_StudyQueueSend.GetStudyObject(i);
			if (sq != NULL)
			{
				sq->m_nTry++;

				DcmSendStudyQueue((void*)(&sq->m_Study));

				if (pFBM->UpdateSentStatus(sq->m_Study.m_StudyContent.m_nStudyKey) == TRUE)
				{
					sq->m_Study.Recover();
					pBox->m_StudyQueueSend.RemoveStudyObject(sq->m_Study.m_StudyContent.m_nStudyKey);
				}
			}
		}
		for (int i = 0; i < 5; i++)
		{
			if (g_bStop == TRUE)
				return 0;
			
			Sleep(1000);
		}
	}
}
UINT WINAPI DcmSendStudyQueue(void* pArgument)
{
	CStudy* pStudy = (CStudy*)pArgument;
	CStudy* pStudyReg = NULL;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();
	int nBreak = 0;
	while (1)
	{
		pStudyReg = pFBM->SearchStudy(pStudy->m_StudyContent.m_strStudyInstanceUID);
		if (pStudyReg != NULL)
		{
			pFBM->BuildStudy(pStudyReg);
			break;
		}
		else
			Sleep(600);

		if (nBreak > 5)
		{
			if (pStudyReg != NULL) delete pStudyReg;
			if (pStudy != NULL) delete pStudy;
			return 0;
		}
		nBreak++;
	}
	//delete pStudy;
	pStudy = pStudyReg;
	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	CString strMyAETitle, strLog;
	CString strMyHostAddress;
	UINT	uMyPortNo;

	CString strPeerAETitle;
	CString strPeerHostAddress;
	UINT	uPeerPortNo;

	UINT uTimeout;
	UINT uDimseTimeout;
	UINT uAcseTimeout;
	UINT uMaxReceivePDULength;
	UINT uMaxSendPDULength;
	CUniDcmStorageSCU::E_DecompressionMode DecompressionMode;
	T_DIMSE_BlockingMode BlockMode;

	//m_pSendStudyM = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.GetLength() > 0)
		strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	else
	{
#ifdef VISION_MAKER
		strMyAETitle = _T("VISIONMAKER");
#else
		strMyAETitle = _T("UNIWORKS");
#endif
	}


	if (pBox->m_pUserProfile->m_ND.m_Net.m_strHostname.GetLength() > 0)
		strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	else
		strMyHostAddress = _T("127.0.0.1");

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo.GetLength() > 0)
		uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	else
		uMyPortNo = 104;

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
	BOOL bSet = FALSE;
	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		if (netDest.m_bDefaultSend == TRUE)
		{
			strPeerAETitle = netDest.m_strAETitle;
			strPeerHostAddress = netDest.m_strHostname;
			uPeerPortNo = _tstoi(netDest.m_strPortNo);
			bSet = TRUE;
			break;
		}
		else
			continue;
	}
	if (bSet == FALSE)
	{
		strPeerAETitle = _T("DCMRECV");
		strPeerHostAddress = _T("127.0.0.1");
		uPeerPortNo = 105;
		return 0;
	}

	try
	{
		EnterCriticalSection(&g_CritSend);

		uTimeout = 0;
		uDimseTimeout = 0;
		uAcseTimeout = 30;
		uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
		uMaxSendPDULength = ASC_DEFAULTMAXPDU;
		BlockMode = DIMSE_BLOCKING;
		DecompressionMode = CUniDcmStorageSCU::DM_never;

		optPeer = strPeerHostAddress;
		const char *opt_peer = optPeer;

		optPeerTitle = strPeerAETitle;
		const char *opt_peerTitle = optPeerTitle;

		optOurTitle = strMyAETitle;
		const char *opt_ourTitle = optOurTitle;

		E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

		OFCmdUnsignedInt opt_port = uPeerPortNo;
		OFCmdUnsignedInt opt_timeout = uTimeout;
		OFCmdUnsignedInt opt_dimseTimeout = uDimseTimeout;
		OFCmdUnsignedInt opt_acseTimeout = uAcseTimeout;
		OFCmdUnsignedInt opt_maxReceivePDULength = uMaxReceivePDULength;
		OFCmdUnsignedInt opt_maxSendPDULength = uMaxSendPDULength;
		T_DIMSE_BlockingMode opt_blockMode = BlockMode;

		OFBool opt_showPresentationContexts = OFFalse;
		OFBool opt_haltOnInvalidFile = OFFalse;
		OFBool opt_haltOnUnsuccessfulStore = OFTrue;
		OFBool opt_allowIllegalProposal = OFTrue;
		OFBool opt_checkUIDValues = OFFalse;
		OFBool opt_multipleAssociations = OFTrue;
		CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = DecompressionMode;
		//if (m_ckDecomp.GetCheck() == BST_CHECKED)
		//{
		//	opt_decompressionMode = CUniDcmStorageSCU::DM_lossyAndLossless;
		//}

		OFBool opt_dicomDir = OFFalse;
		OFBool opt_scanDir = OFFalse;
		OFBool opt_recurse = OFFalse;
		const char *opt_scanPattern = "";
		const char *opt_reportFilename = "";

		CUniDcmStorageSCU storageSCU;
		OFCondition status;
		unsigned long numInvalidFiles = 0;

		/* set parameters used for processing the input files */
		storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
		storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

		/* set network parameters */
		storageSCU.setPeerHostName(opt_peer);
		storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
		storageSCU.setPeerAETitle(opt_peerTitle);
		storageSCU.setAETitle(opt_ourTitle);
		storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
		storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
		storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
		storageSCU.setDIMSEBlockingMode(opt_blockMode);
		storageSCU.setVerbosePCMode(opt_showPresentationContexts);
		storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
		storageSCU.setDecompressionMode(opt_decompressionMode);
		storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
		storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
		//storageSCU.setAETitle(opt_ourTitle);
		////////////////////////////////////////////////////////////
		storageSCU.removeAllSOPInstances();
		int nSeriesNo = pStudy->GetSeriesNum();
		for (int i = 0; i < nSeriesNo; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			int nImageNo = pSeries->GetImageNum();

			for (int j = 0; j < nImageNo; j++)
			{
				CImageObject* pIO = pSeries->GetImageObject(j);
				CStringA m_strFullPathA;

				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				const char* currentFilename = m_strFullPathA;
				status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
			}
		}
		/* add presentation contexts to be negotiated (if there are still any) */
		while ((status = storageSCU.addPresentationContexts()).good())
		{
			if (opt_multipleAssociations)
			{
				/* output information on the start of the new association */
				//if (dcmsendLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
				//{
				//	OFLOG_DEBUG(dcmsendLogger, OFString(65, '-') << OFendl
				//		<< "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				//else {
				//	OFLOG_INFO(dcmsendLogger, "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				(storageSCU.getAssociationCounter() + 1);
			}
			UniTraceA("initializing network ...");
			/* initialize network */
			status = storageSCU.initNetwork();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 //OFLOG_FATAL(dcmsendLogger, "cannot initialize network: " << status.text());
																				 ////cleanup();
																				 //return EXITCODE_CANNOT_INITIALIZE_NETWORK;
				LeaveCriticalSection(&g_CritSend);

				return 0;
			}
			UniTraceA("negotiating network association ...");
			/* negotiate network association with peer */
			status = storageSCU.negotiateAssociation();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 // check whether we can continue with a new association
				if (status == NET_EC_NoAcceptablePresentationContexts)
				{
					strLogA.Format("cannot negotiate network association: %s", status.text());
					UniTraceA(strLogA);
					// check whether there are any SOP instances to be sent
					const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
					if (numToBeSent > 0)
					{
						;
						strLog.Format(L"trying to continue with a new association in order to send the remaining %d SOP Instances", numToBeSent);
						UniTrace(strLog);
					}
				}
				else {
					UniTraceA("cannot negotiate network association : %s", status.text());
					LeaveCriticalSection(&g_CritSend);

					return 0;
				}
			}
			if (status.good())
			{
				CString strNo;
				int nIndex = 0;
				int nSeriesNo = pStudy->GetSeriesNum();
				pStudy->m_StudyContent.m_nImageCount;

				for (int i = 0; i < nSeriesNo; i++)
				{
					CSeries* pSeries = pStudy->GetSeries(i);

					int nImageNo = pSeries->GetImageNum();

					for (int j = 0; j < nImageNo; j++)
					{
						CImageObject* pIO = pSeries->GetImageObject(j);
						CStringA m_strFullPathA;
						CString strFullPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						BOOL bExist = FALSE;  int nTryCount = 0;
						while (!bExist)
						{
							bExist = AccessFile(strFullPath);
							if (nTryCount++ > 4)
								break;
							if (bExist == FALSE)
								Sleep(600);
						}
						if (bExist == TRUE && nTryCount < 5)
						{
							const char* currentFilename = m_strFullPathA;
							storageSCU.removeAllSOPInstances();
							storageSCU.resetSentStatus(TRUE);
							storageSCU.SetPresentationContextCounter(0);
							status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
							if (status.good())
							{
								status = storageSCU.addPresentationContexts();
								if (status.good())
								{
									//OFLOG_INFO(dcmsendLogger, "sending SOP instances ...");
									/* send SOP instances to be transferred */
									status = storageSCU.sendSOPInstances();
									CUniFBManager* pFBM = CUniFBManager::GetInstance();
									if (status.bad())
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
										strLogA.Format("cannot send SOP instance : %s", status.text());
										UniTraceA(strLogA);
										// handle certain error conditions (initiated by the communication peer)
										if (status == DUL_PEERREQUESTEDRELEASE)
										{
											// peer requested release (aborting)
											storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
										}
										else if (status == DUL_PEERABORTEDASSOCIATION)
										{
											// peer aborted the association
											storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
										}
									}
									else
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
										strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
										UniTraceA(strLogA);
										nIndex++;
									}
									CUniDataBox* pBox = CUniDataBox::GetInstance();
									if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
									{
										int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
										Sleep(nInterval);
									}
								}
							}
						}
					}
				}
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				if (nIndex == nSeriesNo) // Sent All successfully
				{
					pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful

																					 //CString strDestPrev = pFBM->GetSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID);

																					 //if (strDestPrev.GetLength() > 0)
																					 //	strDestPrev += (L"/" + strPeerAETitle);
																					 //else
																					 //	strDestPrev = strPeerAETitle;
					CString strDestPrev = strPeerAETitle;
					pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev);
				}
				else
				{
					pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
				}
			}
			//		AfxMessageBox(L"Send Completed!");
			/* close current network association */
			storageSCU.releaseAssociation();
			/* check whether multiple associations are permitted */
			if (!opt_multipleAssociations)
				break;
		}
		storageSCU.resetSentStatus();
		if (pStudy != NULL)
			delete pStudy;

		LeaveCriticalSection(&g_CritSend);
	}
	catch (...)
	{
		CString strPort;
		strPort.Format(L"%d", uPeerPortNo);
		pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);

		LeaveCriticalSection(&g_CritSend);
	}

	return TRUE;
}
//UINT WINAPI CleanupFilter(void* pArgument)
//{
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	while (1)
//	{
//		Sleep(6000);
//		// Cleanup //////////////////////////////////////////////////////////////////////////
//		
//		//CString strProc = m_pProc->m_strProcName;
//		int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
//		for (int i = 0; i < nSize; i++)
//		{
//			CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
//			if (en != NULL)
//			{
//			//	if (en->IsProcExist(m_strProcName))
//				{
//					CStringArray arrProc;
//					en->GetAssignedProcList(arrProc);
//					int nProcCount = arrProc.GetCount(), nFind = 0;
//
//					for (int j = 0; j < nProcCount; j++)
//					{
//						CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
//						if (pCapWnd != NULL)
//						{
//							CString strProcFind = arrProc.GetAt(j);
//							if (pCapWnd->m_pCaptureBaseWnd->CheckSeries(strProcFind) == TRUE)
//								nFind++;
//						}
//					}
//					if (nFind == 1)
//					{
//						if (en->ef != NULL)
//						{
//							if (en->ef->m_matEnFilter.empty() == FALSE)
//							{
//								en->ef->m_matEnFilter.release();
//								
//							}
//						}
//					}
//				}
//			}
//		}
//		//////////////////////////////////////////////////////////////////////////
//		if (g_bStop)
//		{
//			break;
//		}
//	}
//	return 0;
//}
BOOL CMainFrame::DeleteRawFile()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strRawFolder, strLog;
	CStringArray arrRawFile;
	//strRawFolder = L"D:\\TestImage\\DetleteTest";
	strRawFolder = g_strRawFileLoc;
	
	strLog.Format(L"DeleteRawFile::RawFolder is (%s)\n", strRawFolder);
	UniTrace(strLog);
	
	ScanDirectoryToDelete(strRawFolder, &arrRawFile, L"raw", TRUE);
	
	strLog.Format(L"DeleteRawFile::RawFolder count is (%d)\n", arrRawFile.GetCount());
	UniTrace(strLog);
	
	int nCount = arrRawFile.GetCount(), nDelete = 0;

	nDelete = nCount - pBox->m_pUserProfile->m_VD.m_nKeepRawNum;

	strLog.Format(L"DeleteRawFile::Delete count is (%d)\n", nCount);
	UniTrace(strLog);

	if (nDelete < 0) nDelete = 0;
	for (int i = 0; i < nDelete; i++)
	{
		CString strPath;
		strPath = arrRawFile.GetAt(i);

		strLog.Format(L"DeleteRawFile::Delete File Path is (%s)\n", strPath);
		UniTrace(strLog);

		DeleteFile(strPath);
	}
	return TRUE;
}
void CMainFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nID == SC_CLOSE) {
		;
	}
	else if (nID == SC_MAXIMIZE) {
		;
	}
	else if (nID == SC_MINIMIZE) {
		;
	}
	else if (nID == SC_RESTORE) {
		//CUniDataBox* pBox = CUniDataBox::GetInstance();
		//m_pWorklistFrame->MoveWindow(pBox->GetUserProfile()->m_rtWorklist, FALSE);
		//m_pWorklistFrame->ShowWindow(SW_SHOWMAXIMIZED);;
	}
	CFrameWnd::OnSysCommand(nID, lParam);
}


UINT WINAPI CheckDetectorStatus(void* pArgument)
{
	CMainFrame* pWnd = NULL;
	pWnd = (CMainFrame*)pArgument;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	int nDetNum = pBox->GetUseDetectorNum(), nInitialized = 0;
	UniTrace(L"CheckDetectorStatus::Initialize Start");
	for (int i = 0; i < nDetNum; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);

		if (pDet->Initialize() == TRUE)
		{
			//pDet->RunAcquisition(pWnd, pDet);
			CDetector* pCur = pBox->GetCurrentDetector();
			if (pCur == NULL)
				pBox->SetCurrentDetector(pDet); // not initialized but it is designated by ini file to use.

			if (pDet->m_nDetType == HAD)
			{
				int nSize = pBox->GetDetectorNum();
				for (int i = 0; i < nSize; i++)
				{
					CDetector* pDet = pBox->GetDetectorInstance(i);
					pDet->m_bInitialized = TRUE;;
				}
			}

			if (pDet->m_nDetType == RAY_DXD)
			{
				int nSize = pBox->GetDetectorNum();
				for (int i = 0; i < nSize; i++)
				{
					CDetector* pDet = pBox->GetDetectorInstance(i);
					// Check Connection.
					if (pDet->IsConnected() == TRUE)
					{
						pDet->m_bInitialized = TRUE;
						strLog.Format(L"[CheckDetectorStatus] Successful to check connection is available : %s, %s", pDet->m_strAlias, pDet->m_strEthernetIPAddress);
						UniTrace(strLog);
					}
					else
					{
						//pDet->m_bInitialized = FALSE;
						strLog.Format(L"[CheckDetectorStatus] Fail to check connection is available : %s, %s", pDet->m_strAlias, pDet->m_strEthernetIPAddress);
						UniTrace(strLog);
					}

					// Set Detector by Index.
					//CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
					//if (pCapWnd != NULL && pCapWnd->m_pCaptureStatusWnd != NULL)
					//{
					//	int nSize = pCapWnd->m_pCaptureStatusWnd->m_vDetectorStatusWnd.size();
					//	if (i >= 0 && i < nSize)
					//	{
					//		CCaptureDetectorStatusWnd* pDetStatusWnd = pCapWnd->m_pCaptureStatusWnd->m_vDetectorStatusWnd[i];
					//		pDetStatusWnd->OnLButtonDown(NULL, CPoint(0, 0));
					//		pDet->m_bInitialized = TRUE;
					//	}
					//}
				}
			}
			strLog.Format(L"[CheckDetectorStatus] Initialized Det : %s, %d, Pointer [%lld]", pDet->m_strAlias, pDet->m_bInitialized, pDet);
			UniTrace(strLog);

			pDet->m_bInitialized;
			nInitialized++;
			break;
		}

		//if (i == 0)
		//{
		//	pBox->SetCurrentDetector(pDet); // not initialized but it is designated by ini file to use.
		//}
		//break; // Run only first detector. Becasue only 1 connection is available at a time.
	}
	
	pWnd->GetMasterWnd()->SetDetAlias();
	pWnd->m_pWorklistFrame->SetDetAlias();

	UniTrace(L"CheckDetectorStatus::Initialize End");

	if (nInitialized == 0)
	{
		UniTrace(L"Fail to Initialize DETECTOR. Get in to the virtual mode");
		pBox->m_bStandAlone = TRUE;
		CDetector* pDet = pBox->GetDetectorInstance(0);
		pDet->m_bInitialized = TRUE;
		pBox->SetCurrentDetector(pDet); // not initialized but it is designated by ini file to use.
	}

	
	Sleep(1000);

	while (TRUE)
	{
		int nDetNum = pBox->GetUseDetectorNum();
		int nPatientNum = 0;
		CMasterWnd* pMasterWnd = (pWnd)->GetMasterWnd();
		if (pMasterWnd != NULL)
		{
			nPatientNum = pMasterWnd->GetPatientWndNum();
		}

		//if (nPatientNum == 0)
		//{
		//	CString strLog;
		//	for (int i = 0; i < nDetNum; i++)
		//	{
		//		CDetector* pDet = pBox->GetDetectorInstance(i);
		//		strLog.Format(L"[CheckDetectorStatus] %s, %d", pDet->m_strAlias, pDet->m_bInitialized);
		//		UniTrace(strLog);
		//		if (pDet->m_bInitialized == TRUE)
		//		{
		//			//if (pDet->IsConnected() == TRUE)
		//			{
		//				//pDet->StopAcquisition();

		//				pDet->GetSystemInfo();

		//				pDet->GetDetectorInfo();
		//			}
		//		}
		//	}
		//}
		if (pMasterWnd != NULL)
		{
			nPatientNum = pMasterWnd->GetPatientWndNum();
			if (nPatientNum == 0)
			{
				CleanMemoryFilter(10);
			}
		}
		// Just for Testing.
		//CleanMemoryFilter(10);
		// Just for Testing.

		for (int i = 0; i < 30 ; i++) // 3min : 60 sec * 3
		//for (int i = 0; i < 5; i++)
		{
			if (g_bStop == TRUE)
				return 0;

			Sleep(6000);
		//	Sleep(1000);
		}
	}
	return 0;
}

BOOL CleanMemoryFilter(int nDiff)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	try
	{
		unsigned int nStart = GetTickCount();
		int bBreak = FALSE;
		int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
		for (int i = 0; i < nSize; i++)
		{
			CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
			if (en != NULL)
			{
				if (en->ef->m_nLife > 0 && !en->ef->m_matEnFilter.empty())
					en->ef->m_nLife -= nDiff;
				
				if (!en->ef->m_matEnFilter.empty())
				{
					strLog.Format(L"[CleanMemoryFilter] [%s]'s m_nLife is [%d] \n", en->strAlias, en->ef->m_nLife);
					UniTrace(strLog);
				}				

				if (en->ef->m_nLife < 1)
				{
					if (en->ef->CleanRegistered() == TRUE)
					{
						en->ef->m_nLife = en->ef->m_nLifeInitial;
						strLog.Format(L"[CleanMemoryFilter] [%s] is cleaned \n", en->strAlias);
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"[CleanMemoryFilter] [%s] clean fail, Ref Count is[%d] \n", en->strAlias, g_nBuildFilterRefCount);
						UniTrace(strLog);
						if (g_nBuildFilterRefCount > 0)
						{
							bBreak = TRUE;
							break;
						}
					}
				}
			}
		}
		unsigned int nEnd = GetTickCount();
		strLog.Format(L"[CleanMemoryFilter] Time to clean memory takes %d msec, Ref Count : %d\n", nEnd - nStart, g_nBuildFilterRefCount);
		UniTrace(strLog);
		if (bBreak == TRUE)
		{
			strLog.Format(L"[CleanMemoryFilter] Clean loop is broken because of g_nBuildFilterRefCount is [%d] \n", g_nBuildFilterRefCount);
			UniTrace(strLog);
			Sleep(5000);
		}
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSetFilter);
		strLog.Format(L"[CleanMemoryFilter] Exception \n");
		UniTrace(strLog);
	}
	return TRUE;
}