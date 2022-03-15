// StitchingToolView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingToolView.h"
#include "UserProfile.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UniFBManager.h"
#include "study.h"
#include "series.h"
#include "StudyWnd.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "UniImage.h"
#include "UniDataBox.h"
#include "StitchingManager.h"
#include "StitchingToolFrame.h"
#include "StitchingToolWnd.h"
#include "StitchingToolView.h"
#include "StitchingWnd.h"
#include "StitchingCtrlWnd.h"
#include "MainFrm.h"
#include "StitchingOverviewWnd.h"
// CStitchingToolView

IMPLEMENT_DYNCREATE(CStitchingToolView, CFormView)

CStitchingToolView::CStitchingToolView()
	: CFormView(IDD_FORMVIEW_STITCHING_TOOL)
	, m_nRadioSelect(0)
{
	m_pParentFrame = NULL;
	m_bkCol = DEFAULT_BK_COL;
	m_outLineCol = DEFAULT_BK_COL;
	//m_outLineCol = DEFAULT_WHITE;
	m_nOutline = 1;
	m_dTrans = 1.0;
	m_bInitialized = FALSE;
	m_bClear = FALSE;
	m_bSoft = FALSE;
}

CStitchingToolView::~CStitchingToolView()
{
}

void CStitchingToolView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Radio(pDX, IDC_RADIO1, m_nRadioSelect);
	DDX_Control(pDX, IDC_CB_ST_MOVE_PIXEL, m_cbStMovePixel);
	DDX_Control(pDX, IDC_BTN_ST_UP, m_btnStUp);
	DDX_Control(pDX, IDC_BTN_ST_LEFT, m_btnStLeft);
	DDX_Control(pDX, IDC_BTN_ST_RIGHT, m_btnStRight);
	DDX_Control(pDX, IDC_BTN_ST_DOWN, m_btnStDown);
	DDX_Control(pDX, IDC_BTN_ST_STITCHING, m_btnStStitching);
	DDX_Control(pDX, IDC_BTN_ST_SAVE, m_btnStSave);
	DDX_Control(pDX, IDC_CB_ST_MOVE_MUL, m_cbStMoveMul);
	DDX_Control(pDX, IDC_BTN_ST_TOP, m_btnStTop);
	DDX_Control(pDX, IDC_BTN_ST_BOTTOM, m_btnStBottom);
	DDX_Control(pDX, IDC_BTN_ST_PAN, m_btnStPan);
	DDX_Control(pDX, IDC_BTN_ST_ZOOM, m_btnStZoom);
	DDX_Control(pDX, IDC_BTN_ST_WL, m_btnStWL);
	DDX_Control(pDX, IDC_BTN_ST_FIT, m_btnStFit);
	DDX_Control(pDX, IDC_BTN_ST_FIT_LR, m_btnStFitLR);

	DDX_Control(pDX, IDC_CB_ST_TRANSPARENCY, m_cbStTrans);
	DDX_Control(pDX, IDC_ED_ST_MOVE_PIXEL, m_edMovePixelDisp);
	DDX_Control(pDX, IDC_BTN_ST_PREVIEW, m_btnStPreview);
	DDX_Control(pDX, IDC_CK_ST_CLEAR, m_ckClear);
	DDX_Control(pDX, IDC_CK_ST_SOFT, m_ckSoft);
	DDX_Control(pDX, IDC_CB_ST_CLEAR, m_cbStClear);
	DDX_Control(pDX, IDC_CB_ST_SOFT, m_cbStSoft);
	DDX_Control(pDX, IDC_ST_POST_PROCESSING, m_stPostProcessing);
	DDX_Control(pDX, IDC_BTN_ST_CLOSE, m_btnStClose);
	DDX_Control(pDX, IDC_BTN_ST_SAVE_ONLY, m_btnStSaveOnly);
	DDX_Control(pDX, IDC_CK_ST_SHOW_GUIDE, m_ckShowGuide);
}

BEGIN_MESSAGE_MAP(CStitchingToolView, CFormView)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	
	ON_BN_CLICKED(IDC_BTN_ST_UP, &CStitchingToolView::OnBtnStUp)
	ON_BN_CLICKED(IDC_BTN_ST_LEFT, &CStitchingToolView::OnBtnStLeft)
	ON_BN_CLICKED(IDC_BTN_ST_RIGHT, &CStitchingToolView::OnBtnStRight)
	ON_BN_CLICKED(IDC_BTN_ST_DOWN, &CStitchingToolView::OnBtnStDown)
	ON_BN_CLICKED(IDC_BTN_ST_STITCHING, &CStitchingToolView::OnBtnStStitching)
	ON_BN_CLICKED(IDC_BTN_ST_SAVE, &CStitchingToolView::OnBtnStSave)
	ON_BN_CLICKED(IDC_BTN_ST_PAN, &CStitchingToolView::OnBtnStPan)
	ON_BN_CLICKED(IDC_BTN_ST_ZOOM, &CStitchingToolView::OnBtnStZoom)
	ON_BN_CLICKED(IDC_BTN_ST_WL, &CStitchingToolView::OnBtnStWL)
	ON_BN_CLICKED(IDC_BTN_ST_FIT, &CStitchingToolView::OnBtnStFit)
	ON_BN_CLICKED(IDC_BTN_ST_FIT_LR, &CStitchingToolView::OnBtnStFitLR)
	ON_BN_CLICKED(IDC_BTN_ST_TOP, &CStitchingToolView::OnBtnStTop)
	ON_BN_CLICKED(IDC_BTN_ST_BOTTOM, &CStitchingToolView::OnBtnStBottom)
	ON_WM_HSCROLL()
	ON_CBN_SELCHANGE(IDC_CB_ST_TRANSPARENCY, &CStitchingToolView::OnCbStTransparency)
	ON_CBN_SELCHANGE(IDC_CB_ST_MOVE_MUL, &CStitchingToolView::OnSelchangeCbStMoveMul)
	ON_CBN_SELCHANGE(IDC_CB_ST_MOVE_PIXEL, &CStitchingToolView::OnSelchangeCbStMovePixel)
	ON_BN_CLICKED(IDC_RADIO1, &CStitchingToolView::OnBnClickedRadio1)
	ON_BN_CLICKED(IDC_RADIO2, &CStitchingToolView::OnBnClickedRadio2)
	ON_BN_CLICKED(IDC_RADIO3, &CStitchingToolView::OnBnClickedRadio3)
	ON_BN_CLICKED(IDC_BTN_ST_PREVIEW, &CStitchingToolView::OnBtnStPreview)
	ON_BN_CLICKED(IDC_BTN_ST_SAVE_ONLY, &CStitchingToolView::OnBtnStSaveOnly)
	ON_BN_CLICKED(IDC_BTN_ST_CLOSE, &CStitchingToolView::OnBtnStClose)
	ON_BN_CLICKED(IDC_CK_ST_SHOW_GUIDE, &CStitchingToolView::OnCkStShowGuide)
END_MESSAGE_MAP()


// CStitchingToolView 진단입니다.

#ifdef _DEBUG
void CStitchingToolView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CStitchingToolView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CStitchingToolView 메시지 처리기입니다.


void CStitchingToolView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	m_btnStTop.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStBottom.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStPan.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnStPan.ShowWindow(SW_HIDE);
	m_btnStZoom.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnStZoom.ShowWindow(SW_HIDE);
	m_btnStWL.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnStWL.ShowWindow(SW_HIDE);
	m_btnStFit.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStFitLR.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStMovePixel.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStUp.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStLeft.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStRight.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStDown.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStStitching.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStSave.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStPreview.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStTrans.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnStClose.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnStSaveOnly.SetTheme(xtpControlThemeVisualStudio2012Dark);;


	m_cbStTrans.AddString(L"100");
	m_cbStTrans.AddString(L"90");
	m_cbStTrans.AddString(L"80");
	m_cbStTrans.AddString(L"70");
	m_cbStTrans.AddString(L"60");
	m_cbStTrans.AddString(L"50");
	m_cbStTrans.AddString(L"40");
	m_cbStTrans.AddString(L"30");
	m_cbStTrans.AddString(L"20");
	m_cbStTrans.SetCurSel(0);

	m_cbStMovePixel.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStMovePixel.AddString(L"1");
	m_cbStMovePixel.AddString(L"2");
	m_cbStMovePixel.AddString(L"3");
	m_cbStMovePixel.AddString(L"4");
	m_cbStMovePixel.AddString(L"5");
	m_cbStMovePixel.AddString(L"6");
	m_cbStMovePixel.AddString(L"7");
	m_cbStMovePixel.AddString(L"8");
	m_cbStMovePixel.AddString(L"9");
	m_cbStMovePixel.AddString(L"10");
	m_cbStMovePixel.SetCurSel(0);
	m_cbStMoveMul.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStMoveMul.AddString(L"x 1");
	m_cbStMoveMul.AddString(L"x 10");
	m_cbStMoveMul.AddString(L"x 100");
	m_cbStMoveMul.SetCurSel(0);

	//m_ckClear.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_ckSoft.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStClear.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStSoft.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbStClear.AddString(L"1");
	m_cbStClear.AddString(L"2");
	m_cbStClear.AddString(L"3");
	m_cbStClear.AddString(L"4");
	m_cbStClear.AddString(L"5");
	m_cbStClear.SetCurSel(0);
	m_cbStSoft.AddString(L"1");
	m_cbStSoft.AddString(L"2");
	m_cbStSoft.AddString(L"3");
	m_cbStSoft.AddString(L"4");
	m_cbStSoft.AddString(L"5");
	m_cbStSoft.SetCurSel(0);

	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) *  nMul;

	CString strMove;
	strMove.Format(L" %d Image move  %d Pixels", nIndex, nInterval);
	m_edMovePixelDisp.SetWindowTextW(strMove);

	m_edMovePixelDisp.SetTheme(xtpControlThemeVisualStudio2012Dark);

	GetDlgItem(IDC_RADIO4)->ShowWindow(SW_HIDE);
	GetDlgItem(IDC_RADIO5)->ShowWindow(SW_HIDE);
	m_btnStStitching.ShowWindow(SW_HIDE);

	m_brCheck.CreateSolidBrush(DEFAULT_BK_COL);

	m_ckShowGuide.SetCheck(BST_CHECKED);

	m_bInitialized = TRUE;
}


void CStitchingToolView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CPen		pen, penHisto, *poldpen = NULL;
	CBrush brush, brushHisto, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	dc.SetBkColor(m_bkCol);

	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);

	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);

	CRect rtBtn;
	m_btnStTop.GetClientRect(&rtBtn);
	m_btnStUp.GetClientRect(&rtBtn);
	m_btnStFit.GetClientRect(&rtBtn);
	m_btnStPreview.GetClientRect(&rtBtn);

}


HBRUSH CStitchingToolView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{

	if (pWnd->GetDlgCtrlID() == IDC_CK_ST_CLEAR)
	{
		pDC->SetBkColor(DEFAULT_BK_COL);
		return (HBRUSH)m_brCheck;
	}

	case CTLCOLOR_STATIC:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	case CTLCOLOR_BTN:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	case CTLCOLOR_EDIT:
	{
		pDC->SetBkMode(TRANSPARENT);
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	default:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
		break;
	}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CStitchingToolView::OnBtnStUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;
	
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;

	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * -1 * nMul;
	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->MoveStitchingObject(nIndex, 0, nInterval);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStLeft()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * -1 * nMul;
	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->MoveStitchingObject(nIndex, nInterval, 0);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStRight()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * 1* nMul;
	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->MoveStitchingObject(nIndex, nInterval, 0);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * 1* nMul;
	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->MoveStitchingObject(nIndex, 0, nInterval);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStStitching()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
}


void CStitchingToolView::OnBtnStSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();

	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		int nClear = m_cbStClear.GetCurSel() + 1;
		int nSoft = m_cbStSoft.GetCurSel() + 1;
		if (m_ckClear.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bClear = TRUE;
			pStMan->m_dClear = nClear;
		}
		else
		{
			pStMan->m_bClear = FALSE;
			pStMan->m_dClear = nClear;
		}
		if (m_ckSoft.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bSoft = TRUE;
			pStMan->m_dSoft = nSoft;
		}
		else
		{
			pStMan->m_bSoft = FALSE;
			pStMan->m_dSoft = nSoft;
		}

		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				if (pStMan->IsWorking() == TRUE)
				{
					if (pStMan->UpdateStitchingObject() == TRUE)
					{

					}
				}
				CImageObject* pIO = pStMan->m_pSeriesAdd->GetImageObject(0);
				if (pIO != NULL)
				{
					if (pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes != NULL)
						{
							pIO->m_pUniThumb->DeleteImage();
							pIO->m_pUniThumb->CreateThumbImage();
							ResizeImageByInterpToDest(pIO->m_pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
							if (pIO->m_pUniThumb->m_pImageDes != NULL && (pIO->m_pUniThumb->m_pImageDes->endx > 0 && pIO->m_pUniThumb->m_pImageDes->endy > 0))
							{
								pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
								pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;
								pStMan->m_pTargetStudyWnd->UpdateThumbnailImage(pStMan->m_pSeriesAdd);
							}
						}
					}
				}
			}
		}

		if (pStMan->IsWorking() == TRUE)
		{
			pStMan->StopWorking();
			pStMan->Clean();

			Initialize();

			GetStWnd()->Invalidate();
			Sleep(500);
			((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ActiveTabWnd(2);
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}

void CStitchingToolView::ResizeImageByInterpToDest(imgdes *image, imgdes*timage)
{
	//imgdes timage;
	int dx, dy, rcode, pct = 10; // 50% reduction
	int mode = RESIZEBILINEAR; // Bilinear interpolation

								// Allocate space for the new DIB
	if (image != NULL)
	{
		dx = (int)(((long)(image->endx - image->stx + 1)) * pct / 100);
		dy = (int)(((long)(image->endy - image->sty + 1)) * pct / 100);

		if ((rcode = allocimage(timage, dx, dy,
			image->bmh->biBitCount)) == NO_ERROR) {
			// Resize Image into timage
			if ((rcode = resizeex(image, timage, mode)) == NO_ERROR) {
				;
			}
			else // Error in resizing image, release timage memory
			{
				freeimage(timage);
				timage = NULL;
			}
		}
	}
}

CStitchingToolWnd* CStitchingToolView::GetStToolWnd()
{
	CStitchingToolWnd* pWnd = NULL;

	pWnd = m_pParentFrame->m_pStToolWnd;

	return pWnd;
}

CStitchingWnd* CStitchingToolView::GetStWnd()
{
	CStitchingWnd* pWnd = NULL;

	pWnd = GetStToolWnd()->m_pStWnd;

	return pWnd;
}
void CStitchingToolView::Initialize()
{
	m_cbStTrans.SetCurSel(0);
	m_cbStMovePixel.SetCurSel(0);
	m_cbStMoveMul.SetCurSel(0);

	m_nRadioSelect = 0;
	UpdateData(FALSE);

	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) *  nMul;

	CString strMove;
	strMove.Format(L" %d Image move  %d Pixels", nIndex, nInterval);
	m_edMovePixelDisp.SetWindowTextW(strMove);

	GetStWnd()->m_pStCtrlWnd->Initialize();
	GetStWnd()->m_pStOverviewWnd->Initialize();

	m_bInitialized = TRUE;
	m_ckShowGuide.SetCheck(BST_CHECKED);
	m_ckClear.SetCheck(BST_UNCHECKED);
	m_ckSoft.SetCheck(BST_UNCHECKED);

	CRect rtBtn;
	m_btnStTop.GetClientRect(&rtBtn);
	m_btnStUp.GetClientRect(&rtBtn);
	m_btnStFit.GetClientRect(&rtBtn);
	m_btnStPreview.GetClientRect(&rtBtn);
	

	m_cbStTrans.SetCurSel(0);
	m_dTrans = 100.0;
}
void CStitchingToolView::OnBtnStPan()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetStWnd()->m_pStCtrlWnd->SetFunc(0);
}


void CStitchingToolView::OnBtnStZoom()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetStWnd()->m_pStCtrlWnd->SetFunc(1);
}


void CStitchingToolView::OnBtnStWL()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetStWnd()->m_pStCtrlWnd->SetFunc(2);
}


void CStitchingToolView::OnBtnStFit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetStWnd()->m_pStCtrlWnd->SetFunc(3);
}


void CStitchingToolView::OnBtnStFitLR()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	GetStWnd()->m_pStCtrlWnd->SetFunc(4);
}


void CStitchingToolView::OnBtnStTop()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;

	//SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->TopStObject(nIndex);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
	//SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStBottom()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	UpdateData();
	int nIndex = m_nRadioSelect;

	//SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				pStMan->BottomStObject(nIndex);
				//pStMan->UpdateStitchingObject();
			}
		}
	}
	GetStWnd()->Invalidate(FALSE);
}


void CStitchingToolView::OnCbStTransparency()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nCurSel = m_cbStTrans.GetCurSel();
	
	m_dTrans = 1.0 - (nCurSel*0.1);

	GetStWnd()->Invalidate(FALSE);
}


void CStitchingToolView::OnSelchangeCbStMoveMul()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * nMul;

	CString strMove;
	strMove.Format(L" %d Image move  %d Pixels", nIndex +1, nInterval);
	m_edMovePixelDisp.SetWindowTextW(strMove);
}


void CStitchingToolView::OnSelchangeCbStMovePixel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	int nIndex = m_nRadioSelect;
	int nMul = m_cbStMoveMul.GetCurSel();
	if (nMul == 0) nMul = 1;
	else if (nMul == 1) nMul = 10;
	else if (nMul == 2) nMul = 100;
	int nInterval = (m_cbStMovePixel.GetCurSel() + 1) * nMul;

	CString strMove;
	strMove.Format(L" %d Image move  %d Pixels", nIndex + 1, nInterval);
	m_edMovePixelDisp.SetWindowTextW(strMove);
}

void CStitchingToolView::OnBnClickedRadio1()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	pStMan->m_nIndex = m_nRadioSelect;
	GetStWnd()->Invalidate(FALSE);
	
}

void CStitchingToolView::OnBnClickedRadio2()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	pStMan->m_nIndex = m_nRadioSelect;
	GetStWnd()->Invalidate(FALSE);
}

void CStitchingToolView::OnBnClickedRadio3()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	pStMan->m_nIndex = m_nRadioSelect;
	GetStWnd()->Invalidate(FALSE);
}

void CStitchingToolView::OnBtnStPreview()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	UpdateData(TRUE);
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();

	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		int nClear = m_cbStClear.GetCurSel() + 1;
		int nSoft = m_cbStSoft.GetCurSel() + 1;
		if (m_ckClear.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bClear = TRUE;
			pStMan->m_dClear = nClear;
		}
		else
		{
			pStMan->m_bClear = FALSE;
			pStMan->m_dClear = nClear;
		}
		if (m_ckSoft.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bSoft = TRUE;
			pStMan->m_dSoft = nSoft;
		}
		else
		{
			pStMan->m_bSoft = FALSE;
			pStMan->m_dSoft = nSoft;
		}
		
		pStMan->InitializedStitchingResult();

		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				if (pStMan->IsWorking() == TRUE)
				{
					if (pStMan->PreviewStitchingObject() == TRUE)
					{

					}
				}
			}
		}

		//if (pStMan->IsWorking() == TRUE)
		//{
		//	pStMan->StopWorking();
		//	pStMan->Clean();

		//	Initialize();

		//	GetStWnd()->Invalidate();
		//	Sleep(500);
		//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ActiveTabWnd(2);
		//}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));

}


void CStitchingToolView::OnBtnStSaveOnly()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();

	SetCursor(LoadCursor(NULL, IDC_WAIT));
	if (pStMan)
	{
		int nClear = m_cbStClear.GetCurSel() + 1;
		int nSoft = m_cbStSoft.GetCurSel() + 1;
		if (m_ckClear.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bClear = TRUE;
			pStMan->m_dClear = nClear;
		}
		else
		{
			pStMan->m_bClear = FALSE;
			pStMan->m_dClear = nClear;
		}
		if (m_ckSoft.GetCheck() == BST_CHECKED)
		{
			pStMan->m_bSoft = TRUE;
			pStMan->m_dSoft = nSoft;
		}
		else
		{
			pStMan->m_bSoft = FALSE;
			pStMan->m_dSoft = nSoft;
		}

		if (pStMan->m_pTargetStudyWnd != NULL)
		{
			if (pStMan->m_pSeriesAdd != NULL)
			{
				if (pStMan->IsWorking() == TRUE)
				{
					pStMan->InitializedStitchingResult();

					if (pStMan->UpdateStitchingObject() == TRUE)
					{
						CImageObject* pIO = pStMan->m_pSeriesAdd->GetImageObject(0);
						if (pIO != NULL)
						{
							if (pIO->m_pUniImage != NULL)
							{
								if (pIO->m_pUniImage->m_pImageDes != NULL)
								{
									pIO->m_pUniThumb->DeleteImage();
									pIO->m_pUniThumb->CreateThumbImage();
									ResizeImageByInterpToDest(pIO->m_pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
									if (pIO->m_pUniThumb->m_pImageDes != NULL && (pIO->m_pUniThumb->m_pImageDes->endx > 0 && pIO->m_pUniThumb->m_pImageDes->endy > 0))
									{
										pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
										pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;
										pStMan->m_pTargetStudyWnd->UpdateThumbnailImage(pStMan->m_pSeriesAdd);
									}
								}
							}
						}

						
					}
				}
			}
		}

		//if (pStMan->IsWorking() == TRUE)
		//{
		//	pStMan->StopWorking();
		//	pStMan->Clean();

		//	Initialize();

		//	GetStWnd()->Invalidate();
		//	Sleep(500);
		//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ActiveTabWnd(2);
		//}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnBtnStClose()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();

	SetCursor(LoadCursor(NULL, IDC_WAIT));

	if (pStMan->IsWorking() == TRUE)
	{
		pStMan->StopWorking();
		pStMan->Clean();

		Initialize();

		GetStWnd()->Invalidate();
		Sleep(500);
		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ActiveTabWnd(2);
	}
	
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}


void CStitchingToolView::OnCkStShowGuide()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStitchingManager* pStMan = pBox->GetStMan();
	BOOL bGuide;
	if (m_ckShowGuide.GetCheck() == BST_CHECKED)
	{
		bGuide = TRUE;
	}
	else
		bGuide = FALSE;
	
	pStMan->m_bShowGuide = bGuide;
	GetStWnd()->Invalidate();
}
