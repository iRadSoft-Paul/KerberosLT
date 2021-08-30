// NewPatient.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "NewPatient.h"
#include "NewPatientFrame.h"
#include "NewPatientView.h"
// CNewPatient

IMPLEMENT_DYNAMIC(CNewPatient, CWnd)

CNewPatient::CNewPatient()
{
	m_bInitialized = FALSE;
	m_pNewPatientFrame = FALSE;
}

CNewPatient::~CNewPatient()
{
}


BEGIN_MESSAGE_MAP(CNewPatient, CWnd)
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
	ON_WM_DESTROY()
END_MESSAGE_MAP()



// CNewPatient 메시지 처리기입니다.




void CNewPatient::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	
	CWorklistTabWnd::OnLButtonDown(nFlags, point);
}


void CNewPatient::OnPaint()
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


void CNewPatient::OnSize(UINT nType, int cx, int cy)
{
	CWorklistTabWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		m_pNewPatientFrame->MoveWindow(rtClient, TRUE);
	}
}


BOOL CNewPatient::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return CWorklistTabWnd::OnEraseBkgnd(pDC);
}


int CNewPatient::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWorklistTabWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pNewPatientFrame = new CNewPatientFrame;
	m_pNewPatientFrame->CreateEx(WS_EX_LEFT, NULL, _T("NP"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);
	m_bInitialized = TRUE;
	return 0;
}


HBRUSH CNewPatient::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CWorklistTabWnd::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CNewPatient::OnDestroy()
{
	CWorklistTabWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CNewPatient::SetFocusWnd()
{
	if (m_pNewPatientFrame != NULL)
	{
		if(m_pNewPatientFrame->m_pNewPatientView != NULL)
			m_pNewPatientFrame->m_pNewPatientView->SetFocusWnd();
	}
	
}