#include "stdafx.h"
#include "UniPatientTabControl.h"
#include "StudyWnd.h"
#include "UniDataBox.h"
#include "StudyManager.h"
#include "Study.h"
#include "MainFrm.h"
#include "MasterWnd.h"
//#include "ExamLoader.h"
#include "Definition.h"
#include "Patient.h"
#include "PatientWnd.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureImageProcessView.h"
#include "ProcessWnd.h"
#include "CaptureBaseWnd.h"
#include "CaptureStatusWnd.h"


CUniPatientTabControl::CUniPatientTabControl()
{
}


CUniPatientTabControl::~CUniPatientTabControl()
{
}

void CUniPatientTabControl::OnItemClick(CXTPTabManagerItem* pItem)
{
	int a = 0;
	CString str = pItem->GetCaption();
	//pItem->SetCaption(_T("selected"));
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	int nIndex = pItem->GetIndex();
	SetCurSel(nIndex);

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	
	CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
	if (pPatientWnd != NULL && !pPatientWnd->m_pPatient->IsDummy())
	{
		CXTPTabManagerItem* pItem =  pPatientWnd->m_wndTabCtrl.GetSelectedItem();
		CStudyWnd* pStudyWnd = (CStudyWnd*)(this->FromHandle(pItem->GetHandle()));
		CStudy* pStudy = pStudyWnd->m_pStudy;
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(pStudy);
		//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudyWnd(pStudyWnd);
		pCapWnd->m_pCaptureStatusWnd->SetStudy(pStudy);

		CSeries* pSeries = pStudy->GetSeries(pStudy->m_nCurSeriesNo);
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeries);
		
		if (pBox->m_pUserProfile->m_VD.m_bSetDetWhenStudyTabClick == TRUE)
		{
			pStudyWnd->FindandSetCurImgRecv();
		}
	}
}


void CUniPatientTabControl::OnNavigateButtonClick(UINT nID)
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
void CUniPatientTabControl::OnNavigateButtonClick(CXTPTabManagerNavigateButton* pButton)
{
	//OnNavigateButtonClick(pButton->GetID());
	CXTPTabManagerItem* pItem = pButton->GetItem();
	int nCount = 0;		__int64 nStudyKey = -1;

	CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;
	CPatientManager* pActivePatientList = NULL;
	CString strPID;

	pBox = CUniDataBox::GetInstance();

	if (pButton->GetID() == xtpTabNavigateButtonClose)
	{
		if (pItem != NULL)
		{
			nCount = pItem->GetIndex();
			
			// Delete Routine
			CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pPatientWnd != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bAutoSendCloseExam == TRUE)
				{
					pPatientWnd->SaveAll();
				}
				// Add Close Study routine
				strPID = pPatientWnd->m_pPatient->m_strPatientID;
				
				//////////////////////////////////////////////////////

				pPatientWnd->CloseAllStudy();

				//////////////////////////////////////////////////////
				if (IsWindow(pPatientWnd->GetSafeHwnd()))
				{
					pItem->SetVisible(FALSE);
					pPatientWnd->DestroyWindow();
				}
				delete pPatientWnd;
				pPatientWnd = NULL;

				//////////////////////////////////////////////////////
				// Delete all study data
				pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
				if (pActivePatientList != NULL)
				{
					pActivePatientList->DeletePatient(strPID);
				}
				//////////////////////////////////////////////////////


			}
			DeleteItem(nCount);

		}
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
	}
	int nPatientWnd = GetItemCount();
	if (nPatientWnd == 0)
	{
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->OpenDummyTimer();
	}
}

BEGIN_MESSAGE_MAP(CUniPatientTabControl, CXTPTabControl)
	ON_WM_DESTROY()
	//ON_WM_PAINT()
	ON_WM_PAINT()
END_MESSAGE_MAP()

BOOL CUniPatientTabControl::DeleteAllTabItem()
{
	int nCount = 0;
	//__int64 nStudyKey = -1;
	nCount = GetItemCount();
	CXTPTabManagerItem* pItem = NULL;
	CUniDataBox* pBox = NULL;
	CStudyManager* pActiveStudyList = NULL;
	CPatientManager* pActivePatientList = NULL;
	
	// Hide all tab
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
		CPatient* pPatient = NULL;
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
			pPatient = pPatientWnd->m_pPatient;
			if (pPatientWnd != NULL)
			{
				pPatientWnd->CloseAllStudy();
				if (IsWindow(pPatientWnd->GetSafeHwnd()))
				{
					pPatientWnd->DestroyWindow();
				}
				delete pPatientWnd;
				pPatientWnd = NULL;
			}
			DeleteItem(i);

			//////////////////////////////////////////////////////
			// Delete all study data
			pBox = CUniDataBox::GetInstance();
			pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
			if (pActivePatientList != NULL)
			{
				if(pPatient != NULL)
					pActivePatientList->DeletePatient(pPatient->m_strPatientID);
			}
			//////////////////////////////////////////////////////
		}
	}
	//if (pBox != NULL)
	//	pBox->m_pDummyStudy = NULL;

	//if (GetItemCount() == 0)
	//{
	//	ShowWindow(SW_HIDE);
	//}

	return TRUE;
}

BOOL CUniPatientTabControl::DeleteAllSelectedPatientTabItem(CString strPatientID)
{

	return TRUE;
}

void CUniPatientTabControl::OnDestroy()
{
	CXTPTabControl::OnDestroy();

	// TODO: Add your message handler code here
	DeleteAllTabItem();
}

void CUniPatientTabControl::PageUpDown(BOOL bUP)
{
	int nCount = 0;
	nCount = GetItemCount();
	CXTPTabManagerItem* pItem = NULL;
	for (int i = 0; i < nCount; i++)
	{
		pItem = GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pPatientWnd != NULL)
			{
				;// pStudyWnd->PageUpDown(bUP);
			}
		}
	}
}

BOOL CUniPatientTabControl::CloseCurPatient()
{
	__int64 nStudyKey = -1;
	int nIndex = GetCurSel(), nCount = 0;
	CXTPTabManagerItem* pItem = GetItem(nIndex);
	nCount = GetItemCount();
	CString strPID;
	if (pItem != NULL)
	{
		nCount = pItem->GetIndex();
		// Delete Routine
		CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
		
		if (pPatientWnd != NULL)
		{
			strPID = pPatientWnd->m_pPatient->m_strPatientID;

			pPatientWnd->CloseAllStudy();
			
			if (IsWindow(pPatientWnd->GetSafeHwnd()))
			{
				pItem->SetVisible(FALSE);
				pPatientWnd->DestroyWindow();
			}
			delete pPatientWnd;
			pPatientWnd = NULL;

			CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
			pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
		}
		
		//////////////////////////////////////////////////////
		// Delete all study data
		CUniDataBox* pBox = NULL;
		CStudyManager* pActiveStudyList = NULL;
		CPatientManager* pActivePatientList = NULL;
		pBox = CUniDataBox::GetInstance();
		pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
		if (pActivePatientList != NULL)
		{
			pActivePatientList->DeletePatient(strPID);
		}
		//////////////////////////////////////////////////////
		DeleteItem(nCount);
	}
	
	int nPatientWnd = GetItemCount();
	if (nPatientWnd == 0)
	{
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->OpenDummyTimer();
	}
	return TRUE;
}



BOOL CUniPatientTabControl::ClosePatient(int nIndex)
{
	CXTPTabManagerItem* pItem = GetItem(nIndex);

	int nCount = 0;
	__int64 nStudyKey = -1;
	nCount = GetItemCount();
	CString strPID;
	if (pItem != NULL)
	{
		nCount = pItem->GetIndex();
		// Delete Routine
		CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
		if (pPatientWnd != NULL)
		{


			strPID = pPatientWnd->m_pPatient->m_strPatientID;
			pPatientWnd->CloseAllStudy();
			if (IsWindow(pPatientWnd->GetSafeHwnd()))
			{
				pPatientWnd->DestroyWindow();
			}
			delete pPatientWnd;
			pPatientWnd = NULL;

			CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
			pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
		}
		DeleteItem(nCount);
		//////////////////////////////////////////////////////
		// Delete all study data
		CUniDataBox* pBox = NULL;
		CStudyManager* pActiveStudyList = NULL;
		CPatientManager* pActivePatientList = NULL;
		pBox = CUniDataBox::GetInstance();
		pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
		if (pActivePatientList != NULL)
		{
			pActivePatientList->DeletePatient(strPID);
		}
		//////////////////////////////////////////////////////
	}
	int nPatientWnd = GetItemCount();
	if (nPatientWnd == 0)
	{
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->OpenDummyTimer();
		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
	}
	return TRUE;
}

// only delete study window
BOOL CUniPatientTabControl::ClosePatient(CString strPID)
{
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
			CPatientWnd* pPatientWnd = (CPatientWnd*)(this->FromHandle(pItem->GetHandle()));
			if (pPatientWnd != NULL)
			{
				if (strPID == pPatientWnd->m_pPatient->m_strPatientID)
				{
					pPatientWnd->CloseAllStudy();
					if (IsWindow(pPatientWnd->GetSafeHwnd()))
					{
						pPatientWnd->DestroyWindow();
					}
					delete pPatientWnd;
					pPatientWnd = NULL;
					DeleteItem(nCount);
					//////////////////////////////////////////////////////
					// Delete all study data
					CUniDataBox* pBox = NULL;
					CStudyManager* pActiveStudyList = NULL;
					CPatientManager* pActivePatientList = NULL;
					pBox = CUniDataBox::GetInstance();
					pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
					if (pActivePatientList != NULL)
					{
						pActivePatientList->DeletePatient(strPID);
					}
					//////////////////////////////////////////////////////
					break;
				}
				else
					continue;

				CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
				pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->ClearImageProcessingBoard();
			}
		}
	}
	int nPatientWnd = GetItemCount();
	if (nPatientWnd == 0)
	{
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->OpenDummyTimer();
	}
	return TRUE;
}

int CUniPatientTabControl::GetPatientNum()
{
	int nCount = GetItemCount();
	return nCount;
}

BOOL CUniPatientTabControl::DeleteActivePatient(CString strPID)
{
	//CUniDataBox* pBox = NULL;
	//CStudyManager* pActiveStudyList = NULL;
	//CPatientManager* pActivePatientList = NULL;
	//pBox = CUniDataBox::GetInstance();
	//pActivePatientList = pBox->GetPatientList(PAT_TYPE::PACT);
	//if (strPID.GetLength() > 0)
	//{
	//	CPatient* pPatient = NULL;
	//	pPatient = pActivePatientList->DeletePatient(strPID);
	//	if (pPatient == NULL)
	//	{
	//		return TRUE;
	//	}
	//}
	return FALSE;
}

void CUniPatientTabControl::RefreshPatientWndSize()
{
	int nSize = GetItemCount();
	for (int i = 0; i < nSize; i++)
	{
		CRect rt;
		CXTPTabManagerItem* pItem = GetItem(i);
		CXTPTabManager* pTabMan = pItem->GetTabManager();
		rt = pTabMan->GetClientRect();
		//rt = pItem->GetRect();
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				pPatientWnd->MoveWindow(rt);
				;//	pStudyWnd->RefreshStudyWnd();
			}
		}
	}
}

BOOL CUniPatientTabControl::DrawParentBackground(CDC* pDC, CRect rc)
{
//	CRect rt;
//	rt = rc;
//
//	CPen		pen, *poldpen = NULL;
//	CBrush brush, *poldbrush = NULL, brushTitle;
//
//	pen.CreatePen(PS_SOLID, 1, DEFAULT_BK_COL_VS2012);
//	brush.CreateSolidBrush(DEFAULT_BK_COL_VS2012);
////	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
//
//	//poldpen = pDC->SelectObject(&pen);
//	//poldbrush = pDC->SelectObject(&brush);
//	//pDC->Rectangle(&rt);
//
//	////rt = GetControlRect();
//
//	////pDC->Rectangle(&rt);
//
//	//pDC->SelectObject(poldbrush);
//	//pDC->SelectObject(poldpen);

	return TRUE;
}
void CUniPatientTabControl::DrawTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl)
{
	pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
}
//void CUniPatientTabControl::OnPaint()
//{
//	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CXTPTabControl::OnPaint()을(를) 호출하지 마십시오.

	
	//CRect rt;
	//CWnd::GetClientRect(rt);

	//CPen		pen, *poldpen = NULL;
	//CBrush brush, *poldbrush = NULL, brushTitle;

	//pen.CreatePen(PS_SOLID, 1, DEFAULT_BK_COL_VS2012);
	//brush.CreateSolidBrush(DEFAULT_BK_COL_VS2012);
	//

	//poldpen = pDC->SelectObject(&pen);
	//poldbrush = pDC->SelectObject(&brush);
	//pDC->Rectangle(&rt);
	//pDC->SelectObject(poldbrush);
	//pDC->SelectObject(poldpen);
//}
