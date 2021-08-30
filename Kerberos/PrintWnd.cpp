// PrintWnd.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "PrintWnd.h"
#include "Study.h"
#include "MasterWnd.h"
#include "Definition.h"
#include "UTF8Conv.h"

#include "PrintPreviewWnd.h"
//#include "PrintDlg.h"
#include "APrintInfoBar.h"
#include "APrintImageRect.h"
#include "APrintStaticText.h"
#include "APrintDynamicText.h"
#include "APrintRectangle.h"
#include "APrintLine.h"

#include "StudyData.h"
#include "Series.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "UniImage.h"
#include  "UniImageManager.h"
#include "PrintBarDlg.h"

#include "UniDataBox.h"
#include "UserProfile.h"
#include "PrintSeriesWnd.h"
#include "MainFrm.h"
#include "UniDcmPsPrt.h"
// CPrintWnd

IMPLEMENT_DYNAMIC(CPrintWnd, CWnd)

CPrintWnd::CPrintWnd()
{
	m_pMasterWnd = NULL;
	m_pStudy = NULL;
	m_pPrintBarDlg = NULL;
	m_pStudyDataManager = NULL;

	m_rtScreenA4 = CRect(0, 0, 0, 0);
	m_fMMperPixelX = 0;
	m_fMMperPixelY = 0;
	m_nMarginX = 0;
	m_nMarginY = 0;
	m_fMarginRateX = 0;
	m_fMarginRateY = 0;
	//m_pImgDes = new imgdes;

	m_pImgDes = NULL;
	m_bLoadBMP = FALSE;

	m_szPaper = CSize(0, 0);
	m_nType = 0;
	m_pPreview = NULL;
	m_fDisplayRateX = 1.0;
	m_fDisplayRateY = 1.0;
	m_fDisplayRate = 1.0;
	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_nControlPartHeight = 25;
	m_nRow = 1;
	m_nCol = 1;
	m_bInclInfo = TRUE;
	m_bInclAnnot = FALSE;
	m_nPrintType = 0;

	m_nTotalPrintImage = 0;
	m_nImageInPage = 0;
	m_nTotalPageNo = 0;
	m_pUniImageManager = new CUniImageManager;
	m_bImagePrintMode = TRUE;
	m_nCurrentPageNo = 1;
	m_pAnnotPageNo = NULL;

	m_nStartPage = 0;
	m_nEndPage = 0;
	m_nPrintRange = 0; // print all
}

CPrintWnd::~CPrintWnd()
{
	if (m_pStudyDataManager != NULL)
		delete m_pStudyDataManager;
	


	ClosePreview();

	m_PreViewWndList.RemoveAll();

	if (m_pImgDes != NULL)
	{
		freeimage(m_pImgDes);
		delete m_pImgDes;
		m_pImgDes = NULL;
	}
	if (m_pBtnNext != NULL)
	{
		m_pBtnNext->DestroyWindow();
		delete m_pBtnNext;
	}
	if (m_pBtnPrev != NULL)
	{
		m_pBtnPrev->DestroyWindow();
		delete m_pBtnPrev;
	}
	if (m_pBtnPageNo != NULL)
	{
		m_pBtnPageNo->DestroyWindow();
		delete m_pBtnPageNo;
	}
	
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
			m_pUniImageManager->m_pUniImageList->RemoveAll();

		delete m_pUniImageManager;
		m_pUniImageManager = NULL;
	}
	//m_pUniImageManager->m_pUniImageList = NULL; // do not delete. only refer
}

BEGIN_MESSAGE_MAP(CPrintWnd, CWnd)
	ON_WM_SYSCOMMAND()
	ON_WM_SIZE()
	ON_WM_CREATE()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_PREV, &CPrintWnd::OnPrevPreview)
	ON_BN_CLICKED(IDC_BTN_NEXT, &CPrintWnd::OnNextPreview)
	ON_MESSAGE(WM_PRINT_IMAGE_SCROLL_PREV, &CPrintWnd::OnPrintImageScrollPrev)
	ON_MESSAGE(WM_PRINT_IMAGE_SCROLL_NEXT, &CPrintWnd::OnPrintImageScrollNext)
	ON_WM_DESTROY()
END_MESSAGE_MAP()



// CPrintWnd message handlers

void CPrintWnd::OnSysCommand(UINT nID, LPARAM lParam)
{
	// TODO: Add your message handler code here and/or call default
	CWnd::OnSysCommand(nID, lParam);
}


void CPrintWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: Add your message handler code here
	CRect rtClient;
	GetClientRect(&rtClient);
	GetPreviewClientWnd(&rtClient);
	if (m_pPreview != NULL)
	{
		CalPreviewRect(rtClient, m_pPreview->GetPaperSize());
		// from mainwnd to previewwnd
		m_pPreview->m_fDisplayRate = m_fDisplayRate;

		// from a4 to screen
		m_pPreview->m_fDisplayRateX = m_fDisplayRateX;
		m_pPreview->m_fDisplayRateY = m_fDisplayRateY;

		m_pPreview->m_fPanMoveX = m_fPanMoveX;
		m_pPreview->m_fPanMoveY = m_fPanMoveY;

		m_pPreview->MoveWindow(m_rtPreview);
	}
	CalControlPart();
	if (m_pBtnNext)
	{
		m_pBtnNext->MoveWindow(m_rtBtnNext);
		m_pBtnPrev->MoveWindow(m_rtBtnPrev);
		m_pBtnPageNo->MoveWindow(m_rtPageNoDisp);
	}
}


int CPrintWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  Add your specialized creation code here
	m_pStudyDataManager = new CStudyDataManager;
	m_pBtnNext = new CButton;
	m_pBtnPrev = new CButton;
	m_pBtnPageNo = new CButton;

	CalControlPart();
	
	m_pBtnNext->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_VCENTER, m_rtBtnNext, this, IDC_BTN_NEXT);
	m_pBtnNext->SetWindowTextW(L"Next");
	
	m_pBtnPrev->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_VCENTER, m_rtBtnPrev, this, IDC_BTN_PREV);
	m_pBtnPrev->SetWindowTextW(L"Prev");

	m_pBtnPageNo->Create(_T(""), WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_VCENTER, m_rtBtnPrev, this, 13102);
	m_pBtnPageNo->SetWindowTextW(L"-/-");

	m_pBtnNext->MoveWindow(m_rtBtnNext);
	m_pBtnPrev->MoveWindow(m_rtBtnPrev);
	m_pBtnPageNo->MoveWindow(m_rtPageNoDisp);
//	m_pStudyDataManager->Initialize();
	return 0;
}


void CPrintWnd::CalPreviewRect(CRect rtClient, CSize szPaper)
{
	int nWidth = rtClient.Width();
	int nHeight = rtClient.Height();

	szPaper.cx /= 10;
	szPaper.cy /= 10;

	float fRateX = (float)nWidth / (float)szPaper.cx;
	float fRateY = (float)nHeight / (float)szPaper.cy;
	float fRate = 1.0;
	if (fRateX > fRateY)
		fRate = fRateY;
	else
		fRate = fRateX;

	int nPreWidth = (float)szPaper.cx * fRate;
	int nPreHeight = (float)szPaper.cy * fRate;

	m_rtPreview.left = rtClient.left + (rtClient.Width() / 2 - (nPreWidth / 2));
	m_rtPreview.top = rtClient.top + 1;
	m_rtPreview.right = m_rtPreview.left + nPreWidth;
	m_rtPreview.bottom = m_rtPreview.top + nPreHeight;

	m_fDisplayRate = fRate;

	m_fDisplayRateX = (float)nPreWidth / ((float)szPaper.cx * 10.0); // x and y same
	m_fDisplayRateY = (float)nPreHeight / ((float)szPaper.cy * 10.0);
}

void CPrintWnd::SetPaperType(int nType)
{
	if (m_pPreview != NULL)
	{
		m_pPreview->SetPaperType(nType);
	}
}

int CPrintWnd::GetPaperType()
{
	if (m_pPreview != NULL)
	{
		return m_pPreview->GetPaperType();
	}
}

CSize CPrintWnd::GetPaperSize()
{
	if (m_pPreview != NULL)
	{
		return m_pPreview->GetPaperSize();
	}
}

void CPrintWnd::SetTool(int nType)
{
	if (m_pPreview != NULL)
	{
		m_pPreview->SetTool(nType);
		m_pPreview->SetDrawComm(nType);
	}
}

void CPrintWnd::SetDrawComm(int nType)
{
	if (m_pPreview != NULL)
	{
		m_pPreview->SetDrawComm(nType);
	}
}

// This function only can be used when create preview initially.
void CPrintWnd::CreatePreview(CPaper paper)
{
	CRect rtClient;
	GetClientRect(&rtClient);
	GetPreviewClientWnd(&rtClient);
	if (m_pPreview == NULL)
	{
		// just open new template when there nothing.
		m_pPreview = new CPrintPreviewWnd;
		m_pPreview->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3000, NULL);
		m_pPreview->ShowWindow(SW_SHOW);


		m_pPreview->SetPaperType(paper.GetPaperType());
	//	m_pPreview->SetPaperMargin(((CMainFrame*)AfxGetMainWnd())->m_DlgBar.GetMargin());

		m_szPaper = m_pPreview->GetPaperSize();

		CalPreviewRect(rtClient, m_pPreview->GetPaperSize());
		m_pPreview->m_fDisplayRate = m_fDisplayRate;

		m_pPreview->m_fDisplayRateX = m_fDisplayRateX;
		m_pPreview->m_fDisplayRateY = m_fDisplayRateY;

		m_pPreview->MoveWindow(m_rtPreview);
		m_PreViewWndList.AddTail((CObject*)m_pPreview);
		m_PosPreview = m_PreViewWndList.GetHeadPosition();

		SetPageNo(1, 1);

		Invalidate(FALSE);
	}
	else
	{
		if (AfxMessageBox(_T("Do you want to open new template? Then, current will be cloased."), MB_YESNO) == IDYES)
		{
			// Close current template
			ClosePreview();

			// Open new template
			m_pPreview = new CPrintPreviewWnd;
			m_pPreview->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3000, NULL);
			m_pPreview->ShowWindow(SW_SHOW);

			m_pPreview->SetPaperType(PRINT_PAPER_A4);
			m_szPaper = m_pPreview->GetPaperSize();

			CalPreviewRect(rtClient, m_pPreview->GetPaperSize());
			m_pPreview->m_fDisplayRate = m_fDisplayRate;

			m_pPreview->m_fDisplayRateX = m_fDisplayRateX;
			m_pPreview->m_fDisplayRateY = m_fDisplayRateY;

			m_pPreview->m_fPanMoveX = m_fPanMoveX;
			m_pPreview->m_fPanMoveY = m_fPanMoveY;
			m_pPreview->MoveWindow(m_rtPreview);

			m_PreViewWndList.AddTail((CObject*)m_pPreview);
			m_PosPreview = m_PreViewWndList.GetHeadPosition();

			SetPageNo(1, 1);

			Invalidate(FALSE);
		}
	}
	Invalidate();
}

void CPrintWnd::ClosePreview()
{
	POSITION pos = NULL;
	pos = m_PreViewWndList.GetHeadPosition();

	CPrintPreviewWnd* pPreview = NULL;
	while (pos)
	{
		pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		if (pPreview != NULL)
		{
			pPreview->Clean();
			delete pPreview;
		}
	}
	m_pPreview = NULL;

	m_PreViewWndList.RemoveAll();
	m_pAnnotPageNo = NULL;
//	((CMainFrame*)AfxGetMainWnd())->SetPageNo(0, 0);
//	((CMainFrame*)AfxGetMainWnd())->m_strFullPath.Empty();
}

void CPrintWnd::UnselectAll()
{
	if (m_pPreview != NULL)
	{
		m_pPreview->m_nToolType = 0;
		m_pPreview->m_AnnotationManager.ClearSelection();
		m_pPreview->Invalidate(FALSE);
	}
}

void CPrintWnd::DeleteSelectedAnnot()
{
	if (m_pPreview != NULL)
	{
		m_pPreview->DeleteAnnotation();
		m_pPreview->Invalidate(FALSE);
	}
}

void CPrintWnd::AddNewPreview()
{
	CPrintPreviewWnd* pPreview = NULL;

	pPreview = new CPrintPreviewWnd;

	pPreview->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3000, NULL);

	m_PreViewWndList.AddTail((CObject*)pPreview);

	m_PosPreview = m_PreViewWndList.GetTailPosition();

	ShowAllPreview(FALSE);

	pPreview->ShowWindow(SW_SHOW);

	int nCount = m_PreViewWndList.GetCount();

	SetPageNo(nCount, nCount);

	CPaper paper = m_pPreview->m_Paper;
	//////////////////////////////////////////////////////
	m_pPreview = pPreview;

	// setting up

	CRect rtClient;
	GetClientRect(&rtClient);
	GetPreviewClientWnd(&rtClient);

	m_pPreview->SetPaperType(paper.GetPaperType());
	m_pPreview->SetPaperMargin(paper.GetMargin());
	m_szPaper = m_pPreview->GetPaperSize();

	CalPreviewRect(rtClient, m_pPreview->GetPaperSize());
	m_pPreview->m_fDisplayRate = m_fDisplayRate;

	m_pPreview->m_fDisplayRateX = m_fDisplayRateX;
	m_pPreview->m_fDisplayRateY = m_fDisplayRateY;

	m_pPreview->MoveWindow(m_rtPreview);


	Invalidate(FALSE);
}

CPrintPreviewWnd* CPrintWnd::GetNextPreview()
{
	POSITION oldpos = NULL;
	CPrintPreviewWnd* pPreview = NULL;
	oldpos = m_PosPreview;

	// move pos to next
	m_PreViewWndList.GetNext(m_PosPreview);

	// get next value
	if (m_PosPreview != NULL)
	{
		oldpos = m_PosPreview;
		pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(m_PosPreview);
		m_PosPreview = oldpos; // keep current pos
	}
	else
	{
		m_PosPreview = oldpos;
		return NULL;
	}
	// check the index of current position and set the page no.
	POSITION pos = NULL;
	pos = m_PreViewWndList.GetHeadPosition();
	int nIndex = 1;
	int nCount = m_PreViewWndList.GetCount();
	CPrintPreviewWnd* pTemp = NULL;
	while (pos)
	{
		pTemp = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		if (pTemp == pPreview)
		{
			SetPageNo(nIndex, nCount);
		}
		nIndex++;
	}
	//---------------------------------
	return pPreview;
}

CPrintPreviewWnd* CPrintWnd::GetPrevPreview()
{
	POSITION oldpos = NULL;
	CPrintPreviewWnd* pPreview = NULL;
	oldpos = m_PosPreview;

	// move pos to next
	m_PreViewWndList.GetPrev(m_PosPreview);

	// get next value
	if (m_PosPreview != NULL)
	{
		oldpos = m_PosPreview;
		pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetPrev(m_PosPreview);
		m_PosPreview = oldpos; // keep current pos
	}
	else
	{
		m_PosPreview = oldpos;
		return NULL;
	}

	// check the index of current position and set the page no.
	POSITION pos = NULL;
	pos = m_PreViewWndList.GetHeadPosition();
	int nIndex = 1;
	int nCount = m_PreViewWndList.GetCount();
	CPrintPreviewWnd* pTemp = NULL;
	while (pos)
	{
		pTemp = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		if (pTemp == pPreview)
		{
			SetPageNo(nIndex, nCount);
		}
		nIndex++;
	}
	//---------------------------------
	return pPreview;
}

void CPrintWnd::ShowAllPreview(BOOL bShow)
{
	POSITION pos = NULL;
	pos = m_PreViewWndList.GetHeadPosition();

	CPrintPreviewWnd* pPreview = NULL;
	if (bShow)
	{
		while (pos)
		{
			pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			if (pPreview != NULL)
			{
				pPreview->ShowWindow(SW_SHOW);
			}
		}
	}
	else
	{
		while (pos)
		{
			pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			if (pPreview != NULL)
			{
				pPreview->ShowWindow(SW_HIDE);
			}
		}
	}
}

void CPrintWnd::OnPrevPreview()
{
	if (m_bImagePrintMode == FALSE)
	{
		CPrintPreviewWnd* pPreview = NULL;
		pPreview = GetPrevPreview();
		if (pPreview != NULL)
		{
			m_pPreview = pPreview;

			ShowAllPreview(FALSE);

			m_pPreview->ShowWindow(SW_SHOW);

			m_pPreview->Invalidate();
		}
		else
		{
			AfxMessageBox(L"This is first page");
		}
	}
	else
	{
		m_pPreview->OnPrevPage();

		if (m_nCurrentPageNo - 1 >= 1)
			m_nCurrentPageNo -= 1;

		POSITION pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		for (int i = 0; i < nCount; i++)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			POSITION posAnnot = NULL;
			posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
			while (posAnnot)
			{
				CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
				if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
				{
					if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
					{
						((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
					}
				}
			}
		}
		if (m_pAnnotPageNo != NULL)
			m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
		SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	//	m_pPreview->Invalidate(FALSE);
	}
}

void CPrintWnd::OnNextPreview()
{
	if (m_bImagePrintMode == FALSE)
	{
		CPrintPreviewWnd* pPreview = NULL;
		pPreview = GetNextPreview();
		if (pPreview != NULL)
		{
			m_pPreview = pPreview;

			ShowAllPreview(FALSE);

			m_pPreview->ShowWindow(SW_SHOW);

			m_pPreview->Invalidate();
		}
		else
		{
			AfxMessageBox(L"This is last page");
		}
	}
	else
	{
		m_pPreview->OnNextPage();

		if (m_nCurrentPageNo + 1 <= m_nTotalPageNo)
			m_nCurrentPageNo += 1;

		POSITION pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		for (int i = 0; i < nCount; i++)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			POSITION posAnnot = NULL;
			posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
			while (posAnnot)
			{
				CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
				if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
				{
					if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
					{
						((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
					}
				}
			}
		}
		if (m_pAnnotPageNo != NULL)
			m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);

		SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	//	m_pPreview->Invalidate(FALSE);
	}
}

void CPrintWnd::DeleteCurPreview()
{
	POSITION pos = NULL, pos2 = NULL;
	CPrintPreviewWnd* pPreview = NULL;
	int nCount = m_PreViewWndList.GetCount();
	if (nCount > 1)
	{
		pos = m_PosPreview;
		pPreview = GetPrevPreview();
		if (pPreview != NULL)
		{
			m_pPreview = pPreview;
			ShowAllPreview(FALSE);
			m_pPreview->ShowWindow(SW_SHOW);
			m_pPreview->Invalidate();


			pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetAt(pos);
			pPreview->Clean();
			delete pPreview;
			m_PreViewWndList.RemoveAt(pos);

			// check the index of current position and set the page no.
			POSITION pos = NULL;
			pos = m_PreViewWndList.GetHeadPosition();
			int nIndex = 1;
			int nCount = m_PreViewWndList.GetCount();
			CPrintPreviewWnd* pTemp = NULL;
			while (pos)
			{
				pTemp = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
				if (pTemp == m_pPreview)
				{
					SetPageNo(nIndex, nCount);
				}
				nIndex++;
			}
			//---------------------------------
		}
		else
		{
			pPreview = GetNextPreview();
			if (pPreview != NULL)
			{
				m_pPreview = pPreview;
				ShowAllPreview(FALSE);
				m_pPreview->ShowWindow(SW_SHOW);
				m_pPreview->Invalidate();

				pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetAt(pos);
				pPreview->Clean();
				delete pPreview;
				m_PreViewWndList.RemoveAt(pos);

				// check the index of current position and set the page no.
				POSITION pos = NULL;
				pos = m_PreViewWndList.GetHeadPosition();
				int nIndex = 1;
				int nCount = m_PreViewWndList.GetCount();
				CPrintPreviewWnd* pTemp = NULL;
				while (pos)
				{
					pTemp = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
					if (pTemp == m_pPreview)
					{
						SetPageNo(nIndex, nCount);
					}
					nIndex++;
				}
				//---------------------------------
			}
			else
			{
				AfxMessageBox(L"Only 1 page left. Cannot delete last page");
			}
		}
	}
	else
	{
		AfxMessageBox(L"Only 1 page left. Cannot delete last page");
	}
}

int CPrintWnd::GetPageNo(CPrintPreviewWnd* pPreview)
{
	// check the index of current position and set the page no.
	POSITION pos = NULL;
	pos = m_PreViewWndList.GetHeadPosition();
	int nIndex = 1;
	int nCount = m_PreViewWndList.GetCount();
	CPrintPreviewWnd* pTemp = NULL;
	while (pos)
	{
		pTemp = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		if (pTemp == pPreview)
		{
			break;
		}
		nIndex++;
	}
	//---------------------------------
	return nIndex;
}

void CPrintWnd::Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	// UTF8 변환
	UTF8_CONVERSION_EX;

	tinyxml2::XMLError eResult;

	char cText[32000];		ZeroMemory(cText, sizeof(cText));
	char cImagePath[1000];	ZeroMemory(cImagePath, sizeof(cImagePath));
	char cFont[250];		ZeroMemory(cFont, sizeof(cFont));

	CStringA strPageA, strPageTypeA, strObjectA, strPenColorA, strPenWidthA, strTextA, strImagePathA;
	CStringA strStartXA, strStartYA, strEndXA, strEndYA, strFontA, strFontColorA, strFontSizeA, strAlignA, strStudyDataTypeA;

	CString strPage, strObject, strPenColor, strPenWidth, strText, strImagePath;
	CString strStartX, strStartY, strEndX, strEndY, strFont, strFontColor, strFontSize, strAlign, strStudyDataType;

	CAPrintRectangle*	pRectRoi = NULL;
	CAPrintImageRect*   pImageRect = NULL;
	CAPrintStaticText*	pStaticText = NULL;
	CAPrintDynamicText* pDynamicText = NULL;
	CAPrintLine*		pLine = NULL;
	CAPrintInfoBar*		pInfo = NULL;

	tinyxml2::XMLElement * pElement = NULL;

	POSITION posPreview = m_PreViewWndList.GetHeadPosition();
	while (posPreview)
	{
		CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(posPreview);
		CObList* pAnnotList = &pPreview->m_AnnotationManager.m_Annotation;
		POSITION posAnnot = pAnnotList->GetHeadPosition();

		while (posAnnot)
		{
			CAnnotation* pAnnot = (CAnnotation*)pAnnotList->GetNext(posAnnot);

			strPageA.Empty(), strPageTypeA.Empty(), strObjectA.Empty(), strPenColorA.Empty(), strPenWidthA.Empty(), strTextA.Empty(), strImagePathA.Empty();
			strStartXA.Empty(), strStartYA.Empty(), strEndXA.Empty(), strEndYA.Empty(), strFontA.Empty(), strFontColorA.Empty(), strFontSizeA.Empty(), strAlignA.Empty(), strStudyDataTypeA.Empty();

			strPage.Empty(), strObject.Empty(), strPenColor.Empty(), strPenWidth.Empty(), strText.Empty(), strImagePath.Empty();
			strStartX.Empty(), strStartY.Empty(), strEndX.Empty(), strEndY.Empty(), strFont.Empty(), strFontColor.Empty(), strFontSize.Empty(), strAlign.Empty(), strStudyDataType.Empty();

			switch (pAnnot->m_nObjectType)
			{
			case TOOL_LINE:
				pLine = (CAPrintLine*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pLine->m_crPen);
				strPenWidthA.Format("%d", pLine->m_nPenWidth);
				strTextA.Empty();	strText.Empty();
				strImagePathA.Empty();
				strStartXA.Format("%d", pLine->m_ptRealStart.x);
				strStartYA.Format("%d", pLine->m_ptRealStart.y);
				strEndXA.Format("%d", pLine->m_ptRealEnd.x);
				strEndYA.Format("%d", pLine->m_ptRealEnd.y);
				strFontA.Empty();
				strFontColorA.Empty();
				strFontSizeA.Empty();
				strStudyDataTypeA.Empty();
				break;
			case TOOL_RECT:
				pRectRoi = (CAPrintRectangle*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pRectRoi->m_crPen);
				strPenWidthA.Format("%d", pRectRoi->m_nPenWidth);
				strTextA.Empty();	strText.Empty();
				strImagePathA.Empty();	strImagePath.Empty();
				strStartXA.Format("%d", pRectRoi->m_ptRealStart.x);
				strStartYA.Format("%d", pRectRoi->m_ptRealStart.y);
				strEndXA.Format("%d", pRectRoi->m_ptRealEnd.x);
				strEndYA.Format("%d", pRectRoi->m_ptRealEnd.y);
				strFontA.Empty();
				strFontColorA.Empty();
				strFontSizeA.Empty();
				strStudyDataTypeA.Empty();
				break;
			case TOOL_IMAGE_RECT:
				pImageRect = (CAPrintImageRect*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pImageRect->m_crPen);
				strPenWidthA.Format("%d", pImageRect->m_nPenWidth);
				strTextA.Empty();	strText.Empty();
				strImagePathA = strImagePath = pImageRect->m_strImagePath;
				strStartXA.Format("%d", pImageRect->m_ptRealStart.x);
				strStartYA.Format("%d", pImageRect->m_ptRealStart.y);
				strEndXA.Format("%d", pImageRect->m_ptRealEnd.x);
				strEndYA.Format("%d", pImageRect->m_ptRealEnd.y);
				strFontA.Empty();
				strFontColorA.Empty();
				strFontSizeA.Empty();
				strAlignA.Format("%d", pImageRect->m_nAlign);
				strStudyDataTypeA.Empty();
				break;
			case TOOL_STATIC_TEXT:
				pStaticText = (CAPrintStaticText*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pStaticText->m_crPen);
				strPenWidthA.Format("%d", pStaticText->m_nPenWidth);
				strTextA = strText = pStaticText->m_strStaticText;
				strImagePathA.Empty();
				strStartXA.Format("%d", pStaticText->m_ptRealStart.x);
				strStartYA.Format("%d", pStaticText->m_ptRealStart.y);
				strEndXA.Format("%d", pStaticText->m_ptRealEnd.x);
				strEndYA.Format("%d", pStaticText->m_ptRealEnd.y);
				strFontA = strFont = pStaticText->m_strFont;
				strFontColorA.Format("%ld", pStaticText->m_colorFont);
				strFontSizeA.Format("%d", pStaticText->m_nFontSize);
				strAlignA.Format("%d", pStaticText->m_nAlign);
				strStudyDataTypeA.Empty();
				break;
			case TOOL_DYNAMIC_TEXT:
				pDynamicText = (CAPrintDynamicText*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pDynamicText->m_crPen);
				strPenWidthA.Format("%d", pDynamicText->m_nPenWidth);
				strTextA = strText = pDynamicText->m_strDynamicText;
				strImagePathA.Empty();
				strStartXA.Format("%d", pDynamicText->m_ptRealStart.x);
				strStartYA.Format("%d", pDynamicText->m_ptRealStart.y);
				strEndXA.Format("%d", pDynamicText->m_ptRealEnd.x);
				strEndYA.Format("%d", pDynamicText->m_ptRealEnd.y);
				strFontA = strFont = pDynamicText->m_strFont;
				strFontColorA.Format("%ld", pDynamicText->m_colorFont);
				strFontSizeA.Format("%d", pDynamicText->m_nFontSize);
				strAlignA.Format("%d", pDynamicText->m_nAlign);
				strStudyDataTypeA.Format("%d", pDynamicText->m_nStudyDataType);
				break;
			case TOOL_INFO_BAR:
				pInfo = (CAPrintInfoBar*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pInfo->m_crPen);
				strPenWidthA.Format("%d", pInfo->m_nPenWidth);
				strTextA = strText = pInfo->m_strStaticText;
				strImagePathA.Empty();
				strStartXA.Format("%d", pInfo->m_ptRealStart.x);
				strStartYA.Format("%d", pInfo->m_ptRealStart.y);
				strEndXA.Format("%d", pInfo->m_ptRealEnd.x);
				strEndYA.Format("%d", pInfo->m_ptRealEnd.y);
				strFontA = strFont = pInfo->m_strFont;
				strFontColorA.Format("%ld", pInfo->m_colorFont);
				strFontSizeA.Format("%d", pInfo->m_nFontSize);
				strAlignA.Format("%d", pInfo->m_nAlign);
				strStudyDataTypeA.Empty();
				break;
			case TOOL_INFO_BAR2:
				pInfo = (CAPrintInfoBar*)pAnnot;
				strPageA.Format("%d", GetPageNo(pPreview));
				strPageTypeA.Format("%d", pPreview->m_Paper.GetPaperType());
				strObjectA.Format("%d", pAnnot->m_nObjectType);
				strPenColorA.Format("%ld", pInfo->m_crPen);
				strPenWidthA.Format("%d", pInfo->m_nPenWidth);
				strTextA = strText = pInfo->m_strStaticText;
				strImagePathA.Empty();
				strStartXA.Format("%d", pInfo->m_ptRealStart.x);
				strStartYA.Format("%d", pInfo->m_ptRealStart.y);
				strEndXA.Format("%d", pInfo->m_ptRealEnd.x);
				strEndYA.Format("%d", pInfo->m_ptRealEnd.y);
				strFontA = strFont = pInfo->m_strFont;
				strFontColorA.Format("%ld", pInfo->m_colorFont);
				strFontSizeA.Format("%d", pInfo->m_nFontSize);
				strAlignA.Format("%d", pInfo->m_nAlign);
				strStudyDataTypeA.Empty();
				break;
			default:
				break;
			}

			strcpy(cText, T2UTF8_EX(strText.GetBufferSetLength(sizeof(cText))));
			strcpy(cImagePath, T2UTF8_EX(strImagePath.GetBufferSetLength(sizeof(cImagePath))));
			strcpy(cFont, T2UTF8_EX(strFont.GetBufferSetLength(sizeof(cFont))));


			pElement = pDoc->NewElement("print_template");;
			pElement->SetAttribute("page", strPageA);
			pElement->SetAttribute("page_type", strPageTypeA);
			pElement->SetAttribute("object", strObjectA);
			pElement->SetAttribute("pen_color", strPenColorA);
			pElement->SetAttribute("pen_width", strPenWidthA);
			//pElement->SetAttribute("text", strTextA);				// UTF8
			pElement->SetAttribute("text", cText);				// UTF8
			//pElement->SetAttribute("image_path", strImagePathA);	// UTF8
			pElement->SetAttribute("image_path", cImagePath);	// UTF8
			pElement->SetAttribute("start_x", strStartXA);
			pElement->SetAttribute("start_y", strStartYA);
			pElement->SetAttribute("end_x", strEndXA);
			pElement->SetAttribute("end_y", strEndYA);
			//pElement->SetAttribute("font", strFontA);				// UTF8
			pElement->SetAttribute("font", cFont);				// UTF8
			pElement->SetAttribute("font_color", strFontColorA);
			pElement->SetAttribute("font_size", strFontSizeA);
			pElement->SetAttribute("align", strAlignA);
			pElement->SetAttribute("study_data_type", strStudyDataTypeA);
			pRoot->InsertEndChild(pElement);
		}
	}
}

void CPrintWnd::Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	// UTF8 변환
	UTF8_CONVERSION_EX;

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	pElement = pRoot->FirstChildElement("print_template");
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	CStringA strPageA, strPageTypeA, strObjectA, strPenColorA, strPenWidthA, strTextA, strImagePathA;
	CStringA strStartXA, strStartYA, strEndXA, strEndYA, strFontA, strFontColorA, strFontSizeA, strAlignA, strStudyDataTypeA;

	CString strPage, strPageType, strObject, strPenColor, strPenWidth, strText, strImagePath;
	CString strStartX, strStartY, strEndX, strEndY, strFont, strFontColor, strFontSize, strAlign, strStudyDataType;

	char cText[32000];		ZeroMemory(cText, sizeof(cText));
	char cImagePath[1000];	ZeroMemory(cImagePath, sizeof(cImagePath));
	char cFont[250];		ZeroMemory(cFont, sizeof(cFont));

	CAPrintLine*		pLine = NULL;
	CAPrintRectangle*	pRect = NULL;
	CAPrintImageRect*   pImageRect = NULL;
	CAPrintStaticText*	pStaticText = NULL;
	CAPrintDynamicText* pDynamicText = NULL;
	CAPrintInfoBar*		pInfo = NULL;

	while (pElement)
	{
		CPrintPreviewWnd* pPreview = NULL;
		strPage = strPageA = pElement->Attribute("page");
		strPageType = strPageTypeA = pElement->Attribute("page_type");
		int nPageNo = _tstoi(strPage);
		int nPageType = _tstoi(strPageType);
		int nIndex = 1;
		BOOL bFind = FALSE;
		POSITION pos = m_PreViewWndList.GetHeadPosition();
		if (pos != NULL) // preview is found
		{
			while (pos)
			{
				CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
				if (nPageNo == nIndex)
				{
					bFind = TRUE;
					m_pPreview = pPreview;
					break;
				}
				nIndex++;
			}
			if (bFind == FALSE)
			{
				AddNewPreview();
			}
		}
		else // create new at first.
		{
			CPaper paper;
			paper.SetPaperType(nPageType);
			CreatePreview(paper);
			m_nType = nPageType - 1;
			//((CMainFrame*)AfxGetMainWnd())->m_DlgBar.m_wndComboPaperType.SetCurSel(nPageType - 1);
		}

		strObject = strObjectA = pElement->Attribute("object");
		strPenColor = strPenColorA = pElement->Attribute("pen_color");
		strPenWidth = strPenWidthA = pElement->Attribute("pen_width");
		//strText = strTextA = pElement->Attribute("text");	// UTF8
		strcpy(cText, pElement->Attribute("text"));	// UTF8
		strText = UTF82A_EX(cText);
		//strImagePath = strImagePathA = pElement->Attribute("image_path");	// UTF8
		strcpy(cImagePath, pElement->Attribute("image_path"));	// UTF8
		strImagePath = UTF82A_EX(cImagePath);
		strStartX = strStartXA = pElement->Attribute("start_x");
		strStartY = strStartYA = pElement->Attribute("start_y");
		strEndX = strEndXA = pElement->Attribute("end_x");
		strEndY = strEndYA = pElement->Attribute("end_y");
		//strFont = strFontA = pElement->Attribute("font");	// UTF8
		strcpy(cFont, pElement->Attribute("font"));	// UTF8
		strFont = UTF82A_EX(cFont);
		strFontColor = strFontColorA = pElement->Attribute("font_color");
		strFontSize = strFontSizeA = pElement->Attribute("font_size");
		strAlign = strAlignA = pElement->Attribute("align");
		strStudyDataType = strStudyDataTypeA = pElement->Attribute("study_data_type");
		CObList* pAnnotList = &m_pPreview->m_AnnotationManager.m_Annotation;
		int nObjectType = _tstoi(strObject);
		switch (nObjectType)
		{
		case TOOL_LINE:
			pLine = new CAPrintLine;

			pLine->m_crPen = _tstol(strPenColor);
			pLine->m_nPenWidth = _tstoi(strPenWidth);
			pLine->m_ptRealStart.x = _tstoi(strStartX);
			pLine->m_ptRealStart.y = _tstoi(strStartY);
			pLine->m_ptRealEnd.x = _tstoi(strEndX);
			pLine->m_ptRealEnd.y = _tstoi(strEndY);

			pLine->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pLine);
			break;
		case TOOL_RECT:
			pRect = new CAPrintRectangle;

			pRect->m_crPen = _tstol(strPenColor);
			pRect->m_nPenWidth = _tstoi(strPenWidth);
			pRect->m_ptRealStart.x = _tstoi(strStartX);
			pRect->m_ptRealStart.y = _tstoi(strStartY);
			pRect->m_ptRealEnd.x = _tstoi(strEndX);
			pRect->m_ptRealEnd.y = _tstoi(strEndY);

			pRect->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pRect);
			break;
		case TOOL_IMAGE_RECT:
			pImageRect = new CAPrintImageRect;

			pImageRect->m_crPen = _tstol(strPenColor);
			pImageRect->m_nPenWidth = _tstoi(strPenWidth);
			pImageRect->m_ptRealStart.x = _tstoi(strStartX);
			pImageRect->m_ptRealStart.y = _tstoi(strStartY);
			pImageRect->m_ptRealEnd.x = _tstoi(strEndX);
			pImageRect->m_ptRealEnd.y = _tstoi(strEndY);
			pImageRect->m_nAlign = _tstoi(strAlign);

			pImageRect->m_strImagePath = strImagePath;

			pImageRect->LoadImageToInsert(strImagePath);
			pImageRect->m_bImageInserted = TRUE;
			pImageRect->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pImageRect);
			break;
		case TOOL_STATIC_TEXT:
			pStaticText = new CAPrintStaticText;

			pStaticText->m_crPen = _tstol(strPenColor);
			pStaticText->m_nPenWidth = _tstoi(strPenWidth);
			pStaticText->m_ptRealStart.x = _tstoi(strStartX);
			pStaticText->m_ptRealStart.y = _tstoi(strStartY);
			pStaticText->m_ptRealEnd.x = _tstoi(strEndX);
			pStaticText->m_ptRealEnd.y = _tstoi(strEndY);
			pStaticText->m_nAlign = _tstoi(strAlign);

			if (strText == L"PAGENO")
			{
				m_pPreview->m_pAnnotPage = pStaticText;
				m_pAnnotPageNo = pStaticText;
			}
			pStaticText->m_strStaticText = strText;

			pStaticText->m_strFont = strFont;
			pStaticText->m_colorFont = _tstol(strFontColor);
			pStaticText->m_nFontSize = _tstoi(strFontSize);

			pStaticText->m_bShowText = TRUE;
			pStaticText->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pStaticText);
			break;
		case TOOL_DYNAMIC_TEXT:
			pDynamicText = new CAPrintDynamicText;

			pDynamicText->m_crPen = _tstol(strPenColor);
			pDynamicText->m_nPenWidth = _tstoi(strPenWidth);
			pDynamicText->m_ptRealStart.x = _tstoi(strStartX);
			pDynamicText->m_ptRealStart.y = _tstoi(strStartY);
			pDynamicText->m_ptRealEnd.x = _tstoi(strEndX);
			pDynamicText->m_ptRealEnd.y = _tstoi(strEndY);
			pDynamicText->m_nAlign = _tstoi(strAlign);
			pDynamicText->m_nStudyDataType = _tstoi(strStudyDataType);
			if (m_pStudyDataManager != NULL)
			{
				pDynamicText->m_strDynamicText = m_pStudyDataManager->GetStudyData(pDynamicText->m_nStudyDataType);
			}
			pDynamicText->m_strFont = strFont;
			pDynamicText->m_colorFont = _tstol(strFontColor);
			pDynamicText->m_nFontSize = _tstoi(strFontSize);

			pDynamicText->m_bShowText = TRUE;
			pDynamicText->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pDynamicText);
			break;
		case TOOL_INFO_BAR:
			pInfo = new CAPrintInfoBar;

			pInfo->m_crPen = _tstol(strPenColor);
			pInfo->m_nPenWidth = _tstoi(strPenWidth);
			pInfo->m_ptRealStart.x = _tstoi(strStartX);
			pInfo->m_ptRealStart.y = _tstoi(strStartY);
			pInfo->m_ptRealEnd.x = _tstoi(strEndX);
			pInfo->m_ptRealEnd.y = _tstoi(strEndY);
			pInfo->m_nAlign = _tstoi(strAlign);

			pInfo->m_strStaticText = SetInfoBar(strText);
			pInfo->m_strFont = strFont;
			pInfo->m_colorFont = _tstol(strFontColor);
			pInfo->m_nFontSize = _tstoi(strFontSize);

			pInfo->m_bShowText = TRUE;
			pInfo->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pInfo);
			break;
		case TOOL_INFO_BAR2:
			pInfo = new CAPrintInfoBar;

			pInfo->m_crPen = _tstol(strPenColor);
			pInfo->m_nPenWidth = _tstoi(strPenWidth);
			pInfo->m_ptRealStart.x = _tstoi(strStartX);
			pInfo->m_ptRealStart.y = _tstoi(strStartY);
			pInfo->m_ptRealEnd.x = _tstoi(strEndX);
			pInfo->m_ptRealEnd.y = _tstoi(strEndY);
			pInfo->m_nAlign = _tstoi(strAlign);

			pInfo->m_strStaticText = strText;
			pInfo->m_strFont = strFont;
			pInfo->m_colorFont = _tstol(strFontColor);
			pInfo->m_nFontSize = _tstoi(strFontSize);

			pInfo->m_bShowText = TRUE;
			pInfo->m_bDrawGripRect = TRUE;

			pAnnotList->AddTail((CObject*)pInfo);
			break;
		default:
			break;
		}
		m_pPreview->PackCoordinateMsg();
		pElement = pElement->NextSiblingElement();
	}
	m_nTotalPageNo = m_PreViewWndList.GetCount();
	m_nCurrentPageNo = 1;
	SetFirstPreview();
}


void CPrintWnd::Print(CDC* pDC, CSize szDiff)
{
	POSITION pos = NULL;
	CRect rtClient(0, 0, 0, 0);
	if (m_nPrintRange == 0) // print all
	{
		pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		int nIndex = 1;
		while (pos)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			CSize size = pPreview->GetPaperSize();
			pDC->StartPage();
			pDC->SetMapMode(MM_LOMETRIC);
			pDC->SetWindowExt(size.cx, size.cy);
			pDC->SetWindowOrg(0, 0);
			rtClient.right = size.cx;
			rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
			//pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, m_fDisplayRateX, m_fDisplayRateY, rtClient);
			pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, rtClient);
			pDC->EndPage();
		}
	}
	else if (m_nPrintRange == 1) // current
	{
		CSize size = m_pPreview->GetPaperSize();
		pDC->StartPage();
		pDC->SetMapMode(MM_LOMETRIC);
		pDC->SetWindowExt(size.cx, size.cy);
		pDC->SetWindowOrg(0, 0);
		rtClient.right = size.cx;
		rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
		//pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, m_fDisplayRateX, m_fDisplayRateY, rtClient);
		m_pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, rtClient);
	}
	else if (m_nPrintRange == 2) // print in range
	{
		pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		int nIndex = 1;
		while (pos)
		{
			if (nIndex < m_nStartPage)
			{
				(CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
				nIndex += 1;
				continue;
			}			
			if (nIndex > m_nEndPage)
				break;

			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			CSize size = pPreview->GetPaperSize();
			pDC->StartPage();
			pDC->SetMapMode(MM_LOMETRIC);
			pDC->SetWindowExt(size.cx, size.cy);
			pDC->SetWindowOrg(0, 0);
			rtClient.right = size.cx;
			rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
			//pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, m_fDisplayRateX, m_fDisplayRateY, rtClient);
			pPreview->m_AnnotationManager.DrawAllPrint((CPaintDC*)pDC, szDiff, rtClient);
			pDC->EndPage();
			nIndex += 1;
		}
	}
}

void CPrintWnd::PrintImage(CDC* pDC, CSize szDiff)
{
	POSITION pos = NULL;
	CRect rtClient(0, 0, 0, 0);
	pos = m_PreViewWndList.GetHeadPosition();
	int nCount = m_PreViewWndList.GetCount();
	int nIndex = 1;
	int nPage = 1;
	if (m_nPrintRange == 0)
	{
		SetFirstPreview();
		while (pos)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			CSize size = pPreview->GetPaperSize();
			for (int i = 0; i < pPreview->m_pSeriesWnd->GetTotalPage(); i++)
			{
				pDC->StartPage();
				pDC->SetMapMode(MM_LOMETRIC);
				pDC->SetWindowExt(size.cx, size.cy);
				pDC->SetWindowOrg(0, 0);
				rtClient.right = size.cx;
				rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
				pPreview->PrintImage(pDC, szDiff);
				pDC->EndPage();
				OnNextPreview();
			}
		}
	}
	else if (m_nPrintRange == 1) // current
	{
		CSize size = m_pPreview->GetPaperSize();

		pDC->StartPage();
		pDC->SetMapMode(MM_LOMETRIC);
		pDC->SetWindowExt(size.cx, size.cy);
		pDC->SetWindowOrg(0, 0);
		rtClient.right = size.cx;
		rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
		m_pPreview->PrintImage(pDC, szDiff);
		pDC->EndPage();
	}
	else if (m_nPrintRange == 2) // range
	{
		SetFirstPreview();
		CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		CSize size = pPreview->GetPaperSize();
		for (int i = 0; i < pPreview->m_pSeriesWnd->GetTotalPage(); i++)
		{
			if (i + 1 < m_nStartPage)
			{
				OnNextPreview();
				continue;
			}
			if (i + 1 > m_nEndPage)
				break;

			pDC->StartPage();
			pDC->SetMapMode(MM_LOMETRIC);
			pDC->SetWindowExt(size.cx, size.cy);
			pDC->SetWindowOrg(0, 0);
			rtClient.right = size.cx;
			rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
			pPreview->PrintImage(pDC, szDiff);
			pDC->EndPage();
			OnNextPreview();
		}
	}
	
	SetPageNo();
	SetFirstPreview();
}

void CPrintWnd::DICOMPrintImage()
{
	POSITION pos = NULL;
	CRect rtClient(0, 0, 0, 0);

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	pos = m_PreViewWndList.GetHeadPosition();
	int nCount = m_PreViewWndList.GetCount();
	int nIndex = 1;
	int nPage = 1;

	CString strDICOMPrintPath, strDICOMPrintPath2;
	strDICOMPrintPath = ((CKerberosApp*)AfxGetApp())->GetCurrentDirectoryW() + L"DICOMPrint\\";
	strDICOMPrintPath2 = ((CKerberosApp*)AfxGetApp())->GetCurrentDirectoryW() + L"DICOMPrint";
	_wmkdir(strDICOMPrintPath);
 	((CMainFrame*)AfxGetMainWnd())->RemoveAllDirectory(strDICOMPrintPath2, strDICOMPrintPath2); // delete all in the derectory before creating bmp images.

	if (pBox->m_DcmPrint != NULL)
	{
		pBox->m_DcmPrint->Clean();
		delete pBox->m_DcmPrint;

		pBox->m_DcmPrint = new CUniDcmPsPrt;
		pBox->m_DcmPrint->Initialize();
	}

	if (m_nPrintRange == 0)
	{
		SetFirstPreview();
		
		while (pos)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			CSize size = pPreview->GetPaperSize();
			for (int i = 0; i < pPreview->m_pSeriesWnd->GetTotalPage(); i++)
			{
				//pDC->StartPage();
				//pDC->SetMapMode(MM_LOMETRIC);
				//pDC->SetWindowExt(size.cx, size.cy);
				//pDC->SetWindowOrg(0, 0);
				//rtClient.right = size.cx;
				//rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
				//pPreview->PrintImage(pDC, szDiff);
				//pDC->EndPage();
				CString strPath;
				strPath.Format(L"Page%03d", i);
				_wmkdir(strDICOMPrintPath + strPath);

//				BOOL bDrawAnnot = m_pPrintBarDlg->m_ckPrintAnnot.GetCheck();
				BOOL bDrawInfo = m_pPrintBarDlg->m_ckPrintImageInfo.GetCheck();

				pPreview->DICOMPrintImage(strDICOMPrintPath + strPath, FALSE, bDrawInfo);
				pBox->m_DcmPrint->m_arrPrintFolderPath.Add(strDICOMPrintPath + strPath);
				OnNextPreview();
			}
		}
	}
	else if (m_nPrintRange == 1) // current
	{
		/*
		CSize size = m_pPreview->GetPaperSize();

		pDC->StartPage();
		pDC->SetMapMode(MM_LOMETRIC);
		pDC->SetWindowExt(size.cx, size.cy);
		pDC->SetWindowOrg(0, 0);
		rtClient.right = size.cx;
		rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
		m_pPreview->PrintImage(pDC, szDiff);
		pDC->EndPage();
		*/
		CString strPath;
		strPath.Format(L"Page%03d", 0);
		_wmkdir(strDICOMPrintPath + strPath);

		//BOOL bDrawAnnot = m_pPrintBarDlg->m_ckPrintAnnot.GetCheck();
		BOOL bDrawInfo = m_pPrintBarDlg->m_ckPrintImageInfo.GetCheck();
		if (m_pPreview != NULL)
		{
			//m_pPreview->DICOMPrintImage(strDICOMPrintPath + strPath, bDrawAnnot, bDrawInfo);
			m_pPreview->DICOMPrintImage(strDICOMPrintPath + strPath, FALSE, bDrawInfo);
			pBox->m_DcmPrint->m_arrPrintFolderPath.Add(strDICOMPrintPath + strPath);
		}
	}
	else if (m_nPrintRange == 2) // range
	{
		SetFirstPreview();
		CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		CSize size = pPreview->GetPaperSize();
		int nIndex = 0;
		for (int i = 0; i < pPreview->m_pSeriesWnd->GetTotalPage(); i++)
		{
			if (i + 1 < m_nStartPage)
			{
				OnNextPreview();
				continue;
			}
			if (i + 1 > m_nEndPage)
				break;
			/*
			pDC->StartPage();
			pDC->SetMapMode(MM_LOMETRIC);
			pDC->SetWindowExt(size.cx, size.cy);
			pDC->SetWindowOrg(0, 0);
			rtClient.right = size.cx;
			rtClient.bottom = size.cy * -1; // because of coordinating method is changed as MM_LOMETRIC
			pPreview->PrintImage(pDC, szDiff);
			pDC->EndPage();
			*/
			CString strPath;
			strPath.Format(L"Page%03d", i);
			_wmkdir(strDICOMPrintPath + strPath);

		//	BOOL bDrawAnnot = m_pPrintBarDlg->m_ckPrintAnnot.GetCheck();
			BOOL bDrawInfo = m_pPrintBarDlg->m_ckPrintImageInfo.GetCheck();

			
			//pPreview->DICOMPrintImage(strDICOMPrintPath + strPath, bDrawAnnot, bDrawInfo); 
			pPreview->DICOMPrintImage(strDICOMPrintPath + strPath, FALSE, bDrawInfo);
			pBox->m_DcmPrint->m_arrPrintFolderPath.Add(strDICOMPrintPath + strPath);

			OnNextPreview();
		}
	}

	SetPageNo();
	SetFirstPreview();
}

void CPrintWnd::SetPageNo(int nIndex, int nCount)
{
	if (nIndex > 0 && nCount > 0)
	{
		m_strPageNo.Format(L"%d/%d", nIndex, nCount);
		m_pBtnPageNo->SetWindowTextW(m_strPageNo);
	}
	else
	{
		m_strPageNo.Format(L"-/-");
		m_pBtnPageNo->SetWindowTextW(m_strPageNo);
	}
}

BOOL CPrintWnd::Load(CString str)
{
	tinyxml2::XMLDocument doc;

	CRect rtScreen;
	CStringA strXMLPath;
	CStringW strCurrentPathW;
	int iOutInt = 0;
	tinyxml2::XMLError eResult;

	strXMLPath = str;
	if (tinyxml2::XML_SUCCESS != doc.LoadFile(strXMLPath))
	{
		return FALSE;
	}
	tinyxml2::XMLNode * pRoot = doc.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;



	Load(&doc, pRoot);
	m_pPreview->m_bImagePrint = TRUE;

	SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	SetFirstPreview();

	return TRUE;
}

BOOL CPrintWnd::LoadImageTemplate(CString str, int nRow, int nCol, int nDefaultImagePrint, BOOL bInclImageInfo, BOOL bInclAnnot)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	tinyxml2::XMLDocument doc;

	CRect rtScreen;
	CStringA strXMLPath;
	CStringW strCurrentPathW;
	int iOutInt = 0;
	tinyxml2::XMLError eResult;

	strXMLPath = str;
	if (tinyxml2::XML_SUCCESS != doc.LoadFile(strXMLPath))
	{
		return FALSE;
	}
	tinyxml2::XMLNode * pRoot = doc.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	Load(&doc, pRoot);
	m_pPreview->m_bImagePrint = TRUE;
	// Get Client Rect. for Image Print, the first rectangle's area will be the client area of image
	POSITION pos = m_pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_pPreview->m_AnnotationManager.m_Annotation.GetNext(pos);
		if (pAnnot->m_nObjectType == TOOL_RECT)
		{
			m_rtImageClient.left   = (float) ((CAPrintRectangle*)pAnnot)->m_ptRealStart.x * m_fDisplayRateX;
			m_rtImageClient.top = (float)((CAPrintRectangle*)pAnnot)->m_ptRealStart.y * m_fDisplayRateX;
			m_rtImageClient.right = (float)((CAPrintRectangle*)pAnnot)->m_ptRealEnd.x * m_fDisplayRateX;
			m_rtImageClient.bottom = (float)((CAPrintRectangle*)pAnnot)->m_ptRealEnd.y * m_fDisplayRateX;
			break;
		}
	}
	m_nRow = nRow;
	m_nCol = nCol;
	m_nPrintType = nDefaultImagePrint;
	m_bInclInfo = bInclImageInfo;
	m_bInclAnnot = bInclAnnot;
	m_nCurrentPageNo = 1;
	// Get Image No. in a page.
	m_nImageInPage = m_nRow * m_nCol;

	// Get Total Image.
	switch (m_nPrintType)
	{
	case 0: // all in exam
		m_nTotalPrintImage = m_pStudy->m_StudyContent.m_nImageCount;
		SetAllImage(m_pStudy);
		break;
	case 1: // key from all
		m_nTotalPrintImage = GetKeyImageNo(m_pStudy);
		if (m_nTotalPrintImage > 0)
			SetKeyImage(m_pStudy);
		else
		{
			AfxMessageBox(L"No Key Images there. It'll be changed as all Image");
			m_nTotalPrintImage = m_pStudy->m_StudyContent.m_nImageCount;
			SetAllImage(m_pStudy);
			SetImagePrintingType(0);
			pBox->m_pUserProfile->m_nDefaultImagePrint = 0;
		}
		break;
	case 2: // selected in a series
		m_nTotalPrintImage = GetSelectedImageNo(m_pStudy);
		if (m_nTotalPrintImage > 0)
			SetSelectedImage(m_pStudy);
		else
		{
			AfxMessageBox(L"No Selected Images there. It'll be changed as all Image");
			m_nTotalPrintImage = m_pStudy->m_StudyContent.m_nImageCount;
			SetAllImage(m_pStudy);
			SetImagePrintingType(0);
			pBox->m_pUserProfile->m_nDefaultImagePrint = 0;
		}
		break;
	default:
		break;
	}
	// Get Total Page No.
	m_nTotalPageNo = m_nTotalPrintImage / m_nImageInPage;
	if (m_nTotalPrintImage % m_nImageInPage > 0)
		m_nTotalPageNo += 1;

	// Setup Series Wnd
	m_pPreview->SetSeriesLayout(m_nRow, m_nCol);
	m_pPreview->SetSeriesWndPosition(m_rtImageClient);
	m_pPreview->SetSeriesUniImageManager(m_pUniImageManager);

	if (m_pAnnotPageNo != NULL)
	{
		m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
	}

	SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	
	m_pPreview->Invalidate();
	Invalidate();

//	SetPageNo(TRUE);
//	m_pPreview->Invalidate();
	return TRUE;
}

void CPrintWnd::SetStudy(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		m_pStudy = pStudy;
		m_pStudyDataManager->SetStudy(pStudy);
	}
	// configure study data manager.
}

void CPrintWnd::SetDlgBar(CPrintBarDlg* pDlgBar)
{
	if (pDlgBar != NULL)
	{
		m_pPrintBarDlg = pDlgBar;
	}
}

void CPrintWnd::GetPreviewClientWnd(CRect* pClientRect)
{
	pClientRect->bottom -= m_nControlPartHeight;
}

void CPrintWnd::CalControlPart()
{
	CRect rtClient, rtControlPartAll;
	GetClientRect(&rtClient);
	
	int nButtonX = 40;
	int nButtonY = m_nControlPartHeight;

	rtControlPartAll.left = rtClient.left;
	rtControlPartAll.top = rtClient.bottom - m_nControlPartHeight;
	rtControlPartAll.right = rtClient.right;
	rtControlPartAll.bottom = rtClient.bottom;

	m_rtPageNoDisp.left = (rtControlPartAll.left + rtControlPartAll.Width() / 2) - (nButtonX / 2);
	m_rtPageNoDisp.top = rtControlPartAll.top;
	m_rtPageNoDisp.right = (rtControlPartAll.left + rtControlPartAll.Width() / 2) + (nButtonX / 2);
	m_rtPageNoDisp.bottom = rtControlPartAll.bottom;

	m_rtBtnPrev.left = m_rtPageNoDisp.left - nButtonX;
	m_rtBtnPrev.top = m_rtPageNoDisp.top;
	m_rtBtnPrev.right = m_rtPageNoDisp.left - 1;
	m_rtBtnPrev.bottom = m_rtPageNoDisp.bottom;

	m_rtBtnNext.left = m_rtPageNoDisp.right + 1;
	m_rtBtnNext.top = m_rtPageNoDisp.top;
	m_rtBtnNext.right = m_rtPageNoDisp.right + nButtonX;
	m_rtBtnNext.bottom = m_rtPageNoDisp.bottom;

}

void CPrintWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
	// TODO: Add your message handler code here
	// Do not call CWnd::OnPaint() for painting messages

	//dc.SetBkMode(TRANSPARENT);
	CRect rt;
	GetClientRect(&rt);
	CBrush brush, *poldbrush = NULL;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	dc.SetBkColor(RGB(255, 255, 255));
	dc.SetTextColor(RGB(0,0,0));

	CFont font, *poldfont;

	font.CreateFont(18, 0, 0, 0, 0, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Arial");

	poldfont = dc.SelectObject(&font);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
//	dc.Rectangle(m_rtPageNoDisp);
//	dc.SetTextAlign(TA_LEFT | TA_BASELINE);
//	dc.TextOutW(m_rtPageNoDisp.left + 10, m_rtPageNoDisp.bottom, m_strPageNo);
//	dc.DrawText(m_strPageNo, m_rtPageNoDisp, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

	dc.SelectObject(poldfont);
	dc.SelectObject(poldbrush);
	font.DeleteObject();
}
CString CPrintWnd::SetInfoBar(CString strText)
{
	CString strInfo, strSub, strSubMKUpper, strReturn;
	CStringArray strArray;

	strInfo = strText;

	int i = 0;
	while (AfxExtractSubString(strSub, strInfo, i++, L' '))
	{
		strSubMKUpper = strSub;
		strSubMKUpper.MakeUpper();
		if (strSubMKUpper == L"DATE")
		{
			strSub = GetCurDate();
		}
		else if (strSubMKUpper == L"TIME")
		{
			strSub = GetCurTime();
		}
		else if (strSubMKUpper == L"USERID")
		{
			//	strSub = m_pStudyDataManager->GetStudyData();
		}
		else if (strSubMKUpper == L"INSTITUTION")
		{
			strSub = m_pStudyDataManager->GetStudyData(ST_INSTITUTION);
		}
		else if (strSubMKUpper == L"PATIENTNAME")
		{
			strSub = m_pStudyDataManager->GetStudyData(ST_PATIENT_NAME);
		}
		else if (strSubMKUpper == L"PATIENTID")
		{
			strSub = m_pStudyDataManager->GetStudyData(ST_PATIENT_ID);
		}
		strArray.Add(strSub);
	}
	int nCount = strArray.GetCount();
	for (i = 0; i < nCount; i++)
	{
		strReturn += strArray.GetAt(i) + L" ";
	}
	return strReturn;
}

CString CPrintWnd::GetCurTime()
{
	CTime cTime = CTime::GetCurrentTime();
	CString strTime;
	strTime.Format(L"%02d:%02d:%02d", cTime.GetHour(), cTime.GetMinute(), cTime.GetSecond());
	return strTime;
}

CString CPrintWnd::GetCurDate()
{
	CTime cTime = CTime::GetCurrentTime();
	CString strDate;
	strDate.Format(L"%04d-%02d-%02d", cTime.GetYear(), cTime.GetMonth(), cTime.GetDay());
	return strDate;
}

void CPrintWnd::SetPageNo(BOOL bImagePrint)
{
	if (bImagePrint == FALSE)
	{
		POSITION pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		for (int i = 0; i < nCount; i++)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			POSITION posAnnot = NULL;
			posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
			while (posAnnot)
			{
				CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
				if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
				{
					if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
					{
						((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", i + 1, nCount);
					}
				}
			}
		}
	}
	else
	{
		POSITION pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		for (int i = 0; i < nCount; i++)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			POSITION posAnnot = NULL;
			posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
			while (posAnnot)
			{
				CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
				if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
				{
					if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
					{
						((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
					}
				}
			}
		}
	}
	
}

int CPrintWnd::GetKeyImageNo(CStudy* pStudy)
{
	int nIndex = 0;
	POSITION posS = NULL, posI = NULL;
	if (pStudy != NULL)
	{
		posS = pStudy->m_pSeriesList->GetHeadPosition();
		while (posS)
		{
			CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(posS);
			posI = pSeries->m_pImageObjectList->GetHeadPosition();
			while (posI)
			{
				CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
				if (pImageObj->m_ObjectContent.m_nKeyMark > 0)
					nIndex += 1;
			}
		}
	}

	return nIndex;
}

int CPrintWnd::GetSelectedImageNo(CStudy* pStudy)
{
	int nIndex = 0;
	POSITION posS = NULL, posI = NULL;
	if (pStudy != NULL)
	{
		posS = pStudy->m_pSeriesList->GetHeadPosition();
		while (posS)
		{
			CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(posS);
			posI = pSeries->m_pImageObjectList->GetHeadPosition();
			while (posI)
			{
				CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
				if (pImageObj->m_pUniImage->m_bSelected)
					nIndex += 1;
			}
		}
	}

	return nIndex;
}

void CPrintWnd::SetAllImage(CStudy* pStudy)
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
			m_pUniImageManager->m_pUniImageList->RemoveAll();
	}
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pStudy != NULL)
	{
		if (pBox->m_pUserProfile->m_bInExam)
		{
			POSITION posS = NULL, posI = NULL;
			posS = pStudy->m_pSeriesList->GetHeadPosition();
			while (posS)
			{
				CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(posS);
				posI = pSeries->m_pImageObjectList->GetHeadPosition();
				while (posI)
				{
					CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
					m_pUniImageManager->AddImage(pImageObj->m_pUniImage);
				}
			}
		}
		else
		{
			CSeries* pSeries = pStudy->GetSeries(pStudy->m_nCurSeriesNo);
			POSITION posI = pSeries->m_pImageObjectList->GetHeadPosition();
			while (posI)
			{
				CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
				m_pUniImageManager->AddImage(pImageObj->m_pUniImage);
			}
			m_nTotalPrintImage = pSeries->m_SeriesContent.m_nImageCount;
		}
	}
}

void CPrintWnd::SetKeyImage(CStudy* pStudy)
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
			m_pUniImageManager->m_pUniImageList->RemoveAll();
	}
	if (pStudy != NULL)
	{
		POSITION posS = NULL, posI = NULL;
		posS = pStudy->m_pSeriesList->GetHeadPosition();
		while (posS)
		{
			CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(posS);
			posI = pSeries->m_pImageObjectList->GetHeadPosition();
			while (posI)
			{
				CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
				if (pImageObj->m_ObjectContent.m_nKeyMark > 0)
					m_pUniImageManager->AddImage(pImageObj->m_pUniImage);
			}
		}
	}
}

void CPrintWnd::SetSelectedImage(CStudy* pStudy)
{
	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
			m_pUniImageManager->m_pUniImageList->RemoveAll();
	}
	if (pStudy != NULL)
	{
		POSITION posS = NULL, posI = NULL;
		posS = pStudy->m_pSeriesList->GetHeadPosition();
		while (posS)
		{
			CSeries* pSeries = (CSeries*)pStudy->m_pSeriesList->GetNext(posS);
			posI = pSeries->m_pImageObjectList->GetHeadPosition();
			while (posI)
			{
				CImageObject* pImageObj = (CImageObject*)pSeries->m_pImageObjectList->GetNext(posI);
				if (pImageObj->m_pUniImage->m_bSelected)
					m_pUniImageManager->AddImage(pImageObj->m_pUniImage);
			}
		}
	}
}

void CPrintWnd::SetImagePrintingType(int nType)
{
	m_pPrintBarDlg->SetImagePrintingType(nType);
}


// set page no by scroll in CPrintSeriesWnd
LRESULT CPrintWnd::OnPrintImageScrollNext(WPARAM wParam, LPARAM lParam)
{
	if (m_nCurrentPageNo + 1 <= m_nTotalPageNo)
		m_nCurrentPageNo += 1;

	POSITION pos = m_PreViewWndList.GetHeadPosition();
	int nCount = m_PreViewWndList.GetCount();
	for (int i = 0; i < nCount; i++)
	{
		CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		POSITION posAnnot = NULL;
		posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
		while (posAnnot)
		{
			CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
			if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
			{
				if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
				{
					((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
				}
			}
		}
	}
	if (m_pAnnotPageNo != NULL)
	{
		m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
		m_pPreview->Invalidate(FALSE);
	}
		
	SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	return 0;
}
// set page no by scroll in CPrintSeriesWnd
LRESULT CPrintWnd::OnPrintImageScrollPrev(WPARAM wParam, LPARAM lParam)
{
	if (m_nCurrentPageNo - 1 >= 1)
		m_nCurrentPageNo -= 1;

	POSITION pos = m_PreViewWndList.GetHeadPosition();
	int nCount = m_PreViewWndList.GetCount();
	for (int i = 0; i < nCount; i++)
	{
		CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
		POSITION posAnnot = NULL;
		posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
		while (posAnnot)
		{
			CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
			if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
			{
				if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
				{
					((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
				}
			}
		}
	}
	if (m_pAnnotPageNo != NULL)
	{
		m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
		m_pPreview->Invalidate(FALSE);
	}
		
	SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
	return 0;
}

void CPrintWnd::SetFirstPreview()
{
	if (m_bImagePrintMode == FALSE)
	{
		CPrintPreviewWnd* pPreview = NULL;
		//pPreview = GetNextPreview();
		pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetHead();
		if (pPreview != NULL)
		{
			m_pPreview = pPreview;

			m_PosPreview = m_PreViewWndList.GetHeadPosition();

			ShowAllPreview(FALSE);

			m_pPreview->ShowWindow(SW_SHOW);

			m_nCurrentPageNo = 1;

			POSITION pos = m_PreViewWndList.GetHeadPosition();
			int nCount = m_PreViewWndList.GetCount();
			for (int i = 0; i < nCount; i++)
			{
				CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
				POSITION posAnnot = NULL;
				posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
				while (posAnnot)
				{
					CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
					if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
					{
						if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
						{
							((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
						}
					}
				}
			}
			m_pPreview->Invalidate();
		}
	}
	else
	{
		//m_pPreview->OnNextPage();
		
		m_pPreview->m_pSeriesWnd->SetFirstPage();

		//if (m_nCurrentPageNo + 1 <= m_nTotalPageNo)
		m_nCurrentPageNo = 1;

		POSITION pos = m_PreViewWndList.GetHeadPosition();
		int nCount = m_PreViewWndList.GetCount();
		for (int i = 0; i < nCount; i++)
		{
			CPrintPreviewWnd* pPreview = (CPrintPreviewWnd*)m_PreViewWndList.GetNext(pos);
			POSITION posAnnot = NULL;
			posAnnot = pPreview->m_AnnotationManager.m_Annotation.GetHeadPosition();
			while (posAnnot)
			{
				CAnnotation* pAnnot = (CAnnotation*)pPreview->m_AnnotationManager.m_Annotation.GetNext(posAnnot);
				if (pAnnot->m_nObjectType == TOOL_STATIC_TEXT)
				{
					if (((CAPrintStaticText*)pAnnot)->m_strStaticText == L"PAGENO")
					{
						((CAPrintStaticText*)pAnnot)->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);
					}
				}
			}
		}
		if (m_pAnnotPageNo != NULL)
			m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_nCurrentPageNo, m_nTotalPageNo);

		SetPageNo(m_nCurrentPageNo, m_nTotalPageNo);
			m_pPreview->Invalidate(FALSE);
	}
}

void CPrintWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_pStudyDataManager != NULL)
		delete m_pStudyDataManager;

	ClosePreview();

	m_PreViewWndList.RemoveAll();

	if (m_pImgDes != NULL)
	{
		freeimage(m_pImgDes);
		delete m_pImgDes;
		m_pImgDes = NULL;
	}
	if (m_pBtnNext != NULL)
	{
		m_pBtnNext->DestroyWindow();
		delete m_pBtnNext;
	}
	if (m_pBtnPrev != NULL)
	{
		m_pBtnPrev->DestroyWindow();
		delete m_pBtnPrev;
	}
	if (m_pBtnPageNo != NULL)
	{
		m_pBtnPageNo->DestroyWindow();
		delete m_pBtnPageNo;
	}

	if (m_pUniImageManager != NULL)
	{
		if (m_pUniImageManager->m_pUniImageList != NULL)
			m_pUniImageManager->m_pUniImageList->RemoveAll();

		delete m_pUniImageManager;
		m_pUniImageManager = NULL;
	}
}
