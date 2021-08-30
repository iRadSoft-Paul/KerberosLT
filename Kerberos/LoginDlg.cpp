// LoginDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "LoginDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include "AdminLoginDlg.h"
#include "AdminSettingDlg.h"
// CLoginDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLoginDlg, CDialogEx)

CLoginDlg::CLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_LOGIN, pParent)
{
	m_fFontHeight = 24;
	m_FontLogin.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_nWindowWidth = 0;
	m_nWindowHeight = 0;
}

CLoginDlg::~CLoginDlg()
{
	if (m_pImageDes != NULL)
	{
		freeimage(m_pImageDes);
		delete m_pImageDes;
	}
	if (m_pImageDesBack != NULL)
	{
		freeimage(m_pImageDesBack);
		delete m_pImageDesBack;
	}

	m_FontLogin.DeleteObject();
}

void CLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LOGIN_ID, m_edLoginId);
	DDX_Control(pDX, IDC_LOGIN_PWD, m_edLoginPwd);
	DDX_Control(pDX, IDC_ST_LOGIN_ID, m_stLoginId);
	DDX_Control(pDX, IDC_ST_LOGIN_PWD, m_stLoginPwd);
	DDX_Control(pDX, IDC_BTN_ADMIN, m_btnAdmin);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_ST_LOGO, m_stLogo);
//	DDX_Control(pDX, IDC_ST_LOGIN_BACK, m_stLoginBack);
}


BEGIN_MESSAGE_MAP(CLoginDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADMIN, &CLoginDlg::OnBtnAdmin)
	//ON_BN_CLICKED(IDC_BTN_LICENSE, &CLoginDlg::OnBtnLicense)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CLoginDlg 메시지 처리기입니다.


BOOL CLoginDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	//APPBARDATA abd;
	//abd.cbSize = sizeof(APPBARDATA);
	//abd.hWnd = GetSafeHwnd();
	//SHAppBarMessage(ABM_GETTASKBARPOS, &abd);

	//// taskbar 위치
	//UINT nTaskBarPos = abd.uEdge;

	//HMONITOR hMonitor = MonitorFromRect(&(abd.rc), MONITOR_DEFAULTTOPRIMARY);

	//// 모니터의 정보 (Working area)
	//MONITORINFO monitorinfo;
	//monitorinfo.cbSize = sizeof(MONITORINFO);
	//GetMonitorInfo(hMonitor, &monitorinfo);

	//// desktop working area
	//CRect rtDesktop = monitorinfo.rcWork;

	//this->MoveWindow(rtDesktop);
	int _style;
	CRect _originWindow;
	int windowWidth = GetSystemMetrics(SM_CXSCREEN);
	int windowHeight = GetSystemMetrics(SM_CYSCREEN);
	_style = ::GetWindowLong(this->m_hWnd, GWL_STYLE);
	::GetWindowRect(this->m_hWnd, &_originWindow);
	::SetWindowLong(this->m_hWnd, GWL_STYLE, NULL);
	SetWindowPos(&wndTopMost, 0, 0, windowWidth, windowHeight, NULL);
	ShowWindow(SW_HIDE);
	

	m_nWindowWidth = windowWidth;
	m_nWindowHeight = windowHeight;
	


	m_edLoginId.SetFont(&m_FontLogin);
	m_edLoginPwd.SetFont(&m_FontLogin);
	m_stLoginId.SetFont(&m_FontLogin);
	m_stLoginPwd.SetFont(&m_FontLogin);
	m_btnAdmin.SetFont(&m_FontLogin);
	m_btnOK.SetFont(&m_FontLogin);
	m_btnCancel.SetFont(&m_FontLogin);

	if (!pBox->GetSystemProfile()->m_strLastLoginID.IsEmpty())
	{
		m_edLoginId.SetWindowTextW(pBox->GetSystemProfile()->m_strLastLoginID);
	}

	CString strDirectory = ((CKerberosApp*)AfxGetApp())->GetCurrentDirectoryW();
	strDirectory += L"VisionMakerTitle40.bmp";
	m_pImageDes = new imgdes;
	load_bmp(strDirectory, m_pImageDes);

	strDirectory = ((CKerberosApp*)AfxGetApp())->GetCurrentDirectoryW();
	strDirectory += L"VisionMakerBack.jpg";
	m_pImageDesBack = new imgdes;
	load_jpg(strDirectory, m_pImageDesBack);

	m_ptMoveTitle.x = (windowWidth / 2) - (m_pImageDes->endx / 2);
	m_ptMoveTitle.y = (windowHeight / 2) - m_pImageDes->endy;
	
	m_rtTitle.left = m_ptMoveTitle.x;
	m_rtTitle.top = m_ptMoveTitle.y;
	m_rtTitle.right = m_rtTitle.left + m_pImageDes->endx;
	m_rtTitle.bottom = m_rtTitle.top + m_pImageDes->endy;
	
	CRect rtTemp;
	m_stLoginId.GetWindowRect(rtTemp);
	m_rtLoginIdTitle.left = (windowWidth / 2) - rtTemp.Width() - 10;
	m_rtLoginIdTitle.top = (windowHeight / 2) + 100;
	m_rtLoginIdTitle.right = (windowWidth / 2) - 10;
	m_rtLoginIdTitle.bottom = (windowHeight / 2) + rtTemp.Height() + 100;

	m_edLoginId.GetWindowRect(rtTemp);
	m_rtLoginId.left = (windowWidth / 2) + 10;
	m_rtLoginId.top = (windowHeight / 2) + 100;
	m_rtLoginId.right = (windowWidth / 2) + rtTemp.Width() + 10;;
	m_rtLoginId.bottom = (windowHeight / 2) + rtTemp.Height() + 100;

	m_rtLoginPwdTitle.left = m_rtLoginIdTitle.left;
	m_rtLoginPwdTitle.top = m_rtLoginIdTitle.bottom + 20;
	m_rtLoginPwdTitle.right = m_rtLoginIdTitle.right;
	m_rtLoginPwdTitle.bottom	= m_rtLoginPwdTitle.top + m_rtLoginIdTitle.Height();

	m_rtLoginPwd.left = m_rtLoginId.left;
	m_rtLoginPwd.top = m_rtLoginId.bottom + 20;
	m_rtLoginPwd.right = m_rtLoginId.right;
	m_rtLoginPwd.bottom = m_rtLoginPwd.top + m_rtLoginId.Height();

	m_rtAdmin.left = 20;
	m_rtAdmin.top = windowHeight - 90;
	m_rtAdmin.right = 200;
	m_rtAdmin.bottom = windowHeight - 40;

	m_stLogo.GetWindowRect(rtTemp);
	m_rtLogo.left = windowWidth - rtTemp.Width() -10;
	m_rtLogo.right = m_rtLogo.left + rtTemp.Width();
	m_rtLogo.bottom = m_rtAdmin.bottom;
	m_rtLogo.top = m_rtLogo.bottom - rtTemp.Height();
	

	m_btnOK.GetWindowRect(rtTemp);
	m_rtOK.left = (windowWidth / 2) - rtTemp.Width() - 10;
	m_rtOK.top = m_rtLoginPwdTitle.bottom + 20;
	m_rtOK.right = (windowWidth / 2) - 10;
	m_rtOK.bottom = m_rtOK.top + rtTemp.Height();

	m_rtCancel.left = (windowWidth / 2) + 10;
	m_rtCancel.top = m_rtOK.top;
	m_rtCancel.right = m_rtCancel.left + rtTemp.Width();
	m_rtCancel.bottom = m_rtCancel.top + rtTemp.Height();

	//m_stLoginBack.GetWindowRect(rtTemp);
	//m_rtLoginBack.left = 0;
	//m_rtLoginBack.top = 0;
	//m_rtLoginBack.right    = rtTemp.Width() -0;
	//m_rtLoginBack.bottom = rtTemp.Height() -0;


	m_stLoginId.MoveWindow(m_rtLoginIdTitle);
	m_edLoginId.MoveWindow(m_rtLoginId);

	m_stLoginPwd.MoveWindow(m_rtLoginPwdTitle);
	m_edLoginPwd.MoveWindow(m_rtLoginPwd);
	
	m_btnAdmin.MoveWindow(m_rtAdmin);
	m_btnOK.MoveWindow(m_rtOK);
	m_btnCancel.MoveWindow(m_rtCancel);

	m_stLogo.MoveWindow(m_rtLogo);
	//m_stLoginBack.MoveWindow(m_rtLoginBack);

	ShowWindow(SW_MAXIMIZE);
	ShowWindow(SW_SHOW);
	
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CLoginDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strUserID, strPwd;
	
	m_edLoginId.GetWindowTextW(strUserID);
	m_edLoginPwd.GetWindowTextW(strPwd);

	if (pFBM->CheckLogin(strUserID, strPwd) == TRUE)
	{
		pBox->GetSystemProfile()->m_strLastLoginID = strUserID;
		pBox->m_strUserID = strUserID;

		
		if (pFBM->GetUsers(L"") == TRUE)
		{
			for (int i = 0; i < pFBM->m_vUser.size(); i++)
			{
				if (strUserID == pFBM->m_vUser[i].m_strUserID)
				{
					pBox->m_strUserName = pFBM->m_vUser[i].m_strFullName;
					break;
				}
			}
		}
	}
	else
	{
		return;
		//return CDialogEx::OnCancel();
	}
	CDialogEx::OnOK();
}


void CLoginDlg::OnBtnAdmin()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	CAdminSettingDlg dlg;
	dlg.DoModal();
}

//
//void CLoginDlg::OnBtnLicense()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//}

int CLoginDlg::load_bmp(CString strFilePath, imgdes *image)
{
	BITMAPINFOHEADER bminfo;
	int rcode, bppixel;

	// Get info on the file we're to load 
	rcode = bmpinfo(strFilePath, &bminfo);
	if (rcode != NO_ERROR)
	{
		// Fill structure 
		AfxMessageBox(L"Error in reading file", 0, MB_OK);
		return(rcode);
	}
	bppixel = bminfo.biBitCount;

	// Allocate space for an image 
	rcode = allocimage(image, (int)bminfo.biWidth, (int)bminfo.biHeight, bppixel);
	if (rcode != NO_ERROR)
	{
		AfxMessageBox(L"Not enough memory to load file", 0, MB_OK);
		return(rcode);
	}

	// Load image 
	rcode = loadbmp(strFilePath, image);

	if (rcode != NO_ERROR) // Free image on error
		freeimage(image);

	//	m_bLoadBMP = TRUE;
	//	Invalidate();
	return(rcode);
}

int CLoginDlg::load_jpg(CString strFilePath, imgdes *image)
{
	JpegData jdat;
	int rcode;

	// Get info on the file we're to load 
	rcode = jpeginfo(strFilePath, &jdat);
	if (rcode != NO_ERROR) { // Fill structure 
		AfxMessageBox(L"Error in reading file", 0, MB_OK);
		return(rcode);
	}

	// Allocate space for an image
	rcode = allocimage(image, (int)jdat.width, (int)jdat.length, jdat.vbitcount);
	if (rcode != NO_ERROR) {
		AfxMessageBox(L"Not enough memory to load file", 0, MB_OK);
		return(rcode);
	}

	// Load image 
	rcode = loadjpg(strFilePath, image);
	if (rcode != NO_ERROR) {
		freeimage(image); // Free image on error
		AfxMessageBox(L"Could not load file", 0, MB_OK);
	}
	return(rcode);
}

void CLoginDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: Add your message handler code here
					   // Do not call CDialogEx::OnPaint() for painting messages
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CRect rtClient;
	GetClientRect(&rtClient);

	CBrush brush, *poldbrush;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rtClient);
	dc.SelectObject(poldbrush);

	SetStretchBltMode(dc.GetSafeHdc(), HALFTONE);
	SetBrushOrgEx(dc.GetSafeHdc(), 0, 0, NULL);
	//pDC->StretchDIBits(
	//);
	//StretchDIBits(
	//	dc.GetSafeHdc(),
	//	rtClient.left,
	//	rtClient.top,
	//	m_pImageDes->endx,//rtClient.Width(), //m_pUniImage->GetImageDes()->endx,
	//	m_pImageDes->endy,//rtClient.Height(), //m_pUniImage->GetImageDes()->endy,
	//	0,
	//	0,
	//	m_pImageDes->endx,
	//	m_pImageDes->endy,
	//	m_pImageDes->ibuff,
	//	(BITMAPINFO*)m_pImageDes->bmh,
	//	DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

	StretchDIBits(
		dc.GetSafeHdc(),
		rtClient.left,
		rtClient.top,
		rtClient.Width(),
		rtClient.Height(),
		0,
		0,
		m_pImageDesBack->endx,
		m_pImageDesBack->endy,
		m_pImageDesBack->ibuff,
		(BITMAPINFO*)m_pImageDesBack->bmh,
		DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

	StretchDIBits(
		dc.GetSafeHdc(),
		m_rtTitle.left,
		m_rtTitle.top,
		m_rtTitle.Width(),
		m_rtTitle.Height(),
		0,
		0,
		m_pImageDes->endx,
		m_pImageDes->endy,
		m_pImageDes->ibuff,
		(BITMAPINFO*)m_pImageDes->bmh,
		DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS
	
	if (pBox->GetLicenseType() == L"DEMO")
	{
		CRect rtDemo;
		CBrush brush, *poldbrush = NULL, brushTitle;
		rtDemo.SetRect(rtClient.left, rtClient.top+10, rtClient.right, rtClient.top + 60);
		
		brush.CreateSolidBrush(RGB(0, 0, 0));
		poldbrush = dc.SelectObject(&brush);
		dc.Rectangle(&rtDemo);
		dc.SelectObject(poldbrush);
		dc.SetBkColor(RGB(0, 0, 0));
		dc.SetTextColor(RGB(255, 255, 255));
		dc.DrawText(L"DEMO LICENSE IS USED FOR OPERATION. PLEASE CHANGE LICENSE AS REGULAR LICENSE FOR BUSINESS PURPOSE", rtDemo, DT_CENTER | DT_VCENTER| DT_WORDBREAK);
	}

}


HBRUSH CLoginDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	switch (nCtlColor)
	{
		case CTLCOLOR_EDIT:
		case CTLCOLOR_BTN:
		case CTLCOLOR_STATIC:
		{

			pDC->SetBkColor(RGB(255, 255, 255));
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}
