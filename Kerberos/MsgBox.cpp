// MsgBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "MsgBox.h"


// CMsgBox

IMPLEMENT_DYNAMIC(CMsgBox, CWnd)

CMsgBox::CMsgBox()
{
	m_bChildCreated = FALSE;
	m_Caption = _T("");
}

CMsgBox::~CMsgBox()
{
}

CMsgBox::CMsgBox(CWnd* pParent)
{
	// Create a dummpy child window. It gets attached to this CWnd Object
	Create(NULL,
		L"{62BAB41D-B6BB-402C-89EF-5B86830DF68C}",
		WS_OVERLAPPED, CRect(0, 0, 0, 0),
		pParent,
		1000);
	m_bChildCreated = TRUE;
	m_Caption = _T("");
}

BEGIN_MESSAGE_MAP(CMsgBox, CWnd)
	ON_WM_TIMER()
	ON_WM_PAINT()
	ON_WM_CREATE()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CMsgBox 메시지 처리기입니다.


int CMsgBox::MessageBox(CString sMsg, CString sCaption, UINT nSleep,
	UINT nFlags, bool bAutoClose)
{
	// Save the caption, for finding this 
	// message box window later
	m_Caption = sCaption;

	// If auto close selected then, start the timer.
	if (bAutoClose)
		SetTimer(100, nSleep, NULL);

	// Show the message box
	return CWnd::MessageBox(sMsg, sCaption, nFlags);
}

// This method called only once
void CMsgBox::SetParent(CWnd* pParent)
{
	// Create a dummpy child window. It gets attached to this CWnd Object
	if (!m_bChildCreated)
	{
		Create(NULL,
			L"{62BAB41D-B6BB-402C-89EF-5B86830DF68C}",
			WS_OVERLAPPED, CRect(0, 0, 0, 0),
			pParent,
			1000);
		m_bChildCreated = TRUE;
	}
}

void CMsgBox::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	BOOL bRetVal = false;

	// Find the message box window
	CWnd* pWnd = FindWindow(NULL, m_Caption);
	if (pWnd != NULL)
	{
		// Send close command to the message box window
		::PostMessage(pWnd->m_hWnd, WM_CLOSE, 0, 0);
	}

	// Kill the timer
	KillTimer(100);
	CWnd::OnTimer(nIDEvent);
}


void CMsgBox::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.

}


int CMsgBox::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


void CMsgBox::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}
