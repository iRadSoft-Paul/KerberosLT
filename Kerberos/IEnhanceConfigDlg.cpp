// IEnhanceConfigDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "IEnhanceConfigDlg.h"
#include "afxdialogex.h"


// CIEnhanceConfigDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CIEnhanceConfigDlg, CDialogEx)

CIEnhanceConfigDlg::CIEnhanceConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ENHANCE_CONFIG, pParent)
{

}

CIEnhanceConfigDlg::~CIEnhanceConfigDlg()
{
}

void CIEnhanceConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_ENHANCE_DEFAULT, m_cbEnhanceDefault);
	DDX_Control(pDX, IDC_CB_ENHANCE_1ST, m_cbEnhance1st);
	DDX_Control(pDX, IDC_CB_ENHANCE_2ND, m_cbEnhance2nd);
	DDX_Control(pDX, IDC_CB_ENHANCE_3RD, m_cbEnhance3rd);
}


BEGIN_MESSAGE_MAP(CIEnhanceConfigDlg, CDialogEx)
END_MESSAGE_MAP()


// CIEnhanceConfigDlg 메시지 처리기입니다.
