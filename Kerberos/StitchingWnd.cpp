// StitchingWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingWnd.h"
#include "StitchingToolWnd.h"
#include "StitchingCtrlWnd.h"
#include "StitchingOverviewWnd.h"
// CStitchingWnd

const int stToolWidth = 240;

IMPLEMENT_DYNAMIC(CStitchingWnd, CWnd)

CStitchingWnd::CStitchingWnd()
{
	m_bInitialized = FALSE;
}

CStitchingWnd::~CStitchingWnd()
{
}


BEGIN_MESSAGE_MAP(CStitchingWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINTCLIPBOARD()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CStitchingWnd 메시지 처리기입니다.




int CStitchingWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pStToolWnd = new CStitchingToolWnd;
	m_pStToolWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 1000, NULL);
	m_pStToolWnd->m_pStWnd = this;

	m_pStOverviewWnd = new CStitchingOverviewWnd;
	m_pStOverviewWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 1001, NULL);
	m_pStOverviewWnd->m_pStWnd = this;

	m_pStCtrlWnd = new CStitchingCtrlWnd;
	m_pStCtrlWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 1002, NULL);
	m_pStCtrlWnd->m_pStWnd = this;

	m_Font.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	m_bInitialized = TRUE;
	return 0;
}


void CStitchingWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_Font.DeleteObject();
	CWnd::OnLButtonDown(nFlags, point);
}


void CStitchingWnd::OnPaintClipboard(CWnd* pClipAppWnd, HGLOBAL hPaintStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnPaintClipboard(pClipAppWnd, hPaintStruct);
}


void CStitchingWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CFont* poldfont = NULL;
	CPen pen, *poldpen = NULL;
	CBrush brush, brush_null, *poldbrush = NULL;

	dc.SetBkColor(RGB(0, 0, 0));
	dc.SetBkMode(TRANSPARENT);
	poldfont = dc.SelectObject(&m_Font);
	brush.CreateSolidBrush(DEFAULT_BK_COL);

	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);

	pen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));

	brush_null.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush_null);
	poldpen = dc.SelectObject(&pen);
	poldfont = dc.SelectObject(&m_Font);

	CRect rtTemp1, rtTemp2;
	rtTemp1 = m_rtStCtrlWnd;
	rtTemp2 = m_rtStOverViewWnd;
	rtTemp1.InflateRect(1, 1, 1, 1);
	rtTemp2.InflateRect(1, 1, 1, 1);

	dc.Rectangle(&rtTemp1);
	dc.Rectangle(&rtTemp2);

	dc.SetTextAlign(TA_LEFT | TA_BASELINE);
	dc.SetBkColor(RGB(0, 0, 0));
	dc.SetTextColor(RGB(255, 255, 255));
	dc.TextOutW(rtTemp1.left + 5, 20, L"Zoom View");
	dc.TextOutW(rtTemp2.left + 5, 20, L"Overview");

	m_pStOverviewWnd->Invalidate(FALSE);
	m_pStCtrlWnd->Invalidate(FALSE);

	dc.SelectObject(poldfont);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CStitchingWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);

		m_rtStToolWnd = rtClient;
		m_rtStOverViewWnd = rtClient;
		m_rtStCtrlWnd = rtClient;

		m_rtStToolWnd.left = rtClient.right - stToolWidth;
		m_pStToolWnd->MoveWindow(m_rtStToolWnd);

		m_rtStOverViewWnd.right = (rtClient.Width() - stToolWidth) * 2 / 5;
		m_rtStCtrlWnd.left = (rtClient.Width() - stToolWidth) * 2 / 5;
		m_rtStCtrlWnd.right = m_rtStCtrlWnd.left + ((rtClient.Width() - stToolWidth) *3 / 5);

		m_rtStOverViewWnd.top += 25;
		m_rtStCtrlWnd.top += 25;

		m_rtStOverViewWnd.DeflateRect(2, 2, 2, 2);
		m_rtStCtrlWnd.DeflateRect(2, 2, 2, 2);

		m_pStOverviewWnd->MoveWindow(m_rtStOverViewWnd);
		m_pStCtrlWnd->MoveWindow(m_rtStCtrlWnd);
	}
}
