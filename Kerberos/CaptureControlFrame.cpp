// CaptureControlFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureControlFrame.h"
#include "CaptureControlView.h"

// CCaptureControlFrame

IMPLEMENT_DYNCREATE(CCaptureControlFrame, CFrameWnd)

CCaptureControlFrame::CCaptureControlFrame()
{
	m_bViewCreated = FALSE;
}

CCaptureControlFrame::~CCaptureControlFrame()
{
}


BEGIN_MESSAGE_MAP(CCaptureControlFrame, CFrameWnd)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CCaptureControlFrame 메시지 처리기입니다.


BOOL CCaptureControlFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CCreateContext newCreateContext;

	newCreateContext.m_pNewViewClass = RUNTIME_CLASS(CCaptureControlView);
	newCreateContext.m_pCurrentDoc = NULL;
	newCreateContext.m_pNewDocTemplate = NULL;
	newCreateContext.m_pLastView = NULL;
	newCreateContext.m_pCurrentFrame = this;

	m_pProcessView = (CCaptureControlView*)CreateView(&newCreateContext);

	m_pProcessView->m_pControlFrame = this;

	m_bViewCreated = TRUE;

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}


void CCaptureControlFrame::OnDestroy()
{
	CFrameWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CCaptureControlFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CCaptureControlFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);
		m_pProcessView->MoveWindow(rect);
		
	}
}
