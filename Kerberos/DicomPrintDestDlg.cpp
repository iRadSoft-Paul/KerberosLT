// DicomPrintDestDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DicomPrintDestDlg.h"
#include "afxdialogex.h"


// CDicomPrintDestDlg dialog

IMPLEMENT_DYNAMIC(CDicomPrintDestDlg, CDialogEx)

CDicomPrintDestDlg::CDicomPrintDestDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDicomPrintDestDlg::IDD, pParent)
{

}

CDicomPrintDestDlg::~CDicomPrintDestDlg()
{
}

void CDicomPrintDestDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_AE_TITLE, m_edAETitle);
	DDX_Control(pDX, IDC_ED_HOSTNAME, m_edHostname);
	DDX_Control(pDX, IDC_ED_PORT_NO, m_edPortNo);
}


BEGIN_MESSAGE_MAP(CDicomPrintDestDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CDicomPrintDestDlg::OnBtnOk)
END_MESSAGE_MAP()


// CDicomPrintDestDlg message handlers


void CDicomPrintDestDlg::OnBtnOk()
{
	// TODO: Add your control notification handler code here
	
	m_edAETitle.GetWindowTextW(m_strAETitle);
	m_edHostname.GetWindowTextW(m_strHostname);
	m_edPortNo.GetWindowTextW(m_strPortNo);

	CDialogEx::OnOK();
}


BOOL CDicomPrintDestDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}


void CDicomPrintDestDlg::OnOK()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnOK();
}


void CDicomPrintDestDlg::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnCancel();
}
