// ModalityWorklist.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ModalityWorklist.h"
#include "ModalityWorklistFrame.h"
#include "SearchViewMWL.h"
// CModalityWorklist

IMPLEMENT_DYNAMIC(CModalityWorklist, CWnd)

CModalityWorklist::CModalityWorklist()
{

}

CModalityWorklist::~CModalityWorklist()
{
}


BEGIN_MESSAGE_MAP(CModalityWorklist, CWnd)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()



// CModalityWorklist 메시지 처리기입니다.




void CModalityWorklist::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWorklistTabWnd::OnLButtonDown(nFlags, point);
}


void CModalityWorklist::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWorklistTabWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	dc.SetBkMode(TRANSPARENT);
	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(m_bkColor);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}


int CModalityWorklist::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWorklistTabWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pMWLFrame = new CModalityWorklistFrame;
	m_pMWLFrame->CreateEx(WS_EX_LEFT, NULL, _T("MWL"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	m_bInitialized = TRUE;
	return 0;
}


void CModalityWorklist::OnSize(UINT nType, int cx, int cy)
{
	CWorklistTabWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		m_pMWLFrame->MoveWindow(rtClient, TRUE);

	}
}


HBRUSH CModalityWorklist::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWorklistTabWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetBkColor(DEFAULT_BK_COL);
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


BOOL CModalityWorklist::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return 1;
	return CWorklistTabWnd::OnEraseBkgnd(pDC);
}

void CModalityWorklist::SetFocusWnd()
{
	if (m_pMWLFrame != NULL)
	{
		if (m_pMWLFrame->m_pSearchV != NULL)
		{
			m_pMWLFrame->m_pSearchV->SetFocusWnd();
		}
	}
	
}