// ThumbImgWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ThumbImgWnd.h"
#include "UniImage.h"
#include "ThumbWnd.h"
#include "StudyWnd.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "AddProcedureDlg.h"
#include "ThumbView.h"
#include "UniFBManager.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "MsgBox.h"
#include "resource.h"
#include "MainFrm.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "UniWorklistFrame.h"
#include "EditFrame.h"
#include "UniDcmHeader.h"
#include "SearchViewEdit.h"
#include "ProcessWnd.h"
#include "CaptureImageProcessView.h"
#include "StitchingManager.h"

//#include "StudyWnd.h"

#define ID_DROPDOWN_BTN 50
#define ID_CHECKBOX 51
extern UINT WINAPI DcmSendObject(void* pArgument);
extern UINT WINAPI DcmSendObject(CImageObject* pIO, CString strCurSeriesInsanceUID, CString strFirstSeriesInsanceUID);
extern CString g_strSpoolDirectory;
// CThumbImgWnd

IMPLEMENT_DYNAMIC(CThumbImgWnd, CWnd)

CThumbImgWnd::CThumbImgWnd()
{
	m_pUniImage = NULL;
	m_bMouseIn = FALSE;
	m_bMouseLeave = FALSE;
	m_bLButtonDown = FALSE;
	m_bWndSelected = FALSE;
	m_nDeflateImage = 3;
	m_bDrawEdge = TRUE;
	m_nThumbNo = 0;
	m_nThumbTotalNo = 0;
	m_pSeries = NULL;
	m_pXTPMenuBtn = NULL;
	m_rtMenu = CRect(0, 0, 0, 0);
	m_bInitialized = FALSE;
	m_bDisplay = TRUE;
	m_bStartDrag = FALSE;
	m_nThumbType = 0;
	m_pUniBtnMenu = NULL;
	m_bRegistered = FALSE;
	m_bEditMode = FALSE;
	m_bWndChecked = FALSE;
	m_pXTPCheck = NULL;
}

CThumbImgWnd::~CThumbImgWnd()
{
	if (m_pXTPMenuBtn != NULL)
	{
		delete m_pXTPMenuBtn;
		m_pXTPMenuBtn = NULL;
	}
}


BEGIN_MESSAGE_MAP(CThumbImgWnd, CWnd)
	//ON_BN_CLICKED(ID_DROPDOWN_BTN,CThumbImgWnd::OnBtnDropDown)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEHOVER()
	ON_WM_MOUSELEAVE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_DESTROY()
	ON_WM_TIMER()
	ON_WM_DROPFILES()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()



// CThumbImgWnd 메시지 처리기입니다.




int CThumbImgWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
//	BOOL bRegister = m_DropTarget.Register(this);
//	Register(this);
	CreateButton();
//	DragAcceptFiles(TRUE);

	m_crFont = DEFAULT_WHITE;
	m_fFontHeight = 13;
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_fFontHeight = 22;
	m_FontProc.CreateFont(m_fFontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	m_pXTPMenuBtn = new CXTPButton;
	//m_pXTPMenuBtn->Create(L"...", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, ID_DROPDOWN_BTN);
	m_pXTPMenuBtn->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP, CRect(0, 0, 0, 0), this, ID_DROPDOWN_BTN);
	m_pXTPMenuBtn->SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_pXTPMenuBtn->SetPushButtonStyle(xtpButtonDropDownRight);

	m_Menu.LoadMenu(IDR_MENU1);
	CMenu* pPopup = m_Menu.GetSubMenu(0);
	m_pXTPMenuBtn->SetMenu(pPopup);

	m_pXTPCheck = new CXTPButton;
	m_pXTPCheck->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP| BS_AUTOCHECKBOX, CRect(0, 0, 0, 0), this, ID_CHECKBOX);
	m_pXTPCheck->SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_bInitialized = TRUE;
	return 0;

}


void CThumbImgWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	m_bLButtonDown = TRUE;
	m_bStartDrag = FALSE;

	
	((CThumbWnd*)this->GetParent())->m_ptPointMoveStart = point;
	SetTimer(100, 800, NULL);
	m_ptMouseMove = point;
	m_ptLButtonDown = point;
	//SetCapture();
	if(MK_CONTROL & nFlags)
	{ 
		;
	}
	else
		((CThumbWnd*)this->GetParent())->ResetImageSelection();
	
	((CThumbWnd*)this->GetParent())->SetThumbSelecting(TRUE);
	m_bWndSelected = TRUE;



	// setup slave index
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(((CThumbWnd*)this->GetParent())->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	int nSlave = pStudyWnd->GetSlaveIndex();
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//}
	CWnd::OnLButtonDown(nFlags, point);
}


void CThumbImgWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDblClk(nFlags, point);
}


void CThumbImgWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_pUniImage != NULL)
	{
		CThumbWnd* pThumbWnd = (CThumbWnd*)GetParent();

		if (m_nThumbType == 2)
		{

		}
		else
		{
			if (((CThumbWnd*)this->GetParent())->m_bProcMove == TRUE)
			{
				CThumbImgWnd* pWnd = ((CThumbWnd*)this->GetParent())->m_pThumImageWndMoveStart;
				if (pWnd != NULL)
				{
					// Check how many up or down need
					int nMove = ((CThumbWnd*)this->GetParent())->m_nThumbNoMoveStart - m_nThumbNo;
					// Move pWnd up or down.
					if (nMove > 0)
					{
						for (int i = 0; i < nMove; i++)
						{
							pWnd->ThumbUp();
						}
					}
					else if (nMove < 0)
					{
						nMove *= -1;
						for (int i = 0; i < nMove; i++)
						{
							pWnd->ThumbDown();
						}
					}
					
				}
			}
			else
			{
				if (((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetSeries(0, m_nThumbNo) == FALSE)
				{
					return;
				}

				((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
			}
		}
		//pThumbWnd->ResetImageSelection();

		m_pUniImage->m_bSelected = TRUE;
		//m_bWndSelected = TRUE;

		Invalidate(TRUE);
	}
	m_bLButtonDown = FALSE;
	m_bStartDrag = FALSE;
	// Anyway close procedure move parameters.
	((CThumbWnd*)this->GetParent())->m_bProcMove = FALSE;
	((CThumbWnd*)this->GetParent())->m_pThumImageWndMoveStart = NULL;
	((CThumbWnd*)this->GetParent())->m_nThumbNoMoveStart = -1;
	KillTimer(100);
	KillTimer(200);
	////////////////////////////////////////////////////////////////////////////////////////
	((CThumbWnd*)this->GetParent())->SetThumbSelecting(FALSE);

	CWnd::OnLButtonUp(nFlags, point);
}


void CThumbImgWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_ptMouseMove = point;

	if (!m_bMouseIn)
	{
		TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
		Tme.hwndTrack = this->GetSafeHwnd();    // 메세지를 받을 윈도우
		Tme.dwHoverTime = 10;                   // 0.01초기간동안 존재시 이벤트 발생
		TrackMouseEvent(&Tme);
	}
	if (m_pUniImage != NULL)
	{
		CThumbWnd* pThumbWnd = (CThumbWnd*)GetParent();

		if (m_nThumbType == 2 && m_bEditMode == TRUE)
		{
			if (((CThumbWnd*)this->GetParent())->GetThumbSelecting() == TRUE)
			{
				m_bWndSelected = TRUE;
				if (m_bLButtonDown == TRUE && m_bStartDrag == FALSE)
				{
					if (m_ptLButtonDown != m_ptMouseMove)
					{
						StartDragImageAssign();
						m_bStartDrag = TRUE;
					}
				}
			}
			else
			{
				if (m_bLButtonDown == TRUE && m_bStartDrag == FALSE)
				{
					if (m_ptLButtonDown != m_ptMouseMove)
					{
						StartDrag();
						m_bStartDrag = TRUE;
					}
				}
			}
		}
		else
		{
			if (((CThumbWnd*)this->GetParent())->m_bProcMove == FALSE)
			{
				if (m_bLButtonDown == TRUE && m_bStartDrag == FALSE)
				{
					if (m_ptLButtonDown != m_ptMouseMove)
					{
						StartDrag();
						m_bStartDrag = TRUE;
					}
				}
			}
		}
		//pThumbWnd->ResetImageSelection();

	//	m_pUniImage->m_bSelected = TRUE;
		//m_bWndSelected = TRUE;

		//Invalidate(TRUE);
	}
	//((CMainFrame*)AfxGetMainWnd())->HideToolWnd();
	CWnd::OnMouseMove(nFlags, point);
}


void CThumbImgWnd::OnMouseHover(UINT nFlags, CPoint point)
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


void CThumbImgWnd::OnMouseLeave()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bMouseIn = FALSE;
	m_bMouseLeave = TRUE;
	m_bLButtonDown = FALSE;
	// setup slave index
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(((CThumbWnd*)this->GetParent())->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	int nSlave = pStudyWnd->GetSlaveIndex();
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//}
	Invalidate(TRUE);
	CWnd::OnMouseLeave();
}


void CThumbImgWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rtClient;
	GetClientRect(&rtClient);

	CBrush brush, *poldbrush = NULL;
	brush.CreateSolidBrush(RGB(0, 0, 0));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(rtClient);
	dc.SelectObject(poldbrush);

	rtClient.DeflateRect(2, 2);

	if (m_bDisplay == TRUE)
	{
		if (m_pUniImage != NULL)
		{
			
			DrawImage(&dc, rtClient);

			DrawMouseLeave(&dc, rtClient, m_bMouseLeave);
			if (m_bWndSelected == TRUE)
			//	if (m_pUniImage->m_bSelected == TRUE)
			{
				DrawMouseSelected(&dc, rtClient, TRUE);
			}
			else
			{
				DrawEdge(&dc, rtClient, m_bDrawEdge);
			}
			DrawSelecting(&dc, rtClient, m_bMouseIn);

			if (m_pUniImage->m_bImageSent == TRUE)
			{
				DrawSent(&dc, rtClient, TRUE);
			}
			m_pXTPCheck->ShowWindow(SW_SHOW);
		}
		else
		{
			DrawEdge(&dc, rtClient, m_bDrawEdge);

			m_pXTPCheck->ShowWindow(SW_HIDE);

			/*
			CBrush brush, *poldbrush = NULL;
			brush.CreateSolidBrush(RGB(0, 0, 0));
			poldbrush = dc.SelectObject(&brush);
			dc.Rectangle(&rtClient);
			dc.SelectObject(poldbrush);

			DrawSelecting(&dc, rtClient, m_bMouseIn);
			DrawMouseLeave(&dc, rtClient, m_bMouseLeave);
			*/

		}
	}
	else
	{
		m_pXTPCheck->ShowWindow(SW_HIDE);
	}
}


void CThumbImgWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		if (m_pXTPMenuBtn != NULL)
		{
			CRect rt;
			GetClientRect(&rt);
			rt.DeflateRect(7, 5, 5, 5);
			m_rtMenu = rt;
			m_rtMenu.top = rt.bottom - 15;
			m_rtMenu.right = rt.left + 20;
			//m_pXTPMenuBtn->MoveWindow(m_rtMenu);

			m_rtChecked = rt;
			m_rtChecked.left = rt.right - 15;
			m_rtChecked.bottom = rt.top + 15;

			m_pUniBtnMenu->MoveWindow(m_rtMenu);
			m_pXTPCheck->MoveWindow(m_rtChecked);
		}
	}
}


void CThumbImgWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}

BOOL CThumbImgWnd::Clean()
{
	if (m_pUniImage != NULL)
	{
		m_pUniImage->DeleteImage();
		delete m_pUniImage;
		m_pUniImage = NULL;
	}
	if (m_pXTPMenuBtn != NULL)
	{
		delete m_pXTPMenuBtn;
		m_pXTPMenuBtn = NULL;
	}
	m_Font.DeleteObject();
	m_FontProc.DeleteObject();

	return TRUE;
}


BOOL CThumbImgWnd::DrawSelecting(CPaintDC* pDC, CRect rtClient, BOOL bMouseIn)
{
	if (bMouseIn == TRUE)
	{
		if (((CThumbWnd*)this->GetParent())->m_bProcMove == TRUE)
		{
			Gdiplus::Graphics g( pDC->GetSafeHdc() );
			Gdiplus::Color color( 125, 255, 0, 0 );

			Gdiplus::Rect rectangle(rtClient.left, rtClient.top, rtClient.Width(), rtClient.Height() );
			Gdiplus::SolidBrush solidBrush( color );
			g.FillRectangle( &solidBrush, rectangle );
		}
		else
		{
			CPen pen, *poldpen = NULL;
			CBrush brush, *poldbrush = NULL;

			pen.CreatePen(PS_SOLID, 2, RGB(100, 200, 50));
			brush.CreateStockObject(NULL_BRUSH);

			poldpen = pDC->SelectObject(&pen);
			poldbrush = pDC->SelectObject(&brush);

			pDC->Rectangle(&rtClient);

			pDC->SelectObject(poldpen);
			pDC->SelectObject(poldbrush);
		}

	}
	else
		return FALSE;

	return TRUE;
}

BOOL CThumbImgWnd::DrawMouseLeave(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave)
{
	if (bMouseLeave == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);

		m_bMouseLeave = FALSE;
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CThumbImgWnd::DrawMouseSelected(CPaintDC* pDC, CRect rtClient, BOOL bMouseSelected)
{
	if (bMouseSelected == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 3, RGB(230, 0, 0));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CThumbImgWnd::DrawImage(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImage, rtImageOutline;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;
	rtImageOutline = rtClient;
	rtImageOutline.DeflateRect(5, 5, 5, 20);
	
	if (m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL)
	{
		rtDisplay = m_pUniImage->CalThumbDisplayRect(rtClient);
		rtDisplay.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtDisplay.Width(), rtDisplay.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		rtMemBitmap.SetRect(0, 0, rtDisplay.Width(), rtDisplay.Height());


		CBrush blackBrush(RGB(0, 0, 0));
		memDC.FillRect(&rtMemBitmap, &blackBrush);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);
		
		StretchDIBits(
			memDC.GetSafeHdc(),
			0,
			0,
			rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
			rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
			0,
			0,
			m_pUniImage->GetImageDes()->endx,
			m_pUniImage->GetImageDes()->endy,
			m_pUniImage->GetImageDes()->ibuff,
			(BITMAPINFO*)m_pUniImage->GetImageDes()->bmh,
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS
			
									  // StretchDIBits Arguments
									  //2: XDest [in] The x-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  //3: YDest [in] The y-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  //4: nDestWidth [in] The width, in logical units, of the destination rectangle.
									  //5: nDestHeight [in] The height, in logical units, of the destination rectangle.
									  //6: XSrc [in] The x-coordinate, in pixels, of the source rectangle in the image.
									  //7: YSrc [in] The y-coordinate, in pixels, of the source rectangle in the image.
									  //8: nSrcWidth [in] The width, in pixels, of the source rectangle in the image.

									  //9: nSrcHeight [in] The height, in pixels, of the source rectangle in the image.
									  //

		pDC->BitBlt(
			rtDisplay.left,
			rtDisplay.top,
			rtDisplay.Width(),
			rtDisplay.Height(),
			&memDC,
			0,
			0,
			SRCCOPY);
		//BitBlt Arguments
		//1: x, Specifies the logical x-coordinate of the upper-left corner of the destination rectangle.
		//2: y, Specifies the logical y-coordinate of the upper-left corner of the destination rectangle.
		//3: nWidth, Specifies the width (in logical units) of the destination rectangle and source bitmap.
		//4: nHeight, Specifies the height (in logical units) of the destination rectangle and source bitmap.
		//5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied. It must be NULL if dwRop specifies a raster operation that does not include a source.
		//6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		//7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		
		if (m_pUniImage->m_bImageDeleted == TRUE)
		{
			CPen pen, *oldpen = NULL;
			pen.CreatePen(PS_SOLID, 2, RGB(255, 0, 0));
			oldpen = pDC->SelectObject(&pen);

			pDC->MoveTo(rtDisplay.left, rtDisplay.top);
			pDC->LineTo(rtDisplay.right, rtDisplay.bottom);
			pDC->MoveTo(rtDisplay.right, rtDisplay.top);
			pDC->LineTo(rtDisplay.left, rtDisplay.bottom);
			
			pDC->SelectObject(oldpen);
		}


		memDC.SelectObject(poldBitmap);
		memDC.DeleteDC();
		memBitmap.DeleteObject();

	//	return TRUE;
	}

	
	CString strPos, strProc;
	CFont *poldfont;
	if (m_nThumbTotalNo > 0)
	{
		strPos.Format(L"%d/%d", m_nThumbNo + 1, m_nThumbTotalNo);
		
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(m_crFont);
		pDC->SetTextAlign(TA_LEFT | TA_TOP);
		poldfont = pDC->SelectObject(&m_Font);
		pDC->TextOutW(rtClient.right - 25, rtClient.bottom - 15, strPos);
		if (m_pUniImage->m_pImageDes == NULL)
		{
			CBrush* poldbrush = NULL;
			CBrush bkBrush(RGB(200, 200, 200));
			poldbrush = pDC->SelectObject(&bkBrush);
			pDC->Rectangle(rtImageOutline);
			pDC->SelectObject(poldbrush);
		}
		pDC->SelectObject(poldfont);
		// Procedure String Display
		poldfont = pDC->SelectObject(&m_FontProc);
		if (m_pSeries != NULL)
		{
			strProc = m_pSeries->m_SeriesContent.m_strSeriesDesc;
			rtImageOutline.DeflateRect(0, 20, 0, 10);
			pDC->SetBkColor(RGB(100, 100, 100));
			if (m_pUniImage->m_pImageDes == NULL)
			{
				pDC->SetTextColor(RGB(0, 0, 255));
			}
			else
			{
				pDC->SetTextColor(DEFAULT_WHITE);
			}
			CString strFirstWord;
			strFirstWord = strProc.Left(strProc.Find(' '));
			CSize szText = pDC->GetTextExtent(strFirstWord);
			if (rtImageOutline.Width() > 50)
			{
				if (szText.cx >= rtImageOutline.Width())
				{
					while (szText.cx >= rtImageOutline.Width() && m_fFontHeight > 10)
					{
						pDC->SelectObject(poldfont);
						m_FontProc.DeleteObject();
						m_fFontHeight -= 1;
						m_FontProc.CreateFont(m_fFontHeight, 0, 0, 0, FW_BOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
							CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
						poldfont = pDC->SelectObject(&m_FontProc);
						szText = pDC->GetTextExtent(strFirstWord);
					}
				}
			}

//			CString strProcTemp = strProc;
			
			pDC->DrawText(strProc.GetString(), rtImageOutline, DT_WORDBREAK | DT_CENTER);
			if (m_nThumbType == 2) // Worklist
			{
				if (m_pUniImage != NULL)
				{
					if (m_pUniImage->m_pImageDes == NULL && m_pSeries != NULL)
					{
						if (m_pSeries->m_SeriesContent.m_strFilePath.GetLength() > 0)
						{
							rtImageOutline.top += 30;
							rtImageOutline.bottom += 30;

							pDC->DrawText(L"Matched", rtImageOutline, DT_WORDBREAK | DT_CENTER);
						}
					}
				}
			}
		
			pDC->SelectObject(poldfont);
		}

	}
	return FALSE;
}

BOOL CThumbImgWnd::DrawEdge(CPaintDC* pDC, CRect rtClient, BOOL bDraw)
{
	if (bDraw == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
	}
	else
		return FALSE;

	return TRUE;
}
BOOL CThumbImgWnd::StartDragImageAssign()
{
	if (m_nThumbNo >= 0 && m_nThumbNo + 1 <= ((CThumbWnd*)GetParent())->m_pStudy->GetSeriesNum())
	{
		CSharedFile sf(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
		CString strData;

		if (m_pUniImage != NULL)
		{

			if (m_pSeries != NULL)
			{
				CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
				if (pStudy != NULL)
				{
					CImageObject* pIO = m_pSeries->GetImageObject(0);
					if (pIO != NULL)
					{
						strData.Format(L"%s|%s", pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename, pStudy->m_StudyContent.m_strStudyInstanceUID);
						if (strData.GetLength() > 0)
						{
							sf.Write(strData, strData.GetLength() * 2); // because read as byte but program is unicode(2byte for 1 charactor).

							HGLOBAL hData = sf.Detach();

							m_DataSrc.CacheGlobalData(CF_TEXT, hData);

							CRect rtClient;
							GetClientRect(&rtClient);
							DROPEFFECT dropEffect = m_DataSrc.DoDragDrop(DROPEFFECT_COPY, &rtClient);
						}
					}
				}
			}
		}
	}
	return TRUE;
}


BOOL CThumbImgWnd::StartDrag()
{
//	if (m_nThumbNo >= 0 && m_nThumbNo + 1 <= ((CThumbWnd*)GetParent())->GetThumbNailNum())
	if(m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL && m_pUniImage->m_pImageDes->ibuff != NULL)
	{
		CSharedFile sf(GMEM_MOVEABLE | GMEM_DDESHARE | GMEM_ZEROINIT);
		CString strData;
		strData.Format(_T("%d"), m_nThumbNo);
		sf.Write(strData, strData.GetLength() * 2); // because read as byte but program is unicode(2byte for 1 charactor).

		HGLOBAL hData = sf.Detach();

		m_DataSrc.CacheGlobalData(CF_TEXT, hData);

		CRect rtClient;
		GetClientRect(&rtClient);
		DROPEFFECT dropEffect = m_DataSrc.DoDragDrop(DROPEFFECT_COPY, &rtClient);
	}
	return TRUE;
}

BOOL CThumbImgWnd::SetUniImagePointer(CUniImage* pUniImage)
{
	
	if (pUniImage != NULL)
	{
		if (pUniImage->m_pImageDes != NULL)
		{
			if (m_pUniImage != NULL)
			{
				m_pUniImage->DeleteImage();
				delete m_pUniImage;
				m_pUniImage = NULL;
			}
			if (pUniImage->m_nOriWidth > 1200 || pUniImage->m_nOriWidth > 1200)
			{
				if (m_pUniImage != NULL)
					m_pUniImage = pUniImage->GetScaledCopy(0.1);
				else
				{
					m_pUniImage = new CUniImage;
					(*m_pUniImage) = (*pUniImage);
				}
			}
			else
			{
				m_pUniImage = new CUniImage;
				(*m_pUniImage) = (*pUniImage);
			}
		}

		// Register Drag & Drop
		if (m_bRegistered == FALSE)
		{
			Register(this);
			m_bRegistered = TRUE;
		}
		
		return TRUE;
	}
	return FALSE;
}; // only refer. do not keep the image.

BOOL CThumbImgWnd::SetSeries(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		m_pSeries = pSeries;
		return TRUE;
	}
	return FALSE;
}


void CThumbImgWnd::OnBtnDropDown()
{
	// loading a user resource.
	CImageObject* pIO = NULL;
	CAddProcedureDlg dlg;
	CThumbImgWnd* pThumbT = NULL;
	CString strBP, strPC;
	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CUniDataBox*  pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));


	int nIndex = 0, nSeries = 0, nMove = 0, i = 0, a = 0;

	pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	CMenu menu;
	menu.LoadMenu(IDR_MENU1);
	CMenu* pPopup = m_Menu.GetSubMenu(0);

	BOOL bDeleted = FALSE;
	if (m_pSeries == NULL)
	{
		//pPopup->DeleteMenu(ID_THUMBNAIL_UP, MF_BYCOMMAND);
		//pPopup->DeleteMenu(ID_THUMBNAIL_DOWN, MF_BYCOMMAND);
		//pPopup->DeleteMenu(ID_THUMBNAIL_DELETE, MF_BYCOMMAND);
		//pPopup->DeleteMenu(ID_THUMBNAIL_RECOVER, MF_BYCOMMAND);
		//pPopup->DeleteMenu(ID_THUMBNAIL_DELETEPROCEDURE, MF_BYCOMMAND);
		//pPopup->DeleteMenu(ID_THUMBNAIL_SENDTODEFAULTDESTINATION, MF_BYCOMMAND);
		pPopup->EnableMenuItem(ID_THUMBNAIL_UP, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DOWN, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DELETE, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_RECOVER, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DELETEPROCEDURE, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_SENDTODEFAULTDESTINATION, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_COPYPROCEDURE, MF_DISABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_CHANGEPROCEDURE, MF_DISABLED);
		if (pStudy != NULL)
		{
			if (m_pSeries == NULL && pStudy->GetSeriesNum() != 0)
			{
				pPopup->EnableMenuItem(ID_THUMBNAIL_ADDPROCEDURE, MF_DISABLED);
			}
			bDeleted = TRUE;
		}
		else
		{
			return;
		}

	}
	else
	{
		pPopup->EnableMenuItem(ID_THUMBNAIL_UP, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DOWN, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DELETE, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_RECOVER, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_DELETEPROCEDURE, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_SENDTODEFAULTDESTINATION, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_COPYPROCEDURE, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_CHANGEPROCEDURE, MF_ENABLED);
		pPopup->EnableMenuItem(ID_THUMBNAIL_ADDPROCEDURE, MF_ENABLED);
		if (m_nThumbType == 1)
		{
			pPopup->DeleteMenu(ID_THUMBNAIL_SENDTODEFAULTDESTINATION, MF_BYCOMMAND);
		}
		else if (m_nThumbType == 2)
		{
			pPopup->DeleteMenu(ID_THUMBNAIL_RECOVER, MF_BYCOMMAND);
			pPopup->DeleteMenu(ID_THUMBNAIL_COPYPROCEDURE, MF_BYCOMMAND);
		}

		if (m_pUniImage->m_pImageDes == NULL || m_pUniImage->m_pImageDes->ibuff == NULL)
		{
			//pPopup->EnableMenuItem(ID_THUMBNAIL_UP, MF_DISABLED);
			//pPopup->EnableMenuItem(ID_THUMBNAIL_DOWN, MF_DISABLED);
			pPopup->EnableMenuItem(ID_THUMBNAIL_DELETE, MF_DISABLED);
			pPopup->EnableMenuItem(ID_THUMBNAIL_RECOVER, MF_DISABLED);
			//pPopup->EnableMenuItem(ID_THUMBNAIL_DELETEPROCEDURE, MF_DISABLED);
			pPopup->EnableMenuItem(ID_THUMBNAIL_SENDTODEFAULTDESTINATION, MF_DISABLED);
			pPopup->EnableMenuItem(ID_THUMBNAIL_COPYPROCEDURE, MF_DISABLED);
			pPopup->EnableMenuItem(ID_THUMBNAIL_CHANGEPROCEDURE, MF_DISABLED);
		}
	}
	
	m_pXTPMenuBtn->SetMenu(pPopup);

	ASSERT(pPopup != NULL);

	DWORD dwStyle = m_pXTPMenuBtn->GetPushButtonStyle();
	ASSERT(m_pXTPMenuBtn->IsDropDownStyle());

	CXTPWindowRect rect(m_pXTPMenuBtn);
	
	rect.left += 30;
	rect.right += 30;
	//if (m_pSeries == NULL)
	//{
	//	rect.top += 100;
	//}
	int nCmd = TrackPopupMenu(pPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_RETURNCMD,
		dwStyle == xtpButtonDropDownRight ? rect.right : rect.left, dwStyle == xtpButtonDropDownRight ? rect.top : rect.bottom, 0, GetSafeHwnd() , 0);

	if (nCmd == 0) return;

	CString strLog;

	if (m_nThumbType == 2) // worklist
	{
		if (pCapWnd->m_pCaptureBaseWnd->CheckStudyOpened(pStudy->GetStudyKey()))
		{
			CMsgBox dlg(this);
			CString strMsg, strCap;
			strMsg = pBox->LS(MSG_EXAM_OPENED);	strCap = pBox->LS(MSG_CAP_WARNING);
			int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);
			return;
		}
	}

	if (nCmd > 0)
	{
		switch (nCmd)
		{
		case ID_THUMBNAIL_UP:
			//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetSeries(0, m_nThumbNo);
			ThumbUp();
			break;
		case ID_THUMBNAIL_DOWN:
			ThumbDown();
			break;
		case ID_THUMBNAIL_DELETE:
			strLog.Format(L"[Delete Image] : %s \n", m_pSeries->m_SeriesContent.m_strSeriesDesc);
			UniTrace(strLog);

			ThumbImgDelete();
			break;
		case ID_THUMBNAIL_ADDPROCEDURE: // Add new procedure at the end of list
				// Dialog to get the informatiion
				if (dlg.DoModal() == IDOK)
				{
					int nSeriesNum = 0, nMoveCompensation = 0;
					if (pStudy != NULL)
					{
						nSeriesNum = pStudy->GetSeriesNum();
						if (nSeriesNum == 0)
							nMoveCompensation = 1;

						if (m_pSeries == NULL && nSeriesNum > 0)
						{
							CSeries* pSeriesLast = NULL;
							pSeriesLast = pStudy->GetSeries(nSeriesNum - 1);
							if (pSeriesLast != NULL)
							{
								m_pSeries = pSeriesLast;
							}
						}
					}
					CSeries* pSeriesAdd = NULL;
					for (int i = pBox->m_pUserProfile->m_vPairPSAdd.size() -1; i > -1; i--)
					{
						CString strProc = pBox->m_pUserProfile->m_vPairPSAdd[i].second;

						pSeriesAdd = AddProc(strProc, nMoveCompensation);

						strLog.Format(L"[Add Procedure] : %s\n", strProc);
						UniTrace(strLog);
					}
					if (m_nThumbType != 2)
					{
						((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
					}
				}
				//if (dlg.DoModal() == IDOK)
				//{
				//	CSeries* pSeriesAdd = NULL;
				//	for (int i = 0; i < pBox->m_pUserProfile->m_vPairPSAdd.size() ;  i++)
				//	{
				//		CString strProc = pBox->m_pUserProfile->m_vPairPSAdd[i].second;
				//		if(i == 0)
				//			pSeriesAdd = AddProcNew(strProc);
				//		else
				//			AddProcNew(strProc);
				//	}
				//	if (m_nThumbType != 2)
				//	{
				//		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
				//	}
				//}
				else
				{
					return;
				}


			break;
		case ID_THUMBNAIL_DELETEPROCEDURE:
			if (m_pSeries != NULL)
			{
				strLog.Format(L"[Delete Procedure] : %s \n", m_pSeries->m_SeriesContent.m_strSeriesDesc);
				UniTrace(strLog);
				pBox->GetStMan()->CancelStitching(pStudy);
				DelProc();
			}
			break;
		case ID_THUMBNAIL_SENDTODEFAULTDESTINATION:

			((CThumbWnd*)GetParent())->SendSelectedImage();

			//if (m_pSeries != NULL)
			//{
			//	pIO = m_pSeries->GetImageObject(0);
			//	if (pIO != NULL)
			//	{
			//		DcmSendObject((void*)pIO);

			//		if(m_pUniImage != NULL)
			//		{
			//			if (pIO->m_pUniImage != NULL)
			//				m_pUniImage->m_bImageSent = pIO->m_pUniImage->m_bImageSent;
			//			
			//			if (pIO->m_pUniThumb != NULL)
			//				m_pUniImage->m_bImageSent = pIO->m_pUniThumb->m_bImageSent;

			//			Invalidate();
			//		}
			//	}
			//}
			//SetTimer(300, 500, NULL);
			break;
		case ID_THUMBNAIL_RECOVER:
			if (m_pSeries != NULL)
			{
				RecoverImage();
				strLog.Format(L"[Recover Image] : %s \n", m_pSeries->m_SeriesContent.m_strSeriesDesc);
				UniTrace(strLog);
			}
			break;
		case ID_THUMBNAIL_COPYPROCEDURE:
			if (m_pSeries != NULL)
			{
				CSeries* pSeriesAdd = NULL;
				pSeriesAdd = CopyProc(m_pSeries);
				if (pSeriesAdd != NULL)
				{
					((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->ResetCurImgRecv();

					strLog.Format(L"[Copy Procedure] : %s \n", m_pSeries->m_SeriesContent.m_strSeriesDesc);
					UniTrace(strLog);
				}
				//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
				//(CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->FindandSetCurImgRecv();
			}
			break;
		case ID_THUMBNAIL_CHANGEPROCEDURE:
			if (m_pSeries != NULL)
			{
				ChangeProc(m_pSeries);
				strLog.Format(L"[Change Procedure] : %s \n", m_pSeries->m_SeriesContent.m_strSeriesDesc);
				UniTrace(strLog);
			}
			break;
		default:
			break;
		}
	}
	((CThumbWnd*)GetParent())->Invalidate();
}

void CThumbImgWnd::ThumbUp(CSeries* pSeriesAdd, CThumbImgWnd* pThumb)
{
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	
	if (m_nThumbType == 2) // Worklist
	{
		if (pSeriesAdd == NULL && pThumb == NULL)
		{
			((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(m_pSeries, 0);
			((CThumbWnd*)GetParent())->ImageWndUp(this);
		}
		else
		{
			((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(pSeriesAdd, 0);
			// Check last image Wnd and Up
			((CThumbWnd*)GetParent())->ImageWndUp(pThumb);
		}
		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pFBM->UpdateAllSeries(pStudy);
	}
	else // Viewer
	{
		if (pSeriesAdd == NULL && pThumb == NULL)
		{
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(m_pSeries, 0);
			((CThumbWnd*)GetParent())->ImageWndUp(this);
		}
		else
		{
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(pSeriesAdd, 0);
			// Check last image Wnd and Up
			((CThumbWnd*)GetParent())->ImageWndUp(pThumb);
		}
		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pFBM->UpdateAllSeries(pStudy);
	}

}

void CThumbImgWnd::ThumbDown(CSeries* pSeriesAdd, CThumbImgWnd* pThumb)
{
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	 
	if (m_nThumbType == 2) // Worklist
	{
		if (pSeriesAdd == NULL && pThumb == NULL)
		{
			((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(m_pSeries, 1);
			((CThumbWnd*)GetParent())->ImageWndDown(this);
		}
		else
		{
			((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(pSeriesAdd, 1);
			// Check last image Wnd and Up
			((CThumbWnd*)GetParent())->ImageWndDown(pThumb);
		}
		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pFBM->UpdateAllSeries(pStudy);
	}
	else // Viewer
	{
		if (pSeriesAdd == NULL && pThumb == NULL)
		{
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(m_pSeries, 1);
			((CThumbWnd*)GetParent())->ImageWndDown(this);
		}
		else
		{
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->ChangeSeriesOrder(pSeriesAdd, 1);
			// Check last image Wnd and Up
			((CThumbWnd*)GetParent())->ImageWndDown(pThumb);
		}
		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pFBM->UpdateAllSeries(pStudy);
	}

}

void CThumbImgWnd::ThumbImgDelete()
{
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	CImageObject* pIO = NULL;
	CString strFile, strDest, strDate, strTime, strJpg;
	if (m_nThumbType == 2) // worklist
	{
		// Block Current Display
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);
		// Delete CUniImage
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			// Reset Image Link - Path and so on.
			if (pFBM->DeleteImageObject(pIO->m_ObjectContent.m_nObjectKey) == TRUE)
			{
				pIO->ResetImage();
				// Delete Local File?
				strFile = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				strJpg = strFile.Left(strFile.GetLength() - 3);
				strJpg += L"jpg";
				// Data Time
				COleDateTime Datetime;
				Datetime = COleDateTime::GetCurrentTime();
				strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
				strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
				strDest.Format(L"%s.del.%s", strFile, strDate+strTime);
				// Rename
				CFile::Rename(strFile, strDest);
				strDest.Format(L"%s.del.%s", strJpg, strDate + strTime);
				CFile::Rename(strJpg, strDest);
				if (m_pUniImage != NULL)
				{
					m_pUniImage->DeleteImage();
					delete m_pUniImage;

					m_pUniImage = new CUniImage;
				}
				// Change m_bImageReceive in Series
				m_pSeries->SetCurImageReceive(TRUE);
			}
		}		
		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		//((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
	}
	else
	{
		//CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		//int nSeries = pStudy->GetSeriesNum();
		//for (int i = 0; i < nSeries; i++)
		//{
		//	CSeries* pSeries = pStudy->GetSeries(i);
		//	if(pSeries)
		//}
		m_pSeries->m_bDeleted = TRUE;
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			pIO->SetImageDeleted(TRUE);
			if (m_pUniImage != NULL)
			{
				m_pUniImage->m_bImageDeleted = TRUE;
			}
			Invalidate();

			CString strProc = m_pSeries->m_SeriesContent.m_strSeriesDesc;
			AddProcForDelete(strProc);
		}
		//// Block Current Display
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);
		//// Delete CUniImage
		//pIO = m_pSeries->GetImageObject(0);
		//if (pIO != NULL)
		//{
		//	pIO->ResetImage();
		//	delete m_pUniImage;
		//	m_pUniImage = NULL;
		//}
		//// Change m_bImageReceive in Series
		//m_pSeries->SetCurImageReceive(TRUE);
		//((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
	}
}

//void CThumbImgWnd::ThumbImgDelete()
//{
//	CUniFBManager* pFBM = NULL;
//	pFBM = CUniFBManager::GetInstance();
//	CImageObject* pIO = NULL;
//	CString strFile, strDest, strDate, strTime, strJpg;
//	if (m_nThumbType == 2) // worklist
//	{
//		// Block Current Display
//		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);
//		// Delete CUniImage
//		pIO = m_pSeries->GetImageObject(0);
//		if (pIO != NULL)
//		{
//			// Reset Image Link - Path and so on.
//			if (pFBM->DeleteImageObject(pIO->m_ObjectContent.m_nObjectKey) == TRUE)
//			{
//				pIO->ResetImage();
//				// Delete Local File?
//				strFile = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
//				strJpg = strFile.Left(strFile.GetLength() - 3);
//				strJpg += L"jpg";
//				// Data Time
//				COleDateTime Datetime;
//				Datetime = COleDateTime::GetCurrentTime();
//				strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
//				strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
//				strDest.Format(L"%s.del.%s", strFile, strDate + strTime);
//				// Rename
//				CFile::Rename(strFile, strDest);
//				strDest.Format(L"%s.del.%s", strJpg, strDate + strTime);
//				CFile::Rename(strJpg, strDest);
//				if (m_pUniImage != NULL)
//				{
//					m_pUniImage->DeleteImage();
//					delete m_pUniImage;
//
//					m_pUniImage = new CUniImage;
//				}
//				// Change m_bImageReceive in Series
//				m_pSeries->SetCurImageReceive(TRUE);
//			}
//		}
//		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
//		//((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
//	}
//	else
//	{
//		// Block Current Display
//		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);
//		// Delete CUniImage
//		pIO = m_pSeries->GetImageObject(0);
//		if (pIO != NULL)
//		{
//			pIO->ResetImage();
//			delete m_pUniImage;
//			m_pUniImage = NULL;
//		}
//		// Change m_bImageReceive in Series
//		m_pSeries->SetCurImageReceive(TRUE);
//		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
//		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
//	}
//}
CSeries*  CThumbImgWnd::AddProc(CString strPC, int nCompensation)
{
	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CThumbImgWnd* pThumbT = NULL;
	CUniDataBox* pBox = NULL;
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();

	int nIndex = 0, nSeries = 0, nMove = 0;
	
	if (m_nThumbType == 2) // worklist
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->AddProcedure(pStudy, strPC);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateWorklistThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		{
			__int64 nSeriesKey = -1;
			pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
			if (nSeriesKey > 0)
			{
				pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
				pFBM->UpdateAllSeries(pStudy);
			}
		}
		//// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		
		if (nCompensation > 0)
		{
			nIndex = 0;
			nSeries += 1;
		}
		
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		if (nMove < 0) nMove = 0;
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
	else
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->AddProcedure(pStudy, strPC);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		*(pSeriesAdd->m_pProc) = *(pBox->GetProcM()->GetProc(pSeriesAdd->m_SeriesContent.m_strSeriesDesc));
		pSeriesAdd->SetImageProcessingParameters();


		//if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		//{
		//	__int64 nSeriesKey = -1;
		//	pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
		//	if (nSeriesKey > 0)
		//	{
		//		pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
		//		pFBM->UpdateAllSeries(pStudy);
		//	}
		//}
		// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		
		if (nCompensation > 0)
		{
			nIndex = 0;
			nSeries += 1;
		}
		
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		if (nMove < 0) nMove = 0;
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
	return pSeriesAdd;
}

CSeries* CThumbImgWnd::AddStitchingProc(CString strProc)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nIndex = 0, nSeries = 0, nMove = 0, i = 0, a = 0;

	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	int nSeriesNum = 0, nMoveCompensation = 0;
	if (pStudy != NULL)
	{
		nSeriesNum = pStudy->GetSeriesNum();
		if (nSeriesNum == 0)
			nMoveCompensation = 1;

		if (m_pSeries == NULL && nSeriesNum > 0)
		{
			CSeries* pSeriesLast = NULL;
			pSeriesLast = pStudy->GetSeries(nSeriesNum - 1);
			if (pSeriesLast != NULL)
			{
				m_pSeries = pSeriesLast;
			}
		}
	}
	else
		return FALSE;

	pSeriesAdd = AddProcForStitching(strProc, nMoveCompensation);

	strLog.Format(L"[Add Procedure] : %s\n", strProc);
	UniTrace(strLog);

	//if (m_nThumbType != 2)
	//{
	//	((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
	//}

	return pSeriesAdd;
}
CSeries*  CThumbImgWnd::AddProcForStitching(CString strPC, int nCompensation)
{
	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CThumbImgWnd* pThumbT = NULL;
	CUniDataBox* pBox = NULL;
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();

	int nIndex = 0, nSeries = 0, nMove = 0;

	// Add series to study and set up thumbnail.
	pStudy = ((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->m_pStudy;
	pSeriesAdd = ((CThumbWnd*)GetParent())->AddProcedure(pStudy, strPC);
	// Add to thumb wnd.
	((CThumbWnd*)GetParent())->SetStudy(pStudy);
	// Assign image and set status
	((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
	// Refresh(Rearrange window)
	((CThumbWnd*)GetParent())->RefreshImageWnd();

	*(pSeriesAdd->m_pProc) = *(pBox->GetProcM()->GetProc(pSeriesAdd->m_SeriesContent.m_strSeriesDesc));
	//pSeriesAdd->SetImageProcessingParameters();
	//pSeriesAdd->m_pProc->m_strProcName = L"Stitching";

	// Move series/thumbnail at the below of triggered thumb img wnd.
	nIndex = pStudy->GetSeriesIndex(m_pSeries);
	nSeries = pStudy->GetSeriesNum();

	if (nCompensation > 0)
	{
		nIndex = 0;
		nSeries += 1;
	}

	nMove = nSeries - (nIndex + 2);
	// Get Last thumbnail wnd because new proc is added at the end of list.
	pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
	if (nMove < 0) nMove = 0;
	for (int i = 0; i < nMove; i++)
	{
		if (pSeriesAdd != NULL)
			ThumbUp(pSeriesAdd, pThumbT);
	}

	((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	
	return pSeriesAdd;
}

void CThumbImgWnd::AddProcForDelete(CString strPC)
{
	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CThumbImgWnd* pThumbT = NULL;
	CUniDataBox* pBox = NULL;
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();

	int nIndex = 0, nSeries = 0, nMove = 0;

	if (m_nThumbType == 2) // worklist
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->AddProcedure(pStudy, strPC);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateWorklistThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		{
			__int64 nSeriesKey = -1;
			pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
			if (nSeriesKey > 0)
			{
				pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
				pFBM->UpdateAllSeries(pStudy);
			}
		}
		//// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		if (nMove < 0) nMove = 0;
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
	else
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->AddProcedure(pStudy, strPC);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		*(pSeriesAdd->m_pProc) = *(pBox->GetProcM()->GetProc(pSeriesAdd->m_SeriesContent.m_strSeriesDesc));
		pSeriesAdd->SetImageProcessingParameters();


		if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		{
			__int64 nSeriesKey = -1;
			pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
			if (nSeriesKey > 0)
			{
				pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
				pFBM->UpdateAllSeries(pStudy);
			}
		}
		// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		pThumbT->RevokeDragDrop();

		if (nMove < 0) nMove = 0;

		nMove += 1; // to locate upper deleted.
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
}
void CThumbImgWnd::DelProc()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	CString strFile, strDest, strDate, strTime, strJpg;
	CImageObject* pIO = NULL;
	CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	//if (pStudy->GetSeriesNum() == 1)
	//{
	//	CMsgBox msg(this);
	//	msg.MessageBoxW(pBox->LS(MSG_FAIL_DELPROC_ONEIMG), L"Warning", 1000, IDOK);
	//	return;
	//}

	if (m_nThumbType == 2) // worklist
	{
		__int64 nSeriesKey = -1;
		pFBM->GetSeriesKey(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
		// Delete Image
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			strFile = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
			if (strFile.GetLength())
			{
				//strJpg = strFile.Left(strFile.GetLength() - 3);
				//strJpg += L"jpg";
				//// Data Time
				//COleDateTime Datetime;
				//Datetime = COleDateTime::GetCurrentTime();
				//strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
				//strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
				//strDest.Format(L"%s.del.%s", strFile, strDate + strTime);
				//// Rename
				//if (pBox->AccessFile(strFile) == TRUE)
				//	CFile::Rename(strFile, strDest);
				//strDest.Format(L"%s.del.%s", strJpg, strDate + strTime);
				//if (pBox->AccessFile(strJpg) == TRUE)
				//	CFile::Rename(strJpg, strDest);
			}
		}
		// Delete Series
		((CThumbWnd*)GetParent())->DeleteSeries(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID);

		// Delete ThumbImage.
		this->m_bDisplay = FALSE;
		((CThumbWnd*)GetParent())->CallDeleteImageWnd(this);

		// Add 1 More at the end of list.
		((CThumbWnd*)GetParent())->AddImageWnd();
		
		
		
		if (nSeriesKey > 0)
		{
			if (pFBM->DeleteSeries(nSeriesKey) == TRUE)
			{
				pFBM->UpdateAllSeries(pStudy);
			}
		}
	}
	else
	{
		__int64 nSeriesKey = -1;
		pFBM->GetSeriesKey(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
		// Delete Image
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			strFile = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
			if (strFile.GetLength())
			{
				//strJpg = strFile.Left(strFile.GetLength() - 3);
				//strJpg += L"jpg";
				//// Data Time
				//COleDateTime Datetime;
				//Datetime = COleDateTime::GetCurrentTime();
				//strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
				//strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
				//strDest.Format(L"%s.del.%s", strFile, strDate + strTime);
				//// Rename
				//if (pBox->AccessFile(strFile) == TRUE)
				//	CFile::Rename(strFile, strDest);
				//strDest.Format(L"%s.del.%s", strJpg, strDate + strTime);
				//if (pBox->AccessFile(strJpg) == TRUE)
				//	CFile::Rename(strJpg, strDest);
			}
		}
		// Block Current Display
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);

		// Delete Series
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->DeleteSeries(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID);

		// Delete ThumbImage.
		//this->m_bDisplay = FALSE;
		//((CThumbWnd*)GetParent())->CallDeleteImageWnd(this);
		
		// Add 1 More at the end of list.
		((CThumbWnd*)GetParent())->AddImageWnd();
		
		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

		if (nSeriesKey > 0)
		{
			if (pFBM->DeleteSeries(nSeriesKey) == TRUE)
			{
				pFBM->UpdateAllSeries(pStudy);
			}
		}		
		/////////////////////////////////////////////////////////////////////////
		int nThumbNo = 0, nSeriesNo = 0;
		m_nThumbNo - 1 < 0 ? nThumbNo = 0 : nThumbNo = m_nThumbNo;

		nSeriesNo = pStudy->GetSeriesNum();

		if (nThumbNo >= nSeriesNo)
		{
			nThumbNo -= 1;
		}

		if (((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetSeries(0, nThumbNo) == FALSE)
		{
			return;
		}

		// Delete ThumbImage.
		this->m_bDisplay = FALSE;
		((CThumbWnd*)GetParent())->CallDeleteImageWnd(this);




		//Invalidate(TRUE);
		// Update All Thumbnail
		//	((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->FindandSetCurImgRecv();
	}
}

void CThumbImgWnd::DelProcSave()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	CString strFile, strDest, strDate, strTime, strJpg;
	CImageObject* pIO = NULL;
	CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	if (pStudy->GetSeriesNum() == 1)
	{
		CMsgBox msg(this);
		msg.MessageBoxW(pBox->LS(MSG_FAIL_DELPROC_ONEIMG), L"Warning", 1000, IDOK);
		return;
	}

	if (m_nThumbType == 1) // Image View
	{
		__int64 nSeriesKey = -1;
		pFBM->GetSeriesKey(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
		// Delete Image
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			strFile = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
			if (strFile.GetLength())
			{
				//strJpg = strFile.Left(strFile.GetLength() - 3);
				//strJpg += L"jpg";
				//// Data Time
				//COleDateTime Datetime;
				//Datetime = COleDateTime::GetCurrentTime();
				//strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
				//strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
				//strDest.Format(L"%s.del.%s", strFile, strDate + strTime);
				//// Rename
				//if (pBox->AccessFile(strFile) == TRUE)
				//	CFile::Rename(strFile, strDest);
				//strDest.Format(L"%s.del.%s", strJpg, strDate + strTime);
				//if (pBox->AccessFile(strJpg) == TRUE)
				//	CFile::Rename(strJpg, strDest);
			}
		}
		// Block Current Display
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->CleanSeriesWnd(0);

		// Delete Series
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->DeleteSeries(m_pSeries->m_SeriesContent.m_strSeriesInstanceUID);

		// Delete ThumbImage.
		//this->m_bDisplay = FALSE;
		//((CThumbWnd*)GetParent())->CallDeleteImageWnd(this);

		// Add 1 More at the end of list.
		((CThumbWnd*)GetParent())->AddImageWnd();

		CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

		if (nSeriesKey > 0)
		{
			if (pFBM->DeleteSeries(nSeriesKey) == TRUE)
			{
				pFBM->UpdateAllSeries(pStudy);
			}
		}
		// Delete ThumbImage.
		this->m_bDisplay = FALSE;
		//((CThumbWnd*)GetParent())->CallDeleteImageWnd(this);
		((CThumbWnd*)GetParent())->AddDelProc(this);

		// Update All Thumbnail
		//	((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->FindandSetCurImgRecv();
	}
}

void CThumbImgWnd::DelProcClose()
{

}

void CThumbImgWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (nIDEvent == 100)
	{
		KillTimer(100);
		//CRect rt;
		//rt.SetRect(m_ptLButtonDown.x - 20, m_ptLButtonDown.y - 20, m_ptLButtonDown.x + 20, m_ptLButtonDown.y + 20);
		//if (rt.PtInRect(m_ptMouseMove) == TRUE)
		if(m_ptLButtonDown.x == m_ptMouseMove.x && m_ptLButtonDown.y == m_ptMouseMove.y)
		{
			((CThumbWnd*)this->GetParent())->m_bProcMove = TRUE;
			((CThumbWnd*)this->GetParent())->m_pThumImageWndMoveStart = this;
			((CThumbWnd*)this->GetParent())->m_nThumbNoMoveStart = m_nThumbNo;
			SetTimer(200, 5000, NULL);
			Invalidate(TRUE);
		}

	}
	else if (nIDEvent == 200)
	{
		((CThumbWnd*)this->GetParent())->m_bProcMove = FALSE;
		((CThumbWnd*)this->GetParent())->m_pThumImageWndMoveStart = NULL;
		((CThumbWnd*)this->GetParent())->m_nThumbNoMoveStart = -1;
		KillTimer(200);
	}
	else if (nIDEvent == 300)
	{
		KillTimer(300);
		for (int i = 0; i < 3; i++)
		{
			if (m_pSeries != NULL)
			{
				if (m_pSeries->m_SeriesContent.m_nStudyKey > 0)
				{
					if (pFBM->UpdateSentStatus(m_pSeries->m_SeriesContent.m_nStudyKey) == TRUE)
					{
						//Update 
						pFBM->UpdateStudyLevel(m_pSeries->m_SeriesContent.m_nStudyKey, 300); // Sent Successful

						//CString strDestPrev = pFBM->GetSentDest(m_pSeries->m_SeriesContent.m_nStudyKey), strPeerAETitle;
						CString strDestPrev, strPeerAETitle;

						int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();

						for (int i = 0; i < nSize; i++)
						{
							CString strDefault;
							CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
							if (netDest.m_bDefaultSend == TRUE)
							{
								strPeerAETitle = netDest.m_strAETitle;
								break;
							}
							else
								continue;
						}
						//if (strDestPrev.GetLength() > 0)
						//	strDestPrev += (L"/" + strPeerAETitle);
						//else
						//	strDestPrev = strPeerAETitle;
						strDestPrev = strPeerAETitle;
						pFBM->UpdateSentDest(m_pSeries->m_SeriesContent.m_nStudyKey, strDestPrev);

						if (m_nThumbType == 2) // Worklist
						{
							CThumbView* pThumbView = (CThumbView*)(GetParent()->GetParent());
pThumbView->m_pWorklistFrame->RefreshWorklist();
						}

						break;
					}
				}
			}
			Sleep(1500);
		}
	}
	CWnd::OnTimer(nIDEvent);
}

BOOL CThumbImgWnd::DrawSent(CPaintDC* pDC, CRect rtClient, BOOL bDraw)
{
	if (bDraw == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		CFont* pOldFont = NULL;
		pOldFont = pDC->SelectObject(&m_Font);
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(m_crFont);
		pDC->TextOutW(rtClient.left + 5, rtClient.top + 5, L"S");
		pDC->SelectObject(pOldFont);
	}
	else
		return FALSE;

	return TRUE;

}

void CThumbImgWnd::RecoverImage()
{
	CImageObject* pIO = NULL;
	m_pSeries->m_bDeleted = FALSE;
	pIO = m_pSeries->GetImageObject(0);
	if (pIO != NULL)
	{
		pIO->SetImageDeleted(FALSE);
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_bImageDeleted = FALSE;
		}
		Invalidate();
	}
}

void CThumbImgWnd::OnDropFiles(HDROP hDropInfo)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	UINT uiRet = DragQueryFile(hDropInfo, -1, NULL, NULL);
	if (uiRet == 1)
	{
		CString sTemp;
		DragQueryFile(hDropInfo, 0, sTemp.GetBuffer(MAX_PATH), MAX_PATH);
		SetWindowText(sTemp); // 오픈한 파일 패스를 에디트에 표시합니다.
	}
	else if (uiRet > 1) // 파일이 한개 이상일 경우
	{
		return;
	}

	CWnd::OnDropFiles(hDropInfo);
}
//
//DROPEFFECT CThumbImgWnd::OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
//{
//	return DROPEFFECT_COPY;;
//}
//void CThumbImgWnd::OnDragLeave(CWnd* pWnd)
//{
//	
//}
//DROPEFFECT CThumbImgWnd::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
//{
//	return DROPEFFECT_COPY;;
//}
BOOL CThumbImgWnd::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	CPoint lp(point);
	DPtoLP(GetDC()->m_hDC, &lp, 0);

	CString strDragSrc;
	if (pDataObject->IsDataAvailable(CF_TEXT))
	{
		HGLOBAL hData = pDataObject->GetGlobalData(CF_TEXT);
		CMemFile mf((BYTE*) ::GlobalLock(hData), ::GlobalSize(hData));
		LPWSTR str = strDragSrc.GetBufferSetLength(::GlobalSize(hData));
		mf.Read(str, ::GlobalSize(hData));
		::GlobalUnlock(hData);

		CString strFilename, strStudyInstanceUID;
		strFilename = str;

		strStudyInstanceUID = strFilename.Right(strFilename.GetLength() - strFilename.ReverseFind('|') - 1);
		strFilename = strFilename.Left(strFilename.ReverseFind('|'));
		

		if (((CThumbWnd*)GetParent())->m_pStudy != NULL)
		{
			CString strThisStudyInstanceUID;
			strThisStudyInstanceUID = ((CThumbWnd*)GetParent())->m_pStudy->m_StudyContent.m_strStudyInstanceUID;

			if (strStudyInstanceUID != strThisStudyInstanceUID)
			{
				if (m_pUniImage != NULL)
				{
					if (m_pUniImage->m_pImageDes != NULL)
					{
						if (strFilename.GetLength() > 0)
						{
							if (DragDropMove(strFilename) == TRUE)
							{
								CEditFrame* pEditFrame = ((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->m_pWorklistFrameEdit;
								if (pEditFrame != NULL)
								{
									int nLoc = ((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->m_nViewLoc;

									//nLoc == 0 ? nLoc = 1 : nLoc = 0;

									pEditFrame->SetSelection(nLoc);

									pEditFrame->RunRefreshWorklist(strThisStudyInstanceUID, nLoc, 2000);
								}
							}
						}
					}
					else
					{
						CEditFrame* pEditFrame = ((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->m_pWorklistFrameEdit;

						if (pEditFrame != NULL)
						{
							int nLoc = ((CThumbView*)((CThumbWnd*)GetParent())->GetParent())->m_nViewLoc;

							nLoc == 0 ? nLoc = 1 : nLoc = 0;

							pEditFrame->SetSelection(nLoc);

							m_pSeries->m_SeriesContent.m_strFilePath = strFilename;
							Invalidate();
						}
						
					}
				}
			}
		}
	}
	return __super::OnDrop(pWnd, pDataObject, dropEffect, point);
}


BOOL CThumbImgWnd::CreateButton()
{

	m_UniBtnFac.SetParentWnd(this);
	CUniButton* pBtn = NULL;
	m_UniBtnFac.RegisterEventHandler((UniBtnNotify)CThumbImgWnd::CallbackNotify);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"M", L"Tahoma", 12.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) m_pUniBtnMenu = pBtn;

	return TRUE;
}

BOOL CThumbImgWnd::ClearButton()
{
	if (m_pUniBtnMenu != NULL)
	{
		if(IsWindow(m_pUniBtnMenu->GetSafeHwnd()))
		{
			m_pUniBtnMenu->DestroyWindow();
		}

		delete m_pUniBtnMenu;
		
		m_pUniBtnMenu = NULL;
		
		return TRUE;
	}
	return TRUE;
}


int CThumbImgWnd::CallbackNotify(int nBtnID, void* pBtnPack)
{
	CUniButtonEvent event, *pEvent = NULL;
	pEvent = (CUniButtonEvent*)pBtnPack;
	event.m_nStep = (pEvent)->m_nStep;
	event.m_strBtnName = (pEvent)->m_strBtnName;
	event.m_bReset = (pEvent)->m_bReset;
	event.m_pParentWnd = (pEvent)->m_pParentWnd;
	delete pEvent;
	pEvent = NULL;

	CThumbImgWnd* pWnd = (CThumbImgWnd*)event.m_pParentWnd;

	if (nBtnID == 0) // Edit Info
	{
		int nIndex = -1;
		pWnd->OnBtnDropDown();

	}

	return 0;
}

BOOL CThumbImgWnd::DragDropMove(CString strFilename)
{
	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CMsgBox dlg;
	CString strMsg, strCap;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;
	CUniDcmHeader unidcm;
	CSeries* pSeries = NULL;
	
	pStudy = ((CThumbWnd*)(GetParent()))->m_pStudy;
	pSeries = m_pSeries;

	if (pStudy != NULL && pSeries != NULL)
	{
		// 1. Check the exam is opened.
		if (!pCapWnd->m_pCaptureBaseWnd->CheckStudyOpened(pStudy->GetStudyKey()))
		{
			CString strPath, strDest, strSpoolDest;
			strMsg = pBox->LS(MSG_MOVE_IMAGE);
			int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);
			if (nRet == IDOK)
			{

					strPath = strFilename;
					strDest = strPath + L".new";
					// 1. Create Backup
					CopyFile(strPath, strDest, FALSE);
					// 2. Change Patient Information
					CString strBDate;
					if (pStudy->m_StudyContent.m_strPatientBirthDate != 10)
					{
						strBDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Right(2));
					}
					CString strSeriesInstanceUID = pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID);
					CString strSOPInstanceUID = pBox->GenSOPInstanceUID(strSeriesInstanceUID);
					unidcm.EditPatientInformation(
						strPath, pSeries->m_SeriesContent.m_nSeriesNo + 1,
						pStudy->m_StudyContent.m_strPatientName, pStudy->m_StudyContent.m_strPatientID,
						pStudy->m_StudyContent.m_strAccessNo, pStudy->m_StudyContent.m_strPatientBirthDate,
						pStudy->m_StudyContent.m_strPatientAge, pStudy->m_StudyContent.m_strPatientSex,
						pStudy->m_StudyContent.m_strBodyPart, pStudy->m_StudyContent.m_strStudyDesc,
						pStudy->m_StudyContent.m_strStudyInstanceUID, strSeriesInstanceUID, strSOPInstanceUID);

					// 3. Move to Spool
					CString strFilenameOnly = strFilename.Right(strFilename.GetLength() - strFilename.ReverseFind(L'\\') - 1);
					
					strSpoolDest = g_strSpoolDirectory + L"\\" + strFilenameOnly;

					if (MoveFileEx(strPath, strSpoolDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					{
						DWORD dwError = GetLastError();
						CString strLog;
						strLog.Format(L"Paste image : moving original to spool fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strPath, strPath);
						UniTrace(strLog);
						//g_LogManager.WriteLogEntry(1, strLog); // for developer
					}

					// 4. Rename backup image.
					if (MoveFileEx(strDest, strPath, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					{
						DWORD dwError = GetLastError();
						CString strLog;
						strLog.Format(L"Paste image : Original image rename fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDest, strPath);
						UniTrace(strLog);
						//g_LogManager.WriteLogEntry(1, strLog); // for developer
					}
					
					// 5. Move Original
					CString strOriMoveDest, strOri;
					CSeries* pSeries = pStudy->GetSeries(0);
					if (pSeries != NULL)
					{
						CImageObject* pIO = pSeries->GetImageObject(0);
						if (pIO != NULL)
						{
							strOriMoveDest = pIO->m_ObjectContent.m_strFullPath;
							if (strOriMoveDest.GetLength() > 0)
							{
								CString strFile;
								strFile = strFilenameOnly.Left(strFilenameOnly.ReverseFind(L'.')) + L"_O.dcm";
								strOriMoveDest = pIO->m_ObjectContent.m_strFullPath + strFile;

								strOri = strPath.Left(strPath.ReverseFind(L'.')) + L"_O.dcm";
								
								//if (MoveFileEx(strOri, strOriMoveDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
								if (CopyFile(strOri, strOriMoveDest, FALSE) == 0)
								{
									DWORD dwError = GetLastError();
									CString strLog;
									strLog.Format(L"Paste image : Original(_O.dcm) image copy fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDest, strPath);
									UniTrace(strLog);
									//g_LogManager.WriteLogEntry(1, strLog); // for developer
								}
							}
						}
					}

				// 4. Refresh worklist by Timer.
				SetTimer(100, 1500, NULL);
			}
		}
		else
		{
			strMsg = pBox->LS(MSG_EXAM_OPENED);
			int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);
			return FALSE;
		}
	}

	return TRUE;
}

void CThumbImgWnd::RevokeDragDrop()
{
	Revoke();
	m_bRegistered = FALSE;
}

BOOL CThumbImgWnd::SendImage()
{
	CImageObject* pIO = NULL;

	if (m_pSeries != NULL)
	{
		pIO = m_pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			DcmSendObject((void*)pIO);

			if (m_pUniImage != NULL)
			{
				if (pIO->m_pUniImage != NULL)
					m_pUniImage->m_bImageSent = pIO->m_pUniImage->m_bImageSent;

				if (pIO->m_pUniThumb != NULL)
					m_pUniImage->m_bImageSent = pIO->m_pUniThumb->m_bImageSent;

				Invalidate();
			}
		}
	}
	SetTimer(300, 500, NULL);
	return TRUE;
}

BOOL CThumbImgWnd::SendImage(CStudy* pStudy)
{
	CImageObject* pIO = NULL;
	CString strCurSeriesInstanceUID, strFirstSeriesInstanceUID;
	if (pStudy != NULL)
	{
		if (m_pSeries != NULL)
		{
			pIO = m_pSeries->GetImageObject(0);
			if (pIO != NULL)
			{
				strCurSeriesInstanceUID = m_pSeries->m_SeriesContent.m_strSeriesInstanceUID;
				strFirstSeriesInstanceUID = pStudy->GetSeries(0)->m_SeriesContent.m_strSeriesInstanceUID;
				//DcmSendObject((void*)pIO);
				DcmSendObject(pIO, strCurSeriesInstanceUID, strFirstSeriesInstanceUID);

				if (m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage != NULL)
						m_pUniImage->m_bImageSent = pIO->m_pUniImage->m_bImageSent;

					if (pIO->m_pUniThumb != NULL)
						m_pUniImage->m_bImageSent = pIO->m_pUniThumb->m_bImageSent;

					Invalidate();
				}
			}
		}
		SetTimer(300, 500, NULL);
	}

	return TRUE;
}
 
CSeries* CThumbImgWnd::CopyProc(CSeries* pSeriesO)
{
	CStudy* pStudy = NULL;
	CSeries* pSeriesAdd = NULL;
	CThumbImgWnd* pThumbT = NULL;
	CUniDataBox* pBox = NULL;
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();

	int nIndex = 0, nSeries = 0, nMove = 0;
	CImageObject* pIO = NULL;

	pIO = pSeriesO->GetImageObject(0);
	if (pIO != NULL)
	{
		if (pIO->m_pUniImage != NULL)
		{
			if (pIO->m_pUniImage->IsCrop() == TRUE)
			{
				AfxMessageBox(L"Cropped Image cannot be copied.");
				return NULL;
			}
		}
	}

	if (m_nThumbType == 2) // worklist
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CThumbWnd*)GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->CopyProcedure(pStudy, pSeriesO, pSeriesO->m_SeriesContent.m_strSeriesDesc);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateWorklistThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		{
			__int64 nSeriesKey = -1;
			pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
			if (nSeriesKey > 0)
			{
				pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
				pFBM->UpdateAllSeries(pStudy);
			}
		}
		//// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		if (nMove < 0) nMove = 0;
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
	else
	{
		// Add series to study and set up thumbnail.
		pStudy = ((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->m_pStudy;
		pSeriesAdd = ((CThumbWnd*)GetParent())->CopyProcedure(pStudy, pSeriesO, pSeriesO->m_SeriesContent.m_strSeriesDesc);
		// Add to thumb wnd.
		((CThumbWnd*)GetParent())->SetStudy(pStudy);
		// Assign image and set status
		((CThumbWnd*)GetParent())->UpdateThumbnailStatus();
		// Refresh(Rearrange window)
		((CThumbWnd*)GetParent())->RefreshImageWnd();

		*(pSeriesAdd->m_pProc) = *(pBox->GetProcM()->GetProc(pSeriesAdd->m_SeriesContent.m_strSeriesDesc));
		pSeriesAdd->SetImageProcessingParameters();


		//if (pFBM->AddSeries(pStudy->m_StudyContent.m_strStudyInstanceUID, pSeriesAdd) == TRUE)
		//{
		//	__int64 nSeriesKey = -1;
		//	pFBM->GetSeriesKey(pSeriesAdd->m_SeriesContent.m_strSeriesInstanceUID, &nSeriesKey);
		//	if (nSeriesKey > 0)
		//	{
		//		pSeriesAdd->m_SeriesContent.m_nSeriesKey = nSeriesKey;
		//		pFBM->UpdateAllSeries(pStudy);
		//	}
		//}
		// Move series/thumbnail at the below of triggered thumb img wnd.
		nIndex = pStudy->GetSeriesIndex(m_pSeries);
		nSeries = pStudy->GetSeriesNum();
		nMove = nSeries - (nIndex + 2);
		// Get Last thumbnail wnd because new proc is added at the end of list.
		pThumbT = ((CThumbWnd*)GetParent())->GetLastImgWnd();
		if (nMove < 0) nMove = 0;
		for (int i = 0; i < nMove; i++)
		{
			if (pSeriesAdd != NULL)
				ThumbUp(pSeriesAdd, pThumbT);
		}
		//((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(pSeriesAdd);
		((CThumbWnd*)GetParent())->SetThumbnailNum(pStudy->GetSeriesNum());
	}
	return pSeriesAdd;
}

void CThumbImgWnd::ChangeProc(CSeries* pSeries)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CAddProcedureDlg dlg;

	CString strSelectedProcedure;

	CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	dlg.m_bChangeProc = TRUE;

	if (dlg.DoModal() == IDOK)
	{
		strSelectedProcedure = dlg.m_strChangedProcedure;
		if (pSeries != NULL && pStudy != NULL)
		{
			pSeries->m_SeriesContent.m_strSeriesDesc = strSelectedProcedure;
			
			CProcedure* pProc = pBox->GetProcM()->GetProc(strSelectedProcedure);
			if (pProc != NULL)
			{
				*(pSeries->m_pProc) = *(pProc);

				pSeries->SetImageProcessingParameters();
			}
			else
				AfxMessageBox(L"Cannot find the procedure registered");
			
		}
		if (m_nThumbType == 2) // worklist
		{
			// Need to update DB
			CUniFBManager* pFBM = CUniFBManager::GetInstance();
			pFBM->UpdateSeries(pSeries);
			
			// Need to update File
			CImageObject* pIO = pSeries->GetImageObject(0);

			if (pIO != NULL && pIO->m_pUniImage != NULL)
			{
				CString strFilePath;
				strFilePath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_SeriesDescription, EVR_LO, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_PatientPosition, EVR_LO, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_BodyPartExamined, EVR_CS, strSelectedProcedure);
			}

		}
		else // Thumbnail Image
		{
			CImageObject* pIO = pSeries->GetImageObject(0);
			
			// Need to update DSet
			if (pIO != NULL && pIO->m_pUniImage != NULL)
			{
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SeriesDescription, EVR_LO, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_PatientPosition, EVR_PN, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_BodyPartExamined, EVR_CS, strSelectedProcedure);
				pIO->m_pUniImage->RecreateDemographic();
				pIO->m_pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
			}

			if (((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetSeries(0, m_nThumbNo) == FALSE)
			{
				return;
			}
			else
			{
				if (AfxMessageBox(L"Do you want to applying image processing changed?", MB_OKCANCEL) == IDOK)
				{

					CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
					if (pCapWnd != NULL)
					{
						// Get current window pointer.
						if (pCapWnd->m_pProcessWnd != NULL &&pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame != NULL && pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView != NULL)
						{
							CCaptureImageProcessView* pIPView = pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView;
							//pIPView->OnBtnApply();
							pIPView->OnBtnLoad();
						}
					}
				}
			}
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
		}
	}
}

void CThumbImgWnd::ChangeProcStitching(CSeries* pSeries)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CAddProcedureDlg dlg;

	CString strSelectedProcedure;

	CStudy* pStudy = ((CThumbWnd*)GetParent())->m_pStudy;

	dlg.m_bStitchingProc = TRUE;

	if (dlg.DoModal() == IDOK)
	{
		strSelectedProcedure = dlg.m_strChangedProcedure;
		if (pSeries != NULL && pStudy != NULL)
		{
			pSeries->m_SeriesContent.m_strSeriesDesc = strSelectedProcedure;

			CProcedure* pProc = pBox->GetProcM()->GetProc(strSelectedProcedure);
			if (pProc != NULL)
			{
				*(pSeries->m_pProc) = *(pProc);

				pSeries->SetImageProcessingParameters();
			}
			else
				AfxMessageBox(L"Cannot find the procedure registered");

		}
		//if (m_nThumbType == 2) // worklist
		//{
		//	// Need to update DB
		//	CUniFBManager* pFBM = CUniFBManager::GetInstance();
		//	pFBM->UpdateSeries(pSeries);

		//	// Need to update File
		//	CImageObject* pIO = pSeries->GetImageObject(0);

		//	if (pIO != NULL && pIO->m_pUniImage != NULL)
		//	{
		//		CString strFilePath;
		//		strFilePath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
		//		pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_SeriesDescription, EVR_LO, strSelectedProcedure);
		//		pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_PatientPosition, EVR_LO, strSelectedProcedure);
		//		pIO->m_pUniImage->ReplaceTagValueInFile(strFilePath, DCM_BodyPartExamined, EVR_CS, strSelectedProcedure);
		//	}

		//}
		//else // Thumbnail Image
		{
			CImageObject* pIO = pSeries->GetImageObject(0);

			// Need to update DSet
			if (pIO != NULL && pIO->m_pUniImage != NULL)
			{
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SeriesDescription, EVR_LO, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_PatientPosition, EVR_PN, strSelectedProcedure);
				pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_BodyPartExamined, EVR_CS, strSelectedProcedure);
				pIO->m_pUniImage->RecreateDemographic();
				pIO->m_pUniImage->SetDemographicInfoCapture(pStudy, pSeries);
			}

			if (((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetSeries(0, m_nThumbNo) == FALSE)
			{
				return;
			}
			else
			{
				//if (AfxMessageBox(L"Do you want to applying image processing changed?", MB_OKCANCEL) == IDOK)
				//{

				//	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
				//	if (pCapWnd != NULL)
				//	{
				//		// Get current window pointer.
				//		if (pCapWnd->m_pProcessWnd != NULL &&pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame != NULL && pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView != NULL)
				//		{
				//			CCaptureImageProcessView* pIPView = pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView;
				//			//pIPView->OnBtnApply();
				//			pIPView->OnBtnLoad();
				//		}
				//	}
				//}
			}
			((CStudyWnd*)((CThumbWnd*)GetParent())->GetParent())->SetCurImgRecv(m_pSeries);
		}
	}
}
HBRUSH CThumbImgWnd::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = __super::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	switch (nCtlColor)
	{
	case CTLCOLOR_STATIC:
	{
		//pDC->SetBkMode(TRANSPARENT);
		//pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(RGB(0,0,0));
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	case CTLCOLOR_BTN:
	{
		//pDC->SetBkMode(TRANSPARENT);
		//pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(RGB(0, 0, 0));
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	default:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
		break;
	}
	}
	return hbr;
}

BOOL CThumbImgWnd::GetChecked()
{
	if (m_pXTPCheck)
	{
		BOOL bChecked = m_pXTPCheck->GetCheck();
		return bChecked;
	}
}