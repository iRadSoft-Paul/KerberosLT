
// MasterWnd.cpp : CMasterWnd 클래스의 구현
//

#include "stdafx.h"
#include "Kerberos.h"
#include "MasterWnd.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include "UniMasterTabTitle.h"
#include "UniMasterTabWnd.h"
#include "UniTabFactory.h"
#include "MainFrm.h"
#include "WorklistFrame.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "StudyWnd.h"
#include "SeriesWnd.h"
#include "ImageWnd.h"
#include "PrintWnd.h"
#include "PrintFrame.h"
#include "api.h"
#include "ConfigDlg.h"
#include "WorklistBaseWnd.h"
#include "WorklistTaskbarWnd.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
extern const int TaskbarHeight;

// CMasterWnd

CMasterWnd::CMasterWnd()
{
	m_nTabNo = 0;
	m_bInitialize = FALSE;
	m_fFontHeight = 20;
	m_strFontName = L"Tahoma";
	m_pPrintWnd = NULL;
	m_pPrintFrame = NULL;
	m_nPatientWnd = 0;
}

CMasterWnd::~CMasterWnd()
{
	

	m_vTabRect.clear();
	m_vTabTitle.clear();
	m_vTabWnd.clear();
	/*m_vBtnRect.clear();
	m_vBtn.clear();
	m_vXTBtn.clear();*/
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CMasterWnd, CWnd)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CMasterWnd 메시지 처리기

BOOL CMasterWnd::PreCreateWindow(CREATESTRUCT& cs) 
{
	if (!CWnd::PreCreateWindow(cs))
		return FALSE;

	cs.dwExStyle |= WS_EX_CLIENTEDGE;
	cs.style &= ~WS_BORDER;
	cs.lpszClass = AfxRegisterWndClass(CS_HREDRAW|CS_VREDRAW|CS_DBLCLKS, 
		::LoadCursor(NULL, IDC_ARROW), reinterpret_cast<HBRUSH>(COLOR_WINDOW+1), NULL);

	return TRUE;
}




int CMasterWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	SetTabNo(4);

	CRect rtWorklist;
	GetClientRect(rtWorklist);

	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	//int nCount = m_vTabTitle.size();

	CreateTabWnd();
	CCaptureWnd* pCap = (CCaptureWnd*)GetMasterTabWnd(M_CAP);
	pCap->m_pCaptureBaseWnd->CreateDummy();

	m_pWorklistTaskbarWnd = new CWorklistTaskbarWnd;
	m_pWorklistTaskbarWnd->SetRunEcho(FALSE);
	m_pWorklistTaskbarWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 556, NULL);


	SetTimer(100, 1000, NULL);

	m_bInitialize = TRUE;

	return 0;
}
void CMasterWnd::SetDetAlias()
{
	m_pWorklistTaskbarWnd->SetDetectorAlias();
}
BOOL CMasterWnd::ActiveTabWnd(int nIndex)
{
	CUniTabWnd* pActiveTab = NULL;

	if (nIndex == 1)
	{
		if (((CMainFrame*)GetParent())->m_pWorklistFrame != NULL)
		{
			//((CMainFrame*)GetParent())->m_pWorklistFrame->ShowWindow(SW_SHOW);
			((CMainFrame*)GetParent())->m_pWorklistFrame->ShowWindow(SW_SHOWMAXIMIZED);
			return TRUE;
		}
		else
			return TRUE;
	}
	if (nIndex == 3)
	{
		CConfigDlg dlg;

		dlg.DoModal();
		return TRUE;
	}
	for (int i = 0; i < m_vTabTitle.size(); i++)
	{
		CUniMasterTabTitle* pTabTitle = m_vTabTitle[i];
		if (nIndex == pTabTitle->m_nUniTabWndIndex)
		{
			pTabTitle->SetActive(TRUE);
			pTabTitle->Invalidate(FALSE);
		}
		else
		{
			pTabTitle->SetActive(FALSE);
			pTabTitle->Invalidate(FALSE);
		}
	}
	for (int i = 0; i < m_vTabWnd.size(); i++)
	{
		CUniMasterTabWnd* pTabWnd = m_vTabWnd[i];

		//if (nIndex == pTabWnd->GetCreateIndex())
		pTabWnd->ShowWindow(SW_SHOW);
		pTabWnd->Invalidate();
		//else
		//	pTabWnd->ShowWindow(SW_HIDE);
	}
	for (int i = 0; i < m_vTabWnd.size(); i++)
	{
		CUniMasterTabWnd* pTabWnd = m_vTabWnd[i];

		if (nIndex == pTabWnd->GetCreateIndex())
		{
			pTabWnd->ShowWindow(SW_SHOW);
			pActiveTab = pTabWnd;

		}
		else
			pTabWnd->ShowWindow(SW_HIDE);
	}
	return TRUE;
}

void CMasterWnd::OnPaint() 
{
	CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.
	
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	poldbrush = dc.SelectObject(&brush);
	rt.bottom -= 2;
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
	// 그리기 메시지에 대해서는 CWnd::OnPaint()를 호출하지 마십시오.
}



void CMasterWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize == TRUE)
	{
		CalTabRect();
		for (int i = 0; i < m_nTabNo; i++)
		{
			CUniMasterTabTitle* pTabTitle = m_vTabTitle[i];
			CRect rtMove;
			rtMove = m_vTabRect[i];
			pTabTitle->MoveWindow(rtMove);

			CUniMasterTabWnd* pTabWnd = m_vTabWnd[i];
			if (i == 0) // worklist will be called on worklist frame not in MasterWnd. The Wnd in MasterWnd will not be used.
			{
				pTabWnd->MoveWindow(CRect(0,0,0,0), TRUE);
			}
			else
			{
				pTabWnd->MoveWindow(m_rtTabWnd, TRUE);
			}
		}
		m_pWorklistTaskbarWnd->MoveWindow(m_rtTaskbar);
		Invalidate(FALSE);
	}
}
BOOL CMasterWnd::CreateTabWnd()
{
	for (int i = 0; i < m_nTabNo; i++)
	{
		CUniMasterTabTitle* pTabTitle = NULL;
		CUniMasterTabWnd* pTabWnd = NULL;
		switch (i)
		{
		case 0:
			pTabTitle = new CUniMasterTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 100 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"Worklist";
			pTabTitle->SetActive(TRUE);
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_UniMasterTabFac.CreateUniTab(L"WORKLIST", this);
			if (pTabWnd != NULL)
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 1:
			pTabTitle = new CUniMasterTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 101 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"Capture";
			pTabTitle->SetActive(TRUE);
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_UniMasterTabFac.CreateUniTab(L"CAPTURE", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 2:
			pTabTitle = new CUniMasterTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 101 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"Configuration";
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_UniMasterTabFac.CreateUniTab(L"CONFIGURATION", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 3:
			pTabTitle = new CUniMasterTabTitle;
			//pTabTitle->m_fFontHeight = 22.0;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 101 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"Stitching";
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_UniMasterTabFac.CreateUniTab(L"Stitching", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 4:
			pTabTitle = new CUniMasterTabTitle;
			//pTabTitle->m_fFontHeight = 22.0;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 101 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"PROCESSING";
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_UniMasterTabFac.CreateUniTab(L"PROCESSING", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;

		default:
			break;
		}
		if (pTabTitle != NULL)
		{
			m_vTabTitle.push_back(pTabTitle);
		}

		if (pTabWnd != NULL)
		{
			m_vTabWnd.push_back(pTabWnd);
			pTabWnd->SetTabTitle(pTabTitle);
			pTabTitle->SetTabWnd(pTabWnd);
			pTabTitle->SetUniTabWndIndex(pTabWnd->GetCreateIndex());
		}
	}
	//m_vTabTitle[0]->SetActive(TRUE);
	//m_vTabTitle[0]->Invalidate();
	m_vTabTitle[1]->SetActiveTabWnd(TRUE);

	return TRUE;
}

BOOL CMasterWnd::ClearTabWnd()
{
	if (m_vTabTitle.size() > 0)
	{
		for (int i = 0; i < m_vTabTitle.size(); i++)
		{
			CUniMasterTabTitle* pTabTitle = m_vTabTitle[i];
			pTabTitle->DestroyWindow();
			delete pTabTitle;
		}
		m_vTabTitle.clear();
	}
	if (m_vTabWnd.size() > 0)
	{
		for (int i = 0; i < m_vTabWnd.size(); i++)
		{
			CUniMasterTabWnd* pTabWnd = m_vTabWnd[i];
			pTabWnd->DestroyWindow();
			delete pTabWnd;
		}
		m_vTabWnd.clear();
	}
	if (m_pWorklistTaskbarWnd != NULL)
	{
		m_pWorklistTaskbarWnd->DestroyWindow();
		delete m_pWorklistTaskbarWnd;
		m_pWorklistTaskbarWnd = NULL;
	}
	return TRUE;
}

BOOL CMasterWnd::SetActiveTitle(int nIndex)
{
	if (m_vTabTitle.size() > nIndex)
	{
		CUniMasterTabTitle* pTab = m_vTabTitle[nIndex];
		pTab->SetActive(TRUE);
		return TRUE;
	}
	return FALSE;
}

BOOL CMasterWnd::SetTabNo(int nTab)
{
	CRect rt;
	GetClientRect(rt);
	if (nTab < 0 || nTab * minMainTabWidth > rt.Width())
	{
		if (m_bInitialize == TRUE)
			return FALSE;
	}
	m_vTabRect.empty();
	m_nTabNo = nTab;
	return TRUE;
}

BOOL CMasterWnd::CalTabRect()
{
	CRect rt, rtTemp, rtRef;
	GetClientRect(rt);
	rt.bottom -= 2;
	rtRef = rt;
	m_vTabRect.clear();
	for (int i = 0; i < m_nTabNo; i++)
	{
		//rtTemp.SetRect(rtRef.left + (i*minTabWidth), rtRef.top, rtRef.left + (i*minTabWidth) + minTabWidth, rtRef.top + minTabHeight);
		rtTemp.SetRect(rtRef.left, rtRef.top + (i*minMainTabHeight), rtRef.left + minMainTabWidth, rtRef.top + ((i + 1) * minMainTabHeight));
		//rtTemp.left += 1;
		//rtTemp.right -= 1;
		rtTemp.DeflateRect(1, 1, 1, 1);
		rtTemp.top += 1;
		m_vTabRect.push_back(rtTemp);
		//UniTrace(L"Main Tab Title Rect : %d, %d, %d, %d", rtTemp.left, rtTemp.top, rtTemp.right, rtTemp.bottom);
		//rtRef = rtTemp;
	}
	m_rtTabWnd.SetRect(rt.left + minMainTabWidth - 1 , rt.top, rt.right, rt.bottom - mainTaskbarHeight);
	m_rtTaskbar.SetRect(rt.left, rt.bottom - TaskbarHeight - 1, rt.right - 2, rt.bottom - 1);
	//UniTrace(L"Main Tab Wnd Rect : %d, %d, %d, %d", m_rtTabWnd.left, m_rtTabWnd.top, m_rtTabWnd.right, m_rtTabWnd.bottom);

	return TRUE;
}

BOOL CMasterWnd::OnDeleteKeyIn()
{

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		int nSeriesWnd = pStudyWnd->m_nCurSeriesWnd;
		CSeriesWnd* pSeriesWnd = pStudyWnd->GetSeriesWnd(nSeriesWnd);
		int nImageWndCount = pSeriesWnd->GetImageWndNum();
		for (int i = 0; i < nImageWndCount; i++)
		{
			POSITION pos = NULL;
			pos = pSeriesWnd->m_ImageWndList.GetHeadPosition();
			CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(i);
			if (pImageWnd != NULL)
			{
				pImageWnd->DeleteAnnotation();
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CMasterWnd::ChangeImageLayout(int nRow, int nCol, BOOL bReturn)
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		pStudyWnd->ChangeImageLayout(nRow, nCol, bReturn);
		return TRUE;
	}
	return FALSE;
}

BOOL CMasterWnd::ChangeImageLayout(int nRow, int nCol, int nSelectedImageNo, BOOL bReturn)
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		pStudyWnd->ChangeImageLayout(nRow, nCol, nSelectedImageNo, bReturn);
		return TRUE;
	}

	return FALSE;
}

BOOL CMasterWnd::PageUpDown(BOOL bUP)
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		pStudyWnd->PageUpDown(bUP);
		return TRUE;
	}
	return FALSE;
}

CUniMasterTabWnd* CMasterWnd::GetMasterTabWnd(int nType)
{
	CUniMasterTabWnd* pUniMasterTabWnd = NULL;
	switch (nType)
	{
	case M_WLS:
		if(m_vTabWnd.size() > 0)
			pUniMasterTabWnd = m_vTabWnd[M_WLS];
		break;
	case M_CAP:
		if (m_vTabWnd.size() > 0)
			pUniMasterTabWnd = m_vTabWnd[M_CAP];
		break;
	case M_STI:
		if (m_vTabWnd.size() > 0)
			pUniMasterTabWnd = m_vTabWnd[M_STI];
		break;
	default:
		break;
	}
	return pUniMasterTabWnd;
}


BOOL CMasterWnd::CreatePrintFrame()
{
	CRect rtWindow;
	((CMainFrame*)GetParent())->GetClientRect(&rtWindow);
	CStudy* pStudy = NULL;
	CSize szPrintWnd(1000, 800);


	// default size
	rtWindow.left = rtWindow.left + (+rtWindow.Width() / 2) - (szPrintWnd.cx / 2);
	rtWindow.top = rtWindow.top + (rtWindow.Height() / 2) - (szPrintWnd.cy / 2);
	rtWindow.right = rtWindow.left + szPrintWnd.cx;
	rtWindow.bottom = rtWindow.top + szPrintWnd.cy;

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		pStudy = pStudyWnd->m_pStudy;
	}

	if (pStudy != NULL)
	{
		m_pPrintFrame = new CPrintFrame(this, rtWindow, pStudy);
		m_pPrintWnd = &m_pPrintFrame->m_wndView;

		if (m_pPrintFrame == NULL)
		{
			AfxMessageBox(_T("Creating print window fail"));
			//m_pPrintWnd->DestroyWindow();
			m_pPrintWnd = NULL;
		}
	}
	return TRUE;
}

BOOL CMasterWnd::SetPrintStudy()
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	CStudy* pStudy = NULL;
	CSeries* pSeries = NULL;
	CImageObject* pIO;

	if (m_pPrintFrame != NULL && m_pPrintWnd)
	{
			if (pStudyWnd != NULL)
			{
				pStudy = pStudyWnd->m_pStudy;
				if (pStudy != NULL)
				{
					if (m_pPrintWnd != NULL)
					{
						m_pPrintFrame->m_pStudy = pStudy;
						m_pPrintWnd->SetStudy(pStudy);
						m_pPrintWnd->ClosePreview();
						m_pPrintFrame->m_DlgBar.LoadTemplateXML();
						//m_pPrintWnd->ClosePreview();
						/*			CRect rt;
						m_pPrintWnd->GetWindowRect(&rt);
						rt.bottom += 1;
						m_pPrintWnd->MoveWindow(rt);
						rt.bottom -= 1;
						m_pPrintWnd->MoveWindow(rt);
						*/
						m_pPrintWnd->Invalidate();
					}
				}
			}
			else
			{
				if (m_pPrintWnd != NULL)
				{

					m_pPrintWnd->SetStudy(NULL);
					m_pPrintWnd->ClosePreview();
					m_pPrintWnd->Invalidate();
					m_pPrintFrame->OnClose();
				}
			}
	}
	return TRUE;
}


BOOL CMasterWnd::ExportImage()
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL)
	{
		pStudyWnd->ExportImage();
	}

	return TRUE;
}


void CMasterWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		if (m_vTabWnd.size() > 0)
		{
			CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(GetMasterTabWnd(MASTER_WND::M_CAP));
			if (pCapWnd != NULL)
			{
				if (pCapWnd->m_pCaptureBaseWnd != NULL)
				{
					m_nPatientWnd = pCapWnd->m_pCaptureBaseWnd->GetPatientWndNum();
				}
			}
		}
	}
	CWnd::OnTimer(nIDEvent);
}
