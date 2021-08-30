#include "stdafx.h"
#include "UniStudyTabControl.h"
#include "StudyWnd.h"
#include "UniDataBox.h"
#include "StudyManager.h"
#include "Study.h"
#include "MainFrm.h"
#include "MasterWnd.h"
//#include "ExamLoader.h"
#include "Definition.h"
#include "Patient.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "ProcessWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureStatusWnd.h"
#include "CaptureImageProcessView.h"
#include "ThumbWnd.h"
#include "ThumbImgWnd.h"
#include "UniImage.h"
#include "ToolWnd.h"
CUniStudyTabControl::CUniStudyTabControl()
{
}


CUniStudyTabControl::~CUniStudyTabControl()
{
}

void CUniStudyTabControl::OnItemClick(CXTPTabManagerItem* pItem)
{
	int a = 0;
	CString str = pItem->GetCaption();
	//pItem->SetCaption(_T("selected"));
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nIndex = pItem->GetIndex();
	SetCurSel(nIndex);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	
	// setup slave index
	CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
	if (pStudyWnd != NULL)
	{
		CStudy* pStudy = pStudyWnd->m_pStudy;
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(pStudy);
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudyWnd(pStudyWnd);
		pCapWnd->m_pCaptureStatusWnd->SetStudy(pStudy);

		CSeries* pSeries = pStudy->GetSeries(pStudy->m_nCurSeriesNo);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeries);

		if(pBox->m_pUserProfile->m_VD.m_bSetDetWhenStudyTabClick == TRUE)
		{
			pStudyWnd->FindandSetCurImgRecv();
		}
	}
}


void CUniStudyTabControl::OnNavigateButtonClick(UINT nID)
{
	/*
	if (nID == xtpTabNavigateButtonClose)
	{
	CString str;
	int nIndex = GetCurSel();
	CXTPTabManagerItem* pItem = GetItem(nIndex);

	CSubWnd* pSubWnd = (CSubWnd*)(this->FromHandle(pItem->GetHandle()));
	int nWndNum = pSubWnd->m_nWndNum;
	str.Format(_T("%d view is deleted"), nWndNum);
	AfxMessageBox(str);
	DeleteItem(nIndex);
	}
	*/
}

// When the close button of study tab is clicked.
void CUniStudyTabControl::OnNavigateButtonClick(CXTPTabManagerNavigateButton* pButton)
{
	//OnNavigateButtonClick(pButton->GetID());
	CXTPTabManagerItem* pItem = pButton->GetItem();
	int nCount = 0;		__int64 nStudyKey = -1;
	CString strPatID;

	CUniDataBox* pBox = NULL;
	CPatient* pPat = NULL;
	CPatientManager* pActPatList = NULL;
	CStudyManager* pStudyList = NULL;

	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	if (pButton->GetID() == xtpTabNavigateButtonClose)
	{
		if (pItem != NULL)
		{
			SetActive(TRUE);

			nCount = pItem->GetIndex();
			// Delete Routine
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			
			nStudyKey = pStudyWnd->m_pStudy->m_StudyContent.m_nStudyKey;
			strPatID = pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID;

			if (pStudyWnd != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bAutoSendCloseExam == TRUE)
				{
					//pCapWnd->m_pToolWnd->OnSave();
					pCapWnd->m_pToolWnd->Save(pStudyWnd);
				}				

				pStudyWnd->DestoryAllSeriesWnd();
				if (IsWindow(pStudyWnd->GetSafeHwnd()))
				{
					pItem->SetVisible(FALSE);
					pStudyWnd->DestroyWindow();
				}
				delete pStudyWnd;
				pStudyWnd = NULL;
			}
			DeleteItem(nCount);

			//////////////////////////////////////////////////////
			// Delete all study data
			pBox = CUniDataBox::GetInstance();
			pActPatList = pBox->GetPatientList(PAT_TYPE::PACT);
			pPat = pActPatList->GetPatient(strPatID);
			pStudyList = pPat->GetStudyManager();
			pStudyList->DeleteStudy(nStudyKey);
			//////////////////////////////////////////////////////
			//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(NULL);
			pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(NULL);
			pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
			pCapWnd->m_pCaptureStatusWnd->SetStudy(NULL);
			//////////////////////////////////////////////////////
			// Delete Patient.
			int nCount = GetItemCount();
			if (nCount < 1)
			{
				pCapWnd->m_pCaptureBaseWnd->ClosePatient(strPatID);

				pActPatList->DeletePatient(strPatID);
			}
		}
	}

	//if (GetItemCount() == 0)
	//{
	//	ShowWindow(SW_HIDE);
	//}
}

BEGIN_MESSAGE_MAP(CUniStudyTabControl, CXTPTabControl)
	ON_WM_DESTROY()
	//ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CUniStudyTabControl::DeleteAllTabItem()
{
	int nCount = 0;
	__int64 nStudyKey = -1;
	nCount = GetItemCount();
	CXTPTabManagerItem* pItem = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;

	for (int i = 0; i < nCount; i++)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			pItem->SetVisible(FALSE);
			pItem = NULL;
		}
	}

	for (int i = nCount - 1; i >= 0; i--)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pStudyWnd != NULL)
			{
				nStudyKey = pStudyWnd->GetStudyKey();
				pStudyWnd->DestoryAllSeriesWnd();
				if (IsWindow(pStudyWnd->GetSafeHwnd()))
				{
					pStudyWnd->DestroyWindow();
				}
				delete pStudyWnd;
				pStudyWnd = NULL;
			}
			DeleteItem(i);

			//////////////////////////////////////////////////////
			// Delete all study data
			//pBox = CUniDataBox::GetInstance();
			//pActiveStudyList = pBox->GetExamList(EXAM_Activated);
			//if (nStudyKey > 0)
			//{
			//	CStudy* pStudyToClose = NULL;
			//	pStudyToClose = pActiveStudyList->DeleteStudy(nStudyKey);
			//	if (pStudyToClose != NULL)
			//	{
			//		CStudyManager* pStudyClose = pBox->GetExamList(EXAM_CLOSE);
			//		pStudyClose->AddStudy(pStudyToClose);
			//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetTimer(WM_CLOSE_STUDY, 3000, 0);
			//	}
			//}
			//////////////////////////////////////////////////////
		}
	}
	//if (pBox != NULL)
	//	pBox->m_pDummyStudy = NULL;

	if (GetItemCount() == 0)
	{
		ShowWindow(SW_HIDE);
	}
	//////////////////////////////////////////////////////
	// Delete all study data
	/*	CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;

	pBox = CUniDataBox::GetInstance();
	pActiveStudyList = pBox->GetExamList(EXAM_Activated);
	if (pActiveStudyList->GetSize() > 0)
	{
	pActiveStudyList->DeleteAllStudy();
	}
	*/
	//////////////////////////////////////////////////////
	return TRUE;
}

BOOL CUniStudyTabControl::DeleteAllSelectedPatientTabItem(CString strPatientID)
{
	//int nCount = 0;
	//__int64 nStudyKey = -1;
	//nCount = GetItemCount();
	//CXTPTabManagerItem* pItem = NULL;
	//for (int i = nCount - 1; i >= 0; i--)
	//{
	//	pItem = GetItem(i);
	//	if (pItem != NULL)
	//	{
	//		CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
	//		if (pStudyWnd != NULL)
	//		{
	//			if (pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID != strPatientID)
	//				continue;

	//			nStudyKey = pStudyWnd->GetStudyKey();
	//			pStudyWnd->DestoryAllSeriesWnd();
	//			if (IsWindow(pStudyWnd->GetSafeHwnd()))
	//			{
	//				pStudyWnd->DestroyWindow();
	//			}
	//			delete pStudyWnd;
	//			pStudyWnd = NULL;
	//		}
	//		DeleteItem(i);

	//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetScoutStudy();
	//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetPrintStudy();
	//////////////////////////////////////////////////////
	// Delete all study data
	/*CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;

	pBox = CUniDataBox::GetInstance();
	pActiveStudyList = pBox->GetExamList(EXAM_Activated);
	if (nStudyKey > 0)
	{
	CStudy* pStudyToClose = NULL;
	pStudyToClose = pActiveStudyList->DeleteStudy(nStudyKey);
	if (pStudyToClose != NULL)
	{
	CStudyManager* pStudyClose = pBox->GetExamList(EXAM_CLOSE);
	pStudyClose->AddStudy(pStudyToClose);
	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetTimer(WM_CLOSE_STUDY, 3000, 0);
	}
	}
	*/
	//////////////////////////////////////////////////////
	//	}
	//}
	//if (GetItemCount() == 0)
	//{
	//	ShowWindow(SW_HIDE);
	//}
	return TRUE;
}

void CUniStudyTabControl::OnDestroy()
{
	CXTPTabControl::OnDestroy();

	// TODO: Add your message handler code here
	DeleteAllTabItem();
}

void CUniStudyTabControl::KillPlayTimer()
{
	int nCount = 0;
	nCount = GetItemCount();
	CXTPTabManagerItem* pItem = NULL;
	for (int i = 0; i < nCount; i++)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pStudyWnd != NULL)
			{
				;// pStudyWnd->KillPlayTimer();
			}
		}
	}
}

void CUniStudyTabControl::PageUpDown(BOOL bUP)
{
	int nCount = 0;
	nCount = GetItemCount();
	CXTPTabManagerItem* pItem = NULL;
	for (int i = 0; i < nCount; i++)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pStudyWnd != NULL)
			{
				;// pStudyWnd->PageUpDown(bUP);
			}
		}
	}
}
//void CUniStudyTabControl::OnPaint()
//{
//	CPaintDC dc(this); // device context for painting
//	// TODO: Add your message handler code here
//	// Do not call CXTPTabControl::OnPaint() for painting messages
//
//}

BOOL CUniStudyTabControl::CloseCurStudy()
{
	__int64 nStudyKey = -1;
	int nIndex = GetCurSel(), nCount = 0;
	CXTPTabManagerItem* pItem = GetItem(nIndex);
	nCount = GetItemCount();

	//CXTPTabManagerItem* pItem = pButton->GetItem();
//	int nCount = 0;		__int64 nStudyKey = -1;
	CString strPatID;

	CUniDataBox* pBox = NULL;
	CPatient* pPat = NULL;
	CPatientManager* pActPatList = NULL;
	CStudyManager* pStudyList = NULL;

	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));


	if (pItem != NULL)
	{
		nCount = pItem->GetIndex();
		// Delete Routine
		CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
		if (pStudyWnd != NULL)
		{
			int a = 0;
			nStudyKey = pStudyWnd->GetStudyKey();
			pStudyWnd->DestoryAllSeriesWnd();
			
			if (IsWindow(pStudyWnd->GetSafeHwnd()))
			{
				pItem->SetVisible(FALSE);
				pStudyWnd->DestroyWindow();
			}
			delete pStudyWnd;
				pStudyWnd = NULL;
		}
		DeleteItem(nCount);


		//////////////////////////////////////////////////////
		// Delete all study data
		pBox = CUniDataBox::GetInstance();
		pActPatList = pBox->GetPatientList(PAT_TYPE::PACT);
		pPat = pActPatList->GetPatient(strPatID);
		pStudyList = pPat->GetStudyManager();
		pStudyList->DeleteStudy(nStudyKey);
		//////////////////////////////////////////////////////
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(NULL);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(NULL);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
		pCapWnd->m_pCaptureStatusWnd->SetStudy(NULL);
		//////////////////////////////////////////////////////
		// Delete Patient.
		int nCount = GetItemCount();
		if (nCount < 1)
		{
			pCapWnd->m_pCaptureBaseWnd->ClosePatient(strPatID);

			pActPatList->DeletePatient(strPatID);
		}
		//////////////////////////////////////////////////////
	}


	if (GetItemCount() == 0)
	{
		ShowWindow(SW_HIDE);
	}
	return TRUE;
}

BOOL CUniStudyTabControl::CloseCurPatientStudy(CString strPatientID)
{
	__int64 nStudyKey = -1;
	int nIndex = 0, nCount = 0;
	CXTPTabManagerItem* pItem = NULL;//GetItem(nIndex);
	CString strCurPatientID;
	nCount = GetItemCount();
	vector<int> vIndex;

	for (int i = 0; i < nCount; i++)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			nIndex = pItem->GetIndex();

			// Delete Routine
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pStudyWnd != NULL)
			{
				;
				//nStudyKey = pStudyWnd->GetStudyKey();
				//strCurPatientID = pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID;
				//if (strCurPatientID == strPatientID)
				//{
				//	pItem->SetVisible(FALSE);
				//	vIndex.push_back(nIndex);
				//	pStudyWnd->DestoryAllSeriesWnd();
				//	if (IsWindow(pStudyWnd->GetSafeHwnd()))
				//	{
				//		pStudyWnd->DestroyWindow();
				//	}
				//	delete pStudyWnd;
				//	pStudyWnd = NULL;

				//}
			}
		}
	}
	// Remove Item after delition of wnds because Index of item is decreased by deletion of Item.
	//int nSize = vIndex.size();
	//if (nSize > 0)
	//{
	//	for (int i = 0; i < nSize; i++)
	//	{
	//		int nIndex = 0;
	//		nIndex = vIndex[nSize - 1 - i];
	//		DeleteItem(nIndex);
	//	}
	//}

	return TRUE;
}


BOOL CUniStudyTabControl::CloseStudy(int nIndex)
{
	CXTPTabManagerItem* pItem = GetItem(nIndex);

	CString strPatID;
	CUniDataBox* pBox = NULL;
	CPatient* pPat = NULL;
	CPatientManager* pActPatList = NULL;
	CStudyManager* pStudyList = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	int nCount = 0;
	__int64 nStudyKey = -1;
	nCount = GetItemCount();

	if (pItem != NULL)
	{
		nCount = pItem->GetIndex();
		// Delete Routine
		CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
		if (pStudyWnd != NULL)
		{
			
			nStudyKey = pStudyWnd->GetStudyKey();
			pStudyWnd->DestoryAllSeriesWnd();
			if (IsWindow(pStudyWnd->GetSafeHwnd()))
			{
				pStudyWnd->DestroyWindow();
			}
			delete pStudyWnd;
			pStudyWnd = NULL;
		}
		DeleteItem(nCount);
		//////////////////////////////////////////////////////
		// Delete study data
		pBox = CUniDataBox::GetInstance();
		pActPatList = pBox->GetPatientList(PAT_TYPE::PACT);
		pPat = pActPatList->GetPatient(strPatID);
		pStudyList = pPat->GetStudyManager();
		pStudyList->DeleteStudy(nStudyKey);
		//////////////////////////////////////////////////////
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(NULL);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(NULL);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
		pCapWnd->m_pCaptureStatusWnd->SetStudy(NULL);
		//////////////////////////////////////////////////////
		// Delete Patient.
		int nCount = GetItemCount();
		if (nCount < 1)
		{
			pCapWnd->m_pCaptureBaseWnd->ClosePatient(strPatID);

			pActPatList->DeletePatient(strPatID);
		}

	}


	if (GetItemCount() == 0)
	{
		ShowWindow(SW_HIDE);
	}
	return TRUE;
}

// only delete study window
BOOL CUniStudyTabControl::CloseStudy(__int64 nStudyKey)
{
	CString strPatID;
	CUniDataBox* pBox = NULL;
	CPatient* pPat = NULL;
	CPatientManager* pActPatList = NULL;
	CStudyManager* pStudyList = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	for (int nIndex = 0; nIndex < GetItemCount(); nIndex++)
	{
		CXTPTabManagerItem* pItem = GetItem(nIndex);

		int nCount = 0;
		__int64 nStudyKeyTemp = -1;
		nCount = GetItemCount();

		if (pItem != NULL)
		{
			nCount = pItem->GetIndex();
			// Delete Routine
			CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pStudyWnd != NULL)
			{
				nStudyKeyTemp = pStudyWnd->GetStudyKey();
				 if (nStudyKey == nStudyKeyTemp)
				 {
					pStudyWnd->DestoryAllSeriesWnd();
					 if (IsWindow(pStudyWnd->GetSafeHwnd()))
					 {
						pStudyWnd->DestroyWindow();
					 }
					 delete pStudyWnd;
					 pStudyWnd = NULL;
					 DeleteItem(nCount);
					 //////////////////////////////////////////////////////
					 // Delete  study data
					 pBox = CUniDataBox::GetInstance();
					 pActPatList = pBox->GetPatientList(PAT_TYPE::PACT);
					 pPat = pActPatList->GetPatient(strPatID);
					 pStudyList = pPat->GetStudyManager();
					 pStudyList->DeleteStudy(nStudyKey);
					 //////////////////////////////////////////////////////
					// pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(NULL);
					 pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(NULL);
					 pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
					 pCapWnd->m_pCaptureStatusWnd->SetStudy(NULL);
					 //////////////////////////////////////////////////////
					 // Delete Patient.
					 int nCount = GetItemCount();
					 if (nCount < 1)
					 {
						 pCapWnd->m_pCaptureBaseWnd->ClosePatient(strPatID);

						 pActPatList->DeletePatient(strPatID);
					 }

					 break;
				 }
				 else
				 continue;
			}
		}

	}


	if (GetItemCount() == 0)
	{
		ShowWindow(SW_HIDE);
	}
	return TRUE;
}

int CUniStudyTabControl::GetStudyNum()
{
	int nCount = GetItemCount();
	return nCount;
}

BOOL CUniStudyTabControl::DeleteActiveStudy(__int64 nStudyKey)
{
	CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;

	pBox = CUniDataBox::GetInstance();
	//pActiveStudyList = pBox->GetExamList(EXAM_Activated);
	//if (nStudyKey > 0)
	//{
	//	CStudy* pStudyToClose = NULL;
	//	pStudyToClose = pActiveStudyList->DeleteStudy(nStudyKey);
	//	if (pStudyToClose != NULL)
	//	{
	//		CStudyManager* pStudyClose = pBox->GetExamList(EXAM_CLOSE);
	//		pStudyClose->AddStudy(pStudyToClose);
	//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetTimer(WM_CLOSE_STUDY, 3000, 0);
	//	}
	//}
	return TRUE;
}

void CUniStudyTabControl::RefreshStudySize()
{
	int nSize = GetItemCount();
	for (int i = 0; i < nSize; i++)
	{
		CRect rt;
		//CWnd::GetClientRect(&rt);

		CXTPTabManagerItem* pItem = GetItem(i);
		CXTPTabManager* pTabMan = pItem->GetTabManager();
		rt = pTabMan->GetClientRect();
		//rt = pItem->GetRect();
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)FromHandle(pItem->GetHandle());
			if (pStudyWnd != NULL)
			{
				//pStudyWnd->MoveWindow(rt);
				;//	pStudyWnd->RefreshStudyWnd();
			}
		}
	}
}
BOOL CUniStudyTabControl::DrawParentBackground(CDC* pDC, CRect rc)
{
	CRect rt;
	rt = rc;

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, 1, DEFAULT_BK_COL_VS2012);
	brush.CreateSolidBrush(DEFAULT_BK_COL_VS2012);
	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rt);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);
	return TRUE;
}
void CUniStudyTabControl::DrawTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl)
{
	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
}

void CUniStudyTabControl::DrawNavigateButton(CDC* pDC,	CXTPTabManagerNavigateButton* pButton,	CRect& rc)
{
	rc.InflateRect(10, 10, 10, 10);
	pButton->SetRect(rc);
	pButton->Draw(pDC);
}