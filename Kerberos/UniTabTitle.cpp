// UniTabTitle.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniTabTitle.h"
#include "WorklistBaseWnd.h"

// CUniTabTitle

IMPLEMENT_DYNAMIC(CUniTabTitle, CWnd)

CUniTabTitle::CUniTabTitle()
{
	m_pTabWnd = NULL;
	m_pWorklistBase = NULL;
	m_nUniTabWndIndex = -1;
	m_bActive = FALSE;
	m_nOutline = 1;
	m_fFontHeight = 25.0;
	m_strFontName = L"Tahoma";

	m_bkActColor = DEFAULT_TAB_OUTLINE_COL;
	m_FontCol = DEFAULT_TAB_OUTLINE_COL;
	m_FontColAct = DEFAULT_BK_COL;
	m_OutCol = DEFAULT_TAB_OUTLINE_COL;
}

CUniTabTitle::~CUniTabTitle()
{
}


BEGIN_MESSAGE_MAP(CUniTabTitle, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_RBUTTONDOWN()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CUniTabTitle 메시지 처리기입니다.




int CUniTabTitle::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	SetFont(&m_Font);
	return 0;
}


void CUniTabTitle::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_pWorklistBase->ActiveTabWnd(m_nUniTabWndIndex);
	m_bActive = TRUE;
	Invalidate(FALSE);
	CWnd::OnLButtonDown(nFlags, point);
}


void CUniTabTitle::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen;
	CBrush brush, *poldbrush = NULL, brushTitle;
	CFont* poldfont = NULL;
	COLORREF textCol;
	if (m_bActive)
	{
		brush.CreateSolidBrush(m_bkActColor);
		pen.CreatePen(PS_SOLID, m_nOutline, m_OutCol);
		poldbrush = dc.SelectObject(&brush);
		poldpen = dc.SelectObject(&pen);
		textCol = m_FontColAct;
		dc.SetBkColor(m_bkActColor);
	}
	else
	{
		brush.CreateSolidBrush(m_bkColor);
		pen.CreatePen(PS_SOLID, m_nOutline, m_OutCol);
		poldbrush = dc.SelectObject(&brush);
		poldpen = dc.SelectObject(&pen);
		textCol = m_FontCol;
		dc.SetBkColor(m_bkColor);
	}
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);

	CString strText;
	strText = m_strText;
	dc.SetTextColor(textCol);
	poldfont = dc.SelectObject(&m_Font);
	dc.DrawText(strText, rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(poldfont);
}


void CUniTabTitle::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonDown(nFlags, point);
}


void CUniTabTitle::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

BOOL CUniTabTitle::SetActive(BOOL bActive)
{
	m_bActive = bActive;
	Invalidate(FALSE);
	/*
	if (m_bActive == TRUE)
	{
		if (m_pWorklistBase != NULL)
		{
			m_pWorklistBase->ActiveTabWnd(m_nUniTabWndIndex);
		}
	}*/
	return TRUE;
}

BOOL CUniTabTitle::SetActiveTabWnd(BOOL bActive)
{
	if (bActive == TRUE)
	{
		if (m_pWorklistBase != NULL)
		{
			m_pWorklistBase->ActiveTabWnd(m_nUniTabWndIndex);
		}
	}
	return TRUE;
}