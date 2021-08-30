// CaptureWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureWnd.h"
#include "CaptureStatusWnd.h"
#include "ProcessWnd.h"
#include "CaptureControlWnd.h"
#include "ToolWnd.h"
#include "CaptureBaseWnd.h"
// CCaptureWnd

IMPLEMENT_DYNAMIC(CCaptureWnd, CWnd)

CCaptureWnd::CCaptureWnd()
{
	m_bInitialized = FALSE;
	m_pToolWnd = NULL;
	m_pProcessWnd = NULL;
	m_pCaptureStatusWnd = NULL;
	m_pCaptureBaseWnd = NULL;
	m_bIPExpand = FALSE;
}

CCaptureWnd::~CCaptureWnd()
{
	Clear();
}


BEGIN_MESSAGE_MAP(CCaptureWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CCaptureWnd 메시지 처리기입니다.




int CCaptureWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	m_pToolWnd = new CCaptureToolWnd;
	m_pProcessWnd = new CCaptureProcessWnd;
	m_pCaptureStatusWnd = new CCaptureStatusWnd;
	m_pCaptureBaseWnd = new CCaptureBaseWnd;
	m_pControlWnd = new CCaptureControlWnd;

	m_pToolWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 10, NULL);
	m_pProcessWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 11, NULL);
	m_pCaptureStatusWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 12, NULL);
	m_pCaptureBaseWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 13, NULL);
	m_pControlWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 14, NULL);

	m_bInitialized = TRUE;
	return 0;
}


void CCaptureWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	dc.SetBkMode(TRANSPARENT);
	//dc.SetBkColor(DEFAULT_BK_COL);
	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(RGB(20, 20, 20));
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}


void CCaptureWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
//		m_pUniWorklistFrame->MoveWindow(rtClient, TRUE);
		CalWndRect();

		m_pToolWnd->MoveWindow(m_rtTool);
		m_pProcessWnd->MoveWindow(m_rtProcess);
		m_pCaptureStatusWnd->MoveWindow(m_rtStatus);
		m_pCaptureBaseWnd->MoveWindow(m_rtCaptureBase);
		m_pControlWnd->MoveWindow(m_rtControl);
	}
}

void CCaptureWnd::Clear()
{
	if (m_pToolWnd != NULL)
	{
		m_pToolWnd->DestroyWindow();
		delete m_pToolWnd;
	}
	if (m_pProcessWnd != NULL)
	{
		m_pProcessWnd->DestroyWindow();
		delete m_pProcessWnd;
	}
	if (m_pCaptureStatusWnd != NULL)
	{
		m_pCaptureStatusWnd->DestroyWindow();
		delete m_pCaptureStatusWnd;
	}
	if (m_pCaptureBaseWnd != NULL)
	{
		m_pCaptureBaseWnd->Clear();
		m_pCaptureBaseWnd->DestroyWindow();
		delete m_pCaptureBaseWnd;
	}
	if (m_pControlWnd != NULL)
	{
		m_pControlWnd->DestroyWindow();
		delete m_pControlWnd;
	}
}

void CCaptureWnd::CalWndRect()
{
	CRect rtClient;
	GetClientRect(rtClient);
	rtClient.bottom -= 1;

	if (m_bIPExpand == TRUE)
	{
		int nExpand = 150;
		m_rtTool.SetRect(rtClient.right - (nToolWidthShort + nProcessWidth), rtClient.top + nStatusHeight + nControlHeight, rtClient.right - nProcessWidth - nExpand, rtClient.bottom);
		m_rtProcess.SetRect(rtClient.right - nProcessWidth - nExpand, rtClient.top + nStatusHeight + nControlHeight, rtClient.right, rtClient.bottom);
	}
	else
	{
		m_rtTool.SetRect(rtClient.right - (nToolWidthShort + nProcessWidth), rtClient.top + nStatusHeight + nControlHeight, rtClient.right - nProcessWidth, rtClient.bottom );
		m_rtProcess.SetRect(rtClient.right - nProcessWidth, rtClient.top + nStatusHeight + nControlHeight, rtClient.right, rtClient.bottom);
	}
	
	m_rtControl.SetRect(rtClient.right - (nToolWidthShort + nProcessWidth), rtClient.top + nStatusHeight , rtClient.right, rtClient.top + nStatusHeight + nControlHeight);

	m_rtStatus.SetRect(rtClient.right - (nToolWidth * 2), rtClient.top, rtClient.right, rtClient.top + nStatusHeight);

	m_rtCaptureBase.SetRect(rtClient.left, rtClient.top, rtClient.right - (nToolWidth * 2), rtClient.bottom );

	m_rtControl.DeflateRect(1, 1, 1, 1);
	m_rtTool.DeflateRect(1, 1, 1, 1);
	m_rtProcess.DeflateRect(1, 1, 1, 1);
	m_rtStatus.DeflateRect(1, 1, 1, 1);
	m_rtCaptureBase.DeflateRect(1, 1, 1, 1);
}

BOOL CCaptureWnd::OpenPatientTab(CPatient* pPatient)
{
	if (m_pCaptureBaseWnd != NULL)
	{
		//m_pCaptureBaseWnd->AddPatientWnd(pPatient);
	}
	return TRUE;
}

void CCaptureWnd::SetExpandIP()
{
	if (m_bIPExpand == TRUE)
	{
		m_bIPExpand = FALSE;
	}
	else
	{
		m_bIPExpand = TRUE;
	}

	if (m_bInitialized == TRUE)
	{
		CalWndRect();

		m_pToolWnd->MoveWindow(m_rtTool);
		m_pProcessWnd->MoveWindow(m_rtProcess);
		m_pCaptureStatusWnd->MoveWindow(m_rtStatus);
		m_pCaptureBaseWnd->MoveWindow(m_rtCaptureBase);
		m_pControlWnd->MoveWindow(m_rtControl);
	}
}