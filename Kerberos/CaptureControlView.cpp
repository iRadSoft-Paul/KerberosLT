// CaptureControlView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureControlView.h"
#include "definition.h"

// CCaptureControlView

IMPLEMENT_DYNCREATE(CCaptureControlView, CFormView)

CCaptureControlView::CCaptureControlView()
	: CFormView(IDD_CAPTURE_CONTROL_FRAME)
{
	m_bkCol = DEFAULT_BK_COL;
	m_outLineCol = DEFAULT_BK_COL;
	m_nOutline = 1;
	m_fKV = 0.0, m_fMA = 0.0, m_fMS = 0.0, m_fMAS = 0.0;
	m_fFontHeight = 30;
	//m_nSelectedIndex = 0;
}

CCaptureControlView::~CCaptureControlView()
{
	m_FontDigit.DeleteObject();
	m_FontUnit.DeleteObject();
}

void CCaptureControlView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_KV, m_edKV);
	DDX_Control(pDX, IDC_ED_MA, m_edMA);
	DDX_Control(pDX, IDC_ED_MAS, m_edMAS);
	DDX_Control(pDX, IDC_ED_MS, m_edMS);
	DDX_Control(pDX, IDC_SP_KV, m_spKV);
	DDX_Control(pDX, IDC_SP_MA, m_spMA);
	DDX_Control(pDX, IDC_SP_MAS, m_spMAS);
	DDX_Control(pDX, IDC_SP_MS, m_spMS);
	DDX_Control(pDX, IDC_ST_KV, m_stKV);
	DDX_Control(pDX, IDC_ST_MA, m_stMA);
	DDX_Control(pDX, IDC_ST_MAS, m_stMAS);
	DDX_Control(pDX, IDC_ST_MS, m_stMS);
	DDX_Control(pDX, IDC_BTN_READY, m_btnReady);
	DDX_Control(pDX, IDC_BTN_SHOT, m_btnShot);
}

BEGIN_MESSAGE_MAP(CCaptureControlView, CFormView)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_KV, &CCaptureControlView::OnDeltaposSpKv)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_MA, &CCaptureControlView::OnDeltaposSpMa)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_MAS, &CCaptureControlView::OnDeltaposSpMas)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_MS, &CCaptureControlView::OnDeltaposSpMs)
END_MESSAGE_MAP()


// CCaptureControlView 진단입니다.

#ifdef _DEBUG
void CCaptureControlView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCaptureControlView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCaptureControlView 메시지 처리기입니다.


HBRUSH CCaptureControlView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	//if (pWnd->GetDlgCtrlID() == m_edSearchType1.GetDlgCtrlID())
	//{
	//	pDC->SetTextColor(DEFAULT_WHITE);
	//	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
	//}
	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
		default:
			break;
	}
	return hbr;
}


void CCaptureControlView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CSize scrollSize(0, 0);
	SetScrollSizes(MM_TEXT, scrollSize);

	m_FontDigit.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_FontUnit.CreateFont(m_fFontHeight-10, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_edKV.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_edMA.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_edMAS.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_edMS.SetTheme(xtpControlThemeVisualStudio2012Dark);;

	m_spKV.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_spMA.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_spMAS.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_spMS.SetTheme(xtpControlThemeVisualStudio2012Dark);
	
	m_btnReady.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnShot.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnReady.SetFont(&m_FontUnit);
	m_btnShot.SetFont(&m_FontUnit);

	CRect rt;
	m_btnReady.GetClientRect(&rt);
	m_btnShot.GetClientRect(&rt);
	m_edKV.SetFont(&m_FontDigit);
	m_edMA.SetFont(&m_FontDigit);
	m_edMAS.SetFont(&m_FontDigit);
	m_edMS.SetFont(&m_FontDigit);

	m_strKV.Format(L"%d", m_fKV);
	m_strmA.Format(L"%d", m_fMA);
	m_strmAs.Format(L"%d", m_fMAS);
	m_strms.Format(L"%d", m_fMS);

	//CRect rt;
	//m_edKV.GetRect(&rt);
	//rt.left += 5;
	//rt.top += 10;
	//rt.right -= 5;
	//rt.bottom += 10;
	//m_edKV.SetRect(&rt);
	//m_edMA.SetRect(&rt);
	

	m_edKV.SetWindowTextW(m_strKV);
	m_edMA.SetWindowTextW(m_strmA);
	m_edMAS.SetWindowTextW(m_strmAs);
	m_edMS.SetWindowTextW(m_strms);

	m_stKV.SetFont(&m_FontUnit);
	m_stMA.SetFont(&m_FontUnit);
	m_stMS.SetFont(&m_FontUnit);
	m_stMAS.SetFont(&m_FontUnit);

	Invalidate();
}


void CCaptureControlView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
}

void CCaptureControlView::DrawBasicWnd(CPaintDC* pDC)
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
	//pDC->Rectangle(&m_rtProcedureStepsOutline);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}

void CCaptureControlView::OnDeltaposSpKv(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}


void CCaptureControlView::OnDeltaposSpMa(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}


void CCaptureControlView::OnDeltaposSpMas(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}


void CCaptureControlView::OnDeltaposSpMs(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}
