// ExamListViewMWL.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ExamListViewMWL.h"
#include "ModalityWorklistFrame.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniAttManager.h"
#include "UniAttribute.h"
#include "DisplayRecord.h"
#include "StudyManager.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "UniAttManager.h"
#include "ExamLoader.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "MsgBox.h"
#include "SearchViewMWL.h"
#include "EditPatientInfo.h"
#include "StudyWnd.h"
// CExamListViewMWL

IMPLEMENT_DYNCREATE(CExamListViewMWL, CFormView)

CExamListViewMWL::CExamListViewMWL()
	: CFormView(IDD_EXAMLIST_VIEW_MWL)
{
	m_pWorklistFrame = NULL;
	m_bInitialUpdated = FALSE;
	m_nUseAttNum = 12;
	m_nCurSelectedStudyKey = -1;
	for (int i = 0; i < MAX_ATT; i++)
		m_nStudyAttributeOrder[i] = 0;
	m_pUniAttManager = NULL;
}

CExamListViewMWL::~CExamListViewMWL()
{
	m_wndExamList.ResetContent();
	if (m_pUniAttManager != NULL)
	{
		delete m_pUniAttManager;
	}
	m_dequeExamOpen.clear();
}

void CExamListViewMWL::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_WL_EXAM_LIST_MWL, m_wndExamList);
}

BEGIN_MESSAGE_MAP(CExamListViewMWL, CFormView)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_NOTIFY(NM_CLICK, IDC_WL_EXAM_LIST_MWL, OnReportItemClick)
	ON_NOTIFY(NM_DBLCLK, IDC_WL_EXAM_LIST_MWL, OnReportItemDBClick)
	ON_WM_ERASEBKGND()
END_MESSAGE_MAP()


// CExamListViewMWL 진단입니다.

#ifdef _DEBUG
void CExamListViewMWL::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CExamListViewMWL::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CExamListViewMWL 메시지 처리기입니다.


void CExamListViewMWL::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_wndExamList.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_wndExamList.GetReportHeader()->AllowColumnRemove(FALSE);
	ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS);
	m_wndExamList.GetPaintManager()->m_bUseColumnTextAlignment = TRUE; // apply column alignment to header or not

	m_wndExamList.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_wndExamList.GetPaintManager()->SetColumnOffice2007CustomThemeBaseColor(DEFAULT_BK_COL);

	m_Font.CreateFont(pBox->m_pUserProfile->m_WD.m_nMWLFontSize, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, pBox->m_pUserProfile->m_WD.m_strMWLFont);

	m_Font.GetLogFont(&m_lFont);

	// Set header/footer divider style

	m_wndExamList.SetTheme(xtpReportThemeVisualStudio2012Dark);

	m_wndExamList.GetPaintManager()->SetFixedRowHeight(FALSE);
	m_wndExamList.GetPaintManager()->m_nRowHeightDefault = pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightMWL;
	m_wndExamList.GetPaintManager()->SetGridStyle(TRUE, GetReportLineStyle(pBox->m_pUserProfile->m_WD.m_nGridStyleVMWL));	// Vertical
	m_wndExamList.GetPaintManager()->SetGridStyle(FALSE, GetReportLineStyle(pBox->m_pUserProfile->m_WD.m_nGridStyleHMWL));		// Horizontal
	m_wndExamList.GetPaintManager()->SetGridColor(DEFAULT_BK_COL_GRID);

	m_wndExamList.GetPaintManager()->SetTextFont(m_lFont);
	m_wndExamList.GetPaintManager()->SetCaptionFont(m_lFont);
	m_wndExamList.GetImageManager()->SetIcons(IDB_STATUS, 0, 0, CSize(16, 16));

	// Set header/footer divider style
	/*
	xtpReportColumnShaded,
	xtpReportColumnFlat,
	xtpReportColumnExplorer,
	xtpReportColumnOffice2003,
	xtpReportColumnResource
	*/
	// m_wndExamList.GetImageManager()->SetIcons(IDB_STATUS, 0, 0, CSize(16, 16));

	m_pUniAttManager = new CUniAttManager;
	m_pUniAttManager->Initialize();

	int nCount = pBox->m_pUserProfile->m_BD.m_vDisplayingColumn.size();
	if (nCount > 0)
	{
		m_nUseAttNum = nCount + 1;
		m_pUniAttManager->SetAttributeUse(STUDY_KEY, TRUE);
		for (int i = 0; i < nCount; i++)
		{
			m_pUniAttManager->SetAttributeUse(pBox->m_pUserProfile->m_BD.m_vDisplayingColumn[i], TRUE);
		}
		m_nStudyAttributeOrder[0] = STUDY_KEY;
		for (int i = 0; i < nCount; i++)
		{
			m_nStudyAttributeOrder[i + 1] = pBox->m_pUserProfile->m_BD.m_vDisplayingColumn[i];
		}
	}
	else
	{
		m_pUniAttManager->SetAttributeUse(STUDY_KEY, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_LEVEL, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_ID, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_NAME, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_BIRTHDATE, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_SEX, TRUE);
		m_pUniAttManager->SetAttributeUse(PATIENT_AGE, TRUE);
		m_pUniAttManager->SetAttributeUse(ACCESSION_NO, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_DATETIME, TRUE);
		m_pUniAttManager->SetAttributeUse(MODALITY, TRUE);
		//m_pUniAttManager->SetAttributeUse(BODY_PART, TRUE);
		//m_pUniAttManager->SetAttributeUse(STUDY_SERIES_COUNT, TRUE);
		//m_pUniAttManager->SetAttributeUse(STUDY_IMAGE_COUNT, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_DESCRIPTION, TRUE);
		m_pUniAttManager->SetAttributeUse(SCHEDULED_STATION, TRUE);
		//		m_pUniAttManager->SetAttributeUse(STUDY_INSTANCE_UID, TRUE);
		//		m_pUniAttManager->SetAttributeUse(INSTITUTION_NAME, TRUE);

		m_nStudyAttributeOrder[0] = STUDY_KEY;
		m_nStudyAttributeOrder[1] = STUDY_LEVEL;
		m_nStudyAttributeOrder[2] = PATIENT_ID;
		m_nStudyAttributeOrder[3] = PATIENT_NAME;
		m_nStudyAttributeOrder[4] = PATIENT_BIRTHDATE;
		m_nStudyAttributeOrder[5] = PATIENT_SEX;
		m_nStudyAttributeOrder[6] = PATIENT_AGE;
		m_nStudyAttributeOrder[7] = ACCESSION_NO;
		m_nStudyAttributeOrder[8] = STUDY_DATETIME;
		m_nStudyAttributeOrder[9] = MODALITY;
		//m_nStudyAttributeOrder[10] = BODY_PART;
		//m_nStudyAttributeOrder[11] = STUDY_SERIES_COUNT;
		//m_nStudyAttributeOrder[12] = STUDY_IMAGE_COUNT;
		m_nStudyAttributeOrder[10] = STUDY_DESCRIPTION;
		m_nStudyAttributeOrder[11] = SCHEDULED_STATION;
		//		m_nStudyAttributeOrder[14] = STUDY_INSTANCE_UID;
		//		m_nStudyAttributeOrder[15] = INSTITUTION_NAME;
	}

	int nID = -1;
	CUniAttribute* pAtt = NULL;
	for (int i = 0; i < m_nUseAttNum; i++)
	{
		nID = m_nStudyAttributeOrder[i];
		pAtt = m_pUniAttManager->GetAttribute(nID);
		if (pAtt->m_nID == STUDY_LEVEL)
		{
			pAtt->m_nHeaderColumnWidth += 40;
		}
		m_pReportColumn[i] = m_wndExamList.AddColumn(new CXTPReportColumn(i, pAtt->m_strName, pAtt->m_nHeaderColumnWidth));
		if (pAtt->m_nID == STUDY_KEY)
		{
			m_pReportColumn[i]->SetVisible(FALSE);
		}
		if (pAtt->m_nID == STUDY_DATETIME)
		{
			m_wndExamList.GetColumns()->SetSortColumn(m_pReportColumn[i], FALSE);
		}
	}
	//SetTimer(100, 300, NULL);
	m_bInitialUpdated = TRUE;
}


void CExamListViewMWL::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.

}


void CExamListViewMWL::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_pWorklistFrame)
	{
		if (m_pWorklistFrame->m_bViewCreated == TRUE)
		{
			CRect rcClient;
			GetClientRect(&rcClient);
			GetParentFrame()->RecalcLayout();


			//	CRect rect;
			//	GetClientRect(&rect);
			//	SetScaleToFitSize(rect.Size());
			m_wndExamList.MoveWindow(&rcClient);
			// 스크롤 크기를 뷰의 크기로 맞추어 줌.
			SetScaleToFitSize(rcClient.Size());
		}
	}
}
void CExamListViewMWL::OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	//CheckOnlySelectedExam();
}



void CExamListViewMWL::UpdateView()
{
	m_wndExamList.ResetContent();
	m_nCurSelectedStudyKey = -1;

	CString strContent;
	CDisplayRecord* pDispRecord = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	pBox = CUniDataBox::GetInstance();
	pExamList = pBox->GetExamList(EXAM);

	int nCount = pExamList->GetSize();
	int nID = -1;

	for (int i = 0; i < nCount; i++)
	{
		pStudy = pExamList->GetStudy(i);
		pDispRecord = new CDisplayRecord();
		for (int i = 0; i < m_nUseAttNum; i++)
		{
			nID = m_nStudyAttributeOrder[i];
			strContent = pStudy->GetStudyContent(nID);
			if (strContent.GetLength() == 0)
				strContent.Format(_T("N/A"));
			if (nID == STUDY_LEVEL)
			{
				int nIndex = 0;
				switch (pStudy->GetStudyLevel())
				{
				case STS_MWL:
					nIndex = 0;
					break;
				case STS_EXAM:
					nIndex = 1;
					break;
				case STS_SENT:
					nIndex = 3;
					break;
				case STS_SENT_FAIL:
					nIndex = 4;
					break;
				default:
					nIndex = 0;
				}
				pDispRecord->AddDisplayColumnIcon(strContent, nIndex);
			}
			else
			{
				pDispRecord->AddDisplayColumnText(strContent);
			}
		}
		m_wndExamList.AddRecord(pDispRecord); // add to 1st Depth
		pDispRecord = NULL;
	}

	//m_wndExamList.GetColumns()->Find(0 /*Tag*/)->SetTreeColumn(TRUE);
	m_wndExamList.Populate();
	//	m_wndExamList.c
}
void CExamListViewMWL::UpdateViewMWL()
{
	m_wndExamList.ResetContent();
	m_nCurSelectedStudyKey = -1;

	CString strContent;
	CDisplayRecord* pDispRecord = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	pBox = CUniDataBox::GetInstance();
	pExamList = pBox->GetExamList(MWL);

	int nCount = pExamList->GetSize();
	int nID = -1;

	for (int i = 0; i < nCount; i++)
	{
		pStudy = pExamList->GetStudy(i);
		pDispRecord = new CDisplayRecord();
		for (int i = 0; i < m_nUseAttNum; i++)
		{
			nID = m_nStudyAttributeOrder[i];
			strContent = pStudy->GetStudyContent(nID);
			if (strContent.GetLength() == 0)
				strContent.Format(_T("N/A"));
			if (nID == STUDY_LEVEL)
			{
				int nIndex = 0;
				//switch (pStudy->GetStudyLevel())
				//{
				//case STS_MWL:
				//	nIndex = 0;
				//	break;
				//case STS_EXAM:
				//	nIndex = 1;
				//	break;
				//case STS_SENT:
				//	nIndex = 3;
				//	break;
				//case STS_SENT_FAIL:
				//	nIndex = 4;
				//	break;
				//default:
				//	nIndex = 0;
				//}
				strContent.Format(_T("Order"));
				pDispRecord->AddDisplayColumnIcon(strContent, nIndex);
			}
			else
			{
				pDispRecord->AddDisplayColumnText(strContent);
			}
		}
		m_wndExamList.AddRecord(pDispRecord); // add to 1st Depth
		pDispRecord = NULL;
	}

	//m_wndExamList.GetColumns()->Find(0 /*Tag*/)->SetTreeColumn(TRUE);
	m_wndExamList.Populate();
	//	m_wndExamList.c
}


CBuildExamArgMWL::CBuildExamArgMWL()
{
	m_pWorklistFrm = NULL;;
	m_pStudy = NULL;
}

CBuildExamArgMWL::~CBuildExamArgMWL()
{
	m_pWorklistFrm = NULL;;
	m_pStudy = NULL;
}


BOOL CExamListViewMWL::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	return 0;
	return CFormView::OnEraseBkgnd(pDC);
}

BOOL CExamListViewMWL::CheckSelectedExam()
{
	CString strValue, strLog;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector, nValueSamePID;

	pRows = m_wndExamList.GetRows();
	nCount = pRows->GetCount();
	BeginWaitCursor();

	for (int i = 0; i < nCount; i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			nValueVector.push_back(nValue);
		}
		nValue = -1;
		strValue.Empty();
	}

	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;
	pBox = CUniDataBox::GetInstance();
	CStudyManager* pActiveStudyList = NULL;
	pActiveStudyList = pBox->GetExamList(EXAM_Activated);
	/////////////////////////////////////////////////
	//int nAutoClose = 5;// pBox->m_pUserProfile->m_BD.m_nAutoClose;
	//if (nAutoClose > 0)
	//{
	//	int nCount = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetStudyNum(); // 1 more is opening
	//	if (nCount > 0)
	//	{
	//		nCount += nValueVector.size();// 1 more is opening
	//		if (nAutoClose < nCount)
	//		{
	//			int nClose = nCount - nAutoClose;
	//			for (int i = 0; i < nClose; i++)
	//			{
	//				//((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->CloseStudy(0);
	//				if (pActiveStudyList->GetSize() > 0)
	//				{
	//					CStudy* pStudy = pActiveStudyList->GetStudy(0);
	//					if (pStudy != NULL)
	//					{
	//						__int64 nStudyKey = pStudy->GetStudyKey();
	//						((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->CloseCurStudyOnOtherSlaves(nStudyKey);
	//					}
	//				}
	//			}
	//		}
	//	}
	//}
	////////////////////////////////////////////////
	pExamList = pBox->GetExamList(MWL);
	nCount = 0;
	nCount = pExamList->GetSize();
	nCount = nValueVector.size();
	//	if (nCount <= pBox->m_pUserProfile->m_BD.m_nAutoClose)
	//	{
	if (nCount> 0 && pExamList != NULL)
	{
		if (nCount == 1)
		{
			// Check Patient ID.
			__int64 nTempKey = 0;
			CString strPID;
			nTempKey = nValueVector.at(0);
			if (nTempKey > 0)
			{
				pStudy = pExamList->GetStudy(nTempKey);
				if (pStudy != NULL)
				{
					strValue = pStudy->GetStudyContent(STUDY_KEY);
					nValue = _tstoi64(strValue);
					selectedKey = nValueVector.at(0);
					if (nValue == selectedKey)
					{
						strPID = pStudy->GetStudyContent(PATIENT_ID);
					}
				}
			} 
			// Check there is other order have same Patient ID
			for (int i = 0; i < pExamList->GetSize(); i++)
			{
				CStudy* pStudy = pExamList->GetStudy(i);
				if (pStudy != NULL)
				{
					nValue = -1;
					if (pStudy->m_StudyContent.m_strPatientID == strPID)
					{
						nValue = pStudy->m_StudyContent.m_nStudyKey;
						nValueSamePID.push_back(nValue);
					}
				}
			}
			if (nValueSamePID.size() > 1)
			{
				if (AfxMessageBox(L"Do  you want to open other exams have same patient's ID?", MB_OKCANCEL) == IDOK)
				{
					pBox->m_bMultiOpenMWL = TRUE;
					for (int i = 0; i < nValueSamePID.size(); i++)
					{
						__int64 nTempKey = 0;
						nTempKey = nValueSamePID.at(i);
						if (nTempKey > 0)
						{
							pStudy = pExamList->GetStudy(nTempKey);
							if (pStudy != NULL)
							{
								strValue = pStudy->GetStudyContent(STUDY_KEY);
								nValue = _tstoi64(strValue);
								selectedKey = nValueSamePID.at(i);
								if (nValue == selectedKey)
								{
									strLog.Format(L"CExamListViewMWL::CheckSelectedExam() - Call BuildExam(%s)\n", pStudy->GetStudyContent(STUDY_DESCRIPTION));
									UniTrace(strLog);
									BuildExam(pStudy);
								}
							}
						}
						nValue = 0;
						selectedKey = -1;
					}
					pBox->m_bMultiOpenMWL = FALSE;
					
					CStudyWnd* pStudyWnd = GetStudyWndInCurPatient();

					pStudyWnd->FindandSetCurImgRecv();

					nValueVector.clear();
					nValueSamePID.clear();
					EndWaitCursor();
					return TRUE;
				}
			}
		}/////////////////////////////////////////////////////////////////////////////////////////////////

		if (nCount == 1)
		{
			__int64 nTempKey = 0;
			nTempKey = nValueVector.at(0);
			if (nTempKey > 0)
			{
				pStudy = pExamList->GetStudy(nTempKey);
				if (pStudy != NULL)
				{
					strValue = pStudy->GetStudyContent(STUDY_KEY);
					nValue = _tstoi64(strValue);
					selectedKey = nValueVector.at(0);
					if (nValue == selectedKey)
					{
						strLog.Format(L"CExamListViewMWL::CheckSelectedExam() - Call BuildExam(%s)\n", pStudy->GetStudyContent(STUDY_DESCRIPTION));
						UniTrace(strLog);
						BuildExam(pStudy);
					}
				}
			}
			nValue = 0;
			selectedKey = -1;
		}
		else
		{
			pBox->m_bMultiOpenMWL = TRUE;
			for (int i = 0; i < nCount; i++)
			{
				__int64 nTempKey = 0;
				nTempKey = nValueVector.at(i);
				if (nTempKey > 0)
				{
					pStudy = pExamList->GetStudy(nTempKey);
					if (pStudy != NULL)
					{
						strValue = pStudy->GetStudyContent(STUDY_KEY);
						nValue = _tstoi64(strValue);
						selectedKey = nValueVector.at(i);
						if (nValue == selectedKey)
						{
							strLog.Format(L"CExamListViewMWL::CheckSelectedExam() - Call BuildExam(%s)\n", pStudy->GetStudyContent(STUDY_DESCRIPTION));
							UniTrace(strLog);
							BuildExam(pStudy);
						}
					}
				}
				nValue = 0;
				selectedKey = -1;
			}
			pBox->m_bMultiOpenMWL = FALSE;

			CStudyWnd* pStudyWnd = GetStudyWndInCurPatient();

			pStudyWnd->FindandSetCurImgRecv();
		}
	}
	nValueVector.clear();
	EndWaitCursor();
	return TRUE;
}

CStudyWnd* CExamListViewMWL::GetStudyWndInCurPatient(BOOL bFirst)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
			CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetStudyWnd(bFirst);
			if (pStudyWnd != NULL)
			{
				return pStudyWnd;
			}
	}
	return NULL;
}

BOOL CExamListViewMWL::BuildExam(CStudy* pStudy)
{
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CExamLoader::CreateInstance();
	CExamLoader* pExamLoader = NULL;
	pExamLoader = CExamLoader::GetInstance();

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	if (!pCapWnd->m_pCaptureBaseWnd->CheckStudyOpened(pStudy->GetStudyKey()))
	{
		SetCursor(LoadCursor(NULL, IDC_WAIT));
		
		unsigned int start = GetTickCount();

		BuildStudy(pStudy);

		pExamLoader->OpenExam(pStudy->GetStudyKey(), MWL);

		//Sleep(500);// give a little time to prepare fft filter.

		SetCursor(LoadCursor(NULL, IDC_ARROW));

		unsigned int end = GetTickCount();

		CString strLog;
		strLog.Format(L"CExamListViewMWL::BuildExam Spent Time : %d ms\n", end - start);
		UniTrace(strLog);

		if (pBox->m_pUserProfile->m_WD.m_bCloseWlsWhenOpen == TRUE) 
		{
			((CMainFrame*)AfxGetMainWnd())->ShowWorklist(FALSE);
		}

		return TRUE;
	}
	else
	{
		AfxMessageBox(_T("The exam has been opened."));
		return FALSE;
	}
}

CStudy* CExamListViewMWL::BuildStudy(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CExamLoader* pExamLoader = CExamLoader::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CString strAcn;
	pStudy->Initialize();

	//COleDateTime Datetime;
	//CString strDate, strTime, strDateTime;
	//Datetime = COleDateTime::GetCurrentTime();
	//strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	//strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	//strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	//pStudy->m_StudyContent.m_nStudyKey = 500000000 + (pBox->m_nIndexStudyKey++);
	//pStudy->m_StudyContent.m_strPatientID = pPatient->m_strPatientID;
	//pStudy->m_StudyContent.m_strPatientName = pPatient->m_strPatientName;
	//pStudy->m_StudyContent.m_strPatientSex = pPatient->m_strSex;
	//pStudy->m_StudyContent.m_strPatientBirthDate = pPatient->m_strBirthdate;
	//pStudy->m_StudyContent.m_strPatientAge = pPatient->m_strAge;
	//pStudy->m_StudyContent.m_strModality = pBox->m_strModality;
	//pStudy->m_StudyContent.m_strBodyPart = GetCurBodyPart();
	//pStudy->m_StudyContent.m_strStudyInstanceUID = pBox->GenStudyInstanceUID();
	//pStudy->m_StudyContent.m_strAccessNo = strAcn;
	
	//pStudy->m_StudyContent.m_strStudyDesc = GetSPCName(); // proc code
	//pStudy->m_StudyContent.m_strStudyDttm = strDateTime;
	
	__int64 nSPCKey = -1;

	
	CString strDesc;
	strDesc = pStudy->m_StudyContent.m_strStudyDesc;
	strDesc.Replace(L"'", L"''");
	vector<pair<__int64, CString>> proc;
	if (pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc == TRUE)
		pFBM->GetScheduledProcedureCodeByDesc(strDesc, nSPCKey);
	//pFBM->GetScheduledProcedureCodeByDesc(pStudy->m_StudyContent.m_strStudyDesc, nSPCKey);
	else
		pFBM->GetScheduledProcedureCode(pStudy->m_StudyContent.m_strProcedureCode, nSPCKey);

	pFBM->GetProcedureLinkedSPC(nSPCKey, proc);
	
	UniTrace(L"CExamListViewMWL::BuildStudy - GetProcedureLinkedSPC.\n");

	//CorrectStudyDttm(pStudy);

	int nSeriesNum =proc.size();
	if (nSeriesNum > 0)
	{
		pStudy->m_StudyContent.m_nImageCount = nSeriesNum;
		pStudy->m_StudyContent.m_nSeriesCount = nSeriesNum;
		pStudy->m_StudyContent.m_nStudyLevel = STS_MWL;

		BuildSeries(pStudy, proc);
		
		CSeries* pFirstSeries = pStudy->GetSeries(0);
		CString strSeriesDesc = pFirstSeries->m_SeriesContent.m_strSeriesDesc;
		CString strBodyPartOnly;

		int nFind = strSeriesDesc.Find(L' ');
		if (nFind > 0)
			strBodyPartOnly = strSeriesDesc.Left(nFind);
		else
			strBodyPartOnly = strSeriesDesc;

		pStudy->m_StudyContent.m_strBodyPart = strBodyPartOnly;
	}
	return pStudy;
}

CSeries* CExamListViewMWL::BuildSeries(CStudy* pStudy, vector<pair<__int64, CString>>& proc)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSeries* pSeries = NULL;
	CString strUID;
	int nCount = proc.size();
	for (int i = 0; i < nCount; i++)
	{
		pSeries = new CSeries;
		pSeries->Initialize();

		pSeries->m_SeriesContent.m_nSeriesKey = 600000000 + (pBox->m_nIndexSeriesKey++);
		pSeries->m_SeriesContent.m_nSeriesNo = 100 * (i + 1);
		pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
		pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
		strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), i + 1);
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
		pSeries->m_SeriesContent.m_nImageCount = 1;
		pSeries->m_SeriesContent.m_strSeriesDesc = proc[i].second;
		pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
		*(pSeries->m_pProc) = *(pBox->GetProcM()->GetProc(pSeries->m_SeriesContent.m_strSeriesDesc));
		pSeries->SetImageProcessingParameters(TRUE);
		if (i == 0)
		{
			pSeries->m_bCurImageReceive = TRUE;
		}
		CImageObject* pIO = BuildImageObject(pSeries, i);
		BuildImageAttribute(pIO, i);
		pStudy->AddSeries(pSeries);
	}
	return pSeries;
}

CImageObject*		CExamListViewMWL::BuildImageObject(CSeries* pSeries, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = NULL;
	pImageObject = new CImageObject;

	pImageObject->m_ObjectContent.m_nObjectKey = 700000000 + (pBox->m_nIndexObjectKey++);
	pImageObject->m_ObjectContent.m_nStudyKey = pSeries->m_SeriesContent.m_nStudyKey;
	pImageObject->m_ObjectContent.m_nSeriesKey = pSeries->m_SeriesContent.m_nSeriesKey;
	pImageObject->m_ObjectContent.m_nImageKey = 800000000 + (pBox->m_nIndexImageKey++);;
	pImageObject->m_ObjectContent.m_strSOPInstanceUID = pBox->GenSOPInstanceUID(pSeries->m_SeriesContent.m_strSeriesInstanceUID, nIndex);
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_strFilename = L"";
	pImageObject->m_ObjectContent.m_strObjectPath = L"";
	pImageObject->m_ObjectContent.m_strVolumeCode = L"";
	pImageObject->m_ObjectContent.m_nVolCode = 0;
	pImageObject->m_ObjectContent.m_strModality = pSeries->m_SeriesContent.m_strModality;
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_nImageNo = 1;

	pSeries->AddImageObject(pImageObject);

	return pImageObject;
}

CImageObject*		CExamListViewMWL::BuildImageAttribute(CImageObject* pIO, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = pIO;

	//pImageObject->m_ObjectContent.m_nImageKey = pImageObject->m_ObjectContent.m_nImageKey;
	pImageObject->m_ObjectContent.m_nImageNo = nIndex;
	pImageObject->m_ObjectContent.m_strImageDttm = L"";
	pImageObject->m_ObjectContent.m_strPhotometricInterpret = pBox->m_ImageSpec.m_strPhotometricInterpret;
	pImageObject->m_ObjectContent.m_nWindowCenter = pBox->m_ImageSpec.m_nWindowCenter;
	pImageObject->m_ObjectContent.m_nWindowWidth = pBox->m_ImageSpec.m_nWindowWidth;
	pImageObject->m_ObjectContent.m_fPixelSpacingX = pBox->m_ImageSpec.m_fPixelSpacingX;
	pImageObject->m_ObjectContent.m_fPixelSpacingY = pBox->m_ImageSpec.m_fPixelSpacingY;
	pImageObject->m_ObjectContent.m_nBitAllocated = pBox->m_ImageSpec.m_nBitAllocated;
	pImageObject->m_ObjectContent.m_nBitStored = pBox->m_ImageSpec.m_nBitStored;
	pImageObject->m_ObjectContent.m_nHighBit = pBox->m_ImageSpec.m_nHighBit;
	pImageObject->m_ObjectContent.m_nSamplePerPixel = pBox->m_ImageSpec.m_nSamplePerPixel;
	pImageObject->m_ObjectContent.m_nNoFrame = 1;
	pImageObject->m_ObjectContent.m_strImagePosition = L"";
	pImageObject->m_ObjectContent.m_strImageOrientation = L"";
	pImageObject->m_ObjectContent.m_fSliceThickness = 0.0;
	pImageObject->m_ObjectContent.m_strAnnotation = L"";
	pImageObject->m_ObjectContent.m_nKeyMark = 0;
	pImageObject->m_ObjectContent.m_nUserControl = 0;

	return pImageObject;
}

void CExamListViewMWL::OnReportItemDBClick(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	TRACE(_T("Click on row %d, col %d\n"),
		pItemNotify->pRow->GetIndex(), pItemNotify->pColumn->GetItemIndex());
	if (pItemNotify->pRow->IsSelected())
	{
		CXTPReportRecord  *pRecord = pItemNotify->pRow->GetRecord();
		CXTPReportRecordItem* pItem = pRecord->GetItem(0);
		CString strStudyKey = pItem->GetCaption();
		CheckSelectedExam();
	}
}
void CExamListViewMWL::CorrectStudyDttm(CStudy* pStudy)
{
	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();

	CString strStudyDttm, strTemp, strCurDttm, strTemp2;
	strStudyDttm = pStudy->m_StudyContent.m_strStudyDttm;
	strTemp = strStudyDttm.Left(10);
	strTemp = strTemp.Right(2);

	strCurDttm.Format(L"%04d-%02d-%02d", oleDateTime.GetYear(), oleDateTime.GetMonth(), oleDateTime.GetDay());
	strTemp2 = strCurDttm.Right(2);
	if (strTemp != strTemp2)
	{
		strStudyDttm.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), oleDateTime.GetYear(), oleDateTime.GetMonth(), oleDateTime.GetDay(), oleDateTime.GetHour(), oleDateTime.GetMinute(), oleDateTime.GetSecond());
		pStudy->m_StudyContent.m_strStudyDttm = strStudyDttm;
	}
}
XTPReportLineStyle CExamListViewMWL::GetReportLineStyle(int nStyle)
{
	switch (nStyle)
	{
	case 0:
		return XTPReportLineStyle::xtpReportGridNoLines;
	case 1:
		return XTPReportLineStyle::xtpReportGridSmallDots;
	case 2:
		return XTPReportLineStyle::xtpReportGridLargeDots;
	case 3:
		return XTPReportLineStyle::xtpReportGridDashes;
	case 4:
		return XTPReportLineStyle::xtpReportGridSolid;
	default:
		return XTPReportLineStyle::xtpReportGridNoLines;
	}
}


vector<__int64> CExamListViewMWL::CheckOnlySelectedExam()
{
	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;

	CUniFBManager* pFBM = NULL;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pFBM = CUniFBManager::GetInstance();

	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

	pRows = m_wndExamList.GetRows();
	nCount = pRows->GetCount();

	CStudyManager* pExamList = pBox->GetExamList(EXAM_LIST);
	CStudy* pStudy = NULL;

	for (int i = 0; i < nCount; i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			nValueVector.push_back(nValue); // save key
											// build exam selected with pStudy by key (nValue)
			if (pExamList != NULL)
			{
				pStudy = pExamList->GetStudy(nValue);
				if (pStudy != NULL)
				{
					SetCursor(LoadCursor(NULL, IDC_WAIT));
					pFBM->BuildStudy(pStudy);
					pStudy->m_StudyContent.m_strBodyPart = L"";
					SetCursor(LoadCursor(NULL, IDC_ARROW));

				}
			}
		}
		nValue = -1;
		strValue.Empty();
	}
	return nValueVector;
}


BOOL CExamListViewMWL::EditInfo(BOOL bPermanent)
{
	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CMsgBox dlg;
	CString strMsg, strCap;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	pRows = m_wndExamList.GetRows();
	nCount = pRows->GetCount();

	//strMsg = pBox->LS(MSG_DEL_IMAGE);
	//strCap = pBox->LS(MSG_CAP_WARNING);
	//int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);


	// Find selected exam.
	for (int i = 0; i < nCount; i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			nValueVector.push_back(nValue);
		}
		nValue = -1;
		strValue.Empty();
	}
	// 0. Check the selected exam.
	pExamList = pBox->GetExamList(MWL);
	nCount = 0;
	nCount = pExamList->GetSize();
	nCount = nValueVector.size();
	if (nCount == 1)
	{
		__int64 nTempKey = 0;
		nTempKey = nValueVector.at(0);
		if (nTempKey > 0)
		{
			pStudy = pExamList->GetStudy(nTempKey);
			if (pStudy != NULL)
			{
				// 1. Check the exam is opened.
				if (!pCapWnd->m_pCaptureBaseWnd->CheckStudyOpened(pStudy->GetStudyKey()))
				{
					// Popup Dialog to get update from user
					CEditPatientInfo dlg;

					dlg.m_strACN = pStudy->m_StudyContent.m_strAccessNo;
					dlg.m_strAge = pStudy->m_StudyContent.m_strPatientAge;
					dlg.m_strBDate = pStudy->m_StudyContent.m_strPatientBirthDate;
					dlg.m_strBodyPart = pStudy->m_StudyContent.m_strBodyPart;
					dlg.m_strPID = pStudy->m_StudyContent.m_strPatientID;
					dlg.m_strPName = pStudy->m_StudyContent.m_strPatientName;
					dlg.m_strStudyDesc = pStudy->m_StudyContent.m_strStudyDesc;

					if (pStudy->m_StudyContent.m_strPatientSex == L"M") // Male
					{
						dlg.m_nSex = 0;
					}
					else if (pStudy->m_StudyContent.m_strPatientSex == L"F") // Female
					{
						dlg.m_nSex = 1;
					}
					else
					{
						dlg.m_nSex = 2;
					}

					if (dlg.DoModal() == IDOK)
					{
						pStudy->m_StudyContent.m_strAccessNo = dlg.m_strACN;
						pStudy->m_StudyContent.m_strPatientAge = dlg.m_strAge;
						pStudy->m_StudyContent.m_strPatientBirthDate = dlg.m_strBDate;
						pStudy->m_StudyContent.m_strBodyPart = dlg.m_strBodyPart;
						pStudy->m_StudyContent.m_strPatientID = dlg.m_strPID;
						pStudy->m_StudyContent.m_strPatientName = dlg.m_strPName;
						pStudy->m_StudyContent.m_strStudyDesc = dlg.m_strStudyDesc;

						if (dlg.m_nSex == 0)			pStudy->m_StudyContent.m_strPatientSex = L"M";
						else if (dlg.m_nSex == 1)	pStudy->m_StudyContent.m_strPatientSex = L"F";
						else									pStudy->m_StudyContent.m_strPatientSex = L"O";
						// Update Patient Information both permanent(file) and database
						if (bPermanent == TRUE)
						{
							int nSeries = pStudy->GetSeriesNum();
							for (int i = 0; i < nSeries; i++)
							{
								CSeries* pSeries = pStudy->GetSeries(i);
								CImageObject* pIO = pSeries->GetImageObject(0);
								if (pIO != NULL)
								{
									//	CString strLog;
									//CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
									// 2. Change Patient Information
									(pIO)->EditPatientInformation(dlg.m_strPName, dlg.m_strPID, dlg.m_strACN, dlg.m_strBDate, dlg.m_strAge, pStudy->m_StudyContent.m_strPatientSex, dlg.m_strBodyPart, dlg.m_strStudyDesc);
								}
							}
							// 1. Update Database
							//pFBM->UpdateStudyInfo(pStudy);
							// 4. Refresh worklist.
							//GetSearchV()->OnBtnSearch();
							UpdateViewMWL();
						}
						else // Update Study Data on Database
						{
							// 1. Update Database
							//pFBM->UpdateStudyInfo(pStudy);
							// 2. Refresh worklist.
							//GetSearchV()->OnBtnSearch();
							UpdateViewMWL();
						}
					}
				}
				else
				{
					strMsg = pBox->LS(MSG_EXAM_OPENED);
					int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);
					return FALSE;
				}
			}
		}
	}
	else
	{
		strMsg = pBox->LS(MSG_EXAM_SELECT_ONE);
		dlg.MessageBoxW(strMsg, strCap, 1000, MB_OKCANCEL, TRUE);
		return FALSE;
	}

	return TRUE;
}

CSearchViewMWL* CExamListViewMWL::GetSearchV()
{
	CSearchViewMWL* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CSearchViewMWL*)m_pWorklistFrame->m_pSearchV;
	}
	return pView;
}

