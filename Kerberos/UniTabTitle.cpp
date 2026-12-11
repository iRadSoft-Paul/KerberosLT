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

	m_bkActColor = RGB(21, 76, 116);
	m_FontCol = DEFAULT_TAB_OUTLINE_COL;
	m_FontColAct = DEFAULT_WHITE;
	m_OutCol = DEFAULT_TAB_OUTLINE_COL;
}

CUniTabTitle::~CUniTabTitle()
{
}


BEGIN_MESSAGE_MAP(CUniTabTitle, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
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


void CUniTabTitle::SetIcon(UINT resourceId)
{
	m_icon = static_cast<HICON>(::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(resourceId),
		IMAGE_ICON, IconSize, IconSize, LR_SHARED));
	Invalidate(FALSE);
}

void CUniTabTitle::OnMouseMove(UINT nFlags, CPoint point)
{
	if (!m_hover)
	{
		TRACKMOUSEEVENT tracking = { sizeof(tracking), TME_LEAVE, GetSafeHwnd(), 0 };
		if (::TrackMouseEvent(&tracking))
		{
			m_hover = true;
			Invalidate(FALSE);
		}
	}
	CWnd::OnMouseMove(nFlags, point);
}

void CUniTabTitle::OnMouseLeave()
{
	m_hover = false;
	Invalidate(FALSE);
	CWnd::OnMouseLeave();
}

void CUniTabTitle::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	COLORREF background = m_bkColor;
	if (m_bActive)
		background = m_bkActColor;
	else if (m_hover)
		background = DEFAULT_BK_COL_LIGHT;

	CPen pen(PS_SOLID, m_nOutline, m_OutCol);
	CBrush brush(background);
	CPen* oldPen = dc.SelectObject(&pen);
	CBrush* oldBrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(oldBrush);
	dc.SelectObject(oldPen);

	dc.SetBkMode(TRANSPARENT);
	dc.SetTextColor(m_bActive ? m_FontColAct : m_FontCol);
	CFont* oldFont = dc.SelectObject(&m_Font);
	const int gap = 8;
	const int padding = 6;
	if (m_icon != NULL && rt.Width() > IconSize + gap + 2 * padding && rt.Height() >= IconSize)
	{
		const int labelWidth = min(dc.GetTextExtent(m_strText).cx, rt.Width() - IconSize - gap - 2 * padding);
		const int left = rt.left + (rt.Width() - IconSize - gap - labelWidth) / 2;
		::DrawIconEx(dc.GetSafeHdc(), left, rt.CenterPoint().y - IconSize / 2,
			m_icon, IconSize, IconSize, 0, NULL, DI_NORMAL);
		rt.left = left + IconSize + gap;
		rt.right = rt.left + labelWidth;
	}
	dc.DrawText(m_strText, rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
	dc.SelectObject(oldFont);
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