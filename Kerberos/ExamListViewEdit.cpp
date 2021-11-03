// ExamListViewEdit.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ExamListViewEdit.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniAttManager.h"
#include "UniAttribute.h"
#include "DisplayRecord.h"
#include "StudyManager.h"
#include "Study.h"
#include "StudyContent.h"
#include "EditFrame.h"
#include "UniFBManager.h"
#include "ThumbView.h"
#include "ThumbWnd.h"
#include "SearchViewEdit.h"
#include "Series.h"
#include "ImageObject.h"
#include "UniImage.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "MainFrm.h"
#include "ExamLoader.h"
#include "MsgBox.h"
#include "EditPatientInfo.h"
#include "resource.h"
#include "ThumbImgWnd.h"
#include "Patient.h"
#include "ProcessWnd.h"
#include "WorklistFrame.h"
#include "CaptureImageProcessView.h"
// CExamListViewEdit

IMPLEMENT_DYNCREATE(CExamListViewEdit, CFormView)

extern CString g_strSpoolDirectory;

CExamListViewEdit::CExamListViewEdit()
	: CFormView(IDD_EXAMLIST_VIEW_EDIT)
{
	m_pWorklistFrame = NULL;
	m_bInitialUpdated = FALSE;
	m_nUseAttNum = 14;
	m_nCurSelectedStudyKey = -1;
	for (int i = 0; i < MAX_ATT; i++)
		m_nStudyAttributeOrder[i] = 0;
	m_pUniAttManager = NULL;
	m_nViewLoc = 0;
}

CExamListViewEdit::~CExamListViewEdit()
{
	m_wndExamList.ResetContent();
	if (m_pUniAttManager != NULL)
	{
		delete m_pUniAttManager;
	}
	m_dequeExamOpen.clear();
}

void CExamListViewEdit::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_WL_EXAM_LIST_EDIT, m_wndExamList);
}

BEGIN_MESSAGE_MAP(CExamListViewEdit, CFormView)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_NOTIFY(NM_CLICK, IDC_WL_EXAM_LIST_EDIT, OnReportItemClick)
	ON_NOTIFY(NM_DBLCLK, IDC_WL_EXAM_LIST_EDIT, OnReportItemDBClick)
	ON_NOTIFY(NM_RCLICK, IDC_WL_EXAM_LIST_EDIT, OnReportItemRClick)
	ON_WM_TIMER()
	ON_COMMAND(ID_CHANGESTATUS_ORDER, &CExamListViewEdit::OnChangeStatusOrder)
	ON_COMMAND(ID_CHANGESTATUS_EXAM32784, &CExamListViewEdit::OnChangeStatusExam)
	ON_COMMAND(ID_CHANGESTATUS_SENT32785, &CExamListViewEdit::OnChangeStatusSent)
	ON_COMMAND(ID_CHANGESTATUS_SENTFAIL32786, &CExamListViewEdit::OnChangeStatusSentFail)
END_MESSAGE_MAP()


// CExamListViewEdit 진단입니다.

#ifdef _DEBUG
void CExamListViewEdit::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CExamListViewEdit::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CExamListViewEdit 메시지 처리기입니다.


void CExamListViewEdit::UpdateView(int nLoc)
{
	m_wndExamList.ResetContent();
	m_nCurSelectedStudyKey = -1;

	CString strContent;
	CDisplayRecord* pDispRecord = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	pBox = CUniDataBox::GetInstance();
	if(nLoc == 0)
		pExamList = pBox->GetExamList(EDITL);
	else if(nLoc == 1)
		pExamList = pBox->GetExamList(EDITR);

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
					strContent = L"Order";
					nIndex = 0;
					break;
				case STS_EXAM:
					nIndex = 1;
					break;
				case STS_SENT:
					strContent = L"Sent";
					nIndex = 3;
					break;
				case STS_SENT_FAIL:
					strContent = L"S-Fail";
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




void CExamListViewEdit::OnInitialUpdate()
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

	m_Font.CreateFont(pBox->m_pUserProfile->m_WD.m_nEditFontSize, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, pBox->m_pUserProfile->m_WD.m_strEditFont);

	m_Font.GetLogFont(&m_lFont);

	// Set header/footer divider style

	m_wndExamList.SetTheme(xtpReportThemeVisualStudio2012Dark);

	m_wndExamList.GetPaintManager()->SetFixedRowHeight(FALSE);
	m_wndExamList.GetPaintManager()->m_nRowHeightDefault = pBox->m_pUserProfile->m_WD.m_nDefaultRawHeightEdit;
	m_wndExamList.GetPaintManager()->SetGridStyle(TRUE, GetReportLineStyle(pBox->m_pUserProfile->m_WD.m_nGridStyleVEdit));	// Vertical
	m_wndExamList.GetPaintManager()->SetGridStyle(FALSE, GetReportLineStyle(pBox->m_pUserProfile->m_WD.m_nGridStyleHEdit));		// Horizontal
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
		m_pUniAttManager->SetAttributeUse(BODY_PART, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_SERIES_COUNT, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_IMAGE_COUNT, TRUE);
		m_pUniAttManager->SetAttributeUse(STUDY_DESCRIPTION, TRUE);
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
		m_nStudyAttributeOrder[10] = BODY_PART;
		m_nStudyAttributeOrder[11] = STUDY_SERIES_COUNT;
		m_nStudyAttributeOrder[12] = STUDY_IMAGE_COUNT;
		m_nStudyAttributeOrder[13] = STUDY_DESCRIPTION;
		//		m_nStudyAttributeOrder[14] = STUDY_INSTANCE_UID;
		//		m_nStudyAttributeOrder[15] = INSTITUTION_NAME;
	}

	int nID = -1;
	CUniAttribute* pAtt = NULL;
	for (int i = 0; i < m_nUseAttNum; i++)
	{
		nID = m_nStudyAttributeOrder[i];
		pAtt = m_pUniAttManager->GetAttribute(nID);
		m_pReportColumn[i] = m_wndExamList.AddColumn(new CXTPReportColumn(i, pAtt->m_strName, pAtt->m_nHeaderColumnWidth));
		if (pAtt->m_nID == STUDY_KEY)
		{
			m_pReportColumn[i]->SetVisible(FALSE);
		}
	}
	//SetTimer(100, 300, NULL);
	m_bInitialUpdated = TRUE;
}


void CExamListViewEdit::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
}


void CExamListViewEdit::OnSize(UINT nType, int cx, int cy)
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

CThumbView* CExamListViewEdit::GetThumbVL()
{
	CThumbView* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CThumbView*)m_pWorklistFrame->GetFormViewPointer(4);
	}
	return pView;
}

CThumbView* CExamListViewEdit::GetThumbVR()
{
	CThumbView* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CThumbView*)m_pWorklistFrame->GetFormViewPointer(5);
	}
	return pView;
}

CSearchViewEdit* CExamListViewEdit::GetSearchVEditL()
{
	CSearchViewEdit* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CSearchViewEdit*)m_pWorklistFrame->GetFormViewPointer(0);
	}
	return pView;
}

CSearchViewEdit* CExamListViewEdit::GetSearchVEditR()
{
	CSearchViewEdit* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CSearchViewEdit*)m_pWorklistFrame->GetFormViewPointer(1);
	}
	return pView;
}


// Handles clicking ReportControl row.
// If "Checked" item is clicked, change "Checked" attribute for current record
void CExamListViewEdit::OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	if (m_pWorklistFrame != NULL)
		m_pWorklistFrame->SetSelection(m_nViewLoc);

	TRACE(_T("Click on row %d, col %d\n"),
		pItemNotify->pRow->GetIndex(), pItemNotify->pColumn->GetItemIndex());
	if (pItemNotify->pRow->IsSelected())
	{
		int a = 0;
	}
	int nSelectIndex = pItemNotify->pRow->GetIndex();

	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;
	pRecords = m_wndExamList.GetRecords();


	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			if (nSelectIndex == i)
			{
				pRecord = pRow->GetRecord();
				pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
				strValue = pItem->GetValue();
				nValue = _tstoi64(strValue);
				m_nCurSelectedStudyKey = nValue;
				//m_pWorklistFrm->NotiFromView(EXAM_LIST_VIEW, LAST_SELECTED_VIEW);
			}
			nCount++;
		}
	}

	if (nValue > 0)
	{
		// build exam (only for image data) not load images -->>

		if (m_nViewLoc == 0)
		{
			pExamList = pBox->GetExamList(EDITL);
		}
		else
		{
			pExamList = pBox->GetExamList(EDITR);
		}
		pStudy = pExamList->GetStudy(nValue);
		if (pStudy != NULL)
		{
			//if (!pBox->IsOpenedStudy(pStudy->GetStudyKey()))
			{
				SetCursor(LoadCursor(NULL, IDC_WAIT));
				pFBM->BuildStudy(pStudy);

				if (pStudy->GetSeriesNum() == 0 && pStudy->m_StudyContent.m_nStudyLevel == 100)
				{
					BuildStudyMWL(pStudy);
				}

				LoadThumbnail(pStudy);
				if (m_nViewLoc == 0)
				{
					GetThumbVL()->SetStudy(pStudy);
					GetThumbVL()->m_pThumbWnd->ResetThumbImage();
					GetThumbVL()->m_pThumbWnd->SetStudy(pStudy);
					GetThumbVL()->m_pThumbWnd->UpdateWorklistThumbnailStatus();
					GetThumbVL()->m_pThumbWnd->SetThumbnailNum(pStudy->GetSeriesNum());
				}
				else
				{
					GetThumbVR()->SetStudy(pStudy);
					GetThumbVR()->m_pThumbWnd->ResetThumbImage();
					GetThumbVR()->m_pThumbWnd->SetStudy(pStudy);
					GetThumbVR()->m_pThumbWnd->UpdateWorklistThumbnailStatus();
					GetThumbVR()->m_pThumbWnd->SetThumbnailNum(pStudy->GetSeriesNum());
				}

				CSeries* pSeries = pStudy->GetSeries(0);
				if (pSeries != NULL)
				{
					CImageObject* pIO = pSeries->GetImageObject(0);
					pIO->m_ObjectContent.m_nWindowCenter;
					pIO->m_ObjectContent.m_nWindowWidth;
				}
			}
		} // --<<
		SetCursor(LoadCursor(NULL, IDC_ARROW));
	}
	if (nValue == 0) // viewer crash on preview wnd when select a exam > select history > click ctrl + selected ctrl
	{
		//	m_pWorklistFrm->UpdateImagePreview(NULL); // clear
	} // -----------------

}


void CExamListViewEdit::LoadThumbnail(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		int nCount = pStudy->GetSeriesNum();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				int nImageCount = pSeries->GetImageNum();
				for (int j = 0; j < nImageCount; j++)
				{
					CImageObject* pIO = pSeries->GetImageObject(j);
					if (pIO != NULL)
					{
						if (pIO->m_pUniThumb != NULL)
						{
							pIO->m_pUniThumb->CreateImage();
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
							strPath = strPath.Left(strPath.GetLength() - 3);
							strPath += L"jpg";
							pIO->m_pUniThumb->LoadThumbnailJPG(strPath);
						}
					}
				}
			}
		}
	}
}

void CExamListViewEdit::SetViewLoc(int nLoc)
{
	m_nViewLoc = nLoc; // 0 is left, 1 is right
}


BOOL CExamListViewEdit::DeleteExam()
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
	CMsgBox dlg(this);
	CString strMsg, strCap;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	pRows = m_wndExamList.GetRows();
	nCount = pRows->GetCount();

	strMsg = pBox->LS(MSG_DEL_IMAGE);
	strCap = pBox->LS(MSG_CAP_WARNING);
	int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);

	if (nRet == IDOK) // Delete Exam.
	{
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
		if(GetViewLoc()==0)
			pExamList = pBox->GetExamList(EDITL);
		else
			pExamList = pBox->GetExamList(EDITR);

		nCount = 0;
		nCount = nValueVector.size(); // Selected Exam
		if (nCount > 0 && pExamList != NULL)
		{
			for (int i = 0; i < nCount; i++)
			{
				__int64 nTempKey = 0;
				nTempKey = nValueVector.at(i);
				if (nTempKey > 0)
				{
					pStudy = pExamList->GetStudy(nTempKey);
					if (pStudy != NULL)
					{
						//strValue = pStudy->GetStudyContent(STUDY_KEY);
						//nValue = _tstoi64(strValue);
						//selectedKey = nValueVector.at(i);
						//if (nValue == selectedKey)
						//{
							// 1. Check the exam is opened.
						if (!pCapWnd->m_pCaptureBaseWnd->CheckStudyOpened(pStudy->GetStudyKey()))
						{
							int nSeries = pStudy->GetSeriesNum();
							for (int i = 0; i < nSeries; i++)
							{
								CSeries* pSeries = pStudy->GetSeries(i);
								CImageObject* pIO = pSeries->GetImageObject(0);
								if (pIO != NULL)
								{
									CString strLog;
									CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
									UniTrace(L"[CExamListViewEdit::DeleteExam()] Trying to delete image\n");
									if (DeleteFile(strPath) != 0) // success
									{
										UniTrace(L"[CExamListViewEdit::DeleteExam()] Successful to delete image : %s\n", strPath);
										strPath = strPath.Left(strPath.GetLength() - 3);

										strPath += L"jpg";
										if (DeleteFile(strPath) != 0) // delete thumbnail.
										{
											UniTrace(L"[CExamListViewEdit::DeleteExam()] Successful to delete thumbnail image : %s\n", strPath);
										}
										strPath = strPath.Left(strPath.GetLength() - 4);
										strPath = strPath + L"_O.dcm";
										DeleteFile(strPath);
									}
									else // fail to delete
									{
										UniTrace(L"[CExamListViewEdit::DeleteExam()] Fail to delete thumbnail image : %s\n", strPath);
										//DWORD dwError = GetLastError();
										//CMsgBox msg(this);
										//msg.MessageBox(pBox->LS(MSG_FAIL_DELETE), L"Warning", 1000, MB_OK | MB_ICONINFORMATION);
										//return FALSE;
									}
									//// 2. Change File name.
									//if (MoveFileEx(strPath, strPath + L".del", MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
									//{
									//	DWORD dwError = GetLastError();
									//	strLog.Format(L"Original image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strPath, strPath + L".del");
									//	UniTrace(strLog);
									//}
									//else
									//{
									//	strLog.Format(L"Original image moved to Error Folder: src-'%s' dest-'%s' \n", strPath, strPath + L".del");
									//	UniTrace(strLog);
									//}
								}
							}
							// 3. Delete Study. (Write delete log to find image to somewhere)
							if (pFBM->DeleteStudy(nTempKey) == FALSE)
							{
								dlg.MessageBox(pBox->LS(MSG_FAIL_DELETE_ON_DB), L"Warning", 1000, MB_OK | MB_ICONINFORMATION);
							}
							// 4. Refresh worklist.
							if(m_nViewLoc == 0)
								GetSearchVEditL()->OnBtnSearch();
							else
								GetSearchVEditR()->OnBtnSearch();
							//}
						}
						else
							dlg.MessageBox(pBox->LS(MSG_EXAM_OPENED), L"Warning", 1000, MB_OK | MB_ICONINFORMATION);
					}
				}
				nValue = 0;
				selectedKey = -1;
			}
		}
	}
	return TRUE;
}


XTPReportLineStyle CExamListViewEdit::GetReportLineStyle(int nStyle)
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


vector<__int64> CExamListViewEdit::CheckOnlySelectedExam()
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
					SetCursor(LoadCursor(NULL, IDC_ARROW));

				}
			}
		}
		nValue = -1;
		strValue.Empty();
	}
	return nValueVector;
}


BOOL CExamListViewEdit::EditInfo(BOOL bPermanent)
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
	if(GetViewLoc()==0)
		pExamList = pBox->GetExamList(EDITL);
	else
		pExamList = pBox->GetExamList(EDITR);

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
									CString strBDate;
									if (dlg.m_strBDate.GetLength() == 10)
									{
										strBDate.Format(L"%s%s%s", dlg.m_strBDate.Left(4), dlg.m_strBDate.Mid(5, 2), dlg.m_strBDate.Right(2));
									}
									(pIO)->EditPatientInformation(dlg.m_strPName, dlg.m_strPID, dlg.m_strACN, strBDate, dlg.m_strAge, pStudy->m_StudyContent.m_strPatientSex, dlg.m_strBodyPart, dlg.m_strStudyDesc);
								}
							}
							// 1. Update Database
							pFBM->UpdateStudyInfo(pStudy);
							// 4. Refresh worklist.
							if(GetViewLoc() == 0)
								GetSearchVEditL()->OnBtnSearch();
							else
								GetSearchVEditR()->OnBtnSearch();
						}
						else // Update Study Data on Database
						{
							// 1. Update Database
							pFBM->UpdateStudyInfo(pStudy);
							// 2. Refresh worklist.
							if (GetViewLoc() == 0)
								GetSearchVEditL()->OnBtnSearch();
							else
								GetSearchVEditR()->OnBtnSearch();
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


BOOL CExamListViewEdit::CreateNewExam()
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

	nCount = 0;
	pExamList = pBox->GetExamList(EDITL);
	nCount = pExamList->GetSize();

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
		}
		nValue = -1;
		strValue.Empty();
	}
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
					CString strPath, strDest, strSpoolDest;
					if (dlg.DoModal() == IDOK)
					{
						
						// Check partially selected or not.
						CThumbView* pThumbVL = GetThumbVL();
						int nSelectedNum = pThumbVL->GetThumbWnd()->GetSelectedWndNum();
						int nTotalThumb = pThumbVL->GetThumbWnd()->GetThumbNum();
						CString strStudyInstanceUID = pBox->GenStudyInstanceUID();
						for (int i = 0; i < nTotalThumb; i++)
						{
							CThumbImgWnd* pThumbImgWnd = pThumbVL->GetThumbWnd()->GetThumbImageWnd(i);
							if (pThumbImgWnd->m_bWndSelected == TRUE)
							{
								// make copy
								if (pThumbImgWnd->m_pSeries != NULL)
								{
									CImageObject* pIO = pThumbImgWnd->m_pSeries->GetImageObject(0);
									if (pIO != NULL)
									{
										strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
										strDest = strPath + L".new";
										// 1. Create Backup
										CopyFile(strPath, strDest, FALSE);
										// 2. Change Patient Information
										CString strBDate;
										if (dlg.m_strBDate.GetLength() != 10)
										{
											strBDate.Format(L"%s%s%s", dlg.m_strBDate.Left(4), dlg.m_strBDate.Mid(5, 2), dlg.m_strBDate.Right(2));
										}
										CString strSeriesInstanceUID = pBox->GenSeriesInstanceUID(strStudyInstanceUID);
										CString strSOPInstanceUID = pBox->GenSOPInstanceUID(strSeriesInstanceUID);
										(pIO)->EditPatientInformation(dlg.m_strPName, dlg.m_strPID, dlg.m_strACN, strBDate, dlg.m_strAge, pStudy->m_StudyContent.m_strPatientSex, dlg.m_strBodyPart, dlg.m_strStudyDesc, strStudyInstanceUID, strSeriesInstanceUID, strSOPInstanceUID);

										// 3. Move to Spool
										strSpoolDest = g_strSpoolDirectory + L"\\" + pIO->m_ObjectContent.m_strFilename;
										if (MoveFileEx(strPath, strSpoolDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
										{
											DWORD dwError = GetLastError();
											CString strLog;
											strLog.Format(L"Create new image : moving original to spool fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strPath, strPath);
											UniTrace(strLog);
											//g_LogManager.WriteLogEntry(1, strLog); // for developer
										}

										// 4. Rename backup image.
										if (MoveFileEx(strDest, strPath, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
										{
											DWORD dwError = GetLastError();
											CString strLog;
											strLog.Format(L"Create new image : Original image rename fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDest, strPath);
											UniTrace(strLog);
											//g_LogManager.WriteLogEntry(1, strLog); // for developer
										}
									}
								}
							}
						}
						// 4. Refresh worklist by Timer.
						SetTimer(100, 1500, NULL);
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

BOOL CExamListViewEdit::Copy()
{

	return TRUE;
}

BOOL CExamListViewEdit::Paste()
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

	nCount = 0;
	pExamList = pBox->GetExamList(EDITR);
	nCount = pExamList->GetSize();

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
		}
		nValue = -1;
		strValue.Empty();
	}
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
					CString strPath, strDest, strSpoolDest;
					strMsg = pBox->LS(MSG_PASTE_IMAGE);
					int nRet = dlg.MessageBoxW(strMsg, strCap, 0, MB_OKCANCEL, FALSE);
					if (nRet == IDOK)
					{

						// Check partially selected or not.
						CThumbView* pThumbVL = GetThumbVL();
						int nSelectedNum = pThumbVL->GetThumbWnd()->GetSelectedWndNum();
						int nTotalThumb = pThumbVL->GetThumbWnd()->GetThumbNum();

						CString strStudyInstanceUID = pStudy->m_StudyContent.m_strStudyInstanceUID;
						for (int i = 0; i < nTotalThumb; i++)
						{
							CThumbImgWnd* pThumbImgWnd = pThumbVL->GetThumbWnd()->GetThumbImageWnd(i);
							if (pThumbImgWnd->m_bWndSelected == TRUE)
							{
								// make copy
								if (pThumbImgWnd->m_pSeries != NULL)
								{
									CImageObject* pIO = pThumbImgWnd->m_pSeries->GetImageObject(0);
									if (pIO != NULL)
									{
										strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
										strDest = strPath + L".new";
										// 1. Create Backup
										CopyFile(strPath, strDest, FALSE);
										// 2. Change Patient Information
										CString strBDate;
										if (pStudy->m_StudyContent.m_strPatientBirthDate != 10)
										{
											strBDate.Format(L"%s%s%s", pStudy->m_StudyContent.m_strPatientBirthDate.Left(4), pStudy->m_StudyContent.m_strPatientBirthDate.Mid(5, 2), pStudy->m_StudyContent.m_strPatientBirthDate.Right(2));
										}
										CString strSeriesInstanceUID = pBox->GenSeriesInstanceUID(strStudyInstanceUID);
										CString strSOPInstanceUID = pBox->GenSOPInstanceUID(strSeriesInstanceUID);
										(pIO)->EditPatientInformation(
											pStudy->m_StudyContent.m_strPatientName, pStudy->m_StudyContent.m_strPatientID, 
											pStudy->m_StudyContent.m_strAccessNo, pStudy->m_StudyContent.m_strPatientBirthDate,
											pStudy->m_StudyContent.m_strPatientAge, pStudy->m_StudyContent.m_strPatientSex, 
											pStudy->m_StudyContent.m_strBodyPart, pStudy->m_StudyContent.m_strStudyDesc, 
											strStudyInstanceUID, strSeriesInstanceUID, strSOPInstanceUID);

										// 3. Move to Spool
										strSpoolDest = g_strSpoolDirectory + L"\\" + pIO->m_ObjectContent.m_strFilename;
										if (MoveFileEx(strPath, strSpoolDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
										{
											DWORD dwError = GetLastError();
											CString strLog;
											strLog.Format(L"Paste image : moving original to spool fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strPath, strPath);
											UniTrace(strLog);
											//g_LogManager.WriteLogEntry(1, strLog); // for developer
										}

										// 4. Rename backup image.
										if (MoveFileEx(strDest, strPath, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
										{
											DWORD dwError = GetLastError();
											CString strLog;
											strLog.Format(L"Paste image : Original image rename fail(ECODE-%d): src-'%s' dest-'%s'", dwError, strDest, strPath);
											UniTrace(strLog);
											//g_LogManager.WriteLogEntry(1, strLog); // for developer
										}
									}
								}
							}
						}
						// 4. Refresh worklist by Timer.
						SetTimer(100, 1500, NULL);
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



void CExamListViewEdit::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		if (GetViewLoc() == 0)
			GetSearchVEditL()->OnBtnSearch();
		else
			GetSearchVEditR()->OnBtnSearch();

		KillTimer(100);
	}
	CFormView::OnTimer(nIDEvent);
}

BOOL CExamListViewEdit::CheckSelectedExam()
{
	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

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

	if (m_nViewLoc == 0)
	{
		pExamList = pBox->GetExamList(EDITL);
	}
	else
	{
		pExamList = pBox->GetExamList(EDITR);
	}
	nCount = 0;
	nCount = pExamList->GetSize();
	nCount = nValueVector.size();
	//	if (nCount <= pBox->m_pUserProfile->m_BD.m_nAutoClose)
	//	{
	if (nCount> 0 && pExamList != NULL)
	{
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
						if (pStudy->m_StudyContent.m_nStudyLevel == 100)
						{
							PrepareStudy(pStudy);
						}
						else
						{
							BuildExam(pStudy);
						}
					}
				}
			}
			nValue = 0;
			selectedKey = -1;
		}
		else
		{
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
							if (pStudy->m_StudyContent.m_nStudyLevel == 100)
							{
								PrepareStudy(pStudy);
							}
							else
							{
								BuildExam(pStudy);
							}
							//else
							//{
							//	m_dequeExamOpen.push_back(pStudy);
							//}
						}
					}
				}
				nValue = 0;
				selectedKey = -1;
			}
		}
	}
	//	}
	//else
	//{
	//	CString strMsg;
	//	strMsg.Format(L"%s %d. %s", pBox->LS(MSG_EXAM_LIST_001), pBox->m_pUserProfile->m_BD.m_nAutoClose, pBox->LS(MSG_EXAM_LIST_002));

	//	CStudyManager* pActiveStudyList = NULL;
	//	pActiveStudyList = pBox->GetExamList(EXAM_Activated);
	//	if (pBox != NULL)
	//	{
	//		if (pActiveStudyList->GetSize() == 0)
	//		{
	//			CExamLoader* pExamLoader = NULL;
	//			pExamLoader = CExamLoader::GetInstance();
	//			pBox->m_pDummyStudy = new CStudy;
	//			pBox->m_pDummyStudy->SetDummyStudy(TRUE);
	//			pBox->m_pDummyStudy->m_StudyContent.m_nStudyKey = 999999999999;
	//			pActiveStudyList->AddStudy(pBox->m_pDummyStudy);
	//			pExamLoader->ViewExam(pBox->m_pDummyStudy);
	//		}
	//	}
	//	AfxMessageBox(strMsg);
	//	return FALSE;
	//}
	EndWaitCursor();
	return TRUE;
}
BOOL CExamListViewEdit::CheckSelectedExamMatch()
{
	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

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

	if (m_nViewLoc == 0)
	{
		pExamList = pBox->GetExamList(EDITL);
	}
	else
	{
		pExamList = pBox->GetExamList(EDITR);
	}
	nCount = 0;
	nCount = pExamList->GetSize();
	nCount = nValueVector.size();

	if (nCount> 0 && pExamList != NULL)
	{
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
						if (pStudy->m_StudyContent.m_nStudyLevel == 100)
						{
							PrepareMatch(pStudy);
						}
						else
						{
							return FALSE;
						}
					}
				}
			}
			nValue = 0;
			selectedKey = -1;
		}
		else
		{
			return FALSE;
			//for (int i = 0; i < nCount; i++)
			//{
			//	__int64 nTempKey = 0;
			//	nTempKey = nValueVector.at(i);
			//	if (nTempKey > 0)
			//	{
			//		pStudy = pExamList->GetStudy(nTempKey);
			//		if (pStudy != NULL)
			//		{
			//			strValue = pStudy->GetStudyContent(STUDY_KEY);
			//			nValue = _tstoi64(strValue);
			//			selectedKey = nValueVector.at(i);
			//			if (nValue == selectedKey)
			//			{
			//				if (pStudy->m_StudyContent.m_nStudyLevel == 100)
			//				{
			//					PrepareMatch(pStudy);
			//				}
			//				else
			//				{
			//					return FALSE;
			//				}
			//			}
			//		}
			//	}
			//	nValue = 0;
			//	selectedKey = -1;
			//}
		}
	}

	EndWaitCursor();
	return TRUE;
}

BOOL CExamListViewEdit::BuildExam(CStudy* pStudy)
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
		pFBM->BuildStudy(pStudy);
		if (m_nViewLoc == 0)
		{
			pExamLoader->OpenExam(pStudy->GetStudyKey(), EDITL);
		}
		else
		{
			pExamLoader->OpenExam(pStudy->GetStudyKey(), EDITR);
		}

		//Sleep(500);// give a little time to prepare fft filter.

		SetCursor(LoadCursor(NULL, IDC_ARROW));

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


BOOL CExamListViewEdit::PrepareStudy(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CPatient* pPatient = new CPatient;
	CPatient* pPatExist = NULL;
	CStudy*pCopyStudy = NULL;

	pPatient->m_strPatientID = pStudy->m_StudyContent.m_strPatientID;
	pPatient->m_strPatientName = pStudy->m_StudyContent.m_strPatientName;
	pPatient->m_strSex = pStudy->m_StudyContent.m_strPatientSex;
	pPatient->m_strAge = pStudy->m_StudyContent.m_strPatientAge;
	pPatient->m_strBirthdate = pStudy->m_StudyContent.m_strPatientBirthDate;

	if (pStudy != NULL)
	{
		pCopyStudy = new CStudy;

		pCopyStudy->Initialize();

		(*pCopyStudy) = (*pStudy);

		pCopyStudy->ResetToLoad(); // sort series & images

		BuildSeries(pCopyStudy);
	}
	else
	{
		delete pPatient;
		return FALSE;
	}

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	// Add to Patient Manager
	CPatientManager* pPatMan = NULL;
	pPatMan = pBox->GetPatientList(PAT_TYPE::PACT);
	if (pPatMan->AddPatient(pPatient) == TRUE)
	{
		// Link CPatient and CStudy
		// Added
		pPatient->AddStudy(pCopyStudy);
		pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pPatient);
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}
	else
	{
		// Link CPatient and CStudy
		pPatExist = pPatMan->GetPatient(pPatient->m_strPatientID);
		pPatExist->AddStudy(pCopyStudy);
		delete pPatient;
		pPatient = pPatExist;
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}

	pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pCopyStudy->GetSeries(0));
	pCapWnd->m_pCaptureStatusWnd->SetStudy(pCopyStudy);

	//pCapWnd->m_pCaptureStatusWnd->SetStudyWnd(pStudyWnd);

	Sleep(500);// give a little time to prepare fft filter.

	// Close Dummy
	pCapWnd->m_pCaptureBaseWnd->ClosePatient(L"DUMMY");
	((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_HIDE);
	return TRUE;
}


BOOL CExamListViewEdit::PrepareMatch(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CPatient* pPatient = new CPatient;
	CPatient* pPatExist = NULL;
	CStudy*pCopyStudy = NULL;

	pPatient->m_strPatientID = pStudy->m_StudyContent.m_strPatientID;
	pPatient->m_strPatientName = pStudy->m_StudyContent.m_strPatientName;
	pPatient->m_strSex = pStudy->m_StudyContent.m_strPatientSex;
	pPatient->m_strAge = pStudy->m_StudyContent.m_strPatientAge;
	pPatient->m_strBirthdate = pStudy->m_StudyContent.m_strPatientBirthDate;

	if (pStudy != NULL)
	{
		pCopyStudy = new CStudy;

		pCopyStudy->Initialize();

		(*pCopyStudy) = (*pStudy);

		pCopyStudy->ResetToLoad(); // sort series & images

		//BuildSeries(pCopyStudy);
	}
	else
	{
		delete pPatient;
		return FALSE;
	}

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	// Add to Patient Manager
	CPatientManager* pPatMan = NULL;
	pPatMan = pBox->GetPatientList(PAT_TYPE::PACT);
	if (pPatMan->AddPatient(pPatient) == TRUE)
	{
		// Link CPatient and CStudy
		// Added
		pPatient->AddStudy(pCopyStudy);
		pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pPatient);
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}
	else
	{
		// Link CPatient and CStudy
		pPatExist = pPatMan->GetPatient(pPatient->m_strPatientID);
		pPatExist->AddStudy(pCopyStudy);
		delete pPatient;
		pPatient = pPatExist;
		pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pCopyStudy);
	}

	pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pCopyStudy->GetSeries(0));
	pCapWnd->m_pCaptureStatusWnd->SetStudy(pCopyStudy);

	//pCapWnd->m_pCaptureStatusWnd->SetStudyWnd(pStudyWnd);

	Sleep(500);// give a little time to prepare fft filter.

	// Close Dummy
	pCapWnd->m_pCaptureBaseWnd->ClosePatient(L"DUMMY");
	((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_HIDE);
	return TRUE;
}




CSeries* CExamListViewEdit::BuildSeries(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CSeries* pSeries = NULL;
	CString strUID;
	vector<CSpc>* pSPC = NULL;
	vector<pair<__int64, CString>>* pPS = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);
	int nCount = 0;

	CString strStudyDesc = pStudy->m_StudyContent.m_strStudyDesc;
	CString strProcCode = pStudy->m_StudyContent.m_strProcedureCode;
	
	if (pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc == TRUE)
		pFBM->GetScheduledProcedureCodebyDesc(strStudyDesc, FALSE);
	else
		pFBM->GetScheduledProcedureCode(strProcCode, FALSE);
	
	int nSize = pBox->m_pUserProfile->m_vPairSPC.size();
	if (nSize == 1)
	{
		pFBM->GetProcedureLinkedSPC(pSPC->at(0).m_nKey);
		pPS = &(pBox->m_pUserProfile->m_vPairPS);
		nCount = pPS->size();
	}

	for (int i = 0; i < nCount; i++)
	{
		pSeries = new CSeries;
		pSeries->Initialize();

		pSeries->m_SeriesContent.m_nSeriesKey = 210000000 + (pBox->m_nIndexSeriesKey++);
		pSeries->m_SeriesContent.m_nSeriesNo = 100 * (i + 1);
		pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
		pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;
		strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), i + 1);
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
		pSeries->m_SeriesContent.m_nImageCount = 1;
		pSeries->m_SeriesContent.m_strSeriesDesc = pPS->at(i).second;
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

CImageObject*		CExamListViewEdit::BuildImageObject(CSeries* pSeries, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = NULL;
	pImageObject = new CImageObject;

	pImageObject->m_ObjectContent.m_nObjectKey = 310000000 + (pBox->m_nIndexObjectKey++);
	pImageObject->m_ObjectContent.m_nStudyKey = pSeries->m_SeriesContent.m_nStudyKey;
	pImageObject->m_ObjectContent.m_nSeriesKey = pSeries->m_SeriesContent.m_nSeriesKey;
	pImageObject->m_ObjectContent.m_nImageKey = 410000000 + (pBox->m_nIndexImageKey++);;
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

CImageObject*		CExamListViewEdit::BuildImageAttribute(CImageObject* pIO, int nIndex)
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


void CExamListViewEdit::OnReportItemDBClick(NMHDR * pNotifyStruct, LRESULT * result)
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

void CExamListViewEdit::OnChangeStatusOrder()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;

	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			m_nCurSelectedStudyKey = nValue;
			nValueVector.push_back(nValue);
		}
	}
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	nCount = nValueVector.size();
	for (int i = 0; i < nCount; i++)
	{
		nValue = nValueVector[i];
		pFBM->UpdateStudyLevel(nValue, 100);
	}
	if (m_nViewLoc == 0)
	{
		GetSearchVEditL()->OnBtnSearch();
	}
	else
	{
		GetSearchVEditR()->OnBtnSearch();
	}
	//UpdateView();
}


void CExamListViewEdit::OnChangeStatusExam()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;

	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			m_nCurSelectedStudyKey = nValue;
			nValueVector.push_back(nValue);
		}
	}
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	nCount = nValueVector.size();
	for (int i = 0; i < nCount; i++)
	{
		nValue = nValueVector[i];
		pFBM->UpdateStudyLevel(nValue, 200);
	}
	if (m_nViewLoc == 0)
	{
		GetSearchVEditL()->OnBtnSearch();
	}
	else
	{
		GetSearchVEditR()->OnBtnSearch();
	}
}


void CExamListViewEdit::OnChangeStatusSent()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;

	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			m_nCurSelectedStudyKey = nValue;
			nValueVector.push_back(nValue);
		}
	}
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	nCount = nValueVector.size();
	for (int i = 0; i < nCount; i++)
	{
		nValue = nValueVector[i];
		pFBM->UpdateStudyLevel(nValue, 300);
	}
	if (m_nViewLoc == 0)
	{
		GetSearchVEditL()->OnBtnSearch();
	}
	else
	{
		GetSearchVEditR()->OnBtnSearch();
	}
}


void CExamListViewEdit::OnChangeStatusSentFail()
{
	// TODO: 여기에 명령 처리기 코드를 추가합니다.
	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;

	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			m_nCurSelectedStudyKey = nValue;
			nValueVector.push_back(nValue);
		}
	}
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	nCount = nValueVector.size();
	for (int i = 0; i < nCount; i++)
	{
		nValue = nValueVector[i];
		pFBM->UpdateStudyLevel(nValue, 400);
	}
	if (m_nViewLoc == 0)
	{
		GetSearchVEditL()->OnBtnSearch();
	}
	else
	{
		GetSearchVEditR()->OnBtnSearch();
	}
}

// When user does a right click on row with a group name, generate popup menu
// Procedure contains handlers of pressing all buttons in popup menu
void CExamListViewEdit::OnReportItemRClick(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	if (!pItemNotify->pRow)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;
	pRecords = m_wndExamList.GetRecords();


	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			m_nCurSelectedStudyKey = nValue;
			nValueVector.push_back(nValue);
			nCount++;
		}
	}

	CPoint ptMouse;
	CMenu menu, *pMenu = NULL;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	::GetCursorPos(&ptMouse);
	menu.LoadMenuW(IDR_MENU2);
	pMenu = menu.GetSubMenu(1);

	pMenu->TrackPopupMenu(TPM_LEFTALIGN | TPM_LEFTBUTTON, ptMouse.x, ptMouse.y, this);

}

//////////////////////////////////////////////////////////////////////////////////////////////////


CStudy* CExamListViewEdit::BuildStudyMWL(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CExamLoader* pExamLoader = CExamLoader::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CString strAcn;
	pStudy->Initialize();

	__int64 nSPCKey = -1;
	vector<pair<__int64, CString>> proc;
	if (pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc == TRUE)
		pFBM->GetScheduledProcedureCodeByDesc(pStudy->m_StudyContent.m_strStudyDesc, nSPCKey);
	else
		pFBM->GetScheduledProcedureCode(pStudy->m_StudyContent.m_strProcedureCode, nSPCKey);

	pFBM->GetProcedureLinkedSPC(nSPCKey, proc);

	int nSeriesNum = proc.size();
	if (nSeriesNum > 0)
	{
		pStudy->m_StudyContent.m_nImageCount = nSeriesNum;
		pStudy->m_StudyContent.m_nSeriesCount = nSeriesNum;
		pStudy->m_StudyContent.m_nStudyLevel = STS_MWL;
		BuildSeriesMWL(pStudy, proc);
	}
	return pStudy;
}

CSeries* CExamListViewEdit::BuildSeriesMWL(CStudy* pStudy, vector<pair<__int64, CString>>& proc)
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
		CImageObject* pIO = BuildImageObjectMWL(pSeries, i);
		BuildImageAttributeMWL(pIO, i);
		pStudy->AddSeries(pSeries);
	}
	return pSeries;
}

CImageObject*		CExamListViewEdit::BuildImageObjectMWL(CSeries* pSeries, int nIndex)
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

CImageObject*		CExamListViewEdit::BuildImageAttributeMWL(CImageObject* pIO, int nIndex)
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


void CExamListViewEdit::SelectRow(__int64 nStudyKey)
{
	CUniFBManager* pFBM = NULL;
	CUniDataBox* pBox = NULL;

	CString strValue;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CXTPReportRecords *pRecords = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;

	__int64 nCount = 0, nValue = -1, selectedKey = -1;
	vector<__int64> nValueVector;

	pRows = m_wndExamList.GetRows();
	nCount = pRows->GetCount();

	if (nStudyKey > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			pRow = pRows->GetAt(i);

			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			nValue = _tstoi64(strValue);
			if (i == 0)
			{
				pRow->SetSelected(FALSE);
			}
			if (nValue == nStudyKey)
			{
				pRow->SetSelected(TRUE);
				pRows->SetFocusedRowIndex(i);
				OnSelectReportItemClick();
				break;
			}
			nValue = -1;
		}
	}
}
void CExamListViewEdit::OnSelectReportItemClick()
{


	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	CStudyManager* pExamList = NULL;
	CStudy* pStudy = NULL;

	if (m_pWorklistFrame != NULL)
		m_pWorklistFrame->SetSelection(m_nViewLoc);

	CXTPReportRecords *pRecords;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	vector<__int64> nValueVector;
	pRecords = m_wndExamList.GetRecords();


	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	int nCount = 0;
	__int64 nValue = 0;
	pRows = m_wndExamList.GetRows();
	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		if (pRow->IsSelected())
		{
			CString strValue;

//			if (nSelectIndex == i)
			{
				pRecord = pRow->GetRecord();
				pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
				strValue = pItem->GetValue();
				nValue = _tstoi64(strValue);
				m_nCurSelectedStudyKey = nValue;
				//m_pWorklistFrm->NotiFromView(EXAM_LIST_VIEW, LAST_SELECTED_VIEW);
			}
			nCount++;
		}
	}

	if (nValue > 0)
	{
		// build exam (only for image data) not load images -->>

		if (m_nViewLoc == 0)
		{
			pExamList = pBox->GetExamList(EDITL);
		}
		else
		{
			pExamList = pBox->GetExamList(EDITR);
		}
		pStudy = pExamList->GetStudy(nValue);
		if (pStudy != NULL)
		{
			//if (!pBox->IsOpenedStudy(pStudy->GetStudyKey()))
			{
				SetCursor(LoadCursor(NULL, IDC_WAIT));
				pFBM->BuildStudy(pStudy);

				if (pStudy->GetSeriesNum() == 0 && pStudy->m_StudyContent.m_nStudyLevel == 100)
				{
					BuildStudyMWL(pStudy);
				}

				LoadThumbnail(pStudy);
				if (m_nViewLoc == 0)
				{
					GetThumbVL()->m_pThumbWnd->ResetThumbImage();
					GetThumbVL()->m_pThumbWnd->SetStudy(pStudy);
					GetThumbVL()->m_pThumbWnd->UpdateWorklistThumbnailStatus();
					GetThumbVL()->m_pThumbWnd->SetThumbnailNum(pStudy->GetSeriesNum());
				}
				else
				{
					GetThumbVR()->m_pThumbWnd->ResetThumbImage();
					GetThumbVR()->m_pThumbWnd->SetStudy(pStudy);
					GetThumbVR()->m_pThumbWnd->UpdateWorklistThumbnailStatus();
					GetThumbVR()->m_pThumbWnd->SetThumbnailNum(pStudy->GetSeriesNum());
				}

				CSeries* pSeries = pStudy->GetSeries(0);
				if (pSeries != NULL)
				{
					CImageObject* pIO = pSeries->GetImageObject(0);
					pIO->m_ObjectContent.m_nWindowCenter;
					pIO->m_ObjectContent.m_nWindowWidth;
				}
			}
		} // --<<
		SetCursor(LoadCursor(NULL, IDC_ARROW));
	}
	if (nValue == 0) // viewer crash on preview wnd when select a exam > select history > click ctrl + selected ctrl
	{
		//	m_pWorklistFrm->UpdateImagePreview(NULL); // clear
	} // -----------------

}