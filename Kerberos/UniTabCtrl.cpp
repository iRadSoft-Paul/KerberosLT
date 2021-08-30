// UniTabCtrl.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniTabCtrl.h"
#include "definition.h"


// CUniTabCtrl

IMPLEMENT_DYNAMIC(CUniTabCtrl, CTabCtrl)

CUniTabCtrl::CUniTabCtrl()
{
	m_select_border_color = RGB(120, 120, 120);
	m_select_text_color = RGB(255, 255, 255);
	m_unselect_border_color = RGB(80, 80, 80);
	m_unselect_text_color = RGB(150, 150, 150);
	m_fFontHeight = 18;
	m_strFontName = L"Tahoma";
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CUniTabCtrl::~CUniTabCtrl()
{
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CUniTabCtrl, CTabCtrl)
	ON_WM_ERASEBKGND()
	ON_WM_DRAWITEM()
END_MESSAGE_MAP()



// CUniTabCtrl 메시지 처리기입니다.




BOOL CUniTabCtrl::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CRect rect;

	GetClientRect(&rect);

	CBrush myBrush(DEFAULT_BK_COL_LIGHT);    // dialog background color <- 요기 바꾸면 됨.

	COLORREF color_data = RGB(64, 128, 255);

	CBrush *pOld = pDC->SelectObject(&myBrush);

	BOOL bRes = pDC->PatBlt(0, 0, rect.Width(), rect.Height(), PATCOPY);

	pDC->SelectObject(pOld);    // restore old brush

	return bRes;                       // 	
	//return CTabCtrl::OnEraseBkgnd(pDC);
}

void CUniTabCtrl::OnDrawItem(int nIDCtl, LPDRAWITEMSTRUCT lpDrawItemStruct)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	
	CTabCtrl::OnDrawItem(nIDCtl, lpDrawItemStruct);
}


void CUniTabCtrl::DrawItem(LPDRAWITEMSTRUCT lpDrawItemStruct)
{

	// TODO:  지정된 항목을 그리는 코드를 추가합니다.
	COLORREF m_select_border_color = RGB(120, 120, 120);
	COLORREF m_select_text_color = RGB(255, 255, 255);
	COLORREF m_unselect_border_color = RGB(80, 80, 80);
	COLORREF m_unselect_text_color = RGB(150, 150, 150);

	int select_index = lpDrawItemStruct->itemID;

	if (select_index < 0) return;

	wchar_t tab_text[128] = { .0 };

	TC_ITEM data;
	data.mask = TCIF_TEXT | TCIF_IMAGE;
	data.pszText = tab_text;
	data.cchTextMax = 127; // 선택된 탭의 정보를 얻는다. 

	if (!GetItem(select_index, &data)) return;

	CDC *pDC = CDC::FromHandle(lpDrawItemStruct->hDC);
	CRect rect = lpDrawItemStruct->rcItem; // Tab이 그려진 테두리의 두께만큼 위치를 보정한다. 

	rect.top += ::GetSystemMetrics(SM_CYEDGE); 
	pDC->SetBkMode(TRANSPARENT); // 탭이 선택된 정보에 따라 배경색을 칠해준다. 

	if (select_index == GetCurSel())
		pDC->FillSolidRect(rect, m_select_border_color);
	else;
		pDC->FillSolidRect(rect, m_unselect_border_color); // 이미지를 출력한다. 

														   //CImageList *p_image_list = GetImageList(); 
														   //if (p_image_list != NULL && data.iImage >= 0) 
														   //{ 
														   //	rect.left += pDC->GetTextExtent(" ").cx; 
														   //	IMAGEINFO image_info; 
														   //	p_image_list->GetImageInfo(data.iImage, &image_info); 
														   //	CRect image_rect(image_info.rcImage); 
														   //	p_image_list->Draw(pDC, data.iImage, CPoint(rect.left, rect.top), ILD_TRANSPARENT); 
														   //	rect.left += image_rect.Width(); 
														   //} 
	
		//pDC->DrawEdge(rect, BDR_FL | BDR_SUNKENOUTER, BF_RECT);
	CFont *p_old_font = NULL;
	p_old_font = pDC->SelectObject(&m_Font);
	if (select_index == GetCurSel())
	{
		// 선택된 탭이라면... 
		pDC->SetTextColor(m_select_text_color);
		// 텍스트의 위치를 보정하여 선택된 느낌이 강조되도록 만든다. 
		rect.top -= ::GetSystemMetrics(SM_CYEDGE);
		pDC->DrawText(tab_text, rect, DT_SINGLELINE | DT_VCENTER | DT_CENTER);
	}
	else {
		// 선택되지 않은 탭이라면... 
		pDC->SetTextColor(m_unselect_text_color);
		pDC->DrawText(tab_text, rect, DT_SINGLELINE | DT_BOTTOM | DT_CENTER);
	}
	pDC->SelectObject(p_old_font);
}
