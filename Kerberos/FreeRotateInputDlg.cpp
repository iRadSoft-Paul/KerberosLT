// FreeRotateInputDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "FreeRotateInputDlg.h"
#include "afxdialogex.h"


// CFreeRotateInputDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CFreeRotateInputDlg, CDialogEx)

CFreeRotateInputDlg::CFreeRotateInputDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ROTATE_FREE, pParent)
{

}

CFreeRotateInputDlg::~CFreeRotateInputDlg()
{
}

void CFreeRotateInputDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_FREE_ROTATE, m_edFreeRotateInput);
}


BEGIN_MESSAGE_MAP(CFreeRotateInputDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CFreeRotateInputDlg 메시지 처리기입니다.


HBRUSH CFreeRotateInputDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CFreeRotateInputDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
}


BOOL CFreeRotateInputDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CFreeRotateInputDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CString strText;

	m_edFreeRotateInput.GetWindowTextW(strText);

	m_nDegree = _tstoi(strText);

	if (m_nDegree >= -360 && m_nDegree <= 360)
	{
		m_nDegree;
	}
	else
	{
		m_nDegree = 0;
		AfxMessageBox(L"Please check the value to rotate.");
	}
	
	CDialogEx::OnOK();
}
