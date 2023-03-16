// CaptureProcessView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureProcessView.h"
#include "UniDataBox.h"
#include "UniFBManager.h"
#include "UserProfile.h"
#include "definition.h"
#include "study.h"
#include "series.h"
#include "StudyWnd.h"
// CCaptureProcessView

IMPLEMENT_DYNCREATE(CCaptureProcessView, CFormView)

CCaptureProcessView::CCaptureProcessView()
	: CFormView(IDD_CAPTUREPROCESSVIEW)
{
	m_pProcessFrame = NULL;
	m_bInitialized = FALSE;
	m_bkCol = DEFAULT_BK_COL;
	m_outLineCol = DEFAULT_WHITE;
	m_nOutline = 1;
	m_nSelectedIndex = 0;
	m_pStudy = NULL;
}

CCaptureProcessView::~CCaptureProcessView()
{
	m_lcProcedureSteps.ResetContent();
	m_FontButton.DeleteObject();
	m_FontList.DeleteObject();
}

void CCaptureProcessView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_CAP_UP, m_btnCapUp);
	DDX_Control(pDX, IDC_BTN_CAP_DOWN, m_btnCapDown);
	DDX_Control(pDX, IDC_BTN_CAP_ADD, m_btnCapAdd);
	DDX_Control(pDX, IDC_BTN_CAP_DEL, m_btnCapDel);
	DDX_Control(pDX, IDC_CAPTURE_PROCESS, m_lcProcedureSteps);
}

BEGIN_MESSAGE_MAP(CCaptureProcessView, CFormView)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_NOTIFY(NM_CLICK, IDC_CAPTURE_PROCESS, OnReportItemClick)
	//ON_NOTIFY(NM_KEYDOWN, IDC_LC_SPC_NP, OnReportKeyDownSPC)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_CAPTURE_PROCESS, OnReportDrop)
	ON_WM_TIMER()

	ON_BN_CLICKED(IDC_BTN_READY, &CCaptureProcessView::OnBtnReady)
END_MESSAGE_MAP()


// CCaptureProcessView 진단입니다.

#ifdef _DEBUG
void CCaptureProcessView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCaptureProcessView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCaptureProcessView 메시지 처리기입니다.


int CCaptureProcessView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_lcProcedureSteps.GetPaintManager()->m_clrSelectedRow = RGB(255,0,0);
	m_lcProcedureSteps.GetPaintManager()->m_clrSelectedRowText = DEFAULT_WHITE;

	return 0;
}


void CCaptureProcessView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	AfxMessageBox(L"CaptureProcessView");
	CFormView::OnLButtonDown(nFlags, point);
}


void CCaptureProcessView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
}
// CCaptureParentWnd 메시지 처리기입니다.
void CCaptureProcessView::DrawBasicWnd(CPaintDC* pDC)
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
	pDC->Rectangle(&m_rtProcedureStepsOutline);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}


void CCaptureProcessView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CalRect();
		m_lcProcedureSteps.MoveWindow(m_rtProcedureSteps);
		m_btnCapUp.MoveWindow(m_rtUp);
		m_btnCapDown.MoveWindow(m_rtDown);
		m_btnCapAdd.MoveWindow(m_rtAdd);
		m_btnCapDel.MoveWindow(m_rtDel);
	}
}


void CCaptureProcessView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	m_FontButton.CreateFont(18, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	m_FontList.CreateFont(25, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	
	m_FontList.GetLogFont(&m_lFontList);

	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(1, L"Procedure Steps", 250));
	m_lcProcedureSteps.EditOnClick(FALSE);
	m_lcProcedureSteps.EditOnDoubleClick(TRUE);
	m_lcProcedureSteps.EnableDragDrop(_T("Proceduresteps"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	m_lcProcedureSteps.SelectionEnable(TRUE);

	m_lcProcedureSteps.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_lcProcedureSteps.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcProcedureSteps.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcProcedureSteps.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcProcedureSteps.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcProcedureSteps.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcProcedureSteps.GetPaintManager()->SetCaptionFont(m_lFontList);


	m_btnCapUp.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCapDown.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCapAdd.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCapDel.SetTheme(xtpControlThemeVisualStudio2012Dark);

	CalRect();
	m_lcProcedureSteps.MoveWindow(m_rtProcedureSteps);
	m_lcProcedureSteps.MoveWindow(m_rtProcedureSteps);
	m_btnCapUp.MoveWindow(m_rtUp);
	m_btnCapDown.MoveWindow(m_rtDown);
	m_btnCapAdd.MoveWindow(m_rtAdd);
	m_btnCapDel.MoveWindow(m_rtDel);

	m_bInitialized = TRUE;
}


void CCaptureProcessView::OnReportDrop(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	//m_nSelectedList = ps_type::PROCEDURESTEP;


	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;
}


void CCaptureProcessView::OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	//m_nSelectedList = ps_type::BODYPART;


	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();
	m_nSelectedIndex = nSelectIndex;
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	__int64 nKey = 0;
	pRows = m_lcProcedureSteps.GetRows();
	pRow = pRows->GetAt(m_nSelectedIndex);
	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
	strKey = pItem->GetValue();
	nKey = _tstoi64(strKey);



}

void CCaptureProcessView::UpdateView()
{

}

void CCaptureProcessView::CalRect()
{
	CRect rtClient;
	GetClientRect(rtClient);
	m_rtProcedureSteps.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.top + nCaptureProcessHeight);
	m_rtProcedureStepsOutline = m_rtProcedureSteps;
	m_rtProcedureStepsOutline.DeflateRect(2, 2, 2, 2);
	m_rtProcedureSteps.DeflateRect(4, 4, 4, 4);

	int nWidth = rtClient.Width() / 4;
	int nPosVertical = nCaptureProcessHeight;
	m_rtUp.SetRect(rtClient.left, rtClient.top + nPosVertical, rtClient.left + (nWidth * 1), rtClient.top + nPosVertical + nBtnHeight);
	m_rtDown.SetRect(rtClient.left + (nWidth * 1), rtClient.top + nPosVertical, rtClient.left + (nWidth * 2), rtClient.top + nPosVertical + nBtnHeight);
	m_rtAdd.SetRect(rtClient.left + (nWidth * 2), rtClient.top + nPosVertical, rtClient.left + (nWidth * 3), rtClient.top + nPosVertical + nBtnHeight);
	m_rtDel.SetRect(rtClient.left + (nWidth * 3), rtClient.top + nPosVertical, rtClient.left + (nWidth * 4), rtClient.top + nPosVertical + nBtnHeight);
	m_rtUp.DeflateRect(2, 2, 2, 2);
	m_rtDown.DeflateRect(2, 2, 2, 2);
	m_rtAdd.DeflateRect(2, 2, 2, 2);
	m_rtDel.DeflateRect(2, 2, 2, 2);
}

BOOL CCaptureProcessView::SetStudy(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		m_pStudy = pStudy;
		CXTPReportRow* pSelectedRow = NULL;
		int nSeries = m_pStudy->GetSeriesNum();
		m_lcProcedureSteps.ResetContent();
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);

			CXTPReportRecord *pRecord = m_lcProcedureSteps.AddRecord(new CXTPReportRecord());
			CString strSeriesKey;
			strSeriesKey.Format(L"%ld", pSeries->m_SeriesContent.m_nSeriesKey);
			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strSeriesKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(pSeries->m_SeriesContent.m_strSeriesDesc);
			if (pSeries->GetCurImageReceive() == TRUE)
			{
				//pItemContent->SetBackgroundColor(DEFAULT_BK_SELECT);
				//pItemContent->SetTextColor(DEFAULT_WHITE);
			}
			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
			if (pSeries->m_bCurImageReceive == TRUE)
			{
				pRecord->SetSelected(TRUE);
				CXTPReportRows* pRows = m_lcProcedureSteps.GetRows();
				pSelectedRow = pRows->GetAt(i);
			}
		}
		//m_lcProcedureSteps.SetFocusedRow(pSelectedRow, TRUE);
		m_lcProcedureSteps.Populate();
		m_lcProcedureSteps.SetFocusedRow(pSelectedRow, TRUE);
		SetTimer(100, 500, 0);
	}
	else
	{
		// Clear
		m_pStudy = NULL;
		m_lcProcedureSteps.ResetContent();
		m_lcProcedureSteps.Populate();
	}
	return TRUE;
}

BOOL CCaptureProcessView::SetStudyWnd(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd != NULL)
	{
		m_pStudyWnd = pStudyWnd;
		return TRUE;
	}
	return FALSE;
	
}

BOOL CCaptureProcessView::SetCurProcedure(CSeries* pCurSeries)
{
	if (pCurSeries != NULL)
	{
	
		int nSeries = m_pStudy->GetSeriesNum();
		m_lcProcedureSteps.ResetContent();
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);

			CXTPReportRecord *pRecord = m_lcProcedureSteps.AddRecord(new CXTPReportRecord());
			CString strSeriesKey;
			strSeriesKey.Format(L"%ld", pSeries->m_SeriesContent.m_nSeriesKey);
			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strSeriesKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(pSeries->m_SeriesContent.m_strSeriesDesc);
			if (pSeries->m_SeriesContent.m_nSeriesKey == pCurSeries->m_SeriesContent.m_nSeriesKey)				
			{
				pItemContent->SetBackgroundColor(DEFAULT_BK_SELECT);
				pItemContent->SetTextColor(DEFAULT_WHITE);
			}
			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
			if (pSeries->m_SeriesContent.m_bImageTaken == FALSE)
				pRecord->SetSelected(TRUE);
		}
		m_lcProcedureSteps.Populate();
		SetTimer(100, 500, 0);
	}
	else
	{
		// Clear
		m_pStudy = NULL;
		m_lcProcedureSteps.ResetContent();
		m_lcProcedureSteps.Populate();
	}
	return TRUE;
}

void CCaptureProcessView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		Invalidate();
		KillTimer(100);
	}
	
	CFormView::OnTimer(nIDEvent);
}



void CCaptureProcessView::OnBtnReady()
{
	// TODO: Add your control notification handler code here
}
