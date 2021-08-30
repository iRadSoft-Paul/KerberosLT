// ModalityWorklistFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ModalityWorklistFrame.h"
#include "SearchViewMWL.h"
#include "ExamListViewMWL.h"
// CModalityWorklistFrame

IMPLEMENT_DYNCREATE(CModalityWorklistFrame, CFrameWnd)

CModalityWorklistFrame::CModalityWorklistFrame()
{
	m_bViewCreated = FALSE;
	m_pSearchV = NULL;
	m_pExamListV = NULL;

}

CModalityWorklistFrame::~CModalityWorklistFrame()
{
}


BEGIN_MESSAGE_MAP(CModalityWorklistFrame, CFrameWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CModalityWorklistFrame 메시지 처리기입니다.

BOOL CModalityWorklistFrame::ReCalSplitterWnd()
{

	return TRUE;
}



BOOL CModalityWorklistFrame::CallbackFunc(int nViewType, int nCommand)
{
	if (nViewType == SEARCH_VIEW)
	{
		switch (nCommand)
		{
		case UPDATE_EXAMLIST_VIEW:
			m_pExamListV->UpdateView();
			break;
		case UPDATE_MWL:
			m_pExamListV->UpdateViewMWL();
			break;
		case CAPTURE_SELECTED_MWL:
			m_pExamListV->CheckSelectedExam();
			break;
		default:
			break;
		}
	}
	return TRUE;
}

int CModalityWorklistFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


void CModalityWorklistFrame::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFrameWnd::OnPaint()을(를) 호출하지 마십시오.
}


void CModalityWorklistFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);

		int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0;

		nHeight1 = SearchView_Height_MWL;
		nHeight2 = rect.Height() - SearchView_Height_MWL;
		if (nHeight2 < 100) nHeight2 = 100;
		
		m_wndMainSplit.SetRowInfo(0, nHeight1, 40);
		m_wndMainSplit.SetRowInfo(1, nHeight2, 0);
		m_wndMainSplit.RecalcLayout();
		//	// 스크롤 크기를 뷰의 크기로 맞추어 줌.
	}
}


BOOL CModalityWorklistFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CreateWorklistSplitter(lpcs, pContext);

	return CFrameWnd::OnCreateClient(lpcs, pContext);
}

BOOL CModalityWorklistFrame::CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	m_wndMainSplit.CreateStatic(this, 2, 1, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);

	m_wndMainSplit.CreateView(0, 0, RUNTIME_CLASS(CSearchViewMWL), CSize(0, 0), pContext);
	//	m_wndMainSplit.SetScrollStyle();
	m_pSearchV = (CSearchViewMWL*)m_wndMainSplit.GetPane(0, 0);
	m_pSearchV->m_pWorklistFrame = this;
	//m_pSearchV->m_nSearchViewType = m_nWSType;

	m_wndMainSplit.CreateView(1, 0, RUNTIME_CLASS(CExamListViewMWL), CSize(0, 0), pContext);
	m_pExamListV = (CExamListViewMWL*)m_wndMainSplit.GetPane(1, 0);
	m_pExamListV->m_pWorklistFrame = this;



	CRect rect;
	GetClientRect(&rect);
	int nHeight1 = 0, nHeight2 = 0, nHeight3 = 0;
	nHeight1 = SearchView_Height_MWL;
	nHeight2 = rect.Height() - SearchView_Height_MWL;
	if (nHeight2 < 100) nHeight2 = 100;
	m_wndMainSplit.SetRowInfo(0, nHeight1, 40);
	m_wndMainSplit.SetRowInfo(1, nHeight2, 0);

	m_bViewCreated = TRUE;
	return TRUE;
}