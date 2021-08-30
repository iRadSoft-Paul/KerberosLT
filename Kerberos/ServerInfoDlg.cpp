// ServerInfoDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ServerInfoDlg.h"
#include "afxdialogex.h"


// CServerInfoDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CServerInfoDlg, CDialogEx)

CServerInfoDlg::CServerInfoDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SERVER_INFO, pParent)
{
	m_bDefaultWls = FALSE;
	m_bDefaultDICOMSend = FALSE;
	m_bEditDlg = FALSE;
}

CServerInfoDlg::~CServerInfoDlg()
{
}

void CServerInfoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFG_SERVER_IPADDR, m_cfgIPAddr);
	DDX_Control(pDX, IDC_CFG_AET_ED, m_cfgAET);
	DDX_Control(pDX, IDC_CFG_PORTNO, m_cfgPortNo);
	DDX_Control(pDX, IDC_CK_DEFAULT_WLS, m_ckDefaultWls);
	DDX_Control(pDX, IDC_CK_DEFAULT_DICOM_SEND, m_ckDefaultDICOMSend);
}


BEGIN_MESSAGE_MAP(CServerInfoDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CServerInfoDlg::OnBtnOk)
	ON_BN_CLICKED(IDC_CK_DEFAULT_WLS, &CServerInfoDlg::OnCkDefaultWls)
	ON_BN_CLICKED(IDC_CK_DEFAULT_DICOM_SEND, &CServerInfoDlg::OnCkDefaultDicomSend)
END_MESSAGE_MAP()


// CServerInfoDlg 메시지 처리기입니다.


void CServerInfoDlg::OnBtnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	BYTE byteIPAddr[4];

	m_strIPAddr.Empty();
	m_strAETitle.Empty();
	m_strPortNo.Empty();

	m_cfgIPAddr.GetAddress(byteIPAddr[0], byteIPAddr[1], byteIPAddr[2], byteIPAddr[3]);
	m_strIPAddr.Format(L"%d.%d.%d.%d", byteIPAddr[0], byteIPAddr[1], byteIPAddr[2], byteIPAddr[3]);
	m_cfgAET.GetWindowTextW(m_strAETitle);
	m_cfgPortNo.GetWindowTextW(m_strPortNo);
	if (m_ckDefaultWls.GetCheck() == BST_CHECKED)
	{
		m_bDefaultWls = TRUE;
	}
	if (m_ckDefaultDICOMSend.GetCheck() == BST_CHECKED)
	{
		m_bDefaultDICOMSend = TRUE;
	}
	CDialogEx::OnOK();
}


void CServerInfoDlg::OnCkDefaultWls()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ckDefaultDICOMSend.SetCheck(BST_UNCHECKED);
}


void CServerInfoDlg::OnCkDefaultDicomSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	m_ckDefaultWls.SetCheck(BST_UNCHECKED);
}


BOOL CServerInfoDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	if (m_bEditDlg == TRUE)
	{
		SetWindowText(L"Edit Server Information");
	}
	m_cfgAET.SetWindowTextW(m_strAETitle);
	m_cfgPortNo.SetWindowTextW(m_strPortNo);
	m_cfgIPAddr.SetWindowTextW(m_strIPAddr);

	if (m_bDefaultWls == TRUE)
		m_ckDefaultWls.SetCheck(BST_CHECKED);
	else
		m_ckDefaultWls.SetCheck(BST_UNCHECKED);

	if (m_bDefaultDICOMSend == TRUE)
		m_ckDefaultDICOMSend.SetCheck(BST_CHECKED);
	else
		m_ckDefaultDICOMSend.SetCheck(BST_UNCHECKED);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
