// AdminLoginDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AdminLoginDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UniFBManager.h"


// CAdminLoginDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAdminLoginDlg, CDialogEx)

CAdminLoginDlg::CAdminLoginDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_LOGIN_ADMIN, pParent)
{

}

CAdminLoginDlg::~CAdminLoginDlg()
{
}

void CAdminLoginDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_ADMIN_PWD, m_edAdminPwd);
	DDX_Control(pDX, IDC_ED_ADMIN_PWD_CUR, m_edAdminPwdCur);
}


BEGIN_MESSAGE_MAP(CAdminLoginDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAdminLoginDlg::OnOk)
END_MESSAGE_MAP()


// CAdminLoginDlg 메시지 처리기입니다.


void CAdminLoginDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strPwd, strPwdCur;
	m_edAdminPwd.GetWindowTextW(strPwd);
	m_edAdminPwdCur.GetWindowTextW(strPwdCur);
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	if (pFBM->CheckLogin(L"admin", strPwdCur) == TRUE)
	{
		if (pFBM->UpdateUserPassword(L"admin", strPwd) == TRUE)
		{
			AfxMessageBox(L"Password Update Successful");
		}
		else
		{
			AfxMessageBox(L"Fail to update password");
		}
	}
	else
	{
		AfxMessageBox(L"Current Password is wrong. Please check Password again.");
	}
	CDialogEx::OnOK();
}
