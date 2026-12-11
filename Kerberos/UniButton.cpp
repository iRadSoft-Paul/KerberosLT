// UniButton.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniButton.h"
#include "UniDataBox.h"

// CUniButton

IMPLEMENT_DYNAMIC(CUniButton, CWnd)

CUniButton::CUniButton()
{
	m_nBtnID = -1;
	m_nMode = 0;
	m_bHover = FALSE;
	m_bkCol = DEFAULT_BK_COL;
	m_actCol = RGB(200, 200, 200);
	m_bkTextCol = RGB(100, 100, 100);
	m_outLineCol = DEFAULT_TAB_OUTLINE_COL;
	m_FontCol = DEFAULT_TAB_OUTLINE_COL;
	m_FontColAct = DEFAULT_TAB_OUTLINE_COL;
	m_strFontName = L"Arial";

	m_fFontHeight = 25.0;
	m_nCurStep = -1;
	m_nOutline = 1;
}

CUniButton::~CUniButton()
{
	m_Font.DeleteObject();
	m_strText.RemoveAll();
}


BEGIN_MESSAGE_MAP(CUniButton, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEHOVER()
	ON_WM_MOUSELEAVE()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()



// CUniButton 메시지 처리기입니다.

int CUniButton::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	SetFont(&m_Font);
	return 0;
}

void CUniButton::AddStep(CString strStepName)
{
	m_strText.Add(strStepName);
}


void CUniButton::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniButtonEvent* pPack = new CUniButtonEvent;
	pPack->m_pParentWnd = this->GetParent();
	if (m_nMode == 0) // Just Click
	{
		pPack->m_nStep = 0;
		pPack->m_strBtnName = m_strText.GetAt(0);
	}
	else if (m_nMode == 1) // Keep Status when click
	{
		m_nCurStep += 1;
		int nCount = m_strText.GetCount();
		if (nCount == m_nCurStep)
		{
			m_nCurStep = -1;
			pPack->m_bReset = TRUE;
			m_bkCol = m_oribkCol;
		}
		else
		{
			pPack->m_nStep = m_nCurStep;
			pPack->m_bReset = FALSE;
		}

		if (m_nCurStep < nCount)
		{
			if (m_nCurStep > -1)
				pPack->m_strBtnName = m_strText.GetAt(m_nCurStep);
			else
				pPack->m_strBtnName = m_strText.GetAt(0);
		}
		if (m_nCurStep > -1)
		{
			m_bkCol = m_oriactCol; // Highlighted
		}
	}

	m_pUniBtnNotify(m_nBtnID, (void*)pPack);
	CWnd::OnLButtonDown(nFlags, point);
}

void CUniButton::SetCurStep(int nStep)
{
	if (m_nMode == 1) // 
	{
		int nCount = m_strText.GetCount();

		m_nCurStep = (nStep - 1); // becasue 0 Index mean full search option.

		if (m_nCurStep < nCount)
		{
			if (m_nCurStep > -1)
			{
				m_bkCol = m_oriactCol; // Highlighted
			}
			else
			{
				m_bkCol = m_oribkCol;
			}
		}
		Invalidate();
	}
}

void CUniButton::ResetStep()
{
	m_nCurStep = -1;
	//pPack->m_bReset = TRUE;
	m_bkCol = m_oribkCol;
}

void CUniButton::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonUp(nFlags, point);
}


void CUniButton::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	Tme.cbSize = sizeof(TRACKMOUSEEVENT);
	Tme.dwFlags = TME_HOVER | TME_LEAVE;                // 마우스가 작업 영역에 들어 왔는지 확인
	Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
	Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
	TrackMouseEvent(&Tme);

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(0);
	SetCursor(LoadCursor(NULL, IDC_ARROW));

	CWnd::OnMouseMove(nFlags, point);
}


void CUniButton::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bHover = TRUE;
	Invalidate(FALSE);
	CWnd::OnMouseHover(nFlags, point);
}


void CUniButton::OnMouseLeave()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	m_bHover = FALSE;
	Invalidate(FALSE);

	CWnd::OnMouseLeave();
}


void CUniButton::SetIcon(UINT resourceId)
{
	m_icon = static_cast<HICON>(::LoadImage(AfxGetResourceHandle(), MAKEINTRESOURCE(resourceId),
		IMAGE_ICON, IconSize, IconSize, LR_SHARED));
	Invalidate(FALSE);
}

void CUniButton::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	COLORREF textCol;
	CFont* poldfont = NULL;

	if (m_nMode == 0)
	{
		CPen		pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL, brushTitle;
		pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
		if (m_bHover == TRUE)
		{
			brush.CreateSolidBrush(m_actCol);
			dc.SetBkColor(m_actCol);
			textCol = m_FontColAct;
		}
		else
		{
			brush.CreateSolidBrush(m_bkCol);
			dc.SetBkColor(m_bkCol);
			textCol = m_FontCol;
		}
		poldpen = dc.SelectObject(&pen);
		poldbrush = dc.SelectObject(&brush);
		dc.Rectangle(&rt);
		dc.SelectObject(poldbrush);
		dc.SelectObject(poldpen);

		const CString& label = m_strText.GetAt(0);
		dc.SetTextColor(textCol);
		poldfont = dc.SelectObject(&m_Font);
		UINT textStyle = DT_CENTER | DT_VCENTER | DT_SINGLELINE;
		const int gap = 5;
		const int padding = 4;
		if (m_icon != NULL && rt.Width() > IconSize + gap + 2 * padding && rt.Height() >= IconSize)
		{
			const int labelWidth = min(dc.GetTextExtent(label).cx, rt.Width() - IconSize - gap - 2 * padding);
			const int left = rt.left + (rt.Width() - IconSize - gap - labelWidth) / 2;
			::DrawIconEx(dc.GetSafeHdc(), left, rt.CenterPoint().y - IconSize / 2,
				m_icon, IconSize, IconSize, 0, NULL, DI_NORMAL);
			rt.left = left + IconSize + gap;
			rt.right = rt.left + labelWidth;
			textStyle |= DT_END_ELLIPSIS;
		}
		dc.DrawText(label, rt, textStyle);
		dc.SelectObject(poldfont);
	}
	else if (m_nMode == 1)
	{
		CPen		pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL, brushTitle;
		pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
		if (m_bHover == TRUE)
		{
			brush.CreateSolidBrush(m_actCol);
			dc.SetBkColor(m_actCol);
			textCol = m_FontColAct;
		}
		else
		{
			brush.CreateSolidBrush(m_bkCol);
			dc.SetBkColor(m_bkCol);
			textCol = m_FontCol;
		}
		poldpen = dc.SelectObject(&pen);
		poldbrush = dc.SelectObject(&brush);
		dc.Rectangle(&rt);
		dc.SelectObject(poldbrush);
		dc.SelectObject(poldpen);
		CString strText;
		if (m_nCurStep < m_strText.GetCount())
		{
			if (m_nCurStep < 0)
			{
				strText = m_strText.GetAt(0);
			}
			else
				strText = m_strText.GetAt(m_nCurStep);
		}
		dc.SetTextColor(textCol);
		poldfont = dc.SelectObject(&m_Font);
		dc.DrawText(strText, rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		dc.SelectObject(poldfont);
	}
}


void CUniButton::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


CUniButtonFactory::CUniButtonFactory()
{
	m_nBtnIndex = 0;
	m_pParentWnd = NULL;
	m_pUniBtnNotify = NULL;
}

CUniButtonFactory::~CUniButtonFactory()
{
}

void CUniButtonFactory::SetParentWnd(CWnd* pParent)
{
	m_pParentWnd = pParent;
}

void CUniButtonFactory::RegisterEventHandler(int(*UniBtnNotify)(int nBtnID, void* pBtnPack))
{
	m_pUniBtnNotify = UniBtnNotify;
}

CWnd* CUniButtonFactory::CreateBtn(int nMode, CRect rtBtn, CString strText, CString strFontName, float fFontHeight, 
	COLORREF fontCol, COLORREF fontColAct, COLORREF bkCol, COLORREF actCol, COLORREF outCol, int nOutline)
{
	if (m_pParentWnd != NULL && m_pUniBtnNotify != NULL)
	{
		CUniButton* pBtn = new CUniButton;
		pBtn->m_nBtnID = m_nBtnIndex++;
		pBtn->m_nMode = nMode;
		pBtn->m_pUniBtnNotify = m_pUniBtnNotify;
		//strText.IsEmpty() ? pBtn->m_strText = L"" : pBtn->m_strText = strText;
		if (strText.GetLength() > 0) pBtn->AddStep(strText);
		strFontName.IsEmpty() ? pBtn->m_strFontName = L"Arial" : pBtn->m_strFontName = strFontName;
		pBtn->m_bkCol = bkCol;
		pBtn->m_oribkCol = bkCol;
		pBtn->m_actCol = actCol;
		pBtn->m_oriactCol = actCol;
		pBtn->m_FontCol = fontCol;
		pBtn->m_outLineCol = outCol;
		pBtn->m_nOutline = nOutline;
		pBtn->m_FontColAct = fontColAct;
		pBtn->m_fFontHeight = fFontHeight;
		pBtn->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), m_pParentWnd, pBtn->m_nBtnID, NULL);
		pBtn->MoveWindow(rtBtn);
		return pBtn;
	}
}

void CUniButtonFactory::ClearBtnIndex()
{
	m_nBtnIndex = 0;
}