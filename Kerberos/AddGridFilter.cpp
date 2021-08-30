// AddGridFilter.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AddGridFilter.h"
#include "afxdialogex.h"


// CAddGridFilter 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddGridFilter, CDialogEx)

CAddGridFilter::CAddGridFilter(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADD_GRID_FILTER, pParent)
{

}

CAddGridFilter::~CAddGridFilter()
{
}

void CAddGridFilter::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_GRID_ALIAS, m_edGridAlias);
	DDX_Control(pDX, IDC_ED_GRID_POS_X, m_edGridPosX);
	DDX_Control(pDX, IDC_ED_GRID_POS_Y, m_edGridPosY);
	DDX_Control(pDX, IDC_ED_GRID_RADIUS, m_edGridRadius);
}


BEGIN_MESSAGE_MAP(CAddGridFilter, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAddGridFilter::OnOk)
END_MESSAGE_MAP()


// CAddGridFilter 메시지 처리기입니다.


void CAddGridFilter::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	m_edGridAlias.GetWindowTextW(m_strAlias);
	m_edGridPosX.GetWindowTextW(m_strPosX);
	m_edGridPosY.GetWindowTextW(m_strPosY);
	m_edGridRadius.GetWindowTextW(m_strRadius);

	CDialogEx::OnOK();
}


BOOL CAddGridFilter::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_edGridAlias.SetWindowTextW(m_strAlias);
	m_edGridPosX.SetWindowTextW(m_strPosX);
	m_edGridPosY.SetWindowTextW(m_strPosY);
	m_edGridRadius.SetWindowTextW(m_strRadius);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
