// WorklistTabWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "WorklistTabWnd.h"


// CWorklistTabWnd

IMPLEMENT_DYNAMIC(CWorklistTabWnd, CWnd)

CWorklistTabWnd::CWorklistTabWnd()
{

}

CWorklistTabWnd::~CWorklistTabWnd()
{
}


BEGIN_MESSAGE_MAP(CWorklistTabWnd, CWnd)
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CWorklistTabWnd 메시지 처리기입니다.




void CWorklistTabWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CUniTabWnd::OnPaint()을(를) 호출하지 마십시오.
}
