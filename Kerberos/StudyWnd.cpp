// StudyWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StudyWnd.h"
#include "definition.h"
#include "ThumbWnd.h"
#include "resource.h"
#include "ImageWnd.h"
#include "UniImageManager.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "MainFrm.h"
#include "ToolWnd.h"
#include "SeriesWnd.h"
#include "UniImage.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "ProcessWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "CaptureImageProcessView.h"
#include "ExamLoader.h"
#include "MsgBox.h"
#include "ExportDlg.h"
#include "FavoriteToolbar.h"
#include "ACrop.h"
#include "ImageWnd.h"
#include "AnnotationManager.h"
#include "CaptureDetectorStatusWnd.h"

// CStudyWnd
extern CString g_strTempImage;

IMPLEMENT_DYNAMIC(CStudyWnd, CWnd)

CStudyWnd::CStudyWnd()
{
	m_nOutline = 1;
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	m_nDefaultSeriesWndNo = 1;
	m_bInitialized = FALSE;
	m_nRow = 1;
	m_nCol = 1;

	m_rtThumbWnd.SetRect(0, 0, 0, 0);

	m_pThumbWnd = NULL;
	m_pThumbImageManager = NULL;
	m_pStudy = NULL;
	m_nCurSeries = 0;
	m_nCurSeriesWnd = 0;
	m_nSlaveIndex = 0;

	m_nThumbHeight = pBox->m_pUserProfile->m_VD.m_nThumbnailHeight;
	m_nThumbType = 1; // vertical
	m_pCurProcedure = NULL;
	m_bCrop = FALSE;

	m_pFavoriteToolbar = NULL;
	m_nFavoriteWidth = 0;
	m_pUniImageMarking = NULL;
}

CStudyWnd::~CStudyWnd()
{
}


BEGIN_MESSAGE_MAP(CStudyWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CStudyWnd 메시지 처리기입니다.


BOOL CStudyWnd::Clean()
{
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->DestoryAllImageWnd();
		if (IsWindow(m_pThumbWnd->GetSafeHwnd()))
		{
			m_pThumbWnd->DestroyWindow();
		}
		delete m_pThumbWnd;
		m_pThumbWnd = NULL;
	}
	if (m_pThumbImageManager != NULL)
	{
		if (m_pThumbImageManager->m_pUniImageList != NULL)
		{
			m_pThumbImageManager->m_pUniImageList->RemoveAll();
			delete m_pThumbImageManager->m_pUniImageList;
			m_pThumbImageManager->m_pUniImageList = NULL;
		}
		delete m_pThumbImageManager;
		m_pThumbImageManager = NULL;
	}
	m_SeriesWndList.RemoveAll();

	KillTimer(100);

	return TRUE;
}



int CStudyWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	m_pThumbWnd = new CThumbWnd;
	if (m_pThumbWnd != NULL)
	{
		m_pThumbWnd->m_nType = m_nThumbType;
		m_pThumbWnd->m_szThumbnail = CSize(130, 130);
		m_pThumbWnd->SetThumbnailNum(m_pStudy->GetSeriesNum());
		m_pThumbWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1234, NULL);
	}

	CSeriesWnd* pSeriesWnd = NULL;

	for (int i = 0; i < m_nDefaultSeriesWndNo; i++)
	{
		pSeriesWnd = new CSeriesWnd;
		pSeriesWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 12345+i, NULL);
		pSeriesWnd->m_nSeriesWndNo = i;
		AddSeriesWnd(pSeriesWnd);
	}

	m_SeriesLayout.SetImageRow(m_nRow);
	m_SeriesLayout.SetImageCol(m_nCol);

	CRect rt;
	GetClientRect(&rt);
	RecalThumbWndRect(rt);
	RecalSeriesWndRect(rt);

	m_bCrop = FALSE;
	m_bInitialized = TRUE;
	m_pThumbImageManager = new CUniImageManager;

	//if (m_pFavoriteToolbar == NULL)
	//{
	//	m_pFavoriteToolbar = new CFavoriteToolbar;
	//	m_pFavoriteToolbar->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 33015, NULL);
	//}

	SetTimer(100, 1000, NULL);
	return 0;
}


void CStudyWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}


void CStudyWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CStudyWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
}


void CStudyWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		CSeriesWnd* pSeriesWnd = NULL;
		GetClientRect(&rt);
		//rt.bottom -= 2;

		RecalThumbWndRect(rt);
		RecalSeriesWndRect(rt);

		for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			rtResult = m_SeriesLayout.GetImageRect(i);
			//rtResult.DeflateRect(3, 3);
			if (pSeriesWnd != NULL)
			{
				pSeriesWnd->MoveWindow(&rtResult);
			}
		}
		if (m_pThumbWnd != NULL)
		{
			m_pThumbWnd->MoveWindow(m_rtThumbWnd);
		}
		//Invalidate(FALSE);
//		m_pFavoriteToolbar->MoveWindow(GetFavoriteRect(rt), FALSE);
	}
}
void CStudyWnd::DrawBasicWnd(CPaintDC* pDC)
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
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}


BOOL CStudyWnd::AddThumbImage(CUniImage* pUniImage)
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

// 통합시 변경 필요
BOOL CStudyWnd::CreateThumbImage(CUniImageManager* pUniImageManager)
{
	if (pUniImageManager != NULL)
	{
		int nCount = pUniImageManager->GetImageNum();

		for (int i = 0; i < nCount; i++)
		{
			CUniImage* pUniImage = pUniImageManager->GetUniImage(i);
			if (pUniImage != NULL)
			{
				AddThumbImage(pUniImage);
			}
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SetThumbImage()
{
	if (m_pThumbImageManager != NULL)
	{
		if (m_pThumbImageManager->GetImageNum() > 0)
		{
			// Assign Thumbnail Image(CUniImage) to Each Image Wnd
			m_pThumbWnd->SetUniImageManager(m_pThumbImageManager);
			m_pThumbWnd->Invalidate(FALSE);
		}
	}
	return TRUE;
}

BOOL CStudyWnd::RecalThumbWndRect(CRect rtClient)
{
	if (m_nThumbType == 1)
	{
		if(rtClient.Height() != 0 && rtClient.Width() != 0)
		{
			m_rtThumbWnd.SetRect(rtClient.left, rtClient.top, m_nThumbHeight, rtClient.bottom);
			return TRUE;
		}
	}
	else
	{
		if (rtClient.Height() != 0 && rtClient.Width() != 0)
		{
			m_rtThumbWnd.SetRect(rtClient.left, rtClient.top, rtClient.right, m_nThumbHeight);
			return TRUE;
		}
	}
	
	return FALSE;
}

BOOL CStudyWnd::RecalSeriesWndRect(CRect rtClient)
{
	CRect rt;
	if (m_nThumbType == 1)
	{
		if (rtClient.Height() != 0 && rtClient.Width() != 0)
		{
			rt = rtClient;
			rt.left = rt.left + m_nThumbHeight;
			rt.right  -= m_nFavoriteWidth;
			m_SeriesLayout.RecalLayout(rt);
			return TRUE;
		}
	}
	else
	{
		if (rtClient.Height() != 0 && rtClient.Width() != 0)
		{
			rt = rtClient;
			rt.top = rt.top + m_nThumbHeight;
			m_SeriesLayout.RecalLayout(rt);
			return TRUE;
		}
	}

	return FALSE;
}

void CStudyWnd::AddSeriesWnd(CSeriesWnd* pSeriesWnd)
{
	if (pSeriesWnd != NULL)
		m_SeriesWndList.AddTail((CObject*)pSeriesWnd);
}

CSeriesWnd* CStudyWnd::GetSeriesWnd(int nIndex)
{
	POSITION pos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			return pSeriesWnd;
		}
	}
	return NULL;
}

int CStudyWnd::GetSeriesWndNum()
{
	int nSize = 0;
	nSize = m_SeriesWndList.GetCount();
	return nSize;
}

BOOL CStudyWnd::DestorySeriesWnd(int nIndex)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;
	int nPosition = 0;
	while (pos)
	{
		oldpos = pos;
		pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
		if (nPosition++ == nIndex)
		{
			pSeriesWnd->DestroyWindow();
			m_SeriesWndList.RemoveAt(oldpos);
			return TRUE;
		}
	}
}

BOOL CStudyWnd::DestoryAllSeriesWnd()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;

	while (pos)
	{
		oldpos = pos;
		pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
		if (pSeriesWnd != NULL)
		{
			pSeriesWnd->DestoryAllImageWnd();
			if (IsWindow(pSeriesWnd->GetSafeHwnd()))
			{
				pSeriesWnd->DestroyWindow();
			}
			delete pSeriesWnd;
			pSeriesWnd = NULL;
		}
		m_SeriesWndList.RemoveAt(oldpos);
	}
	return TRUE;
}
// nRow = 0, nCol = 0 means that refresh with current layout. need to block crashing with print & annotation
BOOL CStudyWnd::ChangeSeriesLayout(int nRow, int nCol)
{
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		CSeriesWnd* pSeriesWnd = NULL;
		GetClientRect(&rt);
		rt.bottom -= 7;
		if (nRow < 1 || nCol < 1)
		{
			nRow = m_SeriesLayout.GetImageRow();
			nCol = m_SeriesLayout.GetImageCol();
		}
		m_SeriesLayout.SetImageRow(nRow);
		m_SeriesLayout.SetImageCol(nCol);

		RecalThumbWndRect(rt);
		RecalSeriesWndRect(rt);
		if (GetSeriesWndNum() == 1)
		{
			ExpandSeriesWnd(9);
		}
		for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			rtResult = m_SeriesLayout.GetImageRect(i);
			//rtResult.DeflateRect(3, 3);
			if (pSeriesWnd != NULL)
			{
				pSeriesWnd->MoveWindow(&rtResult);
			}
		}
		if (m_pThumbWnd != NULL)
		{
			m_pThumbWnd->MoveWindow(m_rtThumbWnd);
		}

		//		int nIndex = ((CMainFrame*)AfxGetMainWnd())->m_pToolWnd->m_SeriesCBLayoutManager.GetLayoutIndex(nRow, nCol);
		//		((CMainFrame*)AfxGetMainWnd())->m_pToolWnd->m_pComboSeriesLayout->SetCurSel(nIndex);
		//		((CMainFrame*)AfxGetMainWnd())->m_pToolWnd2->m_pComboSeriesLayout->SetCurSel(nIndex);
		Invalidate(FALSE);
	}
	return TRUE;
}

BOOL CStudyWnd::ChangeImageLayout(int nRow, int nCol, BOOL bReturn)
{
	if (m_bInitialized)
	{
		POSITION pos = NULL;
		pos = m_SeriesWndList.GetHeadPosition();
		CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
		if (nRow < 1 || nCol < 1)
		{
			nRow = pSeriesWnd->m_nRow;
			nCol = pSeriesWnd->m_nCol;
		}
		pSeriesWnd->ChangeImageLayout(nRow, nCol, bReturn);
		pSeriesWnd->SetUniImageWnd();
		//Invalidate(FALSE);
	}
	return TRUE;
}
// only use for 1 x 1 layout. 
BOOL CStudyWnd::ChangeImageLayout(int nRow, int nCol, int nSelectedImageNo, BOOL bReturn)
{
	if (m_bInitialized)
	{
		POSITION pos = NULL;
		pos = m_SeriesWndList.GetHeadPosition();
		CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
		if (nRow < 1 || nCol < 1)
		{
			nRow = pSeriesWnd->m_nRow;
			nCol = pSeriesWnd->m_nCol;
		}
		pSeriesWnd->ChangeImageLayout(nRow, nCol, bReturn);
		pSeriesWnd->SetUniImageWnd();

		if (pSeriesWnd->m_nRow == 1 && pSeriesWnd->m_nCol == 1)
		{
			CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
			int nCurImageNo = pImageWnd->m_pUniImage->m_pObjectContent->m_nImageNo;

			int nDiff = nSelectedImageNo - nCurImageNo; // nCurImageno will be smaller one than others from other windows. because 1 x 1.
			for (int i = 0; i < nDiff; i++)
			{
				pImageWnd = pSeriesWnd->GetImageWnd(0);
				if (nDiff > 0)
				{
					pSeriesWnd->PageDown();
				}
				else
				{
					pSeriesWnd->PageUp();
				}
			}
		}

		//Invalidate(FALSE);
	}
	return TRUE;
}


BOOL CStudyWnd::SetUniImageManager(CUniImageManager* pUniImageManager, int nSeriesIndex)
{
	if (nSeriesIndex > m_nDefaultSeriesWndNo) return FALSE;

	POSITION pos = NULL, oldpos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;
	int nIndex = 1;
	while (pos)
	{
		if (nIndex == nSeriesIndex)
		{
			pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
			if (pSeriesWnd != NULL)
			{
				pSeriesWnd->SetUniImageManager(pUniImageManager);
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CStudyWnd::SetStudy(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		// Set first series to first series wnd.
		m_pStudy = pStudy;
		int nSeries = pStudy->GetSeriesNum();
		//for (int i = 0; i < nSeries; i++)
		//{
		CSeries* pSeries = pStudy->GetSeries(0);

		POSITION pos = NULL;
		pos = m_SeriesWndList.GetHeadPosition();
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);

		// Only set series to first sereis wnd. 
		// Other series wnd may be set by manually with drag drop from thumbnail.
		pSeriesWnd->SetSeries(pSeries);

		int nRow = 2, nCol = 2;
		// use default or modality layout
		CString strModality;
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		if (m_pStudy != NULL)
		{
			/*strModality = m_pStudy->m_StudyContent.m_strModality;
			int nSize = pBox->m_pUserProfile->m_BD.m_vModalityLayout.size();
			for (int i = 0; i < nSize; i++)
			{
				CModalityLayout ml;
				ml = pBox->m_pUserProfile->m_BD.m_vModalityLayout.at(i);
				if (ml.strModality == strModality)
				{
					nRow = ml.m_nRow;
					nCol = ml.m_nCol;
					break;
				}
				else
				{
					nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
					nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
				}
			}*/
			nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
			nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
		
			pSeriesWnd->ChangeImageLayout(nRow, nCol);
			pSeriesWnd->SetUniImageWnd();

			// Set Series Desc Combo
			int nSeriesNo = m_pStudy->GetSeriesNum();
			pSeriesWnd->RemoveAllSeriesDesc();
			for (int i = 0; i < nSeriesNo; i++)
			{
				CSeries* pSeries = NULL;
				pSeries = m_pStudy->GetSeries(i);
				pSeriesWnd->SetSeriesDesc(pSeries->m_SeriesContent.m_strSeriesDesc);
			}
			pSeriesWnd->SetSeriesDesc(L"Merge Series");
			pSeriesWnd->SetCurSel(1);
			//--
			pSeriesWnd->Invalidate(TRUE);
			//}

			// for general viewing - thumbnail add
			LoadThumbnail();
			for (int i = 0; i < nSeries; i++)
			{
				CSeries* pSeries = m_pStudy->GetSeries(i);
				if (pSeries->m_pImageObjectList->GetCount() > 0)
				{
					//AddThumbImage(pSeries->GetImageObject(0)->m_pUniImage);
					AddThumbImage(pSeries->GetImageObject(0)->m_pUniThumb);
				}
			}
			SetThumbImage();
			// for image receive
			m_pThumbWnd->SetStudy(m_pStudy);
		}//
	}
	return TRUE;
}
BOOL CStudyWnd::SetStudyCompare(__int64 nMasterStudyKey, vector<CStudy*>& vStudyP)
{
	if (nMasterStudyKey > 0 && vStudyP.size() > 0)
	{
		if (m_pStudy != NULL)
		{
			m_pStudy->m_nStudyType = COMPARE_STUDY;
			/*
			for (int i = 0; i < vStudyP.size(); i++)
			{
			if (nMasterStudyKey != vStudyP[i]->m_StudyContent.m_nStudyKey)
			{
			m_pStudy->AddStudies(vStudyP[i]);
			}
			}*/
			int nSeries = m_pStudy->GetSeriesNum();
			//for (int i = 0; i < nSeries; i++)
			//{
			CSeries* pSeries = m_pStudy->GetSeries(0);

			POSITION pos = NULL;
			pos = m_SeriesWndList.GetHeadPosition();
			CSeriesWnd* pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);

			// Only set series to first sereis wnd. 
			// Other series wnd may be set by manually with drag drop from thumbnail.
			pSeriesWnd->SetSeries(pSeries);

			int nRow = 2, nCol = 2;
			// use default or modality layout
			CString strModality;
			CUniDataBox* pBox = NULL;
			pBox = CUniDataBox::GetInstance();
			if (m_pStudy != NULL)
			{
				//strModality = m_pStudy->m_StudyContent.m_strModality;
				//int nSize = pBox->m_pUserProfile->m_BD.m_vModalityLayout.size();
				//for (int i = 0; i < nSize; i++)
				//{
				//	CModalityLayout ml;
				//	ml = pBox->m_pUserProfile->m_BD.m_vModalityLayout.at(i);
				//	if (ml.strModality == strModality)
				//	{
				//		nRow = ml.m_nRow;
				//		nCol = ml.m_nCol;
				//		break;
				//	}
				//	else
				//	{
				//		nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
				//		nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
				//	}
				//}
				nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
				nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
			}//
			pSeriesWnd->ChangeImageLayout(nRow, nCol);
			pSeriesWnd->SetUniImageWnd();

			// Set Series Desc Combo
			int nSeriesNo = m_pStudy->GetSeriesNum();
			pSeriesWnd->RemoveAllSeriesDesc();
			for (int i = 0; i < nSeriesNo; i++)
			{
				CSeries* pSeries = NULL;
				pSeries = m_pStudy->GetSeries(i);
				pSeriesWnd->SetSeriesDesc(pSeries->m_SeriesContent.m_strSeriesDesc);
			}
			pSeriesWnd->SetSeriesDesc(L"Merge Series");
			pSeriesWnd->SetCurSel(0);
			//--
			pSeriesWnd->Invalidate(TRUE);
			//}

			// thumbnail add

			for (int i = 0; i < nSeries; i++)
			{
				CSeries* pSeries = m_pStudy->GetSeries(i);
				if (pSeries->m_pImageObjectList->GetCount() > 0)
					AddThumbImage(pSeries->GetImageObject(0)->m_pUniImage);
			}
			SetThumbImage();

			return TRUE;
		}
	}
	return FALSE;
}
BOOL CStudyWnd::SetSeriesLayout(int nRow, int nCol)
{
	POSITION pos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);

	return TRUE;
}

BOOL CStudyWnd::SetSeries(int nSeriesWndNo, int nSeriesNo)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (m_pStudy != NULL)
	{
		//if (m_bCrop == FALSE)
		{
			if (nSeriesNo >= 0 && nSeriesNo < 30)
			{
				CSeries* pSeries = NULL;
				pSeries = m_pStudy->GetSeries(nSeriesNo);
				if (pSeries != NULL)
				{
					CSeriesWnd* pSeriesWnd = GetSeriesWnd(nSeriesWndNo);
					pSeriesWnd->SetSeries(pSeries);
					pSeriesWnd->SetUniImageWnd();
					pSeriesWnd->Invalidate(TRUE);

					CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
					if (pImgWnd != NULL && pImgWnd->m_pUniImage != NULL)
					{
						if (pImgWnd->m_pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
						{
							pImgWnd->CreateCropBtn();

							pImgWnd->Invalidate();

							pImgWnd->m_pBtnCrop->Invalidate();
							pImgWnd->m_pBtnCropCancel->Invalidate();
						}
						else
						{
							pImgWnd->DestoryCropBtn();
							pImgWnd->Invalidate();
						}
					}
					// Set Series Desc Combo
					int nSeries = m_pStudy->GetSeriesNum();
					pSeriesWnd->RemoveAllSeriesDesc();
					for (int i = 0; i < nSeries; i++)
					{
						CSeries* pSeries = NULL;
						pSeries = m_pStudy->GetSeries(i);
						pSeriesWnd->SetSeriesDesc(pSeries->m_SeriesContent.m_strSeriesDesc);
					}
					pSeriesWnd->SetSeriesDesc(L"Merge Series");
					pSeriesWnd->SetCurSel(nSeriesNo + 1);

					CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
					pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeries);
				}
				m_nCurSeries = nSeriesNo;
				m_pStudy->m_nCurSeriesNo = nSeriesNo;

			}
		}
/*		else
		{
			CMsgBox msg(this);
			msg.MessageBox(pBox->LS(MSG_CROP_WARNING), L"Warning", 1000, MB_OK);
			return FALSE;
		}	*/	
		return TRUE;
	}
	return FALSE;
}

BOOL CStudyWnd::SetMergeSeries(int nSeriesWndNo, int nSeriesNo)
{
	CSeries* pSeries = NULL;
	CSeriesWnd* pSeriesWnd = NULL;
	int nCount = 0;
	if (m_pStudy != NULL)
	{
		nCount = m_pStudy->GetSeriesNum();
		pSeriesWnd = GetSeriesWnd(nSeriesWndNo);
		if (pSeriesWnd != NULL)
		{
			if (pSeriesWnd->ResetImageLink() == TRUE)
			{
				for (int i = 0; i < nCount; i++)
				{
					pSeries = m_pStudy->GetSeries(i);
					if (pSeries != NULL)
					{
						pSeriesWnd->SetMergeSeries(pSeries);

					}
				}
			}
		}
		pSeriesWnd->SetUniImageWnd();
		pSeriesWnd->Invalidate(TRUE);

		// Set Series Desc Combo
		int nSeries = m_pStudy->GetSeriesNum();
		pSeriesWnd->RemoveAllSeriesDesc();
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = NULL;
			pSeries = m_pStudy->GetSeries(i);
			pSeriesWnd->SetSeriesDesc(pSeries->m_SeriesContent.m_strSeriesDesc);
		}
		pSeriesWnd->SetSeriesDesc(L"Merge Series");
		pSeriesWnd->SetCurSel(nSeriesNo + 1);
		m_nCurSeries = nSeriesNo;
		m_pStudy->m_nCurSeriesNo = nSeriesNo;
		return TRUE;
	}
	return FALSE;
}
__int64 CStudyWnd::GetStudyKey()
{
	if (m_pStudy != NULL)
	{
		return m_pStudy->m_StudyContent.m_nStudyKey;
	}
	else
		return -1;
}


void CStudyWnd::KillPlayTimer()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
		if (pSeriesWnd != NULL)
		{
			pSeriesWnd->KillPlayTimer();
		}
	}
}

CSeriesWnd* CStudyWnd::GetCurSeriesWnd()
{
	return GetSeriesWnd(m_nCurSeriesWnd);
}

BOOL CStudyWnd::SaveImagePS(BOOL bDispMsg)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();

	//if (m_pStudy != NULL)
	//{
	//	POSITION posS = NULL, posI = NULL;
	//	posS = m_pStudy->m_pSeriesList->GetHeadPosition();
	//	while (posS)
	//	{
	//		CSeries* pSeries = (CSeries*)m_pStudy->m_pSeriesList->GetNext(posS);
	//		posI = pSeries->m_pImageObjectList->GetHeadPosition();
	//		while (posI)
	//		{
	//			CImageObject* pImageObject = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
	//			if (pImageObject->m_pUniImage->m_nUserControl > 0) // save only changed or modified by user separately
	//			{
	//				if (pFBM->SaveImagePS(pImageObject) == FALSE)
	//				{
	//					if (bDispMsg == TRUE)
	//					{
	//						CMsgBox msg(this);
	//						msg.MessageBox(pBox->LS(MSG_SAVE_FAIL), pBox->LS(MSG_SAVE_FAIL), 1500, MB_OK | MB_ICONINFORMATION);
	//					}
	//					return FALSE;
	//				}
	//			}
	//		}
	//	}
	//	if (m_pStudy->m_StudyContent.m_nStudyLevel < STL_REPORTED)
	//	{
	//		if (pFBM->SetStudyLevel(m_pStudy->m_StudyContent.m_nStudyKey, STL_CHECKED) == FALSE)
	//		{
	//			if (bDispMsg == TRUE)
	//			{
	//				CMsgBox msg(this);
	//				msg.MessageBox(pBox->LS(MSG_SAVE_FAIL), pBox->LS(MSG_SAVE_FAIL), 1500, MB_OK | MB_ICONINFORMATION);
	//			}
	//			return FALSE;
	//		}
	//	}
	//}
	//else
	//	return FALSE;

	//if (bDispMsg == TRUE)
	//{
	//	CMsgBox msg(this);
	//	msg.MessageBox(pBox->LS(MSG_SAVE_SUCCESS), pBox->LS(MSG_SAVE_SUCCESS), 1500, MB_OK | MB_ICONINFORMATION);
	//}
	return TRUE;
}

void CStudyWnd::PageUpDown(BOOL bUP)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_SeriesWndList.GetHeadPosition();
	CSeriesWnd* pSeriesWnd = NULL;
	while (pos)
	{
		oldpos = pos;
		pSeriesWnd = (CSeriesWnd*)m_SeriesWndList.GetNext(pos);
		if (pSeriesWnd != NULL)
		{
			if (bUP == TRUE)
			{
				pSeriesWnd->PageUp();
			}
			else
			{
				pSeriesWnd->PageDown();
			}
		}
	}
}

void CStudyWnd::ApplyLayout(CSeriesWnd* pSeriesWnd)
{
	int nRow = 2, nCol = 2;
	// use default or modality layout
	CString strModality;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//if (((CStudyWnd*)GetParent())->m_pStudy != NULL)
	if (m_pStudy != NULL)
	{
		/*strModality = m_pStudy->m_StudyContent.m_strModality;
		int nSize = pBox->m_pUserProfile->m_BD.m_vModalityLayout.size();
		for (int i = 0; i < nSize; i++)
		{
			CModalityLayout ml;
			ml = pBox->m_pUserProfile->m_BD.m_vModalityLayout.at(i);
			if (ml.strModality == strModality)
			{
				nRow = ml.m_nRow;
				nCol = ml.m_nCol;
				break;
			}
			else
			{
				nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
				nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
			}
		}*/
		nRow = pBox->m_pUserProfile->m_BD.m_nDefaultRow;
		nCol = pBox->m_pUserProfile->m_BD.m_nDefaultCol;
	}//
	pSeriesWnd->ChangeImageLayout(nRow, nCol);
	pSeriesWnd->SetUniImageWnd();
	pSeriesWnd->Invalidate(TRUE);
}

void CStudyWnd::ExportImage()
{
	if (m_pStudy != NULL)
	{
		CExportDlg dlg(this, m_pStudy);
		if (dlg.DoModal() == IDOK)
		{
			int a = 0;
		}
	}
}
//
//BOOL CStudyWnd::OnEraseBkgnd(CDC* pDC)
//{
//	// TODO: Add your message handler code here and/or call default
//	CBrush brush(RGB(0, 0, 0)), *oldbrush = NULL;
//	oldbrush = pDC->SelectObject(&brush);
//	CRect rtClient;
//	pDC->GetClipBox(&rtClient);
//	pDC->PatBlt(rtClient.left, rtClient.top, rtClient.Width(), rtClient.Height(), PATCOPY);
//	pDC->SelectObject(oldbrush);
//	return CWnd::OnEraseBkgnd(pDC);
//}

BOOL CStudyWnd::SetSlaveIndex(int nIndex)
{
	if (nIndex > -1 && nIndex < 5)
	{
		m_nSlaveIndex = nIndex;
		return TRUE;
	}
	return FALSE;
}

int  CStudyWnd::GetSlaveIndex()
{
	return m_nSlaveIndex;
}

void CStudyWnd::RefreshStudyWnd()
{
	// TODO: Add your message handler code here
	if (m_bInitialized)
	{
		CRect rt, rtResult;
		CSeriesWnd* pSeriesWnd = NULL;
		GetClientRect(&rt);
		rt.bottom -= 2;

		RecalThumbWndRect(rt);
		RecalSeriesWndRect(rt);

		for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			rtResult = m_SeriesLayout.GetImageRect(i);
			//rtResult.DeflateRect(3, 3);
			if (pSeriesWnd != NULL)
			{
				pSeriesWnd->MoveWindow(&rtResult);
			}
		}
		if (m_pThumbWnd != NULL)
		{
			m_pThumbWnd->MoveWindow(m_rtThumbWnd);
		}
	}
}

void CStudyWnd::RefreshImageWnd()
{
	// TODO: Add your message handler code here
	if (m_bInitialized)
	{
		CSeriesWnd* pSeriesWnd = NULL;
			for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			//pSeriesWnd->SetSeris(i);
			if (pSeriesWnd != NULL)
			{
				CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
				pImageWnd->Invalidate(TRUE);
			}
		}
	}
}
void CStudyWnd::DIsableImageWnd()
{
	// TODO: Add your message handler code here
	if (m_bInitialized)
	{
		CSeriesWnd* pSeriesWnd = NULL;
		for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			if (pSeriesWnd != NULL)
			{
				CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
				pImageWnd->EnableWindow(FALSE);
			}
		}
	}
}

void CStudyWnd::EnableImageWnd()
{
	// TODO: Add your message handler code here
	if (m_bInitialized)
	{
		CSeriesWnd* pSeriesWnd = NULL;
		for (int i = 0; i < GetSeriesWndNum(); i++)
		{
			pSeriesWnd = GetSeriesWnd(i);
			if (pSeriesWnd != NULL)
			{
				CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
				pImageWnd->EnableWindow(TRUE);
			}
		}
	}
}

BOOL CStudyWnd::ExpandSeriesWnd(int nSeriesWndNo)
{
	CSeriesWnd* pSeriesWnd = NULL;

	for (int i = 0; i < nSeriesWndNo; i++)
	{
		pSeriesWnd = new CSeriesWnd;
		pSeriesWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 20000+i, NULL);
		AddSeriesWnd(pSeriesWnd);
		pSeriesWnd->m_nSeriesWndNo = GetSeriesWndNum() - 1;
	}
	return TRUE;
}

void CStudyWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 1000)
	{
		if (m_pUniImageMarking != NULL)
		{
			m_pUniImageMarking->AddMarking(L"", 0, TRUE);
			m_pUniImageMarking->m_AnnotManager.m_pAnnot = NULL;
			KillTimer(1000);
			m_pUniImageMarking = NULL;
		}
	}
	CWnd::OnTimer(nIDEvent);
}

CSeries* CStudyWnd::CheckCurProcedure()
{
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				if (pSeries->m_bCurImageReceive == TRUE)
				{
					m_pCurProcedure = pSeries;
					return m_pCurProcedure;
				}
			}
		}
	}
	return NULL; // return null means that completed.
}

void CStudyWnd::SetCurProcedure()
{
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	//pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pProcessView->SetStudy(pStudy);
}

// Get current series pointer to receive. Change the curImageReceive status as False before return.
CSeries* CStudyWnd::GetCurProcedure(BOOL bSetDetector)
{
	CSeries* pSeriesReturn = NULL;
	if (m_pStudy != NULL)
	{

		int nCount = m_pStudy->GetSeriesNum(), nIndex = 0;
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				if (pSeries->GetCurImageReceive() == TRUE)
				{
					pSeries->SetCurImageReceive(FALSE);
					pSeriesReturn = pSeries;
					break;
					//return pSeries;
				}
			}
			nIndex += 1;
		}
		if (bSetDetector == TRUE)
		{
			// Reset Cur Img Receive.
			ResetCurImgRecv();

			// Find series has no imgdes (null) and set it as imageRecv TRUE.
			for (int i = 0; i < nCount; i++)
			{
				if (i != nIndex)
				{
					CSeries* pSeries = m_pStudy->GetSeries(i);
					if (pSeries != NULL)
					{
						CImageObject* pIO = pSeries->GetImageObject(0);

						if (pIO != NULL)
						{
							if (pIO->m_pUniImage != NULL)
							{
								if (pIO->m_pUniImage->m_pImageDes == NULL)
								{
									pSeries->SetCurImageReceive(TRUE);
									m_pThumbWnd->SetSelection(pSeries);
									CString strLog;
									strLog.Format(L"CStudyWnd::GetCurProcedure() - Call SetDetector");
									UniTrace(strLog);
									SetDetector(pSeries);
									break;
								}
							}
						}
					}
				}
			}
		}
	}
	return pSeriesReturn;
}

BOOL CStudyWnd::SetActiveProcedure(int nIndex)
{
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (nIndex == i)
			{
				pSeries->m_bCurImageReceive = TRUE;
			}
			else
			{
				pSeries->m_bCurImageReceive = FALSE;
			}
		}
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CStudyWnd::CheckImageTaken(int nIndex)
{
	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();

		if (nIndex < nCount)
		{
			CSeries* pSeries = m_pStudy->GetSeries(nIndex);
			CImageObject* pIO = pSeries->GetImageObject(0);
			if (pIO->m_pUniImage->m_pImageDes != NULL)
			{
				return TRUE;
			}
			else
			{
				return FALSE;
			}
		}
		else return FALSE;
	}
	return FALSE;
}

void CStudyWnd::UpdateThumbnailImage(CSeries* pSeries)
{
	if (m_pStudy != NULL)
	{
		CSeries* pSeriesSel = NULL;

		if (m_pThumbWnd != NULL)
		{
			m_pThumbWnd->UpdateThumbnail();
			//m_pThumbWnd->UpdateThumbnail();
			//
			//int nCount = GetSeriesWndNum();
			//
			//CSeriesWnd* pSeriesWnd = GetSeriesWnd(0);

			//if (pSeriesWnd != NULL)
			//{
			//	if (pSeries != NULL)
			//	{
			//		pSeriesWnd->SetSeries(pSeries);
			//		pSeriesWnd->SetUniImageWnd();
			//		pSeriesWnd->Invalidate(TRUE);
			//		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
			//		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeries);
			//	}
			//	else
			//	{
			//		pSeriesWnd->SetSeries(pSeriesSel);
			//		pSeriesWnd->SetUniImageWnd();
			//		pSeriesWnd->Invalidate(TRUE);
			//		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
			//		pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeriesSel);
			//	}
			//}
		}
	}
}

void CStudyWnd::UpdateThumbnailStatus(CSeries* pSeries)
{
	if (m_pStudy != NULL)
	{
		CSeries* pSeriesSel=NULL;
		if (m_pThumbWnd != NULL)
		{
			pSeriesSel = m_pThumbWnd->UpdateThumbnailStatus();
		}
		int nCount = GetSeriesWndNum();
		CSeriesWnd* pSeriesWnd = GetSeriesWnd(0);
		if (pSeriesWnd != NULL)
		{
			if (pSeries != NULL)
			{
				pSeriesWnd->SetSeries(pSeries);
				pSeriesWnd->SetUniImageWnd();
				pSeriesWnd->Invalidate(TRUE);
				CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
				pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeries);
			}
			else
			{
				pSeriesWnd->SetSeries(pSeriesSel);
				pSeriesWnd->SetUniImageWnd();
				pSeriesWnd->Invalidate(TRUE);
				CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
				pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pSeriesSel);
			}
		}
	}
}
BOOL CStudyWnd::ChangeSeriesOrder(CSeries* pSeries, int nUpDown)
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
				m_pStudy->SeriesUpView(nIndex);
			}
		}
		else // DOWN
		{
			if (nIndex == nCount - 1) return FALSE;
			else
			{
				m_pStudy->SeriesDownView(nIndex);
			}
		}
		return TRUE;
	}
	return FALSE; // Move Fail.
}

BOOL CStudyWnd::CleanSeriesWnd(int nIndex)
{
	if (m_pStudy != NULL)
	{
		CSeriesWnd* pSeriesWnd = GetSeriesWnd(nIndex);
		pSeriesWnd->ClearImageWnd();
	}
	return TRUE;
}

BOOL CStudyWnd::DeleteSeries(CString strSeriesInstanceUID)
{
	if (strSeriesInstanceUID.GetLength() > 0)
	{
		if (m_pStudy != NULL)
		{
			if (m_pStudy->DeleteSeries(strSeriesInstanceUID)==TRUE)
			{
				return TRUE;
			}
		}
	}
	return FALSE;	
}

void CStudyWnd::ResetCurImgRecv()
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

void CStudyWnd::SetCurImgRecv(CSeries* pSeries)
{
	CString strLog;
	ResetCurImgRecv();
	if (pSeries != NULL)
	{
		pSeries->SetCurImageReceive(TRUE);
		m_pThumbWnd->SetSelection(pSeries);
		CImageObject* pIO = pSeries->GetImageObject(0);
		if (pIO != NULL)
		{
			if (pIO->m_pUniImage != NULL)
			{
				if (pIO->m_pUniImage->m_pImageDes != NULL && pIO->m_pUniImage->m_pImageDes->ibuff != NULL)
				{
					int a = 0;
				}
				else
				{
					strLog.Format(L"CStudyWnd::SetCurImgRecv() - Call SetDetector");
					UniTrace(strLog);
					SetDetector(pSeries);
				}
			}
				
		}
			
	}
}

void CStudyWnd::FindandSetCurImgRecv(BOOL bSetSeries)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	// Reset Cur Img Receive.
	ResetCurImgRecv();

	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		// Find series has no imgdes (null) and set it as imageRecv TRUE.
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);

				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes == NULL)
						{
							pSeries->SetCurImageReceive(TRUE);
							
							m_pThumbWnd->SetSelection(pSeries, bSetSeries);
							
							if (pBox->m_bMultiOpenMWL == FALSE)
							{
								CString strLog;
								strLog.Format(L"CStudyWnd::FindandSetCurImgRecv() - Call SetDetector");
								UniTrace(strLog);
								SetDetector(pSeries);
							}
							
							break;
						}
					}
				}
			}
		}
	}
}

void CStudyWnd::ResetThumbImgSelection()
{
	m_pThumbWnd->ResetImageSelection();
}

BOOL CStudyWnd::SaveStudy()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (m_pStudy != NULL)
	{
		int nSeries = m_pStudy->GetSeriesNum();
		//////////////////////////////////////////////////////////////////
		// Auto Crop
		for (int i = 0; i < nSeries; i++)
		{
			SetSeries(0, i);
			CSeriesWnd* pSeriesWnd = GetSeriesWnd(0);
			CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
			if (pImgWnd->m_pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			{
				if (pImgWnd->m_pUniImage->m_pImageDes != NULL)
				{
					pSeriesWnd->ChangeSeries(i);

					//pImgWnd->m_pUniImage->ApplyMarking();
					pImgWnd->m_pUniImage->ApplyImageManipulation();

					pImgWnd->m_pUniImage->AutoCrop(TRUE);

					pImgWnd->CancelCrop(pImgWnd->m_pUniImage);
					Invalidate();
				}
			}
			//else
			//{
			//	pImgWnd->m_pUniImage->ApplyMarking();
			//}
		}
		//return TRUE;

		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL && pSeries->m_bDeleted == FALSE)
			{
				CImageObject* pIO = pSeries->GetImageObject(0); // 1 Series has 1 Image.
				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
 						if (pIO->m_pUniImage->ApplyImageManipulation(TRUE) == TRUE)
						{
							pIO->m_pUniImage->RefreshDataset(pSeries);

							pIO->m_pUniImage->RefreshImage();

							//pIO->m_pUniImage->RefreshImage();

							pIO->m_pUniImage->GetWinDIBfromDSet(pIO->m_pUniImage->m_pDSet, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, 0, 24);

							pIO->m_pUniImage->DeleteAnnotationType(IDT_MARKING);
						}
						if (pIO->m_pUniImage->m_pDSet != NULL)
						{
							CString strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
							CStringA strFullPathA;
							const char * filename;
						
							pIO->m_pUniImage->ApplyCurWindowWidthLevel();

							strFullPathA = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
							filename = strFullPathA;

							// Below argument of 'FALSE' means that fileformat will not copy the data but only use.(pointer)
							//DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, FALSE);
							DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, TRUE);
							OFCondition cond;
							cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

							if (cond.bad())
							{
								UniTrace(L"Save File Fail : %s \n", strFullPath);
							}

							// Do not use clear because only use pointer not copy of memory
							fileformat.clear();

							//int nSize = pIO->m_pUniImage->m_nOriWidth * pIO->m_pUniImage->m_nOriHeight;
							//strFullPath = strFullPath.Left(strFullPath.GetLength() - 3) + L"raw";
							//pIO->m_pUniImage->SaveRawFile(pIO->m_pUniImage->m_matRaw.data, sizeof(unsigned short) * 2 * nSize, strFullPath);
						}
					}
				}
			}
		}
		
	}
	return TRUE;
}

BOOL CStudyWnd::SaveStudyOnly()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (m_pStudy != NULL)
	{
		int nSeries = m_pStudy->GetSeriesNum();
		//////////////////////////////////////////////////////////////////
		// Auto Crop
		for (int i = 0; i < nSeries; i++)
		{
			SetSeries(0, i);
			CSeriesWnd* pSeriesWnd = GetSeriesWnd(0);
			CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
			if (pImgWnd->m_pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			{
				if (pImgWnd->m_pUniImage->m_pImageDes != NULL)
				{
					pSeriesWnd->ChangeSeries(i);

					pImgWnd->m_pUniImage->ApplyImageManipulation();

					pImgWnd->m_pUniImage->AutoCrop(TRUE);

					pImgWnd->CancelCrop(pImgWnd->m_pUniImage);
					Invalidate();
				}
			}
		}
		///////////////////////////////////////////////////////////////////
		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL && pSeries->m_bDeleted == FALSE)
			{
				CImageObject* pIO = pSeries->GetImageObject(0); // 1 Series has 1 Image.
				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->ApplyImageManipulation(TRUE) == TRUE)
						{
							pIO->m_pUniImage->RefreshDataset(pSeries);

							pIO->m_pUniImage->RefreshImage();

							pIO->m_pUniImage->RefreshImage();

							pIO->m_pUniImage->GetWinDIBfromDSet(pIO->m_pUniImage->m_pDSet, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, 0, 24);

							pIO->m_pUniImage->DeleteAnnotationType(IDT_MARKING);
						}
						if (pIO->m_pUniImage->m_pDSet != NULL)
						{
							CString strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
							CStringA strFullPathA;
							const char * filename;

							pIO->m_pUniImage->ApplyCurWindowWidthLevel();

							strFullPathA = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
							filename = strFullPathA;

							// Below argument of 'FALSE' means that fileformat will not copy the data but only use.(pointer)
							//DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, FALSE);
							DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, TRUE);
							OFCondition cond;
							cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

							if (cond.bad())
							{
								UniTrace(L"Save File Fail : %s \n", strFullPath);
							}

							// Do not use clear because only use pointer not copy of memory
							fileformat.clear();
						}
					}
				}
			}
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SaveStudyOnlyExceptCrop()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (m_pStudy != NULL)
	{
		int nSeries = m_pStudy->GetSeriesNum();

		for (int i = 0; i < nSeries; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL && pSeries->m_bDeleted == FALSE)
			{
				CImageObject* pIO = pSeries->GetImageObject(0); // 1 Series has 1 Image.
				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->ApplyImageManipulation(TRUE) == TRUE)
						{
							pIO->m_pUniImage->RefreshDataset(pSeries);

							//pIO->m_pUniImage->RefreshImage();

							pIO->m_pUniImage->RefreshImage();

							pIO->m_pUniImage->GetWinDIBfromDSet(pIO->m_pUniImage->m_pDSet, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, 0, 24);

							pIO->m_pUniImage->DeleteAnnotationType(IDT_MARKING);
						}
						if (pIO->m_pUniImage->m_pDSet != NULL)
						{
							CString strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
							CStringA strFullPathA;
							const char * filename;

							pIO->m_pUniImage->ApplyCurWindowWidthLevel();

							strFullPathA = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
							filename = strFullPathA;

							// Below argument of 'FALSE' means that fileformat will not copy the data but only use.(pointer)
							//DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, FALSE);
							DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, TRUE);
							OFCondition cond;
							cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

							if (cond.bad())
							{
								UniTrace(L"Save File Fail : %s \n", strFullPath);
							}

							// Do not use clear because only use pointer not copy of memory
							fileformat.clear();
						}
					}
				}
			}
		}
	}
	return TRUE;
}


void CStudyWnd::LoadThumbnail()
{
	CExamLoader* pEL = NULL;
	pEL = CExamLoader::GetInstance();

	CStudy* pStudy = m_pStudy;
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
							if (pIO->m_pUniThumb->LoadThumbnailJPG(strPath) == FALSE)
							{
								pEL->CreateThumbnail(pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename);
								pIO->m_pUniThumb->LoadThumbnailJPG(strPath);
							}
						}
					}
				}
			}
		}
	}
}

BOOL CStudyWnd::SetCropOnImageWnd(int nType)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nCount = GetSeriesWndNum();
	CRect rtCrop;
	float fDisplayRate = 1.0;
	for (int i = 0; i < nCount; i++)
	{
		CSeriesWnd* pSeriesWnd = GetSeriesWnd(i); // Only 1 SeriesWnd Use.
		if (pSeriesWnd != NULL)
		{
			CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
			if (pImgWnd != NULL &&  pImgWnd->m_pUniImage != NULL && pImgWnd->m_pUniImage->m_pImageDes != NULL && pImgWnd->m_pUniImage->m_pImageDes->ibuff != NULL)
			{
				pImgWnd->m_pUniImage->RemoveAnnotationExceptMarking();

				if (nType == 0)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->RegularCrop();
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);

					}
				}
				else if (nType == ID_CROP_8X10CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_8X10CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}
				else if (nType == ID_CROP_10X12CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_10X12CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}
				else if (nType == ID_CROP_10X14CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_10X14CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}
				else if (nType == ID_CROP_11X14CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_11X14CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}
				else if (nType == ID_CROP_14X14CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_14X14CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}
				else if (nType == ID_CROP_14X17CROP)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						pImgWnd->ClearCrop();
						rtCrop = pImgWnd->CropSize(ID_CROP_14X17CROP);
						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
							SetCrop(TRUE);
					}
				}

				fDisplayRate = pImgWnd->m_pUniImage->m_fDisplayRate;
			}
		}
	}
	
	pBox->SetTool(0);
	
	if (pBox->m_pUserProfile->m_VD.m_bCropAll == TRUE)
	{
		SetCropAll(nType, rtCrop, fDisplayRate);
	}
	//CSeriesWnd* pSeriesWnd = GetSeriesWnd(0); // Only 1 SeriesWnd Use.

	//if (pSeriesWnd != NULL)
	//{
	//	CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
	//	if (pImgWnd != NULL)
	//	{
	//		if (nType == 0)
	//		{
	//			pImgWnd->ClearCrop();
	//			pImgWnd->RegularCrop();
	//			SetCrop(TRUE);
	//		}
	//	}
	//}
	//pBox->SetTool(0);
	return TRUE;
}

//BOOL CStudyWnd::SetCropOnImageWnd(int nType)
//{
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	int nCount = GetSeriesWndNum();
//	CRect rtCrop;
//	float fDisplayRate = 1.0;
//	for (int i = 0; i < nCount; i++)
//	{
//		CSeriesWnd* pSeriesWnd = GetSeriesWnd(i); // Only 1 SeriesWnd Use.
//		if (pSeriesWnd != NULL)
//		{
//			CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
//			if (pImgWnd != NULL)
//			{
//				if (nType == 0)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->RegularCrop();
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//
//					}
//				}
//				else if (nType == ID_CROP_8X10CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_8X10CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//				else if (nType == ID_CROP_10X12CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_10X12CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//				else if (nType == ID_CROP_10X14CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_10X14CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//				else if (nType == ID_CROP_11X14CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_11X14CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//				else if (nType == ID_CROP_14X14CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_14X14CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//				else if (nType == ID_CROP_14X17CROP)
//				{
//					if (pImgWnd->m_pUniImage != NULL)
//					{
//						pImgWnd->ClearCrop();
//						rtCrop = pImgWnd->CropSize(ID_CROP_14X17CROP);
//						if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
//							SetCrop(TRUE);
//					}
//				}
//
//				fDisplayRate = pImgWnd->m_pUniImage->m_fDisplayRate;
//			}
//		}
//	}
//
//	pBox->SetTool(0);
//
//	if (pBox->m_pUserProfile->m_VD.m_bCropAll == TRUE)
//	{
//		SetCropAll(nType, rtCrop, fDisplayRate);
//	}
//
//	return TRUE;
//}

BOOL CStudyWnd::SetCropOnImageWnd(CString strCropSize)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nCount = GetSeriesWndNum(), nWidth=0, nHeight = 0;
	CRect rtCrop;
	float fDisplayRate = 1.0;
	CString strWidth, strHeight, strTemp;
	
	strWidth = strCropSize.Left(strCropSize.Find(L'X'));
	strHeight = strCropSize.Right(strCropSize.GetLength() - (strCropSize.Find(L'X') + 1));

	nWidth = _tstoi(strWidth);
	nHeight = _tstoi(strHeight);

	if (nWidth > 0 && nHeight > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			CSeriesWnd* pSeriesWnd = GetSeriesWnd(i); // Only 1 SeriesWnd Use.
			if (pSeriesWnd != NULL)
			{
				CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
				if (pImgWnd != NULL)
				{
					if (pImgWnd->m_pUniImage != NULL)
					{
						if (pImgWnd->m_pUniImage != NULL&& pImgWnd->m_pUniImage->m_pImageDes != NULL && pImgWnd->m_pUniImage->m_pImageDes->ibuff != NULL)
						{
							pImgWnd->ClearCrop();
							//rtCrop = pImgWnd->CropSize(ID_CROP_8X10CROP);
							pImgWnd->m_pUniImage->SetPermanentRotateOnAnnotation();
							rtCrop = pImgWnd->CropSize(nWidth, nHeight);
							if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
								SetCrop(TRUE);
							pImgWnd->m_pUniImage->SetPermanentRotateOnAnnotation();
						}

						fDisplayRate = pImgWnd->m_pUniImage->m_fDisplayRate;
					}
					
				}
			}
		}

		pBox->SetTool(0);

		if (pBox->m_pUserProfile->m_VD.m_bCropAll == TRUE)
		{
			SetCropAll(0, rtCrop, fDisplayRate);
		}
	}
	else
		return FALSE;

	return TRUE;
}
BOOL CStudyWnd::SetCropOnImageWndAuto()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nCount = GetSeriesWndNum(), nWidth = 0, nHeight = 0;
	CRect rtCrop;
	float fDisplayRate = 1.0;
	CString strWidth, strHeight, strTemp, strCropSize;

	for (int i = 0; i < nCount; i++)
	{
		CSeriesWnd* pSeriesWnd = GetSeriesWnd(i); // Only 1 SeriesWnd Use.
		if (pSeriesWnd != NULL)
		{
			CEnhanceDataSet* en = pSeriesWnd->m_pSeries->GetEnhanceDataSet();
			if (en != NULL)
			{
				strCropSize = en->strAutoCropSize;
				if (strCropSize.GetLength() > 0)
				{
					//CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
					//if (pImgWnd != NULL)
					//{
					//	pImgWnd->CancelCropInstant(pImgWnd->m_pUniImage);
					//}

					strWidth = strCropSize.Left(strCropSize.Find(L'X'));
					strHeight = strCropSize.Right(strCropSize.GetLength() - (strCropSize.Find(L'X') + 1));

					nWidth = _tstoi(strWidth);
					nHeight = _tstoi(strHeight);
					if (nWidth > 0 && nHeight > 0)
					{
						CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
						if (pImgWnd != NULL)
						{
							if (pImgWnd->m_pUniImage != NULL)
							{
								if (pImgWnd->m_pUniImage != NULL&& pImgWnd->m_pUniImage->m_pImageDes != NULL && pImgWnd->m_pUniImage->m_pImageDes->ibuff != NULL)
								{
									pImgWnd->ClearCrop();
									//rtCrop = pImgWnd->CropSize(ID_CROP_8X10CROP);
									pImgWnd->m_pUniImage->SetPermanentRotateOnAnnotation();
									rtCrop = pImgWnd->CropSize(nWidth, nHeight);
									//if (pBox->m_pUserProfile->m_VD.m_bCropAll == FALSE)
									SetCrop(TRUE);
									pImgWnd->m_pUniImage->SetPermanentRotateOnAnnotation();
								}

								fDisplayRate = pImgWnd->m_pUniImage->m_fDisplayRate;
							}

						}
					}
					pBox->SetTool(0);

					//if (pBox->m_pUserProfile->m_VD.m_bCropAll == TRUE)
					//{
					//	SetCropAll(0, rtCrop, fDisplayRate);
					//}
				}
				else
				{
					CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
					if (pImgWnd != NULL)
					{
						pImgWnd->CancelCropInstant(pImgWnd->m_pUniImage);
					}
					return FALSE;
				}
			}
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SetCropAll(int nType, CRect rtCrop, float fDisplayRate)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_pStudy != NULL)
	{
		int nCount = m_pStudy->GetSeriesNum();
		for (int i = 0; i < nCount; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);
				if (pIO != NULL && pIO->m_pUniImage != NULL && pIO->m_pUniImage->m_pImageDes != NULL && pIO->m_pUniImage->m_pImageDes->ibuff != NULL)
				{
					if (pIO->m_pUniImage->m_AnnotManager.CheckCropExist() == TRUE) continue;

					pIO->m_pUniImage->SetCrop(TRUE);


					//pIO->m_pUniImage->ApplyImageManipulation();

					// Refresh m_pDSet
					pIO->m_pUniImage->RefreshDataset();
					// Refrest m_pDcmImage
					pIO->m_pUniImage->RefreshImage();

					pIO->m_pUniImage->GetWinDIBfromDSet(pIO->m_pUniImage->m_pDSet, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, 0, 24);

					//pIO->m_pUniImage->m_RotateAngle.SetAngle(0);
					//pIO->m_pUniImage->m_bFlip = FALSE;
					//pIO->m_pUniImage->m_bReverse = FALSE;


					if (pIO->m_pUniImage->m_bZoom == TRUE)
					{
					//	CRect rtCrop(m_pUniImage->m_rtZoomDisplay);
					//	rtCrop.DeflateRect(20, 20, 20, 20);
						SetCropRect(pIO->m_pUniImage, rtCrop, fDisplayRate);
					}
					else
					{
					//	CRect rtCrop(m_pUniImage->m_rtDisplay);
					//	rtCrop.DeflateRect(20, 20, 20, 20);
						SetCropRect(pIO->m_pUniImage, rtCrop, fDisplayRate);
					}

					//////////////////////////////////////////////////////
					// Move marking to nearest point.
					pIO->m_pUniImage->MoveMarkingToInsideCrop();
					//////////////////////////////////////////////////////
				}
			}
		}
	}

	pBox->SetTool(0);

	return TRUE;
}

void CStudyWnd::SetCropRect(CUniImage* pUniImage, CRect rtCrop, float fDisplayRate)
{
	//m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_CROP);
	CPoint ptStart(0, 0), ptEnd(0, 0);
	CACrop* pCrop = NULL;

	pCrop = static_cast<CACrop*>(pUniImage->m_AnnotManager.CreateObject(IDT_CROP));

	pCrop->SetCoordinateMsg(pUniImage->m_AnnotManager.m_CoordMsg);

	pCrop->m_fDisplayRate = fDisplayRate; // To fit the rect.

	ptStart = CPoint(rtCrop.left, rtCrop.top);
	ptEnd = CPoint(rtCrop.right, rtCrop.bottom);

	pCrop->SetPointStart(ptStart);
	pCrop->SetPointEnd(ptEnd);

	pCrop->m_ptRealStart = pCrop->RewindCoordinate(ptStart);
	pCrop->m_ptRealEnd = pCrop->RewindCoordinate(ptEnd);

	pCrop->m_bSelect = TRUE;

	pUniImage->m_AnnotManager.m_Annotation.AddTail(pCrop);

	pCrop->KeepOldPoint();
	pCrop->SetDrawGripRect(TRUE);
}

CRect CStudyWnd::GetFavoriteRect(CRect rt)
{
	CRect rtFavorite;

	int nHeight = 0, nWidth = m_nFavoriteWidth;

	nHeight = rt.Height() / 3;

	rtFavorite.SetRect(rt.right - nWidth, nHeight, rt.right - 1, nHeight + nHeight);

	return rtFavorite;
}

BOOL CStudyWnd::ClearSameImageOnCrop(CUniImage* pImage)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nCount = GetSeriesWndNum();
	for (int i = 0; i < nCount; i++)
	{
		CSeriesWnd* pSeriesWnd = GetSeriesWnd(i); // Only 1 SeriesWnd Use.
		if (pSeriesWnd != NULL)
		{
			CImageWnd* pImgWnd = pSeriesWnd->GetImageWnd(0);
			if (pImgWnd != NULL)
			{
				if (pImgWnd->m_pUniImage != NULL&& pImgWnd->m_pUniImage->m_pImageDes != NULL && pImgWnd->m_pUniImage->m_pImageDes->ibuff != NULL)
				{
					if (pImgWnd->m_pUniImage == pImage)
					{
						pImgWnd->CancelCrop(pImage);
					}
				}
			}
		}
	}
	pBox->SetTool(0);
	return TRUE;
}
BOOL CStudyWnd::SetCurImgFit()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();

	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			CRect rt;
			pImageWnd->GetClientRect(&rt);
			pUniImage->Fit(rt);
			pUniImage->SetUserControl(1);
			Invalidate(FALSE);
			//Invalidate(TRUE);
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SetCurImgFlip()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			//if (pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			//{
			//	AfxMessageBox(L"Please cancel CROP.");
			//	return FALSE;
			//}
			//pImageWnd->CancelCrop(pImageWnd->m_pUniImage);
			pUniImage->FlipImage();
			pUniImage->SetUserControl(1);
			//pUniImage->m_AnnotManager.NormalizeCrop();
			Invalidate(FALSE);
		}
	}	
	return TRUE;
}
BOOL CStudyWnd::SetCurImgReverse()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL && pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			//if (pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			//{
			//	AfxMessageBox(L"Please cancel CROP.");
			//	return FALSE;
			//}
			//pImageWnd->CancelCrop(pImageWnd->m_pUniImage);
			pUniImage->ReverseImage();
			pUniImage->SetUserControl(1);
			//pUniImage->m_AnnotManager.NormalizeCrop();
			
			Invalidate(FALSE);

			if (pImageWnd->m_pBtnCrop != NULL) pImageWnd->m_pBtnCrop->Invalidate();
			if (pImageWnd->m_pBtnCropCancel != NULL) pImageWnd->m_pBtnCropCancel->Invalidate();
		}
	}
	return TRUE;
}
BOOL CStudyWnd::SetCurImgRotateL()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			//if (pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			//{
			//	AfxMessageBox(L"Please cancel CROP.");
			//	return FALSE;
			//}
			//pImageWnd->CancelCrop(pImageWnd->m_pUniImage);
			pUniImage->Rotate90C();
			pUniImage->SetUserControl(1);
			//pUniImage->m_AnnotManager.NormalizeCrop();

			Invalidate(FALSE);

			if (pImageWnd->m_pBtnCrop != NULL) pImageWnd->m_pBtnCrop->Invalidate();
			if (pImageWnd->m_pBtnCropCancel != NULL) pImageWnd->m_pBtnCropCancel->Invalidate();
		}
	}
	return TRUE;
}
BOOL CStudyWnd::SetCurImgRotateR()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			//if (pUniImage->m_AnnotManager.CheckCropExist() == TRUE)
			//{
			//	AfxMessageBox(L"Please cancel CROP.");
			//	return FALSE;
			//}
			//pImageWnd->CancelCrop(pImageWnd->m_pUniImage);
			pUniImage->Rotate90();
			pUniImage->SetUserControl(1);
			//pUniImage->m_AnnotManager.NormalizeCrop();

			Invalidate(FALSE);

			if (pImageWnd->m_pBtnCrop != NULL) pImageWnd->m_pBtnCrop->Invalidate();
			if (pImageWnd->m_pBtnCropCancel != NULL) pImageWnd->m_pBtnCropCancel->Invalidate();
		}
	}
	return TRUE;
}
BOOL CStudyWnd::SetCurImgInverse()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			pUniImage->InverseImage();
			pUniImage->SetUserControl(1);

			Invalidate(FALSE);

			if (pImageWnd->m_pBtnCrop != NULL) pImageWnd->m_pBtnCrop->Invalidate();
			if (pImageWnd->m_pBtnCropCancel != NULL) pImageWnd->m_pBtnCropCancel->Invalidate();
		}
	}
	return TRUE;
}
BOOL CStudyWnd::SetCurImageReset()
{
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage->m_nOriHeight > 4500) // consider as stitching object.
		{
			return FALSE;
		}

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			pUniImage->ResetImageProcessing();
			
			pUniImage->m_nOriWidth = pUniImage->m_matRaw.cols;
			pUniImage->m_nOriHeight = pUniImage->m_matRaw.rows;

			if (pUniImage->m_bLoadFromDCM == FALSE)
			{
				pSeriesWnd->m_pSeries->RunFirstImageProcessing(pUniImage);
				pUniImage->CreateRawBackup();
			}			



			if (pUniImage->RecreateDcmData(
				pUniImage->m_nOriWidth,
				pUniImage->m_nOriHeight,
				pUniImage->m_nBytePerPixel,
				pUniImage->m_nWWidth,
				pUniImage->m_nWLevel) == TRUE)
			{
				return TRUE;
			}
			else
				return FALSE;

			pUniImage->SetUserControl(1);
			pImageWnd->Invalidate(TRUE);
			//Invalidate(TRUE);
		}
	}
	return TRUE;
}
BOOL CStudyWnd::AddMarking(CUniImage* pUniImage)
{
	m_pUniImageMarking = pUniImage;
	SetTimer(1000, 500, NULL);
	return TRUE;
}

BOOL CStudyWnd::SetDetector(CSeries* pSeries)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strTrace;

	if (pSeries != NULL)
	{
		CString strProc;
		int nSize=0, nDetIndex = 0;
		strProc = pSeries->m_SeriesContent.m_strSeriesDesc;

		nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
		for (int i = 0; i < nSize; i++)
		{
			CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
			if (en->IsProcExist(strProc))
			{
				nDetIndex = en->nDetIndex;
				strTrace.Format(L"CStudyWnd::SetDetector - Proc: %s, Det Index: %d", strProc, nDetIndex);
				UniTrace(strTrace);
				break;
			}
		}
		// Set Detector by Index.
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		if (pCapWnd != NULL && pCapWnd->m_pCaptureStatusWnd != NULL)
		{
			int nSize = pCapWnd->m_pCaptureStatusWnd->m_vDetectorStatusWnd.size();
			if (nDetIndex >= 0 && nDetIndex < nSize)
			{
				CCaptureDetectorStatusWnd* pDetStatusWnd = pCapWnd->m_pCaptureStatusWnd->m_vDetectorStatusWnd[nDetIndex];
				pDetStatusWnd->OnLButtonDown(NULL, CPoint(0, 0));
			}
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SetMarkingL()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();

	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			CRect rect;
			
			//rect.left = 0;
			//rect.top = 0;
			//rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			//rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			
			rect = GetMarkingPos(pUniImage);

			pUniImage->m_AnnotManager.AddMarking(L"L", rect);
			pUniImage->SetUserControl(1);

			if (pUniImage != NULL)
			{
				pUniImage->MoveMarkingToInsideCrop();
				pUniImage->m_AnnotManager.ClearSelection();
			}
			Invalidate(FALSE);
		}
	}
	return TRUE;
}

BOOL CStudyWnd::SetMarkingR()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}
	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			CRect rect;

			//rect.left = pUniImage->m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			//rect.top = 0;
			//rect.right = pUniImage->m_rtDisplay.Width();
			//rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;

			rect = GetMarkingPos2(pUniImage);

			pUniImage->m_AnnotManager.AddMarking(L"R", rect);
			pUniImage->SetUserControl(1);

			if (pUniImage != NULL)
			{
				pUniImage->MoveMarkingToInsideCrop();
				pUniImage->m_AnnotManager.ClearSelection();
			}
			Invalidate(FALSE);
		}
	}
	return TRUE;
}

CRect CStudyWnd::GetMarkingPos(CUniImage* pUniImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
	{
		CRect rect;
		int nPos = pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos;
		if (nPos == 0) // left top
		{
			rect.left = 0;
			rect.top = 0;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 1) // right top
		{
			rect.left = pUniImage->m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.top = 0;
			rect.right = pUniImage->m_rtDisplay.Width();
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 2) // left bottom
		{
			rect.left = 0;
			rect.top = pUniImage->m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = pUniImage->m_rtDisplay.Height();
		}
		else if (nPos == 3) // right bottom
		{
			rect.left = pUniImage->m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;;
			rect.top = pUniImage->m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = pUniImage->m_rtDisplay.Width();
			rect.bottom = pUniImage->m_rtDisplay.Height();
		}
		return rect;
	}
}

CRect CStudyWnd::GetMarkingPos2(CUniImage* pUniImage)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
	{
		CRect rect;
		int nPos = pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos2;
		if (nPos == 0) // left top
		{
			rect.left = 0;
			rect.top = 0;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 1) // right top
		{
			rect.left = pUniImage->m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.top = 0;
			rect.right = pUniImage->m_rtDisplay.Width();
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 2) // left bottom
		{
			rect.left = 0;
			rect.top = pUniImage->m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = pUniImage->m_rtDisplay.Height();
		}
		else if (nPos == 3) // right bottom
		{
			rect.left = pUniImage->m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;;
			rect.top = pUniImage->m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = pUniImage->m_rtDisplay.Width();
			rect.bottom = pUniImage->m_rtDisplay.Height();
		}
		return rect;
	}
}

BOOL CStudyWnd::RotateFree(int nDegree)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CSeriesWnd* pSeriesWnd = GetCurSeriesWnd();
	CImageWnd* pImageWnd = pSeriesWnd->GetSelectedImageWnd();
	
	if (pImageWnd == NULL)
	{
		pImageWnd = pSeriesWnd->GetImageWnd(0);
	}

	if (pImageWnd)
	{
		CUniImage* pUniImage = pImageWnd->m_pUniImage;

		if (pUniImage != NULL&& pUniImage->m_pImageDes != NULL && pUniImage->m_pImageDes->ibuff != NULL)
		{
			Mat matDest; // 회전할 이미지
			matDest.create(pUniImage->m_matRaw.rows, pUniImage->m_matRaw.cols, CV_16U);

			Point2f pt(pUniImage->m_matRaw.cols / 2., pUniImage->m_matRaw.rows / 2.); //Point2f 로 회전시킬 이미지의 중심 설정 (정중앙)

			Mat r = getRotationMatrix2D(pt, nDegree * -1, 1.0); // 사진 회전시키기 (사진 중앙값, 회전값, 사진 비율) 

			warpAffine(pUniImage->m_matRaw, matDest, r, Size(pUniImage->m_matRaw.cols, pUniImage->m_matRaw.rows)); //설정해준 값을 회전시켜줌

			pUniImage->m_matRaw = matDest;

			pUniImage->RecreateDcmData();

			matDest.release();
			
			r.release();

			Invalidate(FALSE);
		}
	}
	return TRUE;
}