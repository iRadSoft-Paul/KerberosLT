// PrintSeriesWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "PrintSeriesWnd.h"
#include "StudyWnd.h"
#include "ImageWnd.h"
#include "definition.h"
#include "UniImageManager.h"
#include "UniImage.h"
#include "Series.h"
#include "ImageObject.h"
//#include "UniComboBox.h"
#include "LayoutComboBox.h"
#include "MainFrm.h"
// CPrintSeriesWnd

IMPLEMENT_DYNAMIC(CPrintSeriesWnd, CWnd)

CPrintSeriesWnd::CPrintSeriesWnd()
{
	m_nDefaultImageWndRow = 2;
	m_nDefaultImageWndCol = 2;
	m_nImageWndNo = m_nDefaultImageWndRow * m_nDefaultImageWndCol;
	m_bInitialized = FALSE;
	m_nRow = 1;
	m_nCol = 1;
	m_nScrollbarWidth = 0;
	m_nSeriesTitleHeight = 0;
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
	m_pImageWnd_DICOMPrint = NULL;
}

CPrintSeriesWnd::~CPrintSeriesWnd()
{
	Clean();
}


BOOL CPrintSeriesWnd::Clean()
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
/*	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
		{
			m_pUniImageManager->m_pUniImageList->RemoveAll();
			delete m_pUniImageManager;
			m_pUniImageManager = NULL;
		}
	}
	*/
	DestoryAllImageWnd();
	m_ImageWndList.RemoveAll();
	if (m_pImageWnd_DICOMPrint != NULL)
	{
		m_pImageWnd_DICOMPrint->DestroyWindow();
		delete m_pImageWnd_DICOMPrint;
		m_pImageWnd_DICOMPrint = NULL;
	}
	return TRUE;
}

BEGIN_MESSAGE_MAP(CPrintSeriesWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_VSCROLL()
	ON_WM_MOUSEWHEEL()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()



// CPrintSeriesWnd message handlers




int CPrintSeriesWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	// TODO:  Add your specialized creation code here
	CImageWnd* pImageWnd = NULL;

	for (int i = 0; i < m_nImageWndNo; i++)
	{
		pImageWnd = new CImageWnd;
		//pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 3000 + i, NULL);
		pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3000 + i, NULL);
		pImageWnd->SetPrintMode(TRUE);
		AddImageWnd(pImageWnd);
	}
	//CS_HREDRAW | CS_VREDRAW
	m_ImageLayout.SetImageRow(m_nRow);
	m_ImageLayout.SetImageCol(m_nCol);

	m_pImageWnd_DICOMPrint = new CImageWnd;
	m_pImageWnd_DICOMPrint->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 4001, NULL);
	m_pImageWnd_DICOMPrint->SetPrintMode(FALSE);

	CRect rt, rtScroll;
	GetClientRect(&rt);
	//rt.DeflateRect(10, 10);

	m_ImageLayout.RecalLayout(GetClientImageRect(rt));

	// Scroll bar
	m_Scrollbar.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | SBS_VERT, CRect(0, 0, 0, 0), this, 3100);
	m_Scrollbar.SetScrollRange(0, 100);
	m_Scrollbar.SetScrollPos(0);

	//m_pComboLayout = new CUniComboBox;
	m_pComboLayout = new CLayoutComboBox;
	m_pComboLayout->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_BORDER | CBS_DROPDOWNLIST, GetComboLayoutRect(rt), this, 3101);
	//m_pComboLayout->Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_TABSTOP | CBS_DROPDOWN | CBS_SORT |
	//	CBS_HASSTRINGS | CBS_OWNERDRAWFIXED, GetComboLayoutRect(rt), this, 3101);
	//m_pComboLayout->SetFont(&m_pComboLayout->m_Font);
	
	if (m_pComboLayout->GetCount() == 0)
	{
		m_LayoutComboManager.AddLayoutCB(_T(" 1 x 1 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 1 x 2 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 2 x 1 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 2 x 2 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 2 x 3 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 3 x 2 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 3 x 3 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 4 x 1 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 4 x 2 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 4 x 3 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 1 x 4 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 2 x 4 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 3 x 4 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 4 x 4 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 5 x 5 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 6 x 6 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 7 x 7 "));
	//	m_LayoutComboManager.AddLayoutCB(_T(" 8 x 8 "));
		//m_LayoutComboManager.AddLayoutCB(_T(" 9 x 9 "));
		//m_LayoutComboManager.SortAsc();

		int nCount = m_LayoutComboManager.GetLayoutComboNum();
		for (int i = 0; i < nCount; i++)
		{
			m_pComboLayout->AddString(m_LayoutComboManager.GetLayoutString(i));
		}
		m_pComboLayout->SetCurSel(0);
	}
	
	m_bInitialized = TRUE;
	return 0;
}


void CPrintSeriesWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages

	CRect rtView;
	GetClientRect(&rtView);

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rtView);

	//brushTitle.CreateSolidBrush(RGB(40, 65, 110));
	//dc.SelectObject(&brushTitle);
	//dc.Rectangle(&rtTitle);
	dc.SelectObject(poldbrush);

}


void CPrintSeriesWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	if (m_bInitialized)
	{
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

		//m_Scrollbar.MoveWindow(GetScrollRect(rt));
		//m_pComboLayout->MoveWindow(GetComboLayoutRect(rt));
		CalImageWndArea(rt);
		Invalidate(TRUE);
	}
}


void CPrintSeriesWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: Add your message handler code here
	Clean();
}


void CPrintSeriesWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: Add your message handler code here and/or call default
	switch (nSBCode)
	{
	case SB_BOTTOM:			// Scroll to bottom.
		break;
	case SB_ENDSCROLL:		// End scroll.
		break;
	case SB_LINEDOWN:		// Scroll one line down.
		if (m_nCurPage < m_nPageNum)
			m_nCurPage += 1;
		SetUniImageWnd();
		InvalidateRect(m_rtScrollbar, FALSE);
		GetParent()->GetParent()->SendMessage(WM_PRINT_IMAGE_SCROLL_NEXT, 0, 0);
		break;
	case SB_LINEUP:			// Scroll one line up.
		if (m_nCurPage > 1)
			m_nCurPage -= 1;
		SetUniImageWnd();
		InvalidateRect(m_rtScrollbar, FALSE);
		GetParent()->GetParent()->SendMessage(WM_PRINT_IMAGE_SCROLL_PREV, 0, 0);
		break;
	case SB_PAGEDOWN:		// Scroll one page down.
		if (m_nCurPage < m_nPageNum)
			m_nCurPage += 1;
		SetUniImageWnd();
		InvalidateRect(m_rtScrollbar, FALSE);
		GetParent()->GetParent()->SendMessage(WM_PRINT_IMAGE_SCROLL_NEXT, 0, 0);
		break;
		break;
	case SB_PAGEUP:			// Scroll one page up.
		if (m_nCurPage > 1)
			m_nCurPage -= 1;
		SetUniImageWnd();
		InvalidateRect(m_rtScrollbar, FALSE);
		GetParent()->GetParent()->SendMessage(WM_PRINT_IMAGE_SCROLL_PREV, 0, 0);
		break;
	case SB_THUMBPOSITION:  // Scroll to the absolute position.The current position is provided in nPos.
		break;
	case SB_THUMBTRACK:		// Drag scroll box to specified position.The current position is provided in nPos.
		break;
	case SB_TOP:			// Scroll to top.
		break;
	default:
		break;
	}
	SetScoutScroll();
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CPrintSeriesWnd::OnPagePrev()
{
	if (m_nCurPage > 1)
		m_nCurPage -= 1;
	SetUniImageWnd();
	Invalidate(FALSE);
}

void CPrintSeriesWnd::OnPageNext()
{
	if (m_nCurPage < m_nPageNum)
		m_nCurPage += 1;
	SetUniImageWnd();
	Invalidate(FALSE);
}


CRect CPrintSeriesWnd::CalImageWndArea(CRect rtClient)
{
	m_rtImageWndArea = rtClient;

	m_rtImageWndArea.top = rtClient.top + m_nSeriesTitleHeight;

	return m_rtImageWndArea;
}

void CPrintSeriesWnd::AddImageWnd(CImageWnd* pImageWnd)
{
	if (pImageWnd != NULL)
	{
		//m_ImageWndList.AddTail((CObject*)pImageWnd);
		m_ImageWndList.AddTail((void*)pImageWnd);
	}

}

// nIndex starts from 1
CImageWnd* CPrintSeriesWnd::GetImageWnd(int nIndex)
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
BOOL CPrintSeriesWnd::DestoryImageWnd(int nIndex)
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

BOOL CPrintSeriesWnd::DestoryAllImageWnd()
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
			delete pImageWnd;
		}
		m_ImageWndList.RemoveAt(oldpos);
	}
	return TRUE;
}

int CPrintSeriesWnd::GetImageWndNum()
{
	int nSize = 0;
	nSize = m_ImageWndList.GetCount();
	return nSize;
}


// To get the client area of series window with image windows. This function is added because of cscrollbar
CRect CPrintSeriesWnd::GetClientImageRect(CRect rtClient)
{
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		CRect rtImageDisplay;
		rtImageDisplay = rtClient;
		rtImageDisplay.right = rtClient.right - m_nScrollbarWidth;
		rtImageDisplay.top = rtClient.top + m_nSeriesTitleHeight;
		return rtImageDisplay;
	}
	return CRect(0, 0, 0, 0);
}

// need to control scrollbar position on window
CRect CPrintSeriesWnd::GetScrollRect(CRect rtClient)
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

CRect CPrintSeriesWnd::GetComboLayoutRect(CRect rtClient)
{
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		CRect rtComboLayout;
		rtComboLayout = rtClient;
		rtComboLayout.left = rtClient.right - m_nScrollbarWidth - m_szComboLayout.cx;
		rtComboLayout.right = rtClient.right - m_nScrollbarWidth - 2;
		rtComboLayout.bottom = 200;
		//rtComboLayout.bottom = m_szComboLayout.cy;
		return rtComboLayout;
	}
	return CRect(0, 0, 0, 0);
}

void CPrintSeriesWnd::OnSelChange(CString strLayout)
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

void CPrintSeriesWnd::ChangeImageLayout(int nRow, int nCol)
{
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
			//m_Scrollbar.MoveWindow(GetScrollRect(rt));
			//m_pComboLayout->MoveWindow(GetComboLayoutRect(rt));
			int nIndex = m_LayoutComboManager.GetLayoutIndex(nRow, nCol);
			m_pComboLayout->SetCurSel(nIndex);

			//Invalidate(TRUE);
			InvalidateRect(m_rtImageWndArea, FALSE);
			m_nCurPage = CalCurPage(nRow, nCol);

		}
	}
}

BOOL CPrintSeriesWnd::ExpandImageWndNo(int nRow, int nCol)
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
			pImageWnd->SetPrintMode(TRUE);
			AddImageWnd(pImageWnd);
		}
		m_nImageWndNo = nRequestedImageWndNo;
	}
	return TRUE;
}

int CPrintSeriesWnd::CalCurPage(int nRow, int nCol)
{
	int nImageNumOnPage = nRow * nCol;
	int nPageResult = m_nImageStart / nImageNumOnPage;
	if (m_nImageStart % nImageNumOnPage != 0)
	{
		nPageResult += 1;
	}
	return nPageResult;
}


BOOL CPrintSeriesWnd::SetUniImageManager(CUniImageManager* pUniImageManager)
{
	if (pUniImageManager != NULL)
	{
		m_pUniImageManager = pUniImageManager;

		SetUniImageWnd();

		return TRUE;
	}
	return FALSE;
}

BOOL CPrintSeriesWnd::SetUniImageWnd()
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
								//pImageWnd->KillAllTimer();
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

int CPrintSeriesWnd::GetPageNum(int nImageNum, int nImageNumOnPage)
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

int CPrintSeriesWnd::GetImageNumOnLastPage(int nImageNum, int nImageNumOnPage)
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

void CPrintSeriesWnd::EmptyImagePtr()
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

void CPrintSeriesWnd::ResetImageSelection()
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
}

void CPrintSeriesWnd::AllImageWndInvalidate(BOOL bErase)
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

BOOL CPrintSeriesWnd::SetSeries(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		m_pSeries = pSeries;

		if (SetImage(pSeries) == TRUE)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CPrintSeriesWnd::SetImage(CSeries* pSeries)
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
			m_pUniImageManager->AddImage(pIO->m_pUniImage);
		}

		Invalidate();
		return TRUE;
	}
	return FALSE;
}

BOOL CPrintSeriesWnd::ChangeComboLayout(int nRow, int nCol)
{
	//m_pComboLayout->
	return TRUE;
}

BOOL CPrintSeriesWnd::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{

	return TRUE;
}


BOOL CPrintSeriesWnd::ChangeSeries(int nSeriesNo)
{
	m_nCurPage = 1;
	SetUniImageWnd();
	((CStudyWnd*)GetParent())->SetSeries(m_nSeriesWndNo, nSeriesNo);

	return TRUE;
}

BOOL CPrintSeriesWnd::SetScoutScroll()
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
void CPrintSeriesWnd::KillPlayTimer()
{
	//POSITION pos = NULL;
	//pos = m_ImageWndList.GetHeadPosition();
	//while (pos)
	//{
	//	CImageWnd* pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
	//	if (pImageWnd != NULL)
	//	{
	//		if (IsWindow(pImageWnd->GetSafeHwnd()))
	//		{
	//			pImageWnd->KillAllTimer();
	//		}
	//	}
	//}
}

BOOL CPrintSeriesWnd::OnMouseWheel(UINT nFlags, short zDelta, CPoint pt)
{
	// TODO: Add your message handler code here and/or call default
	OnVScroll(zDelta > 0 ? SB_PAGEUP : SB_PAGEDOWN, 0, NULL);
	return CWnd::OnMouseWheel(nFlags, zDelta, pt);
}

void CPrintSeriesWnd::PrintImages(CPaintDC* pDC, CSize szDiff, float fDisplayRateX, float fDisplayRateY, CRect rtClient)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CImageWnd* pImageWnd = NULL;
	int nPosition = 0;
	int nIndex = 0;
	while (pos)
	{
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		CRect rtImageWnd = m_ImageLayout.GetImageRect(nIndex++);
		
		rtImageWnd.left += rtClient.left;
		rtImageWnd.top += rtClient.top;
		rtImageWnd.right += rtClient.left;
		rtImageWnd.bottom += rtClient.top;
		//pImageWnd->DrawImage(pDC, rtImageWnd);
		pImageWnd->DrawImagePrint(pDC, rtImageWnd, szDiff, fDisplayRateX, fDisplayRateY, 0);
	}
}

void CPrintSeriesWnd::DICOM_PrintImages(CString strPagePath, BOOL bDrawAnnot, BOOL bDrawInfo)
{
	CRect rtPrintClient;
	CString strFilePath;
	POSITION pos = NULL;
	CImageWnd* pImageWnd = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	
	int nPosition = 0, nIndex = 0;
	/*
	strFilePath = ((CPhoenixApp*)AfxGetApp())->GetCurrentDirectoryW() + L"DICOMPrint\\" + strPageNo;
	_wmkdir(strFilePath);
	((CMainFrame*)AfxGetMainWnd())->RemoveAllDirectory(strFilePath, strFilePath); // delete all in the derectory before creating bmp images.
	*/
	while (pos)
	{
		CUniImage* pUniImage = NULL;
		pImageWnd = (CImageWnd*)m_ImageWndList.GetNext(pos);
		pUniImage = pImageWnd->m_pUniImage;
		if (pUniImage != NULL)
		{
			rtPrintClient.SetRectEmpty();
			m_pImageWnd_DICOMPrint->SetUniImagePointer(pUniImage);
			rtPrintClient.SetRect(0, -10000, pUniImage->m_nOriWidth, -10000 + pUniImage->m_nOriHeight);
			m_pImageWnd_DICOMPrint->MoveWindow(&rtPrintClient);
			m_pImageWnd_DICOMPrint->CreateBitmapForDICOMPrint(strPagePath, nIndex, bDrawAnnot, bDrawInfo);
			nIndex += 1;
		}
	}
}
void CPrintSeriesWnd::SetPageNum(int nPage)
{
	if (nPage > 0 && nPage <= m_nPageNum)
	{
		m_nCurPage = nPage;
		SetUniImageWnd();
		Invalidate(FALSE);
	}
}

void CPrintSeriesWnd::SetFirstPage()
{
	m_nCurPage = 1;
	SetUniImageWnd();
	Invalidate(FALSE);
}

void CPrintSeriesWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	SetFocus();
	CWnd::OnMouseMove(nFlags, point);
}
