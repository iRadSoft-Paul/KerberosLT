// GeneralProgress.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "GeneralProgress.h"
#include "afxdialogex.h"
#include "definition.h"

// CGeneralProgress 대화 상자입니다.

IMPLEMENT_DYNAMIC(CGeneralProgress, CDialogEx)

CGeneralProgress::CGeneralProgress(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_GENERAL_PROG, pParent)
{

}

CGeneralProgress::~CGeneralProgress()
{
}

void CGeneralProgress::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ST_PROG_STATUS, m_stProgStatus);
	DDX_Control(pDX, IDC_PROG, m_prog);
}


BEGIN_MESSAGE_MAP(CGeneralProgress, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_CREATE()
END_MESSAGE_MAP()


// CGeneralProgress 메시지 처리기입니다.
void CGeneralProgress::SetCaption(CString strCaption)
{
	this->SetCaption(strCaption);
}

void CGeneralProgress::SetStatus(CString strStatus)
{
	m_stProgStatus.SetWindowTextW(strStatus);
}

void CGeneralProgress::SetPos(int nPos)
{
	m_prog.SetPos(nPos);
}

void CGeneralProgress::SetRange(int nStart, int nEnd)
{
	m_prog.SetRange(nStart, nEnd);
}

HBRUSH CGeneralProgress::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CGeneralProgress::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	pen.CreatePen(PS_SOLID, 4, DEFAULT_BK_COL_LIGHT);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	dc.Rectangle(&rt);

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


BOOL CGeneralProgress::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	//OnPaint();
	//Invalidate();
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


int CGeneralProgress::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CDialogEx::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	//Invalidate();
	return 0;
}
