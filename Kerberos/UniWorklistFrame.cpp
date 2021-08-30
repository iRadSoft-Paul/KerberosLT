// UniWorklistFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniWorklistFrame.h"
#include "ExamListView.h"

// CUniWorklistFrame

IMPLEMENT_DYNCREATE(CUniWorklistFrame, CFrameWnd)

CUniWorklistFrame::CUniWorklistFrame()
{
	m_bViewCreated = FALSE;
	m_pSearchV = NULL;
	m_pExamListV = NULL;
	m_pThumbV = NULL;
}

CUniWorklistFrame::~CUniWorklistFrame()
{

}




// CUniWorklistFrame 메시지 처리기입니다.

BEGIN_MESSAGE_MAP(CUniWorklistFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()

int CUniWorklistFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


BOOL CUniWorklistFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	
	CreateWorklistSplitter(lpcs, pContext);

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}


void CUniWorklistFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);

		int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0;

		nHeight1 = SearchView_Height;
		nHeight2 = rect.Height() - SearchView_Height - ThumbnailView_Height;
		if (nHeight2 < 100) nHeight2 = 100;
		nHeight3 = ThumbnailView_Height;
		m_wndMainSplit.SetRowInfo(0, nHeight1, 40);
		m_wndMainSplit.SetRowInfo(1, nHeight2, 0);
		m_wndMainSplit.SetRowInfo(2, nHeight3, 40);
		m_wndMainSplit.RecalcLayout();

	//	// 스크롤 크기를 뷰의 크기로 맞추어 줌.
		
	}
	//ReCalSplitterWnd();
}

BOOL CUniWorklistFrame::ReCalSplitterWnd()
{

	return TRUE;
}


BOOL CUniWorklistFrame::CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	m_wndMainSplit.CreateStatic(this, 3, 1, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);

	m_wndMainSplit.CreateView(0, 0, RUNTIME_CLASS(CSearchView), CSize(0, 0), pContext);
//	m_wndMainSplit.SetScrollStyle();
	m_pSearchV = (CSearchView*)m_wndMainSplit.GetPane(0, 0);
	m_pSearchV->m_pWorklistFrame = this;
	//m_pSearchV->m_nSearchViewType = m_nWSType;

	m_wndMainSplit.CreateView(1, 0, RUNTIME_CLASS(CExamListView), CSize(0, 0), pContext);
	m_pExamListV = (CExamListView*)m_wndMainSplit.GetPane(1, 0);
	m_pExamListV->m_pWorklistFrame = this;

	m_wndMainSplit.CreateView(2, 0, RUNTIME_CLASS(CThumbView), CSize(0, 0), pContext);
	m_pThumbV = (CThumbView*)m_wndMainSplit.GetPane(2, 0);
	m_pThumbV->m_pWorklistFrame = this;

	CRect rect;
	GetClientRect(&rect);

	int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0;

	nHeight1 = SearchView_Height;
	nHeight2 = rect.Height() - SearchView_Height - ThumbnailView_Height;
	if (nHeight2 < 100) nHeight2 = 100;
	nHeight3 = ThumbnailView_Height;

	m_wndMainSplit.SetRowInfo(0, nHeight1, 40);
//	m_wndMainSplit.SetColumnInfo(0, rect.Width(), 0);
	m_wndMainSplit.SetRowInfo(1, nHeight2, 0);
	m_wndMainSplit.SetRowInfo(2, nHeight3, 40);

	m_bViewCreated = TRUE;
	return TRUE;
}

BOOL CUniWorklistFrame::CallbackFunc(int nViewType, int nCommand)
{
	if (nViewType == SEARCH_VIEW)
	{
		switch (nCommand)
		{
		case UPDATE_EXAMLIST_VIEW:
			m_pExamListV->UpdateView();
			break;
		default:
			break;
		}
	}
	return TRUE;
}

// 0 - SearchView, 1 - ExamListView, 2 - ThumbView.
CFormView* CUniWorklistFrame::GetFormViewPointer(int nType)
{
	CFormView* pView = NULL;
	switch (nType)
	{
	case 0:
		pView = m_pSearchV;
		break;
	case 1:
		pView = m_pExamListV;
		break;
	case 2:
		pView = m_pThumbV;
		break;
	default:
		break;
	}
	return pView;
}

BOOL CUniWorklistFrame::Capture()
{
	m_pExamListV->CheckSelectedExam();
	return TRUE;
}

BOOL CUniWorklistFrame::RefreshWorklist()
{
	if (m_pSearchV != NULL)
	{
		m_pSearchV->OnBtnSearch();
	}
	return TRUE;
}
	