// WorklistTaskbarWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "WorklistTaskbarWnd.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"


extern CString g_strImage;
// CWorklistTaskbarWnd

IMPLEMENT_DYNAMIC(CWorklistTaskbarWnd, CWnd)

CWorklistTaskbarWnd::CWorklistTaskbarWnd()
{
	m_bInitialize = FALSE;
	m_lFreeBytesAvailable = 0;
	m_lTotalNumberOfBytes = 0;
	m_lTotalNumberOfFreeBytes = 0;
	m_nStorageUsagePercent = 0;
	m_bRunEcho = TRUE;
}

CWorklistTaskbarWnd::~CWorklistTaskbarWnd()
{
}


BEGIN_MESSAGE_MAP(CWorklistTaskbarWnd, CWnd)
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_WM_CREATE()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CWorklistTaskbarWnd 메시지 처리기입니다.




void CWorklistTaskbarWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_pProgStorage != NULL)
	{
		m_pProgStorage->DestroyWindow();
		delete m_pProgStorage;
	}
	KillTimer(101);
	KillTimer(201);
	m_Font.DeleteObject();
	m_echoStorageWnd.DestroyWindow();
	m_echoWorklistWnd.DestroyWindow();
	
	m_detStatusWnd1.DestroyWindow();
	m_detStatusWnd2.DestroyWindow();
	m_detStatusWnd3.DestroyWindow();
}


void CWorklistTaskbarWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	dc.SetBkMode(TRANSPARENT);
	//dc.SetBkColor(DEFAULT_BK_COL);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	pen.CreatePen(PS_SOLID, 1, DEFAULT_WHITE);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	dc.Rectangle(&rt);

	dc.Rectangle(&m_rtProgress);
	//dc.Rectangle(&m_rtDayTime);
	//dc.Rectangle(&m_rtProgressContent);

	dc.SetTextColor(DEFAULT_WHITE);
	dc.DrawText(m_strDisplayStorageUsage, m_rtProgressContent, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.DrawText(m_strDateTime, m_rtDayTime, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CWorklistTaskbarWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize == TRUE)
	{
		CalStatusWnd();

		m_pProgStorage->MoveWindow(m_rtProgress);

		m_echoWorklistWnd.MoveWindow(m_rtEchoWorklistWnd);
		m_echoStorageWnd.MoveWindow(m_rtEchoStorageWnd);

		m_detStatusWnd1.MoveWindow(m_rtDetStatusWnd1);
		m_detStatusWnd2.MoveWindow(m_rtDetStatusWnd2);
		m_detStatusWnd3.MoveWindow(m_rtDetStatusWnd3);
	}
}


void CWorklistTaskbarWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CWorklistTaskbarWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDblClk(nFlags, point);
}


void CWorklistTaskbarWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnMouseMove(nFlags, point);
}


int CWorklistTaskbarWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_pProgStorage = new CProgressCtrl;
	m_pProgStorage->Create(WS_CHILD | WS_VISIBLE | PBS_SMOOTH, m_rtProgress, this, 10000);
	m_pProgStorage->SetRange(0, 100);
	if (CalStorageUsage() == TRUE)
	{
		m_pProgStorage->SetPos(m_nStorageUsagePercent);
		Invalidate();
	}

	//m_Font.CreatePointFont(18, L"Verdana");
	m_Font.CreateFont(18, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	this->SetFont(&m_Font);

	m_echoWorklistWnd.m_strName = L"Worklist :";
	m_echoWorklistWnd.m_nType = 0;
	m_echoWorklistWnd.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10001, NULL);

	m_echoStorageWnd.m_strName = L"Storage :";
	m_echoStorageWnd.m_nType = 1;
	m_echoStorageWnd.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10002, NULL);

	m_detStatusWnd1.m_strName = L"Det 1";
	m_detStatusWnd1.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10003, NULL);
	m_detStatusWnd1.SetDetIndex(0);

	m_detStatusWnd2.m_strName = L"Det 2";
	m_detStatusWnd2.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10004, NULL);
	m_detStatusWnd2.SetDetIndex(1);

	m_detStatusWnd3.m_strName = L"Det 3";
	m_detStatusWnd3.Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 10005, NULL);
	m_detStatusWnd3.SetDetIndex(2);

	SetTimer(100, 500, NULL);
	SetTimer(200, 500, NULL);
	m_bInitialize = TRUE;
	return 0;
}

void CWorklistTaskbarWnd::RefreshDetStatusWnd()
{
	m_echoWorklistWnd.Invalidate();
	m_echoStorageWnd.Invalidate();
	m_detStatusWnd1.Invalidate();
	m_detStatusWnd2.Invalidate();
	m_detStatusWnd3.Invalidate();
}


void CWorklistTaskbarWnd::SetDetectorAlias()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	int nSize = pBox->GetDetectorNum();
	for (int i = 0; i < nSize; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);
		if (pDet->m_bUse == TRUE)
		//if (pDet->m_bUse == TRUE && pDet->m_bInitialized == TRUE)
			//if (pDet->m_bInitialized == TRUE)
		{
			if (i == 0)
			{
				m_detStatusWnd1.m_strName = pDet->m_strAlias;
			}
			else if (i == 1)
			{
				m_detStatusWnd2.m_strName = pDet->m_strAlias;
			}
			else if (i == 2)
			{
				m_detStatusWnd3.m_strName = pDet->m_strAlias;
			}
		}
	}
}

BOOL CWorklistTaskbarWnd::CalStorageUsage()
{
	m_strDirectoryName =g_strImage.Left(3); // Local Drive for instance "C:\\ or D:\\" etc.

	if (GetDiskFreeSpaceEx(m_strDirectoryName, (PULARGE_INTEGER)&m_lFreeBytesAvailable, (PULARGE_INTEGER)&m_lTotalNumberOfBytes, (PULARGE_INTEGER)&m_lTotalNumberOfFreeBytes) == 0)
	{
		UniTrace(L"Error to get disk free space\n");
		return FALSE;
	}
	m_nStorageUsagePercent = ((m_lTotalNumberOfBytes - m_lFreeBytesAvailable) * 100) / m_lTotalNumberOfBytes;
	m_strDisplayStorageUsage.Format(L"Free : %lld GB, Total : %lld GB", m_lFreeBytesAvailable / 1048576 / 1014, m_lTotalNumberOfBytes / 1048576 / 1024);
	return TRUE;
}

void CWorklistTaskbarWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (nIDEvent == 100)
	{
		if (CalStorageUsage() == TRUE)
		{
			m_pProgStorage->SetPos(m_nStorageUsagePercent);
			Invalidate();
		}
		KillTimer(100);
		SetTimer(101, 600000, NULL);
	}
	if (nIDEvent == 101)
	{
		if (CalStorageUsage() == TRUE)
		{
			m_pProgStorage->SetPos(m_nStorageUsagePercent);
			Invalidate();
		}
	}
	if (nIDEvent == 200)
	{
		DispUsedDetWnd();
		GetCurrentDayTime();
		KillTimer(200);
		SetTimer(201, 3000, NULL);
		InvalidateRect(m_rtDayTime);
	}
	if (nIDEvent == 201)
	{
		GetCurrentDayTime();
		InvalidateRect(m_rtDayTime);
		DispUsedDetWnd();
	}
	CWnd::OnTimer(nIDEvent);
}

BOOL CWorklistTaskbarWnd::GetCurrentDayTime()
{
	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();

	m_strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute());
	m_strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	m_strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	return TRUE;
}

void CWorklistTaskbarWnd::SetRunEcho(BOOL bSet)
{
	m_echoWorklistWnd.SetRunEcho(bSet);
	m_echoStorageWnd.SetRunEcho(bSet);
}

void CWorklistTaskbarWnd::CalStatusWnd()
{
	CRect rtClient;
	GetClientRect(rtClient);
	m_rtProgress.SetRect(rtClient.left + 10, rtClient.top + 5, rtClient.left + 230, rtClient.bottom - 5);
	m_rtProgressContent.SetRect(m_rtProgress.right + 5, m_rtProgress.top, m_rtProgress.right + 260, m_rtProgress.bottom);
	m_rtDayTime.SetRect(rtClient.right - 150, rtClient.top + 2, rtClient.right - 2, rtClient.bottom - 2);

	m_rtEchoStorageWnd.SetRect(m_rtProgressContent.right + 10, m_rtProgress.top, m_rtProgressContent.right + 150, m_rtProgress.bottom);
	m_rtEchoWorklistWnd.SetRect(m_rtEchoStorageWnd.right + 10, m_rtProgress.top, m_rtEchoStorageWnd.right + 150, m_rtProgress.bottom);

	m_rtDetStatusWnd1.SetRect(m_rtEchoWorklistWnd.right + 10, m_rtProgress.top, m_rtEchoWorklistWnd.right + 270, m_rtProgress.bottom);
	m_rtDetStatusWnd2.SetRect(m_rtDetStatusWnd1.right + 10, m_rtProgress.top, m_rtDetStatusWnd1.right + 270, m_rtProgress.bottom);
	m_rtDetStatusWnd3.SetRect(m_rtDetStatusWnd2.right + 10, m_rtProgress.top, m_rtDetStatusWnd2.right + 270, m_rtProgress.bottom);
}

void CWorklistTaskbarWnd::DispUsedDetWnd()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_detStatusWnd1.ShowWindow(SW_HIDE);
	m_detStatusWnd2.ShowWindow(SW_HIDE);
	m_detStatusWnd3.ShowWindow(SW_HIDE);

	int nSize = pBox->GetDetectorNum();
	for (int i = 0; i < nSize; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);
		//if (pDet->m_bUse == TRUE && pDet->m_bInitialized == TRUE)
		if (pDet->m_bUse == TRUE)
		{
			if (i == 0)
			{
				m_detStatusWnd1.ShowWindow(SW_SHOW);
			}
			else if (i == 1)
			{
				m_detStatusWnd2.ShowWindow(SW_SHOW);
			}
			else if (i == 2)
			{
				m_detStatusWnd3.ShowWindow(SW_SHOW);
			}
		}
	}
}