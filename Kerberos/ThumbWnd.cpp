// ThumbWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ThumbWnd.h"
#include "ThumbImgWnd.h"
#include "UniImageManager.h"
#include "UniImage.h"
#include "Study.h"
#include "Series.h"
#include "UniImage.h"
#include "ImageWnd.h"
#include "ImageObject.h"
#include "UniDataBox.h"
#include "Userprofile.h"
#include "ExamBuilder.h"
#include "StudyWnd.h"

// CThumbWnd

extern CString g_strTempImage;

IMPLEMENT_DYNAMIC(CThumbWnd, CWnd)

CThumbWnd::CThumbWnd()
{
	m_nRow = 1;
	m_nCol = 15;
	m_nDefaultThumbWndNo = 30;
	m_bInitialized = FALSE;
	m_nScrollbarHeight = 15;
	m_pUniImageManager = NULL;
	m_nType = 0;
	m_nMaxSeries = 30;
	m_szThumbnail = CSize(150,150);
	m_nAvailable = 1;
	m_nPos = 0;
	m_nCurThumbnailNo = 1;
	m_pDelThumb = NULL;
	m_pLastTakenSeries = NULL;
	m_bProcMove = FALSE;
	m_pThumImageWndMoveStart = NULL;
	m_nThumbNoMoveStart = -1;
	m_bSelecting = FALSE;

}
// nType : 0 is for viewer, 1 is for scout, 2 is for worklist
CThumbWnd::CThumbWnd(int nType)
{
	m_nType = nType;
	m_nMaxSeries = 30;
	m_szThumbnail = CSize(100, 100);
	
	if (m_nType == 0) // normal
	{
		m_nDefaultThumbWndNo = 13;
		m_bInitialized = FALSE;
		m_nScrollbarHeight = 0;
		m_pUniImageManager = NULL;
		m_nCurThumbnailNo = 0;
	}
	else if (m_nType == 1) // vertical
	{
		m_nDefaultThumbWndNo = 30;
		m_bInitialized = FALSE;
		m_nScrollbarHeight = 15;
		m_pUniImageManager = NULL;
		m_nCurThumbnailNo = 0;
	}
	else if (m_nType == 2) // Worklist
	{
		m_nDefaultThumbWndNo = 30;
		m_bInitialized = FALSE;
		m_nScrollbarHeight = 15;
		m_pUniImageManager = NULL;
		m_nCurThumbnailNo = 0;
		m_szThumbnail = CSize(150, 150);
	}
	else if (m_nType == 3) // Edit
	{
		m_nDefaultThumbWndNo = 10;
		m_bInitialized = FALSE;
		m_nScrollbarHeight = 15;
		m_pUniImageManager = NULL;
		m_nCurThumbnailNo = 0;
	}
	m_bProcMove = FALSE;
	m_nAvailable = 1;
	m_nPos = 0;
	m_pStudy = NULL;
	m_pThumImageWndMoveStart = NULL;
	m_nThumbNoMoveStart = -1;
	m_bSelecting = FALSE;
}

BOOL CThumbWnd::Clean()
{
	POSITION pos = NULL;
	DestoryAllImageWnd();
	/*
	if (m_ImageWndList.GetCount() > 0) // thumbnail image wnd make copy
	{
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
	CThumbImgWnd* pThumbImgWnd = NULL;
	pThumbImgWnd = (CThumbImgWnd*) m_ImageWndList.GetNext(pos);
	pThumbImgWnd->Clean();
	delete pThumbImgWnd;
	pThumbImgWnd = NULL;
	}
	m_ImageWndList.RemoveAll();
	}*/
	if (m_pUniImageManager != NULL)
	{
		// m_pUniImmagemanager only a pointer received from outside.
		// so there is no need to delete the pointer.
		m_pUniImageManager = NULL;
	}
	m_bProcMove = FALSE;
	m_pThumImageWndMoveStart = NULL;
	m_nThumbNoMoveStart = -1;
	m_bSelecting = FALSE;
	m_bEditMode = FALSE;
	return TRUE;
}
CThumbWnd::~CThumbWnd()
{
	m_vDelThumb.clear();
}


BEGIN_MESSAGE_MAP(CThumbWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_HSCROLL()
	ON_WM_DESTROY()
	ON_WM_MOUSEMOVE()
	ON_WM_TIMER()
	ON_WM_VSCROLL()
END_MESSAGE_MAP()



// CThumbWnd 메시지 처리기입니다.




int CThumbWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	ZeroMemory(m_rtThumb, sizeof(m_rtThumb));
	int m_nThumbWndNo = m_nDefaultThumbWndNo;

	CThumbImgWnd* pImageWnd = NULL;
	if (m_nType == 0)
	{
		m_nThumbWndNo = m_nCurThumbnailNo;
	}
	else if (m_nType == 1 || m_nType == 2)
	{
		m_nThumbWndNo = m_nDefaultThumbWndNo; // cause created at first  only 1 time.
	}
	for (int i = 0; i < m_nThumbWndNo; i++)
	{
		pImageWnd = new CThumbImgWnd;
		pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 3000 + i, NULL);
		pImageWnd->m_nThumbNo = i;
		pImageWnd->m_nThumbTotalNo = m_nCurThumbnailNo;
		pImageWnd->SetThumbType(m_nType);
		AddImageWnd(pImageWnd);
	}
	// Scroll bar
	if (m_nType == 1)
	{
		m_Scrollbar.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | SBS_VERT, CRect(0, 0, 0, 0), this, 3102);
		m_Scrollbar.SetScrollRange(0, m_nThumbWndNo);
		m_Scrollbar.SetScrollPos(0);
		m_Scrollbar.SetTheme(xtpControlThemeVisualStudio2012Dark);
	}
	else
	{
		m_Scrollbar.Create(WS_CHILD | WS_VISIBLE | WS_BORDER | SBS_HORZ, CRect(0, 0, 0, 0), this, 3102);
		m_Scrollbar.SetScrollRange(0, m_nThumbWndNo);
		m_Scrollbar.SetScrollPos(0);
		m_Scrollbar.SetTheme(xtpControlThemeVisualStudio2012Dark);
	}

	m_bInitialized = TRUE;
	return 0;
}


void CThumbWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		CThumbImgWnd* pImageWnd = NULL;
		GetClientRect(&rt);
		if (!rt.IsRectEmpty())
		{
			if (m_nType == 1) // vertical
			{
				rt.right = rt.right - m_nScrollbarHeight;
			}
			else
			{
				rt.bottom = rt.bottom - m_nScrollbarHeight;
			}
			CalThumbnailLayout(rt);
			for (int i = 0; i < GetImageWndNum(); i++)
			{
				pImageWnd = GetImageWnd(i);
				if (pImageWnd != NULL)
				{
					pImageWnd->MoveWindow(m_rtThumb[i]);
				}
			}
			m_Scrollbar.MoveWindow(GetScrollRect(rt));
			Invalidate(TRUE);
		}
	}
}
void CThumbWnd::RefreshImageWnd()
{
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		CThumbImgWnd* pImageWnd = NULL;
		GetClientRect(&rt);
		if (!rt.IsRectEmpty())
		{
			if (m_nType == 1) // vertical
			{
				rt.right = rt.right - m_nScrollbarHeight;
			}
			else
			{
				rt.bottom = rt.bottom - m_nScrollbarHeight;
			}
			CalThumbnailLayout(rt);
			int nCount = GetImageWndNum(), nSeries = 0;
			for (int i = 0; i < nCount; i++)
			{
				pImageWnd = GetImageWnd(i);
				pImageWnd->m_nThumbNo = i;
				pImageWnd->SetThumbEdit(m_bEditMode);
				if (pImageWnd != NULL)
				{
					pImageWnd->MoveWindow(m_rtThumb[i]);
				}
				if (pImageWnd->m_pUniImage != NULL)
				{
					nSeries++;
				}
			}
			for (int i = 0; i < nCount; i++)
			{
				if (i == nSeries) break;
				pImageWnd = GetImageWnd(i);
				pImageWnd->m_nThumbNo = i;
				pImageWnd->m_nThumbTotalNo = nSeries;
			}
			m_Scrollbar.MoveWindow(GetScrollRect(rt));
			Invalidate(TRUE);
		}
	}
}

void CThumbWnd::UpdateThumbnail()
{
	if (m_bInitialized)
	{
		CSeries* pSeriesReturn = NULL, *pOldSeries = NULL, *pSeriesGet = NULL;
		BOOL  bSelect = FALSE;
		if (m_pStudy != NULL)
		{
			int nCount = m_pStudy->GetSeriesNum();
			//ResetImageSelection();
			for (int i = 0; i < nCount; i++)
			{
				pSeriesGet = m_pStudy->GetSeries(i);
				if (pSeriesGet != NULL)
				{
					CImageObject* pIO = pSeriesGet->GetImageObject(0);
					CThumbImgWnd* pImgWnd = GetImageWnd(i);
					if (pIO->m_pUniImage != NULL)
					{
						// Set ThumbImage
						pImgWnd->SetUniImagePointer(pIO->m_pUniThumb); // Assign to CUniImage
						if (pImgWnd->m_pUniImage == NULL)
						{
							pImgWnd->m_pUniImage = new CUniImage;
						}
						pImgWnd->m_nThumbNo = i;
						Invalidate(TRUE);
					}
				}
			}
		}
	}
}

void CThumbWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(&rt);
	CBrush brush, wbrush, *poldbrush = NULL;
	CPen pen, *poldpen = NULL;
	brush.CreateSolidBrush(RGB(30, 30, 30));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	wbrush.CreateStockObject(NULL_BRUSH);
	pen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	poldbrush = dc.SelectObject(&wbrush);
	poldpen = dc.SelectObject(&pen);
	for (int i = 0; i < m_nAvailable; i++)
	{
		dc.Rectangle(m_rtThumb[i]);
	}

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CThumbWnd::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	SCROLLINFO scrinfo;
	m_Scrollbar.GetScrollInfo(&scrinfo);
	m_Scrollbar.SetScrollRange(0, m_nCurThumbnailNo);
	switch (nSBCode)
	{
	case SB_BOTTOM:			// Scroll to bottom.
		break;
	case SB_ENDSCROLL:		// End scroll.
		break;
	case SB_LINERIGHT:		// Scroll one line down.
		PosRight();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_LINELEFT:			// Scroll one line up.
		PosLeft();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_PAGERIGHT:		// Scroll one page down.
		PosRight();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_PAGELEFT:			// Scroll one page up.
		PosLeft();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_THUMBPOSITION:  // Scroll to the absolute position.The current position is provided in nPos.
		break;
	case SB_THUMBTRACK:		// Drag scroll box to specified position.The current position is provided in nPos.
		scrinfo.nPos = scrinfo.nTrackPos;
		m_Scrollbar.SetScrollPos(scrinfo.nPos);
		SetPos(scrinfo.nPos);
		break;
	case SB_TOP:			// Scroll to top.
		break;
	default:
		break;
	}
	CRect rt;
	GetClientRect(&rt);
	if (!rt.IsRectEmpty())
	{
		rt.bottom = rt.bottom - m_nScrollbarHeight;
		//InvalidateRect(&rt, FALSE);
	}
	m_Scrollbar.Invalidate(FALSE);
	CWnd::OnHScroll(nSBCode, nPos, pScrollBar);
}


void CThumbWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}

BOOL CThumbWnd::CalThumbnailLayout(CRect rtClient)
{
	int nSizeX = m_szThumbnail.cx;
	int nSizeY = m_szThumbnail.cy;

	if (m_nType == 1) // vertical
	{
		m_nAvailable = rtClient.Height() / nSizeY;

		//nSizeX = m_szThumbnail.cx = rtClient.Width() / m_nAvailable;
		nSizeY = rtClient.Height() / m_nAvailable;

		int nSpace = rtClient.Height() % m_nAvailable;
		nSpace /= 2; // space for most left
		for (int i = 0; i < m_nAvailable; i++)
		{
			m_rtThumb[i].left = rtClient.left;
			if (i == 0)
			{
				m_rtThumb[i].top = rtClient.top + (nSizeY * i) + nSpace + 1;
			}
			else
			{
				m_rtThumb[i].top = rtClient.top + (nSizeY * i);
			}
			m_rtThumb[i].right = rtClient.right;// -m_nScrollbarHeight;
			m_rtThumb[i].bottom = rtClient.top + (nSizeY * (i + 1));
		}
		for (int i = 0; i < m_nAvailable; i++)
		{
			m_rtThumb[i].DeflateRect(1, 1, 1, 1);
		}
		for (int i = m_nAvailable; i < max_thumb_num; i++)
			m_rtThumb[i].SetRect(0, 0, 0, 0);
	}
	else
	{
		m_nAvailable = rtClient.Width() / nSizeX;

		//nSizeX = m_szThumbnail.cx = rtClient.Width() / m_nAvailable;
		nSizeX = rtClient.Width() / m_nAvailable;

		int nSpace = rtClient.Width() % m_nAvailable;
		nSpace /= 2; // space for most left
		for (int i = 0; i < m_nAvailable; i++)
		{
			if (i == 0)
			{
				m_rtThumb[i].left = rtClient.left + (nSizeX * i) + nSpace + 1;
			}
			else
			{
				m_rtThumb[i].left = rtClient.left + (nSizeX * i);
			}
			m_rtThumb[i].top = rtClient.top;
			m_rtThumb[i].right = rtClient.left + (nSizeX * (i + 1));
			m_rtThumb[i].bottom = rtClient.bottom;
		}
		for (int i = 0; i < m_nAvailable; i++)
		{
			m_rtThumb[i].DeflateRect(1, 1, 1, 1);
		}
		for (int i = m_nAvailable; i < max_thumb_num; i++)
			m_rtThumb[i].SetRect(0, 0, 0, 0);
	}
	m_Scrollbar.SetScrollRange(0, m_nCurThumbnailNo);

	return TRUE;
}

// need to control scrollbar position on window
CRect CThumbWnd::GetScrollRect(CRect rtClient)
{
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		if (m_nType == 1)
		{
			CRect rtScrollbar;
			rtScrollbar = rtClient;
			rtScrollbar.left = rtClient.right + 1;
			rtScrollbar.right = rtClient.right + m_nScrollbarHeight;
			return rtScrollbar;
		}
		else
		{
			CRect rtScrollbar;
			rtScrollbar = rtClient;
			rtScrollbar.top = rtClient.bottom + 1;
			rtScrollbar.bottom = rtClient.bottom + m_nScrollbarHeight;
			return rtScrollbar;
		}
		
	}
	return CRect(0, 0, 0, 0);
}

void CThumbWnd::AddImageWnd(CThumbImgWnd* pImageWnd)
{
	if (pImageWnd != NULL)
		m_ImageWndList.AddTail((void*)pImageWnd);
		//m_ImageWndList.AddTail((CObject*)pImageWnd);
}

CThumbImgWnd* CThumbWnd::AddImageWnd()
{
	CThumbImgWnd* pImageWnd = new CThumbImgWnd;
	pImageWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 3100, NULL);
	int nImage = GetImageWndNum();
	pImageWnd->m_nThumbNo = ++nImage;
	pImageWnd->m_nThumbTotalNo = nImage;
	AddImageWnd(pImageWnd);
	return pImageWnd;
}

BOOL CThumbWnd::SetThumbnailNum(int nNoSeries)
{
	if (nNoSeries > 0 && nNoSeries < 30)
	{
		m_nCurThumbnailNo = nNoSeries;
		return TRUE;
	}
	return FALSE;
}

// nIndex starts from 1
CThumbImgWnd* CThumbWnd::GetImageWnd(int nIndex)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			return pImageWnd;
		}
	}
	return NULL;
}

// nIndex starts from 1
BOOL CThumbWnd::DestoryImageWnd(int nIndex)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			pImageWnd->DestroyWindow();
			m_ImageWndList.RemoveAt(oldpos);
			return TRUE;
		}
	}
}
BOOL CThumbWnd::DeleteImageWnd(int nIndex)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			pImageWnd->DestroyWindow();
			m_ImageWndList.RemoveAt(oldpos);
			delete pImageWnd;
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CThumbWnd::DeleteImageWnd(CThumbImgWnd* pThumb)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd == pThumb)
		{
			pImageWnd->DestroyWindow();
			m_ImageWndList.RemoveAt(oldpos);
			delete pImageWnd;
			pImageWnd = NULL;
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CThumbWnd::DestoryAllImageWnd()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			pImageWnd->Clean();
			if (IsWindow((pImageWnd->GetSafeHwnd())))
			{
				pImageWnd->ClearButton();
				pImageWnd->DestroyWindow();
			}
			delete pImageWnd;
			pImageWnd = NULL;
		}
		m_ImageWndList.RemoveAt(oldpos);
	}
	return TRUE;
}

BOOL CThumbWnd::DeleteAllImage()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			pImageWnd->Clean();
		}
	}
	return TRUE;
}

int CThumbWnd::GetImageWndNum()
{
	int nSize = 0;
	nSize = m_ImageWndList.GetCount();
	return nSize;
}

int CThumbWnd::GetThumbNailNum()
{
	int nSize = 0;
	if (m_pUniImageManager != NULL)
	{
		nSize = m_pUniImageManager->GetImageNum();
	}
	return nSize;
}

BOOL CThumbWnd::ResetImageSelection()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CThumbImgWnd* pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			if (IsWindow(pImageWnd->GetSafeHwnd()))
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					pImageWnd->m_pUniImage->m_bSelected = FALSE;
					pImageWnd->m_bWndSelected = FALSE;

					pImageWnd->Invalidate(TRUE);
					pImageWnd->UpdateWindow();
				}
				else
				{
					pImageWnd->Invalidate(TRUE);
				}
			}
		}
	}
	return TRUE;
}


BOOL CThumbWnd::SetUniImageManager(CUniImageManager* pUniImageManager)
{
	if (pUniImageManager != NULL)
	{
		m_pUniImageManager = pUniImageManager;

		SetUniImageWnd();

		return TRUE;
	}
	return FALSE;
}

BOOL CThumbWnd::SetUniImageWnd()
{
	if (m_pUniImageManager != NULL)
	{
		int nIndex = 1;
		POSITION posImg = NULL, posIter = NULL, posWnd = NULL;
		CObList* pImageList = NULL;

		pImageList = m_pUniImageManager->GetImageList();
		posWnd = m_ImageWndList.GetHeadPosition();
		posImg = pImageList->GetHeadPosition();

		// empty image ptr in CImageWnd
		while (posWnd)
		{
			CThumbImgWnd* pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(posWnd);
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
							if (pImageWnd->m_pUniImage == NULL)
							{
								pImageWnd->m_pUniImage = new CUniImage;
							}
							pImageWnd->Invalidate(FALSE);
						}
					}
					else
						return FALSE;
					if (nIndex++ > m_nMaxSeries)
						return TRUE;
				}
			}
		}
	}
	return TRUE;
}


BOOL CThumbWnd::SetPos(int nPos)
{
	if (nPos + 1 <= m_nCurThumbnailNo && nPos >= 0)
	{
		int nIndex = 0, nThumbIndex = 0;
		POSITION pos = m_ImageWndList.GetHeadPosition();
		while (pos)
		{
			CThumbImgWnd* pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (nIndex++ >= nPos)
			{
				if (nThumbIndex < 50)
					pImageWnd->MoveWindow(m_rtThumb[nThumbIndex++]);
			}
			else
			{
				pImageWnd->MoveWindow(CRect(0, 0, 0, 0));
			}
			m_nPos = nPos;
		}
		return TRUE;
	}
}

BOOL CThumbWnd::PosLeft()
{
	if (m_nPos + 1 <= m_nCurThumbnailNo && m_nPos > 0)
	{
		m_nPos -= 1;
		int nIndex = 0, nThumbIndex = 0;
		POSITION pos = m_ImageWndList.GetHeadPosition();
		while (pos)
		{
			CThumbImgWnd* pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (nIndex++ >= m_nPos)
			{
				if (nThumbIndex < 50)
					pImageWnd->MoveWindow(m_rtThumb[nThumbIndex++]);
			}
			else
			{
				pImageWnd->MoveWindow(CRect(0, 0, 0, 0));
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CThumbWnd::PosRight()
{
	if (m_nPos + 2 <= m_nCurThumbnailNo && m_nPos >= 0)
	{
		m_nPos += 1;
		int nIndex = 0, nThumbIndex = 0;
		POSITION pos = m_ImageWndList.GetHeadPosition();
		while (pos)
		{
			CThumbImgWnd* pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (nIndex++ >= m_nPos)
			{
				if (nThumbIndex < 50)
					pImageWnd->MoveWindow(m_rtThumb[nThumbIndex++]);
			}
			else
			{
				pImageWnd->MoveWindow(CRect(0, 0, 0, 0));
			}
		}
		return TRUE;
	}
	return FALSE;
}
void CThumbWnd::RecalThumbLayout(int nNoSeries)
{
	/*
	CRect rt, rtResult;
	CThumbImgWnd* pImageWnd = NULL;
	GetClientRect(&rt);

	SetThumbnailNum(nNoSeries);

	if (m_nCurThumbnailNo > m_nDefaultThumbWndNo)
	{
	int nResult = m_nCurThumbnailNo / m_nDefaultThumbWndNo;
	if (m_nCurThumbnailNo % m_nDefaultThumbWndNo > 0) nResult += 1;
	m_nRow = nResult;
	m_nCol = m_nDefaultThumbWndNo;
	}
	else
	{
	m_nRow = 1;
	}
	m_ThumbLayout.SetThumbImageRow(m_nRow);
	m_ThumbLayout.SetThumbImageCol(m_nCol);
	m_ThumbLayout.RecalLayout(rt);

	for (int i = 0; i < GetImageWndNum(); i++)
	{
	pImageWnd = GetImageWnd(i);
	rtResult = m_ThumbLayout.GetImageRect(i);
	rtResult.DeflateRect(1, 1);
	if (pImageWnd != NULL)
	{
	pImageWnd->MoveWindow(&rtResult);
	}
	}
	Invalidate(FALSE);
	*/
}

void CThumbWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//((CMainFrame*)AfxGetMainWnd())->HideToolWnd();
	//// setup slave index
	//if (((CMainFrame*)AfxGetMainWnd())->m_bGeneralTool == FALSE)
	//{
	//	CStudyWnd* pStudyWnd = (CStudyWnd*)this->GetParent();
	//	if (pStudyWnd != NULL)
	//	{
	//		int nSlave = pStudyWnd->GetSlaveIndex();
	//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//	}
	//}
	CWnd::OnMouseMove(nFlags, point);
}

BOOL CThumbWnd::SetStudy(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		m_pStudy = pStudy;
		int nCount = m_pStudy->GetSeriesNum();;
		for (int i = 0; i < nCount; i++)
		{
			CThumbImgWnd* pImgWnd = GetImageWnd(i);
			if (pImgWnd != NULL)
			{
				CSeries* pSeries = m_pStudy->GetSeries(i);
				if (pSeries != NULL)
				{
					pImgWnd->SetSeries(pSeries);
				}
				else
				{
					return FALSE;
				}
			}
		}
		return TRUE;
	}
	return FALSE;
}

CSeries* CThumbWnd::UpdateThumbnailStatus(CSeries* pSeries)
{
	CSeries* pSeriesReturn = NULL, *pOldSeries = NULL, *pSeriesGet = NULL;
	BOOL  bSelect = FALSE;
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		ResetImageSelection();
		for (int i = 0; i < nCount; i++)
		{
			pSeriesGet = m_pStudy->GetSeries(i);
			if (pSeriesGet != NULL)
			{
				CImageObject* pIO = pSeriesGet->GetImageObject(0);
				CThumbImgWnd* pImgWnd = GetImageWnd(i);
				if (pIO->m_pUniImage != NULL)
				{
					// Set ThumbImage
					//pImgWnd->SetUniImagePointer(pIO->m_pUniImage); // Assign to CUniImage
					pImgWnd->SetUniImagePointer(pIO->m_pUniThumb); // Assign to CUniImage
					if (pImgWnd->m_pUniImage == NULL)
					{
						pImgWnd->m_pUniImage = new CUniImage;
					}
					pImgWnd->m_nThumbNo = i;
					//pImgWnd->Invalidate(TRUE);
					Invalidate(TRUE);
				}
				if (pSeriesGet->GetCurImageReceive() == TRUE)
				{
					if (pImgWnd != NULL)
					{
						pImgWnd->m_pUniImage->m_bSelected = TRUE;
						pImgWnd->m_bWndSelected = TRUE;
						Invalidate(TRUE);
					}
					
					if(pOldSeries == NULL)
						pSeriesReturn = pSeriesGet;
					else
						pSeriesReturn = pOldSeries;
					
					m_pLastTakenSeries = pSeriesGet;

				}
				pOldSeries = pSeriesGet;
			}
		}
	}
	if (pSeriesReturn == NULL)
		pSeriesReturn = m_pLastTakenSeries;

	return pSeriesReturn;
}

BOOL CThumbWnd::ImageWndUp(CThumbImgWnd* pImgWnd)
{
	if (pImgWnd != NULL)
	{
		POSITION pos = NULL, cur_pos = NULL, pos_t = NULL;
		pos = m_ImageWndList.GetTailPosition();
		while (pos)
		{
			cur_pos = pos;
			CThumbImgWnd* pThumb = (CThumbImgWnd*)m_ImageWndList.GetPrev(pos);
			if (pThumb != NULL && pos != NULL)
			{
				if (pImgWnd == pThumb)
				{
					m_ImageWndList.InsertBefore(pos, pThumb);
					m_ImageWndList.RemoveAt(cur_pos);
					pos_t = m_ImageWndList.GetHeadPosition();

					RefreshImageWnd();
					return TRUE;
				}
			}
			else
				break;
		}
	}
	return FALSE;
}
BOOL CThumbWnd::ImageWndDown(CThumbImgWnd* pImgWnd)
{
	if (pImgWnd != NULL)
	{
		POSITION pos = NULL, cur_pos = NULL, pos_t = NULL;
		pos = m_ImageWndList.GetHeadPosition();
		while (pos)
		{
			cur_pos = pos;
			CThumbImgWnd* pThumb = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (pThumb != NULL && pos != NULL)
			{
				if (pImgWnd == pThumb)
				{
					pos_t = pos;
					CThumbImgWnd* pThumbT = (CThumbImgWnd*)m_ImageWndList.GetNext(pos_t);
					if (pThumbT->m_pSeries != NULL)
					{
						m_ImageWndList.InsertAfter(pos, pThumb);
						m_ImageWndList.RemoveAt(cur_pos);
						pos_t = m_ImageWndList.GetHeadPosition();
						RefreshImageWnd();
					}
					return TRUE;
				}
			}
			else
				break;
		}
	}
	return FALSE;
}
void   CThumbWnd::CallDeleteImageWnd(CThumbImgWnd* pThumb)
{
	m_pDelThumb = pThumb;
	SetTimer(100, 300, NULL);
}

void CThumbWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100) // It is not possible to delete window by itself.
	{
		KillTimer(100);
		if (m_pDelThumb != NULL)
		{
			DeleteImageWnd(m_pDelThumb);
			m_pDelThumb = NULL;
			if (m_nType == 2)
			{
				UpdateWorklistThumbnailStatus();
			}
			else
			{
				UpdateThumbnailStatus();
			}
			
			RefreshImageWnd();
		}
	}
	if (nIDEvent == 200) // It is not possible to delete window by itself.
	{
		KillTimer(200);
		int nDel = m_vDelThumb.size();
		if (nDel > 0)
		{
			CThumbImgWnd* pThumbWnd = NULL;
			
			for (int i = 0; i < nDel; i++)
			{
				pThumbWnd = m_vDelThumb[i];
				DeleteImageWnd(pThumbWnd);
			}
			m_vDelThumb.clear();
			
			UpdateThumbnailStatus();

			RefreshImageWnd();
		}
	}
	CWnd::OnTimer(nIDEvent);
}

CSeries* CThumbWnd::AddProcedure(CStudy* pStudy, CString strProcedure)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CSeries* pSeries = NULL;
	CString strUID;

	int nCount = pStudy->GetSeriesNum();

	// Check biggest series no.////////////////////////////////////////////////////
	int nBiggestSeriesNo=0;
	for (int i = 0; i < nCount; i++)
	{
		CSeries* pSeries = pStudy->GetSeries(i);
		if (nBiggestSeriesNo < pSeries->m_SeriesContent.m_nSeriesNo)
		{
			nBiggestSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
		}
	}
	//if(nBiggestSeriesNo > 100) nBiggestSeriesNo -= 100;
	//////////////////////////////////////////////////////////////////////////////

	pSeries = new CSeries;
	pSeries->Initialize();

	pSeries->m_SeriesContent.m_nSeriesKey = 200000000 + (pBox->m_nIndexSeriesKey++);
	pSeries->m_SeriesContent.m_nSeriesNo = 100 + nBiggestSeriesNo;
	pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
	pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
	strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), nCount);
	pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
	pSeries->m_SeriesContent.m_nImageCount = 1;
	pSeries->m_SeriesContent.m_strSeriesDesc = strProcedure;
	pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
	//if (i == 0)
	//{
	//	pSeries->m_bCurImageReceive = TRUE;
	//}
	CImageObject* pIO = pEB->BuildImageObject(pSeries, nCount);
	pEB->BuildImageAttribute(pIO, nCount);
	if (pStudy->AddSeries(pSeries) == TRUE)
	{
		return pSeries;
	}
	return NULL;
}
CSeries* CThumbWnd::CopyProcedure(CStudy* pStudy, CSeries* pSeriesO, CString strProcedure)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CSeries* pSeries = NULL;
	CString strUID, strSeriesUID, strPostfix, strSOPInstanceUID_Origin, strSOPInstanceUID_New, strOriginal, strCopy;

	int nCount = pStudy->GetSeriesNum();

	// Check biggest series no.////////////////////////////////////////////////////
	int nBiggestSeriesNo = 0;
	for (int i = 0; i < nCount; i++)
	{
		CSeries* pSeries = pStudy->GetSeries(i);
		if (nBiggestSeriesNo < pSeries->m_SeriesContent.m_nSeriesNo)
		{
			nBiggestSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
		}
	}
	//if(nBiggestSeriesNo > 100) nBiggestSeriesNo -= 100;
	//////////////////////////////////////////////////////////////////////////////

	pSeries = new CSeries;
	pSeries->Initialize();
	
	pSeriesO->CopySeriesTo(pSeries);
	
	pSeries->m_SeriesContent.m_nSeriesKey = 200000000 + (pBox->m_nIndexSeriesKey++);
	pSeries->m_SeriesContent.m_nSeriesNo = 100 + nBiggestSeriesNo;
	//pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
	//pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
	//strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), nCount);

	/*if (pSeries->m_bCopied == TRUE)
	{
		CString strTemp;
		strTemp.Format(L"%s", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
		strPostfix.Format(L"%d", pStudy->m_nCopySeriesIndex++);
		strSeriesUID = strTemp.Left(strTemp.GetLength() - 1);
		strTemp = strSeriesUID + strPostfix;
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strTemp;

	}
	else
	{
		CString strTemp;
		strTemp.Format(L"%s", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
		strPostfix.Format(L".%d", pStudy->m_nCopySeriesIndex++);
		strSeriesUID = strTemp + strPostfix;
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strSeriesUID;
	}*/
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();
	strPostfix.Format(L"%04d%02d%02d%02d%02d%02d", dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond());

	strSeriesUID.Format(L"%s.%s.1",pStudy->m_StudyContent.m_strStudyInstanceUID, strPostfix);
	pSeries->m_SeriesContent.m_strSeriesInstanceUID = strSeriesUID;

	CImageObject* pIO = pSeries->GetImageObject(0);

	//if (pSeries->m_bCopied == TRUE)
	//{
	//	strPostfix.Format(L"%d", pStudy->m_nCopyObjectIndex++);
	//	strSOPInstanceUID_Origin = pIO->m_ObjectContent.m_strSOPInstanceUID;
	//	strUID = pIO->m_ObjectContent.m_strSOPInstanceUID.Left(pIO->m_ObjectContent.m_strSOPInstanceUID.GetLength()-1) + strPostfix;
	//	pIO->m_ObjectContent.m_strSOPInstanceUID = strUID;
	//	strSOPInstanceUID_New = pIO->m_ObjectContent.m_strSOPInstanceUID;
	//}
	//else
	//{
	//	strPostfix.Format(L".%d", pStudy->m_nCopyObjectIndex++);
	//	strSOPInstanceUID_Origin = pIO->m_ObjectContent.m_strSOPInstanceUID;
	//	strUID = pIO->m_ObjectContent.m_strSOPInstanceUID + strPostfix;
	//	pIO->m_ObjectContent.m_strSOPInstanceUID = strUID;
	//	strSOPInstanceUID_New = pIO->m_ObjectContent.m_strSOPInstanceUID;
	//}
	strSOPInstanceUID_Origin = pIO->m_ObjectContent.m_strSOPInstanceUID;
	//strSOPInstanceUID_New = pBox->GenSOPInstanceUID(pSeries->m_SeriesContent.m_strSeriesInstanceUID, 0);
	strSOPInstanceUID_New.Format(L"%s.9.1", pSeries->m_SeriesContent.m_strSeriesInstanceUID);
	pIO->m_ObjectContent.m_strSOPInstanceUID = strSOPInstanceUID_New;
	pSeries->m_bCopied = TRUE;

	if (pIO->m_pUniImage != NULL)
	{
		CString strSeriesNo, strInstanceNo;
		strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
		//strInstanceNo.Format(L"%d", pIO->m_ObjectContent.m_nImageNo);
		strInstanceNo.Format(L"1");
		
		pIO->m_pUniImage->ReplaceSeriesObjectUIDAndNo(
			pSeries->m_SeriesContent.m_strSeriesInstanceUID, 
			pIO->m_ObjectContent.m_strSOPInstanceUID, 
			strSeriesNo, strInstanceNo);

		pIO->m_pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
		
		pIO->m_pUniImage->ApplyImageManipulation();

		pIO->m_pUniImage->m_RotateAngle.SetAngle(0);

		pIO->m_pUniImage->RecreateDcmData();
		//

		
	}
	strSOPInstanceUID_Origin, strSOPInstanceUID_New;

	strOriginal = g_strTempImage + L"\\" + strSOPInstanceUID_Origin + L"_O.dcm";
	strCopy = g_strTempImage + L"\\" + strSOPInstanceUID_New + L"_O.dcm";
	CopyFile(strOriginal, strCopy, FALSE);

	//pSeries->m_SeriesContent.m_nImageCount = 1;
	//pSeries->m_SeriesContent.m_strSeriesDesc = strProcedure;
	//pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
	//if (i == 0)
	//{
	//	pSeries->m_bCurImageReceive = TRUE;
	//}
	//CImageObject* pIO = pEB->BuildImageObject(pSeries, nCount);
	//pEB->BuildImageAttribute(pIO, nCount);
	if (pStudy->AddSeries(pSeries) == TRUE)
	{
		return pSeries;
	}
	return NULL;
}

// Assume image wnd is listed without empty series pointer.
CThumbImgWnd* CThumbWnd::GetLastImgWnd()
{
	POSITION pos = NULL, old_pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL, *pImageWndOld = NULL;
	int nPosition = 0;
	while (pos)
	{
		old_pos = pos;
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd->m_pSeries == NULL)
		{
			// need to back twice.
			pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetPrev(old_pos);
			pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetPrev(old_pos);
			return pImageWnd;
		}
	}
}

void CThumbWnd::SetSelection(CSeries* pSeries, BOOL bSetSeries)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd->m_pSeries != NULL)
		{
			if (pImageWnd->m_pSeries == pSeries)
			{
				if (pImageWnd->m_pUniImage != NULL)
				{
					ResetImageSelection();

					pImageWnd->m_pUniImage->m_bSelected = TRUE;
					pImageWnd->m_bWndSelected = TRUE;
					if(bSetSeries == TRUE)
						((CStudyWnd*)GetParent())->SetSeries(0, pImageWnd->m_nThumbNo);
					Invalidate(FALSE);
				}
				else
				{
					pImageWnd->m_pUniImage = new CUniImage;
					ResetImageSelection();
					pImageWnd->m_pUniImage->m_bSelected = TRUE;
					pImageWnd->m_bWndSelected = TRUE;
					if (bSetSeries == TRUE)
						((CStudyWnd*)GetParent())->SetSeries(0, pImageWnd->m_nThumbNo);
					Invalidate(FALSE);
				}

			}
		}
	}
}

void CThumbWnd::OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	SCROLLINFO scrinfo;
	m_Scrollbar.GetScrollInfo(&scrinfo);
	m_Scrollbar.SetScrollRange(0, m_nCurThumbnailNo);
	switch (nSBCode)
	{
	case SB_BOTTOM:			// Scroll to bottom.
		break;
	case SB_ENDSCROLL:		// End scroll.
		break;
	case SB_LINEDOWN:		// Scroll one line down.
		PosRight();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_LINEUP:			// Scroll one line up.
		PosLeft();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_PAGEDOWN:		// Scroll one page down.
		PosRight();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_PAGEUP:			// Scroll one page up.
		PosLeft();
		m_Scrollbar.SetScrollPos(m_nPos);
		break;
	case SB_THUMBPOSITION:  // Scroll to the absolute position.The current position is provided in nPos.
		break;
	case SB_THUMBTRACK:		// Drag scroll box to specified position.The current position is provided in nPos.
		scrinfo.nPos = scrinfo.nTrackPos;
		m_Scrollbar.SetScrollPos(scrinfo.nPos);
		SetPos(scrinfo.nPos);
		break;
	case SB_TOP:			// Scroll to top.
		break;
	default:
		break;
	}
	CRect rt;
	GetClientRect(&rt);
	if (!rt.IsRectEmpty())
	{
		rt.bottom = rt.bottom - m_nScrollbarHeight;
		//InvalidateRect(&rt, FALSE);
	}
	m_Scrollbar.Invalidate(FALSE);
	CWnd::OnVScroll(nSBCode, nPos, pScrollBar);
}

void CThumbWnd::UpdateWorklistThumbnailStatus()
{
	CExamBuilder* pEB = NULL;
	pEB = CExamBuilder::GetInstance();
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		ResetImageSelection();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);
				CThumbImgWnd* pImgWnd = GetImageWnd(i);
				if (pIO == NULL) 
				{
					pIO = pEB->BuildImageObject(pSeries, i);
				}
				if (pIO->m_pUniThumb != NULL)
				{
					// Set ThumbImage
					if (pImgWnd != NULL)
					{
						pImgWnd->SetUniImagePointer(pIO->m_pUniThumb); // Assign to CUniImage

						pIO->m_ObjectContent.m_strSent == L"T" ? pIO->m_pUniThumb->m_bImageSent = TRUE : pIO->m_pUniThumb->m_bImageSent = FALSE;

						if (pImgWnd->m_pUniImage == NULL)
						{
							pImgWnd->m_pUniImage = new CUniImage;
						}
						pImgWnd->m_pUniImage->m_bImageSent = pIO->m_pUniThumb->m_bImageSent;
						pImgWnd->m_nThumbNo = i;
						pImgWnd->m_pSeries = pSeries;
						pImgWnd->m_nThumbTotalNo = nCount;
						Invalidate(TRUE);
					}
				}
			}
		}
	}
}

void CThumbWnd::ResetThumbImage()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	
	m_pStudy = NULL;

	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd!= NULL)
		{
			pImageWnd->m_pSeries = NULL;
			if (pImageWnd->m_pUniImage != NULL)
			{
				pImageWnd->m_pUniImage->FreeImgDes();
				pImageWnd->m_pUniImage->m_bSelected = FALSE;
			}
			
			pImageWnd->m_bWndSelected = FALSE;
			if (pImageWnd->m_pUniImage != NULL)
			{
				pImageWnd->m_pUniImage->DeleteImage();
				delete pImageWnd->m_pUniImage;
				pImageWnd->m_pUniImage = NULL;
			}
			pImageWnd->RevokeDragDrop(); // Drag & Drop

			Invalidate(FALSE);
		}
	}
	ResetImageSelection();
}

BOOL CThumbWnd::DeleteSeries(CString strSeriesInstanceUID)
{
	if (strSeriesInstanceUID.GetLength() > 0)
	{
		if (m_pStudy != NULL)
		{
			if (m_pStudy->DeleteSeries(strSeriesInstanceUID) == TRUE)
			{
				return TRUE;
			}
		}
	}
	return FALSE;
}

int CThumbWnd::GetSelectedWndNum()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;

	int nSelected = 0;
	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd != NULL)
		{
			if (pImageWnd->m_bWndSelected == TRUE)
			{
				nSelected++;
			}
		}
	}
	return nSelected;
}

int CThumbWnd::GetThumbNum()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;

	int nThumb = 0;
	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd != NULL)
		{
			if (pImageWnd->m_pUniImage != NULL)
			{
				nThumb++;
			}
		}
	}
	return nThumb;
}

CThumbImgWnd* CThumbWnd::GetThumbImageWnd(int nIndex)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nWndNum = m_ImageWndList.GetSize();
	int nThumb = 0;
	for(int i=0; i < nWndNum; i++)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);

		if (pImageWnd != NULL)
		{
			if (nIndex == i)
			{
				return pImageWnd;
			}
		}
	}
	return NULL;
}

void CThumbWnd::AddDelProc(CThumbImgWnd* pThumbWnd)
{
	m_vDelThumb.push_back(pThumbWnd);
}
void CThumbWnd::DelProcClosing()
{
	SetTimer(200, 300, NULL);
}

void CThumbWnd::SetThumbEdit(BOOL bSet)
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;

	m_bEditMode = bSet;
	while (pos)
	{
		pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
		if (pImageWnd != NULL)
		{
			pImageWnd->SetThumbEdit(bSet);
		}
	}
}

void CThumbWnd::SendSelectedImage()
{
	POSITION pos = NULL;
	pos = m_ImageWndList.GetHeadPosition();
	CThumbImgWnd* pImageWnd = NULL;
	int nPosition = 0;

	SetCursor(LoadCursor(NULL, IDC_WAIT));
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		m_pStudy->CreateBackup();
		m_pStudy->MergeSeriesInstanceUID();
		while (pos)
		{
			pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (pImageWnd != NULL)
			{
				if (pImageWnd->m_bWndSelected == TRUE)
				{
					pImageWnd->SendImage();
				}
			}
		}
		m_pStudy->Recover();
	}
	else
	{
		m_pStudy->CreateBackup();
		m_pStudy->ReArrangeSeriesNo();

		while (pos)
		{
			pImageWnd = (CThumbImgWnd*)m_ImageWndList.GetNext(pos);
			if (pImageWnd != NULL)
			{
				if (pImageWnd->m_bWndSelected == TRUE)
				{
						pImageWnd->SendImage();
				}
			}
		}
		m_pStudy->Recover();
	}

	SetCursor(LoadCursor(NULL, IDC_ARROW));
}

