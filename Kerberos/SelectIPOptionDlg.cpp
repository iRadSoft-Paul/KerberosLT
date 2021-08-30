// SelectIPOptionDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "SelectIPOptionDlg.h"
#include "afxdialogex.h"


// CSelectIPOptionDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSelectIPOptionDlg, CDialogEx)

CSelectIPOptionDlg::CSelectIPOptionDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_IP_SETTING_RANGE, pParent)
	, m_Radio(0)
{
	
}

CSelectIPOptionDlg::~CSelectIPOptionDlg()
{
}

void CSelectIPOptionDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_Radio);
}


BEGIN_MESSAGE_MAP(CSelectIPOptionDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CSelectIPOptionDlg::OnOk)
END_MESSAGE_MAP()


// CSelectIPOptionDlg 메시지 처리기입니다.


void CSelectIPOptionDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	UpdateData(TRUE);

	CDialogEx::OnOK();
}
