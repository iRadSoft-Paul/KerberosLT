// ChangeSeriesLayoutDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ChangeSeriesLayoutDlg.h"
#include "afxdialogex.h"


// CChangeSeriesLayoutDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CChangeSeriesLayoutDlg, CDialogEx)

CChangeSeriesLayoutDlg::CChangeSeriesLayoutDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CHANGE_SERIES_LAYOUT, pParent)
{
	m_nRow = 1, m_nCol = 1;
}

CChangeSeriesLayoutDlg::~CChangeSeriesLayoutDlg()
{
}

void CChangeSeriesLayoutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_CHANGE_SLAYOUT_COL, m_cbChangeSeriesLayoutCol);
	DDX_Control(pDX, IDC_CB_CHANGE_SLAYOUT_ROW, m_cbChangeSeriesLayoutRow);
}


BEGIN_MESSAGE_MAP(CChangeSeriesLayoutDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CChangeSeriesLayoutDlg::OnOk)
END_MESSAGE_MAP()


// CChangeSeriesLayoutDlg 메시지 처리기입니다.


void CChangeSeriesLayoutDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	m_nCol = m_cbChangeSeriesLayoutCol.GetCurSel();
	
	m_nRow = m_cbChangeSeriesLayoutRow.GetCurSel();

	CDialogEx::OnOK();
}


BOOL CChangeSeriesLayoutDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_cbChangeSeriesLayoutCol.AddString(L"Nothing");
	m_cbChangeSeriesLayoutCol.AddString(L"1");
	m_cbChangeSeriesLayoutCol.AddString(L"2");
	m_cbChangeSeriesLayoutCol.AddString(L"3");

	m_cbChangeSeriesLayoutRow.AddString(L"Nothing");
	m_cbChangeSeriesLayoutRow.AddString(L"1");
	m_cbChangeSeriesLayoutRow.AddString(L"2");
	m_cbChangeSeriesLayoutRow.AddString(L"3");

	m_cbChangeSeriesLayoutCol.SetCurSel(m_nCol);
	m_cbChangeSeriesLayoutRow.SetCurSel(m_nRow);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
