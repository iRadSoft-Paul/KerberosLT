// CaptureControlWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureControlWnd.h"
#include "api.h"
#include "UniDataBox.h"
#include "DLGDXD.h"
#include "Detector.h"
#include "CaptureWnd.h"
#include "CaptureStatusWnd.h"
#include "CaptureControlFrame.h"
// CCaptureControlWnd

IMPLEMENT_DYNAMIC(CCaptureControlWnd, CWnd)

CCaptureControlWnd::CCaptureControlWnd()
{
	m_bInitialized = FALSE;
	m_pControlFrame = NULL;
}

CCaptureControlWnd::~CCaptureControlWnd()
{
}


BEGIN_MESSAGE_MAP(CCaptureControlWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_BN_CLICKED(5, &CCaptureControlWnd::OnBtnReconnect)
	ON_BN_CLICKED(6, &CCaptureControlWnd::OnBtnReset)
	ON_BN_CLICKED(7, &CCaptureControlWnd::OnBtnRawOpen)
	ON_BN_CLICKED(8, &CCaptureControlWnd::OnBtnTemp01)
	ON_BN_CLICKED(9, &CCaptureControlWnd::OnBtnTemp02)

END_MESSAGE_MAP()



// CCaptureControlWnd 메시지 처리기입니다.




int CCaptureControlWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CCaptureParentWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.


	m_Font.CreateFont(15, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	for (int i = 0; i < ControlDetStatusBtnNum; i++)
	{
		CXTPButton* pBtn = new CXTPButton;
		if (pBtn != NULL)
		{
			if (i == 0)
			{
				pBtn->Create(L"Reconnect", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
				//hIcon = imageList.ExtractIconW(1);
				//pBtn->SetIcon(CSize(24, 24), hIcon, 0, TRUE);
				//pBtn->SetIcon(CSize(32, 32), hIcon, 0, TRUE);
				//pBtn->SetImageAlignment(BS_LEFT);
			}
			else if (i == 1)
			{
				pBtn->Create(L"Reset", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
			}
			else if (i == 2)
			{
				pBtn->Create(L"Raw File", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
			}
			else if (i == 3)
			{
				pBtn->Create(L"Link 1", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
			}
			else if (i == 4)
			{
				pBtn->Create(L"Link 2", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
			}
			pBtn->SetFont(&m_Font);
		}
		pBtn->SetTheme(xtpControlThemeVisualStudio2012Dark);
		m_vBtn.push_back(pBtn);
	}
	for (int i = 0; i < 8; i++)
	{
		CXTPButton* pBtn = new CXTPButton;

		if (i % 2 == 0) // up
		{
			pBtn->Create(L"U", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
		}
		else // down
		{
			pBtn->Create(L"D", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 5 + i);
		}

		pBtn->SetFont(&m_Font);
		pBtn->SetTheme(xtpControlThemeVisualStudio2012Dark);
		m_vBtnUpDown.push_back(pBtn);
	}


	m_pControlFrame = new CCaptureControlFrame;
	m_pControlFrame->CreateEx(WS_EX_LEFT, NULL, _T("CAPTURE_CONTROL_FRAME"), WS_VISIBLE | WS_CHILD | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), (CWnd*)this, NULL);

	Invalidate();
	m_bInitialized = TRUE;
	return 0;
}

void CCaptureControlWnd::CalBtnRect()
{
	CRect rtClient;
	GetClientRect(rtClient);
	m_vBtnRect.clear();
	m_vXrayConsoleRect.clear();
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		rtClient.DeflateRect(1, 1);
		//int nWidth = rtClient.Width() / 5;
		for (int i = 0; i < ControlDetStatusBtnNum; i++)
		{
			CRect rt;
			//rt.SetRect(rtClient.left + (nWidth*i), rtClient.top, rtClient.left + (nWidth*(i + 1)), rtClient.bottom);
			//rt.DeflateRect(1, 1);
			rt.SetRect(0, 0, 0, 0);
			m_vBtnRect.push_back(rt);
		}
		
		//for (int i = 0; i < 4; i++)
		//{
		//	CRect rt;
		//	rt.SetRect((70 * i) + 1, 1, (70 * (i + 1)), 50);
		//	rt.DeflateRect(1, 1);
		//	m_vXrayConsoleRect.push_back(rt);
		//}
	}
}
void CCaptureControlWnd::OnSize(UINT nType, int cx, int cy)
{
	CCaptureParentWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CalControlRect();
		for (int i = 0; i < m_vBtnControl.size(); i++)
		{
			CRect rt;
			rt = m_vRectControl[i];
			m_vBtnControl[i]->MoveWindow(rt);
		}
	}
	if (m_bInitialized == TRUE)
	{
		CalBtnRect();
		if (m_vBtnRect.size() > 0)
		{
			for (int i = 0; i < m_vBtn.size(); i++)
			{
				CXTPButton* pBtn = NULL;
				pBtn = m_vBtn[i];
				if (pBtn != NULL)
				{
					pBtn->MoveWindow(m_vBtnRect[i]);
				}
			}
		}

		CRect rtClient;
		GetClientRect(rtClient);
		rtClient.DeflateRect(1, 1, 1, 1);
		if (m_pControlFrame != NULL)
			m_pControlFrame->MoveWindow(rtClient);
	}
}

void CCaptureControlWnd::CalControlRect()
{

}

void CCaptureControlWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CCaptureParentWnd::OnPaint()을(를) 호출하지 마십시오.
	
	DrawBasicWnd(&dc);

	//DrawXrayConsole(&dc);
}
void CCaptureControlWnd::DrawXrayConsole(CPaintDC* pDC)
{
	for (int i = 0; i < m_vXrayConsoleRect.size(); i++)
	{
		CRect rt = m_vXrayConsoleRect.at(i);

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
}
void CCaptureControlWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CCaptureParentWnd::OnTimer(nIDEvent);
}

void CCaptureControlWnd::OnDestroy()
{
	CCaptureParentWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	int nSize = m_vBtn.size();
	for (int i = 0; i < nSize; i++)
	{
		m_vBtn[i]->DestroyWindow();
		delete m_vBtn[i];
	}
	m_vBtn.clear();
	m_vBtnRect.clear();
	m_Font.DeleteObject();
}

void CCaptureControlWnd::OnBtnReconnect()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDetector* pDet = pBox->GetCurrentDetector();

	pDet->Reconnect();
}

void CCaptureControlWnd::OnBtnReset()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDetector* pDet = pBox->GetCurrentDetector();

	pDet->ResetDXD();
}

void CCaptureControlWnd::OnBtnRawOpen()
{
	((CCaptureWnd*)GetParent())->m_pCaptureStatusWnd->GetImageFromLocal();
}

void CCaptureControlWnd::OnBtnTemp01()
{
	//((CCaptureWnd*)GetParent())->SetExpandIP();
}

void CCaptureControlWnd::OnBtnTemp02()
{
	int a = 0;
}