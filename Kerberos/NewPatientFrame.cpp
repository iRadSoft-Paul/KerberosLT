// NewPatientFrame.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "NewPatientFrame.h"
#include "NewPatientView.h"
#include "NewPatientViewCmd.h"
// CNewPatientFrame

IMPLEMENT_DYNCREATE(CNewPatientFrame, CFrameWnd)

CNewPatientFrame::CNewPatientFrame()
{
	m_pNewPatientView = NULL;
	m_pNewPatientViewCmd = NULL;
	m_bViewCreated = FALSE;
}

CNewPatientFrame::~CNewPatientFrame()
{
}


BEGIN_MESSAGE_MAP(CNewPatientFrame, CFrameWnd)
	ON_WM_SIZE()
	ON_WM_CREATE()
END_MESSAGE_MAP()


// CNewPatientFrame 메시지 처리기입니다.


BOOL CNewPatientFrame::OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	m_wndMainSplit.CreateStatic(this, 1, 2, WS_CHILD | WS_VISIBLE); 

	m_wndMainSplit.CreateView(0, 0, RUNTIME_CLASS(CNewPatientView), CSize(0, 0), pContext);
	m_pNewPatientView = (CNewPatientView*)m_wndMainSplit.GetPane(0, 0);
	m_pNewPatientView->m_pNewPatientFrame = this;

	m_wndMainSplit.CreateView(0, 1, RUNTIME_CLASS(CNewPatientViewCmd), CSize(0, 0), pContext);
	m_pNewPatientViewCmd = (CNewPatientViewCmd*)m_wndMainSplit.GetPane(0, 1);
	m_pNewPatientViewCmd->m_pNewPatientFrame = this;

	
		 
	return CFrameWnd::OnCreateClient(lpcs, pContext);
}


void CNewPatientFrame::OnSize(UINT nType, int cx, int cy)
{
	CFrameWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bViewCreated)
	{
		CRect rect;
		GetClientRect(&rect);

		m_wndMainSplit.SetRowInfo(0, rect.Height(), 300);

		int nWidth = rect.Width() - 150;
		if (nWidth <= 0) nWidth = 0;
		m_wndMainSplit.SetColumnInfo(0, nWidth, 500);
		m_wndMainSplit.SetColumnInfo(1, 150, 100);

		m_wndMainSplit.RecalcLayout();	// 스크롤 크기를 뷰의 크기로 맞추어 줌.
	}
}

BOOL CNewPatientFrame::CallbackFunc(int nViewType, int nCommand)
{
	//if (nViewType == SEARCH_VIEW)
	{
		switch (nCommand)
		{
		//case UPDATE_EXAMLIST_VIEW:
		///	m_pExamListV->UpdateView();
			break;
		default:
			break;
		}
	}
	return TRUE;
}

int CNewPatientFrame::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFrameWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_bViewCreated = TRUE;
	return 0;
}
