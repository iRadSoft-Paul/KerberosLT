// UniEdit.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniEdit.h"
#include "definition.h"
#include "SearchView.h"
#include "SearchViewMWL.h"
#include "SearchViewEdit.h"
#include "NewPatientView.h"
// CUniEdit

IMPLEMENT_DYNAMIC(CUniEdit, CXTPEdit)

CUniEdit::CUniEdit()
{
	m_nType = 0;
	m_nEditType = 0;
	m_pParentWnd = NULL;
}

CUniEdit::~CUniEdit()
{
}


BEGIN_MESSAGE_MAP(CUniEdit, CXTPEdit)
	ON_WM_PAINT()
	ON_WM_KEYDOWN()
	ON_WM_CREATE()
END_MESSAGE_MAP()



// CUniEdit 메시지 처리기입니다.




void CUniEdit::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CEdit::OnPaint()을(를) 호출하지 마십시오.
/*	CRect rt;
	GetClientRect(rt);
	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	pen.CreateStockObject(NULL_PEN);

	brush.CreateSolidBrush(m_bkCol);
	dc.SetBkColor(m_bkCol);
	m_FontCol;

	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);

	dc.SetTextColor(m_FontCol);
	*/
}


void CUniEdit::OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CEdit::OnKeyDown(nChar, nRepCnt, nFlags);
}


int CUniEdit::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CEdit::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


BOOL CUniEdit::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE)
		{

		}
		if (pMsg->wParam == VK_RETURN)
		{
			if (m_nEditType == 1)
			{
				if (m_pParentWnd != NULL)
				{
					if(m_nType == 0)
						((CSearchView*)m_pParentWnd)->OnBtnSearch();
					if(m_nType == 1)
						((CSearchViewMWL*)m_pParentWnd)->OnBtnSearch();
					if(m_nType == 2)
						((CSearchViewEdit*)m_pParentWnd)->OnBtnSearch();
					if(m_nType == 3)
						((CNewPatientView*)m_pParentWnd)->OnBtnSearch();
				}
			}
		}
	}
	return CEdit::PreTranslateMessage(pMsg);
}
