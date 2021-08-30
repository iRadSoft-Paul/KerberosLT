// SeriesWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "SeriesWnd.h"
#include "definition.h"
#include "ImageWnd.h"

//#include "UniComboBox.h"
#include "LayoutComboBox.h"
#include "UniImageManager.h"
#include "UniImage.h"
#include "Series.h"
#include "ImageObject.h"

#include "Study.h"
#include "StudyWnd.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "FreeLayoutWnd.h"
#include "MainFrm.h"
#include "MasterWnd.h"
//#include "WorklistPreviewWnd.h"
//#include "UniNoScrollComboBox.h"

//#include "ExamHistoryDlg.h"
#include "StudyManager.h"
#include "WorklistFrame.h"
#include "FavoriteToolbar.h"

#define IMAGEVIEW 0
#define PREVIEW 1

#define SERIES_COMBO 10

// CSeriesWnd

IMPLEMENT_DYNAMIC(CSeriesWnd, CWnd)

CSeriesWnd::CSeriesWnd()
{
	m_nOutline = 1;
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;

	m_nDefaultImageWndRow = 3;
	m_nDefaultImageWndCol = 3;
	m_nImageWndNo = m_nDefaultImageWndRow * m_nDefaultImageWndCol;
	m_bInitialized = FALSE;
	m_nRow = 1;
	m_nCol = 1;
	m_nScrollbarWidth = 15;
	m_nSeriesTitleHeight = 32;
	m_pComboLayout = NULL;
	m_szComboLayout = CSize(80, 18);
	m_nSeriesWndNo = 0;
	m_nDefaultLayoutIndex = 0;
	m_nCurPage = 1;
	m_pUniImageManager = NULL;

	m_nImageNumOnPage = 0;
	m_nImageNum = 0;
	m_nPageNum = 0;
	m_nImageNumOnLastPage = 0;

	m_nImageStart = 1;
	m_nImageEnd = 1;

	m_bSelecting = FALSE;
	m_bAllInvalidate = FALSE;
	m_pFreeLayoutWnd = NULL;
	m_bImageLayoutReturn = FALSE;
	m_nOldRow = 2;
	m_nOldCol = 2;

	m_pBtnCheckSyncScroll = NULL;
	m_pBtnCheckSelectAll = NULL;
	m_pBtnCheckShowDemographic = NULL;
	m_nCheckWidth = 70;
	m_nType = IMAGEVIEW;
	m_pSeriesSelectCombo = NULL;
	m_pBtnHistoryExam = NULL;
	m_pBtnWorklistCall = NULL;
	m_pFavoriteToolbar = NULL;
	m_nFavoriteWidth = 0;
}

CSeriesWnd::~CSeriesWnd()
{
	Clean();
}

BOOL CSeriesWnd::Clean()
{
	if (m_pComboLayout != NULL)
	{
		if (IsWindow(m_pComboLayout->GetSafeHwnd()))
		{
			m_pComboLayout->DestroyWindow();
		}
		delete m_pComboLayout;
		m_pComboLayout = NULL;
	}
	m_Scrollbar.DestroyWindow();
	if (m_pUniImageManager != NULL)
	{
		m_pUniImageManager->m_pUniImageList->RemoveAll();
		delete m_pUniImageManager;
		m_pUniImageManager = NULL;
	}
	m_ImageWndList.RemoveAll();
	if (m_pFreeLayoutWnd != NULL)
	{
		m_pFreeLayoutWnd->DestroyWindow();
		delete m_pFreeLayoutWnd;
		m_pFreeLayoutWnd = NULL;
	}
	if (m_pBtnCheckSyncScroll != NULL)
	{
		m_pBtnCheckSyncScroll->DestroyWindow();
		delete m_pBtnCheckSyncScroll;
		m_pBtnCheckSyncScroll = NULL;
	}
	if (m_pBtnCheckSelectAll != NULL)
	{
		m_pBtnCheckSelectAll->DestroyWindow();
		delete m_pBtnCheckSelectAll;
		m_pBtnCheckSelectAll = NULL;
	}
	if (m_pBtnCheckShowDemographic != NULL)
	{
		m_pBtnCheckShowDemographic->DestroyWindow();
		delete m_pBtnCheckShowDemographic;
		m_pBtnCheckShowDemographic = NULL;
	}
	if (m_pSeriesSelectCombo != NULL)
	{
		m_pSeriesSelectCombo->DestroyWindow();
		delete m_pSeriesSelectCombo;
		m_pSeriesSelectCombo = NULL;
	}
	if (m_pBtnHistoryExam != NULL)
	{
		m_pBtnHistoryExam->DestroyWindow();
		delete m_pBtnHistoryExam;
		m_pBtnHistoryExam = NULL;
	}
	if (m_pBtnWorklistCall != NULL)
	{
		m_pBtnWorklistCall->DestroyWindow();
		delete m_pBtnWorklistCall;
		m_pBtnWorklistCall = NULL;
	}
	if (m_pFavoriteToolbar != NULL)
	{
		m_pFavoriteToolbar->DestroyWindow();
		delete m_pFavoriteToolbar;
		m_pFavoriteToolbar = NULL;
	}
	return TRUE;
}

BEGIN_MESSAGE_MAP(CSeriesWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_MESSAGE(WM_FREE_LAYOUT_SELECTED, OnFreeLayoutSelected)
	ON_CBN_DROPDOWN(31010, &CSeriesWnd::OnDropdownFreeLayout)
	ON_CBN_SETFOCUS(31010, &CSeriesWnd::OnSetfocusFreeLayout)
	ON_BN_CLICKED(33012, OnCheckSelectAll)
	ON_BN_CLICKED(33013, OnCheckShowInfo)
	ON_BN_CLICKED(33011, OnCheckSync)
	ON_BN_CLICKED(33015, OnBtnHistory)
	ON_BN_CLICKED(33016, OnBtnWorklistCall)
	ON_CBN_SELCHANGE(31014, OnSelChangeSeriesSelect)
	//ON_COMMAND(ID_VIEW_WORKLIST, &CSeriesWnd::OnViewWorklist)
	ON_WM_VSCROLL()
	ON_WM_MOUSEHWHEEL()
	ON_WM_ERASEBKGND()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEWHEEL()
END_MESSAGE_MAP()



// CSeriesWnd 메시지 처리기입니다.




int CSeriesWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	CImageWnd* pImageWnd = NULL;

	for (int i = 0; i < m_nImageWndNo; i++)
	{
		pImageWnd = new CImageWnd;
		//pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 3000 + i, NULL);
		pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3000 + i, NULL);
		if (m_nType == PREVIEW)
		{
			pImageWnd->SetViewMode(PREVIEW);
		}
		AddImageWnd(pImageWnd);
	}

	//CS_HREDRAW | CS_VREDRAW

	m_ImageLayout.SetImageRow(m_nRow);
	m_ImageLayout.SetImageCol(m_nCol);

	CRect rt, rtScroll;
	GetClientRect(&rt);
	//rt.DeflateRect(10, 10);

	m_ImageLayout.RecalLayout(GetClientImageRect(rt));

	// Scroll bar
	//	if (m_nType == IMAGEVIEW)
	{
		m_Scrollbar.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | SBS_VERT, CRect(0, 0, 0, 0), this, 3100);
		m_Scrollbar.SetScrollRange(0, 100);
		m_Scrollbar.SetScrollPos(0);
	}

	//m_pComboLayout = new CUniComboBox;
	//m_pComboLayout = new CLayoutComboBox;
	m_pComboLayout = new CXTPComboBox;
	m_pComboLayout->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt), this, 31010);
	m_pComboLayout->AddString(L"1x1");
	m_pComboLayout->SetCurSel(0);
	m_pComboLayout->SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_pComboLayout->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | CBS_DROPDOWN | CBS_SORT |
	//	CBS_HASSTRINGS | CBS_OWNERDRAWFIXED, GetComboLayoutRect(rt), this, 3101);
	//m_pComboLayout->SetFont(&m_pComboLayout->m_Font);
	//if (m_nType == PREVIEW)
	//{
	//	m_pSeriesSelectCombo = new CXTPComboBox;// CUniNoScrollComboBox;
	//	//m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt, SERIES_COMBO), this, 31014);
	//	m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, CRect(0, 0, 0, 0), this, 31014);
	//	//m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt, SERIES_COMBO), this, 31014);
	//	m_pSeriesSelectCombo->AddString(L"Select Series");
	//	m_pSeriesSelectCombo->SetCurSel(0);
	//}
	if (m_nType == IMAGEVIEW)
	{
		m_pSeriesSelectCombo = new CXTPComboBox;// CUniNoScrollComboBox;
		//m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt, SERIES_COMBO), this, 31014);
		m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, CRect(0, 0, 0, 0), this, 31014);
		//m_pSeriesSelectCombo->Create(WS_CHILD | WS_VISIBLE | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt, SERIES_COMBO), this, 31014);
		m_pSeriesSelectCombo->AddString(L"Select Series");
		m_pSeriesSelectCombo->SetCurSel(0);
		m_pSeriesSelectCombo->SetTheme(xtpControlThemeVisualStudio2012Dark);
	}

	//m_pBtnCheckSelectAll = NULL;
	//m_pBtnCheckShowDemographic = NULL;
	if (m_nType == IMAGEVIEW)
	{
		m_pBtnCheckSyncScroll = new CXTPButton;
		//m_pBtnCheckSyncScroll->Create(_T(""), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | WS_TABSTOP, CRect(0, 0, 0, 0), this, 33011);
		m_pBtnCheckSyncScroll->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, CRect(0, 0, 0, 0), this, 33011);
		m_pBtnCheckSyncScroll->SetWindowTextW(_T("Sync"));
		m_pBtnCheckSyncScroll->SetCheck(FALSE);
		m_pBtnCheckSyncScroll->SetTheme(xtpControlThemeVisualStudio2012Dark);

		m_pBtnCheckSelectAll = new CXTPButton;
		m_pBtnCheckSelectAll->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX, CRect(0, 0, 0, 0), this, 33012);
		//m_pBtnCheckSelectAll->Create(_T(""), WS_CHILD | WS_VISIBLE |  WS_TABSTOP, CRect(0, 0, 0, 0), this, 33012);
		m_pBtnCheckSelectAll->SetWindowTextW(_T("Select All"));
		m_pBtnCheckSelectAll->SetCheck(FALSE);
		m_pBtnCheckSelectAll->SetUseVisualStyle(TRUE);
		m_pBtnCheckSelectAll->SetTheme(xtpControlThemeVisualStudio2012Dark);
		m_pBtnCheckShowDemographic = new CXTPButton;
		//m_pBtnCheckShowDemographic->Create(_T(""), WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX | WS_TABSTOP, CRect(0, 0, 0, 0), this, 33013);
		m_pBtnCheckShowDemographic->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 0, 0), this, 33013);
		m_pBtnCheckShowDemographic->SetWindowTextW(_T("Info"));
		m_pBtnCheckShowDemographic->SetCheck(TRUE);
		m_pBtnCheckShowDemographic->SetTheme(xtpControlThemeVisualStudio2012Dark);
		//m_pBtnHistoryExam = new CXTPButton;
		//m_pBtnHistoryExam->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 0, 0), this, 33015);
		//m_pBtnHistoryExam->SetWindowTextW(_T("History"));
		//m_pBtnHistoryExam->SetCheck(TRUE);

		//m_pBtnWorklistCall = new CXTPButton;
		//m_pBtnWorklistCall->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 0, 0), this, 33016);
		//m_pBtnWorklistCall->SetWindowTextW(_T("Worklist"));
		//m_pBtnWorklistCall->SetCheck(TRUE);
	}
	//if (m_pFavoriteToolbar == NULL)
	//{
	//	m_pFavoriteToolbar = new CFavoriteToolbar;
	//	m_pFavoriteToolbar->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 33015, NULL);
	//}
	m_Scrollbar.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_bInitialized = TRUE;
	return 0;
}


void CSeriesWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}


void CSeriesWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CSeriesWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
	CRect rt, rtTitle, rtView;
	GetClientRect(&rt);
	rtTitle = rt;
	rtView = rt;
	rtTitle.bottom = m_nSeriesTitleHeight;
	rtTitle.right = rtTitle.right - m_nScrollbarWidth;
	rtView.top = m_nSeriesTitleHeight;
	rtView.right = rtView.right - m_nScrollbarWidth;

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(RGB(0, 0, 0));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	//	SetBkColor(dc.GetSafeHdc(), RGB(0, 0, 0));

	//brushTitle.CreateSolidBrush(RGB(40, 65, 110));
	brushTitle.CreateSolidBrush(DEFAULT_BK_COL);
	dc.SelectObject(&brushTitle);
	dc.Rectangle(&rtTitle);
	dc.SelectObject(poldbrush);
}


void CSeriesWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		ShowWindow(SW_HIDE);
		CRect rt, rtResult, rtScroll;
		CImageWnd* pImageWnd = NULL;
		GetClientRect(&rt);

		m_ImageLayout.RecalLayout(GetClientImageRect(rt));

		for (int i = 0; i < GetImageWndNum(); i++)
		{
			pImageWnd = GetImageWnd(i);
			rtResult = m_ImageLayout.GetImageRect(i);
			rtResult.DeflateRect(1, 1);
			if (pImageWnd != NULL)
			{
				pImageWnd->MoveWindow(&rtResult);
			}
		}

		//	if (m_nType == IMAGEVIEW)
		{
			m_Scrollbar.MoveWindow(GetScrollRect(rt));
		}

		m_pComboLayout->MoveWindow(GetComboLayoutRect(rt));

		if (m_nType == PREVIEW)
		{
			m_pSeriesSelectCombo->MoveWindow(GetComboLayoutRect(rt, SERIES_COMBO), FALSE);
		}
		else if (m_nType == IMAGEVIEW)
		{
			m_pSeriesSelectCombo->MoveWindow(GetComboLayoutRect(rt, SERIES_COMBO), FALSE);
		//	m_pBtnHistoryExam->MoveWindow(GetComboLayoutRect(rt, 100));
		//	m_pBtnWorklistCall->MoveWindow(GetComboLayoutRect(rt, 200));
		}

		CalImageWndArea(rt);

		if (m_nType == IMAGEVIEW)
		{
			//m_pBtnCheckShowDemographic->MoveWindow(GetCheckLayout(1, rt));
			//m_pBtnCheckSyncScroll->MoveWindow(GetCheckLayout(2, rt));
			//m_pBtnCheckSelectAll->MoveWindow(GetCheckLayout(3, rt));
		}

		//m_pFavoriteToolbar->MoveWindow(GetFavoriteRect(rt), FALSE);

		// cal free layout wnd.
		CRect rtComboLayout;
		m_pComboLayout->GetWindowRect(&rtComboLayout);
		ScreenToClient(&rtComboLayout);
		rtComboLayout.left = rtComboLayout.right - 180;
		rtComboLayout.top = rtComboLayout.bottom;
		rtComboLayout.right = rtComboLayout.right;
		rtComboLayout.bottom = rtComboLayout.top + 180;
		m_rtFreeLayoutWnd = rtComboLayout;

		Invalidate(TRUE);
		ShowWindow(SW_SHOW);
	}
}

CRect CSeriesWnd::GetFavoriteRect(CRect rt)
{
	CRect rtFavorite;

	int nHeight = 0, nWidth = m_nFavoriteWidth;

	nHeight = rt.Height() / 3;

	rtFavorite.SetRect(rt.right - nWidth - m_nScrollbarWidth, nHeight, rt.right - 1 - m_nScrollbarWidth, nHeight + nHeight);

	return rtFavorite;
}

void CSeriesWnd::DrawBasicWnd(CPaintDC* pDC)
{
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	pDC->SetBkColor(m_bkCol);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rt);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}


void CSeriesWnd::OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// 이 기능을 사용하려면 Windows Vista 이상이 있어야 합니다.
	// _WIN32_WINNT 기호는 0x0600보다 크거나 같아야 합니다.
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnMouseHWheel(nFlags, zDelta, pt);
}


BOOL CSeriesWnd::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 	CBrush brush(RGB(0, 0, 0)), *oldbrush=NULL;
	CBrush brush(RGB(0, 0, 0)), *oldbrush = NULL;
	oldbrush = pDC->SelectObject(&brush);
	CRect rtClient;
	pDC->GetClipBox(&rtClient);
	pDC->PatBlt(rtClient.left, rtClient.top, rtClient.Width(), rtClient.Height(), PATCOPY);
	pDC->SelectObject(oldbrush);

	return CWnd::OnEraseBkgnd(pDC);
}


void CSeriesWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnMouseMove(nFlags, point);
}


BOOL CSeriesWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	OnVScroll(zDelta > 0 ? SB_PAGEUP : SB_PAGEDOWN, 0, NULL);
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}

CRect CSeriesWnd::CalImageWndArea(CRect rtClient)
{
	m_rtImageWndArea = rtClient;

	m_rtImageWndArea.top = rtClient.top + m_nSeriesTitleHeight;

	return m_rtImageWndArea;
}

void CSeriesWnd::AddImageWnd(CImageWnd* pImageWnd)
{
	if (pImageWnd != NULL)
	{
		//m_ImageWndList.AddTail((CObject*)pImageWnd);
		m_ImageWndList.AddTail((void*)pImageWnd);
	}

}

// nIndex starts from 1
CImageWnd* CSeriesWnd::GetImageWnd(int nIndex)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			return pImageWnd;
		}
	}
	return NULL;
}

// nIndex starts from 1
BOOL CSeriesWnd::DestoryImageWnd(int nIndex)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			pImageWnd->ShowWindow(SW_HIDE);
			pImageWnd->DestroyWindow();
			m_ImageWndList.RemoveAt(oldpos);
			return TRUE;
		}
	}
}

BOOL CSeriesWnd::DestoryAllImageWnd()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow((pImageWnd->GetSafeHwnd())))
			{
				pImageWnd->ShowWindow(SW_HIDE);
				pImageWnd->DestroyWindow();
			}
			if (pImageWnd != NULL)
			{
				delete pImageWnd;
				pImageWnd = NULL;
			}
		}
		m_ImageWndList.RemoveAt(oldpos);
	}
	return TRUE;
}

int CSeriesWnd::GetImageWndNum()
{
	int nSize = 0;
	nSize = m_ImageWndList.GetCount();
	return nSize;
}

void CSeriesWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	SCROLLINFO scrinfo;
	m_Scrollbar.GetScrollInfo(&scrinfo);
	BOOL bSetPage = FALSE;
	switch (nSBCode)
	{
	case SB_BOTTOM:			// Scroll to bottom.
		break;
	case SB_ENDSCROLL:		// End scroll.
		break;
	case SB_LINEDOWN:		// Scroll one line down.
		if (m_nCurPage < m_nPageNum)
		{
			m_nCurPage += 1;
			bSetPage = TRUE;
		}

		SetUniImageWnd();
		m_Scrollbar.Invalidate(FALSE);
		break;
	case SB_LINEUP:			// Scroll one line up.
		if (m_nCurPage > 1)
		{
			m_nCurPage -= 1;
			bSetPage = TRUE;
		}
		SetUniImageWnd();
		m_Scrollbar.Invalidate(FALSE);
		break;
	case SB_PAGEDOWN:		// Scroll one page down.
		if (m_nType == IMAGEVIEW)
		{
			/*if (m_pBtnCheckSyncScroll->GetCheck() < 1)
			{
				if (m_nCurPage < m_nPageNum)
				{
					m_nCurPage += 1;
					bSetPage = TRUE;
				}
				else
				{
					CUniDataBox* pBox = NULL;
					pBox = CUniDataBox::GetInstance();
					if (pBox->m_pUserProfile->m_VD.m_bLoopImageScroll == TRUE)
					{
						m_nCurPage = 1;
					}
				}
				SetUniImageWnd();
				m_Scrollbar.Invalidate(FALSE);
			}
			else
			{
				bSetPage = TRUE;
				((CMainFrame*)AfxGetMainWnd())->PageDown();
			}*/
		}
		else if (m_nType == PREVIEW)
		{
			PageDown();
			//((CMainFrame*)AfxGetMainWnd())->PageDown();
		}

		break;
	case SB_PAGEUP:			// Scroll one page up.
		if (m_nType == IMAGEVIEW)
		{
			/*if (m_pBtnCheckSyncScroll->GetCheck() < 1)
			{
				if (m_nCurPage > 1)
				{
					m_nCurPage -= 1;
					bSetPage = TRUE;
				}
				else
				{
					CUniDataBox* pBox = NULL;
					pBox = CUniDataBox::GetInstance();
					if (pBox->m_pUserProfile->m_VD.m_bLoopImageScroll == TRUE)
					{
						m_nCurPage = m_nPageNum;
						bSetPage = TRUE;
					}
				}
				SetUniImageWnd();
				m_Scrollbar.Invalidate(FALSE);
			}
			else
			{
				bSetPage = TRUE;
				((CMainFrame*)AfxGetMainWnd())->PageUp();;
			}
			*/
		}
		else if (m_nType == PREVIEW)
		{
			PageUp();
			//((CMainFrame*)AfxGetMainWnd())->PageUp();
		}
		break;
	case SB_THUMBPOSITION:  // Scroll to the absolute position.The current position is provided in nPos.
		break;
	case SB_THUMBTRACK:		// Drag scroll box to specified position.The current position is provided in nPos.
		scrinfo.nPos = scrinfo.nTrackPos;
		m_Scrollbar.SetScrollPos(scrinfo.nPos);
		m_nCurPage = scrinfo.nPos + 1;
		SetUniImageWnd();
		m_Scrollbar.Invalidate(FALSE);
		bSetPage = TRUE;
		break;
	case SB_TOP:			// Scroll to top.
		break;
	default:
		break;
	}
	if (bSetPage == TRUE)
	{
		SetScoutScroll();
	}
	// setup slave index
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(this->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	int nSlave = pStudyWnd->GetSlaveIndex();
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//}
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

// To get the client area of series window with image windows. This function is added because of cscrollbar
CRect CSeriesWnd::GetClientImageRect(CRect rtClient)
{
	
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		CRect rtImageDisplay;
		rtImageDisplay = rtClient;
		rtImageDisplay.right = rtClient.right - m_nScrollbarWidth - m_nFavoriteWidth;
		rtImageDisplay.top = rtClient.top + m_nSeriesTitleHeight;
		return rtImageDisplay;
	}
	return CRect(0, 0, 0, 0);
}

// need to control scrollbar position on window
CRect CSeriesWnd::GetScrollRect(CRect rtClient)
{
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		CRect rtScrollbar;
		rtScrollbar = rtClient;
		rtScrollbar.left = rtClient.right - m_nScrollbarWidth;
		m_rtScrollbar = rtScrollbar;
		return rtScrollbar;
	}
	return CRect(0, 0, 0, 0);
}

CRect CSeriesWnd::GetComboLayoutRect(CRect rtClient, int nType)
{
	int nDistFromTop = 4;
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		if (nType == 0)
		{
			CRect rtComboLayout;
			rtComboLayout = rtClient;
			rtComboLayout.left = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx;
			rtComboLayout.top = rtClient.top + nDistFromTop;
			rtComboLayout.right = rtClient.right - m_nScrollbarWidth - 2;
			rtComboLayout.bottom = 200;
			//rtComboLayout.bottom = m_szComboLayout.cy;
			return rtComboLayout;
		}
		else if (nType == SERIES_COMBO)
		{
			CRect rtComboLayout;
			rtComboLayout = rtClient;
			rtComboLayout.left = rtClient.left + 5;
			rtComboLayout.top = rtClient.top + nDistFromTop;
			rtComboLayout.right = rtClient.left + 230;
			rtComboLayout.bottom = 200;
			//rtComboLayout.bottom = m_szComboLayout.cy;
			return rtComboLayout;
		}
		else if (nType == 100)
		{
			CRect rtComboLayout;
			rtComboLayout = rtClient;
			rtComboLayout.left = rtClient.left + 235;
			rtComboLayout.top = rtClient.top + nDistFromTop;
			rtComboLayout.right = rtClient.left + 300;
			rtComboLayout.bottom = m_nSeriesTitleHeight - 1;
			//rtComboLayout.bottom = m_szComboLayout.cy;
			return rtComboLayout;
		}
		else if (nType == 200)
		{
			CRect rtComboLayout;
			rtComboLayout = rtClient;
			rtComboLayout.left = rtClient.left + 305;
			rtComboLayout.top = rtClient.top + nDistFromTop;
			rtComboLayout.right = rtClient.left + 370;
			rtComboLayout.bottom = m_nSeriesTitleHeight - 1;
			//rtComboLayout.bottom = m_szComboLayout.cy;
			return rtComboLayout;
		}

	}
	return CRect(0, 0, 0, 0);
}

CRect CSeriesWnd::GetCheckLayout(int nType, CRect rtClient)
{
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		CRect rtCheckLayout(0, 0, 0, 0);
		if (nType == 1)
		{
			rtCheckLayout.left = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth*nType);
			rtCheckLayout.top = rtClient.top + 2;
			rtCheckLayout.right = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth * (nType - 1));
			rtCheckLayout.bottom = rtClient.top + m_nSeriesTitleHeight - 2;
		}
		else if (nType == 2)
		{
			rtCheckLayout.left = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth * nType);
			rtCheckLayout.top = rtClient.top + 2;
			rtCheckLayout.right = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth * (nType - 1));
			rtCheckLayout.bottom = rtClient.top + m_nSeriesTitleHeight - 2;
		}
		else if (nType == 3)
		{
			rtCheckLayout.left = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth * nType) - 30;
			rtCheckLayout.top = rtClient.top + 2;
			rtCheckLayout.right = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx - (m_nCheckWidth * (nType - 1)) - 20;
			rtCheckLayout.bottom = rtClient.top + m_nSeriesTitleHeight - 2;
		}
		return rtCheckLayout;
	}
	return CRect(0, 0, 0, 0);
}

void CSeriesWnd::OnSelChange(CString strLayout)
{
	if (strLayout.GetLength() > 0)
	{
		int nRow = 0, nCol = 0, nPosX = 0, nLength = 0;
		CString str, strRow, strCol;
		strLayout.Trim(_T(' '));
		strLayout.MakeUpper();

		nLength = strLayout.GetLength();
		nPosX = strLayout.Find(_T('X'));
		strRow = strLayout.Left(nPosX);
		strCol = strLayout.Right(nLength - (nPosX + 1));
		strRow.Trim(_T(' '));
		strCol.Trim(_T(' '));
		nRow = _tstoi(strRow);
		nCol = _tstoi(strCol);

		ChangeImageLayout(nRow, nCol);
		SetUniImageWnd();
	}
}

void CSeriesWnd::ChangeImageLayout(int nRow, int nCol, BOOL bReturn)
{
	if (bReturn == TRUE)
	{
		if (m_bImageLayoutReturn == TRUE)
		{
			nRow = m_nOldRow;
			nCol = m_nOldCol;
			m_bImageLayoutReturn = FALSE;
		}
		else // FALSE
		{
			m_nOldRow = m_nRow;
			m_nOldCol = m_nCol;

			m_bImageLayoutReturn = TRUE;
		}
	}
	else
	{
		m_bImageLayoutReturn = FALSE;
	}

	if ((nRow > 0 && nCol > 0) && (nRow < 10 && nCol < 10))
	{
		if (m_bInitialized)
		{
			CRect rt, rtResult, rtScroll;
			CImageWnd* pImageWnd = NULL;
			GetClientRect(&rt);

			m_ImageLayout.SetImageRow(nRow);
			m_ImageLayout.SetImageCol(nCol);

			m_nRow = nRow;
			m_nCol = nCol;

			m_ImageLayout.RecalLayout(GetClientImageRect(rt));

			ExpandImageWndNo(nRow, nCol);
			int nCount = 0;
			nCount = GetImageWndNum();
			for (int i = 0; i < nCount; i++)
			{
				pImageWnd = GetImageWnd(i);
				rtResult = m_ImageLayout.GetImageRect(i);
				rtResult.DeflateRect(1, 1);
				if (pImageWnd != NULL)
				{
					pImageWnd->MoveWindow(&rtResult);
				}
			}

			m_Scrollbar.MoveWindow(GetScrollRect(rt));
			m_pComboLayout->MoveWindow(GetComboLayoutRect(rt));
			//int nIndex = m_LayoutComboManager.GetLayoutIndex(nRow, nCol);
			//m_pComboLayout->SetCurSel(nIndex);
			// delete all
			nCount = m_pComboLayout->GetCount();
			for (int i = nCount - 1; i >= 0; i--)
			{
				m_pComboLayout->DeleteString(i);
			}
			CString strLayout;
			strLayout.Format(L"%dx%d", nRow, nCol);
			m_pComboLayout->AddString(strLayout);
			m_pComboLayout->SetCurSel(0);
			//Invalidate(TRUE);
			InvalidateRect(m_rtImageWndArea, FALSE);
			m_nCurPage = CalCurPage(nRow, nCol);

		}
	}
}

BOOL CSeriesWnd::ExpandImageWndNo(int nRow, int nCol)
{
	int nRequestedImageWndNo = nRow * nCol;
	if (nRequestedImageWndNo > m_nImageWndNo)
	{
		int nDiff = nRequestedImageWndNo - m_nImageWndNo;
		CImageWnd* pImageWnd = NULL;
		for (int i = 0; i < nDiff; i++)
		{
			pImageWnd = new CImageWnd;
			pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10000 + i, NULL);
			if (m_nType == PREVIEW)
			{
				pImageWnd->SetViewMode(PREVIEW);
			}
			AddImageWnd(pImageWnd);
		}
		m_nImageWndNo = nRequestedImageWndNo;
	}
	return TRUE;
}

int CSeriesWnd::CalCurPage(int nRow, int nCol)
{
	int nImageNumOnPage = nRow * nCol;
	int nPageResult = m_nImageStart / nImageNumOnPage;
	if (m_nImageStart % nImageNumOnPage != 0)
	{
		nPageResult += 1;
	}
	return nPageResult;
}

BOOL CSeriesWnd::SetUniImageManager(CUniImageManager* pUniImageManager)
{
	if (pUniImageManager != NULL)
	{
		m_pUniImageManager = pUniImageManager;

		SetUniImageWnd();

		return TRUE;
	}
	return FALSE;
}

BOOL CSeriesWnd::SetUniImageWnd()
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->GetImageNum() > 0)
		{
			m_nImageNumOnPage = m_nRow * m_nCol;
			m_nImageNum = m_pUniImageManager->GetImageNum();
			m_nPageNum = GetPageNum(m_nImageNum, m_nImageNumOnPage);
			m_nImageNumOnLastPage = GetImageNumOnLastPage(m_nImageNum, m_nImageNumOnPage);

			m_Scrollbar.SetScrollRange(0, m_nPageNum - 1, FALSE);
			m_Scrollbar.SetScrollPos(m_nCurPage - 1, FALSE);

			// m_nCurPage starts from 1.
			m_nImageStart = ((m_nCurPage - 1) * m_nImageNumOnPage) + 1;
			if (m_nCurPage == m_nPageNum)
				m_nImageEnd = ((m_nCurPage - 1) * m_nImageNumOnPage) + m_nImageNumOnLastPage;
			if (m_nCurPage < m_nPageNum)
				m_nImageEnd = m_nCurPage * m_nImageNumOnPage;

			int nIndex = 1;
			POSITION posImg = NULL, posIter = NULL, posWnd = NULL;
			CObList* pImageList = NULL;

			pImageList = m_pUniImageManager->GetImageList();
			posWnd = m_ImageWndList.GetHeadPosition();
			posImg = pImageList->GetHeadPosition();

			// empty image ptr in CImageWnd
			EmptyImagePtr();
			int nImageStart = m_nImageStart;
			while (posImg)
			{
				if (nIndex++ == nImageStart)
				{
					break;
				}
				pImageList->GetNext(posImg);
			}

			while (posWnd)
			{
				CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(posWnd);
				if (pImageWnd != NULL)
				{
					if (IsWindow(pImageWnd->GetSafeHwnd()))
					{
						if (posImg != NULL)
						{
							CUniImage* pUniImage = (CUniImage*)pImageList->GetNext(posImg);
							if (pUniImage != NULL)
							{
								pImageWnd->SetUniImagePointer(pUniImage);
								if (pUniImage->m_pObjectContent != NULL)
									TRACE(L"%s | %s | %d \n", pUniImage->m_pObjectContent->m_strLocalFile, pUniImage->m_pObjectContent->m_strFilename, pUniImage->m_pObjectContent->m_nImageNo);
//								pImageWnd->KillAllTimer();
								pImageWnd->Invalidate(FALSE);
							}
							if (nImageStart == m_nImageEnd)
							{
								//Invalidate(TRUE);
								break;
							}
							nImageStart++;
						}
						else
							break;
					}
				}
			}
			while (posWnd)
			{
				CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(posWnd);
				if (pImageWnd != NULL)
				{
					if (IsWindow(pImageWnd->GetSafeHwnd()))
					{
						pImageWnd->SetUniImagePointer(NULL);
						pImageWnd->Invalidate(TRUE);
					}
				}
			}
		}
		//Invalidate(FALSE);
	}
	return FALSE;
}

int CSeriesWnd::GetPageNum(int nImageNum, int nImageNumOnPage)
{
	int nPageNum = 0;
	if (nImageNum > 0 && nImageNumOnPage > 0)
	{
		if (nImageNum == nImageNumOnPage)
		{
			nPageNum = nImageNum / nImageNumOnPage;
		}
		else if (nImageNum > nImageNumOnPage)
		{
			int nResult = 0, nAdditional = 0;
			nResult = nImageNum / nImageNumOnPage;
			nAdditional = nImageNum % nImageNumOnPage;
			if (nAdditional != 0)
			{
				nPageNum = nResult + 1;
			}
			else
				nPageNum = nResult;
		}
		else if (nImageNum < nImageNumOnPage)
		{
			nPageNum = 1;
		}
	}
	return nPageNum;
}

int CSeriesWnd::GetImageNumOnLastPage(int nImageNum, int nImageNumOnPage)
{
	int nLastPageImageNum = 0;
	if (nImageNum > 0 && nImageNumOnPage > 0)
	{
		if (nImageNum == nImageNumOnPage)
		{
			nLastPageImageNum = nImageNumOnPage;
		}
		else if (nImageNum > nImageNumOnPage)
		{
			nLastPageImageNum = nImageNum % nImageNumOnPage;
			if (nLastPageImageNum == 0)
			{
				nLastPageImageNum = nImageNumOnPage;
			}
		}
		else if (nImageNum < nImageNumOnPage)
		{
			nLastPageImageNum = nImageNum;
		}
	}
	return nLastPageImageNum;
}

void CSeriesWnd::EmptyImagePtr()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				pImageWnd->m_pUniImage = NULL;
			}
		}
	}
}

void CSeriesWnd::ResetImageSelection()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->m_pUniImage->m_bSelected = FALSE;
					pImageWnd->m_bWndSelected = FALSE;
					m_bAllInvalidate = TRUE;
					pImageWnd->Invalidate(TRUE);
					pImageWnd->UpdateWindow();

				}
			}
		}
	}
	if (m_pUniImageManager != NULL)
	{
		CObList* pImageList = m_pUniImageManager->GetImageList();
		POSITION pos = pImageList->GetHeadPosition();
		while (pos)
		{
			CUniImage* pImage = (CUniImage*)pImageList->GetNext(pos);
			if (pImage != NULL)
			{
				pImage->m_bSelected = FALSE;
			}
		}
	}
	if (m_nType == IMAGEVIEW)
	{
		if (m_pBtnCheckSelectAll != NULL)
		{
			if (m_pBtnCheckSelectAll->GetCheck() > 0)
			{
				m_pBtnCheckSelectAll->SetCheck(FALSE);
			}
		}
	}
}

void CSeriesWnd::AllImageWndInvalidate(BOOL bErase)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->Invalidate(bErase);

				}
			}
		}
	}
}

BOOL CSeriesWnd::SetSeries(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		m_pSeries = pSeries;
		m_nCurPage = 1;
		if (SetImage(pSeries) == TRUE)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CSeriesWnd::SetMergeSeries(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		m_pSeries = pSeries;
		m_nCurPage = 1;
		if (SetMergeImage(pSeries) == TRUE)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CSeriesWnd::SetMergeImage(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		if (m_pUniImageManager == NULL)
		{
			m_pUniImageManager = new CUniImageManager;
		}

		//m_pUniImageManager->ResetImageLink();

		CImageObject* pIO = NULL;
		int nCount = pSeries->GetImageNum();

		for (int i = 0; i < nCount; i++)
		{
			pIO = pSeries->GetImageObject(i);
			if (pIO->m_pUniImage != NULL)
			{
				if (m_nType == IMAGEVIEW)
				{
					m_pUniImageManager->AddImage(pIO->m_pUniImage);
				}
				else if (m_nType == PREVIEW)
				{
					m_pUniImageManager->AddImage(pIO->m_pUniThumb);
				}
			}
		}
		Invalidate();
		return TRUE;
	}
	return FALSE;
}

BOOL CSeriesWnd::SetImage(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		if (m_pUniImageManager == NULL)
		{
			m_pUniImageManager = new CUniImageManager;
		}

		m_pUniImageManager->ResetImageLink();

		CImageObject* pIO = NULL;
		int nCount = pSeries->GetImageNum();

		for (int i = 0; i < nCount; i++)
		{
			pIO = pSeries->GetImageObject(i);
			if (pIO->m_pUniImage != NULL)
			{
				if (m_nType == IMAGEVIEW)
				{
					m_pUniImageManager->AddImage(pIO->m_pUniImage);
				}
				else if (m_nType == PREVIEW)
				{
					m_pUniImageManager->AddImage(pIO->m_pUniThumb);
				}
			}
		}
		Invalidate();
		return TRUE;
	}
	return FALSE;
}
BOOL CSeriesWnd::ResetImageLink()
{
	if (m_pUniImageManager != NULL)
	{
		m_pUniImageManager->ResetImageLink();
		return TRUE;
	}
	return FALSE;
}
BOOL CSeriesWnd::ChangeComboLayout(int nRow, int nCol)
{
	return TRUE;
}

BOOL CSeriesWnd::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	return TRUE;
}


BOOL CSeriesWnd::ChangeSeries(int nSeriesNo)
{
	if (m_nType == IMAGEVIEW)
	{
		m_nCurPage = 1;
		UnSelectAll();
		SetUniImageWnd();
		((CStudyWnd*)GetParent())->SetSeries(m_nSeriesWndNo, nSeriesNo);
		//((CStudyWnd*)GetParent())->ApplyLayout(this);
		if (m_pBtnCheckSelectAll != NULL)
		{
			if (m_pBtnCheckSelectAll->GetCheck() == BST_CHECKED)
				SelectAll();
		}
	}
	//else if (m_nType == PREVIEW)
	//{
	//	m_nCurPage = 1;
	//	SetUniImageWnd();
	//	((CWorklistPreviewWnd*)GetParent())->SetSeries(m_nSeriesWndNo, nSeriesNo);
	//}
	return TRUE;
}

BOOL CSeriesWnd::SetScoutScroll()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->SetScoutInfo();

				}
			}
		}
		return TRUE;
	}
	return FALSE;
}
void CSeriesWnd::KillPlayTimer()
{
//	POSITION pos = NULL;
//	pos = m_ImageWndList.GetHeadPosition();
//	while (pos)
//	{
//		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
//		if (pImageWnd != NULL)
//		{
//			if (IsWindow(pImageWnd->GetSafeHwnd()))
//			{
///				pImageWnd->KillAllTimer();
//			}
//		}
//	}
}


void CSeriesWnd::CreateFreeLayout(int nType)
{
	if (m_pFreeLayoutWnd == NULL)
	{
		m_pFreeLayoutWnd = new CFreeLayoutWnd;
		m_pFreeLayoutWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3500, NULL);
		m_pFreeLayoutWnd->m_nType = 3;
		m_pFreeLayoutWnd->ShowWindow(SW_SHOW);
		m_pFreeLayoutWnd->MoveWindow(m_rtFreeLayoutWnd);
		m_pFreeLayoutWnd->SetFocus();
		m_pFreeLayoutWnd->SetCapture();
	}
	else
	{
		m_pFreeLayoutWnd->DestroyWindow();
		m_pFreeLayoutWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3500, NULL);
		m_pFreeLayoutWnd->m_nType = 3;
		m_pFreeLayoutWnd->ShowWindow(SW_SHOW);
		m_pFreeLayoutWnd->MoveWindow(m_rtFreeLayoutWnd);
		m_pFreeLayoutWnd->SetFocus();
		m_pFreeLayoutWnd->SetCapture();
	}
}

LRESULT CSeriesWnd::OnFreeLayoutSelected(WPARAM wParam, LPARAM lParam)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nRow = wParam, nCol = lParam;

	((CStudyWnd*)GetParent())->ChangeSeriesLayout(nRow, nCol);

	//ChangeImageLayout(nRow, nCol);

	//SetUniImageWnd();

	//// delete all
	//int nCount = m_pComboLayout->GetCount();
	//for (int i = nCount - 1; i >= 0; i--)
	//{
	//	m_pComboLayout->DeleteString(i);
	//}
	//CString strLayout;
	//strLayout.Format(L"%dx%d", nRow, nCol);
	//m_pComboLayout->AddString(strLayout);
	//m_pComboLayout->SetCurSel(0);
	return 0;
}

afx_msg void CSeriesWnd::OnDropdownFreeLayout()
{
	CreateFreeLayout(0);
}

afx_msg void CSeriesWnd::OnSetfocusFreeLayout()
{
	CreateFreeLayout(0);
}
void CSeriesWnd::SetPage(int nPage)
{
	if (nPage > -1 && nPage < m_nPageNum)
	{
		m_nCurPage = nPage;
		m_Scrollbar.Invalidate(FALSE);
		SetUniImageWnd();
	}
}
void CSeriesWnd::PageUp()
{
	if (m_nCurPage > 1)
		m_nCurPage -= 1;
	else
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		if (pBox->m_pUserProfile->m_VD.m_bLoopImageScroll == TRUE)
		{
			m_nCurPage = m_nPageNum;
		}
	}
	m_Scrollbar.Invalidate(FALSE);
	SetUniImageWnd();

	//	InvalidateRect(m_rtScrollbar, FALSE);

	SetScoutScroll();
}
void CSeriesWnd::PageDown()
{
	if (m_nCurPage < m_nPageNum)
		m_nCurPage += 1;
	else
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		if (pBox->m_pUserProfile->m_VD.m_bLoopImageScroll == TRUE)
		{
			m_nCurPage = 1;
		}
	}

	SetUniImageWnd();
	m_Scrollbar.Invalidate(FALSE);
	//InvalidateRect(m_rtScrollbar, FALSE);

	SetScoutScroll();
}

afx_msg void CSeriesWnd::OnCheckSelectAll()
{
	BOOL bCheck = FALSE;
	if (m_pBtnCheckSelectAll->GetCheck() > 0)
	{
		bCheck = TRUE;
		m_pBtnCheckSelectAll->SetChecked(!m_pBtnCheckSelectAll->GetChecked());
	}
	else
	{
		bCheck = FALSE;
		m_pBtnCheckSelectAll->SetChecked(!m_pBtnCheckSelectAll->GetChecked());
	}
		

	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
		{
			int nCount = m_pUniImageManager->GetImageNum();

			for (int i = 0; i < nCount; i++)
			{
				POSITION pos = m_pUniImageManager->m_pUniImageList->GetHeadPosition();
				while (pos)
				{
					CUniImage* pUniImage = (CUniImage*)m_pUniImageManager->m_pUniImageList->GetNext(pos);
					pUniImage->m_bSelected = bCheck;
				}
			}
		}
	}
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->m_bWndSelected = bCheck;
					pImageWnd->Invalidate(FALSE);
				}
			}
		}
	}
}

afx_msg void CSeriesWnd::OnCheckShowInfo()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->Invalidate(FALSE);
				}
			}
		}
	}
}

afx_msg void CSeriesWnd::OnCheckSync()
{
	int a = 3;
}

afx_msg void CSeriesWnd::OnBtnHistory()
{
	//CExamHistoryDlg dlg(this);
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(this->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	dlg.m_pStudy = pStudyWnd->m_pStudy;
	//	if (pStudyWnd->m_pStudy->m_pExamHistory != NULL)
	//	{
	//		int nCount = pStudyWnd->m_pStudy->m_pExamHistory->GetSize();
	//		for (int i = 0; i < nCount; i++)
	//		{
	//			CStudy* pStudy = pStudyWnd->m_pStudy->m_pExamHistory->GetStudy(i);
	//			dlg.AddStudy(pStudy);
	//		}
	//	}
	//}
	//dlg.DoModal();
}
afx_msg void CSeriesWnd::OnBtnWorklistCall()
{
	/*((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrm->ShowWindow(SW_SHOW);*/
}

void CSeriesWnd::ApplySelectAll(CUniImage* pUniImage, CAction act)
{
	if (pUniImage != NULL)
	{
		int nCount = 0, nIndex = 0;
		if (m_pBtnCheckSelectAll != NULL)
		{
			if (m_pBtnCheckSelectAll->GetCheck() > 0)
			{
				CCoordinateMsg msg = pUniImage->PackCoordinateMsg();
				if (m_pUniImageManager != NULL)
				{
					if (m_pUniImageManager->m_pUniImageList != NULL)
					{
						POSITION pos = m_pUniImageManager->m_pUniImageList->GetHeadPosition();
						while (pos)
						{

							CUniImage* pUniImageT = (CUniImage*)m_pUniImageManager->m_pUniImageList->GetNext(pos);
							if (pUniImage != pUniImageT)
							{
								nCount = m_pUniImageManager->m_pUniImageList->GetCount();

								//pUniImageT->SetCoordinateMsg(msg);
								pUniImageT->SetUserControl(1);
								if (act.m_bZoom)
								{
									pUniImageT->SetZoom(TRUE);
									pUniImageT->m_fZoomRate = act.m_fZoomRate;
									pUniImageT->m_ptClickZoomStart = act.m_ptZoomClickStart;
								}
								if (act.m_bPan)
								{
									pUniImageT->m_ptPanMove = act.m_ptPanMove;
									pUniImageT->m_fPanMoveX = act.m_fPanMoveX;
									pUniImageT->m_fPanMoveY = act.m_fPanMoveY;
								}
								if (act.m_bInverse)
								{
									pUniImageT->InverseImage(TRUE);
								}
								if (act.m_bFit)
								{
									pUniImageT->Fit(act.m_rtClient);
								}
								if (act.m_bFlip)
								{
									pUniImageT->FlipImage(FALSE);
								}
								if (act.m_bReverse)
								{
									pUniImageT->ReverseImage(FALSE);
								}
								if (act.m_bRotate)
								{
									pUniImageT->Rotate90(TRUE);
								}
								if (act.m_bRotateC)
								{
									pUniImageT->Rotate90C(TRUE);
								}
								if (act.m_bWindowWL)
								{
									if (pUniImageT->m_nWWidth != act.m_nWWidth || pUniImageT->m_nWLevel != act.m_nWLevel)
									{
										pUniImageT->SetWindowLevel(act.m_nWWidth, act.m_nWLevel);
									}
								}
								pUniImageT->CalDisplayRect(act.m_rtClient);
							}
						}

					}
				}
				SetUniImageWnd();
				POSITION pos = NULL;
				pos = m_ImageWndList.GetHeadPosition();
				while (pos)
				{
					CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
					if (pImageWnd != NULL)
					{
						if (IsWindow(pImageWnd->GetSafeHwnd()))
						{
							if (pImageWnd->m_pUniImage != NULL)
							{
								pImageWnd->Invalidate(FALSE);
							}
						}
					}
				}
			}
			else
			{
				CCoordinateMsg msg = pUniImage->PackCoordinateMsg();
				if (m_pUniImageManager != NULL)
				{
					if (m_pUniImageManager->m_pUniImageList != NULL)
					{
						POSITION pos = m_pUniImageManager->m_pUniImageList->GetHeadPosition();
						while (pos)
						{

							CUniImage* pUniImageT = (CUniImage*)m_pUniImageManager->m_pUniImageList->GetNext(pos);
							if (pUniImage != pUniImageT && pUniImageT->m_bSelected == TRUE)
							{
								nCount = m_pUniImageManager->m_pUniImageList->GetCount();

								//pUniImageT->SetCoordinateMsg(msg);
								pUniImageT->SetUserControl(1);
								if (act.m_bZoom)
								{
									pUniImageT->SetZoom(TRUE);
									pUniImageT->m_fZoomRate = act.m_fZoomRate;
									pUniImageT->m_ptClickZoomStart = act.m_ptZoomClickStart;
								}
								if (act.m_bPan)
								{
									pUniImageT->m_ptPanMove = act.m_ptPanMove;
									pUniImageT->m_fPanMoveX = act.m_fPanMoveX;
									pUniImageT->m_fPanMoveY = act.m_fPanMoveY;
								}
								if (act.m_bInverse)
								{
									pUniImageT->InverseImage(FALSE);
								}
								if (act.m_bFit)
								{
									pUniImageT->Fit(act.m_rtClient);
								}
								if (act.m_bFlip)
								{
									pUniImageT->FlipImage(FALSE);
								}
								if (act.m_bReverse)
								{
									pUniImageT->ReverseImage(FALSE);
								}
								if (act.m_bRotate)
								{
									pUniImageT->Rotate90(TRUE);
								}
								if (act.m_bRotateC)
								{
									pUniImageT->Rotate90C(TRUE);
								}
								if (act.m_bWindowWL)
								{
									if (pUniImageT->m_nWWidth != act.m_nWWidth || pUniImageT->m_nWLevel != act.m_nWLevel)
									{
										pUniImageT->SetWindowLevel(act.m_nWWidth, act.m_nWLevel);
									}
								}
								pUniImageT->CalDisplayRect(act.m_rtClient);
							}
						}

					}
				}
				SetUniImageWnd();
				POSITION pos = NULL;
				pos = m_ImageWndList.GetHeadPosition();
				while (pos)
				{
					CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
					if (pImageWnd != NULL)
					{
						if (IsWindow(pImageWnd->GetSafeHwnd()))
						{
							if (pImageWnd->m_pUniImage != NULL)
							{
								pImageWnd->Invalidate(FALSE);
							}
						}
					}
				}
			}
		}
	}
}

BOOL CSeriesWnd::SyncGetCheck()
{
	if (m_pBtnCheckSyncScroll != NULL)
	{
		return m_pBtnCheckSyncScroll->GetCheck();
	}
	return FALSE;
}

BOOL CSeriesWnd::DemographicGetCheck()
{
	if (m_nType == PREVIEW)
		return TRUE;

	if (m_pBtnCheckShowDemographic != NULL)
	{
		// currently no UI (check) for show demographic.
		//return m_pBtnCheckShowDemographic->GetCheck();
		return TRUE;
	}
	return FALSE;
}

BOOL CSeriesWnd::SelectAllGetCheck()
{
	if (m_pBtnCheckSelectAll != NULL)
	{
		return m_pBtnCheckSelectAll->GetCheck();
	}
	return FALSE;
}

BOOL CSeriesWnd::ClearImageWnd()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow((pImageWnd->GetSafeHwnd())))
			{
				pImageWnd->m_pUniImage = NULL;
				pImageWnd->Invalidate();
			}
		}
	}
	return TRUE;
}
//
//void CSeriesWnd::OnViewWorklist()
//{
//	// TODO: Add your command handler code here
//	int a = 0;
//}

BOOL CSeriesWnd::SelectAll()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->m_pUniImage->m_bSelected = TRUE;
					pImageWnd->m_bWndSelected = TRUE;
					m_bAllInvalidate = FALSE;
					pImageWnd->Invalidate(TRUE);
					pImageWnd->UpdateWindow();

				}
			}
		}
	}
	if (m_pUniImageManager != NULL)
	{
		CObList* pImageList = m_pUniImageManager->GetImageList();
		POSITION pos = pImageList->GetHeadPosition();
		while (pos)
		{
			CUniImage* pImage = (CUniImage*)pImageList->GetNext(pos);
			if (pImage != NULL)
			{
				pImage->m_bSelected = TRUE;
			}
		}
	}
	return TRUE;
}

BOOL CSeriesWnd::UnSelectAll()
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
		{
			int nCount = m_pUniImageManager->GetImageNum();

			for (int i = 0; i < nCount; i++)
			{
				POSITION pos = m_pUniImageManager->m_pUniImageList->GetHeadPosition();
				while (pos)
				{
					CUniImage* pUniImage = (CUniImage*)m_pUniImageManager->m_pUniImageList->GetNext(pos);
					pUniImage->m_bSelected = FALSE;
				}
			}
		}
	}
	return TRUE;
}

BOOL CSeriesWnd::SetSeriesDesc(CString strSeriesDesc)
{
	if (strSeriesDesc.GetLength() > 0)
		m_pSeriesSelectCombo->AddString(strSeriesDesc);
	else
	{
		m_pSeriesSelectCombo->AddString(L"N/A");
	}

	return TRUE;
}

BOOL CSeriesWnd::RemoveAllSeriesDesc()
{
	m_pSeriesSelectCombo->ResetContent();
	m_pSeriesSelectCombo->AddString(L"Select Series");
	return TRUE;
}

void CSeriesWnd::OnSelChangeSeriesSelect()
{
	if (m_nType == PREVIEW)
	{
		//CString strSeriesDesc;
		//int nCurSel = m_pSeriesSelectCombo->GetCurSel();
		//if (nCurSel > 0)
		//{
		//	m_pSeriesSelectCombo->GetLBText(nCurSel, strSeriesDesc);
		//	nCurSel -= 1; // becasue of string "series select" is located as 0
		//				  //		((CWorklistPreviewWnd*)GetParent())->UpdateImagePreview(NULL);
		//				  //((CWorklistPreviewWnd*)GetParent())->SetSeries(0, nCurSel);
		//	((CWorklistPreviewWnd*)GetParent())->SetSeries(0, strSeriesDesc);
		//	((CWorklistPreviewWnd*)GetParent())->Invalidate();
		//}
	}
	else if (m_nType == IMAGEVIEW)
	{
		CString strSeriesDesc;
		int nCurSel = m_pSeriesSelectCombo->GetCurSel();
		if (nCurSel > 0)
		{
			m_pSeriesSelectCombo->GetLBText(nCurSel, strSeriesDesc);
			nCurSel -= 1; // becasue of string "series select" is located as 0
						  //		((CWorklistPreviewWnd*)GetParent())->UpdateImagePreview(NULL);
			strSeriesDesc.MakeUpper();
			if (strSeriesDesc == "MERGE SERIES")
			{
				((CStudyWnd*)GetParent())->SetMergeSeries(m_nSeriesWndNo, nCurSel);
			}
			else
			{
				((CStudyWnd*)GetParent())->SetSeries(m_nSeriesWndNo, nCurSel);
			}

			//((CWorklistPreviewWnd*)GetParent())->SetSeries(0, nCurSel);
			//((CWorklistPreviewWnd*)GetParent())->SetSeries(0, strSeriesDesc);
			//((CWorklistPreviewWnd*)GetParent())->Invalidate();
		}
	}
}
BOOL CSeriesWnd::SetCurSel(int nSel)
{
	if (m_nType == PREVIEW)
	{
		if (nSel >= 0 && nSel <= 30)
			m_pSeriesSelectCombo->SetCurSel(nSel);

		return TRUE;
	}
	else if (m_nType == IMAGEVIEW)
	{
		if (nSel >= 0 && nSel <= 30)
			m_pSeriesSelectCombo->SetCurSel(nSel);

		return TRUE;
	}
	return FALSE;
}
BOOL CSeriesWnd::SetCurSelByDesc(CString strDesc)
{
	CString strSeriesDesc;
	if (m_nType == PREVIEW)
	{
		int nSize = m_pSeriesSelectCombo->GetCount();

		for (int i = 0; i < nSize; i++)
		{
			m_pSeriesSelectCombo->GetLBText(i, strSeriesDesc);
			if (strDesc == strSeriesDesc)
			{
				SetCurSel(i);
			}
		}
		return TRUE;
	}
	else if (m_nType == IMAGEVIEW)
	{
		int nSize = m_pSeriesSelectCombo->GetCount();

		for (int i = 0; i < nSize; i++)
		{
			m_pSeriesSelectCombo->GetLBText(i, strSeriesDesc);
			if (strDesc == strSeriesDesc)
			{
				SetCurSel(i);
			}
		}
		return TRUE;
	}
	return FALSE;
}

CImageWnd* CSeriesWnd::GetSelectedImageWnd()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		if(pImageWnd != NULL)
		{
			if (pImageWnd->m_bWndSelected == TRUE)
			{
				return pImageWnd;
			}
		}
	}
	return NULL;
}

void CSeriesWnd::ReplaceUniImage(CUniImage* pOldImage, CUniImage* pNewImage, BOOL bDelete)
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
		{
			int nCount = m_pUniImageManager->GetImageNum();

			for (int i = 0; i < nCount; i++)
			{
				POSITION pos = m_pUniImageManager->m_pUniImageList->GetHeadPosition();
				while (pos)
				{
					POSITION oldPos = NULL;
					oldPos = pos;
					CUniImage* pUniImage = (CUniImage*)m_pUniImageManager->m_pUniImageList->GetNext(pos);
					if (pUniImage == pOldImage)
					{
						if (bDelete == TRUE)
						{
							pUniImage->DeleteImage();
							delete pUniImage;
						}
						m_pUniImageManager->m_pUniImageList->SetAt(oldPos, pNewImage);
						//pUniImage = pNewImage;
						break;
					}
				}
			}
		}
	}
}