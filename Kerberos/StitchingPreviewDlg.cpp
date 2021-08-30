// StitchingPreviewDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingPreviewDlg.h"
#include "afxdialogex.h"
#include "StitchingCtrlWnd.h"
#include "StitchingWnd.h"
#include "UniDataBox.h"
#include "StitchingManager.h"
#include "StitchingToolFrame.h"
#include "StitchingToolWnd.h"
#include "StitchingToolView.h"
#include "StitchingOverviewWnd.h"
#include "StitchingWnd.h"
#include "StitchingObject.h"
#include "ImageObject.h"
#include "UniImage.h"

// CStitchingPreviewDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CStitchingPreviewDlg, CDialogEx)

CStitchingPreviewDlg::CStitchingPreviewDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_STITCHING_PREVIEW_DLG, pParent)
{
	m_bInitialize = FALSE;
}

CStitchingPreviewDlg::~CStitchingPreviewDlg()
{
}

void CStitchingPreviewDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ST_ST_PREVIEW_DISP, m_stStitchingPreviewDisp);
	DDX_Control(pDX, IDOK, m_btnSave);
}


BEGIN_MESSAGE_MAP(CStitchingPreviewDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CStitchingPreviewDlg::OnSave)
	ON_BN_CLICKED(IDCANCEL, &CStitchingPreviewDlg::OnCancel)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
END_MESSAGE_MAP()


// CStitchingPreviewDlg 메시지 처리기입니다.


void CStitchingPreviewDlg::OnSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnOK();
}


void CStitchingPreviewDlg::OnCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	//m_pStitchingTarget->m_pIO->m_pUniImage->DeleteImage();
	//m_pStitchingTarget->m_matColor.release();
	//m_pStitchingTarget->m_matLaplacianSrc.release();

	//int nTotal = m_pvStitchingObs->size(), nWidth = 0, nHeight = 0;

	//for (int i = 0; i < nTotal; i++)
	//{
	//	CImageObject* pIO = m_pvStitchingObs->at(i)->m_pIO;
	//	if (pIO)
	//	{
	//		if (pIO->m_pUniImage)
	//		{
	//			if (nWidth < pIO->m_pUniImage->m_nOriWidth)
	//				nWidth = pIO->m_pUniImage->m_nOriWidth;
	//			if (nHeight < pIO->m_pUniImage->m_nOriHeight)
	//				nHeight = pIO->m_pUniImage->m_nOriHeight;
	//		}
	//	}
	//}

	//nWidth = (nWidth + nWidth * 3 / 5);
	//nHeight = nHeight * nTotal;

	//// Create Big Mat for Target
	//m_pStitchingTarget->m_pIO->m_pUniImage->CreateImage();
	//m_pStitchingTarget->m_pIO->m_pUniImage->AllocRaw(0, nWidth, nHeight, CV_16UC1);
	//m_pStitchingTarget->m_pIO->m_pUniImage->m_nOriWidth = nWidth;
	//m_pStitchingTarget->m_pIO->m_pUniImage->m_nOriHeight = nHeight;
	////pStObTarget->m_pIO->m_pUniImage->m_matRaw.zeros(Size(nWidth, nHeight), CV_16UC1);
	//m_pStitchingTarget->m_pIO->m_pUniImage->m_matRaw *= 0;

	CDialogEx::OnCancel();
}


void CStitchingPreviewDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rtClient;
	GetClientRect(rtClient);
	DrawImage(&dc, m_rtDisp);
}

BOOL CStitchingPreviewDlg::DrawImage(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	CUniImage* pUniImage = NULL;
	if (m_pStitchingTarget != NULL)
	{
		if (m_pStitchingTarget->m_pIO != NULL)
			pUniImage = m_pStitchingTarget->m_pIO->m_pUniImage;
		else
			return FALSE;
	}
	else
		return FALSE;
	
	if (pUniImage != NULL && pUniImage->m_pImageDes != NULL)
	{
		rtImageClient = rtClient;
		rtDisplay = pUniImage->CalDisplayRect(rtImageClient);
		//rtDisplay.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		// Double Buffering ------------------------------------------------------
		//rtClient.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		memDC.CreateCompatibleDC(pDC);
		//memBitmap.CreateCompatibleBitmap(pDC, rtDisplay.Width(), rtDisplay.Height());
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		pOldBrush = memDC.SelectObject(&blackBrush);
		memDC.Rectangle(&rtClient);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		StretchDIBits(
			memDC.GetSafeHdc(),
			rtDisplay.left,
			rtDisplay.top,
			rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
			rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
			0,
			0,
			pUniImage->GetImageDes()->endx,
			pUniImage->GetImageDes()->endy,
			pUniImage->GetImageDes()->ibuff,
			(BITMAPINFO*)(pUniImage->GetImageDes()->bmh),
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS
									  /* StretchDIBits Arguments
									  2: XDest [in] The x-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  3: YDest [in] The y-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  4: nDestWidth [in] The width, in logical units, of the destination rectangle.
									  5: nDestHeight [in] The height, in logical units, of the destination rectangle.
									  6: XSrc [in] The x-coordinate, in pixels, of the source rectangle in the image.
									  7: YSrc [in] The y-coordinate, in pixels, of the source rectangle in the image.
									  8: nSrcWidth [in] The width, in pixels, of the source rectangle in the image.

									  9: nSrcHeight [in] The height, in pixels, of the source rectangle in the image.
									  */


		pDC->BitBlt(
			rtClient.left, //0, //rtDisplay.left, 
			rtClient.top,  //0, //rtDisplay.top, 
			rtClient.Width(), //rtDisplay.Width(), 
			rtClient.Height(), //rtDisplay.Height(), 
			&memDC,
			0,
			0,
			SRCCOPY);

		/* BitBlt Arguments
		1: x, Specifies the logical x-coordinate of the upper-left corner of the destination rectangle.
		2: y, Specifies the logical y-coordinate of the upper-left corner of the destination rectangle.
		3: nWidth, Specifies the width (in logical units) of the destination rectangle and source bitmap.
		4: nHeight, Specifies the height (in logical units) of the destination rectangle and source bitmap.
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied. It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/

		memDC.SelectObject(poldBitmap);
		memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();

	}
	else
		return FALSE;

	return TRUE;
}


void CStitchingPreviewDlg::OnSize(UINT nType, int cx, int cy)
{
	CDialogEx::OnSize(nType, cx, cy);
	if (m_bInitialize)
	{
		m_stStitchingPreviewDisp.GetClientRect(m_rtDisp);
		ClientToScreen(m_rtDisp);
	}

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CStitchingPreviewDlg::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnLButtonDown(nFlags, point);
}


void CStitchingPreviewDlg::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnLButtonUp(nFlags, point);
}


void CStitchingPreviewDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CDialogEx::OnMouseMove(nFlags, point);
}


BOOL CStitchingPreviewDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	GetDlgItem(IDC_ST_ST_PREVIEW_DISP)->GetWindowRect(&m_rtDisp);
	ScreenToClient(&m_rtDisp);
	//m_stStitchingPreviewDisp.GetClientRect(m_rtDisp);
	//ClientToScreen(m_rtDisp);
	m_bInitialize = TRUE;
	m_btnSave.ShowWindow(SW_HIDE);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
