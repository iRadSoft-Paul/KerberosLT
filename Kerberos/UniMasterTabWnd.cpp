// UniMasterTabWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniMasterTabWnd.h"
#include "definition.h"

// CUniMasterTabWnd

IMPLEMENT_DYNAMIC(CUniMasterTabWnd, CWnd)

CUniMasterTabWnd::CUniMasterTabWnd()
{
	m_nCreateIndex = 0;
}

CUniMasterTabWnd::~CUniMasterTabWnd()
{

}


BEGIN_MESSAGE_MAP(CUniMasterTabWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CUniMasterTabWnd 메시지 처리기입니다.




int CUniMasterTabWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


void CUniMasterTabWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CUniMasterTabWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(m_bkColor);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
}


void CUniMasterTabWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

//BOOL CUniMasterTabWnd::SetCreateIndex(int nIndex)
//{
//	if (nIndex > -1)
//	{
//		m_nCreateIndex = nIndex;
//		return TRUE;
//	}
//	return FALSE;
//}
//
//BOOL CUniMasterTabWnd::SetWorklistType(CString strWorklistType)
//{
//	if (strWorklistType.IsEmpty())
//	{
//		return FALSE;
//	}
//	m_strWorklistType = strWorklistType;
//	return TRUE;
//}