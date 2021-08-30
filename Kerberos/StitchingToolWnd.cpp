// StitchingToolWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingToolWnd.h"
#include "StitchingToolFrame.h"

// CStitchingToolWnd

IMPLEMENT_DYNAMIC(CStitchingToolWnd, CWnd)

CStitchingToolWnd::CStitchingToolWnd()
{
	m_pStToolFrame = NULL;
	m_bInitialized = FALSE;
}

CStitchingToolWnd::~CStitchingToolWnd()
{
}


BEGIN_MESSAGE_MAP(CStitchingToolWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CStitchingToolWnd 메시지 처리기입니다.




int CStitchingToolWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	m_pStToolFrame = new CStitchingToolFrame;
	m_pStToolFrame->CreateEx(WS_EX_LEFT, NULL, _T("STITCHING_TOOL_FRAME"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	m_pStToolFrame->m_pStToolWnd = this;

	m_bInitialized = TRUE;
	return 0;
}


void CStitchingToolWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CStitchingToolWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rtClient;
		GetClientRect(rtClient);
		
		if(m_pStToolFrame != NULL)
			m_pStToolFrame->MoveWindow(rtClient);
	}
}

