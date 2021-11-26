// EchoStatusWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "EchoStatusWnd.h"
#include "definition.h"
#include "UniDcmEcho.h"
#include "UniDataBox.h"
#include "UserProfile.h"
// CEchoStatusWnd


extern CRITICAL_SECTION g_CritSend;
extern CRITICAL_SECTION g_CritMWL;

IMPLEMENT_DYNAMIC(CEchoStatusWnd, CWnd)

UINT WINAPI CheckEcho(void* pArgument);

CEchoStatusWnd::CEchoStatusWnd()
{
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;
	m_nOutline = 1;
	m_bEchoStatus = FALSE;
	m_nType = 0; // 0 worklist, 1 storage
	m_bStop = FALSE;
	m_bRunEcho = TRUE;
}

CEchoStatusWnd::~CEchoStatusWnd()
{
	m_bStop = TRUE;
	Sleep(500);
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CEchoStatusWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_DESTROY()
END_MESSAGE_MAP()



// CEchoStatusWnd 메시지 처리기입니다.




int CEchoStatusWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_Font.CreateFont(18, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	this->SetFont(&m_Font);


	m_bmpConnect.LoadBitmapW(IDB_CONN);
	m_bmpDisconnect.LoadBitmapW(IDB_DISCONN);


	//SetTimer(100, 5000, NULL);

	if (m_bRunEcho == TRUE)
	{
		UINT dwThreadID;
		HANDLE hThread = NULL;
		hThread = (HANDLE)_beginthreadex(NULL, 0, CheckEcho, (void*)this, 0, &dwThreadID);
		CloseHandle(hThread);
	}
	else
		SetTimer(200, 10000, NULL);

	return 0;
}


void CEchoStatusWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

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


	dc.SetTextColor(DEFAULT_WHITE);
	dc.DrawText(m_strName, m_rtName, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	CRect rtImage = m_rtImage;
	rtImage.DeflateRect(2, 2, 2, 2);

	//dc.Rectangle(&m_rtImage);

	CDC MemDC;  // 메모리 DC 선언
	MemDC.CreateCompatibleDC(&dc);  //화면 DC와 동일한 메모리 DC를 만든다
	CBitmap *pOldBmp;  // 비트맵 객체를 선언한다

	if (m_nType == 0) // Worklist
	{
		if (pBox->m_bEchoWorklistResult == TRUE)
		{
			pOldBmp = MemDC.SelectObject(&m_bmpConnect);  // 메모리 DC에 비트맵 선택
		}
		else
		{
			pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
		}
	}
	else // Storage
	{
		if (pBox->m_bEchoStorageResult == TRUE)
		{
			pOldBmp = MemDC.SelectObject(&m_bmpConnect);  // 메모리 DC에 비트맵 선택
		}
		else
		{
			pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
		}
	}
	//if (m_bEchoStatus == TRUE)
	//	pOldBmp = MemDC.SelectObject(&m_bmpConnect);  // 메모리 DC에 비트맵 선택
	//else
	//{
	//	pOldBmp = MemDC.SelectObject(&m_bmpDisconnect);  // 메모리 DC에 비트맵 선택
	//}
	SetStretchBltMode(dc.GetSafeHdc(), HALFTONE);
	dc.StretchBlt(rtImage.left, rtImage.top, rtImage.Width(), rtImage.Height(), &MemDC, 0, 0, 32, 32, SRCCOPY);
	MemDC.SelectObject(pOldBmp);  // 비트맵 객체 해제

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}



void CEchoStatusWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CRect rtClient;
	GetClientRect(rtClient);
	m_rtName.SetRect(rtClient.left, rtClient.top, rtClient.left + 100, rtClient.bottom);
	m_rtImage.SetRect(m_rtName.right + 10, rtClient.top, m_rtImage.left + rtClient.Height(), rtClient.bottom);
}


void CEchoStatusWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	try
	{
		if (nIDEvent == 100) // Initial Connection
		{
			KillTimer(100);

			CUniDcmEcho echo;
			CNetDestInfo netDest;

			for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
			{
				if (m_nType == 0)
				{
					if (pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS == TRUE)
					{
						netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
					}
				}
				else
				{
					if (pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultSend == TRUE)
					{
						netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
					}
				}
			}

			if (m_nType == 0)
			{
				EnterCriticalSection(&g_CritMWL);
			}
			else
			{
				EnterCriticalSection(&g_CritSend);
			}

			if (netDest.m_strHostname.GetLength() > 0 && netDest.m_strAETitle.GetLength() > 0, netDest.m_strPortNo.GetLength() > 0)
			{
				echo.SetEchoDest(netDest.m_strHostname, netDest.m_strAETitle, pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle, _tstoi(netDest.m_strPortNo));
				if (echo.Echo() == TRUE)
				{
					m_bEchoStatus = TRUE;
					Invalidate();
				}
			}
			else
			{
				m_bEchoStatus = FALSE;
				Invalidate();
			}

			if (m_nType == 0)
			{
				LeaveCriticalSection(&g_CritMWL);
			}
			else
			{
				LeaveCriticalSection(&g_CritSend);
			}
		}
		else if (nIDEvent == 200)
		{
			Invalidate();
		}
	}
	catch (...)
	{
		if (m_nType == 0)
		{
			LeaveCriticalSection(&g_CritMWL);
		}
		else
		{
			LeaveCriticalSection(&g_CritSend);
		}
	}

	CWnd::OnTimer(nIDEvent);
}


void CEchoStatusWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CEchoStatusWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonUp(nFlags, point);
}


void CEchoStatusWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonDown(nFlags, point);
}


void CEchoStatusWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonUp(nFlags, point);
}


void CEchoStatusWnd::OnDestroy()
{
	CWnd::OnDestroy();
	m_bStop = TRUE;
	Sleep(1000);
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


UINT WINAPI CheckEcho(void* pArgument)
{
	CEchoStatusWnd* pWnd = NULL;
	pWnd = (CEchoStatusWnd*)pArgument;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CUniDcmEcho echo;
	CNetDestInfo netDest;
	CString strLog;
	Sleep(5000);

	while (TRUE)
	{
		for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
		{
			if (pWnd->m_nType == 0) // Worklist
			{
				if (pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS == TRUE)
				{
					netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
				}
			}
			else // Storage
			{
				if (pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultSend == TRUE)
				{
					netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
				}
			}
		}
		strLog.Format(L"[CheckEcho] Enter Critical Section Start : g_CritSend\n");
		UniTrace(strLog);
		EnterCriticalSection(&g_CritSend);
		strLog.Format(L"[CheckEcho] Enter Critical Section End : g_CritSend\n");
		UniTrace(strLog);
		if (netDest.m_strHostname.GetLength() > 0 && netDest.m_strAETitle.GetLength() > 0, netDest.m_strPortNo.GetLength() > 0)
		{
			echo.SetEchoDest(netDest.m_strHostname, netDest.m_strAETitle, pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle, _tstoi(netDest.m_strPortNo));
			if (echo.Echo() == TRUE)
			{
				pWnd->m_bEchoStatus = TRUE;
				if (pWnd->m_nType == 0) // Worklist
				{
					pBox->m_bEchoWorklistResult = TRUE;
				}
				else // Storage
				{
					pBox->m_bEchoStorageResult = TRUE;
				}
				pWnd->Invalidate();
			}
			else
			{
				pWnd->m_bEchoStatus = FALSE;
				if (pWnd->m_nType == 0) // Worklist
				{
					pBox->m_bEchoWorklistResult = FALSE;
				}
				else // Storage
				{
					pBox->m_bEchoStorageResult = FALSE;
				}
				pWnd->Invalidate();
			}
		}
		else
		{
			pWnd->m_bEchoStatus = FALSE;
			if (pWnd->m_nType == 0) // Worklist
			{
				pBox->m_bEchoWorklistResult = FALSE;
			}
			else // Storage
			{
				pBox->m_bEchoStorageResult = FALSE;
			}
			pWnd->Invalidate();
		}
		strLog.Format(L"[CheckEcho] Leave Critical Section Start: g_CritSend\n");
		UniTrace(strLog);
		LeaveCriticalSection(&g_CritSend);
		strLog.Format(L"[CheckEcho] Leave Critical Section End: g_CritSend\n");
		UniTrace(strLog);

		for (int i = 0; i < 120; i++) //60
		{
			if (pWnd->m_bStop == TRUE)
				return 0;

			Sleep(1000);
		}
//		Sleep(200);
	}
	return 0;
}