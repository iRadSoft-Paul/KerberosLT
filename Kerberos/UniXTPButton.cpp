// UniXTPButton.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniXTPButton.h"


// CUniXTPButton

IMPLEMENT_DYNAMIC(CUniXTPButton, CButton)

CUniXTPButton::CUniXTPButton()
{

}

CUniXTPButton::~CUniXTPButton()
{
}

BEGIN_MESSAGE_MAP(CUniXTPButton, CButton)
	ON_WM_CREATE()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()

// CUniXTPButton 메시지 처리기입니다.

int CUniXTPButton::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CButton::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}

void CUniXTPButton::SetTextColor(BOOL bSet, COLORREF clrText)
{
	m_bSetTextColor = bSet;
	m_clrText = clrText;
}

void CUniXTPButton::SetBkColor(BOOL bSet, COLORREF clrBk)
{
	m_bSetBkColor = bSet;
	m_clrBk = clrBk;
}

HBRUSH CUniXTPButton::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CButton::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	//CRect rect;

	//
	//if (pWnd->GetDlgCtrlID() == m_edSearchType1.GetDlgCtrlID())
	//{
	////if (nCtlColor == CTLCOLOR_STATIC)
	//{
	//	pDC->SetBkMode(TRANSPARENT);      // 배경투명

	//	if (m_bSetTextColor == TRUE)
	//	{
	//		pDC->SetTextColor(m_clrText);  // 글자 색
	//	}

	//	if (m_bSetBkColor == TRUE)
	//	{
	//		pDC->SetBkColor(m_clrBk);  // 배경 색
	//	}
	//	return (HBRUSH)::GetStockObject(NULL_BRUSH);
	//}
	return hbr;
}
