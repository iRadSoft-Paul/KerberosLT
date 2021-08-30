// ConfigWorklistDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigWorklistDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
// CConfigWorklistDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigWorklistDlg, CDialogEx)

CConfigWorklistDlg::CConfigWorklistDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_WORKLIST, pParent)
{
	m_nFontHeight = 18;
	m_strFontName = L"Tahoma";
	//m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CConfigWorklistDlg::~CConfigWorklistDlg()
{
}

void CConfigWorklistDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFG_UNIWLS_FONT, m_cbUniWorklistFont);
	DDX_Control(pDX, IDC_CFG_MWL_FONT, m_cbMWLFont);
	DDX_Control(pDX, IDC_CFG_EDIT_FONT, m_cbEditFont);
	DDX_Control(pDX, IDC_CFG_UNIWLS_FONT_SIZE, m_cbUniWorklistFontSize);
	DDX_Control(pDX, IDC_CFG_MWL_FONT_SIZE, m_cbMWLFontSize);
	DDX_Control(pDX, IDC_CFG_EDIT_FONT_SIZE, m_cbEditFontSize);
	DDX_Control(pDX, IDC_CFG_SEARCH_LIMIT, m_cbSearchLimit);
	DDX_Control(pDX, IDC_CFG_SEARCH_LEVEL, m_cbDefaultSearchLevel);
	DDX_Control(pDX, IDC_CFG_SEARCH_DURATION, m_cbDefaultSearchDuration);
	DDX_Control(pDX, IDC_CFG_AUTO_REF_UNIWLS, m_cbUniWlsAutoRefresh);
	DDX_Control(pDX, IDC_CFG_AUTO_REF_MWL, m_cbMWLAutoRefresh);
	DDX_Control(pDX, IDC_CFG_CLOSE_WORKLIST_CK, m_ckCloseWorklist);
	//  DDX_Control(pDX, IDC_CFG_EDIT_HGRID, m_edEditHGrid);
	//  DDX_Control(pDX, IDC_CFG_EDIT_HGRID, m_cfgEditHGrid);
	//  DDX_Control(pDX, IDC_CFG_EDIT_ROW_HEIGHT, m_cfgEditRawHeight);
	//  DDX_Control(pDX, IDC_CFG_EDIT_VGRID, m_cfgEditVGrid);
	DDX_Control(pDX, IDC_CFG_EDIT_HGRID, m_cbEditHGrid);
	DDX_Control(pDX, IDC_CFG_EDIT_ROW_HEIGHT, m_edEditRowHeight);
	DDX_Control(pDX, IDC_CFG_EDIT_VGRID, m_cbEditVGrid);
	//  DDX_Control(pDX, IDC_CFG_MWL_HGRID, m_cbMWLHGRID);
	DDX_Control(pDX, IDC_CFG_MWL_ROW_HEIGHT, m_edMWLRowHeight);
	DDX_Control(pDX, IDC_CFG_MWL_HGRID, m_cbMWLHGrid);
	DDX_Control(pDX, IDC_CFG_MWL_VGRID, m_cbMWLVGrid);
	//  DDX_Control(pDX, IDC_CFG_UNIWLS_HGRID, m_cbUniWorksHGrid);
	DDX_Control(pDX, IDC_CFG_UNIWLS_HGRID, m_cbUniWorklistHGrid);
	DDX_Control(pDX, IDC_CFG_UNIWLS_ROW_HEIGHT, m_edUniWorklistRowHeight);
	DDX_Control(pDX, IDC_CFG_UNIWLS_VGRID, m_cbUniWorklistVGrid);
	DDX_Control(pDX, IDC_CFG_WLS_DEFAULT, m_cfgWlsDefault);
	DDX_Control(pDX, IDC_CFG_BLOCK_REGISTER_MWL, m_ckBlockRegisterMWL);
}


BEGIN_MESSAGE_MAP(CConfigWorklistDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CConfigWorklistDlg 메시지 처리기입니다.
void CConfigWorklistDlg::Set()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strFont, strSize;		int nIndex = 0;

	nIndex = m_cfgWlsDefault.GetCurSel(); 
	pBox->m_pUserProfile->m_WD.m_nDefaultWorklist = nIndex;

	nIndex = m_cbUniWorklistFont.GetCurSel();
	m_cbUniWorklistFont.GetLBText(nIndex, strFont);
	pBox->m_pUserProfile->m_WD.m_strWorklistFont = strFont;

	nIndex = m_cbMWLFont.GetCurSel();
	m_cbMWLFont.GetLBText(nIndex, strFont);
	pBox->m_pUserProfile->m_WD.m_strMWLFont = strFont;

	nIndex = m_cbEditFont.GetCurSel();
	m_cbEditFont.GetLBText(nIndex, strFont);
	pBox->m_pUserProfile->m_WD.m_strEditFont = strFont;

	nIndex = m_cbUniWorklistFontSize.GetCurSel();
	m_cbUniWorklistFontSize.GetLBText(nIndex, strSize);
	pBox->m_pUserProfile->m_WD.m_nWorklistFontSize = _tstoi(strSize);

	nIndex = m_cbMWLFontSize.GetCurSel();
	m_cbMWLFontSize.GetLBText(nIndex, strSize);
	pBox->m_pUserProfile->m_WD.m_nMWLFontSize = _tstoi(strSize);

	nIndex = m_cbEditFontSize.GetCurSel();
	m_cbEditFontSize.GetLBText(nIndex, strSize);
	pBox->m_pUserProfile->m_WD.m_nEditFontSize = _tstoi(strSize);

	if (m_ckCloseWorklist.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_WD.m_bCloseWlsWhenOpen = TRUE;
	}
	else
		pBox->m_pUserProfile->m_WD.m_bCloseWlsWhenOpen = FALSE;

	nIndex = m_cbSearchLimit.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nSearchLimit = nIndex;

	nIndex = m_cbDefaultSearchLevel.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nSearchLevel = nIndex;

	nIndex = m_cbDefaultSearchDuration.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nSearchDuration = nIndex;

	CString strRowHeight;
	m_edUniWorklistRowHeight.GetWindowTextW(strRowHeight);
	pBox->m_pUserProfile->m_WD.m_nDefaultRawHeight = _tstoi(strRowHeight);

	m_edMWLRowHeight.GetWindowTextW(strRowHeight);
	pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightMWL = _tstoi(strRowHeight);

	m_edEditRowHeight.GetWindowTextW(strRowHeight);
	pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightEdit = _tstoi(strRowHeight);

	pBox->m_pUserProfile->m_WD.m_nGridStyleV = m_cbUniWorklistVGrid.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nGridStyleVMWL = m_cbMWLVGrid.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nGridStyleVEdit = m_cbEditVGrid.GetCurSel();
	
	pBox->m_pUserProfile->m_WD.m_nGridStyleH = m_cbUniWorklistHGrid.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nGridStyleHMWL = m_cbMWLHGrid.GetCurSel();
	pBox->m_pUserProfile->m_WD.m_nGridStyleHEdit = m_cbEditHGrid.GetCurSel();

	if (m_ckBlockRegisterMWL.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_WD.m_bBlockRegisterMWL = TRUE;
	}
	else
		pBox->m_pUserProfile->m_WD.m_bBlockRegisterMWL = FALSE;
}

void CConfigWorklistDlg::OnPaint()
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

	pen.DeleteObject();

	pen.CreatePen(PS_SOLID, 4, DEFAULT_WHITE);
	poldpen = dc.SelectObject(&pen);
	dc.MoveTo(rt.left, rt.top);
	dc.LineTo(rt.right, rt.top);
	dc.SelectObject(poldpen);
}


BOOL CConfigWorklistDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	m_cfgWlsDefault.ModifyStyle(0, WS_CHILD);
	m_cfgWlsDefault.SetParent(this);
	m_cfgWlsDefault.AddString(L"UniWorklist");
	m_cfgWlsDefault.AddString(L"MWL");
	m_cfgWlsDefault.AddString(L"New Patient");
	m_cfgWlsDefault.SetCurSel(pBox->m_pUserProfile->m_WD.m_nDefaultWorklist);

	m_cbUniWorklistFont.ModifyStyle(0, WS_CHILD);
	m_cbMWLFont.ModifyStyle(0, WS_CHILD);
	m_cbEditFont.ModifyStyle(0, WS_CHILD);

	m_cbUniWorklistFontSize.ModifyStyle(0, WS_CHILD);
	m_cbMWLFontSize.ModifyStyle(0, WS_CHILD);
	m_cbEditFontSize.ModifyStyle(0, WS_CHILD);

	m_cbUniWorklistFont.SetParent(this);
	m_cbMWLFont.SetParent(this);
	m_cbEditFont.SetParent(this);

	m_cbUniWorklistFontSize.SetParent(this);
	m_cbMWLFontSize.SetParent(this);
	m_cbEditFontSize.SetParent(this);

	m_cbUniWorklistFont.InitControl(pBox->m_pUserProfile->m_WD.m_strWorklistFont, 285);
	m_cbMWLFont.InitControl(pBox->m_pUserProfile->m_WD.m_strMWLFont, 285);
	m_cbEditFont.InitControl(pBox->m_pUserProfile->m_WD.m_strEditFont, 285);
	
	CString strSize;
	int nSel = 0;
	for (int i = 16; i < 40; i++)
	{
		strSize.Format(L"%d", i);
		m_cbUniWorklistFontSize.AddString(strSize);
		if (i == pBox->m_pUserProfile->m_WD.m_nWorklistFontSize) nSel = i - 16;
	}
	m_cbUniWorklistFontSize.SetCurSel(nSel);

	nSel = 0;
	for (int i = 16; i < 40; i++)
	{
		strSize.Format(L"%d", i);
		m_cbMWLFontSize.AddString(strSize);
		if (i == pBox->m_pUserProfile->m_WD.m_nMWLFontSize) nSel = i - 16;
	}
	m_cbMWLFontSize.SetCurSel(nSel);

	nSel = 0;
	for (int i = 16; i < 40; i++)
	{
		strSize.Format(L"%d", i);
		m_cbEditFontSize.AddString(strSize);
		if (i == pBox->m_pUserProfile->m_WD.m_nEditFontSize) nSel = i - 16;
	}
	m_cbEditFontSize.SetCurSel(nSel);

	if (pBox->m_pUserProfile->m_WD.m_bCloseWlsWhenOpen == TRUE)
	{
		m_ckCloseWorklist.SetCheck(BST_CHECKED);
	}
	else
		m_ckCloseWorklist.SetCheck(BST_UNCHECKED);

	m_cbSearchLimit.AddString(L"Full Search");
	m_cbSearchLimit.AddString(L"100 Exams");
	m_cbSearchLimit.AddString(L"200 Exams");
	m_cbSearchLimit.AddString(L"300 Exams");
	m_cbSearchLimit.AddString(L"400 Exams");
	m_cbSearchLimit.AddString(L"500 Exams");
	m_cbSearchLimit.SetCurSel(pBox->m_pUserProfile->m_WD.m_nSearchLimit);

	m_cbDefaultSearchLevel.AddString(L"All");
	m_cbDefaultSearchLevel.AddString(L"MWL");
	m_cbDefaultSearchLevel.AddString(L"EXAM");
	m_cbDefaultSearchLevel.AddString(L"SENT");
	m_cbDefaultSearchLevel.AddString(L"SENT FAIL");
	m_cbDefaultSearchLevel.SetCurSel(pBox->m_pUserProfile->m_WD.m_nSearchLevel);

	m_cbDefaultSearchDuration.AddString(L"Full Search");
	m_cbDefaultSearchDuration.AddString(L"1 Day");
	m_cbDefaultSearchDuration.AddString(L"3 Days");
	m_cbDefaultSearchDuration.AddString(L"1 Week");
	m_cbDefaultSearchDuration.SetCurSel(pBox->m_pUserProfile->m_WD.m_nSearchDuration);

	m_cbUniWlsAutoRefresh.AddString(L"Manual");
	m_cbUniWlsAutoRefresh.AddString(L"30 sec");
	m_cbUniWlsAutoRefresh.AddString(L"1 min");
	m_cbUniWlsAutoRefresh.AddString(L"3 min");
	m_cbUniWlsAutoRefresh.AddString(L"5 min");
	m_cbUniWlsAutoRefresh.AddString(L"10 min");
	m_cbUniWlsAutoRefresh.SetCurSel(pBox->m_pUserProfile->m_WD.m_nUniWlsAutoRefresh);
	m_cbMWLAutoRefresh.AddString(L"Manual");
	m_cbMWLAutoRefresh.AddString(L"30 sec");
	m_cbMWLAutoRefresh.AddString(L"1 min");
	m_cbMWLAutoRefresh.AddString(L"3 min");
	m_cbMWLAutoRefresh.AddString(L"5 min");
	m_cbMWLAutoRefresh.AddString(L"10 min");
	m_cbMWLAutoRefresh.SetCurSel(pBox->m_pUserProfile->m_WD.m_nMWLAutoRefresh);

	m_cbUniWlsAutoRefresh.ShowWindow(SW_HIDE);
	m_cbMWLAutoRefresh.ShowWindow(SW_HIDE);

	CString strRowHeight;
	
	strRowHeight.Format(L"%d", pBox->m_pUserProfile->m_WD.m_nDefaultRawHeight);
	m_edUniWorklistRowHeight.SetWindowTextW(strRowHeight);

	strRowHeight.Format(L"%d", pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightMWL);
	m_edMWLRowHeight.SetWindowTextW(strRowHeight);

	strRowHeight.Format(L"%d", pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightEdit);
	m_edEditRowHeight.SetWindowTextW(strRowHeight);

	m_cbUniWorklistVGrid.AddString(L"No Lines");
	m_cbUniWorklistVGrid.AddString(L"Small Dots");
	m_cbUniWorklistVGrid.AddString(L"Large Dots");
	m_cbUniWorklistVGrid.AddString(L"Dashes");
	m_cbUniWorklistVGrid.AddString(L"Solid");
	m_cbUniWorklistVGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleV);

	m_cbMWLVGrid.AddString(L"No Lines");
	m_cbMWLVGrid.AddString(L"Small Dots");
	m_cbMWLVGrid.AddString(L"Large Dots");
	m_cbMWLVGrid.AddString(L"Dashes");
	m_cbMWLVGrid.AddString(L"Solid");
	m_cbMWLVGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleVMWL);

	m_cbEditVGrid.AddString(L"No Lines");
	m_cbEditVGrid.AddString(L"Small Dots");
	m_cbEditVGrid.AddString(L"Large Dots");
	m_cbEditVGrid.AddString(L"Dashes");
	m_cbEditVGrid.AddString(L"Solid");
	m_cbEditVGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleVEdit);

	m_cbUniWorklistHGrid.AddString(L"No Lines");
	m_cbUniWorklistHGrid.AddString(L"Small Dots");
	m_cbUniWorklistHGrid.AddString(L"Large Dots");
	m_cbUniWorklistHGrid.AddString(L"Dashes");
	m_cbUniWorklistHGrid.AddString(L"Solid");
	m_cbUniWorklistHGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleH);

	m_cbMWLHGrid.AddString(L"No Lines");
	m_cbMWLHGrid.AddString(L"Small Dots");
	m_cbMWLHGrid.AddString(L"Large Dots");
	m_cbMWLHGrid.AddString(L"Dashes");
	m_cbMWLHGrid.AddString(L"Solid");
	m_cbMWLHGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleHMWL);

	m_cbEditHGrid.AddString(L"No Lines");
	m_cbEditHGrid.AddString(L"Small Dots");
	m_cbEditHGrid.AddString(L"Large Dots");
	m_cbEditHGrid.AddString(L"Dashes");
	m_cbEditHGrid.AddString(L"Solid");
	m_cbEditHGrid.SetCurSel(pBox->m_pUserProfile->m_WD.m_nGridStyleHEdit);

	if(pBox->m_pUserProfile->m_WD.m_bBlockRegisterMWL == TRUE)
		m_ckBlockRegisterMWL.SetCheck(BST_CHECKED);
	else
		m_ckBlockRegisterMWL.SetCheck(BST_UNCHECKED);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CConfigWorklistDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
