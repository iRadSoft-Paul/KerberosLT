// DetectorStatusWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "definition.h"
#include "DetectorStatusWnd.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"

#include "DLGDXD.h"
#include "Detector.h"

#include "MainFrm.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"

#include "ProcessWnd.h"
#include "CaptureImageProcessView.h"
#include "StudyWnd.h"
// CDetectorStatusWnd

UINT WINAPI CheckDetector(void* pArgument);

IMPLEMENT_DYNAMIC(CDetectorStatusWnd, CWnd)

CDetectorStatusWnd::CDetectorStatusWnd()
{
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;
	m_nOutline = 1;
	
	m_nType = 0; // 0 worklist, 1 storage
	m_bStop = FALSE;

	m_nBatteryCharge = 3;
	m_bBatteryUse = FALSE;
	m_nBatteryPercent = 0;

	m_nWifiSignal = 3;
	m_bUseWifi = FALSE;

	m_bEthernet = FALSE;
	m_nDetIndex = 0;

	m_bInitialized = FALSE;
}

CDetectorStatusWnd::~CDetectorStatusWnd()
{
	m_bStop = TRUE;
	Sleep(500);
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CDetectorStatusWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CDetectorStatusWnd 메시지 처리기입니다.




int CDetectorStatusWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_Font.CreateFont(18, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	this->SetFont(&m_Font);


	m_bmpWifi1.LoadBitmapW(IDB_WIFI1);
	m_bmpWifi2.LoadBitmapW(IDB_WIFI2);
	m_bmpWifi3.LoadBitmapW(IDB_WIFI3);
	m_bmpEthernet.LoadBitmapW(IDB_ETHERNET);
	m_bmpDisconnect.LoadBitmapW(IDB_DET_DISCONN);

	m_bmpBattery1.LoadBitmapW(IDB_BATTERY1);
	m_bmpBattery2.LoadBitmapW(IDB_BATTERY2);
	m_bmpBattery3.LoadBitmapW(IDB_BATTERY3);
	m_bmpPlugIn.LoadBitmapW(IDB_PLUGIN);

	SetTimer(100, 60000, NULL);

	//UINT dwThreadID;
	//HANDLE hThread = NULL;
	//hThread = (HANDLE)_beginthreadex(NULL, 0, CheckDetector, (void*)this, 0, &dwThreadID);
	//CloseHandle(hThread);

	return 0;
}


void CDetectorStatusWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CDetectorStatusWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CDetectorStatusWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonUp(nFlags, point);
}


void CDetectorStatusWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDblClk(nFlags, point);
}


void CDetectorStatusWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	dc.SetBkColor(m_bkCol);

	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);
	//dc.Rectangle(&rt);

	CString strBatteryCharge, strDisp;
	strBatteryCharge.Format(L"%d%%", m_nBatteryPercent);

	if (m_bBatteryUse && m_nBatteryPercent > 0)
	{
		strDisp.Format(L"%s(%s)", m_strName, strBatteryCharge);
	}
	else
		strDisp = m_strName;

	if (m_bInitialized == TRUE)
	{
		dc.SetTextColor(DEFAULT_BK_SELECT);
	}
	else
	{
		dc.SetTextColor(DEFAULT_WHITE);
	}

	dc.DrawText(strDisp, m_rtName, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	CRect rtImageNetwork = m_rtImageNetwork, rtImageBattery = m_rtImageBattery;
	rtImageNetwork.DeflateRect(2, 2, 2, 2);
	rtImageBattery.DeflateRect(2, 2, 2, 2);
	//dc.Rectangle(&m_rtImage);

	CDC MemDC;  // 메모리 DC 선언
	MemDC.CreateCompatibleDC(&dc);  //화면 DC와 동일한 메모리 DC를 만든다
	CBitmap *pOldBmp;  // 비트맵 객체를 선언한다
	if (m_bWifiAvailable == TRUE)
	{
		if (m_bEthernet == TRUE)
			pOldBmp = MemDC.SelectObject(&m_bmpEthernet);  // 메모리 DC에 비트맵 선택
		else
		{
			if (m_bUseWifi == TRUE)
			{
				if (m_nWifiSignal == 3)
					pOldBmp = MemDC.SelectObject(&m_bmpWifi3);  // 메모리 DC에 비트맵 선택
				else if (m_nWifiSignal == 2)
					pOldBmp = MemDC.SelectObject(&m_bmpWifi2);  // 메모리 DC에 비트맵 선택
				else if (m_nWifiSignal == 1)
					pOldBmp = MemDC.SelectObject(&m_bmpWifi1);  // 메모리 DC에 비트맵 선택
				else
					pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
			}
			else
			{
				pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
			}
		}
	}
	else
	{
		if (m_bEthernet == TRUE)
			pOldBmp = MemDC.SelectObject(&m_bmpEthernet);  // 메모리 DC에 비트맵 선택
		else
			pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
	}


	SetStretchBltMode(dc.GetSafeHdc(), HALFTONE);
	dc.StretchBlt(rtImageNetwork.left, rtImageNetwork.top, rtImageNetwork.Width(), rtImageNetwork.Height(), &MemDC, 0, 0, 32, 32, SRCCOPY);
	MemDC.SelectObject(pOldBmp);  // 비트맵 객체 해제

	if (m_bBatteryUse == FALSE) // AC
	{
		pOldBmp = MemDC.SelectObject(&m_bmpPlugIn);  // 메모리 DC에 비트맵 선택
	}
	else
	{
		if(m_nBatteryCharge == 3)
			pOldBmp = MemDC.SelectObject(&m_bmpBattery3);  // 메모리 DC에 비트맵 선택
		else if (m_nBatteryCharge == 2)
			pOldBmp = MemDC.SelectObject(&m_bmpBattery2);  // 메모리 DC에 비트맵 선택
		else if (m_nBatteryCharge == 1)
			pOldBmp = MemDC.SelectObject(&m_bmpBattery1);  // 메모리 DC에 비트맵 선택
		else
			pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
	}

	SetStretchBltMode(dc.GetSafeHdc(), HALFTONE);
	dc.StretchBlt(rtImageBattery.left, rtImageBattery.top, rtImageBattery.Width(), rtImageBattery.Height(), &MemDC, 0, 0, 32, 32, SRCCOPY);
	MemDC.SelectObject(pOldBmp);  // 비트맵 객체 해제

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CDetectorStatusWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CRect rtClient;
	GetClientRect(rtClient);
	m_rtName.SetRect(rtClient.left, rtClient.top, rtClient.left + 160, rtClient.bottom);
	m_rtImageNetwork.SetRect(m_rtName.right + 5, rtClient.top, m_rtName.right + 5 + rtClient.Height(), rtClient.bottom);
	m_rtImageBattery.SetRect(m_rtImageNetwork.right + 5, rtClient.top, m_rtImageNetwork.right + 5 + rtClient.Height(), rtClient.bottom);
}


void CDetectorStatusWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CMenu menu;
	menu.LoadMenu(IDR_MENU3);

	CMenu* pPopup = menu.GetSubMenu(0);
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pPopup == NULL) return;

	CPoint pos;
	GetCursorPos(&pos);
	
	CDetector* pDet = NULL;

	int a = 0;
	int nCmd = TrackPopupMenu(pPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_RETURNCMD,
		pos.x,  pos.y, 0, GetSafeHwnd(), 0);


	if (nCmd > 0)
	{
		switch (nCmd)
		{
		case ID_DETECTOR_SELECT_DETECTOR:
			a = 1;
			break;
		case ID_DETECTOR_RECONNECT:
			pDet = pBox->GetCurrentDetector();
			if (pDet != NULL)
			{
				pDet->Reconnect();
			}
			break;
		case ID_DETECTOR_RESET:
			pDet = pBox->GetCurrentDetector();

			if (pDet != NULL)
			{
				pDet->ResetDXD();
			}
			break;
		case ID_DETECTOR_LOAD_RAW:
			((CCaptureWnd*)GetParent())->m_pCaptureStatusWnd->GetImageFromLocal();
			SetTimer(200, 500, NULL);
			break;
		}
	}
	CWnd::OnRButtonDown(nFlags, point);
}


void CDetectorStatusWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonUp(nFlags, point);
}


UINT WINAPI CheckDetector(void* pArgument)
{
	CDetectorStatusWnd* pWnd = NULL;
	
	pWnd = (CDetectorStatusWnd*) pArgument;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	Sleep(5000);

	while (TRUE)
	{

		for (int i = 0; i < 30; i++)
		{
			if (pWnd->m_bStop == TRUE)
				return 0;

			Sleep(1000);
		}
	}
	return 0;
}
void CDetectorStatusWnd::SetAutoCrop()
{
	CStudy* pStudy = NULL;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	if (pStudyWnd != NULL)
	{
		pStudy = pStudyWnd->m_pStudy;
		pStudyWnd->SetCropOnImageWndAuto();
	}
	else
		return;
}
void CDetectorStatusWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (nIDEvent == 100)
	{
		m_bInitialized = FALSE;
		int nSize = pBox->GetDetectorNum();
		for (int i = 0; i < nSize; i++)
		{
			CDetector* pDet = pBox->GetDetectorInstance(i);
			if (m_nDetIndex == i && pDet->m_bUse == TRUE && pDet->m_bInitialized == TRUE)
			{
				CString strLog;
				
				m_bBatteryUse = pDet->m_bBatteryUse;
				m_bEthernet = pDet->m_bEthernet;
				m_bUseWifi = pDet->m_bUseWifi; // connected or disconnected.
				m_nBatteryCharge = pDet->m_nBatteryCharge;
				m_nWifiSignal = pDet->m_nWifiSignal;
				m_bWifiAvailable = pDet->m_bWifiAvailable; // supported or not.
				m_nBatteryPercent = pDet->m_nBatteryPercent;
				m_bInitialized = pDet->m_bInitialized;

				strLog.Format(L"[Detector Status Wnd] Index : %d, i : %d, Alias : %s, Initialized : %d, BatteryUse : %d, Ethernet : %d, UseWifi : %d, WifiAvailable : %d\n", m_nDetIndex, i, pDet->m_strAlias, m_bInitialized, m_bBatteryUse, m_bEthernet, m_bUseWifi, m_bWifiAvailable);
				UniTrace(strLog);
			}
		}
		Invalidate();
	}
	if (nIDEvent == 200)
	{
		KillTimer(200);
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		if (pCapWnd != NULL)
		{
			// Get current window pointer.
			if (pCapWnd->m_pProcessWnd != NULL &&pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame != NULL && pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView != NULL)
			{
				CCaptureImageProcessView* pIPView = pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView;
				pIPView->OnBtnApply();
				SetTimer(300, 50, NULL);
			}
		}
	}
	if (nIDEvent == 300)
	{
		KillTimer(300);
		SetAutoCrop();

		SetTimer(400, 50, NULL);
	}
	if (nIDEvent == 400)
	{
		KillTimer(400);
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		pStudyWnd->FindandSetCurImgRecv(FALSE);
	}
	CWnd::OnTimer(nIDEvent);
}
