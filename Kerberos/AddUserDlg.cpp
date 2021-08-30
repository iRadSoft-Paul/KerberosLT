// AddUserDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AddUserDlg.h"
#include "afxdialogex.h"


// CAddUserDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddUserDlg, CDialogEx)

CAddUserDlg::CAddUserDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADD_USER, pParent)
{

}

CAddUserDlg::~CAddUserDlg()
{
}

void CAddUserDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_USER_ID, m_edUserID);
	DDX_Control(pDX, IDC_ED_USER_PWD, m_edUserPwd);
	DDX_Control(pDX, IDC_ED_USER_NAME, m_edUserName);
}


BEGIN_MESSAGE_MAP(CAddUserDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAddUserDlg::OnOk)
END_MESSAGE_MAP()


// CAddUserDlg 메시지 처리기입니다.


void CAddUserDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	m_edUserID.GetWindowTextW(m_strUserID);
	m_edUserPwd.GetWindowTextW(m_strUserPwd);
	m_edUserName.GetWindowTextW(m_strUserName);

	CDialogEx::OnOK();
}


BOOL CAddUserDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	
	m_edUserID.SetWindowTextW(m_strUserID);
	m_edUserPwd.SetWindowTextW(m_strUserPwd);
	m_edUserName.SetWindowTextW(m_strUserName);

	if (m_strUserID == L"admin")
	{
		m_edUserID.EnableWindow(FALSE);
		m_edUserName.EnableWindow(FALSE);
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}




