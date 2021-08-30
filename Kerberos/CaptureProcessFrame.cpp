// CaptureProcessFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureProcessFrame.h"
#include "CaptureImageProcessView.h"
#include "CaptureProcessView.h"

// CCaptureProcessFrame

IMPLEMENT_DYNCREATE(CCaptureProcessFrame, CFrameWnd)

CCaptureProcessFrame::CCaptureProcessFrame()
{
	m_bViewCreated = FALSE;
	m_pImageProcessView = NULL;
	m_pProcessView = NULL;
}

CCaptureProcessFrame::~CCaptureProcessFrame()
{
}


BEGIN_MESSAGE_MAP(CCaptureProcessFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CCaptureProcessFrame 메시지 처리기입니다.


BOOL CCaptureProcessFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CCreateContext newCreateContext;

	newCreateContext.m_pNewViewClass = RUNTIME_CLASS(CCaptureImageProcessView);
	newCreateContext.m_pCurrentDoc = NULL;
	newCreateContext.m_pNewDocTemplate = NULL;
	newCreateContext.m_pLastView = NULL;
	newCreateContext.m_pCurrentFrame = this;

	m_pImageProcessView = (CCaptureImageProcessView*)CreateView(&newCreateContext);

	m_pImageProcessView->m_pProcessFrame = this;

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}


BOOL CCaptureProcessFrame::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CFrameWnd::PreTranslateMessage(pMsg);
}


int CCaptureProcessFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_bViewCreated = TRUE;
	return 0;
}


void CCaptureProcessFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CCaptureProcessFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);
		m_pImageProcessView->MoveWindow(rect);
	}
}
