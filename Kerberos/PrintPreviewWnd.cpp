// Preview.cpp : implementation file
//

#include "stdafx.h"
#include "PrintPreviewWnd.h"
#include "SeriesWnd.h"
#include "ImageWnd.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "UniImage.h"
#include "UniImageManager.h"
#include "PrintSeriesWnd.h"
#include "APrintStaticText.h"

#define T_LBTN_DOWN		1000
#define T_MOUSE_MOVE	1001
#define T_LBTN_UP		1002
#define T_LBTN_DB_CLICK	1003
// CPrintPreviewWnd

IMPLEMENT_DYNAMIC(CPrintPreviewWnd, CWnd)

CPrintPreviewWnd::CPrintPreviewWnd()
{
	m_bMouseIn = FALSE;
	m_nToolType = 0;
	m_Paper.SetPaperType(PRINT_PAPER_A4);
	m_fDisplayRateX = 1.0;
	m_fDisplayRateY = 1.0;
	m_fDisplayRate = 1.0;
	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_nGridSize = 30;
	m_nPageNo = 1;
	m_bDrawPageNo = TRUE;
	m_pSeriesWnd = NULL;
	m_bImagePrint = FALSE;
	m_bInitialized = FALSE;
	m_rtClient = CRect(0, 0, 0, 0);
	m_pAnnotPage = NULL;
}

CPrintPreviewWnd::~CPrintPreviewWnd()
{
}


BEGIN_MESSAGE_MAP(CPrintPreviewWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_MOUSEHOVER()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
END_MESSAGE_MAP()

void CPaper::SetPaperType(int nType)
{
	if (nType > 0 && nType < 11)
	{
		m_nType = nType;
	}
}

CSize CPaper::GetPaperSize(int nType)
{
	switch (nType)
	{
		case PRINT_PAPER_A4:
			return m_szA4;
		case PRINT_PAPER_B5:
			return m_szB5;
		case PRINT_PAPER_A3:
			return m_szA3;
		case PRINT_PAPER_B4:
			return m_szB4;
		case PRINT_FILM_8INX10IN:  //  20.32 x 25.4
			return m_sz8INX10IN;
		case PRINT_FILM_10INX12IN: // 25.4  x 30.48
			return m_sz10INX12IN;
		case PRINT_FILM_10INX14IN:  // 30.48 x 35.56
			return m_sz10INX14IN;
		case PRINT_FILM_11INX14IN:  // 27.94 x 35.56
			return m_sz11INX14IN;
		case PRINT_FILM_14INX14IN:  // 35.56 x 35.56
			return m_sz14INX14IN;
		case PRINT_FILM_14INX17IN:  // 35.56 x 43.18
			return m_sz14INX17IN;
	}
	return CSize(0, 0);
}

CSize CPaper::GetPaperSize()
{
	CSize size;
	switch (m_nType)
	{
	case PRINT_PAPER_A4:
		size = m_szA4;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_PAPER_B5:
		size = m_szB5;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_PAPER_A3:
		size = m_szA3;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_PAPER_B4:
		size = m_szB4;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_8INX10IN:  //  20.32 x 25.4
		size = m_sz8INX10IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_10INX12IN: // 25.4  x 30.48
		size = m_sz10INX12IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_10INX14IN:  // 30.48 x 35.56
		size = m_sz10INX14IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_11INX14IN:  // 27.94 x 35.56
		size = m_sz11INX14IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_14INX14IN:  // 35.56 x 35.56
		size = m_sz14INX14IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	case PRINT_FILM_14INX17IN:  // 35.56 x 43.18
		size = m_sz14INX17IN;
		size.cx -= (m_nMargin * 2);
		size.cy -= (m_nMargin * 2);
		return size;
	}
	return CSize(0, 0);
}

// CPrintPreviewWnd message handlers




int CPrintPreviewWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_pSeriesWnd = new CPrintSeriesWnd;
	m_pSeriesWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10155, NULL);



	m_AnnotationManager.SetParentWnd(this);
	m_bInitialized = TRUE;
	return 0;
}


void CPrintPreviewWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: Add your message handler code here
	Clean();
}





void CPrintPreviewWnd::OnMouseLeave()
{
	// TODO: Add your message handler code here and/or call default
	m_bMouseIn = FALSE;
	//ReleaseCapture();
	//this->DestroyWindow();
	CWnd::OnMouseLeave();
}


void CPrintPreviewWnd::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체

	m_bMouseIn = TRUE;
	Tme.cbSize = sizeof(TRACKMOUSEEVENT);
	Tme.dwFlags = TME_LEAVE;
	Tme.hwndTrack = this->GetSafeHwnd();
	Tme.dwHoverTime = 10;
	TrackMouseEvent(&Tme);
	Invalidate(FALSE);

	CWnd::OnMouseHover(nFlags, point);
}


void CPrintPreviewWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages
	CRect rtClient;
	GetClientRect(&rtClient);
	rtClient.bottom -= 1;
	CDC memDC;
	CBitmap memBitmap, *poldBitmap;
	memDC.CreateCompatibleDC(&dc);
	memBitmap.CreateCompatibleBitmap(&dc, rtClient.Width(), rtClient.Height());
	poldBitmap = memDC.SelectObject(&memBitmap);
	CPen pen, *oldpen;
	pen.CreatePen(NULL_PEN, 1, RGB(255, 255, 255));
	CBrush brush, *oldbrush, brush2, *oldbrush2;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	oldbrush = memDC.SelectObject(&brush);
	oldpen = memDC.SelectObject(&pen);
	memDC.Rectangle(rtClient);
	memDC.SelectObject(oldpen);

	CalGridLine(rtClient, m_nGridSize);
	DrawGrid((CClientDC*)&memDC);
	
	m_AnnotationManager.DrawAll((CPaintDC*)&memDC, rtClient);

	if (m_bImagePrint)
	{
		m_pSeriesWnd->ShowWindow(SW_SHOW);
	}
	else
	{
		m_pSeriesWnd->ShowWindow(SW_HIDE);
	}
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
	memDC.SelectObject(&oldbrush);
	memDC.DeleteDC();
	memBitmap.DeleteObject();
}


void CPrintPreviewWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	PackCoordinateMsg();
	if (m_bInitialized)
	{
		m_pSeriesWnd->MoveWindow(m_rtClient);
	}
}


void CPrintPreviewWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: Add your message handler code here and/or call default

	CWnd::OnTimer(nIDEvent);
}

void CPrintPreviewWnd::SetPaperType(int nType)
{
	m_Paper.SetPaperType(nType);
}
void CPrintPreviewWnd::SetPaperMargin(int nMargin)
{
	m_Paper.SetMargin(nMargin);
}

CSize CPrintPreviewWnd::GetPaperSize()
{
	return m_Paper.GetPaperSize();	
}

int   CPrintPreviewWnd::GetPaperType()
{
	return m_Paper.m_nType;
}

void CPrintPreviewWnd::SetTool(int nType)
{
	m_nToolType = nType;
}

void CPrintPreviewWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CClientDC dc(this);

	int nOBType = OB_NONE;
	nOBType = m_AnnotationManager.GetSelectedOBType(nFlags, point);
	if (nOBType)
	{
		WORD wResult = ::GetKeyState(VK_CONTROL);
		BYTE btHigh = HIBYTE(wResult);
		if (!(btHigh & 0x01)) // for multi select with ctrl key.
		{
			m_AnnotationManager.ClearSelection();
		}
		if (m_AnnotationManager.CheckSelection(nFlags, point))
		{
			m_nToolType = nOBType;
		}
	}

	Invalidate(FALSE);

	OnToolsLBtnDown(nFlags, point, &dc);
	CWnd::OnLButtonDown(nFlags, point);
}

void CPrintPreviewWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	Tme.cbSize = sizeof(TRACKMOUSEEVENT);
	Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
	Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
	Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
	TrackMouseEvent(&Tme);
	//SetCapture();

	//SetFocus();

	CClientDC dc(this);
	OnToolsMouseMove(nFlags, point, &dc);

	CWnd::OnMouseMove(nFlags, point);
}

void CPrintPreviewWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	CClientDC dc(this);
	OnToolsLBtnUp(nFlags, point, &dc);
	CWnd::OnLButtonUp(nFlags, point);
}

void CPrintPreviewWnd::SetDrawComm(int nType)
{
	m_AnnotationManager.SetDrawCommand(nType);
}

void CPrintPreviewWnd::OnToolsLBtnDown(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nToolType)
	{
	case TOOL_LINE:
		OnLine(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_RECT:
		OnRectangle(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_STATIC_TEXT:
		OnStaticText(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_DYNAMIC_TEXT:
		OnDynamicText(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_IMAGE_RECT:
		OnImageRect(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_INFO_BAR:
		OnInfoBar(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	case TOOL_INFO_BAR2:
		OnInfoBar2(nFlags, point, T_LBTN_DOWN, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnToolsLBtnUp(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nToolType)
	{
	case TOOL_LINE:
		OnLine(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_RECT:
		OnRectangle(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_STATIC_TEXT:
		OnStaticText(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_DYNAMIC_TEXT:
		OnDynamicText(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_IMAGE_RECT:
		OnImageRect(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_INFO_BAR:
		OnInfoBar(nFlags, point, T_LBTN_UP, pDC);
		break;
	case TOOL_INFO_BAR2:
		OnInfoBar2(nFlags, point, T_LBTN_UP, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnToolsMouseMove(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nToolType)
	{
	case TOOL_LINE:
		OnLine(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_RECT:
		OnRectangle(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_STATIC_TEXT:
		OnStaticText(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_DYNAMIC_TEXT:
		OnDynamicText(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_IMAGE_RECT:
		OnImageRect(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_INFO_BAR:
		OnInfoBar(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	case TOOL_INFO_BAR2:
		OnInfoBar2(nFlags, point, T_MOUSE_MOVE, pDC);
		break;
	default:
		break;
	}
}

void CPrintPreviewWnd::OnLine(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{

	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_LINE);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnRectangle(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_RECT);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnImageRect(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_IMAGE_RECT);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}

void CPrintPreviewWnd::OnStaticText(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_STATIC_TEXT);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}

void CPrintPreviewWnd::OnDynamicText(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_DYNAMIC_TEXT);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnInfoBar(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_INFO_BAR);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::OnInfoBar2(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC)
{
	switch (nBtnType)
	{
	case T_LBTN_DOWN:
		m_AnnotationManager.SetDrawCommand(TOOL_INFO_BAR2);
		m_AnnotationManager.OnLButtonDown(nFlags, point, pDC);
		break;
	case T_MOUSE_MOVE:
		m_AnnotationManager.OnMouseMove(nFlags, point, pDC);
		break;
	case T_LBTN_UP:
		m_AnnotationManager.OnLButtonUp(nFlags, point, pDC);
		break;
	default:
		break;
	}
}
void CPrintPreviewWnd::Clean()
{
	m_AnnotationManager.Clean();
	if (m_pSeriesWnd != NULL)
	{
		/*
		if (m_pSeriesWnd->m_pUniImageManager != NULL)
		{
			if (m_pSeriesWnd->m_pUniImageManager->m_pUniImageList != NULL)
				m_pSeriesWnd->m_pUniImageManager->m_pUniImageList->RemoveAll();
		}
		*/
		//m_pSeriesWnd->m_pUniImageManager->m_pUniImageList = NULL;

		m_pSeriesWnd->DestroyWindow();
		delete m_pSeriesWnd;
		m_pSeriesWnd = NULL;
	}
}

void CPrintPreviewWnd::DeleteAnnotation()
{
	m_AnnotationManager.DeleteAnnotation();
}

BOOL CPrintPreviewWnd::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE)
		{
			int a = 0;
		}
		if (pMsg->wParam == VK_DELETE)
		{
			int a = 0;
		}
	}
	return CWnd::PreTranslateMessage(pMsg);
}


void CPrintPreviewWnd::PackCoordinateMsg()
{
	CCoordinateMsg msg;
	GetClientRect(&msg.m_rtClient);

	msg.m_fDisplayRate = m_fDisplayRateX;
//	msg.m_fDisplayRateX = m_fDisplayRateX;
//	msg.m_fDisplayRateY = m_fDisplayRateY;
	msg.m_fPanMoveX = m_fPanMoveX;
	msg.m_fPanMoveY = m_fPanMoveY;
	
	//msg.m_nGridSizeX = m_AnnotationManager.m_nGridSizeX = (float)m_nGridSize* m_fDisplayRateX;
	//msg.m_nGridSizeY = m_AnnotationManager.m_nGridSizeY = (float)m_nGridSize* m_fDisplayRateY;


	m_AnnotationManager.SetCoordinateCorrection(msg);
	Invalidate();

	/*
	POSITION pos = NULL;
	pos = m_AnnotationManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotationManager.m_Annotation.GetNext(pos);
		pAnnot->SetCoordinateMsg(msg);
	}
	*/
}
void CPrintPreviewWnd::CalGridLine(CRect rtClient, int nGridSize)
{
	int nWidth = 0, nHeight = 0, nVert = 0, nHori = 0;
	float fGridSizeX = 1.0, fGridSizeY = 1.0;
	CPoint ptStart(0, 0), ptEnd(0, 0);
	nWidth = rtClient.Width();
	nHeight = rtClient.Height();
	CSize szPaper = m_Paper.GetPaperSize();

	m_vGridVStart.clear();
	m_vGridVEnd.clear();
	m_vGridHStart.clear();
	m_vGridHEnd.clear();
	fGridSizeX = (float) nGridSize * m_fDisplayRateX;
	fGridSizeY = (float)nGridSize * m_fDisplayRateY;
	int nSize = nWidth / fGridSizeX;
	for (int i = 0; i < nSize; i++)
	{
		//ptStart.SetPoint(i, 0);
		//ptEnd.SetPoint(i, rtClient.bottom);
		ptStart.x = ((float)i * fGridSizeX);
		ptEnd.x = ((float)i * fGridSizeX);
		ptStart.y = 0;// (float)ptStart.y + (i * nGridSize);
		ptEnd.y = rtClient.bottom;
		m_vGridVStart.push_back(ptStart);
		m_vGridVEnd.push_back(ptEnd);
	}
	ptStart = CPoint(0, 0);
	ptEnd = CPoint(0, 0);
	nSize = nHeight / fGridSizeY;
	for (int i = 0; i < nSize; i++)
	{
		//ptStart.SetPoint(0, i);
		//ptEnd.SetPoint(szPaper.cx, i);
		ptStart.x = 0;
		ptEnd.x = rtClient.right;
		ptStart.y = ((float)i * fGridSizeY);
		ptEnd.y = ((float)i * fGridSizeY);
		m_vGridHStart.push_back(ptStart);
		m_vGridHEnd.push_back(ptEnd);
	}
}

void CPrintPreviewWnd::DrawGrid(CClientDC* pDC)
{
	int nSize = 0;
	CPoint ptStart, ptEnd;
	CPen pen, *oldpen = NULL;
	nSize = m_vGridVStart.size();

	pen.CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
	oldpen = pDC->SelectObject(&pen);
	CRect rtClient;
	GetClientRect(&rtClient);
	rtClient.bottom -= 1;
	pDC->Rectangle(rtClient);
	for (int i = 0; i < nSize; i++)
	{
		ptStart = m_vGridVStart.at(i);
		ptEnd = m_vGridVEnd.at(i);
		pDC->MoveTo(ptStart.x, ptStart.y);
		pDC->LineTo(ptEnd.x, ptEnd.y);
	}
	nSize = m_vGridHStart.size();
	for (int i = 0; i < nSize; i++)
	{
		ptStart = m_vGridHStart.at(i);
		ptEnd = m_vGridHEnd.at(i);
		pDC->MoveTo(ptStart.x, ptStart.y);
		pDC->LineTo(ptEnd.x, ptEnd.y);
	}
	pDC->SelectObject(oldpen);
}

void CPrintPreviewWnd::DrawPageNo(CClientDC* pDC)
{
	/*
	int nSize = 0;
	CPoint ptStart, ptEnd;
	CPen pen, *oldpen = NULL;
	nSize = m_vGridVStart.size();

	pen.CreatePen(PS_SOLID, 1, RGB(200, 200, 200));
	oldpen = pDC->SelectObject(&pen);
	CRect rtClient;
	GetClientRect(&rtClient);
	rtClient.bottom -= 1;
	pDC->Rectangle(rtClient);

	pDC->SelectObject(oldpen);
	*/
}

void CPrintPreviewWnd::SetSeriesUniImageManager(CUniImageManager* pUniImageManager)
{
	m_pSeriesWnd->SetUniImageManager(pUniImageManager);
}

void CPrintPreviewWnd::SetSeriesLayout(int nRow, int nCol)
{
	m_pSeriesWnd->m_nRow = nRow;
	m_pSeriesWnd->m_nCol = nCol;
	m_pSeriesWnd->ChangeImageLayout(nRow, nCol);
//	m_pSeriesWnd->m_pComboLayout->
	m_pSeriesWnd->Invalidate();
}

void CPrintPreviewWnd::SetSeriesClientRect(CRect rtImageClient)
{
	m_rtClient = rtImageClient;
}

void CPrintPreviewWnd::SetSeriesWndPosition(CRect rtImageClient)
{
	m_pSeriesWnd->MoveWindow(rtImageClient);
	m_rtClient = rtImageClient;
}

void CPrintPreviewWnd::OnPrevPage()
{
	m_pSeriesWnd->OnPagePrev();
	Invalidate(FALSE);
}
void CPrintPreviewWnd::OnNextPage()
{
	m_pSeriesWnd->OnPageNext();
	Invalidate(FALSE);
}

void CPrintPreviewWnd::PrintImage(CDC* pDC, CSize szDiff)
{
	// draw template
	m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff);

	// draw image
	m_pSeriesWnd->PrintImages((CPaintDC*)pDC, szDiff, m_fDisplayRateX, m_fDisplayRateY, m_rtClient);
}

void CPrintPreviewWnd::DICOMPrintImage(CString strPagePath, BOOL bDrawAnnot, BOOL bDrawInfo)
{
	m_pSeriesWnd->DICOM_PrintImages(strPagePath, bDrawAnnot, bDrawInfo);
}

void CPrintPreviewWnd::InvalidateImages(BOOL bAll)
{
	POSITION pos = NULL;
	pos = m_pSeriesWnd->m_ImageWndList.GetHeadPosition();
	while (pos)
	{
		CImageWnd* pImageWnd = (CImageWnd*)m_pSeriesWnd->m_ImageWndList.GetNext(pos);
		pImageWnd->Invalidate(bAll);
	}
}