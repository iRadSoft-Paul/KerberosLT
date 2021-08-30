// FavoriteToolbar.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "FavoriteToolbar.h"
#include "definition.h"


// CFavoriteToolbar

IMPLEMENT_DYNAMIC(CFavoriteToolbar, CWnd)

CFavoriteToolbar::CFavoriteToolbar()
{

}

CFavoriteToolbar::~CFavoriteToolbar()
{
}


BEGIN_MESSAGE_MAP(CFavoriteToolbar, CWnd)
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()



// CFavoriteToolbar 메시지 처리기입니다.




int CFavoriteToolbar::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


void CFavoriteToolbar::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(&rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	CPen pen, *poldpen = NULL;
	pen.CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	poldpen = dc.SelectObject(&pen);
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CFavoriteToolbar::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CFavoriteToolbar::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	AfxMessageBox(L"FavoriteTool");
	CWnd::OnLButtonDown(nFlags, point);
}
