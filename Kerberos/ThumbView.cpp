// ThumbView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ThumbView.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "ThumbWnd.h"
#include "ThumbImgWnd.h"
#include "UniImageManager.h"
#include "UniImage.h"
#include "UniWorklistFrame.h"
#include "SearchView.h"
#include "ExamListView.h"
#include "SearchViewEdit.h"
#include "ExamListViewEdit.h"
#include "EditFrame.h"
// CThumbView



IMPLEMENT_DYNCREATE(CThumbView, CFormView)

CThumbView::CThumbView()
	: CFormView(IDD_THUMB_VIEW)
{

	m_pStudy = NULL;
	m_rtThumbWnd = CRect(0, 0, 0, 0);
	m_bInitialized = FALSE;
	m_nThumbHeight = 100;
	m_pWorklistFrameEdit = NULL;
	m_pWorklistFrame = NULL;
	m_pThumbImageManager = NULL;
	m_nViewLoc = 0;
}

CThumbView::~CThumbView()
{
}

void CThumbView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CThumbView, CFormView)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
END_MESSAGE_MAP()


// CThumbView 진단입니다.

#ifdef _DEBUG
void CThumbView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CThumbView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CThumbView 메시지 처리기입니다.
BOOL CThumbView::RecalThumbWndRect(CRect rtClient)
{
	if (rtClient.Height() != 0 && rtClient.Width() != 0)
	{
		//if (m_pStudy != NULL)
		//{
		//	m_nThumbHeight = 70;
		//}
		m_rtThumbWnd.SetRect(rtClient.left, rtClient.top, rtClient.right, rtClient.Height());
		return TRUE;
	}
	return FALSE;
}

BOOL CThumbView::SetThumbnail(CStudy* pStudy)
{
	int nSeries = 0;
	if (pStudy == NULL)
	{
		if (m_pStudy != NULL)
		{
			m_pThumbWnd->SetThumbnailNum(m_pStudy->GetSeriesNum());
			nSeries = m_pStudy->GetSeriesNum();
			for (int i = 0; i < nSeries; i++)
			{
				CSeries* pSeries = m_pStudy->GetSeries(i);
				AddThumbImage(pSeries->GetImageObject(0)->m_pUniImage);
			}
			SetThumbImage();
		}
		else
			return FALSE;
	}
	else
	{
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			AddThumbImage(pSeries->GetImageObject(0)->m_pUniImage);
		}
		SetThumbImage();
	}
	return TRUE;
}

BOOL CThumbView::AddThumbImage(CUniImage* pUniImage)
{
	if (m_pThumbImageManager != NULL && pUniImage != NULL)
	{
		if (m_pThumbImageManager->AddImage(pUniImage) == FALSE)
		{
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CThumbView::SetThumbImage()
{
	if (m_pThumbImageManager != NULL)
	{
		if (m_pThumbImageManager->GetImageNum() > 0)
		{
			m_pThumbWnd->SetUniImageManager(m_pThumbImageManager);
			m_pThumbWnd->Invalidate(FALSE);
		}
	}
	return TRUE;
}
BOOL CThumbView::Clean()
{
	POSITION pos = NULL;
	if (m_pThumbImageManager != NULL) // manager is refer
	{
		// becasue deleteall() UniImageManager delete all image but thumbnail only refer not copy.
		m_pThumbImageManager->m_pUniImageList->RemoveAll();
		delete m_pThumbImageManager->m_pUniImageList;
		m_pThumbImageManager->m_pUniImageList = NULL;
		delete m_pThumbImageManager;
		m_pThumbImageManager = NULL;
	}
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->Clean();
		m_pThumbWnd->DestroyWindow();
		delete m_pThumbWnd;
		m_pThumbWnd = NULL;
	}

	return TRUE;
}

int CThumbView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CFormView::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_pThumbWnd = new CThumbWnd(2); // for worklist

	if (m_pThumbWnd != NULL)
	{
		if (m_pStudy != NULL)
			m_pThumbWnd->SetThumbnailNum(m_pStudy->GetSeriesNum());

		m_pThumbWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1234, NULL);
	}
	m_bInitialized = TRUE;
	return 0;
}


void CThumbView::OnDestroy()
{
	CFormView::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}


void CThumbView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
}


void CThumbView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		GetClientRect(&rt);
		RecalThumbWndRect(rt);
		if (m_pThumbWnd != NULL)
		{
			m_pThumbWnd->MoveWindow(m_rtThumbWnd);
		}
		//Invalidate(FALSE);
	}
}

CSearchView* CThumbView::GetSearchV()
{
	CSearchView* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CSearchView*)m_pWorklistFrame->GetFormViewPointer(0);
	}
	return pView;
}

CExamListView* CThumbView::GetExamListV()
{
	CExamListView* pView = NULL;
	if (m_pWorklistFrame != NULL)
	{
		pView = (CExamListView*)m_pWorklistFrame->GetFormViewPointer(1);
	}
	return pView;
}

CSearchViewEdit* CThumbView::GetSearchVEditL()
{
	CSearchViewEdit* pView = NULL;
	if (m_pWorklistFrameEdit != NULL)
	{
		pView = (CSearchViewEdit*)m_pWorklistFrameEdit->GetFormViewPointer(0);
	}
	return pView;
}

CSearchViewEdit* CThumbView::GetSearchVEditR()
{
	CSearchViewEdit* pView = NULL;
	if (m_pWorklistFrameEdit != NULL)
	{
		pView = (CSearchViewEdit*)m_pWorklistFrameEdit->GetFormViewPointer(1);
	}
	return pView;
}

CExamListViewEdit* CThumbView::GetExamListVEditL()
{
	CExamListViewEdit* pView = NULL;
	if (m_pWorklistFrameEdit != NULL)
	{
		pView = (CExamListViewEdit*)m_pWorklistFrameEdit->GetFormViewPointer(2);
	}
	return pView;
}

CExamListViewEdit* CThumbView::GetExamListVEditR()
{
	CExamListViewEdit* pView = NULL;
	if (m_pWorklistFrameEdit != NULL)
	{
		pView = (CExamListViewEdit*)m_pWorklistFrameEdit->GetFormViewPointer(3);
	}
	return pView;
}


BOOL CThumbView::ChangeSeriesOrder(CSeries* pSeries, int nUpDown)
{
	if (m_pStudy != NULL && pSeries != NULL)
	{
		int nCount = 0, nIndex = -1;
		nCount = m_pStudy->GetSeriesNum();

		// Check current position
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeriesT = m_pStudy->GetSeries(i);
			if (pSeriesT == pSeries)
			{
				nIndex = i;
				break;
			}
		}
		if (nUpDown == 0) // UP
		{
			if (nIndex == 0) return FALSE;
			else
			{
				m_pStudy->SeriesUp(nIndex);
			}
		}
		else // DOWN
		{
			if (nIndex == nCount - 1) return FALSE;
			else
			{
				m_pStudy->SeriesDown(nIndex);
			}
		}
		return TRUE;
	}
	return FALSE; // Move Fail.
}



void CThumbView::ResetCurImgRecv()
{
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum(), nIndex = 0;
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				pSeries->SetCurImageReceive(FALSE);
			}
		}
	}
}

void CThumbView::SetCurImgRecv(CSeries* pSeries)
{
	ResetCurImgRecv();
	if (pSeries != NULL)
	{
		pSeries->SetCurImageReceive(TRUE);
		m_pThumbWnd->SetSelection(pSeries);
	}
}

void CThumbView::SetStudy(CStudy* pStudy)
{
	m_pStudy = pStudy;
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->SetStudy(pStudy);
	}
}

void CThumbView::ResetThumbImage()
{
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->ResetThumbImage();
	}
}

void CThumbView::UpdateWorklistThumbnailStatus()
{
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->UpdateWorklistThumbnailStatus();
	}
}

void CThumbView::SetEditMode(BOOL bSet)
{
	m_pThumbWnd->SetThumbEdit(bSet);
}