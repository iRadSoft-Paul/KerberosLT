// EditWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "EditWnd.h"
#include "EditFrame.h"
#include "SearchViewEdit.h"

// CEditWnd

IMPLEMENT_DYNAMIC(CEditWnd, CWnd)

CEditWnd::CEditWnd()
{
	m_pWorklistFrameEdit = NULL;
	m_bInitialized = FALSE;
}

CEditWnd::~CEditWnd()
{
}


BEGIN_MESSAGE_MAP(CEditWnd, CWnd)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CEditWnd 메시지 처리기입니다.




void CEditWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWorklistTabWnd::OnLButtonDown(nFlags, point);
}


void CEditWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWorklistTabWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(m_bkColor);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}


int CEditWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWorklistTabWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pWorklistFrameEdit = new CEditFrame;
	m_pWorklistFrameEdit->CreateEx(WS_EX_LEFT, NULL, _T("NWL"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	m_bInitialized = TRUE;
	return 0;
}


void CEditWnd::OnSize(UINT nType, int cx, int cy)
{
	CWorklistTabWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		m_pWorklistFrameEdit->MoveWindow(rtClient, TRUE);
	}
}

void CEditWnd::SetFocusWnd()
{
	if (m_pWorklistFrameEdit != NULL)
	{
		if (m_pWorklistFrameEdit->m_pSearchVR)
		{
			m_pWorklistFrameEdit->m_pSearchVR->SetFocusWnd();
		}
		if (m_pWorklistFrameEdit->m_pSearchVL)
		{
			m_pWorklistFrameEdit->m_pSearchVL->SetFocusWnd();
		}

	}
}