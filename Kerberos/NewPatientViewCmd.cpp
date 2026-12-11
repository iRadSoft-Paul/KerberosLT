// NewPatientViewCmd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "NewPatientViewCmd.h"
#include "NewPatientFrame.h"
#include "NewPatientView.h"
#include "definition.h"

// CNewPatientViewCmd

IMPLEMENT_DYNCREATE(CNewPatientViewCmd, CFormView)

CNewPatientViewCmd::CNewPatientViewCmd()
	: CFormView(IDD_NEWPATIENT_CMD)
{
	m_pNewPatientFrame = NULL;
	m_bInitialized = FALSE;
}

CNewPatientViewCmd::~CNewPatientViewCmd()
{
	m_vRectBtn.clear();
}

void CNewPatientViewCmd::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CAPTURE, m_btnCapture);
	DDX_Control(pDX, IDC_BTN_CLEAR, m_btnClear);
	DDX_Control(pDX, IDC_BTN_EMERGENCY, m_btnEmergency);
}

BEGIN_MESSAGE_MAP(CNewPatientViewCmd, CFormView)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_BN_CLICKED(IDC_BTN_CAPTURE, &CNewPatientViewCmd::OnBtnCapture)
	ON_BN_CLICKED(IDC_BTN_CLEAR, &CNewPatientViewCmd::OnBtnClear)
	ON_BN_CLICKED(IDC_BTN_EMERGENCY, &CNewPatientViewCmd::OnBtnEmergency)
END_MESSAGE_MAP()


// CNewPatientViewCmd 진단입니다.

#ifdef _DEBUG
void CNewPatientViewCmd::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CNewPatientViewCmd::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CNewPatientViewCmd 메시지 처리기입니다.


void CNewPatientViewCmd::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	m_FontBtn.CreateFont(16, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	
	m_btnCapture.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCapture.SetFont(&m_FontBtn);
	m_btnCapture.SetWorklistIcon(IDI_WORKLIST_CAPTURE, L"Prepare capture for the new patient");
	m_btnClear.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnClear.SetFont(&m_FontBtn);
	m_btnEmergency.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnEmergency.SetFont(&m_FontBtn);
	m_btnEmergency.SetWorklistIcon(IDI_WORKLIST_EMERGENCY, L"Prepare an emergency exam");

	m_bInitialized = TRUE;
}


HBRUSH CNewPatientViewCmd::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CNewPatientViewCmd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.

	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
}


void CNewPatientViewCmd::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CalBtnRect();
		m_btnCapture.MoveWindow(m_vRectBtn[0]);
		m_btnClear.MoveWindow(m_vRectBtn[1]);
		m_btnEmergency.MoveWindow(m_vRectBtn[2]);
	}
}

void CNewPatientViewCmd::CalBtnRect()
{
	CRect rtClient, rtBtn;
	GetClientRect(rtClient);

	m_vRectBtn.clear();
	for (int i = 0; i < num_btn; i++)
	{
		rtBtn.SetRect(rtClient.left + gap_btn, rtClient.top + gap_btn * (i + 1) + (height_btn*i), rtClient.left + rtClient.Width() - gap_btn, rtClient.top + gap_btn * (i + 1) + (height_btn*(i + 1)));
		m_vRectBtn.push_back(rtBtn);
	}
}

void CNewPatientViewCmd::OnBtnCapture()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_pNewPatientFrame != NULL)
	{
		if (m_pNewPatientFrame->m_pNewPatientView != NULL)
		{
			m_pNewPatientFrame->m_pNewPatientView->PrepareCapture();
		}
	}
}

void CNewPatientViewCmd::OnBtnClear()
{		
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_pNewPatientFrame != NULL)
	{
		if (m_pNewPatientFrame->m_pNewPatientView != NULL)
		{
			m_pNewPatientFrame->m_pNewPatientView->ClearAllInput();
		}
	}
}

void CNewPatientViewCmd::OnBtnEmergency()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_pNewPatientFrame != NULL)
	{
		if (m_pNewPatientFrame->m_pNewPatientView != NULL)
		{
			m_pNewPatientFrame->m_pNewPatientView->Emergency();
		}
	}
}
