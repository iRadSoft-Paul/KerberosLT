// RegisterIPDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "RegisterIPDlg.h"
#include "afxdialogex.h"


// CRegisterIPDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CRegisterIPDlg, CDialogEx)

CRegisterIPDlg::CRegisterIPDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_REGISTER_IP, pParent)
{

}

CRegisterIPDlg::~CRegisterIPDlg()
{
}

void CRegisterIPDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_REGISTER_ALIAS, m_edRegisterAlias);
}


BEGIN_MESSAGE_MAP(CRegisterIPDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CRegisterIPDlg::OnBtnOk)
END_MESSAGE_MAP()


// CRegisterIPDlg 메시지 처리기입니다.


void CRegisterIPDlg::OnBtnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	m_edRegisterAlias.GetWindowTextW(m_strAlias);

	CDialogEx::OnOK();
}
