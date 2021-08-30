// SearchViewMWL.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "SearchViewMWL.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "definition.h"
#include "UniAttManager.h"
#include "UniAttribute.h"
#include "UniFBManager.h"
#include "StudyManager.h"
#include "Study.h"
#include "ExamListView.h"
#include "ModalityWorklistFrame.h"
#include "DatePickerCombo.h"
#include <ATLComTime.h>
#include "FindQuery.h"
#include "MainFrm.h"
#include "GeneralProgress.h"
#include "ExamListViewMWL.h"

// CSearchViewMWL
extern CString g_strMWLDirectory;
extern CRITICAL_SECTION g_CritMWLSearch;

UINT WINAPI MWLSearch(void* pArgument);
IMPLEMENT_DYNCREATE(CSearchViewMWL, CFormView)

CSearchViewMWL::CSearchViewMWL()
	: CFormView(IDD_SEARCH_VIEW_MWL)
{
	m_pWorklistFrame = NULL;
	m_strFontInputName = L"Tahoma";
	m_fFontHeight = 24.0;
	m_fFontHeightBtn = 24.0;
	m_bInitialize = FALSE;
	m_pBtnDateRange = NULL;

	m_bInitialFocus = TRUE;
	m_nInitialFocus = 0;
	m_nSearchViewType = SEARCH_GENERAL;
	m_nSearchComboNo = MAX_SEARCH_COMBO;
	m_nExamStatus = 0;
	m_nCurAutoSearch = 0;
	m_bAutoSearchStarted = FALSE;
	m_bSearching = FALSE;
}

CSearchViewMWL::~CSearchViewMWL()
{
	m_arrSearchCondition.RemoveAll();
	m_FontInput.DeleteObject();
	m_FontButton.DeleteObject();
	m_vBtnRect.clear();
	ClearBtn();
	if (m_pUniAttManager != NULL)
	{
		delete m_pUniAttManager;
	}
}

void CSearchViewMWL::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_SEARCH_MWL_TYPE_1, m_cbSearchMWLType1);
	DDX_Control(pDX, IDC_CB_SEARCH_MWL_TYPE_2, m_cbSearchMWLType2);
	DDX_Control(pDX, IDC_ED_SEARCH_MWL_TYPE_1, m_edSearchMWLType1);
	DDX_Control(pDX, IDC_ED_SEARCH_MWL_TYPE_2, m_edSearchMWLType2);
	DDX_Control(pDX, IDC_CB_SEARCH_MWL_DATE_TO, m_cbSearchMWLDateTo);
	DDX_Control(pDX, IDC_CB_SEARCH_MWL_DATE_FROM, m_cbSearchMWLDateFrom);
	DDX_Control(pDX, IDC_BTN_CAPTURE_MWL, m_btnCapture);
	DDX_Control(pDX, IDC_BTN_SEARCH_MWL, m_btnSearch);
	DDX_Control(pDX, IDC_BTN_CLEAR_MWL, m_btnClear);
	DDX_Control(pDX, IDC_ST_TO_MWL, m_stToMWL);
}

BEGIN_MESSAGE_MAP(CSearchViewMWL, CFormView)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_SEARCH_MWL, &CSearchViewMWL::OnBtnSearch)
	ON_BN_CLICKED(IDC_BTN_CAPTURE_MWL, &CSearchViewMWL::OnBtnCapture)
	ON_BN_CLICKED(IDC_BTN_CLEAR_MWL, &CSearchViewMWL::OnBtnClear)
	ON_WM_TIMER()
END_MESSAGE_MAP()


// CSearchViewMWL 진단입니다.

#ifdef _DEBUG
void CSearchViewMWL::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CSearchViewMWL::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CSearchViewMWL 메시지 처리기입니다.


void CSearchViewMWL::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
	SetFocusWnd();
}


void CSearchViewMWL::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	CRect rcClient;
	GetClientRect(&rcClient);
	GetParentFrame()->RecalcLayout();
	// 스크롤 크기를 뷰의 크기로 맞추어 줌.
	SetScaleToFitSize(rcClient.Size());

	CalBtnRect();
	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize == TRUE)
	{
		CRect rt;
		for (int i = 0; i < m_vBtnRect.size(); i++)
		{
			rt = m_vBtnRect[i];
			m_vUniBtn[i]->MoveWindow(&rt);
			/*
			if (i == 0)
			{
			m_btnView.MoveWindow(&rt);
			}
			else if (i == 1)
			{
			m_btnCapture.MoveWindow(&rt);
			}
			else if (i == 2)
			{
			m_btnSearch.MoveWindow(&rt);
			}*/
		}
		m_pBtnDateRange->MoveWindow(m_rtBtnDateRange);
	//	m_pBtnStudyStatus->MoveWindow(m_rtBtnStudyStatus);
	}
}


HBRUSH CSearchViewMWL::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	if (pWnd->GetDlgCtrlID() == m_edSearchMWLType1.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
	}
	if (pWnd->GetDlgCtrlID() == m_edSearchMWLType2.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CSearchViewMWL::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CRect rcClient;
	GetClientRect(&rcClient);
	GetParentFrame()->RecalcLayout();
	m_cbSearchMWLDateFrom.SetParentWnd(this);
	m_cbSearchMWLDateTo.SetParentWnd(this);
	// 스크롤 크기를 뷰의 크기로 맞추어 줌.
	SetScaleToFitSize(rcClient.Size());

	m_FontInput.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	m_FontButton.CreateFont(17, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	m_cbSearchMWLType1.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbSearchMWLType2.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//	m_edSearchCondition1.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//	m_edSearchCondition2.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbSearchMWLDateFrom.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbSearchMWLDateTo.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbSearchMWLDateFrom.SetParentType(2);
	m_cbSearchMWLDateTo.SetParentType(2);
	m_cbSearchMWLType1.SetFont(&m_FontInput);
	m_cbSearchMWLType2.SetFont(&m_FontInput);

	m_edSearchMWLType1.SetFont(&m_FontInput);
	m_edSearchMWLType1.SetParentWnd(this);
	m_edSearchMWLType1.SetType(SEARCH_MWL);
	m_edSearchMWLType1.SetEditType(1);
	
	m_edSearchMWLType2.SetFont(&m_FontInput);
	m_edSearchMWLType2.SetParentWnd(this);
	m_edSearchMWLType2.SetType(SEARCH_MWL);
	m_edSearchMWLType2.SetEditType(1);

	m_cbSearchMWLDateFrom.SetFont(&m_FontInput);
	m_cbSearchMWLDateTo.SetFont(&m_FontInput);
	m_cbSearchMWLDateFrom.SetDatePickerType(DatePicker::SearchFrom);
	m_cbSearchMWLDateTo.SetDatePickerType(DatePicker::SearchTo);

	m_btnSearch.SetFont(&m_FontButton);
	m_btnCapture.SetFont(&m_FontButton);
	m_btnClear.SetFont(&m_FontButton);

	m_btnSearch.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCapture.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnClear.SetTheme(xtpControlThemeVisualStudio2012Dark);

	//	m_btnSearch.SetFont(&m_FontButton);
	//	m_btnCapture.SetFont(&m_FontButton);
	//	m_btnView.SetFont(&m_FontButton);

	m_pUniAttManager = new CUniAttManager;
	m_pUniAttManager->Initialize();

	int nCount = pBox->m_pUserProfile->m_BD.m_vSelectedFilter.size();

	if (nCount > 0)
	{
		m_nSearchComboNo = nCount;
		for (int i = 0; i < nCount; i++)
		{
			m_pUniAttManager->SetAttributeUse(pBox->m_pUserProfile->m_BD.m_vSelectedFilter[i], TRUE);
		}
		for (int i = 0; i < nCount; i++)
		{
			m_nSearchFilterOrder[i] = pBox->m_pUserProfile->m_BD.m_vSelectedFilter[i];
		}
	}
	else
	{
		m_pUniAttManager->SetAttributeUse(PATIENT_ID, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_NAME, TRUE);
		m_pUniAttManager->SetAttributeUse(ACCESSION_NO, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_BIRTHDATE, TRUE);
		m_pUniAttManager->SetAttributeUse(AETITLE, TRUE);
		m_pUniAttManager->SetAttributeUse(MODALITY, TRUE);
	//	m_pUniAttManager->SetAttributeUse(STUDY_DESCRIPTION, TRUE);
		//m_pUniAttManager->SetAttributeUse(STUDY_LEVEL, TRUE);

		m_nSearchFilterOrder[0] = PATIENT_ID;
		m_nSearchFilterOrder[1] = PATIENT_NAME;
		m_nSearchFilterOrder[2] = ACCESSION_NO;
		m_nSearchFilterOrder[3] = PATIENT_BIRTHDATE;
		m_nSearchFilterOrder[4] = AETITLE;
		m_nSearchFilterOrder[5] = MODALITY;
	//	m_nSearchFilterOrder[6] = STUDY_DESCRIPTION;
		//m_nSearchFilterOrder[7] = STUDY_LEVEL;
	}
	// need to add extended search condition.
	//SetComboEx();
	CString strSearchCond;
	if (nCount > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			strSearchCond = m_pUniAttManager->GetAttribute(pBox->m_pUserProfile->m_BD.m_vSelectedFilter[i])->m_strName;
			m_arrSearchCondition.Add(strSearchCond);
		}
	}
	else
	{
		for (int i = 0; i < MAX_SEARCH_COMBO_MWL; i++)
		{
			strSearchCond = m_pUniAttManager->GetAttribute(m_nSearchFilterOrder[i])->m_strName;
			m_arrSearchCondition.Add(strSearchCond);
		}
	}

	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_001));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_002));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_003));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_004));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_005));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_006));
	//m_arrSearchCondition.Add(pBox->LS(IDS_SEARCH_COND_007));

	for (int i = 0; i < m_arrSearchCondition.GetCount(); i++)
	{
		CString str;
		str = m_arrSearchCondition.GetAt(i);
		m_cbSearchMWLType1.AddString(str);
		m_cbSearchMWLType2.AddString(str);
	}
	m_cbSearchMWLType1.SetCurSel(0);
	m_cbSearchMWLType2.SetCurSel(1);

	CRect rt;
	m_cbSearchMWLType1.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSearchMWLType1.MoveWindow(rt);

	m_cbSearchMWLType2.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSearchMWLType2.MoveWindow(rt);


	CreateBtn();

	OnBtnClear();
	//m_cbSearchCondition1.SetFocus();

	SetTimer(200, 30000, NULL);
	//SetTimer(200, 5000, NULL);

	m_bInitialize = TRUE;


}


BOOL CSearchViewMWL::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_TAB)
		{
			int a = 0;
		}
		if (pMsg->wParam == VK_RETURN)
		{
			int a = 0;
		}
	}
	return CFormView::PreTranslateMessage(pMsg);
}

void CSearchViewMWL::CreateBtn()
{
	m_UniBtnFac.SetParentWnd(this);

	m_UniBtnFac.RegisterEventHandler((UniBtnNotify)CSearchViewMWL::CallbackNotify);

	m_pBtnDateRange = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"1 Day", L"Tahoma", 25.0,
		DEFAULT_WHITE, DEFAULT_WHITE, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	m_pBtnDateRange->AddStep(L"3 Days");
	m_pBtnDateRange->AddStep(L"1 Week");
/*
	m_pBtnStudyStatus = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"Exam", L"Tahoma", 25.0,
		DEFAULT_WHITE, DEFAULT_WHITE, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	m_pBtnStudyStatus->AddStep(L"MWL");
	m_pBtnStudyStatus->AddStep(L"Sent");
	m_pBtnStudyStatus->AddStep(L"S-Fail");
	*/
	CUniButton* pBtn = NULL;
	/*
	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"View", L"Tahoma", 17.0,
	DEFAULT_WHITE, DEFAULT_WHITE, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	m_vUniBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Capture", L"Tahoma", 17.0,
	DEFAULT_WHITE, DEFAULT_WHITE, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	m_vUniBtn.push_back(pBtn);

	pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(0, CRect(0, 0, 0, 0), L"Search", L"Tahoma", 18.0,
	DEFAULT_WHITE, DEFAULT_WHITE, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
	m_vUniBtn.push_back(pBtn);
	*/
	m_vUniBtn.push_back(&m_btnClear);
	m_vUniBtn.push_back(&m_btnCapture);
	m_vUniBtn.push_back(&m_btnSearch);
}

void CSearchViewMWL::ClearBtn()
{
	if (m_pBtnDateRange != NULL)
	{
		m_pBtnDateRange->DestroyWindow();
		delete m_pBtnDateRange;
	}
	/*
	if (m_pBtnStudyStatus != NULL)
	{
		m_pBtnStudyStatus->DestroyWindow();
		delete m_pBtnStudyStatus;
	}*/
	/*for (int i = 0; i < m_vUniBtn.size(); i++)
	{
	CXTPButton* pBtn = m_vUniBtn[i];
	if (pBtn != NULL)
	{
	pBtn->DestroyWindow();
	delete pBtn;
	}
	}*/
	m_vUniBtn.clear();
}

void CSearchViewMWL::CalBtnRect()
{
	CRect rt, rtTemp, rtRef;
	GetClientRect(rt);
	int nBtnHeight = rt.Height() - (gapBtn * 2);
	int nBtnWidth = nBtnHeight;
	nBtnWidth += 10;
	rtRef = rt;
	m_vBtnRect.clear();
	for (int i = 0; i < 3; i++)
	{
		rtTemp.SetRect(rtRef.right - (nBtnWidth*(i + 1)) - gapBtn*(i + 1), rtRef.top + gapBtn, rtRef.right - (nBtnWidth*i) - gapBtn*(i + 1), rtRef.bottom - gapBtn);
		m_vBtnRect.push_back(rtTemp);
	}
	m_rtBtnDateRange.SetRect(1410, rtTemp.top + 5, 1500, rtTemp.bottom - 5);
//	m_rtBtnStudyStatus.SetRect(1135, rtTemp.top + 5, 1225, rtTemp.bottom - 5);
}

int CSearchViewMWL::CallbackNotify(int nBtnID, void* pBtnPack)
{
	CUniButtonEvent event, *pEvent = NULL;
	pEvent = (CUniButtonEvent*)pBtnPack;
	event.m_nStep = pEvent->m_nStep;
	event.m_strBtnName = pEvent->m_strBtnName;
	event.m_bReset = pEvent->m_bReset;
	event.m_pParentWnd = pEvent->m_pParentWnd;
	delete pEvent;
	pEvent = NULL;

	CSearchViewMWL* pWnd = (CSearchViewMWL*)event.m_pParentWnd;

	if (nBtnID == 0)
	{
		if (event.m_bReset == FALSE)
		{
			COleDateTime dtFrom, dtTo, dtCur;
			COleDateTimeSpan dtDuring;

			CString strDateFrom, strDateTo;
			dtCur = COleDateTime::GetCurrentTime();


			if (event.m_nStep == 0)
			{
				//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 1, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
				//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());

				dtDuring.SetDateTimeSpan(1, 0, 0, 0);
				dtFrom = dtCur - dtDuring;
				dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			}
			else if (event.m_nStep == 1)
			{
				//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 3, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
				//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
				dtDuring.SetDateTimeSpan(3, 0, 0, 0);
				dtFrom = dtCur - dtDuring;
				dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			}
			else if (event.m_nStep == 2)
			{
				//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 7, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
				//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
				dtDuring.SetDateTimeSpan(7, 0, 0, 0);
				dtFrom = dtCur - dtDuring;
				dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			}

			strDateFrom.Format(_T("%d.%d.%d"), dtFrom.GetYear(), dtFrom.GetMonth(), dtFrom.GetDay());
			strDateTo.Format(_T("%d.%d.%d"), dtTo.GetYear(), dtTo.GetMonth(), dtTo.GetDay());
			pWnd->m_cbSearchMWLDateFrom.SetWindowTextW(strDateFrom);
			pWnd->m_cbSearchMWLDateTo.SetWindowTextW(strDateTo);
			pWnd->m_pBtnDateRange->Invalidate();
		}
		else
		{
			pWnd->m_cbSearchMWLDateFrom.SetWindowTextW(L"");
			pWnd->m_cbSearchMWLDateTo.SetWindowTextW(L"");
		}

		/*
		pWnd->m_vBtn[1]->ResetStep();
		pWnd->m_vBtn[1]->Invalidate(FALSE);
		pWnd->m_vBtn[2]->ResetStep();
		pWnd->m_vBtn[2]->Invalidate(FALSE);
		*/
	}
	else if (nBtnID == 1)
	{
		if (event.m_bReset == FALSE)
		{
			if (event.m_nStep == 0)
			{
				pWnd->m_nExamStatus = 200;
			}
			else if (event.m_nStep == 1)
			{
				pWnd->m_nExamStatus = 100;
			}
			else if (event.m_nStep == 2)
			{
				pWnd->m_nExamStatus = 300;
			}
			else if (event.m_nStep == 3)
			{
				pWnd->m_nExamStatus = 400;
			}
			//pWnd->m_cbDateFrom.SetWindowTextW(strDateFrom);
			//pWnd->m_cbDateTo.SetWindowTextW(strDateTo);
			pWnd->m_pBtnDateRange->Invalidate();
		}
		else
		{
			pWnd->m_nExamStatus = 0;
		}
	}
	else if (nBtnID == 2)
	{

	}
	else if (nBtnID == 3)
	{
		;
	}
	else if (nBtnID == 4)
	{
		;// pWnd->Search();
	}
	else if (nBtnID == 5)
	{
		;
	}
	else if (nBtnID == 6)
	{
		;
	}
	else if (nBtnID == 7)
	{
		;
	}
	else if (nBtnID == 8)
	{
		;
	}
	else if (nBtnID == 9)
	{
		;
	}
	else if (nBtnID == 10)
	{
		;
	}
	return 0;
}

void CSearchViewMWL::Search(CString strQuery)
{

	// Call CUniFBManager.
	CString strQueryContent;
	CUniFBManager* pFBM = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;
	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	//m_pWorklistFrm->UpdateImagePreview(NULL);

	pExamList = pBox->GetExamList(MWL);
	pExamList->DeleteAllStudy();
	// transaction 을 위한 함수를 공유하고 commit 및 rollback을 한번에 할 수 있도록. 추후 수정.
	IBPP::Transaction tr = IBPP::TransactionFactory(pFBM->m_DB);

	tr->Start();
	int nLimit = pBox->m_pUserProfile->m_WD.m_nSearchLimit;
	if (nLimit == 0)
	{
		nLimit = 10000;
	}
	else
	{
		nLimit *= 100;
	}
	pFBM->SearchStudyList(strQuery, pExamList, &tr, nLimit);

	tr->Commit();

	m_pWorklistFrame->CallbackFunc(SEARCH_VIEW, UPDATE_MWL);
}

CString CSearchViewMWL::DateCheckerMWL(CString strDate)
{
	CString strCorrectedDate, strTemp, strDot, strDash, strSlash;
	strTemp = strDate;		strDot = L".";		strDash = L"-";		strSlash = L"/";
	int nDot = 0, nDash = 0, nSlash = 0;
	nDot = DateSplitterCheck(strDate, strDot);
	nDash = DateSplitterCheck(strDate, strDash);
	nSlash = DateSplitterCheck(strDate, strSlash);

	if (nDot == 0 && nDash == 0 && nSlash == 0) // 19800124
	{
		if (strDate.GetLength() == 8)
		{
			BOOL bYear = FALSE, bMonth = FALSE, bDate = FALSE;
			bYear = CheckAvailableYear(strDate.Left(4));
			bMonth = CheckAvailableMonth(strDate.Mid(4, 2));
			bDate = CheckAvailableDate(strDate.Right(2));
			if (bYear == TRUE && bMonth == TRUE && bDate == TRUE)
			{
				strCorrectedDate.Format(L"%s%s%s", strDate.Left(4), strDate.Mid(4, 2), strDate.Right(2));
				return strCorrectedDate;
			}
			else
			{
				return L"";
			}
		}
		else
		{
			return L"";
		}
	}
	else if (nDot == 2 || nDash == 2 || nSlash == 2)
	{
		if (strDate.GetLength() <= 10)
		{
			CString strYear, strDay, strMonth;
			strYear = GetYear(strDate, L"");
			if (strYear.IsEmpty())
			{
				return L"";
			}
			strDay = GetDate(strDate, strDot);
			if (strDay.IsEmpty())
			{
				strDay = GetDate(strDate, strDash);
				if (strDay.IsEmpty())
				{
					strDay = GetDate(strDate, strSlash);
					if (strDay.IsEmpty())
					{
						return L"";
					}
				}
			}
			strMonth = GetMonth(strDate, strDot);
			if (strMonth.IsEmpty())
			{
				strMonth = GetMonth(strDate, strDash);
				if (strMonth.IsEmpty())
				{
					strMonth = GetMonth(strDate, strSlash);
					if (strMonth.IsEmpty())
					{
						return L"";
					}
				}
			}
			int nYear = 0, nMonth = 0, nDay = 0;
			nYear = _tstoi(strYear); nMonth = _tstoi(strMonth); nDay = _tstoi(strDay);
			strCorrectedDate.Format(L"%04d%02d%02d", nYear, nMonth, nDay);
			return strCorrectedDate;
		}
	}
	return L"";
}

int	 CSearchViewMWL::DateSplitterCheck(CString strDate, CString strSplitter)
{
	int nCount = strDate.GetLength();
	int nNum = 0;
	for (int i = 0; i < nCount; i++)
	{
		if (strDate[i] == strSplitter)
		{
			nNum += 1;
		}
	}
	return nNum;
}
BOOL	CSearchViewMWL::CheckAvailableYear(CString strYear)
{
	int nYear = _tstoi(strYear);
	if (nYear > 1800 && nYear < 3000)
	{
		return TRUE;
	}
	return FALSE;
}
BOOL	CSearchViewMWL::CheckAvailableDate(CString strDate)
{
	int nDate = _tstoi(strDate);
	if (nDate > 0 && nDate < 32)
	{
		return TRUE;
	}
	return FALSE;
}
BOOL	CSearchViewMWL::CheckAvailableMonth(CString strMonth)
{
	int nMonth = _tstoi(strMonth);
	if (nMonth > 0 && nMonth < 13)
	{
		return TRUE;
	}
	return FALSE;
}
CString  CSearchViewMWL::GetYear(CString strDate, CString strSplitter)
{
	CString strResult;
	strResult = strDate.Left(4);
	if (CheckAvailableYear(strResult) == TRUE)
	{
		return strResult;
	}
	return L"";
}
CString  CSearchViewMWL::GetMonth(CString strDate, CString strSplitter)
{
	CString strResult;
	strResult = strDate.Mid(5, 2);
	if (strResult.Right(1) == strSplitter)
	{
		strResult = strResult.Left(1);
	}

	if (CheckAvailableMonth(strResult) == TRUE)
	{
		return strResult;
	}
	else
		return L"";
}
CString  CSearchViewMWL::GetDate(CString strDate, CString strSplitter)
{
	CString strResult;
	strResult = strDate.Right(2);
	if (strResult.Left(1) == strSplitter)
	{
		strResult = strResult.Right(1);
	}

	if (CheckAvailableDate(strResult) == TRUE)
	{
		return strResult;
	}
	else
		return L"";
}
CString CSearchViewMWL::BuildPartialQuery(int nID, CString strValue)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CString str, strQuery, strAnd, strWhere;
	CStringArray strWhereArray;

	CUniAttribute* pAtt = NULL;
	str = strValue;
	strAnd = _T(" and ");

	switch (nID)
	{
	case PATIENT_ID:
		pAtt = m_pUniAttManager->GetAttribute(PATIENT_ID);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case PATIENT_NAME:
		pAtt = m_pUniAttManager->GetAttribute(PATIENT_NAME);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{

				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				//strWhere.Format(_T("%s like '%s'"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case PATIENT_BIRTHDATE:
		pAtt = m_pUniAttManager->GetAttribute(PATIENT_BIRTHDATE);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case BODY_PART:
		pAtt = m_pUniAttManager->GetAttribute(BODY_PART);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case ACCESSION_NO:
		pAtt = m_pUniAttManager->GetAttribute(ACCESSION_NO);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case MODALITY:
		pAtt = m_pUniAttManager->GetAttribute(MODALITY);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				if (str.Find(L'+') > 0)
				{
					int nFind = str.Find(L'+');
					CString prev, next, temp;
					prev = str.Left(nFind);
					next = str.Right(str.GetLength() - (nFind + 1));
					strWhere.Format(_T("(%s = '%s' or %s = '%s')"), pAtt->m_strDBColumn, prev, pAtt->m_strDBColumn, next);
					strWhereArray.Add(strWhere);
				}
				else
				{
					strWhere.Format(_T("%s = '%s'"), pAtt->m_strDBColumn, str);
					strWhereArray.Add(strWhere);
				}
			}
		}
		break;
	case STUDY_DATETIME:
		pAtt = m_pUniAttManager->GetAttribute(STUDY_DATETIME);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				if (str.GetLength() == 21)
				{
					CString strStart, strEnd;
					strStart = str.Left(10);
					strEnd = str.Right(10);
					strWhere.Format(L"%s between '%s-%s-%s' and '%s-%s-%s'", pAtt->m_strDBColumn, strStart.Left(4), strStart.Mid(5, 2), strStart.Right(2), strEnd.Left(4), strEnd.Mid(5, 2), strEnd.Right(2));
					strWhereArray.Add(strWhere);
				}
				else if (str.GetLength() == 10)
				{
					strWhere.Format(L"%s between '%s-%s-%s 00:00:01' and '%s-%s-%s 23:59:59'", pAtt->m_strDBColumn, str.Left(4), str.Mid(5, 2), str.Right(2), str.Left(4), str.Mid(5, 2), str.Right(2));
					strWhereArray.Add(strWhere);
				}
				else
					break;

				//strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				//strWhere += _T("%'");
				//strWhereArray.Add(strWhere);
			}
		}
		break;
	case STUDY_INSTANCE_UID:
		pAtt = m_pUniAttManager->GetAttribute(STUDY_INSTANCE_UID);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case STUDY_LEVEL:
		pAtt = m_pUniAttManager->GetAttribute(STUDY_LEVEL);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				if (str == L"200") // Exam
				{
					strWhere.Format(_T("%s  = %d"), pAtt->m_strDBColumn, STS_EXAM);
				}
				else if (str == L"100") // MWL
				{
					strWhere.Format(_T("%s  = %d"), pAtt->m_strDBColumn, STS_MWL);
				}
				else if (str == L"300") // Sent
				{
					strWhere.Format(_T("%s  = %d"), pAtt->m_strDBColumn, STS_SENT);
				}
				else if (str == L"400") // Fail to send
				{
					strWhere.Format(_T("%s  = %d"), pAtt->m_strDBColumn, STS_SENT_FAIL);
				}
				else if (str == L"")
				{
					break;
				}
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case REGISTRATION_NO:
		pAtt = m_pUniAttManager->GetAttribute(REGISTRATION_NO);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case ASSIGNED_USER:
		pAtt = m_pUniAttManager->GetAttribute(ASSIGNED_USER);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case PRIORITY:
		pAtt = m_pUniAttManager->GetAttribute(PRIORITY);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				int nPriority = 1;
				if (str == L"HIGH") nPriority = 2;
				else if (str == L"NORMAL") nPriority = 1;
				else nPriority = 0;
				strWhere.Format(_T("%s = %d"), pAtt->m_strDBColumn, nPriority);
				strWhereArray.Add(strWhere);
			}
		}
		break;
		break;
	case REQUEST_DEPARTMENT:
		pAtt = m_pUniAttManager->GetAttribute(REQUEST_DEPARTMENT);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case INSTITUTION_NAME:
		pAtt = m_pUniAttManager->GetAttribute(INSTITUTION_NAME);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case REFER_DOCTOR:
		pAtt = m_pUniAttManager->GetAttribute(REFER_DOCTOR);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case CONSULT_DOCTOR:
		pAtt = m_pUniAttManager->GetAttribute(CONSULT_DOCTOR);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case ATTEND_DOCTOR:
		pAtt = m_pUniAttManager->GetAttribute(ATTEND_DOCTOR);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case SPECIALTY:
		pAtt = m_pUniAttManager->GetAttribute(SPECIALTY);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case STUDY_DESCRIPTION:
		pAtt = m_pUniAttManager->GetAttribute(STUDY_DESCRIPTION);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	case AETITLE:
		pAtt = m_pUniAttManager->GetAttribute(AETITLE);
		if (pAtt != NULL)
		{
			if (str != pAtt->m_strName)
			{
				strWhere.Format(_T("%s like '%s"), pAtt->m_strDBColumn, str);
				strWhere += _T("%'");
				strWhereArray.Add(strWhere);
			}
		}
		break;
	default:
		break;
	}
	if (strWhereArray.GetCount())
	{
		for (int i = 0; i < strWhereArray.GetCount(); i++)
		{
			strQuery += strWhereArray.GetAt(i);
			if (i + 1 != strWhereArray.GetCount())
			{
				strQuery += strAnd;
			}
		}
		strQuery += _T(";");
	}
	else
	{
		strQuery;// = _T("select study_key from study;");
	}
	strWhereArray.RemoveAll();
	return strWhere;
}

void CSearchViewMWL::SendTabMsg()
{
	this->PostMessageW(WM_KEYDOWN, VK_TAB);

}

void CSearchViewMWL::OnBtnSearch()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	try
	{
		m_pWorklistFrame->m_pExamListV->EnableWindow(FALSE);

		EnterCriticalSection(&g_CritMWLSearch);

		CUniAttribute* pCond1 = NULL, *pCond2 = NULL, *pTemp = NULL, *pCond3 = NULL;
		CFindQuery findQuery;
		// Temporary attribute
		CUniAttribute DateRange;
		DateRange.SetBasicAtt(STUDY_DATETIME, _T("Study Date"), _T("study_dttm"), 100, TRUE);

		CString strCFindAET, strCFindStudyDate, strCFindModality, strCFindRefPhysician, strCFindPID, strCFindPName;
		CString strCond1, strCond2, strCond1Input, strCond2Input, strDateFrom, strDateTo, strDateInput, strExamStatusInput, strQuery, strExamStatus;
		CString strAnd, strQueryDate, strQueryStatus, strWhere;
		strAnd = _T(" and ");

		// Get Text of Combo
		m_cbSearchMWLType1.GetWindowTextW(strCond1);
		m_cbSearchMWLType2.GetWindowTextW(strCond2);
		// Get Selected Date
		m_cbSearchMWLDateFrom.GetWindowTextW(strDateFrom);
		m_cbSearchMWLDateTo.GetWindowTextW(strDateTo);
		// Get Attribute by the name of combo
		pCond1 = m_pUniAttManager->GetAttribute(strCond1);
		pCond2 = m_pUniAttManager->GetAttribute(strCond2);

		m_edSearchMWLType1.GetWindowTextW(strCond1Input);
		m_edSearchMWLType2.GetWindowTextW(strCond2Input);

		if (strCond1Input.Find(L"'") >  -1)
			strCond1Input.Replace(L"'", L"''");

		if (strCond2Input.Find(L"'") >  -1)
			strCond2Input.Replace(L"'", L"''");

		//	CString strQuery;
		CStringArray strQueryArray;

		// Get Partial Query for Date
		strDateFrom = DateCheckerMWL(strDateFrom);
		strDateTo = DateCheckerMWL(strDateTo);

		if (strDateFrom.IsEmpty() && strDateTo.IsEmpty())
		{
			// No Condition 
			strDateInput = L"";
		}
		else
		{
			if (strDateFrom.IsEmpty() && !(strDateTo.IsEmpty()))
			{
				strDateInput = (L"-" + strDateTo);
			}
			else if (!(strDateFrom.IsEmpty()) && strDateTo.IsEmpty())
			{
				strDateInput = (strDateFrom + L"-");
			}
			else
			{
				strDateInput = strDateFrom + L"-" + strDateTo;
			}
		}
		findQuery.SetCond(pCond1, strCond1Input);
		findQuery.SetCond(pCond2, strCond2Input);
		findQuery.SetCond(&DateRange, strDateInput);
		SetCursor(LoadCursor(NULL, IDC_WAIT));
		FindQuery(&findQuery);
		SetCursor(LoadCursor(NULL, IDC_ARROW));
		m_pWorklistFrame->m_pExamListV->EnableWindow(TRUE);

		LeaveCriticalSection(&g_CritMWLSearch);

	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritMWLSearch);
		m_pWorklistFrame->m_pExamListV->EnableWindow(TRUE);
	}
	//Search(strQuery);
}


void CSearchViewMWL::OnBtnCapture()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if(m_pWorklistFrame)
		m_pWorklistFrame->CallbackFunc(SEARCH_VIEW, CAPTURE_SELECTED_MWL);
}


void CSearchViewMWL::OnBtnClear()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_edSearchMWLType1.SetWindowTextW(L"");
	m_edSearchMWLType2.SetWindowTextW(L"");
	//m_cbSearchMWLDateFrom.SetWindowTextW(L"");
	//m_cbSearchMWLDateTo.SetWindowTextW(L"");

	if (pBox->m_pUserProfile->m_WD.m_nSearchDuration == 0)
	{
		m_cbSearchMWLDateFrom.SetWindowTextW(L"");
		m_cbSearchMWLDateFrom.Invalidate();
		m_cbSearchMWLDateTo.SetWindowTextW(L"");
		m_cbSearchMWLDateTo.Invalidate();
	}
	else
	{
		ApplyDefualtSearchDuration();
		m_pBtnDateRange->SetCurStep(pBox->m_pUserProfile->m_WD.m_nSearchDuration);
	}
	Invalidate();
}

void CSearchViewMWL::SetFocusWnd()
{
	m_edSearchMWLType2.SetFocus();
	m_edSearchMWLType1.SetFocus();
	
//	m_cbSearchMWLType1.SetFocus();
}


BOOL CSearchViewMWL::ApplyDefualtSearchDuration()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	COleDateTime dtFrom, dtTo, dtCur;
	COleDateTimeSpan dtDuring;

	CString strDateFrom, strDateTo;
	dtCur = COleDateTime::GetCurrentTime();

	int nStep = pBox->m_pUserProfile->m_WD.m_nSearchDuration;

	if (nStep == 0)
	{
		m_cbSearchMWLDateFrom.SetWindowTextW(L"");
		m_cbSearchMWLDateTo.SetWindowTextW(L"");
	}
	else
	{
		if (nStep == 1)
		{
			//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 1, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			dtDuring.SetDateTimeSpan(1, 0, 0, 0);
			dtFrom = dtCur - dtDuring;
			dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
		}
		else if (nStep == 2)
		{
			//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 3, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			dtDuring.SetDateTimeSpan(3, 0, 0, 0);
			dtFrom = dtCur - dtDuring;
			dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
		}
		else if (nStep == 3)
		{
			//dtFrom.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay() - 7, dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			//dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
			dtDuring.SetDateTimeSpan(7, 0, 0, 0);
			dtFrom = dtCur - dtDuring;
			dtTo.SetDateTime(dtCur.GetYear(), dtCur.GetMonth(), dtCur.GetDay(), dtCur.GetHour(), dtCur.GetMinute(), dtCur.GetSecond());
		}
		strDateFrom.Format(_T("%d.%d.%d"), dtFrom.GetYear(), dtFrom.GetMonth(), dtFrom.GetDay());
		strDateTo.Format(_T("%d.%d.%d"), dtTo.GetYear(), dtTo.GetMonth(), dtTo.GetDay());
		m_cbSearchMWLDateFrom.SetWindowTextW(strDateFrom);
		m_cbSearchMWLDateTo.SetWindowTextW(strDateTo);
	}
	m_pBtnDateRange->Invalidate();
	return TRUE;
}

void CSearchViewMWL::FindQuery(CFindQuery* pFindQuery)
{
	// Call CUniFBManager.
	CString strQueryContent;
	CUniFBManager* pFBM = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;

	pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();


	pExamList = pBox->GetExamList(MWL);
	pExamList->DeleteAllStudy();
	// transaction 을 위한 함수를 공유하고 commit 및 rollback을 한번에 할 수 있도록. 추후 수정.
	//IBPP::Transaction tr = IBPP::TransactionFactory(pFBM->m_DB);
	//tr->Start();
	int nLimit = pBox->m_pUserProfile->m_WD.m_nSearchLimit;
	
	if (nLimit == 0)
	{
		nLimit = 10000;
	}
	else
	{
		nLimit *= 100;
	}

	DcmDataset* pDSet = NULL;
	
	CString strDirectory = g_strMWLDirectory;
	
	strDirectory += L"Query\\QUERY.DCM";

	pDSet = pFindQuery->BuildQuerySeriesDCMFile(strDirectory);
	
	if (pDSet != NULL)
	{
		CString strQueryResult = g_strMWLDirectory;
		strQueryResult += L"Result\\";
		pFindQuery->QueryMWL(strDirectory, strQueryResult);
	}

	if (pDSet != NULL) delete pDSet;
	//UpdateExamView();

	//pFBM->SearchStudyList(strQuery, pExamList, &tr, nLimit);
	//tr->Commit();

	m_bSearching = TRUE;

	if (pBox->m_pUserProfile->m_WD.m_bBlockRegisterMWL == FALSE)
	{
		RegisterMWL(pExamList);
	}

	m_pWorklistFrame->CallbackFunc(SEARCH_VIEW, UPDATE_MWL);

}

void CSearchViewMWL::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		//SetFocus();
		m_btnSearch.SetFocus();
		KillTimer(100);
	}
	else if (nIDEvent == 200)
	{
		CUniDataBox* pBox = CUniDataBox::GetInstance();

		if (pBox->m_pUserProfile->m_ND.m_bMWLAutoSearch == TRUE)
		{
			if (m_bAutoSearchStarted == FALSE)
			{
				m_nCurAutoSearch = pBox->m_pUserProfile->m_ND.m_nMWLSearchInterval + 1;
				//SetTimer(300, m_nCurAutoSearch * 30000, NULL);
				SetTimer(300, m_nCurAutoSearch * 1000, NULL);
				m_bAutoSearchStarted = TRUE;
			}
		}
		else
		{
			KillTimer(300);
			m_bAutoSearchStarted = FALSE;
		}
	}
	else if (nIDEvent == 300)
	{
		CUniDataBox* pBox = CUniDataBox::GetInstance();

		KillTimer(300);

		UINT dwThreadID = 0;
		HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, MWLSearch, (void*)this, 0, &dwThreadID);
		if (hThread != NULL) {
			CloseHandle(hThread);
		}
	}
	else if (nIDEvent == 400)
	{
		KillTimer(400);
		OnBtnSearch();
	}
	CFormView::OnTimer(nIDEvent);
}

void CSearchViewMWL::SetFocusTimer()
{
	SetTimer(100, 500, NULL);
}

void CSearchViewMWL::SearchTimer()
{
	SetTimer(400, 200, NULL);
}

void CSearchViewMWL::RegisterMWL(CStudyManager* pExamList)
{
	int nSize = pExamList->GetSize();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	for (int i = 0; i < nSize; i++)
	{
		CStudy* pStudy = pExamList->GetStudy(i);
		pFBM->RegisterOrder(pStudy);
	}
}

UINT WINAPI MWLSearch(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSearchViewMWL* pSV = (CSearchViewMWL*) pArgument;
	while (TRUE)
	{
		if (pBox->m_pUserProfile->m_ND.m_bMWLAutoSearch == FALSE)
			break;

		pSV->m_btnSearch.EnableWindow(FALSE);

		pSV->OnBtnSearch();

		pSV->m_btnSearch.EnableWindow(TRUE);

		Sleep(pSV->m_nCurAutoSearch * 30000);
	}
	pSV->m_bAutoSearchStarted = FALSE;

	return 0;
}