// FreeLayoutWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "FreeLayoutWnd.h"
#include "UniDataBox.h"
#include "Definition.h"
#include "UserProfile.h"

// CFreeLayoutWnd

IMPLEMENT_DYNAMIC(CFreeLayoutWnd, CWnd)

CFreeLayoutWnd::CFreeLayoutWnd()
{
	m_bMouseIn = FALSE;
	m_nRow = 0;
	m_nCol = 0;
	m_nType = 1; // image print layout
}

CFreeLayoutWnd::~CFreeLayoutWnd()
{
}


BEGIN_MESSAGE_MAP(CFreeLayoutWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_MOUSEHOVER()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CFreeLayoutWnd 메시지 처리기입니다.




int CFreeLayoutWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_nRow = 0;
	m_nCol = 0;
	return 0;
}


void CFreeLayoutWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CFreeLayoutWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();


	if (m_nType == 1) // print
	{
		//pBox->m_nImagePrintRow = m_nRow;
		//pBox->m_nImagePrintCol = m_nCol;
		GetParent()->SendMessage(WM_FREE_LAYOUT_SELECTED, (WPARAM)m_nRow + 1, (LPARAM)m_nCol + 1);
		this->DestroyWindow();
		ReleaseCapture();
	}
	else if (m_nType == 2) // default modality layout
	{
		//pBox->m_pUserProfile->m_BD.m_nDefaultRow = m_nRow;
		//pBox->m_pUserProfile->m_BD.m_nDefaultCol = m_nCol;
		GetParent()->SendMessage(WM_FREE_LAYOUT_SELECTED, (WPARAM)m_nRow + 1, (LPARAM)m_nCol + 1);
		this->DestroyWindow();
		ReleaseCapture();
	}
	else if (m_nType == 3) // modality layout
	{
		//pBox->m_pUserProfile->m_BD.m_nTempRow = m_nRow;
		//pBox->m_pUserProfile->m_BD.m_nTempCol = m_nCol;
		GetParent()->SendMessage(WM_FREE_LAYOUT_SELECTED, (WPARAM)m_nRow + 1, (LPARAM)m_nCol + 1);
		this->DestroyWindow();
		ReleaseCapture();
	}
	else if (m_nType == 4) // image layout in Imagewnd
	{

	}
	CWnd::OnLButtonUp(nFlags, point);
}


void CFreeLayoutWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	Tme.cbSize = sizeof(TRACKMOUSEEVENT);
	Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
	Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
	Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
	TrackMouseEvent(&Tme);

	int nIndex = 0;
	for (int i = 0; i < 81; i++)
	{
		CRect rt = m_rtFreeLayout[i];
		if (rt.PtInRect(point) == TRUE)
		{
			nIndex = i;
			m_nRow = i / 9;
			m_nCol = i % 9;
			Invalidate(FALSE);
			break;
		}
	}
	CWnd::OnMouseMove(nFlags, point);
}


void CFreeLayoutWnd::OnMouseLeave()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bMouseIn = FALSE;
	this->DestroyWindow();
	CWnd::OnMouseLeave();
}


void CFreeLayoutWnd::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	if (!m_bMouseIn)
	{
		m_bMouseIn = TRUE;
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_LEAVE;
		Tme.hwndTrack = this->GetSafeHwnd();
		Tme.dwHoverTime = 10;
		TrackMouseEvent(&Tme);
		Invalidate(FALSE);
	}
	CWnd::OnMouseHover(nFlags, point);
}


void CFreeLayoutWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rtClient;
	GetClientRect(&rtClient);

	CDC memDC;
	CBitmap memBitmap, *poldBitmap;
	memDC.CreateCompatibleDC(&dc);
	memBitmap.CreateCompatibleBitmap(&dc, rtClient.Width(), rtClient.Height());
	poldBitmap = memDC.SelectObject(&memBitmap);


	CBrush brush, *oldbrush, brush2, *oldbrush2;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	oldbrush = memDC.SelectObject(&brush);

	memDC.Rectangle(rtClient);

	rtClient.DeflateRect(2, 2);
	CalFreeLayoutSelect(rtClient);
	for (int i = 0; i < MAX_LAYOUT_COL_SELECT * MAX_LAYOUT_ROW_SELECT; i++)
	{
		CRect rt = m_rtFreeLayout[i];
		rt.DeflateRect(1, 1);
		memDC.Rectangle(rt);
	}

	memDC.SelectObject(&oldbrush);

	brush2.CreateSolidBrush(RGB(150, 200, 250));
	oldbrush2 = memDC.SelectObject(&brush2);

	for (int i = 0; i < MAX_LAYOUT_ROW_SELECT; i++)
	{
		for (int j = 0; j < MAX_LAYOUT_COL_SELECT; j++)
		{
			if (j <= m_nCol && i <= m_nRow)
			{
				CRect rt = m_rtFreeLayout[(i * MAX_LAYOUT_ROW_SELECT) + j];
				rt.DeflateRect(1, 1);
				memDC.Rectangle(rt);
			}
		}
	}
	rtClient.InflateRect(2, 2);
	dc.BitBlt(
		rtClient.left, //0, //rtDisplay.left, 
		rtClient.top,  //0, //rtDisplay.top, 
		rtClient.Width(), //rtDisplay.Width(), 
		rtClient.Height(), //rtDisplay.Height(), 
		&memDC,
		0,
		0,
		SRCCOPY);
	memDC.SelectObject(poldBitmap);
	memDC.SelectObject(&oldbrush2);
	memDC.DeleteDC();
	memBitmap.DeleteObject();
}


void CFreeLayoutWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


BOOL CFreeLayoutWnd::CalFreeLayoutSelect(CRect rtClient)
{

	CRect rtFreeLayout; // 20 * 7
	float nBaseLeft = 0, nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nImageWidth = 0, nImageHeight = 0;
	int nIndex = 0;
	// Thumbnail area and Image area, Thumbnail always left.
	if (rtClient.Width() == 0 || rtClient.Height() == 0) return FALSE;

	// Each Image area
	// row col -->
	// |  1  2  3  4
	// V  5  6  7  8
	//    9 10 11 12

	nLeft = 0; nTop = 0; nRight = 0; nBottom = 0;
	rtFreeLayout.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.bottom);

	nImageWidth = (float)rtFreeLayout.Width() / (float)MAX_LAYOUT_ROW_SELECT;
	nImageHeight = (float)rtFreeLayout.Height() / (float)MAX_LAYOUT_COL_SELECT;
	CRect rtTemp;

	for (int i = 0; i < MAX_LAYOUT_ROW_SELECT*MAX_LAYOUT_COL_SELECT; i++)
	{
		m_rtFreeLayout[i].SetRect(0, 0, 0, 0);
	}
	for (int nRow = 0; nRow < MAX_LAYOUT_ROW_SELECT; nRow++)
	{
		nLeft = rtFreeLayout.left;
		nBaseLeft = rtFreeLayout.left;
		nTop = rtFreeLayout.top + (nImageHeight * nRow);
		nBottom = nTop + nImageHeight;
		if (nRow + 1 == MAX_LAYOUT_ROW_SELECT)
		{
			nBottom = rtFreeLayout.bottom - 1;
		}
		for (int nCol = 0; nCol < MAX_LAYOUT_COL_SELECT; nCol++)
		{
			nLeft = nBaseLeft + nCol * nImageWidth;
			nRight = nLeft + nImageWidth;
			nIndex = (nRow*MAX_LAYOUT_COL_SELECT) + nCol;
			m_rtFreeLayout[nIndex].SetRect(nLeft, nTop, nRight, nBottom);
		}
	}
	return TRUE;
}
