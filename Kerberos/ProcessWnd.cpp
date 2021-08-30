// ProcessWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ProcessWnd.h"
#include "CaptureProcessFrame.h"

// CProcessWnd

IMPLEMENT_DYNAMIC(CCaptureProcessWnd, CWnd)

CCaptureProcessWnd::CCaptureProcessWnd()
{
	m_pCaptureProcessFrame = NULL;
	m_bInitialized = FALSE;
}

CCaptureProcessWnd::~CCaptureProcessWnd()
{
}


BEGIN_MESSAGE_MAP(CCaptureProcessWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CProcessWnd 메시지 처리기입니다.

int CCaptureProcessWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	m_pCaptureProcessFrame = new CCaptureProcessFrame;
	m_pCaptureProcessFrame->CreateEx(WS_EX_LEFT, NULL, _T("CAPTURE_PROCESS_FRAME"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	
	m_bInitialized = TRUE;

	return 0;
}


void CCaptureProcessWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureProcessWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
}


void CCaptureProcessWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rtClient;
		GetClientRect(rtClient);
		rtClient.DeflateRect(1, 1, 1, 1);
		if(m_pCaptureProcessFrame != NULL)
			m_pCaptureProcessFrame->MoveWindow(rtClient);
	}
}
