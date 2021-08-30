// PrintFrame.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "PrintFrame.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "Definition.h"
#include "Study.h"
//#include "UniLogManager.h"
// CPrintFrame

IMPLEMENT_DYNCREATE(CPrintFrame, CFrameWnd)

CPrintFrame::CPrintFrame()
{
	m_pMasterWnd = NULL;// parent wnd.
	m_bMouseIn = FALSE;
}

CPrintFrame::CPrintFrame(CWnd* pParentWnd, CRect rtClient, CStudy* pStudy)
{
//	m_bViewCreated = FALSE;
	CString strClassName;
	int nIconID = IDR_MAINFRAME;
	m_pMasterWnd = (CMasterWnd*) pParentWnd;
	m_pStudy = pStudy;
	strClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, AfxGetApp()->LoadStandardCursor(IDC_ARROW),
		(HBRUSH)GetStockObject(WHITE_BRUSH), AfxGetApp()->LoadIcon(nIconID));
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"1");
	//Create(strClassName, _T("UniWorklist"), WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_CAPTION | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU, rtClient, (CWnd*)pParentWnd, NULL);
	Create(strClassName, _T("Print Window"), WS_CAPTION | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU, rtClient, (CWnd*)pParentWnd, NULL);
}

CPrintFrame::~CPrintFrame()
{
	Clean();
}
void CPrintFrame::Clean()
{
	m_DlgBar.DestroyWindow();
	m_wndDlgBar.DestroyWindow();
	m_wndView.DestroyWindow();
	
}

BEGIN_MESSAGE_MAP(CPrintFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_CLOSE()
	ON_WM_SIZE()
	ON_WM_SYSCOMMAND()
//	ON_WM_MOUSEMOVE()
//	ON_WM_MOUSELEAVE()
//	ON_WM_MOUSEHOVER()
ON_WM_TIMER()
END_MESSAGE_MAP()


// CPrintFrame message handlers


int CPrintFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	m_strAppPath = pApp->GetCurrentDirectory();

	if (!m_wndView.Create(NULL, NULL, AFX_WS_DEFAULT_VIEW | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, AFX_IDW_PANE_FIRST, NULL))
	{
		TRACE0("Failed to create view window\n");
		return -1;
	}

	CRect rtDlgBar;

	m_wndDlgBar.Create(this, IDD_PRINT_DIALOGBAR, CBRS_LEFT, IDD_PRINT_DIALOGBAR);
	m_wndDlgBar.GetClientRect(&rtDlgBar);
	m_wndDlgBar.EnableDocking(CBRS_ALIGN_ANY);
	
	m_DlgBar.CreateEx(&m_wndDlgBar, &m_wndView);
	m_DlgBar.m_pPrintFrame = this;

	m_DlgBar.ShowWindow(SW_SHOW);

	m_wndView.SetDlgBar(&m_DlgBar); // to set something if needed
	m_wndView.SetStudy(m_pStudy);

	m_DlgBar.LoadTemplateXML(); // load first xml and set data.

	SetTimer(100, 500, NULL);

	return 0;
}

BOOL CPrintFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: Add your specialized code here and/or call the base class

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

void CPrintFrame::Close()
{
	//PostMessage(WM_CLOSE, 0, 0);
	//m_pMasterWnd->PostMessage(WM_PRINT_MSG_CLOSE, 0, 0);//OnClose();
	//this->PostNcDestroy();
	//::PostQuitMessage(WM_QUIT);
	m_pMasterWnd->m_pPrintFrame->PostMessageW(WM_CLOSE, 0, 0);
}

void CPrintFrame::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	//m_pMasterWnd->m_pPrintFrame = NULL; // WM_PRINT_MSG_CLOSE

//	this->DestroyWindow();
	CFrameWnd::OnClose();
}


void CPrintFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
}




void CPrintFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: Add your message handler code here and/or call default
	if (nID == SC_CLOSE)
	{
		//m_pMasterWnd->m_pPrintFrame = NULL;
		//this->DestroyWindow();
	//	m_pMasterWnd->SendMessage(WM_PRINT_MSG_CLOSE, 0, 0);
	}
	CFrameWnd::OnSysCommand(nID, lParam);
}


void CPrintFrame::PostNcDestroy()
{
	// TODO: Add your specialized code here and/or call the base class
	int a = 1;
	m_pMasterWnd->SendMessage(WM_PRINT_MSG_CLOSE, 0, 0);
	//CFrameWnd::PostNcDestroy();
}


//void CPrintFrame::OnMouseMove(UINT nFlags, CPoint point)
//{
//	// TODO: Add your message handler code here and/or call default
//	if (!m_bMouseIn)
//	{
//		TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
//		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
//		Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
//		Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
//		Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
//		TrackMouseEvent(&Tme);
//	}
//	CFrameWnd::OnMouseMove(nFlags, point);
//}


//void CPrintFrame::OnMouseLeave()
//{
//	// TODO: Add your message handler code here and/or call default
//	m_bMouseIn = FALSE;
//	CFrameWnd::OnMouseLeave();
//}


//void CPrintFrame::OnMouseHover(UINT nFlags, CPoint point)
//{
//	// TODO: Add your message handler code here and/or call default
//	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
//	if (!m_bMouseIn)
//	{
//		m_bMouseIn = TRUE;
//		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
//		Tme.dwFlags = TME_LEAVE;
//		Tme.hwndTrack = this->GetSafeHwnd();
//		Tme.dwHoverTime = 10;
//		TrackMouseEvent(&Tme);
//		Invalidate(FALSE);
//	}
//	CFrameWnd::OnMouseHover(nFlags, point);
//}


void CPrintFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		KillTimer(100);
		m_DlgBar.DisplaySelectedImage();
	}
	CFrameWnd::OnTimer(nIDEvent);
}
