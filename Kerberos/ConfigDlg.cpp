// ConfigDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigDlg.h"
#include "afxdialogex.h"
#include "resource.h"
#include "UniDataBox.h"
#include "definition.h"
#include "MainFrm.h"
// CConfigDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigDlg, CDialogEx)

CConfigDlg::CConfigDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_DLG, pParent)
{

}

CConfigDlg::~CConfigDlg()
{
}

void CConfigDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TAB_CONFIG, m_tabConfig);
}


BEGIN_MESSAGE_MAP(CConfigDlg, CDialogEx)
	ON_NOTIFY(TCN_SELCHANGE, IDC_TAB_CONFIG, &CConfigDlg::OnSelchangeTabConfig)
	ON_WM_CLOSE()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CConfigDlg 메시지 처리기입니다.


void CConfigDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	m_pageBasic.Set();
	m_pageWorklist.Set();
	
	m_pageViewer.Set();
	if (pBox->m_strUserID == L"admin")
	{
		m_pageImgProcess.Set();
	}
	m_pageNetwork.Set();

	m_pageAnnot.Set();
	//m_pageTool.Set();
	//m_pageProcedure.Set();

	((CMainFrame*)(AfxGetMainWnd()))->WriteSettingXML();

	CDialogEx::OnOK();
}


BOOL CConfigDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_pWndShow = NULL;
	
	BeginWaitCursor();
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"0");
	//m_tabConfig.ModifyStyle(0, TCS_OWNERDRAWFIXED | TCS_FIXEDWIDTH );
	m_tabConfig.ModifyStyle(0, TCS_OWNERDRAWFIXED);
	m_tabConfig.SetMinTabWidth(120);

	m_tabConfig.InsertItem(0, L"General");
	m_tabConfig.InsertItem(1, L"Worklist");
	m_tabConfig.InsertItem(2, L"Viewer");
	if (pBox->m_strUserID == L"admin")
	{
		m_tabConfig.InsertItem(5, L"Image Process");
	}
	m_tabConfig.InsertItem(3, L"Network");
	m_tabConfig.InsertItem(4, L"Annotation");
	//m_tabConfig.InsertItem(6, L"Tool");
	//m_tabConfig.InsertItem(7, L"Procedure");

	
	CRect rect, rectTab;
	GetClientRect(&rect);
	m_tabConfig.GetClientRect(&rectTab);

	//m_tabConfig.SetItemSize(CSize(100, 25));

	m_pageBasic.Create(IDD_CONFIG_BASIC, &m_tabConfig);
	m_pageBasic.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_SHOWWINDOW | SWP_NOZORDER);;

	m_pageWorklist.Create(IDD_CONFIG_WORKLIST, &m_tabConfig);
	//m_pageWorklist.SetWindowPos(NULL, 3, 22, rectTab.Width() - 7, rectTab.Height() - 24, SWP_NOZORDER);;
	m_pageWorklist.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);;

	m_pageViewer.Create(IDD_CONFIG_VIEWER, &m_tabConfig);;
	//m_pageViewer.SetWindowPos(NULL, 3, 22, rectTab.Width() - 7, rectTab.Height() - 24, SWP_NOZORDER);;
	m_pageViewer.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);;

	m_pageNetwork.Create(IDD_CONFIG_NETWORK, &m_tabConfig);
	m_pageNetwork.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);

	m_pageAnnot.Create(IDD_CONFIG_ANNOT, &m_tabConfig);
	m_pageAnnot.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);

	if (pBox->m_strUserID == L"admin")
	{
		m_pageImgProcess.Create(IDD_CONFIG_IMG_PROCESS, &m_tabConfig);;
		m_pageImgProcess.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);;
	}
	
	//m_pageTool.Create(IDD_CONFIG_TOOL, &m_tabConfig);
	//m_pageTool.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);

	//m_pageProcedure.Create(IDD_CONFIG_PROCEDURE, &m_tabConfig);
	//m_pageProcedure.SetWindowPos(NULL, 2, 26, rectTab.Width() - 1, rectTab.Height() - 26, SWP_NOZORDER);

	m_pWndShow = &m_pageNetwork;
	EndWaitCursor();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CConfigDlg::OnCancel()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	CDialogEx::OnCancel();
}


void CConfigDlg::OnSelchangeTabConfig(NMHDR *pNMHDR, LRESULT *pResult)
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (m_pWndShow != NULL)
	{
		m_pWndShow->ShowWindow(SW_HIDE);
		m_pWndShow = NULL;
	}

	int nIndex = m_tabConfig.GetCurSel();

	switch (nIndex)
	{
	case 0:
		m_pageBasic.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		HideAll();
		m_pageBasic.ShowWindow(SW_SHOW);
		//m_pageBasic.ShowControl(TRUE);
		m_pWndShow = &m_pageWorklist;
		break;
	case 1:
		m_pageWorklist.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		HideAll();
		m_pageWorklist.ShowWindow(SW_SHOW);
		//m_pageWorklist.ShowControl(TRUE);
		m_pWndShow = &m_pageWorklist;

		break;
	case 2:
		m_pageViewer.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		HideAll();
		m_pageViewer.ShowWindow(SW_SHOW);
		//m_pageViewer.ShowControl(TRUE);
		m_pWndShow = &m_pageViewer;
		break;
	case 5:
		if (pBox->m_strUserID == L"admin")
		{
			m_pageImgProcess.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
			HideAll();
			m_pageImgProcess.ShowWindow(SW_SHOW);

			//m_pageImgProcess.ShowControl(TRUE);

			m_pWndShow = &m_pageImgProcess;
		}
		break;
	case 3:
		m_pageNetwork.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		HideAll();
		m_pageNetwork.ShowWindow(SW_SHOW);
	//	m_pageNetwork.ShowControl(TRUE);
		m_pWndShow = &m_pageNetwork;
		break;
	case 4:
		m_pageAnnot.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
		HideAll();
		m_pageAnnot.ShowWindow(SW_SHOW);
		//m_pageAnnot.ShowControl(TRUE);
		m_pWndShow = &m_pageAnnot;
		break;
	//case 6:
	//	m_pageTool.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	//	HideAll();
	//	m_pageTool.ShowWindow(SW_SHOW);
	//	//m_pageAnnot.ShowControl(TRUE);
	//	m_pWndShow = &m_pageTool;
	//	break;
	//case 7:
	//	m_pageProcedure.SetWindowPos(&CWnd::wndTop, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
	//	HideAll();
	//	m_pageProcedure.ShowWindow(SW_SHOW);
	//	//m_pageAnnot.ShowControl(TRUE);
	//	m_pWndShow = &m_pageProcedure;
		break;
	default:
		break;
	}
}


void CConfigDlg::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnClose();
}


void CConfigDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}

void CConfigDlg::HideAll()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_pageBasic.ShowWindow(SW_HIDE);
	//m_pageBasic.ShowControl(FALSE);

	m_pageWorklist.ShowWindow(SW_HIDE);
	//m_pageWorklist.ShowControl(FALSE);

	m_pageViewer.ShowWindow(SW_HIDE);
	//m_pageViewer.ShowControl(FALSE);

	m_pageNetwork.ShowWindow(SW_HIDE);
	//m_pageNetwork.ShowControl(FALSE);
	if (pBox->m_strUserID == L"admin")
	{
		m_pageImgProcess.ShowWindow(SW_HIDE);
		//m_pageMonitor.ShowWindow(SW_HIDE);
		//m_pageMonitor.ShowControl(FALSE);
	}
	m_pageAnnot.ShowWindow(SW_HIDE);
	//m_pageAnnot.ShowWindow(FALSE);
}