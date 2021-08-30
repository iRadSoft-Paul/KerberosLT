// StitchingOverviewWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniDataBox.h"
#include "StitchingOverviewWnd.h"
#include "StitchingManager.h"
#include "StitchingWnd.h"
#include "StitchingCtrlWnd.h"
#include "StitchingWnd.h"
#include "StitchingToolFrame.h"
#include "StitchingToolWnd.h"
#include "StitchingToolView.h"
// CStitchingOverviewWnd

IMPLEMENT_DYNAMIC(CStitchingOverviewWnd, CWnd)

CStitchingOverviewWnd::CStitchingOverviewWnd()
{
	m_pStMan = NULL;
	m_pStWnd = NULL;
}

CStitchingOverviewWnd::~CStitchingOverviewWnd()
{

}


BEGIN_MESSAGE_MAP(CStitchingOverviewWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()



// CStitchingOverviewWnd 메시지 처리기입니다.




int CStitchingOverviewWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_pStMan = pBox->GetStMan();

	m_Font.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	return 0;
}
void CStitchingOverviewWnd::Initialize()
{

}

void CStitchingOverviewWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	m_Font.DeleteObject();
}


void CStitchingOverviewWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt, rtTitle, rtView;
	GetClientRect(&rt);

	double dTransparency = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_dTrans;

	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brush_null;
	CFont* poldfont = NULL;


	pen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));

	

	if (m_pStMan->IsWorking() == TRUE)
	{
		rt.DeflateRect(1, 1, 1, 1);
		m_pStMan->Draw(&dc, rt, dTransparency);
	}
	brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	poldfont = dc.SelectObject(&m_Font);

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
	dc.SelectObject(poldfont);
}


void CStitchingOverviewWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CStitchingOverviewWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_pStWnd->m_pStCtrlWnd->m_ptPan.y;
	CWnd::OnLButtonDown(nFlags, point);
}


void CStitchingOverviewWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnMouseMove(nFlags, point);
}


void CStitchingOverviewWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonUp(nFlags, point);
}
