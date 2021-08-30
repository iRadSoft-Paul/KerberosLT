// StitchingToolFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingToolFrame.h"
#include "StitchingToolView.h"
#include "StitchingToolWnd.h"
// CStitchingToolFrame

IMPLEMENT_DYNCREATE(CStitchingToolFrame, CFrameWnd)

CStitchingToolFrame::CStitchingToolFrame()
{
	m_pStToolView = NULL;
	m_pStToolWnd = NULL;
	m_bViewCreated = FALSE;
}

CStitchingToolFrame::~CStitchingToolFrame()
{
}


BEGIN_MESSAGE_MAP(CStitchingToolFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CStitchingToolFrame 메시지 처리기입니다.


int CStitchingToolFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_bViewCreated = TRUE;
	return 0;
}


void CStitchingToolFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CStitchingToolFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{

	}
}


BOOL CStitchingToolFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CCreateContext newCreateContext;

	newCreateContext.m_pNewViewClass = RUNTIME_CLASS(CStitchingToolView);
	newCreateContext.m_pCurrentDoc = NULL;
	newCreateContext.m_pNewDocTemplate = NULL;
	newCreateContext.m_pLastView = NULL;
	newCreateContext.m_pCurrentFrame = this;

	m_pStToolView = (CStitchingToolView*)CreateView(&newCreateContext);

	m_pStToolView->m_pParentFrame = this;

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}
