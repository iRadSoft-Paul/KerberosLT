// StitchingCtrlWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingCtrlWnd.h"
#include "StitchingWnd.h"
#include "UniDataBox.h"
#include "StitchingManager.h"
#include "StitchingToolFrame.h"
#include "StitchingToolWnd.h"
#include "StitchingToolView.h"
#include "StitchingOverviewWnd.h"
#include "StitchingWnd.h"
#include "StitchingObject.h"
// CStitchingCtrlWnd

IMPLEMENT_DYNAMIC(CStitchingCtrlWnd, CWnd)

CStitchingCtrlWnd::CStitchingCtrlWnd()
{
	m_pStMan = NULL;
	m_pStWnd = NULL;
	m_dZoomClinet = 5;
	m_bPan = TRUE;
	m_bZoom = FALSE;
	m_bWindowWL = FALSE;
	m_ptPan.x = 0;
	m_ptPan.y = 0;
	m_ptPanPrev.x = 0;
	m_ptPanPrev.y = 0;
	m_bLButtonDown = FALSE, m_bRButtonDown = FALSE;
	m_dZoom = 1.0;
	m_ptZoom = CPoint(0, 0);
	m_dZoomDist = 0.0;
	m_nMoveCount = 0;
	m_ptMoveBase = CPoint(0, 0), m_ptMovePrev = CPoint(0, 0);
}

CStitchingCtrlWnd::~CStitchingCtrlWnd()
{
}


BEGIN_MESSAGE_MAP(CStitchingCtrlWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_MOUSEMOVE()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()



// CStitchingCtrlWnd 메시지 처리기입니다.




int CStitchingCtrlWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_pStMan = pBox->GetStMan();

	m_Font.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	return 0;
}
void CStitchingCtrlWnd::Initialize()
{
	m_dZoomClinet = 5;
	m_bPan = TRUE;
	m_bZoom = FALSE;
	m_bWindowWL = FALSE;
	m_ptPan.x = 0;
	m_ptPan.y = 0;
	m_ptPanPrev.x = 0;
	m_ptPanPrev.y = 0;
	m_bLButtonDown = FALSE, m_bRButtonDown = FALSE;
	m_dZoom = 1.0;
	m_ptZoom = CPoint(0, 0);
	m_dZoomDist = 0.0;
	m_nMoveCount = 0;
}

void CStitchingCtrlWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	m_Font.DeleteObject();
}


void CStitchingCtrlWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt, rtTitle, rtView;
	GetClientRect(&rt);

	double dTransparency = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_dTrans;

	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	CFont* poldfont = NULL;

	dc.SetBkColor(RGB(0, 0, 0));
	if (m_pStMan->IsWorking() == TRUE)
	{
		rt.DeflateRect(2, 2, 2, 2);
		if (m_bLButtonDown == TRUE || m_bRButtonDown == TRUE)
		{
			m_pStMan->DrawCtrlWnd(&dc, rt, 1.0, dTransparency, m_ptPan, m_dZoom, m_ptZoom );
		}
		else
			m_pStMan->DrawCtrlWnd(&dc, rt, m_dZoomClinet, dTransparency, m_ptPan, m_dZoom, m_ptZoom);
	}
	pen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));

	brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	poldfont = dc.SelectObject(&m_Font);

	//dc.Rectangle(&rt);

	//dc.SetTextAlign(TA_LEFT | TA_BASELINE);
	//dc.SetBkColor(RGB(0, 0, 0));
	//dc.SetTextColor(RGB(255, 255, 255));
	//dc.TextOutW(10, 20, L"Zoom View");

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
	dc.SelectObject(poldfont);
}


void CStitchingCtrlWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CStitchingCtrlWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	SetCapture();
	m_bLButtonDown = TRUE;
	m_ptPanBase = point;
	if (m_bZoom == TRUE)
	{
		m_dZoomDist = 0;
		m_ptZoomBase = point;
	}

	if (m_bWindowWL)
	{
		int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;
		m_pStMan->WindowLevel(nIndex, CPoint(0, 0));
	}
	CWnd::OnLButtonDown(nFlags, point);
}


void CStitchingCtrlWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//if (m_bPan && m_bLButtonDown == TRUE)
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (m_bLButtonDown == TRUE)
	{
		if (m_bPan == TRUE)
		{
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_PAN)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
		}
		if (m_bZoom == TRUE)
		{
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_ZOOM)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
		}
		if (m_bWindowWL == TRUE)
		{
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_WL)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
		}

		if (m_bPan == TRUE)
		{
			CPoint ptMove = point - m_ptPanBase;

			m_ptPan = ptMove + m_ptPanPrev;

			Invalidate(FALSE);
		}
		if (m_bZoom == TRUE)
		{
			CString strLog;
			int nDistanceX = 0, nDistanceY = 0;
			float fZoomRate = 0.0;
			double dDistX = 0, dDistY = 0, dDist = 0, dDiff = 0, dZoomRate = m_dZoom;

			m_ptMouseMove = point;
			// Distance between two point.
			//dZoomRate = m_pUniImage->GetZoomRate();

			dDistX = point.x - m_ptZoomBase.x;
			dDistY = point.y - m_ptZoomBase.y;
			dDist = sqrt(pow(dDistX, 2) + pow(dDistY, 2));
			dDiff = dDist - m_dZoomDist;

			strLog.Format(L"[Stitching 1]dDistX : %f, dDistY : %f, dDist : %f, m_dZoomDist : %f, dDiff : %f\n", dDistX, dDistY, dDist, m_dZoomDist, dDiff);
			UniTrace(strLog);

			if (abs(point.x - m_ptZoomBase.x) > abs(point.y - m_ptZoomBase.y))
			{
				if (dDiff > 0)
					m_dZoomDist = (float)(((float)m_ptZoomBase.x - (float)point.x));
				else
					m_dZoomDist = (float)(((float)m_ptZoomBase.x - (float)point.x)) * -1;
			}
			else
			{
				if (dDiff > 0)
					m_dZoomDist = (float)(((float)point.y - (float)m_ptZoomBase.y));
				else
					m_dZoomDist = (float)(((float)point.y - (float)m_ptZoomBase.y)) * -1;
			}

			if (m_dZoomDist > 0) // Zoom in
			{
				dZoomRate -= abs(dDiff) / 200.0;

			}
			else if (m_dZoomDist < 0) // Zoom out
			{
				dZoomRate += abs(dDiff) / 200.0;
			}
			else
			{
				CWnd::OnMouseMove(nFlags, point);
				return;
			}


			strLog.Format(L"[Stitching 2] m_dZoomDist: %f, dDiff : %f, dZoomRate : %f \n", m_dZoomDist, dDiff, dZoomRate);
			UniTrace(strLog);
			if (dZoomRate > 7) dZoomRate = 7;
			if (dZoomRate < 0.1) dZoomRate = 0.1;

			m_dZoom = dZoomRate;

			m_dZoomDist = dDist;


			strLog.Format(L"[CStitching 3] ZoomRate: %f, Dist: %f, ZoomDist: %f, DIffZoomBase_x: %d, ZoomBase_y:%d \n ", m_dZoom, dDist, m_dZoomDist, m_ptZoomBase.x, m_ptZoomBase.y);
			UniTrace(strLog);
			Invalidate(FALSE);

		}
		if (m_bWindowWL == TRUE)
		{
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_WL)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));

			int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;

			m_nMoveCount++;
			int nSkip = m_nMoveCount % 3; // use same variable with magnification box.
			if (nSkip == 0)
			{
				//if (IsCtrlPressed() == TRUE)
				//{
				//	point.x *= 10;
				//	point.y *= 10;
				//}
				//else
				{
					point.x *= 6;
					point.y *= 6;
				}

				m_pStMan->WindowLevelSpeed(nIndex, point);
			}
			if (m_nMoveCount > 10000) m_nMoveCount = 0;

			Invalidate(FALSE);
		}
	}
	if (m_bRButtonDown == TRUE)
	{
		int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;
		int nMoveX = 0, nMoveY = 0;

		CPoint ptMove = point - m_ptMoveBase;

		if (m_pStMan != nullptr && m_pStMan->m_pStitchingResult != nullptr)
		{
			double dZoom = m_dZoomClinet * m_pStMan->m_pStitchingResult->m_dZoomRate;
			double dMoveX = ptMove.x * dZoom;
			double dMoveY = ptMove.y * dZoom;

			m_ptMoveBase = point;

			nMoveX = dMoveX; nMoveY = dMoveY;
			//m_ptPan = ptMove + m_ptPanPrev;

			m_pStMan->MoveStitchingObject(nIndex, nMoveX, 0);
			m_pStMan->MoveStitchingObject(nIndex, 0, nMoveY);

			Invalidate(FALSE);
		}

		//m_pStWnd->m_pStOverviewWnd->Invalidate(FALSE);
	}
	CWnd::OnMouseMove(nFlags, point);
}


void CStitchingCtrlWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	ReleaseCapture();
	m_ptPanPrev = m_ptPan;
	m_bLButtonDown = FALSE;

	HCURSOR hArrowCursor = ::LoadCursor(NULL, IDC_ARROW);
	SetCursor(hArrowCursor);

	if (m_bWindowWL)
	{
		int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;

		point.x *= 6;
		point.y *= 6;

		m_pStMan->WindowLevel(nIndex, point);
	}
	m_pStWnd->m_pStOverviewWnd->Invalidate(FALSE);
	Invalidate(FALSE);
	CWnd::OnLButtonUp(nFlags, point);
}


void CStitchingCtrlWnd::SetFunc(int nFunc)
{
	m_bPan = FALSE;
	m_bZoom = FALSE;
	m_bWindowWL = FALSE;
	double dZoomCompensateY = 0.0, oldY = 0.0, dDiffRate = 1.0;
	CRect rtClient;
	GetClientRect(&rtClient);
	switch (nFunc)
	{
	case 0:  // pan
		m_bPan = TRUE;
		break;
	case 1: // zoom
		m_bZoom = TRUE;
		break;
	case 2: // WL
		m_bWindowWL = TRUE;
		break;
	case 3: // FIT
		m_dZoom = 1.0;
		m_ptPan.x = 0; m_ptPan.y = 0;
		m_ptPanPrev.x = 0; m_ptPanPrev.y = 0;
		Invalidate();
		break;
	case 4: // FIT LR
		m_ptPan.x = 0;
		m_ptPanPrev.x = 0;
		rtClient.left += 50;
		rtClient.right -= 50;
		m_dZoom = m_pStMan->GetFitXYRate(rtClient);
		dZoomCompensateY = ((rtClient.Height()*(m_dZoom - 1.0)) / 2) * -1.0;
		oldY = m_ptPan.y;
		//m_ptPan.y = 0.0;
		//m_ptPanPrev.y = 0.0;

		if( m_dZoom > m_pStMan->m_dPrevZoomUser)
			dDiffRate = m_dZoom / m_pStMan->m_dPrevZoomUser;
		else
			dDiffRate = m_pStMan->m_dPrevZoomUser / m_dZoom;
		//m_ptPan.y -= (dZoomCompensateY - m_pStMan->m_nPrevMove);// m_pStMan->m_nPrevMove; //(oldY + dZoomCompensateY);
		if (m_pStMan->m_dPrevZoomUser == 1)
		{
			m_ptPan.y = dZoomCompensateY * -1;
			m_ptPanPrev.y = dZoomCompensateY * -1;
		}
		else
		{
			m_ptPan.y = ((m_ptPan.y / dDiffRate));
			m_ptPanPrev.y = ((m_ptPanPrev.y / dDiffRate));
		}
		Invalidate();
		break;
	default:
		m_bPan = TRUE;
		break;
	}
}

void CStitchingCtrlWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bRButtonDown = TRUE;
	SetCapture();
	m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->UpdateData(TRUE);

	HCURSOR hHandCursor = ::LoadCursor(NULL, IDC_HAND);
	SetCursor(hHandCursor);
	//if (m_bZoom == TRUE)
	//{
	//	m_dZoomDist = 0;
	//	m_ptZoomBase = point;
	//}
	//if (m_bWindowWL)
	//{
	//	int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;
	//	m_pStMan->WindowLevel(nIndex, CPoint(0,0));
	//}
	m_ptMoveBase = point;

	CWnd::OnRButtonDown(nFlags, point);
}


void CStitchingCtrlWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bRButtonDown = FALSE;
	ReleaseCapture();
	
	HCURSOR hArrowCursor = ::LoadCursor(NULL, IDC_ARROW);
	SetCursor(hArrowCursor);
	//if (m_bWindowWL)
	//{
	//	int nIndex = m_pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView->m_nRadioSelect;

	//	point.x *= 5;
	//	point.y *= 5;

	//	m_pStMan->WindowLevel(nIndex, point);
	//}
	m_pStWnd->m_pStOverviewWnd->Invalidate(FALSE);
	Invalidate(FALSE);
	CWnd::OnRButtonUp(nFlags, point);
}


void CStitchingCtrlWnd::OnRButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonDblClk(nFlags, point);
}


void CStitchingCtrlWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_dZoomClinet = 1.0;
	
	Invalidate(FALSE);

	CWnd::OnLButtonDblClk(nFlags, point);
}


double CStitchingCtrlWnd::CalFitLR()
{
	CRect rtClient;
	GetClientRect(&rtClient);
	int nWidth = rtClient.Width();

	return 1.0;
}