// EditFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "EditFrame.h"
#include "SearchViewEdit.h"
#include "ExamListViewEdit.h"
#include "ThumbView.h"
#include "ThumbWnd.h"
#include "ThumbImgWnd.h"

#include "UniDataBox.h"
#include "UniFBManager.h"
#include "StudyManager.h"

// CEditFrame

IMPLEMENT_DYNCREATE(CEditFrame, CFrameWnd)

CEditFrame::CEditFrame()
{
	m_bViewCreated = FALSE;
	m_pSearchVL = NULL;
	m_pSearchVR = NULL;
	m_pExamListVL = NULL;
	m_pExamListVR = NULL;
	m_pThumbVL = NULL;
	m_pThumbVR = NULL;
	m_strSelectedStudyInstanceUID;
	m_nSelectedLoc = 0;
}

CEditFrame::~CEditFrame()
{
}


BEGIN_MESSAGE_MAP(CEditFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CEditFrame 메시지 처리기입니다.


BOOL CEditFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CreateWorklistSplitter(lpcs, pContext);
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}


int CEditFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_bViewCreated = TRUE;
	return 0;
}


void CEditFrame::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CFrameWnd::OnLButtonDown(nFlags, point);
}


void CEditFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CEditFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);

		int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0, nWidth = 0;

		nHeight1 = SearchView_Height_Edit;
		nHeight2 = rect.Height() - SearchView_Height_Edit - ThumbnailView_Height_Edit;
		if (nHeight2 < 100) nHeight2 = 100;
		nHeight3 = ThumbnailView_Height_Edit;
		if (rect.Width() > 0)
			nWidth = rect.Width() / 2;
		else
			nWidth = 400;

		m_wndMainSplit.SetRowInfo(0, rect.Height(), 300);
		m_wndMainSplit.SetColumnInfo(0, nWidth, 300);
		m_wndMainSplit.SetColumnInfo(1, nWidth, 300);
		m_wndMainSplit.RecalcLayout();

		m_wndSubSplit.SetRowInfo(0, nHeight1, 40);
		m_wndSubSplit.SetRowInfo(1, nHeight2, 0);
		m_wndSubSplit.SetRowInfo(2, nHeight3, 40);
		m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit.RecalcLayout();


		m_wndSubSplit2.SetRowInfo(0, nHeight1, 40);
		m_wndSubSplit2.SetRowInfo(1, nHeight2, 0);
		m_wndSubSplit2.SetRowInfo(2, nHeight3, 40);
		m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
		m_wndSubSplit2.RecalcLayout();
		//m_wndSubSplit.RecalcLayout();
	}
}


BOOL CEditFrame::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return CFrameWnd::OnEraseBkgnd(pDC);
}

BOOL CEditFrame::CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	m_wndMainSplit.CreateStatic(this,1, 2, WS_CHILD | WS_VISIBLE);

	//m_wndMainSplit.CreateView(0, 0, RUNTIME_CLASS(CSearchViewEdit), CSize(0, 0), pContext);
		
	//////////////////////////////////////////
	// Sub 1
	m_wndSubSplit.CreateStatic(&m_wndMainSplit, 3, 1, WS_CHILD | WS_VISIBLE | WS_BORDER, m_wndMainSplit.IdFromRowCol(0, 0));

	m_wndSubSplit.CreateView(0, 0, RUNTIME_CLASS(CSearchViewEdit), CSize(0, 0), pContext);
	m_pSearchVL = (CSearchViewEdit*)m_wndSubSplit.GetPane(0, 0);
	m_pSearchVL->m_pWorklistFrame = this;
	m_pSearchVL->SetViewLoc(0); // left

	m_wndSubSplit.CreateView(1, 0, RUNTIME_CLASS(CExamListViewEdit), CSize(0, 0), pContext);
	m_pExamListVL = (CExamListViewEdit*)m_wndSubSplit.GetPane(1, 0);
	m_pExamListVL->m_pWorklistFrame = this;
	m_pExamListVL->SetViewLoc(0);

	m_wndSubSplit.CreateView(2, 0, RUNTIME_CLASS(CThumbView), CSize(2, 0), pContext);
	m_pThumbVL = (CThumbView*)m_wndSubSplit.GetPane(2, 0);
	m_pThumbVL->m_pWorklistFrameEdit = this;
	m_pThumbVL->SetViewLock(0);
	m_pThumbVL->SetEditMode(TRUE);

	//////////////////////////////////////////
	// Sub 2
	m_wndSubSplit2.CreateStatic(&m_wndMainSplit, 3, 1, WS_CHILD | WS_VISIBLE | WS_BORDER, m_wndMainSplit.IdFromRowCol(0, 1));

	m_wndSubSplit2.CreateView(0, 0, RUNTIME_CLASS(CSearchViewEdit), CSize(0, 0), pContext);
	m_pSearchVR = (CSearchViewEdit*)m_wndSubSplit2.GetPane(0, 0);
	m_pSearchVR->m_pWorklistFrame = this;
	m_pSearchVR->SetViewLoc(1); // right

	m_wndSubSplit2.CreateView(1, 0, RUNTIME_CLASS(CExamListViewEdit), CSize(0, 0), pContext);
	m_pExamListVR = (CExamListViewEdit*)m_wndSubSplit2.GetPane(1, 0);
	m_pExamListVR->m_pWorklistFrame = this;
	m_pExamListVR->SetViewLoc(1); // right


	m_wndSubSplit2.CreateView(2, 0, RUNTIME_CLASS(CThumbView), CSize(2, 0), pContext);
	m_pThumbVR = (CThumbView*)m_wndSubSplit2.GetPane(2, 0);
	m_pThumbVR->m_pWorklistFrameEdit = this;
	m_pThumbVR->SetViewLock(1);
	m_pThumbVR->SetEditMode(TRUE);

	CRect rect;
	GetClientRect(&rect);

	int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0, nWidth = 0;

	nHeight1 = SearchView_Height_Edit;
	nHeight2 = rect.Height() - SearchView_Height_Edit - ThumbnailView_Height_Edit;
	if (nHeight2 < 100) nHeight2 = 100;
	nHeight3 = ThumbnailView_Height_Edit;
	if (rect.Width() > 0)
		nWidth = rect.Width() / 2;
	else
		nWidth = 400;

	m_wndMainSplit.SetRowInfo(0, rect.Height(), 300);
	m_wndMainSplit.SetColumnInfo(0, nWidth, 300);
	m_wndMainSplit.SetColumnInfo(1, nWidth, 300);
	m_wndMainSplit.RecalcLayout();

	m_wndSubSplit.SetRowInfo(0, nHeight1, 40);
	m_wndSubSplit.SetRowInfo(1, nHeight2, 0);
	m_wndSubSplit.SetRowInfo(2, nHeight3, 40);
	m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit.RecalcLayout();


	m_wndSubSplit2.SetRowInfo(0, nHeight1, 40);
	m_wndSubSplit2.SetRowInfo(1, nHeight2, 0);
	m_wndSubSplit2.SetRowInfo(2, nHeight3, 40);
	m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit2.SetColumnInfo(0, nWidth, 400);
	m_wndSubSplit2.RecalcLayout();
	
	return TRUE;
}

BOOL CEditFrame::CallbackFunc(int nViewType, int nCommand)
{
	if (nViewType == SEARCH_VIEW_EDITL)
	{
		switch (nCommand)
		{
		case UPDATE_EXAMLIST_VIEW:
			m_pExamListVL->UpdateView(0);
			break;
		case CAPTURE_EXAMLIST_VIEW_EDIT:
			m_pExamListVL->CheckSelectedExam();
			break;
		case MATCH_SEARCH_VIEW:
			m_pExamListVL->CheckSelectedExamMatch();
			break;
		default:
			break;
		}
	}
	if (nViewType == SEARCH_VIEW_EDITR)
	{
		switch (nCommand)
		{
		case UPDATE_EXAMLIST_VIEW:
			m_pExamListVR->UpdateView(1);
			break;
		case CAPTURE_EXAMLIST_VIEW_EDIT:
			m_pExamListVR->CheckSelectedExam();
			break;
		case MATCH_SEARCH_VIEW:
			m_pExamListVR->CheckSelectedExamMatch();
			break;
		default:
			break;
		}
	}
	return TRUE;
}

// 0 - SearchViewL, 1 - SearchViewR, 2 - ExamListViewL, 2 - ExamListViewR, 2 - ThumbView
CFormView* CEditFrame::GetFormViewPointer(int nType)
{
	CFormView* pView = NULL;
	switch (nType)
	{
	case 0:
		pView = m_pSearchVL;
		break;
	case 1:
		pView = m_pSearchVR;
		break;
	case 2:
		pView = m_pExamListVL;
		break;
	case 3:
		pView = m_pExamListVR;
		break;
	case 4:
		pView = m_pThumbVL;
		break;
	case 5:
		pView = m_pThumbVR;
		break;
	default:
		break;
	}
	return pView;
}

void CEditFrame::RefreshWorklistAndSelect(CString strStudyInstanceUID, int nLoc)
{
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStudyManager* pExamListL = NULL, *pExamListR = NULL;

	pExamListL = pBox->GetExamList(EDITL);
	pExamListR = pBox->GetExamList(EDITR);
	

	if (nLoc == 0)
	{
		CStudy* pStudyL = pExamListL->GetStudy(strStudyInstanceUID);
		if (pStudyL != NULL)
		{
			__int64 nStudyKey = pStudyL->m_StudyContent.m_nStudyKey;
			m_pSearchVL->OnBtnSearch();
			m_pExamListVL->SelectRow(nStudyKey);
		}
	}
	else if (nLoc == 1)
	{
		CStudy* pStudyR = pExamListR->GetStudy(strStudyInstanceUID);
		if (pStudyR != NULL)
		{
			__int64 nStudyKey = pStudyR->m_StudyContent.m_nStudyKey;
			m_pSearchVR->OnBtnSearch();
			m_pExamListVR->SelectRow(nStudyKey);
		}
	}
}
void CEditFrame::RunRefreshWorklist(CString strStudyInstanceUID, int nLoc, int nTime)
{
	m_strSelectedStudyInstanceUID = strStudyInstanceUID;

	m_nSelectedLoc = nLoc;

	SetTimer(100, nTime, NULL);
}

void CEditFrame::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		KillTimer(100);
		RefreshWorklistAndSelect(m_strSelectedStudyInstanceUID, m_nSelectedLoc);

		m_strSelectedStudyInstanceUID.Empty();
		m_nSelectedLoc = 0;
	}
	CFrameWnd::OnTimer(nIDEvent);
}
