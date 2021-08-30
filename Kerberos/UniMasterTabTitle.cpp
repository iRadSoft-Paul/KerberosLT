// UniMasterTabTitle.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniMasterTabTitle.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "WorklistFrame.h"
#include "WorklistBaseWnd.h"
// CUniMasterTabTitle

IMPLEMENT_DYNAMIC(CUniMasterTabTitle, CWnd)

CUniMasterTabTitle::CUniMasterTabTitle()
{
	m_pTabWnd = NULL;
	m_pMasterWnd = NULL;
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

CUniMasterTabTitle::~CUniMasterTabTitle()
{
}


BEGIN_MESSAGE_MAP(CUniMasterTabTitle, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_RBUTTONDOWN()
END_MESSAGE_MAP()



// CUniMasterTabTitle 메시지 처리기입니다.


BOOL CUniMasterTabTitle::SetActive(BOOL bActive)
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

BOOL CUniMasterTabTitle::SetActiveTabWnd(BOOL bActive)
{
	if (bActive == TRUE)
	{
		if (m_pMasterWnd != NULL)
		{
			//if (m_nUniTabWndIndex == 0)
			//{
			//	if (((CMainFrame*)m_pMasterWnd->GetParent())->m_pWorklistFrame != NULL)
			//	{
			//		((CMainFrame*)m_pMasterWnd->GetParent())->m_pWorklistFrame->ShowWindow(SW_SHOW);
			//	}
			//}
			//else
				m_pMasterWnd->ActiveTabWnd(m_nUniTabWndIndex);
		}
	}
	return TRUE;
}

int CUniMasterTabTitle::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_Font.CreateFont(m_fFontHeight, 0, 900, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	SetFont(&m_Font);
	return 0;
}


void CUniMasterTabTitle::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_pMasterWnd->ActiveTabWnd(m_nUniTabWndIndex);
	if (m_nUniTabWndIndex != 1 && m_nUniTabWndIndex != 3)
	{
		m_bActive = TRUE;
		Invalidate(FALSE);
	}
	CWnd::OnLButtonDown(nFlags, point);
}


void CUniMasterTabTitle::OnPaint()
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
	
	dc.SetTextAlign(TA_CENTER | TA_TOP);
	dc.SetBkMode(TRANSPARENT);
	int x, y;
	x = rt.Width() / 2 - (m_fFontHeight / 2);
	y = rt.Height() / 2;
	dc.TextOutW(x, y, strText);

//	dc.DrawText(strText, rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(poldfont);
}


void CUniMasterTabTitle::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CUniMasterTabTitle::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CPoint pt(point);
	ClientToScreen(&pt);

		// create arrow menu 
		CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();

		CMenu menu;
		menu.LoadMenu(IDR_MENU1);
		CMenu* pPopup = menu.GetSubMenu(4);

		int nCmd = TrackPopupMenu(pPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_RETURNCMD,
			pt.x, pt.y, 0, GetSafeHwnd(), 0);

		if (nCmd > 0)
		{
			int nTabIndex = 1;
			m_pMasterWnd->ActiveTabWnd(m_nUniTabWndIndex);

			if (nCmd == ID_WORKLIST_UNIWORKLIST) // rectangle
			{
				nTabIndex = 1;
			}
			else if (nCmd == ID_WORKLIST_MWL) // Ellipse
			{
				nTabIndex = 2;
			}
			else if (nCmd == ID_WORKLIST_NEWPATIENT) // Ellipse
			{
				nTabIndex = 3;
			}
			else if (nCmd == ID_WORKLIST_EDIT) // Ellipse
			{
				nTabIndex = 4;
			}
			pMainFrm->m_pWorklistFrame->m_pWorklistBase->ActiveTabWnd(nTabIndex);
		}
		
	CUniTabWnd::OnRButtonDown(nFlags, point);
}
