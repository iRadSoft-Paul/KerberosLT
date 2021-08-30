// WorklistFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "WorklistFrame.h"
#include "WorklistBaseWnd.h"
#include "WorklistTaskbarWnd.h"
#include "UniDataBox.h"
// CWorklistFrame

IMPLEMENT_DYNCREATE(CWorklistFrame, CFrameWnd)
//IMPLEMENT_DYNCREATE(CWorklistFrame, CWnd)

CWorklistFrame::CWorklistFrame()
{

}

CWorklistFrame::CWorklistFrame(CWnd* pParentWnd, CRect rtClient, int nType)
{
	CString strClassName;

	int nIconID = IDR_MAINFRAME;

//	for (int i = 0; i < maxTabWorklist; i++)
//		m_pTab[i] = NULL;

	m_pWorklistBase = NULL;
	m_bInitialize = FALSE;

	strClassName = AfxRegisterWndClass(CS_HREDRAW | CS_VREDRAW, AfxGetApp()->LoadStandardCursor(IDC_ARROW),
		(HBRUSH)GetStockObject(WHITE_BRUSH), AfxGetApp()->LoadIcon(nIconID));

	//Create(strClassName, _T("UniWorklist"), WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_CAPTION | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU, rtClient, (CWnd*)pParentWnd, NULL);
	//Create(strClassName, _T("UNIVIEW"), WS_BORDER | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX, rtClient, (CWnd*)pParentWnd, NULL, WS_EX_LEFT);
	//Create(strClassName, _T("UNIVIEW"), WS_BORDER | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | SS_LEFT, rtClient, (CWnd*)pParentWnd, NULL, WS_EX_LEFT);
#ifdef VISION_MAKER
	CreateEx(WS_EX_LEFT, strClassName, _T("VISIONMAKER"), WS_BORDER | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | SS_LEFT, rtClient, (CWnd*)pParentWnd, NULL);
#else
	CreateEx(WS_EX_LEFT, strClassName, _T("UNIWORKS"), WS_BORDER | WS_THICKFRAME | WS_VISIBLE | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | SS_LEFT, rtClient, (CWnd*)pParentWnd, NULL);
#endif

	m_bInitialize = TRUE;

	CRect rtWorklist;
	GetClientRect(rtWorklist);

	m_pWorklistBase = new CWorklistBaseWnd;
	m_pWorklistBase->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1000, NULL);
	m_pWorklistBase->m_pWorklistFrame = this;

	CRect rt;
	GetClientRect(rt);
	m_pWorklistBase->MoveWindow(rt);
}
CWorklistFrame::~CWorklistFrame()
{
	if (m_pWorklistBase != NULL)
	{
		m_pWorklistBase->ClearTabWnd();
		m_pWorklistBase->ClearButton();
		m_pWorklistBase->DestroyWindow();

		delete m_pWorklistBase;
		m_pWorklistBase = NULL;
	}
}


BEGIN_MESSAGE_MAP(CWorklistFrame, CFrameWnd)
//BEGIN_MESSAGE_MAP(CWorklistFrame, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_WM_SYSCOMMAND()
END_MESSAGE_MAP()


// CWorklistFrame 메시지 처리기입니다.


int CWorklistFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
	//if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	ModifyStyle(WS_CAPTION, 0);
	ModifyStyleEx(WS_EX_CLIENTEDGE, 0, SWP_FRAMECHANGED);
	return 0;
}
void CWorklistFrame::SetDetAlias()
{
	m_pWorklistBase->m_pWorklistTaskbarWnd->SetDetectorAlias();
}

void CWorklistFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CWorklistFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);
	//CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize)
	{
		CRect rt;
		GetClientRect(rt);
		m_pWorklistBase->MoveWindow(rt);
	}
}


void CWorklistFrame::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	this->ShowWindow(SW_HIDE);

	CWnd::OnClose();
}


void CWorklistFrame::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nID == SC_CLOSE)
	{
		this->ShowWindow(SW_HIDE);
		return;
	}
	CFrameWnd::OnSysCommand(nID, lParam);
}
