// CaptureParentWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureParentWnd.h"
#include "definition.h"

// CCaptureParentWnd

IMPLEMENT_DYNAMIC(CCaptureParentWnd, CWnd)

CCaptureParentWnd::CCaptureParentWnd()
{
	m_nOutline = 1;
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;
}

CCaptureParentWnd::~CCaptureParentWnd()
{
}


BEGIN_MESSAGE_MAP(CCaptureParentWnd, CWnd)
END_MESSAGE_MAP()



// CCaptureParentWnd 메시지 처리기입니다.
void CCaptureParentWnd::DrawBasicWnd(CPaintDC* pDC)
{
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	pDC->SetBkColor(m_bkCol);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rt);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}

