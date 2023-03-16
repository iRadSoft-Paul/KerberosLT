#include "stdafx.h"
#include "Kerberos.h"
#include "StitchingManager.h"
#include "StitchingObject.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "StudyWnd.h"
#include "ThumbImgWnd.h"
#include "ThumbView.h"
#include "ThumbWnd.h"
#include "UniImage.h"
#include "ExamBuilder.h"
#include "AddProcedureDlg.h"
#include "StitchingToolWnd.h"
#include "StitchingToolFrame.h"
#include "StitchingToolView.h"
#include "StitchingWnd.h"
#include "UniDataBox.h"
#include "StitchingPreviewDlg.h"
#include "MainFrm.h"
#include "MasterWnd.h"
using namespace Gdiplus;

class LaplacianBlending {
private:
	Mat_<Vec3f> left;
	Mat_<Vec3f> right;
	Mat_<float> blendMask;
	vector<Mat_<Vec3f> > leftLapPyr, rightLapPyr, resultLapPyr;
	Mat leftSmallestLevel, rightSmallestLevel, resultSmallestLevel;
	vector<Mat_<Vec3f> > maskGaussianPyramid; //masks are 3-channels for easier multiplication with RGB
	int levels;

	void buildPyramids()
	{
		buildLaplacianPyramid(left, leftLapPyr, leftSmallestLevel);

		buildLaplacianPyramid(right, rightLapPyr, rightSmallestLevel);

		buildGaussianPyramid();
	}

	void buildGaussianPyramid()
	{
		assert(leftLapPyr.size()>0);
		maskGaussianPyramid.clear();

		Mat currentImg;

		cvtColor(blendMask, currentImg, cv::COLOR_GRAY2BGR);

		maskGaussianPyramid.push_back(currentImg); //highest level

		currentImg = blendMask;

		for (int l = 1; l<levels + 1; l++)
		{
			Mat _down;
			if (leftLapPyr.size() > l)
			{
				pyrDown(currentImg, _down, leftLapPyr[l].size());
			}
			else
			{
				pyrDown(currentImg, _down, leftSmallestLevel.size()); //smallest level
			}
			Mat down;
			cvtColor(_down, down, cv::COLOR_GRAY2BGR);
			maskGaussianPyramid.push_back(down);
			currentImg = _down;
		}
	}

	void buildLaplacianPyramid(const Mat& img, vector<Mat_<Vec3f> >& lapPyr, Mat& smallestLevel) {
		lapPyr.clear();
		Mat currentImg = img;
		for (int l = 0; l<levels; l++)
		{
			Mat down, up;
			pyrDown(currentImg, down);
			pyrUp(down, up, currentImg.size());
			Mat lap = currentImg - up;
			lapPyr.push_back(lap);
			currentImg = down;
		}
		currentImg.copyTo(smallestLevel);
	}
	Mat_<Vec3f> reconstructImgFromLapPyramid()
	{
		Mat currentImg = resultSmallestLevel;

		for (int l = levels - 1; l >= 0; l--)
		{
			Mat up;
			pyrUp(currentImg, up, resultLapPyr[l].size());
			currentImg = up + resultLapPyr[l];
		}
		return currentImg;
	}
	void blendLapPyrs()
	{
		//resultSmallestLevel = leftSmallestLevel.mul(maskGaussianPyramid.back()) +
		//	rightSmallestLevel.mul(Scalar(1.0, 1.0, 1.0) - maskGaussianPyramid.back());
		//for (int l = 0; l<levels; l++) {
		//	Mat A = leftLapPyr[l].mul(maskGaussianPyramid[l]);
		//	Mat antiMask = Scalar(1.0, 1.0, 1.0) - maskGaussianPyramid[l];
		//	Mat B = rightLapPyr[l].mul(antiMask);
		//	Mat_<Vec3f> blendedLevel = A + B;
		//	resultLapPyr.push_back(blendedLevel);
		//}
		resultSmallestLevel = leftSmallestLevel.mul(maskGaussianPyramid.back()) +
			rightSmallestLevel.mul(Scalar(1.0, 1.0, 1.0) - maskGaussianPyramid.back());
		for (int l = 0; l<levels; l++) {
			Mat A = leftLapPyr[l].mul(maskGaussianPyramid[l]);
			Mat antiMask = Scalar(1.0, 1.0, 1.0) - maskGaussianPyramid[l];
			Mat B = rightLapPyr[l].mul(antiMask);
			Mat_<Vec3f> blendedLevel = A + B;
			resultLapPyr.push_back(blendedLevel);
		}
	}
public:
	LaplacianBlending(const Mat_<Vec3f>& _left, const Mat_<Vec3f>& _right, const Mat_<float>& _blendMask, int _levels) :
		left(_left), right(_right), blendMask(_blendMask), levels(_levels)
	{
		assert(_left.size() == _right.size());
		assert(_left.size() == _blendMask.size());
		buildPyramids();
		blendLapPyrs();
	};
	Mat_<Vec3f> blend() {
		return reconstructImgFromLapPyramid();
	}
};

Mat_<Vec3f> LaplacianBlend(const Mat_<Vec3f>& l, const Mat_<Vec3f>& r, const Mat_<float>& m) {
	LaplacianBlending lb(l, r, m, 4);
	return lb.blend();
}


CStitchingManager::CStitchingManager()
{
	m_pStitchingStudy = NULL;
	m_pTargetStudyWnd = NULL;
	m_bStitchingWorking = FALSE;
	m_pSeriesAdd = NULL;
	m_pStitchingResult = NULL;
	m_nPrevMove = 0;
	m_dPrevZoomUser = 1.0;
	m_bClear = FALSE, m_bSoft = FALSE;
	m_dClear = 1.0, m_dSoft = 1.0;
	m_nIndex = 0;
	m_bShowGuide = TRUE;
}

CStitchingManager::~CStitchingManager()
{
	m_pStitchingStudy = NULL;
	m_pTargetStudyWnd = NULL;
}

void CStitchingManager::Initialize()
{
	m_nIndex = 0;
	m_nPrevMove = 0;
	m_dPrevZoomUser = 1.0;
	m_bClear = FALSE, m_bSoft = FALSE;
	m_dClear = 1.0, m_dSoft = 1.0;
	m_nIndex = 0;
	m_bShowGuide = TRUE;
}

void CStitchingManager::InitializedStitchingResult()
{
	m_pStitchingResult->m_pIO->m_pUniImage->DeleteImage();
	m_pStitchingResult->m_matColor.release();
	m_pStitchingResult->m_matLaplacianSrc.release();

	int nTotal = m_vStitchingObs.size(), nWidth = 0, nHeight = 0;

	for (int i = 0; i < nTotal; i++)
	{
		CImageObject* pIO = m_vStitchingObs[i]->m_pIO;
		if (pIO)
		{
			if (pIO->m_pUniImage)
			{
				if (nWidth < pIO->m_pUniImage->m_nOriWidth)
					nWidth = pIO->m_pUniImage->m_nOriWidth;
				if (nHeight < pIO->m_pUniImage->m_nOriHeight)
					nHeight = pIO->m_pUniImage->m_nOriHeight;
			}
		}
	}

	nWidth = (nWidth + nWidth * 3 / 5);
	nHeight = nHeight * nTotal;

	// Create Big Mat for Target
	m_pStitchingResult->m_pIO->m_pUniImage->CreateImage();
	m_pStitchingResult->m_pIO->m_pUniImage->AllocRaw(0, nWidth, nHeight, CV_16UC1);
	m_pStitchingResult->m_pIO->m_pUniImage->m_nOriWidth = nWidth;
	m_pStitchingResult->m_pIO->m_pUniImage->m_nOriHeight = nHeight;
	//pStObTarget->m_pIO->m_pUniImage->m_matRaw.zeros(Size(nWidth, nHeight), CV_16UC1);
	m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw *= 0;
}

void CStitchingManager::CleanStitchingResult()
{

}

BOOL CStitchingManager::CancelStitching(CStudy* pStudy)
{
	if (pStudy != NULL && m_pStitchingStudy != NULL)
	{
		if (m_pStitchingStudy->m_StudyContent.m_nStudyKey == pStudy->m_StudyContent.m_nStudyKey)
		{
			StopWorking();
			Clean();
			return TRUE;
		}
	}	
	return FALSE;
}

void CStitchingManager::Clean()
{
	if (m_pStitchingStudy)
	{
		m_pStitchingStudy->Clean();
		delete m_pStitchingStudy;
		m_pStitchingStudy = NULL;
	}
	m_pTargetStudyWnd = NULL;
	m_vCheckedSeriesInstanceUID.clear();
	for (int i = 0; i < m_vStitchingObs.size(); i++)
	{
		CStitchingObject* pStOb = m_vStitchingObs[i];
		if (pStOb)
		{
			//pStOb->Clean();
			delete pStOb;
		}
	}
	m_vStitchingObs.clear();
	if (m_pStitchingResult)
	{
		//m_pStitchingResult->Clean();
		delete m_pStitchingResult;
		m_pStitchingResult = NULL;
	}
	m_bClear = FALSE, m_bSoft = FALSE;
	m_dClear = 1.0, m_dSoft = 1.0;
}

BOOL CStitchingManager::SetStitching(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd == NULL || pStudyWnd->m_pStudy == NULL)
	{
		UniTrace(L"NULL pStudyWnd or pStudy");
		StopWorking();
		return FALSE;
	}

	CStitchingWnd* pStWnd = static_cast<CStitchingWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_STI));

	CStitchingToolView* pToolView = pStWnd->m_pStToolWnd->m_pStToolFrame->m_pStToolView;

	Initialize();

	if (pToolView != NULL) pToolView->Initialize();
	
	Clean();

	m_pTargetStudyWnd = pStudyWnd;

	// Check Thumbnail and get the list
	if (CheckThumbnail(pStudyWnd) == FALSE)
	{
		StopWorking();
		return FALSE;
	}
	if (CheckSize(pStudyWnd) == FALSE)
	{
		StopWorking();
		AfxMessageBox(L"Size of Images are different.");
		return FALSE;
	}
	// copy study
	if (CopyStudyForStitching(pStudyWnd) == FALSE)
	{
		StopWorking();
		Clean();
		UniTrace(L"NULL pStudyWnd or pStudy");
		return FALSE;
	}

	// Find imageWnd to add procedure.
	if (AddStitchingProcedure(pStudyWnd) == FALSE)
	{
		StopWorking();
		Clean();
		UniTrace(L"Fail to add stitching procedure");
		return FALSE;
	}
	
	if (BuildStitchingObject() == FALSE)
	{
		StopWorking();
		Clean();
		UniTrace(L"Fail to build stitching object");
		return FALSE;
	}
	//if (UpdateStitchingObject() == FALSE)
	//{
	//	UniTrace(L"Fail to update stitching objects");
	//	return FALSE;
	//}

	return TRUE;
}

BOOL CStitchingManager::CheckThumbnail(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd == NULL)
	{
		UniTrace(L"CStitchingManager::CheckThumbnail - pStudyWnd is NULL");
		return FALSE;
	}

	int nThumbNo = pStudyWnd->m_pThumbWnd->GetImageWndNum();
	for (int i = 0; i < nThumbNo; i++)
	{
		CThumbImgWnd* pThumbImgWnd = pStudyWnd->m_pThumbWnd->GetImageWnd(i);
		if (pThumbImgWnd)
		{
			if (pThumbImgWnd->m_pUniImage != NULL && pThumbImgWnd->m_pUniImage->m_pImageDes != NULL)
			{
				if (pThumbImgWnd->GetChecked() == TRUE)
				{
					m_vCheckedSeriesInstanceUID.push_back(pThumbImgWnd->m_pSeries->m_SeriesContent.m_strSeriesInstanceUID);
				}
			}
		}
	}

	if (m_vCheckedSeriesInstanceUID.size() < 2 || m_vCheckedSeriesInstanceUID.size() > 3)
	{
		UniTrace(L"Stitching need 2 images selected at least.");
		StopWorking();
		return FALSE;
	}

	return TRUE;
}
BOOL CStitchingManager::CheckSize(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd != NULL && pStudyWnd->m_pStudy != NULL)
	{
		CSize prevSize(0, 0);
		int nSize = m_vCheckedSeriesInstanceUID.size();
		for (int i = 0; i < nSize; i++)
		{
			CSeries* pSeriesO = pStudyWnd->m_pStudy->GetSeries(m_vCheckedSeriesInstanceUID[i]);
			if (pSeriesO != NULL)
			{
				int nImageNo = pSeriesO->GetImageNum();
				for (int j = 0; j < nImageNo; j++)
				{
					CImageObject* pImageObO = pSeriesO->GetImageObject(j);
					if (pImageObO != NULL)
					{
						if (pImageObO->m_pUniImage != NULL)
						{
							CSize curSize(0,0);
							if (i == 0)
							{
								prevSize.cx = curSize.cx = pImageObO->m_pUniImage->m_nOriWidth;
								prevSize.cy = curSize.cy = pImageObO->m_pUniImage->m_nOriHeight;
							}
							else
							{
								curSize.cx = pImageObO->m_pUniImage->m_nOriWidth;
								curSize.cy = pImageObO->m_pUniImage->m_nOriHeight;
								if (prevSize.cx != curSize.cx || prevSize.cy != curSize.cy)
								{
									return FALSE;
								}
								else
								{
									prevSize.cx = curSize.cx;
									prevSize.cy = curSize.cy;
								}
							}
						}
					}
				}
			}
		}
	}
	return TRUE;
}
BOOL CStitchingManager::CopyStudyForStitching(CStudyWnd* pStudyWnd)
{
	
	if (pStudyWnd != NULL && pStudyWnd->m_pStudy != NULL)
	{
		m_pStitchingStudy = new CStudy;
		m_pStitchingStudy->Initialize();
		(*m_pStitchingStudy) = (*pStudyWnd->m_pStudy);
		m_pStitchingStudy->ResetToLoad(); // sort series & images
										  // need to deep copy
		pStudyWnd->m_pStudy->m_bDidStitching = TRUE;
		//int nSize = pStudyWnd->m_pStudy->GetSeriesNum();
		int nSize = m_vCheckedSeriesInstanceUID.size();
		for (int i = 0; i < nSize; i++)
		{
			CSeries* pSeriesO = pStudyWnd->m_pStudy->GetSeries(m_vCheckedSeriesInstanceUID[i]);
			if (pSeriesO != NULL)
			{
				CSeries* pSeriesN = m_pStitchingStudy->GetSeries(m_vCheckedSeriesInstanceUID[i]);
				if (pSeriesO != NULL && pSeriesN != NULL)
				{
					int nImageNo = pSeriesO->GetImageNum();
					for (int j = 0; j < nImageNo; j++)
					{
						CImageObject* pImageObO = pSeriesO->GetImageObject(j);
						CImageObject* pImageObN = pSeriesN->GetImageObject(j);
						if (pImageObO != NULL && pImageObN != NULL)
						{
							pImageObO->m_pUniImage->DeepCopyTo(pImageObN->m_pUniImage);

							CStitchingObject* pStOb = new CStitchingObject;
							pStOb->SetImageObject(pImageObN);
							pStOb->m_nIndex = i;
							m_vStitchingObs.push_back(pStOb);
						}
					}
				}
			}
		}

		//RearrangeGrayscale();

		for (int i = 0; i < nSize; i++)
		{
			CImageObject* pIO = m_vStitchingObs[i]->m_pIO;
			if (pIO)
			{
				int nWidth = 0, nHeight = 0;
				pIO->m_pUniImage->m_nOriWidth = nWidth = pIO->m_pUniImage->m_nOriWidth/2;
				pIO->m_pUniImage->m_nOriHeight = nHeight = pIO->m_pUniImage->m_nOriHeight/2;
				///////////////////////////////////////////////
				if (pIO->m_pUniImage->m_matRaw.rows > 0 && pIO->m_pUniImage->m_matRaw.cols > 0)
					cv::resize(pIO->m_pUniImage->m_matRaw, pIO->m_pUniImage->m_matRaw, cv::Size(nWidth, nHeight));

				if (pIO->m_pUniImage->m_matRawBackup.rows > 0 && pIO->m_pUniImage->m_matRawBackup.cols > 0)
					cv::resize(pIO->m_pUniImage->m_matRawBackup, pIO->m_pUniImage->m_matRaw, cv::Size(nWidth, nHeight));

				if (pIO->m_pUniImage->m_matRawOriginal.rows > 0 && pIO->m_pUniImage->m_matRawOriginal.cols > 0)
					cv::resize(pIO->m_pUniImage->m_matRawOriginal, pIO->m_pUniImage->m_matRaw, cv::Size(nWidth, nHeight));

				if (pIO->m_pUniImage->m_matRawTemp.rows > 0 && pIO->m_pUniImage->m_matRawTemp.cols > 0)
					cv::resize(pIO->m_pUniImage->m_matRawTemp, pIO->m_pUniImage->m_matRaw, cv::Size(nWidth, nHeight));
				///////////////////////////////////////////////

				if (pIO->m_pUniImage->CropRaw(nWidth, nHeight, 32, 32) == TRUE)
				{
					pIO->m_pUniImage->m_nOriWidth -= 64;
					pIO->m_pUniImage->m_nOriHeight -= 64;
					//cv::resize(pIO->m_pUniImage->m_matRaw, pIO->m_pUniImage->m_matRaw, cv::Size(nWidth, nHeight), 0.0, 0.0, INTER_LANCZOS4);
					pIO->m_pUniImage->RecreateDcmData();
				}
			}
		}
		return TRUE;
	}
	return FALSE;	
}

BOOL CStitchingManager::AddStitchingProcedure(CStudyWnd* pStudyWnd)
{
	CSeries* pSeriesAdd = NULL;
	CString strSelectedProcedure;
	int nThumbNo = pStudyWnd->m_pThumbWnd->GetImageWndNum();
	int nSize = pStudyWnd->m_pStudy->GetSeriesNum();
	for (int i = 0; i < nThumbNo; i++)
	{
		CThumbImgWnd* pThumbImgWnd = pStudyWnd->m_pThumbWnd->GetImageWnd(i);
		if (pThumbImgWnd)
		{
			//if (pThumbImgWnd->m_pUniImage != NULL && pThumbImgWnd->m_pUniImage->m_pImageDes != NULL)
			{
				if (i == nSize - 1)
				{
					CAddProcedureDlg dlg;
					dlg.m_bStitchingProc = TRUE;
					if (dlg.DoModal() == IDOK)
					{
						strSelectedProcedure = dlg.m_strChangedProcedure;
						//pSeriesAdd = pThumbImgWnd->AddStitchingProc(L"STITCHING");
						pSeriesAdd = pThumbImgWnd->AddStitchingProc(strSelectedProcedure);
						if (pSeriesAdd == NULL)
						{
							UniTrace(L"Fail to add Series for Stitching");
							return FALSE;
						}
						else
						{
							m_pSeriesAdd = pSeriesAdd;
							m_pSeriesAdd->m_bStitching = TRUE;
							m_pStitchingResult = new CStitchingObject;
							m_pStitchingResult->m_pIO = pSeriesAdd->GetImageObject(0);
						}
						break;
					}
					else
						return FALSE;
				}
			}
			//else
			//{
			//	UniTrace(L"pThumbImgWnd->m_pUniImage is null or pThumbImgWnd->m_pUniImage->m_pImageDes is null");
			//	return FALSE;
			//}
		}
		else
		{
			UniTrace(L"pThumbImgWnd is null");
			return FALSE;
		}
	}
	return TRUE;
}

void CStitchingManager::StartWorknig()
{
	m_bStitchingWorking = TRUE;
}

void CStitchingManager::StopWorking()
{
	m_bStitchingWorking = FALSE;
	m_pSeriesAdd = NULL;
	m_pTargetStudyWnd = NULL;
	//m_pStitchingResult = NULL;
}

void CStitchingManager::Draw(CPaintDC* pDC, CRect rtClient, double dTransparency)
{
	// Clear Background as black.
	//DrawBlack(pDC, rtClient);

	// Draw each image;
	int nSize = m_vStitchingObs.size();
	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL;
		pStOb = m_vStitchingObs[i];
		if (pStOb != NULL)
		{
			pStOb->CalDrawRect(rtClient, i, nSize);
		}
	}

	DrawImageEachTransparent(pDC, rtClient, dTransparency);


	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL;
		pStOb = m_vStitchingObs[i];
		if (pStOb != NULL)
		{
			CPoint ptDrawOrder;
			ptDrawOrder.x = pStOb->m_rtDisplay.right - 15;
			ptDrawOrder.y = (pStOb->m_rtDisplay.bottom - (pStOb->m_rtDisplay.Height()/2)- 15) + pStOb->GetZoomedMoveY();
			CString strOrder;
			strOrder.Format(L"%d", pStOb->m_nIndex);

			pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(RGB(0, 255, 0));
			pDC->TextOutW(ptDrawOrder.x, ptDrawOrder.y, strOrder);
		}
	}

	CPoint ptLeftTop;
	int nHeightTotal = 0, nWidthTotal = 0, nFistMove = 0;;
	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStObDest = m_vStitchingObs[i];
		if (pStObDest != NULL)
		{
			if (i == 0)
			{
				ptLeftTop.x = pStObDest->m_rtDisplay.left + pStObDest->GetZoomedMoveX();
				ptLeftTop.y = pStObDest->m_rtDisplay.top + pStObDest->GetZoomedMoveY();
				nWidthTotal = pStObDest->m_rtDisplay.Width();
				nFistMove = pStObDest->GetZoomedMoveY();
			}
			if (i == nSize - 1)
			{
				nHeightTotal = pStObDest->m_rtDisplay.bottom + pStObDest->GetZoomedMoveY() - nFistMove;
			}
		}
	}
	CRect OutLine(ptLeftTop.x, ptLeftTop.y, ptLeftTop.x + nWidthTotal, ptLeftTop.y + nHeightTotal);
	DrawOutline(pDC, OutLine, 2, RGB(0, 255, 0));
}

void CStitchingManager::DrawCtrlWnd(CPaintDC* pDC, CRect rtClient, double dZoomClient, double dTransparency, CPoint ptPan, double dZoomUser, CPoint ptZoom)
{
	// Clear Background as black.
	//DrawBlack(pDC, rtClient);

	// Draw each image;
	int nSize = m_vStitchingObs.size();
	
	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL;
		pStOb = m_vStitchingObs[i];
		if (pStOb != NULL)
		{
			pStOb->CalDrawRect(rtClient, i, nSize, dZoomClient, dZoomUser);
		}
	}
	DrawImageEachTransparentCtrlWnd(pDC, rtClient, dZoomClient, dTransparency, ptPan, dZoomUser );
}

void CStitchingManager::DrawBlack(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	memDC.CreateCompatibleDC(pDC);
	memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
	poldBitmap = memDC.SelectObject(&memBitmap);

	CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
	pOldBrush = memDC.SelectObject(&blackBrush);
	memDC.Rectangle(&rtClient);

	SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
	SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

	pDC->BitBlt(
		rtClient.left, //0, //rtDisplay.left, 
		rtClient.top,  //0, //rtDisplay.top, 
		rtClient.Width(), //rtDisplay.Width(), 
		rtClient.Height(), //rtDisplay.Height(), 
		&memDC,
		0,
		0,
		SRCCOPY);

	memDC.SelectObject(poldBitmap);
	memDC.SelectObject(pOldBrush);
	memDC.DeleteDC();
}

void CStitchingManager::DrawOutline(CPaintDC* pDC, CRect rtClient, int nPenWidth, COLORREF clLine)
{
	CPen pen, *poldpen = NULL;
	CBrush nullBrush, *poldbrush = NULL;

	nullBrush.CreateStockObject(NULL_BRUSH);
	pen.CreatePen(PS_SOLID, nPenWidth, clLine);

	poldbrush = pDC->SelectObject(&nullBrush);
	poldpen = pDC->SelectObject(&pen);

	pDC->Rectangle(&rtClient);

	pDC->SelectObject(poldpen);
	pDC->SelectObject(poldbrush);
}

void CStitchingManager::DrawImageTarget(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		//CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		//pOldBrush = memDC.SelectObject(&blackBrush);
		//memDC.Rectangle(&rtClient);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		int nSize = m_vStitchingObs.size();
		//for (int i = 0; i < nSize; i++)
		{
			CStitchingObject* pStOb = NULL;
			pStOb = m_pStitchingResult;
			pStOb->CalDrawRect(rtClient);
			if (pStOb != NULL)
			{
				StretchDIBits(
					memDC.GetSafeHdc(),
					pStOb->m_rtDisplay.left,
					pStOb->m_rtDisplay.top,
					pStOb->m_rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
					pStOb->m_rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
					0,
					0,
					pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,
					pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,
					pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff,
					(BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh,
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

											  //DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
											  //DrawMouseLeave((CPaintDC*)&memDC, rtClient, m_bMouseLeave);
											  //if (m_pUniImage->m_bSelected == TRUE)
											  //{
											  //	DrawMouseSelected((CPaintDC*)&memDC, rtClient, TRUE);
											  //}
											  //else
											  //{
											  //	DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
											  //}

											  //DrawSelecting((CPaintDC*)&memDC, rtClient, m_bMouseIn);
			}
		}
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
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied.
		It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/
		///////////////////////////////////
		memDC.SelectObject(poldBitmap);
		//memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();
	}
}
void CStitchingManager::DrawImageEach(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		//CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		//pOldBrush = memDC.SelectObject(&blackBrush);
		//memDC.Rectangle(&rtClient);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		int nSize = m_vStitchingObs.size();
		for (int i = 0; i < nSize; i++)
		{
			for (int j = 0; j < nSize; j++)
			{
				CStitchingObject* pStOb = NULL;
				pStOb = m_vStitchingObs[j];
				if (pStOb != NULL)
				{
					if (pStOb->m_nIndex == i)
					{
						CRect rtDisplay;
						rtDisplay = pStOb->m_rtDisplay;
						rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
						rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
						rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
						rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

						StretchDIBits(
							memDC.GetSafeHdc(),
							rtDisplay.left,
							rtDisplay.top,
							rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
							rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
							0,
							0,
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,
							pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff,
							(BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh,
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

													  //DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
													  //DrawMouseLeave((CPaintDC*)&memDC, rtClient, m_bMouseLeave);
													  //if (m_pUniImage->m_bSelected == TRUE)
													  //{
													  //	DrawMouseSelected((CPaintDC*)&memDC, rtClient, TRUE);
													  //}
													  //else
													  //{
													  //	DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
													  //}

													  //DrawSelecting((CPaintDC*)&memDC, rtClient, m_bMouseIn);
					}
				}
			}


			//CStitchingObject* pStOb = NULL;
			//pStOb = m_vStitchingObs[i];
			//if (pStOb != NULL)
			//{
			//	CRect rtDisplay;
			//	rtDisplay = pStOb->m_rtDisplay;
			//	rtDisplay.left = rtDisplay.left +pStOb->GetZoomedMoveX();
			//	rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
			//	rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
			//	rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

			//	StretchDIBits(
			//		memDC.GetSafeHdc(),
			//		rtDisplay.left,
			//		rtDisplay.top,
			//		rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
			//		rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
			//		0,
			//		0,
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff,
			//		(BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh,
			//		DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

			//							  /* StretchDIBits Arguments
			//							  2: XDest [in] The x-coordinate, in logical units, of the upper-left corner of the destination rectangle.
			//							  3: YDest [in] The y-coordinate, in logical units, of the upper-left corner of the destination rectangle.
			//							  4: nDestWidth [in] The width, in logical units, of the destination rectangle.
			//							  5: nDestHeight [in] The height, in logical units, of the destination rectangle.
			//							  6: XSrc [in] The x-coordinate, in pixels, of the source rectangle in the image.
			//							  7: YSrc [in] The y-coordinate, in pixels, of the source rectangle in the image.
			//							  8: nSrcWidth [in] The width, in pixels, of the source rectangle in the image.

			//							  9: nSrcHeight [in] The height, in pixels, of the source rectangle in the image.
			//							  */

			//							  //DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
			//							  //DrawMouseLeave((CPaintDC*)&memDC, rtClient, m_bMouseLeave);
			//							  //if (m_pUniImage->m_bSelected == TRUE)
			//							  //{
			//							  //	DrawMouseSelected((CPaintDC*)&memDC, rtClient, TRUE);
			//							  //}
			//							  //else
			//							  //{
			//							  //	DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
			//							  //}

			//							  //DrawSelecting((CPaintDC*)&memDC, rtClient, m_bMouseIn);
			//}
		}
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
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied.
		It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/
		///////////////////////////////////
		memDC.SelectObject(poldBitmap);
		//memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();
	}
}
void CStitchingManager::DrawImageEachTransparent(CPaintDC* pDC, CRect rtClient, double dTransparency)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;
	Graphics g(pDC->GetSafeHdc());

	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		Graphics memG(memDC.m_hDC);
		memG.SetSmoothingMode(SmoothingModeHighQuality);
		//memG.FillRectangle
		//CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		//pOldBrush = memDC.SelectObject(&blackBrush);
		//memDC.Rectangle(&rtClient);

		//SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		//SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		ColorMatrix colorMatrix = 
		 { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 0.0f,dTransparency, 0.0f,
			0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

		ImageAttributes imageAtt;
		imageAtt.SetColorMatrix(&colorMatrix, ColorMatrixFlagsDefault,
			ColorAdjustTypeBitmap);

		int nSize = m_vStitchingObs.size();
		for (int i = 0; i < nSize; i++)
		{
			CRect rtDisplay;
			for (int j = 0; j < nSize; j++)
			{
				CStitchingObject* pStOb = NULL;
				pStOb = m_vStitchingObs[j];
				if (pStOb != NULL)
				{
					if (pStOb->m_nIndex == i)
					{
						rtDisplay = pStOb->m_rtDisplay;
						rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
						rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
						rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
						rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

						Bitmap* pBitmap = new Bitmap((BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh, pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff);

						memG.DrawImage(
							pBitmap,
							Gdiplus::Rect(rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height()),  // Destination rectangle
							0,                             // Source rectangle X
							0,                             // Source rectangle Y
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,                        // Source rectangle width
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,                       // Source rectangle height
							UnitPixel,
							&imageAtt);


						delete pBitmap;
					}
				}

			}
			//if (i == m_nIndex)
			//{
			//	rtDisplay.DeflateRect(2, 2, 4, 2);
			//	//SolidBrush S(Color(0, 255, 0));
			//	Pen P(Color(255, 0, 0), 2);
			//	memG.DrawRectangle(&P, rtDisplay.left, rtDisplay.top, rtDisplay.Width() - 2, rtDisplay.Height());
			//	//memG.FillRectangle(&S, rtClient.right -30, rtDisplay.top + 2, 30, rtDisplay.Height() - 2);
			//}

			//CStitchingObject* pStOb = NULL;
			//pStOb = m_vStitchingObs[i];
			//if (pStOb != NULL)
			//{
			//	CRect rtDisplay;
			//	rtDisplay = pStOb->m_rtDisplay;
			//	rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
			//	rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
			//	rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
			//	rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

			//	Bitmap* pBitmap = new Bitmap((BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh, pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff);

			//	memG.DrawImage(
			//		pBitmap,
			//		Gdiplus::Rect(rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height()),  // Destination rectangle
			//		0,                             // Source rectangle X
			//		0,                             // Source rectangle Y
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,                        // Source rectangle width
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,                       // Source rectangle height
			//		UnitPixel,
			//		&imageAtt);

			//	delete pBitmap;

			//}
		}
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
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied.
		It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/
		///////////////////////////////////
		memDC.SelectObject(poldBitmap);
		//memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();
	}
}

//void CStitchingManager::DrawImageEachTransparentCtrlWnd(CPaintDC* pDC, CRect rtClient, double dZoomClient, CPoint ptPan, double dZoomUser, CPoint ptZoom)
//{
//	CDC memDC;
//	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
//	CBitmap memBitmap, memBitmapBk, *poldBitmap, memBitmap2, *poldBitmap2;
//	Graphics g(pDC->GetSafeHdc());
//
//	//double dZoomClient = 3.0;
//
//	if (rtClient.Width() > 0 && rtClient.Height() > 0)
//	{
//		// Double Buffering ------------------------------------------------------
//		memDC.CreateCompatibleDC(pDC);
//		CStitchingObject* pStObRef = NULL;
//		pStObRef = m_vStitchingObs[0];
//		memBitmap.CreateCompatibleBitmap(pDC, pStObRef->m_rtDisplayTotal.Width(), pStObRef->m_rtDisplayTotal.Height());
//
//		poldBitmap = memDC.SelectObject(&memBitmap);
//
//		Graphics memG(memDC.m_hDC);
//
//		ColorMatrix colorMatrix =
//		{ 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
//			0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
//			0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
//			0.0f, 0.0f, 0.0f, 0.6f, 0.0f,
//			0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
//
//		ImageAttributes imageAtt;
//		imageAtt.SetColorMatrix(&colorMatrix, ColorMatrixFlagsDefault,
//			ColorAdjustTypeBitmap);
//		UINT nTotalStart = GetTickCount();
//		int nSize = m_vStitchingObs.size();
//		for (int i = 0; i < nSize; i++)
//		{
//			CStitchingObject* pStOb = NULL;
//			pStOb = m_vStitchingObs[i];
//			if (pStOb != NULL)
//			{
//				CRect rtDisplay;
//				rtDisplay = pStOb->m_rtDisplayFit;
//				/*rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
//				rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
//				rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
//				rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();*/
//
//				Bitmap* pBitmap = new Bitmap((BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh, pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff);
//
//				memG.DrawImage(
//					pBitmap,
//					Gdiplus::Rect(rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height()),  // Destination rectangle
//					0,                             // Source rectangle X
//					0,                             // Source rectangle Y
//					pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,                        // Source rectangle width
//					pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,                       // Source rectangle height
//					UnitPixel,
//					&imageAtt);
//
//				delete pBitmap;
//
//			}
//		}
//		UINT nTotalEnd = GetTickCount();
//		CString strProcessingTime;
//		strProcessingTime.Format(L"[DrawImageEachTransparentCtrlWnd] 1st takes : %d msec total. \n", nTotalEnd - nTotalStart);
//		UniTrace(strProcessingTime);
//
//		nTotalStart = GetTickCount();
//		nSize = m_vStitchingObs.size();
//		HPALETTE hpal; //팔레트 설정
//		hpal = (HPALETTE)GetStockObject(DEFAULT_PALETTE);
//		
//		Bitmap image((HBITMAP)memBitmap, hpal); //GDI 의 HBITMAP 을 GDI+의 Bitmap 으로 넘겨줌
//
//		ColorMatrix colorMatrix2 =
//		{ 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
//			0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
//			0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
//			0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
//			0.0f, 0.0f, 0.0f, 0.0f, 1.0f };
//
//		ImageAttributes imageAtt2;
//		imageAtt2.SetColorMatrix(&colorMatrix2, ColorMatrixFlagsDefault,
//			ColorAdjustTypeBitmap);
//
//			double dZoomCompensateX = 0.0, dZoomCompensateY = 0.0;
//			dZoomCompensateX = ((rtClient.Width()*(dZoomUser - 1.0)) / 2) * -1.0;
//			dZoomCompensateY = ((rtClient.Height()*(dZoomUser - 1.0)) / 2) * -1.0;
//			
//			//g.DrawImage(&image, Gdiplus::Rect(rtClient.left + ptPan.x, rtClient.top + ptPan.y, rtClient.Width(), rtClient.Height()),  // Destination rectangle
//				g.DrawImage(&image, Gdiplus::Rect(pStObRef->m_rtDisplayTotal.left + ptPan.x, pStObRef->m_rtDisplayTotal.top + ptPan.y, pStObRef->m_rtDisplayTotal.Width(), pStObRef->m_rtDisplayTotal.Height()),  // Destination rectangle
//				0,                             // Source rectangle X
//				0,                             // Source rectangle Y
//				image.GetWidth(),                        // Source rectangle width
//				image.GetHeight(),                       // Source rectangle height
//				UnitPixel,
//				&imageAtt2);
//			//g.DrawImage(&image, Gdiplus::Rect(rtClient.left + ptPan.x + dZoomCompensateX, rtClient.top + ptPan.y + dZoomCompensateY, rtClient.Width()*dZoomUser, rtClient.Height()*dZoomUser),  // Destination rectangle
//			//	0,                             // Source rectangle X
//			//	0,                             // Source rectangle Y
//			//	image.GetWidth(),                        // Source rectangle width
//			//	image.GetHeight(),                       // Source rectangle height
//			//	UnitPixel,
//			//	&imageAtt2);
//
//
//		memDC.SelectObject(poldBitmap);
////		memDC.SelectObject(pOldBrush);
//		memDC.DeleteDC();
//
//		CRect rtDisp;
//		rtDisp.SetRect(rtClient.left + ptPan.x + dZoomCompensateX, rtClient.top + ptPan.y + dZoomCompensateY, rtClient.left + ptPan.x + (rtClient.Width()*dZoomClient), rtClient.top + ptPan.y + (rtClient.Height()*dZoomClient));
//
//		CRgn rgnClient, rgnDisp;
//		rgnClient.CreateRectRgnIndirect(&rtClient);
//		rgnDisp.CreateRectRgnIndirect(&rtDisp);
//		rgnClient.CombineRgn(&rgnClient, &rgnDisp, RGN_DIFF);
//		CBrush blackBrush(RGB(0, 0, 0));
//		FillRgn(pDC->GetSafeHdc(), rgnClient, blackBrush);
//
//		nTotalEnd = GetTickCount();
//		strProcessingTime.Format(L"[DrawImageEachTransparentCtrlWnd] 2nd takes : %d msec total. \n", nTotalEnd - nTotalStart);
//		UniTrace(strProcessingTime);
//	}
//}
void CStitchingManager::DrawImageEachTransparentCtrlWnd(CPaintDC* pDC, CRect rtClient, double dZoomClient, double dTransparency, CPoint ptPan, double dZoomUser, CPoint ptZoom)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, memBitmapBk, *poldBitmap, memBitmap2, *poldBitmap2;
	Graphics g(pDC->GetSafeHdc());

	//double dZoomClient = 3.0;
	
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width() * dZoomClient, rtClient.Height() * dZoomClient);

		poldBitmap = memDC.SelectObject(&memBitmap);

		Graphics memG(memDC.m_hDC);

		ColorMatrix colorMatrix =
		{ 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 0.0f, dTransparency, 0.0f,
			0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

		ImageAttributes imageAtt;
		imageAtt.SetColorMatrix(&colorMatrix, ColorMatrixFlagsDefault,
			ColorAdjustTypeBitmap);
		UINT nTotalStart = GetTickCount();
		int nSize = m_vStitchingObs.size();
		for (int i = 0; i < nSize; i++)
		{
			CRect rtDisplay;
			for (int j = 0; j < nSize; j++)
			{
				CStitchingObject* pStOb = NULL;
				pStOb = m_vStitchingObs[j];

				if (pStOb != NULL)
				{
					if (pStOb->m_nIndex == i)
					{
						rtDisplay = pStOb->m_rtDisplay;
						rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
						rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
						rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
						rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

						Bitmap* pBitmap = new Bitmap((BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh, pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff);

						memG.DrawImage(
							pBitmap,
							Gdiplus::Rect(rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height()),  // Destination rectangle
							0,                             // Source rectangle X
							0,                             // Source rectangle Y
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,                        // Source rectangle width
							pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,                       // Source rectangle height
							UnitPixel,
							&imageAtt);


						delete pBitmap;
						break;
					}
				}

			}
			if (i == m_nIndex && m_bShowGuide == TRUE)
			{
				CStitchingObject* pStOb = NULL;
				pStOb = m_vStitchingObs[i];
				rtDisplay = pStOb->m_rtDisplay;
				rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
				rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
				rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
				rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();
				rtDisplay.InflateRect(1, 1, 1, 1);
				//SolidBrush S(Color(0, 255, 0));
				Pen P(Color(0, 255, 0), 1);
				memG.DrawRectangle(&P, rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height());

				//memG.FillRectangle(&S, rtClient.right -30, rtDisplay.top + 2, 30, rtDisplay.Height() - 2);
			}
			//CStitchingObject* pStOb = NULL;
			//pStOb = m_vStitchingObs[i];
			//if (pStOb != NULL)
			//{
			//	CRect rtDisplay;
			//	rtDisplay = pStOb->m_rtDisplay;
			//	rtDisplay.left = rtDisplay.left + pStOb->GetZoomedMoveX();
			//	rtDisplay.top = rtDisplay.top + pStOb->GetZoomedMoveY();
			//	rtDisplay.right = rtDisplay.right + pStOb->GetZoomedMoveX();
			//	rtDisplay.bottom = rtDisplay.bottom + pStOb->GetZoomedMoveY();

			//	Bitmap* pBitmap = new Bitmap((BITMAPINFO*)pStOb->m_pIO->m_pUniImage->GetImageDes()->bmh, pStOb->m_pIO->m_pUniImage->GetImageDes()->ibuff);

			//	memG.DrawImage(
			//		pBitmap,
			//		Gdiplus::Rect(rtDisplay.left, rtDisplay.top, rtDisplay.Width(), rtDisplay.Height()),  // Destination rectangle
			//		0,                             // Source rectangle X
			//		0,                             // Source rectangle Y
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endx,                        // Source rectangle width
			//		pStOb->m_pIO->m_pUniImage->GetImageDes()->endy,                       // Source rectangle height
			//		UnitPixel,
			//		&imageAtt);
			//	delete pBitmap;
			//}
		}
		UINT nTotalEnd = GetTickCount();
		CString strProcessingTime;
		strProcessingTime.Format(L"[DrawImageEachTransparentCtrlWnd] 1st takes : %d msec total. \n", nTotalEnd - nTotalStart);
		UniTrace(strProcessingTime);

		nTotalStart = GetTickCount();
		nSize = m_vStitchingObs.size();
		HPALETTE hpal; //팔레트 설정
		hpal = (HPALETTE)GetStockObject(DEFAULT_PALETTE);

		Bitmap image((HBITMAP)memBitmap, hpal); //GDI 의 HBITMAP 을 GDI+의 Bitmap 으로 넘겨줌

		ColorMatrix colorMatrix2 =
		{ 1.0f, 0.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 0.0f, 1.0f };

		ImageAttributes imageAtt2;
		imageAtt2.SetColorMatrix(&colorMatrix2, ColorMatrixFlagsDefault,
			ColorAdjustTypeBitmap);

		double dZoomCompensateX = 0.0, dZoomCompensateY = 0.0;
		dZoomCompensateX = ((rtClient.Width()*(dZoomUser - 1.0)) / 2) * -1.0;
		dZoomCompensateY = ((rtClient.Height()*(dZoomUser - 1.0)) / 2) * -1.0;
		
		Gdiplus::Rect rectdisp(rtClient.left + ptPan.x + dZoomCompensateX, rtClient.top + ptPan.y + dZoomCompensateY, rtClient.Width()*dZoomUser, rtClient.Height()*dZoomUser);
		g.DrawImage(&image, rectdisp,  // Destination rectangle
			0,                             // Source rectangle X
			0,                             // Source rectangle Y
			image.GetWidth(),                        // Source rectangle width
			image.GetHeight(),                       // Source rectangle height
			UnitPixel,
			&imageAtt2);


		memDC.SelectObject(poldBitmap);
		//		memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();

		CRect rtDisp;
		rtDisp.SetRect(rtClient.left + ptPan.x + dZoomCompensateX, rtClient.top + ptPan.y + dZoomCompensateY, rtClient.left + ptPan.x +dZoomCompensateX+(rtClient.Width()*dZoomUser), rtClient.top + ptPan.y + dZoomCompensateY+(rtClient.Height()*dZoomUser));

		m_nPrevMove = ptPan.y + dZoomCompensateY;
		m_dPrevZoomUser = dZoomUser;

		CRgn rgnClient, rgnDisp;
		rgnClient.CreateRectRgnIndirect(&rtClient);
		rgnDisp.CreateRectRgnIndirect(&rtDisp);
		int nCombineResult = rgnClient.CombineRgn(&rgnClient, &rgnDisp, RGN_DIFF);
		if (nCombineResult != ERROR && nCombineResult != NULLREGION)
		{
			CBrush blackBrush(RGB(0, 0, 0));
			FillRgn(pDC->GetSafeHdc(), rgnClient, blackBrush);
		}


		nTotalEnd = GetTickCount();
		strProcessingTime.Format(L"[DrawImageEachTransparentCtrlWnd] 2nd takes : %d msec total. \n", nTotalEnd - nTotalStart);
		UniTrace(strProcessingTime);
	}
}

BOOL CStitchingManager::IsWorking()
{
	return m_bStitchingWorking;
}

void CStitchingManager::MoveStitchingObject(int nIndex, int nMoveX, int nMoveY)
{
	int nSize = m_vStitchingObs.size();
	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL;
		pStOb = m_vStitchingObs[i];
		if (pStOb != NULL)
		{
			int nAvailableWidth=0, nAvailableHeight=0;
			nAvailableWidth = pStOb->m_pIO->m_pUniImage->m_nOriWidth *3 / 5 /2 - 50;
			nAvailableHeight = pStOb->m_pIO->m_pUniImage->m_nOriHeight * 2 / 3;
			if (i == nIndex)
			{
				if (i == 0 && nMoveX == 0)
				{
					if (pStOb->m_ptMove.y + nMoveY <= 0)
						break;
				}
				if (i == nSize - 1 && nMoveX == 0)
				{
					if (pStOb->m_ptMove.y + nMoveY >= 0)
						break;
				}
				if (nMoveY == 0)
				{
					int nTemp = pStOb->m_ptMove.x + nMoveX;
					if (nTemp <nAvailableWidth && nTemp > -nAvailableWidth)
						pStOb->m_ptMove.x += nMoveX;
				}
				if (nMoveX == 0)
				{
					int nTemp = pStOb->m_ptMove.y + nMoveY;
					if (i == 0)
					{
						if (nTemp < nAvailableHeight && nTemp >= 0)
							pStOb->m_ptMove.y += nMoveY;
					}
					else if (i == nSize - 1)
					{
						if (nTemp > -nAvailableHeight && nTemp <= 0)
							pStOb->m_ptMove.y += nMoveY;
					}
					else
					{
						if (nTemp < nAvailableHeight && nTemp > -nAvailableHeight)
							pStOb->m_ptMove.y += nMoveY;
					}
				}
			}
		}
	}
}

BOOL CStitchingManager::BuildStitchingObject()
{
	CExamBuilder* pEb = CExamBuilder::GetInstance();
	
	if (pEb->BuildStitchingObject(m_vStitchingObs, m_pStitchingResult) == FALSE)
	{
		return FALSE;
	}

	return TRUE;
}

BOOL CStitchingManager::UpdateStitchingObject()
{
	CExamBuilder* pEb = CExamBuilder::GetInstance();

	if (CheckOverlapped() == FALSE)
	{
		AfxMessageBox(L"Please overlap images");
		return FALSE;
	}

	if (pEb->UpdateStitchingObject(m_pStitchingResult, m_vStitchingObs, m_vStitchingObs.size()) == FALSE)
	{
		return FALSE;
	}

	if (LaplacianComposition() == FALSE)
	{
		return FALSE;
	}
	
	PostProcessing();

	if (AutoCrop() == FALSE)
	{
		return FALSE;
	}
	if (pEb->CreateStitcihngDcm(m_pStitchingStudy, m_pSeriesAdd, m_pStitchingResult) == FALSE)
	{
		return FALSE;
	}


	return TRUE;
}

BOOL CStitchingManager::CheckOverlapped()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	int nSize = m_vStitchingObs.size();

	for (int i = 0; i < nSize - 1; i++)
	{
		CStitchingObject* pStOb = m_vStitchingObs[i];
		CStitchingObject* pStObNext = m_vStitchingObs[i + 1];

		int nOverlapped = (pStOb->m_rtDisplay.bottom + pStOb->m_ptMove.y) - (pStObNext->m_rtDisplay.top + pStObNext->m_ptMove.y) ;
		if (nOverlapped < 101)
		{
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CStitchingManager::PreviewStitchingObject()
{
	CExamBuilder* pEb = CExamBuilder::GetInstance();

	if (CheckOverlapped() == FALSE)
	{
		AfxMessageBox(L"Please overlap images");
		return FALSE;
	}

	if (pEb->UpdateStitchingObject(m_pStitchingResult, m_vStitchingObs, m_vStitchingObs.size()) == FALSE)
	{
		return FALSE;
	}

	if (LaplacianComposition() == FALSE)
	{
		return FALSE;
	}

	PostProcessing();

	//if (AutoCrop() == FALSE)
	//{
	//	return FALSE;
	//}
	if (pEb->CreateStitcihngDcm(m_pStitchingStudy, m_pSeriesAdd, m_pStitchingResult) == FALSE)
	{
		return FALSE;
	}
	CStitchingPreviewDlg dlg; 
	
	dlg.m_pStitchingTarget = m_pStitchingResult;
	dlg.m_pvStitchingObs = &m_vStitchingObs;
	if (dlg.DoModal() == IDOK)
	{
		int a = 1;
	}
	else
	{
		int a = 1;
	}
}

BOOL CStitchingManager::LaplacianComposition()
{
	//m_pStitchingResult->m_matColor = m_pStitchingResult->m_pIO->m_pUniImage->GetMatFromBitmap();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = m_vStitchingObs.size();

	for (int i = 0; i < nSize - 1; i++)
	{
		CStitchingObject* pStOb = m_vStitchingObs[i];
		CStitchingObject* pStObNext = m_vStitchingObs[i + 1];

		if (pStOb->m_nIndex > pStObNext->m_nIndex)  // 2 - 1
		{
			cv::Rect rtDisplay(pStOb->m_rtTarget.left, pStOb->m_rtTarget.top, pStOb->m_rtTarget.Width(), pStOb->m_rtTarget.Height()); // ok.

			rtDisplay.x = rtDisplay.x + pStOb->m_ptMove.x;
			rtDisplay.y = rtDisplay.y + pStOb->m_ptMove.y;
			
			int y = -pStObNext->m_ptMove.y + pStOb->m_ptMove.y - 50;
			
			cv::Rect rtLaplacianL(0, y, pStObNext->m_rtTarget.Width(), 100);
			cv::Rect rtLaplacianR(rtDisplay.x, rtDisplay.y + rtDisplay.height - 50, rtDisplay.width, 100); // ok.
			
			//int y = -pStObNext->m_ptMove.y + pStOb->m_ptMove.y - 100;

			//cv::Rect rtLaplacianL(0, y, pStObNext->m_rtTarget.Width(), 200);
			//cv::Rect rtLaplacianR(rtDisplay.x, rtDisplay.y + rtDisplay.height - 100, rtDisplay.width, 200); // ok.
			pStObNext->ExtractLaplacianSrc(rtLaplacianL);
			//imshow("pStObNext->m_matLaplacianSrc", pStObNext->m_matLaplacianSrc);;
			m_pStitchingResult->ExtractLaplacianSrc(rtLaplacianR);
			//imshow("m_pStitchingResult->m_matLaplacianSrc", m_pStitchingResult->m_matLaplacianSrc);;
			int tx = pStObNext->m_ptMove.x - pStOb->m_ptMove.x, ty = 0;
			Mat tmat = (Mat_<double>(2, 3) << 1, 0, tx, 0, 1, ty);
			warpAffine(pStObNext->m_matLaplacianSrc, pStObNext->m_matLaplacianSrc, tmat, pStObNext->m_matLaplacianSrc.size());

			Mat_<Vec3f> l, r; 
			pStObNext->m_matLaplacianSrc.convertTo(l, CV_32F, 1.0 / 255.0);
			m_pStitchingResult->m_matLaplacianSrc.convertTo(r, CV_32F, 1.0 / 255.0);

			Mat_<float> m(l.rows, l.cols, 0.0); // initialize as 0

			//m(Range::all(), Range(0, m.cols / 2)) = 1.0; // 1/3 initialized as 1
			//m(Range(0, m.rows/5*4), Range::all()) = 1.0; // 1/3 initialized as 1
			m(Range(40, m.rows), Range::all()) = 1.0; // 1/3 initialized as 1

			Mat_<Vec3f> blend = LaplacianBlend(l, r, m);

			Mat result(l.rows, l.cols, CV_8UC3);
			blend.convertTo(result, CV_8UC3, 255);
			//imshow("8UC3", result);
			//cv::waitKey(0);

			Mat ImageROI(m_pStitchingResult->m_matColor, rtLaplacianR);
			result.copyTo(ImageROI);

			//Mat View = m_pStitchingResult->m_matColor.clone();
			//cv::resize(View, View, cv::Size(View.cols/10, View.rows/10));
			//imshow("View", View);
			//cv::waitKey(0);
			//View.release();
		}
		else // 1 - 2
		{
			cv::Rect rtDisplay(pStObNext->m_rtTarget.left, pStObNext->m_rtTarget.top, pStObNext->m_rtTarget.Width(), pStObNext->m_rtTarget.Height());

			rtDisplay.x = rtDisplay.x + pStObNext->m_ptMove.x;
			rtDisplay.y = rtDisplay.y + pStObNext->m_ptMove.y;
			
			int y = pStOb->m_rtTarget.Height() - pStOb->m_ptMove.y  + pStObNext->m_ptMove.y - 50;

			cv::Rect rtLaplacianL(0, y, pStOb->m_rtTarget.Width(), 100); // mono
			cv::Rect rtLaplacianR(rtDisplay.x, rtDisplay.y - 50, rtDisplay.width, 100); // multi 
			
			//int y = pStOb->m_rtTarget.Height() - pStOb->m_ptMove.y + pStObNext->m_ptMove.y - 100;

			//cv::Rect rtLaplacianL(0, y, pStOb->m_rtTarget.Width(), 200); // mono
			//cv::Rect rtLaplacianR(rtDisplay.x, rtDisplay.y - 100, rtDisplay.width, 200); // multi 

			pStOb->ExtractLaplacianSrc(rtLaplacianL);
			//imshow("(1-2) pStOb->m_matLaplacianSrc", pStOb->m_matLaplacianSrc);;
			m_pStitchingResult->ExtractLaplacianSrc(rtLaplacianR);
			//imshow("(1-2) m_pStitchingResult->m_matLaplacianSrc", m_pStitchingResult->m_matLaplacianSrc);;
			int tx = pStOb->m_ptMove.x - pStObNext->m_ptMove.x, ty = 0;
			Mat tmat = (Mat_<double>(2, 3) << 1, 0, tx, 0, 1, ty);
			warpAffine(pStOb->m_matLaplacianSrc, pStOb->m_matLaplacianSrc, tmat, pStOb->m_matLaplacianSrc.size());

			Mat_<Vec3f> l; pStOb->m_matLaplacianSrc.convertTo(l, CV_32F, 1.0 / 255.0);
			Mat_<Vec3f> r; m_pStitchingResult->m_matLaplacianSrc.convertTo(r, CV_32F, 1.0 / 255.0);

			Mat_<float> m(l.rows, l.cols, 0.0); // initialize as 0

			//m(Range::all(), Range(0, m.cols / 2)) = 1.0; // 1/3 initialized as 1
			//m(Range(0, m.rows/5*4), Range::all()) = 1.0; // 1/3 initialized as 1
			m(Range(0, 60), Range::all()) = 1.0; // 1/3 initialized as 1

			Mat_<Vec3f> blend = LaplacianBlend(l, r, m);
			//imshow("blended", blend);
			//waitKey(0);
			Mat result(l.rows, l.cols, CV_8UC3);
			blend.convertTo(result, CV_8UC3, 255);
			//imshow("8UC3", result);
			//cv::waitKey(0);

			Mat ImageROI(m_pStitchingResult->m_matColor, rtLaplacianR);
			result.copyTo(ImageROI);

			//Mat View = m_pStitchingResult->m_matColor.clone();
			//cv::resize(View, View, cv::Size(View.cols/10, View.rows/10));
			//imshow("View", View);
			//cv::waitKey(0);
			//View.release();
		}
	}

	Mat matConvert;
	cv::cvtColor(m_pStitchingResult->m_matColor, matConvert, COLOR_BGR2GRAY);

	unsigned short* pData = (unsigned short*)m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw.data;
	unsigned char* pSrc = (unsigned char*)matConvert.data;
	nSize = m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw.rows * m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw.cols;

	for (int i = 0; i < nSize; i++)
	{
		(*pData++) = (((*pSrc++) * 50));
	}
	return TRUE;
}

BOOL CStitchingManager::AlphaBlend()
{
	//m_pStitchingResult->m_matColor = m_pStitchingResult->m_pIO->m_pUniImage->GetMatFromBitmap();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	return TRUE;
}

void CStitchingManager::PostProcessing()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	//pBox->ShowMat(m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw, 10, "Before Processing");
	//imshow("Before Processing", m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw);
	if (m_bClear == TRUE)
	{
		Mat matDest;
		cv::Size tileGridSize = cv::Size(1, 1);
		double dClahe = m_dClear * 4;
		Ptr<cv::CLAHE> clahe = createCLAHE(dClahe, tileGridSize);
		clahe->setClipLimit(dClahe); // 0.1 ~ 2.0
		clahe->apply(m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw, matDest);
		m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw = matDest;
		matDest.release();
	}
	if (m_bSoft == TRUE)
	{
		Mat matDest;
		cv::Size cvSize;

		if (m_dSoft == 1.0) m_dSoft = 3.0;
		else if (m_dSoft == 2.0) m_dSoft = 7.0;
		else if (m_dSoft == 3.0) m_dSoft = 11.0;
		else if(m_dSoft == 4.0) m_dSoft = 15.0;
		else if (m_dSoft == 5.0) m_dSoft = 21.0;

		cvSize.width = m_dSoft;
		cvSize.height = cvSize.width;
		GaussianBlur(m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw, matDest, cvSize, 2);
		m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw = matDest;
		matDest.release();
	}
	//imshow("After Processing", m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw);
	//pBox->ShowMat(m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw, 10, "After Processing");
}

BOOL CStitchingManager::AutoCrop()
{
	m_vStitchingObs;
	/////////////////////////////////////////////////////////////////////////////////////////////////////
	// Auto Crop
	CPoint ptLeftTop;
	int nHeightTotal = 0, nWidthTotal = 0, nFirstMove = 0;
	int nSize = m_vStitchingObs.size();
	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStObDest = m_vStitchingObs[i];
		if (i == 0)
		{
			ptLeftTop.x = pStObDest->m_rtTarget.left + pStObDest->m_ptMove.x;
			ptLeftTop.y = pStObDest->m_rtTarget.top + pStObDest->m_ptMove.y;
			nWidthTotal = pStObDest->m_pIO->m_pUniImage->m_nOriWidth;
			nFirstMove = pStObDest->m_ptMove.y;
		}
		if (i == nSize - 1)
		{
			nHeightTotal = pStObDest->m_rtTarget.bottom + pStObDest->m_ptMove.y - nFirstMove;
		}
	}

	cv::Rect rect(ptLeftTop.x, ptLeftTop.y, nWidthTotal, nHeightTotal); // left, top, width, height

	Mat subImage = m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw(rect);

	subImage.copyTo(m_pStitchingResult->m_pIO->m_pUniImage->m_matRaw);

	m_pStitchingResult->m_pIO->m_pUniImage->m_nOriWidth = nWidthTotal;
	m_pStitchingResult->m_pIO->m_pUniImage->m_nOriHeight = nHeightTotal;
	/////
	return TRUE;
}

double CStitchingManager::GetFitXYRate(CRect rtClient)
{
	int nSize = m_vStitchingObs.size();

	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL;
		pStOb = m_vStitchingObs[i];
		if (pStOb != NULL)
		{
			double dWidthDisp = pStOb->m_rtDisplay.Width() / pStOb->m_dZoomClient;;
			double dWidth = pStOb->m_pIO->m_pUniImage->m_nOriWidth;
			double dHeight = pStOb->m_pIO->m_pUniImage->m_nOriHeight;
			double dClientWidth = rtClient.Width();
			double dReturn = dClientWidth / dWidthDisp;
			return dReturn;
		}
	}
}

BOOL CStitchingManager::TopStObject(int nIndex)
{
	int nSize = m_vStitchingObs.size();

	if (nIndex == 0)
	{
		CStitchingObject* pStOb = NULL, *pStObNext = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObNext = m_vStitchingObs[nIndex + 1];

		if (pStOb->m_nIndex < pStObNext->m_nIndex)
		{
			int nTemp = 0;
			nTemp = pStObNext->m_nIndex;
			pStObNext->m_nIndex = pStOb->m_nIndex;
			pStOb->m_nIndex = nTemp;
		}
	}
	else if (nIndex == nSize - 1)
	{
		CStitchingObject* pStOb = NULL, *pStObBefore = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObBefore = m_vStitchingObs[nIndex - 1];

		if (pStOb->m_nIndex < pStObBefore->m_nIndex)
		{
			int nTemp = 0;
			nTemp = pStObBefore->m_nIndex;
			pStObBefore->m_nIndex = pStOb->m_nIndex;
			pStOb->m_nIndex = nTemp;
		}
	}
	else
	{
		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObNext = m_vStitchingObs[nIndex + 1];
		pStObBefore = m_vStitchingObs[nIndex - 1];

		if (pStObBefore->m_nIndex > pStObNext->m_nIndex)
		{
			if (pStOb->m_nIndex < pStObBefore->m_nIndex)
			{
				//swap
				int nTemp = 0;
				nTemp = pStObBefore->m_nIndex;
				pStObBefore->m_nIndex = pStOb->m_nIndex;
				pStOb->m_nIndex = nTemp;
			}
		}
		else
		{
			if (pStOb->m_nIndex < pStObNext->m_nIndex)
			{
				//swap
				int nTemp = 0;
				nTemp = pStObNext->m_nIndex;
				pStObNext->m_nIndex = pStOb->m_nIndex;
				pStOb->m_nIndex = nTemp;
			}
		}
	}

	return TRUE;
}
BOOL CStitchingManager::BottomStObject(int nIndex)
{
	int nSize = m_vStitchingObs.size();

	if (nIndex == 0)
	{
		CStitchingObject* pStOb = NULL, *pStObNext = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObNext = m_vStitchingObs[nIndex + 1];

		if (pStOb->m_nIndex > pStObNext->m_nIndex)
		{
			int nTemp = 0;
			nTemp = pStObNext->m_nIndex;
			pStObNext->m_nIndex = pStOb->m_nIndex;
			pStOb->m_nIndex = nTemp;
		}
	}
	else if (nIndex == nSize - 1)
	{
		CStitchingObject* pStOb = NULL, *pStObBefore = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObBefore = m_vStitchingObs[nIndex - 1];

		if (pStOb->m_nIndex > pStObBefore->m_nIndex)
		{
			int nTemp = 0;
			nTemp = pStObBefore->m_nIndex;
			pStObBefore->m_nIndex = pStOb->m_nIndex;
			pStOb->m_nIndex = nTemp;
		}
	}
	else
	{
		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
		pStOb = m_vStitchingObs[nIndex];
		pStObNext = m_vStitchingObs[nIndex + 1];
		pStObBefore = m_vStitchingObs[nIndex - 1];

		if (pStObBefore->m_nIndex < pStObNext->m_nIndex)
		{
			if (pStOb->m_nIndex > pStObBefore->m_nIndex)
			{
				//swap
				int nTemp = 0;
				nTemp = pStObBefore->m_nIndex;
				pStObBefore->m_nIndex = pStOb->m_nIndex;
				pStOb->m_nIndex = nTemp;
			}
		}
		else
		{
			if (pStOb->m_nIndex > pStObNext->m_nIndex)
			{
				//swap
				int nTemp = 0;
				nTemp = pStObNext->m_nIndex;
				pStObNext->m_nIndex = pStOb->m_nIndex;
				pStOb->m_nIndex = nTemp;
			}
		}
	}

	return TRUE;
}

BOOL CStitchingManager::RearrangeGrayscale()
{
	int nSize = m_vStitchingObs.size();

	double dMax = 0.0, dMin = 0.0, dMaxAll = 0.0;
	double dRatio = 1.0;

	for (int i = 0; i < nSize; i++)
	{
		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
		pStOb = m_vStitchingObs[i];
		dMax = pStOb->m_pIO->m_pUniImage->m_nWLevel;
		pStOb->m_pIO->m_pUniImage->m_pImageDes;
		pStOb->m_pIO->m_pUniImage->ChangeRawAs8Bit();
		pStOb->m_pIO->m_pUniImage->SetAutoWindowWidthLevel();
	}
	//for (int i = 0; i < nSize; i++)
	//{
	//	CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
	//	pStOb = m_vStitchingObs[i];
	//	dMax = pStOb->m_pIO->m_pUniImage->m_nWLevel;
	//	pStOb->m_pIO->m_pUniImage->m_pDcmImage;
	//	pStOb->m_dMax = dMax;
	//	if (dMax > dMaxAll)
	//	{
	//		dMaxAll = dMax;
	//	}
	//}
	//for (int i = 0; i < nSize; i++)
	//{
	//	CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
	//	dRatio = 1.0;
	//	pStOb = m_vStitchingObs[i];
	//	dRatio = dMaxAll / pStOb->m_dMax;
	//	Mat matDest;
	//	pStOb->m_pIO->m_pUniImage->m_matRaw.convertTo(matDest, -1, dRatio, 0);
	//	pStOb->m_pIO->m_pUniImage->m_matRaw = matDest;
	//	pStOb->m_pIO->m_pUniImage->SetAutoWindowWidthLevel();
	//}
	return TRUE;
}


void CStitchingManager::WindowLevel(int nIndex, CPoint pt)
{
	int nSize = m_vStitchingObs.size();
	for (int i = 0; i < nSize; i++)
	{
		if (i == nIndex)
		{
			CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
			pStOb = m_vStitchingObs[i];
			pStOb->WindowLevel(pt);
		}
	}
}
void CStitchingManager::WindowLevelSpeed(int nIndex, CPoint pt)
{
	int nSize = m_vStitchingObs.size();
	for (int i = 0; i < nSize; i++)
	{
		if (i == nIndex)
		{
			CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
			pStOb = m_vStitchingObs[i];
			pStOb->WindowLevelSpeed(pt);
		}
	}
}

////
////BOOL CStitchingManager::RearrangeGrayscale()
////{
////	int nSize = m_vStitchingObs.size();
////
////	double dMax = 0.0, dMin = 0.0, dMaxAll = 0.0;
////	double dRatio = 1.0;
////	 Check as min Max
////	for (int i = 0; i < nSize; i++)
////	{
////		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
////		pStOb = m_vStitchingObs[i];
////		minMaxLoc(pStOb->m_pIO->m_pUniImage->m_matRaw, &dMin, &dMax);
////		dMax = dMax - dMin;
////		dMin = 0;
////		pStOb->m_dMax = dMax;
////		if (dMax > dMaxAll)
////		{
////			dMaxAll = dMax;
////		}
////	}
////	 Check as Window Level
////	for (int i = 0; i < nSize; i++)
////	{
////		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
////		pStOb = m_vStitchingObs[i];
////		dMax = pStOb->m_pIO->m_pUniImage->m_nWLevel;
////		pStOb->m_pIO->m_pUniImage->m_pDcmImage;
////		pStOb->m_dMax = dMax;
////		if (dMax > dMaxAll)
////		{
////			dMaxAll = dMax;
////		}
////	}
////	for (int i = 0; i < nSize; i++)
////	{
////		CStitchingObject* pStOb = NULL, *pStObBefore = NULL, *pStObNext = NULL;
////		dRatio = 1.0;
////		pStOb = m_vStitchingObs[i];
////		dRatio = dMaxAll / pStOb->m_dMax;
////		Mat matDest;
////		pStOb->m_pIO->m_pUniImage->m_matRaw.convertTo(matDest, -1, dRatio, 0);
////		pStOb->m_pIO->m_pUniImage->m_matRaw = matDest;
////		pStOb->m_pIO->m_pUniImage->SetAutoWindowWidthLevel();
////	}
////
////	return TRUE;
////}