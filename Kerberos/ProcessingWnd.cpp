// ProcessingWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ProcessingWnd.h"
#include "ProcessingFrame.h"

// CProcessingWnd

IMPLEMENT_DYNAMIC(CProcessingWnd, CWnd)

CProcessingWnd::CProcessingWnd()
{
	m_bInitialized = FALSE;
}

CProcessingWnd::~CProcessingWnd()
{
}


BEGIN_MESSAGE_MAP(CProcessingWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_RBUTTONDOWN()
	ON_WM_CTLCOLOR()
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()



// CProcessingWnd 메시지 처리기입니다.




int CProcessingWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CUniMasterTabWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pProcessingFrm = new CProcessingFrame;
	m_pProcessingFrm->CreateEx(WS_EX_LEFT, NULL, _T("PROCESSING"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	m_bInitialized = TRUE;
	return 0;
}


void CProcessingWnd::OnDestroy()
{
	CUniMasterTabWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CProcessingWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CUniMasterTabWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	dc.SetBkMode(TRANSPARENT);
	//dc.SetBkColor(DEFAULT_BK_COL);
	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}


void CProcessingWnd::OnSize(UINT nType, int cx, int cy)
{
	CUniMasterTabWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		m_pProcessingFrm->MoveWindow(rtClient, TRUE);
	}
}


void CProcessingWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CUniMasterTabWnd::OnLButtonDown(nFlags, point);
}


void CProcessingWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CUniMasterTabWnd::OnRButtonDown(nFlags, point);
}


HBRUSH CProcessingWnd::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CUniMasterTabWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	pDC->SetBkMode(TRANSPARENT);
	pDC->SetBkColor(DEFAULT_BK_COL);

	return hbr;
}


BOOL CProcessingWnd::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return 1;
	return CUniMasterTabWnd::OnEraseBkgnd(pDC);
}
