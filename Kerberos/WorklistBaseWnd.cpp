// WorklistBaseWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"

#include "WorklistBaseWnd.h"
#include "UniTabTitle.h"
#include "UniTabWnd.h"
#include "UniWorklist.h"
#include "ModalityWorklist.h"
#include "NewPatient.h"
#include "EditWnd.h"
#include "definition.h"
#include "ExamListView.h"
#include "ExamListViewMWL.h"
#include "SearchView.h"
#include "ThumbView.h"
#include "UniWorklist.h"
#include "UniWorklistFrame.h"
#include "EditWnd.h"
#include "EditFrame.h"
#include "ExamListViewEdit.h"
#include "WorklistFrame.h"
#include "MainFrm.h"
#include "MsgBox.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "WorklistTaskbarWnd.h"
#include "ModalityWorklist.h"'
#include "ModalityWorklistFrame.h"'
#include "SearchViewMWL.h"
#include "DcmSendDlg.h"
#include "Study.h"
#include "StudyManager.h"
#include "ExamLoader.h"
#include "Series.h"
#include "ImageObject.h"
#include "UniDcmEcho.h"
#include "ImportDlg.h"
#include "SearchViewEdit.h"

#include "ExamBuilder.h"
#include "Detector.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "ProcessWnd.h"
#include "CaptureBaseWnd.h"
#include "StudyWnd.h"
#include "CaptureDetectorStatusWnd.h"
#include "ConfigDlg.h"
// CWorklistBaseWnd
extern void ResizeImageByInterpToDest(imgdes *image, imgdes*timage);

IMPLEMENT_DYNAMIC(CWorklistBaseWnd, CWnd)

CWorklistBaseWnd::CWorklistBaseWnd()
{
	m_nTabNo = 0;
	m_bInitialize = FALSE;
	m_fFontHeight = 20;
	m_strFontName = L"Tahoma";
	m_pWorklistFrame = NULL;
	
	for(int i=0; i < buttonNum; i++)
		m_nBtnUseUniWorklist[buttonNum] = -1;
	for (int i = 0; i < buttonNumMWL; i++)
		m_nBtnUseMWL[buttonNumMWL] = -1;
	for (int i = 0; i < buttonNumNewPatient; i++)
		m_nBtnUseNewPatient[buttonNumNewPatient] = -1;
	for (int i = 0; i < buttonNumEdit; i++)
		m_nBtnUseEdit[buttonNumEdit] = -1;

	m_nWndType = 0;
	InitBtnSetting();
}

CWorklistBaseWnd::~CWorklistBaseWnd()
{
	m_vTabRect.clear();
	m_vTabTitle.clear();
	m_vTabWnd.clear();
	m_vBtnRect.clear();
	m_vBtn.clear();
	m_vXTBtn.clear();
	m_Font.DeleteObject();
//	ClearTabWnd();
}


BEGIN_MESSAGE_MAP(CWorklistBaseWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_RBUTTONDOWN()
	ON_WM_SIZE()
	ON_WM_CLOSE()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CWorklistBaseWnd 메시지 처리기입니다.
int CWorklistBaseWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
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
	CreateButton();
	m_pWorklistTaskbarWnd = new CWorklistTaskbarWnd;
	m_pWorklistTaskbarWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 555, NULL);
	m_nWndType = 0;
	m_bInitialize = TRUE;

	SetTimer(200, 1000, NULL);
	return 0;
}

void CWorklistBaseWnd::InitBtnSetting()
{
	m_nBtnUseUniWorklist[0] = btnEditInfo;
	m_nBtnUseUniWorklist[1] = btnDCMSend;
//	m_nBtnUseUniWorklist[2] = btnImport;
	m_nBtnUseUniWorklist[2] = btnDelete;
	m_nBtnUseUniWorklist[3] = btnClose;
	m_nBtnUseUniWorklist[4] = btnConfig;
	m_nBtnUseUniWorklist[5] = btnMinimize;
	m_nBtnUseUniWorklist[6] = btnExit;


	m_nBtnUseMWL[0] = btnEditInfo;
	m_nBtnUseMWL[1] = btnClose;
	m_nBtnUseMWL[2] = btnMinimize;
	m_nBtnUseMWL[3] = btnExit;
	//m_nBtnUseMWL[3];
	
	m_nBtnUseNewPatient[0] = btnClose;
	m_nBtnUseNewPatient[1] = btnMinimize;
	m_nBtnUseNewPatient[2] = btnExit;
	//m_nBtnUseNewPatient[2] = ;
	//m_nBtnUseNewPatient[3] = ;
	//m_nBtnUseNewPatient[4] = ;
	
	m_nBtnUseEdit[0] = btnCreateNew;
	//m_nBtnUseEdit[1] = btnCopy;
	m_nBtnUseEdit[1] = btnPaste;
	m_nBtnUseEdit[2] = btnEditInfo;
	m_nBtnUseEdit[3] = btnDCMSend;
	m_nBtnUseEdit[4] = btnImport;
	m_nBtnUseEdit[5] = btnMatch;
	m_nBtnUseEdit[6] = btnDelete;
	m_nBtnUseEdit[7] = btnClose;
	m_nBtnUseEdit[8] = btnConfig;
	m_nBtnUseEdit[9] = btnMinimize;
	m_nBtnUseEdit[10] = btnExit;
}

void CWorklistBaseWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CWorklistBaseWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	pen.CreatePen(PS_SOLID, 1, DEFAULT_WHITE);

	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	rt.right -= 2;
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CWorklistBaseWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonDown(nFlags, point);
}


void CWorklistBaseWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize == TRUE)
	{
		CalTabRect();
		for (int i = 0; i < m_nTabNo; i++)
		{
			CUniTabTitle* pTabTitle = m_vTabTitle[i];
			CRect rtMove;
			rtMove = m_vTabRect[i];
			pTabTitle->MoveWindow(rtMove);

			CUniTabWnd* pTabWnd = m_vTabWnd[i];
			pTabWnd->MoveWindow(m_rtTabWnd, TRUE);
		}
		CalRightBtnRect();
		BtnPositioning();
		//for (int i = 0; i < buttonNum; i++)
		//{
		//	CUniButton* pBtn = m_vBtn[i];
		//	//CXTPButton* pBtn = m_vXTBtn[i];
		//	CRect rtMove;
		//	rtMove = m_vBtnRect[i];
		//	pBtn->MoveWindow(rtMove, TRUE);
		//}
		m_pWorklistTaskbarWnd->MoveWindow(m_rtTaskbar);
		Invalidate(FALSE);
	}
}
void CWorklistBaseWnd::BtnPositioning()
{
	int nBtnNum = 0;
	int* pBtnOrder = NULL;
	switch (m_nWndType)
	{
	case wndWorklist:
		nBtnNum = buttonNum;
		pBtnOrder = m_nBtnUseUniWorklist;
		break;
	case wndMWL:
		nBtnNum = buttonNumMWL;
		pBtnOrder = m_nBtnUseMWL;
		break;
	case wndNewPatient:
		nBtnNum = buttonNumNewPatient;
		pBtnOrder = m_nBtnUseNewPatient;
		break;
	case wndEdit:
		nBtnNum = buttonNumEdit;
		pBtnOrder = m_nBtnUseEdit;
		break;
	default:
		break;
	}
	for (int i = 0; i < buttonMax; i++)
	{
		CUniButton* pBtn = m_vBtn[i];
		CRect rtMove(0, 0, 0, 0);
		pBtn->MoveWindow(rtMove, TRUE);
		InvalidateRect(rtMove);
	}
	for (int i = 0; i < nBtnNum; i++)
	{
		CUniButton* pBtn = m_vBtn[pBtnOrder[i]];
		//CXTPButton* pBtn = m_vXTBtn[i];
		CRect rtMove;
		rtMove = m_vBtnRect[i];
		pBtn->MoveWindow(rtMove, TRUE);
		InvalidateRect(rtMove);
	}
}

BOOL CWorklistBaseWnd::SetTabNo(int nTab)
{
	CRect rt;
	GetClientRect(rt);
	if (nTab < 0 || nTab * minTabWidth > rt.Width())
	{
		if (m_bInitialize == TRUE)
			return FALSE;
	}
	m_vTabRect.empty();
	m_nTabNo = nTab;
	return TRUE;
}

BOOL CWorklistBaseWnd::CalTabRect()
{
	CRect rt, rtTemp, rtRef;
	GetClientRect(rt);
	rtRef = rt;
	m_vTabRect.clear();
	for (int i = 0; i < m_nTabNo; i++)
	{
		rtTemp.SetRect(rtRef.left + (i*minTabWidth), rtRef.top, rtRef.left + (i*minTabWidth) + minTabWidth, rtRef.top + minTabHeight);
		//rtTemp.left += 1;
		//rtTemp.right -= 1;
		rtTemp.DeflateRect(1, 1, 1, 1);
		rtTemp.top += 1;
		m_vTabRect.push_back(rtTemp);
		//UniTrace(L"Tab Title Rect : %d, %d, %d, %d", rtTemp.left, rtTemp.top, rtTemp.right, rtTemp.bottom);
		//rtRef = rtTemp;
	}
	m_rtTabWnd.SetRect(rt.left, rt.top + minTabHeight - 1, rt.right  - szMenuWnd, rt.bottom- TaskbarHeight);
	m_rtTaskbar.SetRect(rt.left, rt.bottom - TaskbarHeight - 1, rt.right - 2, rt.bottom - 1);
	//UniTrace(L"Tab Wnd Rect : %d, %d, %d, %d", m_rtTabWnd.left, m_rtTabWnd.top, m_rtTabWnd.right, m_rtTabWnd.bottom);

	return TRUE;
}
BOOL CWorklistBaseWnd::CalRightBtnRect()
{
	CRect rt, rtTemp, rtRef, rtMenuWnd;
	GetClientRect(rt);

	m_rtMenuWnd = rt;
	m_rtMenuWnd.left = rt.Width() - szMenuWnd;
	m_rtMenuWnd.top = m_rtTabWnd[0].top;
	
	rtRef = m_rtMenuWnd;
	m_vBtnRect.clear();
	for (int i = 0; i < buttonMax; i++)
	{
		rtTemp.SetRect(rtRef.left + gapMenuWidth, rtRef.top + (i * minTabHeight), rtRef.right - gapMenuWidth, rtRef.top + +(i * minTabHeight) + minTabHeight);
		m_vBtnRect.push_back(rtTemp);
		//rtRef.top = rtTemp.top;
		rtRef.top += gapMenuHeight;
	}
	return TRUE;
}
BOOL CWorklistBaseWnd::CreateTabWnd()
{
	for (int i = 0; i < m_nTabNo; i++)
	{
		CUniTabTitle* pTabTitle = NULL;
		CWorklistTabWnd* pTabWnd = NULL;
		switch (i)
		{
		case 0:
			pTabTitle = new CUniTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1001 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"Worklist";
			pTabTitle->SetActive(TRUE);
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_WorklistTabFac.CreateUniTab(L"UNIWORKLIST", this);
			if(pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 1:
			pTabTitle = new CUniTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1001 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"MWL";
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_WorklistTabFac.CreateUniTab(L"MWL", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 2:
			pTabTitle = new CUniTabTitle;
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1001 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			pTabTitle->m_strText = L"New Patient";
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_WorklistTabFac.CreateUniTab(L"NP", this);
			if (pTabWnd != NULL)
				//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
				pTabWnd->SetBkColor(DEFAULT_BK_COL);
			break;
		case 3:
			pTabTitle = new CUniTabTitle;
			pTabTitle->m_strText = L"Edit";
			pTabTitle->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1001 + i, NULL);
			pTabTitle->SetBkColor(DEFAULT_BK_COL);
			pTabTitle->SetTabBase(this);
			//////////////////////////////////////////////////////////////////////////////////////
			pTabWnd = m_WorklistTabFac.CreateUniTab(L"EDIT", this);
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
	m_vTabTitle[0]->SetActiveTabWnd(TRUE);

	return TRUE;
}

CUniTabWnd* CWorklistBaseWnd::GetTabWnd(int nIndex)
{
	CUniTabWnd* pRetWnd = NULL;
	if(nIndex < m_vTabWnd.size())
	pRetWnd = m_vTabWnd[nIndex];
	//pRetWnd->GetWorklistType();
	return pRetWnd;
}

CUniTabWnd* CWorklistBaseWnd::GetTabWnd(CString strTab)
{
	CUniTabWnd* pRetWnd = NULL;
	int nCount = m_vTabWnd.size();
	for (int i = 0; i < nCount; i++)
	{
		pRetWnd = m_vTabWnd[i];
		CString str = pRetWnd->GetWorklistType();
		if (str == strTab)
		{
			return pRetWnd;
		}
	}
	return NULL;
}
CExamListView* CWorklistBaseWnd::GetExamListView()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CExamListView* pExamListV = NULL;
	pUniTabWnd = GetTabWnd(L"UNIWORKLIST");
	if (pUniTabWnd != NULL)
	{
		CUniWorklist* pUniWorklist = (CUniWorklist*)pUniTabWnd;
		if (pUniWorklist != NULL)
		{
			if (pUniWorklist->m_pUniWorklistFrame != NULL)
			{
				pExamListV = pUniWorklist->m_pUniWorklistFrame->m_pExamListV;
			}
		}
	}
	return pExamListV;
}

CSearchView* CWorklistBaseWnd::GetSearchView()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CSearchView* pSearchV = NULL;
	pUniTabWnd = GetTabWnd(L"UNIWORKLIST");
	if (pUniTabWnd != NULL)
	{
		CUniWorklist* pUniWorklist = (CUniWorklist*)pUniTabWnd;
		if (pUniWorklist != NULL)
		{
			if (pUniWorklist->m_pUniWorklistFrame != NULL)
			{
				pSearchV = pUniWorklist->m_pUniWorklistFrame->m_pSearchV;
			}
		}
	}
	return pSearchV;
}

CThumbView* CWorklistBaseWnd::GetThumbView()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CThumbView* pThumbV = NULL;
	pUniTabWnd = GetTabWnd(L"UNIWORKLIST");
	if (pUniTabWnd != NULL)
	{
		CUniWorklist* pUniWorklist = (CUniWorklist*)pUniTabWnd;
		if (pUniWorklist != NULL)
		{
			if (pUniWorklist->m_pUniWorklistFrame != NULL)
			{
				pThumbV = pUniWorklist->m_pUniWorklistFrame->m_pThumbV;
			}
		}
	}
	return pThumbV;
}
CExamListViewEdit* CWorklistBaseWnd::GetExamListViewEdit()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CExamListViewEdit* pExamListV = NULL;
	pUniTabWnd = GetTabWnd(L"EDIT");
	if (pUniTabWnd != NULL)
	{
		CEditWnd* pEditWnd = (CEditWnd*)pUniTabWnd;
		if (pEditWnd != NULL)
		{
			if (pEditWnd->m_pWorklistFrameEdit != NULL)
			{
				int nSelect = pEditWnd->m_pWorklistFrameEdit->GetSelection();
				if (nSelect == 0) // View Left
				{
					pExamListV = pEditWnd->m_pWorklistFrameEdit->m_pExamListVL;
				}
				else if(nSelect == 1) // View Right
				{
					pExamListV = pEditWnd->m_pWorklistFrameEdit->m_pExamListVR;
				}
			}
		}
	}
	return pExamListV;
}

CExamListViewEdit* CWorklistBaseWnd::GetExamListViewEditL()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CExamListViewEdit* pExamListV = NULL;
	pUniTabWnd = GetTabWnd(L"EDIT");
	if (pUniTabWnd != NULL)
	{
		CEditWnd* pEditWnd = (CEditWnd*)pUniTabWnd;
		if (pEditWnd != NULL)
		{
			if (pEditWnd->m_pWorklistFrameEdit != NULL)
			{
				pExamListV = pEditWnd->m_pWorklistFrameEdit->m_pExamListVL;
			}
		}
	}
	return pExamListV;
}

CExamListViewEdit* CWorklistBaseWnd::GetExamListViewEditR()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CExamListViewEdit* pExamListV = NULL;
	pUniTabWnd = GetTabWnd(L"EDIT");
	if (pUniTabWnd != NULL)
	{
		CEditWnd* pEditWnd = (CEditWnd*)pUniTabWnd;
		if (pEditWnd != NULL)
		{
			if (pEditWnd->m_pWorklistFrameEdit != NULL)
			{
				pExamListV = pEditWnd->m_pWorklistFrameEdit->m_pExamListVR;
			}
		}
	}
	return pExamListV;
}

CExamListViewMWL* CWorklistBaseWnd::GetExamListViewMWL()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CExamListViewMWL* pExamListV = NULL;
	pUniTabWnd = GetTabWnd(L"MWL");
	if (pUniTabWnd != NULL)
	{
		CModalityWorklist* pMWLWnd = (CModalityWorklist*)pUniTabWnd;
		if (pMWLWnd != NULL)
		{
			if (pMWLWnd->m_pMWLFrame != NULL)
			{
				pExamListV = pMWLWnd->m_pMWLFrame->m_pExamListV;
			}
		}
	}
	return pExamListV;
}
CSearchViewMWL* CWorklistBaseWnd::GetSearchViewMWL()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CSearchViewMWL* pSearchV = NULL;
	pUniTabWnd = GetTabWnd(L"MWL");
	if (pUniTabWnd != NULL)
	{
		CModalityWorklist* pMWLWnd = (CModalityWorklist*)pUniTabWnd;
		if (pMWLWnd != NULL)
		{
			if (pMWLWnd->m_pMWLFrame != NULL)
			{
				pSearchV = pMWLWnd->m_pMWLFrame->m_pSearchV;
			}
		}
	}
	return pSearchV;
}

CSearchViewEdit* CWorklistBaseWnd::GetSearchViewEdit()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CSearchViewEdit* pSearchV = NULL;
	pUniTabWnd = GetTabWnd(L"EDIT");
	if (pUniTabWnd != NULL)
	{
		CEditWnd* pEditWnd = (CEditWnd*)pUniTabWnd;
		if (pEditWnd != NULL)
		{
			if (pEditWnd->m_pWorklistFrameEdit != NULL)
			{
				int nSelect = pEditWnd->m_pWorklistFrameEdit->GetSelection();
				if (nSelect == 0) // View Left
				{
					pSearchV = pEditWnd->m_pWorklistFrameEdit->m_pSearchVL;
				}
				else if (nSelect == 1) // View Right
				{
					pSearchV = pEditWnd->m_pWorklistFrameEdit->m_pSearchVR;
				}
			}
		}
	}
	return pSearchV;
}
CThumbView* CWorklistBaseWnd::GetThumbViewEdit()
{
	CUniTabWnd* pUniTabWnd = NULL;
	CThumbView* pThumbV = NULL;
	pUniTabWnd = GetTabWnd(L"EDIT");
	if (pUniTabWnd != NULL)
	{
		CEditWnd* pEditWnd = (CEditWnd*)pUniTabWnd;
		if (pEditWnd != NULL)
		{
			if (pEditWnd->m_pWorklistFrameEdit != NULL)
			{
				int nSelect = pEditWnd->m_pWorklistFrameEdit->GetSelection();
				if (nSelect == 0) // View Left
				{
					pThumbV = pEditWnd->m_pWorklistFrameEdit->m_pThumbVL;
				}
				else if (nSelect == 1) // View Right
				{
					pThumbV = pEditWnd->m_pWorklistFrameEdit->m_pThumbVR;
				}
			}
		}
	}
	return pThumbV;
}

BOOL CWorklistBaseWnd::ClearTabWnd()
{
	if (m_vTabTitle.size() > 0)
	{
		for (int i = 0; i < m_vTabTitle.size(); i++)
		{
			CUniTabTitle* pTabTitle = m_vTabTitle[i];
			pTabTitle->DestroyWindow();
			delete pTabTitle;
		}
		m_vTabTitle.clear();
	}
	if (m_vTabWnd.size() > 0)
	{
		for (int i = 0; i < m_vTabWnd.size(); i++)
		{
			CUniTabWnd* pTabWnd = m_vTabWnd[i];
			pTabWnd->DestroyWindow();
			delete pTabWnd;
		}
		m_vTabWnd.clear();
	}
	if(m_pWorklistTaskbarWnd!= NULL)
	{
		m_pWorklistTaskbarWnd->DestroyWindow();
		delete m_pWorklistTaskbarWnd;
		m_pWorklistTaskbarWnd = NULL;
	}
	return TRUE;
}
BOOL CWorklistBaseWnd::SetActiveTitle(int nIndex)
{
	if (m_vTabTitle.size() > nIndex)
	{
		CUniTabTitle* pTab = m_vTabTitle[nIndex];
		pTab->SetActive(TRUE);
		return TRUE;
	}
	return FALSE;
}

BOOL CWorklistBaseWnd::ActiveTabWnd(int nIndex)
{
	CUniTabWnd* pActiveTab = NULL;
	for (int i = 0; i < m_vTabTitle.size(); i++)
	{
		CUniTabTitle* pTabTitle = m_vTabTitle[i];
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
		CUniTabWnd* pTabWnd = m_vTabWnd[i];

		//if (nIndex == pTabWnd->GetCreateIndex())
		pTabWnd->ShowWindow(SW_SHOW);
		pTabWnd->Invalidate();
		//else
		//	pTabWnd->ShowWindow(SW_HIDE);
	}
	for (int i = 0; i < m_vTabWnd.size(); i++)
	{
		CUniTabWnd* pTabWnd = m_vTabWnd[i];
		
		if (nIndex == pTabWnd->GetCreateIndex())
		{
			pTabWnd->ShowWindow(SW_SHOW);
			pActiveTab = pTabWnd;
			
		}
		else
			pTabWnd->ShowWindow(SW_HIDE);
		
		m_nWndType = nIndex-1;
		if (m_nWndType < 0) m_nWndType = 0;
		if (m_bInitialize)
		{
			CalRightBtnRect();

			BtnPositioning();
		}
		if (nIndex == 2) // MWL
		{
			CUniTabWnd* pUniTabWnd = NULL;
			CSearchViewMWL* pSearchV = NULL;
			pUniTabWnd = GetTabWnd(L"MWL");
			if (pUniTabWnd != NULL)
			{
				CModalityWorklist* pModalityWorklist = (CModalityWorklist*)pUniTabWnd;
				if (pModalityWorklist != NULL)
				{
					if (pModalityWorklist->m_pMWLFrame != NULL)
					{
						pSearchV = pModalityWorklist->m_pMWLFrame->m_pSearchV;
						if (pSearchV != NULL)
						{
							CUniDataBox* pBox = CUniDataBox::GetInstance();
							if(pBox->m_pUserProfile->m_ND.m_bMWLSearchTitleClick==TRUE)
								pSearchV->SearchTimer();
						}
					}
				}
			}
		}
		/*
		if (nIndex == pTabWnd->GetCreateIndex())
		{
			pTabWnd->SetWindowPos(&wndBottom, 100, 100, 100, 100, SWP_NOMOVE | SWP_NOSIZE | SWP_SHOWWINDOW);
			Invalidate(FALSE);
		}
		*/
	}	
//	pActiveTab->SetFocusWnd();
	return TRUE;
}

void CWorklistBaseWnd::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	this->ShowWindow(SW_HIDE);
	CWnd::OnClose();
}

BOOL CWorklistBaseWnd::CreateButton()
{

	
	m_UniBtnFac.SetParentWnd(this);
	CUniButton* pBtn = NULL;
	m_UniBtnFac.RegisterEventHandler((UniBtnNotify)CWorklistBaseWnd::CallbackNotify);
	
	//pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"Unified", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	//if(pBtn != NULL) 	m_vBtn.push_back(pBtn);

	//pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"MWL", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	//if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	//pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"Exam", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	//if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Edit Info", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"DICOM Send", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	//pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"DICOM Print", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	//if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Import Exam", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Delete Exam", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Viewer", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Exit", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Create New", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Copy", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Paste", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Match", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Minimize", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Config", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	if (pBtn != NULL) 	m_vBtn.push_back(pBtn);
	
	//m_pBtn2->AddStep(L"TEST2");
	//m_pBtn2->AddStep(L"TEST3");
	return TRUE;
}

BOOL CWorklistBaseWnd::ClearButton()
{
	if (m_vBtn.size() > 0)
	{
		for (int i = 0; i < m_vBtn.size(); i++)
		{
			CUniButton* pBtn = m_vBtn[i];
			if (pBtn != NULL)
			{
				pBtn->DestroyWindow();
				delete pBtn;
			}
		}
		m_vBtn.clear();
	}
	return TRUE;
}

int CWorklistBaseWnd::CallbackNotify(int nBtnID, void* pBtnPack)
{
	CUniButtonEvent event, *pEvent = NULL;
	pEvent = (CUniButtonEvent*)pBtnPack;
	event.m_nStep = (pEvent)->m_nStep;
	event.m_strBtnName = (pEvent)->m_strBtnName;
	event.m_bReset = (pEvent)->m_bReset;
	event.m_pParentWnd = (pEvent)->m_pParentWnd;
	delete pEvent;
	pEvent = NULL;

	CWorklistBaseWnd* pWnd = (CWorklistBaseWnd*)event.m_pParentWnd;

	if (nBtnID == 0) // Edit Info
	{
		int nIndex = -1;
		nIndex = pWnd->GetSelectedTabIndex();
		if (nIndex == 0) // Worklist
		{
			CExamListView* pExamListV = pWnd->GetExamListView();
			if (pExamListV != NULL)
			{
				pExamListV->EditInfo();
			}
		}
		else if (nIndex == 1)
		{
			CExamListViewMWL* pExamListViewMWL = pWnd->GetExamListViewMWL();
			if (pExamListViewMWL != NULL)
			{
				pExamListViewMWL->EditInfo(FALSE);
			}
		}
		else if (nIndex == 3) // Edit
		{
			CExamListViewEdit* pExamListVEdit = pWnd->GetExamListViewEdit();
			if (pExamListVEdit != NULL)
			{
				pExamListVEdit->EditInfo(TRUE);
			}
		}
	}
	else if (nBtnID == 1) // DICOM Send
	{
		int nIndex = -1;
		nIndex = pWnd->GetSelectedTabIndex();
		if (nIndex == 0) // Worklist
		{
			pWnd->DcmSend(EXAM_LIST);
		}
		else if (nIndex == 1)
		{
			pWnd->DcmSend(MWL);
		}
		else if (nIndex == 3)
		{
			pWnd->DcmSend(EDITL);
		}
		//CDcmSendDlg dlg(pWnd);
		//dlg.DoModal();
	}
	else if (nBtnID == 2) // Import Exam
	{
		CImportDlg dlg;
		dlg.DoModal();
	}
	else if (nBtnID == 3) // Delete Image
	{
		int nIndex = -1; 
		nIndex = pWnd->GetSelectedTabIndex();
		if (nIndex == 0) // Worklist
		{
			CExamListView* pExamListV = pWnd->GetExamListView();
			if (pExamListV != NULL)
			{
				pExamListV->DeleteExam(FALSE);
			}
		}
		else if (nIndex == 3) // Edit
		{
			CExamListViewEdit* pExamListVEdit = pWnd->GetExamListViewEdit();
			if (pExamListVEdit != NULL)
			{
				pExamListVEdit->DeleteExam();
			}
		}
	}
	else if (nBtnID == 4)
	{
		if (pWnd->m_pWorklistFrame != NULL)
		{
			pWnd->m_pWorklistFrame->ShowWindow(SW_HIDE);
		}
	}
	else if (nBtnID == 5)
	{
		CMsgBox dlg(pWnd);
		CUniDataBox* pBox = CUniDataBox::GetInstance();
		if (dlg.MessageBox(pBox->LS(MSG_CLOSE), L"Warning", 0, MB_OKCANCEL, FALSE) == IDOK)
		{
			pWnd->m_pWorklistFrame->ShowWindow(SW_HIDE);
			((CMainFrame*)AfxGetMainWnd())->ShowWindow(SW_HIDE);
			((CMainFrame*)AfxGetMainWnd())->PostMessage(WM_CLOSE, 0, 0);;
		}
	}
	else if (nBtnID == 6) // Create New
	{
		if (pWnd->m_pWorklistFrame != NULL) 
		{
			int nIndex = -1;
			nIndex = pWnd->GetSelectedTabIndex();
			if (nIndex == 3) // Edit
			{
				CExamListViewEdit* pExamListVEdit = pWnd->GetExamListViewEdit();
				if (pExamListVEdit != NULL)
				{
					pExamListVEdit->CreateNewExam();
				}
			}
		}
	}
	else if (nBtnID == 7) // Copy
	{
		if (pWnd->m_pWorklistFrame != NULL)
		{
			int nIndex = -1;
			nIndex = pWnd->GetSelectedTabIndex();
			if (nIndex == 3) // Edit
			{
				CExamListViewEdit* pExamListVEdit = pWnd->GetExamListViewEdit();
				if (pExamListVEdit != NULL)
				{
					pExamListVEdit->Copy();
				}
			}
		}
	}
	else if (nBtnID == 8) // Paste
	{
		if (pWnd->m_pWorklistFrame != NULL)
		{
			int nIndex = -1;
			nIndex = pWnd->GetSelectedTabIndex();
			if (nIndex == 3) // Edit
			{
				CExamListViewEdit* pExamListVEdit = pWnd->GetExamListViewEditR();
				if (pExamListVEdit != NULL)
				{
					pExamListVEdit->Paste();
				}
			}
		}
	}
	else if (nBtnID == 9) // Match
	{
		if (pWnd->m_pWorklistFrame != NULL)
		{
			int nIndex = -1;
			nIndex = pWnd->GetSelectedTabIndex();
			if (nIndex == 3) // Edit
			{
				CSearchViewEdit* pSearch = pWnd->GetSearchViewEdit();
				
				if (pSearch != NULL)
				{
					pSearch->OnBtnMatch();

					pWnd->SetTimer(100, 500, NULL);
				}
			}
		}
	}
	else if (nBtnID == 10) // Minimize
	{
		((CMainFrame*)AfxGetMainWnd())->ShowWindow(SW_MINIMIZE);
	}
	else if (nBtnID == 11) // Minimize
	{
		CConfigDlg dlg;

		dlg.DoModal();
	}
	//if (nBtnID == 0)
	//{
	//	pWnd->m_vBtn[1]->ResetStep();
	//	pWnd->m_vBtn[1]->Invalidate(FALSE);
	//	pWnd->m_vBtn[2]->ResetStep();
	//	pWnd->m_vBtn[2]->Invalidate(FALSE);
	//}
	return 0;
}

BOOL CWorklistBaseWnd::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return true;
	return CWnd::OnEraseBkgnd(pDC);
}

int CWorklistBaseWnd::GetSelectedTabIndex()
{
	CUniTabTitle* pTabTitle = NULL;
	int nCount = m_vTabTitle.size();
	for (int i = 0; i < nCount; i++)
	{
		pTabTitle = m_vTabTitle[i];
		if (pTabTitle->m_bActive == TRUE)
			return i;
	}
	return -1;
}

BOOL CWorklistBaseWnd::DcmSend(int nExamList)
{
	vector<__int64> vStudyKey;
	CStudy* pStudy = NULL;
	CStudyManager* pStudyM = NULL, *pNewStudyM = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	// 1. check selected exam
	CExamListView* pExamListV = NULL;
	CExamListViewMWL* pExamListVMWL = NULL;
	CExamListViewEdit* pExamListVEdit = NULL;

	if (nExamList == EXAM)
	{
		pExamListV = GetExamListView();
		if (pExamListV != NULL)
		{
			vStudyKey = pExamListV->CheckOnlySelectedExam();
			// 2. put the study pointer 
			pStudyM = pBox->GetExamList(nExamList);
		}
		else
		{
			return FALSE;
		}
	}
	else if (nExamList == MWL)
	{
		pExamListVMWL = GetExamListViewMWL();
		if (pExamListVMWL != NULL)
		{
			vStudyKey = pExamListVMWL->CheckOnlySelectedExam();
			// 2. put the study pointer 
			pStudyM = pBox->GetExamList(nExamList);
		}
		else
		{
			return FALSE;
		}
	}
	else // EditL or EditR
	{
		pExamListVEdit = GetExamListViewEdit();
		if (pExamListVEdit != NULL)
		{
			vStudyKey = pExamListVEdit->CheckOnlySelectedExam();
			// 2. put the study pointer 
			if (pExamListVEdit->GetViewLoc() == 0)
				pStudyM = pBox->GetExamList(EDITL);
			else if (pExamListVEdit->GetViewLoc() == 1)
				pStudyM = pBox->GetExamList(EDITR);
		}
		else
		{
			return FALSE;
		}
	}
	
	if (pStudyM != NULL)
	{
		__int64 nStudyKey = -1, nCount = 0;
		nCount = vStudyKey.size();
		if (nCount > 0)
		{
			pNewStudyM = new CStudyManager;
			pNewStudyM->Initialize();
		}
		else
		{
			return FALSE;
		}
		for (int i = 0; i < nCount; i++)
		{
			nStudyKey = vStudyKey.at(i);
			pStudy = pStudyM->GetStudy(nStudyKey);
			if (pStudy != NULL)
			{
				CStudy* pCopyStudy = new CStudy;

				pCopyStudy->Initialize();
				(*pCopyStudy) = (*pStudy);
				pCopyStudy->ResetToLoad(); // sort series & images

				pNewStudyM->AddStudy(pCopyStudy);
			}
		}
		if (pNewStudyM->GetSize() > 0)
		{
			// Download dcm files in case of web use.
			CExamLoader* pExamLoader = NULL;
			pExamLoader = CExamLoader::GetInstance();
			int nSize = pNewStudyM->GetSize();
			for (int i = 0; i < nSize; i++)
			{
				CStudy* pStudy = pNewStudyM->GetStudy(i);
				if (pStudy != NULL)
				{
					int nSeries = pStudy->GetSeriesNum();
					for (int s = 0; s < nSeries; s++)
					{
						CSeries* pSeries = pStudy->GetSeries(s);
						if (pSeries != NULL)
						{
							pSeries->SetLoadComplete();
							CImageObject* pIO = pSeries->GetImageObject(0);
							if (pIO == NULL)
							{
								pNewStudyM->Clean();
								delete pNewStudyM;
								pNewStudyM = NULL;
								return FALSE;
							}
						}
						else
						{
							pNewStudyM->Clean();
							delete pNewStudyM;
							pNewStudyM = NULL;
							return FALSE;
						}
					}
				}
			}
			/*pNewStudyM->Clean();
			delete pNewStudyM;
			pNewStudyM = NULL;*/

			for (int i = 0; i < nSize; i++)
			{
				CStudy* pStudy = pNewStudyM->GetStudy(i);
				if (pStudy != NULL)
				{
					if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
					{
						pStudy->CreateBackup();
						pStudy->MergeSeriesInstanceUID();
					}
					else
					{
						pStudy->CreateBackup();
						pStudy->ReArrangeSeriesNo();
					}
				}
			}
			// call send dialog
			CDcmSendDlg dlg;
			if (pNewStudyM != NULL)
			{
				dlg.SetStudyM(pNewStudyM);
				dlg.DoModal();
			}
			for (int i = 0; i < nSize; i++)
			{
				CStudy* pStudy = pNewStudyM->GetStudy(i);
				if (pStudy != NULL)
				{
					if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
						pStudy->Recover();
					else
						pStudy->Recover();
						//pStudy->RollbackSeriesInstanceUID();
				}
			}
			// clear study copied
			pNewStudyM->Clean();
			delete pNewStudyM;
			pNewStudyM = NULL;
		}
		else
		{
			pNewStudyM->Clean();
			delete pNewStudyM;
			pNewStudyM = NULL;
		}
		vStudyKey.clear();
	}
	return TRUE;
}

void CWorklistBaseWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (nIDEvent == 100) // Image Load after capture for Match Button.
	{
		KillTimer(100);

		GetImageFromDCM();
	}
	if (nIDEvent == 200) // Image Load after capture for Match Button.
	{
		KillTimer(200);
		pBox->m_pUserProfile->m_WD.m_nDefaultWorklist;
		//SetActiveTitle(pBox->m_pUserProfile->m_WD.m_nDefaultWorklist);
		ActiveTabWnd(pBox->m_pUserProfile->m_WD.m_nDefaultWorklist + 1);
	}
	CWnd::OnTimer(nIDEvent);
}

void CWorklistBaseWnd::GetImageFromDCM()
{
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CStudy* pStudy = NULL;
	if (pStudyWnd != NULL)
	{
		pStudy = pStudyWnd->m_pStudy;
	}
	else
		return;

	if (pStudy != NULL)
	{
		// Get Detector Information.

		CUniImage* pUniImage = NULL;
		int nSeries = pStudy->GetSeriesNum();
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);

				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes == NULL)
						{
							pUniImage = pEB->GetImageOnDcm(pStudy, pSeries, pSeries->m_SeriesContent.m_strFilePath);
							
							if (pUniImage != NULL)
							{
								pStudyWnd->Invalidate(FALSE);
								pStudyWnd->RefreshImageWnd();
								pStudyWnd->AddMarking(pUniImage);
								//pUniImage->AddMarking(L"", CRect(), TRUE);
								pIO->m_pUniThumb->CreateThumbImage();
								ResizeImageByInterpToDest(pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
								pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
								pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;

								//pUniImage->CreateRawBackup();

								// If images loaded correctly, then update thumbnail status and image, update series to (m_bCurImageReceive == TRUE)
								//pStudyWnd->LoadThumbnail();
								pStudyWnd->UpdateThumbnailStatus(pSeries);
							}
						}
					}
				}
			}
		}
	}
}