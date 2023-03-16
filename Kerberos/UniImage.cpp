#include "stdafx.h"
#include "UniImage.h"
#include "ObjectContent.h"
#include "UniDataBox.h"
#include "definition.h"
//#include "ARuler.h"
//#include "ADemographicInfo.h"
//#include "DemographicManager.h"
//#include "AImagePos.h"
#include "StudyManager.h"
#include "Study.h"
#include "MainFrm.h"
#include "UserProfile.h"
#include "UniDcmHeader.h""
#include "resource.h"
#include "DemographicManager.h"
#include "ADemographicInfo.h"
#include "ImageInfo.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "AMarking.h"
#include "IHistogram.h"
#include "ACrop.h"
#include "Series.h"
#include "ImageObject.h"
#include "AArrow.h"

#define    UNI_DCM_PATIENTS_NAME	0x00100010
#define    UNI_DCM_PATIENT_ID			0x00100020
#define    UNI_DCM_STUDY_DATE		0x00080020
#define    UNI_DCM_CONTENT_TIME	0x00080033
#define    UNI_DCM_PATIENTS_AGE		0x00101010
#define    UNI_DCM_PATIENTS_SEX		0x00100040
#define    UNI_DCM_PATIENTS_BIRTH_DATE	0x00100030
#define    UNI_DCM_INSTITUTION_NAME	0x00080080
#define    UNI_DCM_SERIES_NUMBER  0x00200011
#define    UNI_DCM_INSTANCE_NUMBER 0x00200013

#define T_LBTN_DOWN		1000
#define T_MOUSE_MOVE	1001
#define T_LBTN_UP		1002
#define R_RECTANGLE		1003
#define R_ELLIPSE		1004
#define R_FREE			1005
// CUniImage
void  putTextK(cv::Mat &img, CString szText, CFont* font, CRect rtRoi, int nTextHeight, cv::Point p, cv::Scalar color);



CUniImage::CUniImage()
{
	CRect rtTemp(0, 0, 0, 0);
	m_rtZoomDisplay = CRect(0, 0, 0, 0);
	m_fDisplayRate = 1.0;
	m_nDisplayWidth = 0;
	m_nDisplayHeight = 0;
	m_rtDisplay = rtTemp;
	m_rtClient = rtTemp;
	m_pImageDes = NULL;
	m_pImageDesMag = NULL;
	m_pImageDesTmp = NULL;
	m_bSelected = FALSE;
	m_bZoom = FALSE;
	m_bZoomWorking = FALSE; // for pan.
	m_fZoomRate = 1.0;
	m_fOldZoomRate = 1.0;
	m_nZDiffX = 0, m_nZDiffY = 0;
	m_fPosX = 0;
	m_fPosY = 0;
	m_nDiffX = 0;
	m_nDiffY = 0;
	m_ptClickPanStart = CPoint(0, 0);
	m_ptPanMove = CPoint(0, 0);
	m_ptOldPanMove = CPoint(0, 0);
	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_fOldPanMoveX = 0;
	m_fOldPanMoveY = 0;

	m_rtOldDisplay = CRect(0, 0, 0, 0);
	m_rtOldClient = CRect(0, 0, 0, 0);
	m_ptOldClickZoomStart = CPoint(0, 0);
	//	m_ptClickZoomStartOrigin = CPoint(0, 0);

	m_bFlip = FALSE;
	m_bReverse = FALSE;
	m_bNegative = FALSE;
	m_pDcmImage = NULL;
	m_pDcmImageTmp = NULL;
	m_pDcmImagePixel = NULL;
	m_ptWindowLevel = CPoint(0, 0);
	m_nWWidth = 0;
	m_nWLevel = 0;

	m_bPan = FALSE;

	m_nWWidthOriginal = 0;
	m_nWLevelOriginal = 0;
	m_fVariationX = 1.0;
	m_fVariationY = 1.0;

	m_nOriWidth = 0;
	m_nOriHeight = 0;

	m_fPixelSpacingX = 0;
	m_fPixelSpacingY = 0;
	m_fOldDisplayRate = 1.0;

	m_nFrameCount = 0;
	m_nCurrentFrame = 0;
	m_pObjectContent = NULL;

	m_bMonochrome = TRUE;
	m_fGamma = 1.0;
	m_nBrightChange = 0;

	m_fFrameTime = 100; // msec
	m_nFramePerSec = 10; // default 15 frame per sec
	m_nFrameRateOffset = 0;
	m_bForward = TRUE;
	m_bBackward = FALSE;
	m_nUserControl = 0; // no changes by user.
	m_bPanDisplayRateCorrection = FALSE;
	m_nFitOffsetX = 0, m_nFitOffsetY = 0;
	m_bFitRotate = FALSE;
	m_bThumbnail = FALSE;
	m_pDSet = NULL;
	m_nBytePerPixel = 2;
	m_bCrop = FALSE;
	//m_pFontDemographic = NULL;
	//m_pFontRuler = NULL;
	//m_pFontImagePos = NULL;
	m_nMaxValue = 0;
	m_nMinValue = 0;
	m_pHist = NULL;
	m_bIPMode = FALSE;
	m_bLoadFromDCM = FALSE;
	m_bImageSent = FALSE;
	m_bImageDeleted = FALSE;
	m_nAutoMarkingPos = 0;
	m_bCropType = 0;
	m_nAveBright = 0;
}

CUniImage::~CUniImage()
{
}

CAction::CAction()
{
	m_bZoom = FALSE;
	m_bFit = FALSE;
	m_bReverse = FALSE;
	m_bFlip = FALSE;
	m_bRotate = FALSE;
	m_bRotateC = FALSE;
	m_bInverse = FALSE;
	m_bWindowWL = FALSE;
	m_bPan = FALSE;
	m_nWWidth = 0;
	m_nWLevel = 0;
	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_ptPanMove = CPoint(0, 0);
	m_ptZoomClickStart = CPoint(0, 0);
	m_fZoomRate = 1.0;
	m_rtClient = CRect(0, 0, 0, 0);
}

// CUniImage member functions

// CVImage member functions
INT CUniImage::CreateImage()
{
	if (m_pImageDes == NULL)
	{
		m_pImageDes = new imgdes;
		//m_pImageDesMag = new imgdes;
		//m_pImageDesTmp = new imgdes;
		InitImageDes();
		m_AnnotManager.m_pParentImage = this;
		//m_AnnotManager.m_pFontDemographic = m_pFontDemographic;
		//m_AnnotManager.m_pFontImagePos = m_pFontImagePos;
		//m_AnnotManager.m_pFontRuler = m_pFontRuler;

		m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_DEMOGRAPHIC_INFO)); // FIRST
		m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_RULER));			// SECOND
		m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_IMAGE_POS));

		//m_pHist = new CIHistogram;
	}
	return NO_ERROR;
}

BOOL CUniImage::CreateAnnotationOnly()
{
	m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_DEMOGRAPHIC_INFO)); // FIRST
	m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_RULER));			// SECOND
	m_AnnotManager.m_Annotation.AddTail(m_AnnotManager.CreateObject(IDT_IMAGE_POS));
	return TRUE;
}
BOOL CUniImage::RecreateDemographic()
{
	m_AnnotManager.RemoveDemographic();
	m_AnnotManager.m_Annotation.AddHead(m_AnnotManager.CreateObject(IDT_DEMOGRAPHIC_INFO)); // FIRST
	return TRUE;
}
BOOL CUniImage::CreateImageMag()
{
	m_pImageDesMag = new imgdes;
	if (m_pImageDesMag != NULL)
	{
		m_pImageDesMag->ibuff = NULL;
		m_pImageDesMag->palette = NULL;
		m_pImageDesMag->bmh = NULL;
		m_pImageDesMag->buffwidth = 0;
		m_pImageDesMag->hBitmap = NULL;
		m_pImageDesMag->colors = 0;
		m_pImageDesMag->endx = 0;
		m_pImageDesMag->endy = 0;
		m_pImageDesMag->imgtype = 0;
		return TRUE;
	}
	return FALSE;
}

BOOL CUniImage::CreateImageTmp()
{
	m_pImageDesTmp = new imgdes;
	if (m_pImageDesTmp != NULL)
	{
		m_pImageDesTmp->ibuff = NULL;
		m_pImageDesTmp->palette = NULL;
		m_pImageDesTmp->bmh = NULL;
		m_pImageDesTmp->buffwidth = 0;
		m_pImageDesTmp->hBitmap = NULL;
		m_pImageDesTmp->colors = 0;
		m_pImageDesTmp->endx = 0;
		m_pImageDesTmp->endy = 0;
		m_pImageDesTmp->imgtype = 0;
		return TRUE;
	}
	return FALSE;
}

INT CUniImage::CreateThumbImage() // Create ImageDes;
{
	if (m_pImageDes == NULL)
	{
		m_pImageDes = new imgdes;
		//m_pImageDesMag = new imgdes;
		//m_pImageDesTmp = new imgdes;
		InitImageDes();
	}
	return NO_ERROR;
}

INT CUniImage::DeleteImage()
{
	if (m_pImageDes != NULL)
	{
		freeimage(m_pImageDes);
		if (m_pImageDes != NULL)
		{
			if (m_pImageDes->ibuff != NULL)
			{
				freeimage(m_pImageDes);
			}
			delete m_pImageDes;
		}
	}
	m_pImageDes = NULL;

	if (m_pImageDesMag != NULL)
	{
		m_matRawBackup.release();
		m_matMag.release();
		freeimage(m_pImageDesMag);
		if (m_pImageDesMag != NULL)
		{
			if (m_pImageDesMag->ibuff != NULL)
			{
				freeimage(m_pImageDesMag);
			}
			delete m_pImageDesMag;
		}
	}
	m_pImageDesMag = NULL;

	if (m_pImageDesTmp != NULL)
	{
		freeimage(m_pImageDesTmp);
		if (m_pImageDesTmp != NULL)
		{
			if (m_pImageDesTmp->ibuff != NULL)
			{
				freeimage(m_pImageDesTmp);
			}
			delete m_pImageDesTmp;
		}
	}
	m_pImageDesTmp = NULL;

	if (m_pDcmImage != NULL)
	{
		delete m_pDcmImage;
	}
	m_pDcmImage = NULL;

	if (m_pDcmImageTmp != NULL)
	{
		delete m_pDcmImageTmp;
	}
	m_pDcmImageTmp = NULL;

	if (m_pDcmImagePixel != NULL)
	{
		delete m_pDcmImagePixel;
	}
	m_pDcmImagePixel = NULL;

	if (m_AnnotManager.m_Annotation.GetCount() > 0)
	{
		m_AnnotManager.Clean();
	}

	m_arrAnnot.RemoveAll();

	if (m_pDSet != NULL)
	{
		m_pDSet->clear();
		delete m_pDSet;
		m_pDSet = NULL;
	}
	//if (m_pHist != NULL)
	//{
	//	delete m_pHist;
	//	m_pHist = NULL;
	//}
	m_matRaw.release();
	m_matRawOriginal.release();
	m_matRawTemp.release();
	m_matRawClahe.release();
	m_matRawBackup.release();
	m_matMag.release();
	
	m_vImgHist.clear();
	return NO_ERROR;
}

imgdes* CUniImage::GetImageDes()
{
	if (m_pImageDes != NULL)
	{
		return m_pImageDes;
	}
	return NULL;
}

CRect CUniImage::CalDisplayRect(CRect rtClient, BOOL bScout)
{
	CRect rtReturn;
	if (m_pImageDes == NULL) return m_rtDisplay;
	if (m_pImageDes->bmh == NULL) return m_rtDisplay;
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//if (m_rtClient == rtClient)
	//{
	//	if (m_bCrop == FALSE)
	//	{
	//		if (bScout == TRUE)
	//		{
	//			rtReturn = ApplyPan(m_rtDisplay);
	//			rtReturn = ApplyRotate(rtReturn);
	//			m_rtOldDisplay = m_rtDisplay;
	//			m_rtOldClient = rtClient;
	//			m_AnnotManager.SetCoordinateCorrection(PackCoordinateMsg());
	//			return rtReturn;
	//		}
	//		else
	//		{
	//			if (m_bZoom)
	//			{
	//				//m_rtZoomDisplay = CalZoomRect(ApplyRotate(m_rtDisplay));
	//				/*m_rtZoomDisplay = CalZoomRect(m_rtDisplay);
	//				m_rtZoomDisplay = ApplyRotate(m_rtZoomDisplay);
	//				rtReturn = ApplyPan(m_rtZoomDisplay);
	//				m_rtOldZoomDisplay = m_rtZoomDisplay;
	//				*/

	//				m_rtZoomDisplay = CalZoomRect(m_rtDisplay);
	//				rtReturn = ApplyRotate(m_rtZoomDisplay);
	//				rtReturn = ApplyPan(rtReturn);
	//				m_rtOldZoomDisplay = rtReturn;
	//				m_ptImageCenter.x = rtReturn.left + (rtReturn.Width() / 2);
	//				m_ptImageCenter.y = rtReturn.top + (rtReturn.Height() / 2);
	//				m_rtOldDisplay = m_rtDisplay;
	//				m_rtOldClient = rtClient;
	//				m_AnnotManager.SetCoordinateCorrection(PackCoordinateMsg());
	//				return rtReturn;
	//			}
	//			else
	//			{
	//				rtReturn = ApplyPan(m_rtDisplay);
	//				rtReturn = ApplyRotate(rtReturn);
	//				m_rtOldDisplay = m_rtDisplay;
	//				m_rtOldClient = rtClient;
	//				m_AnnotManager.SetCoordinateCorrection(PackCoordinateMsg());
	//				return rtReturn;
	//			}
	//		}
	//	}
	//}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	m_rtClient = rtClient;

	//INT nWidth = m_pImageDes->bmh->biWidth, nHeight = m_pImageDes->bmh->biHeight;
	INT nWidth = m_nOriWidth, nHeight = m_nOriHeight;
	INT nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nMoveHori = 0, nMoveVert = 0;
	float fBKWidth = 0.0, fBKHeight = 0.0, fWidth = 0.0, fHeight = 0.0;


	fBKWidth = rtClient.Width();
	fBKHeight = rtClient.Height();
	if (nWidth > 0 && nHeight > 0)
	{

		if (fBKWidth / nWidth > fBKHeight / nHeight)
		{
			m_fOldDisplayRate = m_fDisplayRate;
			m_fDisplayRate = fBKHeight / nHeight;
		}
		else
		{
			m_fOldDisplayRate = m_fDisplayRate;
			m_fDisplayRate = fBKWidth / nWidth;
		}

		// Get Display Size
		if (m_fDisplayRate > 0)
		{
			fWidth = nWidth;
			fHeight = nHeight;
			m_nDisplayWidth = fWidth * m_fDisplayRate;
			m_nDisplayHeight = fHeight * m_fDisplayRate;
		}
		// Get Display Rect
		if (m_nDisplayWidth > 0 && m_nDisplayHeight > 0)
		{
			int nTemp = rtClient.Width() - m_nDisplayWidth;

			if (nTemp > 0) 	nMoveHori = nTemp / 2;
			else nMoveHori = 0;

			nTemp = rtClient.Height() - m_nDisplayHeight;
			if (nTemp > 0)  nMoveVert = nTemp / 2;
			else nMoveVert = 0;
		}
		nLeft = rtClient.left + nMoveHori;
		nTop = rtClient.top + nMoveVert;
		nRight = rtClient.left + nMoveHori + m_nDisplayWidth;
		nBottom = rtClient.top + nMoveVert + m_nDisplayHeight;

		if (nLeft < 0) nLeft = 0;
		if (nTop < 0) nTop = 0;
		if (nRight < 0) nRight = 0;
		if (nBottom < 0)nBottom = 0;

		m_rtDisplay.SetRect(nLeft, nTop, nRight, nBottom);
		if (m_bZoom)
		{
			m_rtZoomDisplay = CalZoomRect(m_rtDisplay);
			rtReturn = ApplyRotate(m_rtZoomDisplay);
			rtReturn = ApplyPan(rtReturn);
			m_ptImageCenter.x = rtReturn.left + (rtReturn.Width() / 2);
			m_ptImageCenter.y = rtReturn.top + (rtReturn.Height() / 2);
			m_rtOldZoomDisplay = rtReturn;
			m_rtOldDisplay = m_rtDisplay;
			m_rtOldClient = rtClient;
			m_AnnotManager.SetCoordinateCorrection(PackCoordinateMsg());
			return rtReturn;
		}
	}
	rtReturn = ApplyPan(m_rtDisplay);
	rtReturn = ApplyRotate(rtReturn);
	m_rtOldDisplay = m_rtDisplay;
	m_rtOldClient = rtClient;
	m_AnnotManager.SetCoordinateCorrection(PackCoordinateMsg());
	return rtReturn;
}

// Zoom with point.
CRect CUniImage::CalZoomRect(CRect rtDisplay)
{
	CRect rtReturn;
	float fFixZoomX = 1.0;
	float fFixZoomY = 1.0;
	if (m_rtZoomDisplay.Width() == 0 && m_rtZoomDisplay.Height() == 0)
	{
		m_rtZoomDisplay = m_rtDisplay;
	}
	float fWidth = rtDisplay.Width() * m_fZoomRate;
	float fHeight = rtDisplay.Height() * m_fZoomRate;

	if (m_rtOldClient != m_rtClient) // for layout change
	{
		if (m_fOldDisplayRate > 0)
		{
			m_nDiffX *= (m_fDisplayRate / m_fOldDisplayRate);
			m_nDiffY *= (m_fDisplayRate / m_fOldDisplayRate);
			//			m_rtOldClient = m_rtClient;
		}
	}
	// get the zoommed position after each mouse move.
	int nDiffX = 0, nDiffY = 0;
	if (m_fZoomRate != m_fOldZoomRate)
	{
		// get the distance from zoom started point to left/top point.
		m_fPosX = m_ptClickZoomStart.x - m_rtZoomDisplay.left;
		m_fPosY = m_ptClickZoomStart.y - m_rtZoomDisplay.top;
		// get the rate of extended/squeezed length
		float rateX = 0.0;
		if (m_rtZoomDisplay.Width() != 0 && m_fPosX != 0)
			rateX = m_fPosX / m_rtZoomDisplay.Width();

		float rateY = 0.0;
		if (m_rtZoomDisplay.Height() != 0 && m_fPosY != 0)
			rateY = m_fPosY / m_rtZoomDisplay.Height();

		float fZoommedX = round(fWidth * rateX);
		float fZoommedY = round(fHeight * rateY);

		nDiffX = round(fZoommedX - m_fPosX);
		nDiffY = round(fZoommedY - m_fPosY);

		m_fOldZoomRate = m_fZoomRate;
	}
	// zoomdisplay's location is changed by expansion, so need to set the same point with rtDisplay.
	m_rtZoomDisplay.left = rtDisplay.left	* m_fZoomRate;
	m_rtZoomDisplay.top = rtDisplay.top		* m_fZoomRate;
	m_rtZoomDisplay.right = rtDisplay.right	* m_fZoomRate;
	m_rtZoomDisplay.bottom = rtDisplay.bottom	* m_fZoomRate;

	int nZDiffX = rtDisplay.left - m_rtZoomDisplay.left;
	int nZDiffY = rtDisplay.top - m_rtZoomDisplay.top;

	m_rtZoomDisplay.left += nZDiffX;
	m_rtZoomDisplay.top += nZDiffY;
	m_rtZoomDisplay.right += (nZDiffX);
	m_rtZoomDisplay.bottom += (nZDiffY);

	m_nZDiffX = (nZDiffX);
	m_nZDiffY = (nZDiffY);

	// move the location
	m_rtZoomDisplay.left -= (nDiffX + m_nDiffX);
	m_rtZoomDisplay.top -= (nDiffY + m_nDiffY);
	m_rtZoomDisplay.right -= ((nDiffX + m_nDiffX));
	m_rtZoomDisplay.bottom -= ((nDiffY + m_nDiffY));

	m_nDiffX += nDiffX;
	m_nDiffY += nDiffY;

	if (m_bFitRotate == TRUE)
	{
		int centerX = m_rtDisplay.left + (m_rtDisplay.Width() / 2);
		int centerY = m_rtDisplay.top + (m_rtDisplay.Height() / 2);
		int centerX2 = m_rtZoomDisplay.left + (m_rtZoomDisplay.Width() / 2);
		int centerY2 = m_rtZoomDisplay.top + (m_rtZoomDisplay.Height() / 2);
		m_nFitOffsetX = centerX2 - centerX;
		m_nFitOffsetY = centerY2 - centerY;

		m_rtZoomDisplay.left -= m_nFitOffsetX;
		m_rtZoomDisplay.top -= m_nFitOffsetY;
		m_rtZoomDisplay.right -= m_nFitOffsetX;
		m_rtZoomDisplay.bottom -= m_nFitOffsetY;
		//m_bFitRotate = FALSE;
	}
	return m_rtZoomDisplay;
}

void CUniImage::SetClickPos(CPoint ptClickStart, int nType)
{
	switch (nType)
	{
	case IDT_ZOOM:
		m_ptClickZoomStart = ptClickStart;
		//m_ptClickZoomStartOrigin = RewindCoordinate(ptClickStart);
		break;
	case IDT_PAN:
		m_ptClickPanStart = ptClickStart;
	default:
		break;
	}
}

BOOL CUniImage::InitImageDes()
{
	if (m_pImageDes != NULL)
	{
		m_pImageDes->ibuff = NULL;
		m_pImageDes->palette = NULL;
		m_pImageDes->bmh = NULL;
		m_pImageDes->buffwidth = 0;
		m_pImageDes->hBitmap = NULL;
		m_pImageDes->colors = 0;
		m_pImageDes->endx = 0;
		m_pImageDes->endy = 0;
		m_pImageDes->imgtype = 0;
	}
	if (m_pImageDesMag != NULL)
	{
		m_pImageDesMag->ibuff = NULL;
		m_pImageDesMag->palette = NULL;
		m_pImageDesMag->bmh = NULL;
		m_pImageDesMag->buffwidth = 0;
		m_pImageDesMag->hBitmap = NULL;
		m_pImageDesMag->colors = 0;
		m_pImageDesMag->endx = 0;
		m_pImageDesMag->endy = 0;
		m_pImageDesMag->imgtype = 0;
	}
	if (m_pImageDesTmp != NULL)
	{
		m_pImageDesTmp->ibuff = NULL;
		m_pImageDesTmp->palette = NULL;
		m_pImageDesTmp->bmh = NULL;
		m_pImageDesTmp->buffwidth = 0;
		m_pImageDesTmp->hBitmap = NULL;
		m_pImageDesTmp->colors = 0;
		m_pImageDesTmp->endx = 0;
		m_pImageDesTmp->endy = 0;
		m_pImageDesTmp->imgtype = 0;
	}
	return TRUE;
}

CRect CUniImage::GetDisplayRect()
{
	if (m_bZoom == FALSE)
	{
		return m_rtDisplay;
	}
	else
	{
		return m_rtZoomDisplay;
	}
}

// CURRENTLY NO ANNOTATION COPY APPLIED
CUniImage& CUniImage::operator = (CUniImage& image)
{
	if (this == &image) return *this;

	this->m_bSelected = image.m_bSelected;
	this->m_fDisplayRate = image.m_fDisplayRate;
	this->m_nDisplayHeight = image.m_nDisplayHeight;
	this->m_nDisplayWidth = image.m_nDisplayWidth;
	this->m_rtClient = image.m_rtClient;
	this->m_rtDisplay = image.m_rtDisplay;
	this->m_rtZoomDisplay = image.m_rtZoomDisplay;
	this->m_bZoom = image.m_bZoom;
	this->m_bZoomWorking = image.m_bZoomWorking; // for pan.
	this->m_fZoomRate = image.m_fZoomRate;
	this->m_fOldZoomRate = image.m_fOldZoomRate;
	this->m_nZDiffX = image.m_nZDiffX;
	this->m_nZDiffY = image.m_nZDiffY;
	this->m_fPosX = image.m_fPosX;
	this->m_fPosY = image.m_fPosY;
	this->m_nDiffX = image.m_nDiffX;
	this->m_nDiffY = image.m_nDiffY;
	this->m_ptClickPanStart = image.m_ptClickPanStart;
	this->m_ptPanMove = image.m_ptPanMove;
	this->m_ptOldPanMove = image.m_ptOldPanMove;
	this->m_fPanMoveX = image.m_fPanMoveX;
	this->m_fPanMoveY = image.m_fPanMoveY;
	this->m_fOldPanMoveX = image.m_fOldPanMoveX;
	this->m_fOldPanMoveY = image.m_fOldPanMoveY;

	this->m_rtOldDisplay = image.m_rtOldDisplay;
	this->m_rtOldClient = image.m_rtOldClient;
	this->m_ptOldClickZoomStart = image.m_ptOldClickZoomStart;
	this->m_bFlip = image.m_bFlip;
	this->m_bReverse = image.m_bReverse;
	this->m_bNegative = image.m_bNegative;
	if (image.m_pDcmImage != NULL)
	{
		this->m_pDcmImage = image.m_pDcmImage->createDicomImage();
	}
	if (image.m_pDcmImageTmp != NULL)
	{
		this->m_pDcmImageTmp = image.m_pDcmImageTmp->createDicomImage();
	}
	if (image.m_pDcmImagePixel != NULL)
	{
		this->m_pDcmImagePixel = image.m_pDcmImagePixel->createDicomImage();
	}
	this->m_ptWindowLevel = image.m_ptWindowLevel;
	this->m_nWWidth = image.m_nWWidth;
	this->m_nWLevel = image.m_nWLevel;

	this->m_bPan = image.m_bPan;

	this->m_nWWidthOriginal = image.m_nWWidthOriginal;
	this->m_nWLevelOriginal = image.m_nWLevelOriginal;
	this->m_fVariationX = image.m_fVariationX;
	this->m_fVariationY = image.m_fVariationY;

	this->m_nOriWidth = image.m_nOriWidth;
	this->m_nOriHeight = image.m_nOriHeight;

	this->m_fPixelSpacingX = image.m_fPixelSpacingX;
	this->m_fPixelSpacingY = image.m_fPixelSpacingY;
	this->m_fOldDisplayRate = image.m_fOldDisplayRate;

	this->m_nFrameCount = image.m_nFrameCount;
	this->m_nCurrentFrame = image.m_nCurrentFrame;

	this->m_pObjectContent = NULL;
	this->m_pImageDesMag = NULL;
	this->m_pImageDesTmp = NULL;

	this->m_RotateAngle.SetAngle(image.m_RotateAngle.GetAngle());

	this->m_bFitRotate = image.m_bFitRotate;
	this->m_nFitOffsetX = image.m_nFitOffsetX;
	this->m_nFitOffsetY = image.m_nFitOffsetY;
	this->m_bImageSent = image.m_bImageSent;
	this->m_bImageDeleted = image.m_bImageDeleted;
	this->m_nAveBright = image.m_nAveBright;
	int nSize = image.m_vImgHist.size();
	for (int i = 0; i < nSize; i++)
		this->m_vImgHist.push_back(image.m_vImgHist[i]);
	if (image.m_pImageDes != NULL)
	{
		if (image.m_pImageDes->ibuff != NULL)
		{
			CreateImage();
			int rcode, rotwidth, rotlength;
			rotwidth = image.m_pImageDes->endx - image.m_pImageDes->stx + 1;
			rotlength = image.m_pImageDes->endy - image.m_pImageDes->sty + 1;

			copyimgdes(image.m_pImageDes, this->m_pImageDes);
			rcode = allocimage(this->m_pImageDes, rotwidth, rotlength, image.m_pImageDes->bmh->biBitCount);
			if (rcode == NO_ERROR)
			{
				copyimage(image.m_pImageDes, this->m_pImageDes);
			//	copyimgdes(image.m_pImageDes, this->m_pImageDes);
			}
		}
	}
	//m_AnnotManager = image.m_AnnotManager;
	
	//image.m_AnnotManager.CopyTo(&m_AnnotManager);

	return *this;
}

BOOL CUniImage::SetImageDes(imgdes* pImgDes)
{
	if (pImgDes != NULL)
	{
		m_pImageDes = pImgDes;
		return TRUE;
	}
	return FALSE;
}

void CUniImage::CalPanMove(CPoint ptMove, int nType)
{
	if (nType == T_LBTN_DOWN)
	{
		;
	}
	else if (nType == T_MOUSE_MOVE)
	{
		m_fPanMoveX = ((ptMove.x - m_ptClickPanStart.x) / m_fZoomRate) + m_fOldPanMoveX;
		m_fPanMoveY = ((ptMove.y - m_ptClickPanStart.y) / m_fZoomRate) + m_fOldPanMoveY;
	}
	else if (nType == T_LBTN_UP)
	{
		m_fOldPanMoveX = m_fPanMoveX;
		m_fOldPanMoveY = m_fPanMoveY;
	}

	//TRACE(_T("PAN START X: %d, PAN START Y: %d, PAN MOVE X: %d, PAN MOVE Y: %d \n"),m_ptClickPanStart.x, m_ptClickPanStart.y, m_ptPanMove.x, m_ptPanMove.y);
}

CRect CUniImage::ApplyPan(CRect rtDisplay)
{
	int nWidth = 0, nHeight = 0;
	if (m_bPanDisplayRateCorrection == TRUE)
	{
		m_fPanMoveX *= m_fDisplayRate;
		m_fPanMoveY *= m_fDisplayRate;
		m_fOldPanMoveX = m_fPanMoveX;
		m_fOldPanMoveY = m_fPanMoveY;
		m_bPanDisplayRateCorrection = FALSE;
	}
	if (m_rtOldClient != m_rtClient)
	{
		if (m_rtOldClient.Width() != 0 && m_rtOldClient.Height() != 0 && m_rtClient.Width() != 0 && m_rtClient.Height() != 0)
		{
			m_fPanMoveX *= (m_fDisplayRate / m_fOldDisplayRate);
			m_fPanMoveY *= (m_fDisplayRate / m_fOldDisplayRate);
			m_fOldPanMoveX = m_fPanMoveX;
			m_fOldPanMoveY = m_fPanMoveY;
		}
	}
	nWidth = rtDisplay.Width();
	nHeight = rtDisplay.Height();

	rtDisplay.left += (m_fPanMoveX * m_fZoomRate);
	rtDisplay.top += (m_fPanMoveY * m_fZoomRate);

	rtDisplay.right = rtDisplay.left + nWidth;
	rtDisplay.bottom = rtDisplay.top + nHeight;

	return rtDisplay;
}

void CUniImage::Fit(CRect rtClient)
{
	// Zoom
	m_bZoom = FALSE;
	m_fZoomRate = 1.0;
	m_ptClickZoomStart = CPoint(0, 0);
	m_rtZoomDisplay = CalDisplayRect(m_rtClient);
	m_fPosX = 0.0;
	m_fPosY = 0.0;
	m_nDiffX = 0.0;
	m_nDiffY = 0.0;
	m_nZDiffX = 0; // for back to rtDisplay
	m_nZDiffY = 0; // for back to rtDisplay
				   // PAN
	m_ptClickPanStart = CPoint(0, 0);

	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_fOldPanMoveX = 0;
	m_fOldPanMoveY = 0;
	m_nFitOffsetX = 0, m_nFitOffsetY = 0;
	m_bFitRotate = FALSE;

	if (m_RotateAngle.GetAngle() == 90)
	{
		m_bZoom = TRUE;
		m_bFitRotate = TRUE;
		int nWidth = m_rtDisplay.Height();
		int nHeight = m_rtDisplay.Width();

		float fRateX = (float)m_rtClient.Width() / (float)nWidth;
		float fRateY = (float)m_rtClient.Height() / (float)nHeight;

		if (fRateX > fRateY) // select fRateY
		{
			m_fZoomRate = fRateY;
		}
		else // select fRateX
		{
			m_fZoomRate = fRateX;
		}
		m_fOldZoomRate = m_fZoomRate;
		//	m_rtClient = CRect(0, 0, 0, 0);
		//	CalDisplayRect(m_rtClient);
	}
	if (m_RotateAngle.GetAngle() == 270)
	{
		m_bZoom = TRUE;
		m_bFitRotate = TRUE;
		int nWidth = m_rtDisplay.Height();
		int nHeight = m_rtDisplay.Width();

		float fRateX = (float)m_rtClient.Width() / (float)nWidth;
		float fRateY = (float)m_rtClient.Height() / (float)nHeight;

		if (fRateX > fRateY) // select fRateY
		{
			m_fZoomRate = fRateY;
		}
		else // select fRateX
		{
			m_fZoomRate = fRateX;
		}
		m_fOldZoomRate = m_fZoomRate;
		////m_rtClient = CRect(0, 0, 0, 0);
		//	CalDisplayRect(m_rtClient);
	}
	//	m_rtClient = CRect(0, 0, 0, 0);
	//	CalDisplayRect(m_rtClient);
	//m_rtZoomDisplay = CalDisplayRect(m_rtClient);
	if (m_bCrop == TRUE)
		m_fZoomRate = 1.0;
}

CPoint CUniImage::GetPositionOnImage(CPoint ptClick)
{
 	CPoint ptReturn(0, 0);
	CRect rtImage;
	/*	if (m_bZoom)
	{
	rtImage = m_rtZoomDisplay;
	int nWidth = rtImage.Width();
	int nHeight = rtImage.Height();
	rtImage.left -= m_nDiffX;
	rtImage.top -= m_nDiffY;
	rtImage.right = rtImage.left + nWidth;
	rtImage.bottom = rtImage.top + nHeight;
	// 디스플레이 좌표. 가운데 정렬
	ptClick.x -= (m_nDiffX + (m_fPanMoveX * m_fZoomRate));
	ptClick.y -= (m_nDiffY + (m_fPanMoveY* m_fZoomRate));
	// 0 좌표로 맞춤
	//ptClick.x -= rtImage.left;
	//ptClick.y -= rtImage.top;

	// 원본 대비 확대되어있는 화면의 비율을 구한다.
	int nImageWidth = m_pImageDes->endx;
	int nImageHeight = m_pImageDes->endy;

	float fRateX = (float)nWidth / (float)nImageWidth;
	float fRateY = (float)nHeight / (float)nImageHeight;

	ptClick.x -= (rtImage.left);
	ptClick.y -= (rtImage.top);
	// 위 아래 반전
	ptClick.y = nHeight - ptClick.y;
	// 원본 영상 위에서의 좌표.

	ptClick.x /= fRateX;
	ptClick.y /= fRateY;

	if (m_pImageDes->endx < 1300 && m_pImageDes->endy < 1300)
	{
	ptClick.x *= 2;
	ptClick.y *= 2;
	}
	}
	else
	{
	rtImage = m_rtDisplay;
	int nWidth = rtImage.Width();
	int nHeight = rtImage.Height();

	// 원본 대비 확대되어있는 화면의 비율을 구한다.
	int nImageWidth = m_pImageDes->endx;
	int nImageHeight = m_pImageDes->endy;

	float fRateX = (float)nWidth / (float)nImageWidth;
	float fRateY = (float)nHeight / (float)nImageHeight;

	ptClick.x -= (rtImage.left + m_fPanMoveX);
	ptClick.y -= (rtImage.top + m_fPanMoveY);

	// 위 아래 반전
	ptClick.y = nHeight - ptClick.y;
	// 원본영상위에서의 좌표
	ptClick.x /= fRateX;
	ptClick.y /= fRateY;

	if (m_pImageDes->endx < 1300 && m_pImageDes->endy < 1300)
	{
	ptClick.x *= 2;
	ptClick.y *= 2;
	}
	}
	//PtInRect(&rtImage, ptClick)

	ptReturn = ptClick;
	*/

	CPoint ptDiff(0, 0);

	int nImageHeight = m_pImageDes->endy;
	if (m_bZoom)
	{
		rtImage = m_rtZoomDisplay;
	}
	else
	{
		rtImage = m_rtDisplay;
	}
	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	ptDiff.x = rtImage.left;
	ptDiff.y = rtImage.top;

	// 0 point reverse
	ptReturn = RewindCoordinate(ptClick, FALSE);
	ptDiff = RewindCoordinate(ptDiff, FALSE);
	ptReturn -= ptDiff;
	// bitmap has flipped image. so need to change upside down.
	ptReturn.y = nImageHeight - ptReturn.y;
	int nMultiply = m_pImageDes->endx * m_pImageDes->endy;
	/*if (nMultiply < 1300 * 1300)
	{
		ptReturn.x *= 2;
		ptReturn.y *= 2;
	}*/
	return ptReturn;
}

BOOL CUniImage::ReverseImage(BOOL bRecord)
{
	int nResult = 0;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	if (m_pImageDes != NULL)
	{
		if (mirrorimage(m_pImageDes, m_pImageDes) != NO_ERROR)
		{
			return FALSE;
		}
		if (bRecord == TRUE)
		{
			if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			{
				m_bFlip = !m_bFlip;
			}
			else
			{
				m_bReverse = !m_bReverse;
			}
		}

		if (m_pDcmImage)
		{
			if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
			{
				if (m_pDcmImageTmp == NULL)
				{
					m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
					if (m_pDcmImageTmp == NULL)
						return FALSE;
					else
						m_pDcmImageTmp->flipImage(1, 0);
				}
				else
				{
					m_pDcmImageTmp->flipImage(1, 0);
				}
			}
			nResult = m_pDcmImage->flipImage(1, 0);
		}
		CImgHist imgHist;
		imgHist.SetHist(IDT_REVERSE);
		if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			imgHist.SetRotate(TRUE);
		else
			imgHist.SetRotate(FALSE);
		m_vImgHist.push_back(imgHist);
	}
	// Save Routine
	//int nResult = 0;
	//if (m_pDcmImage == NULL)
	//{
	//	CStringA strFullPathA;
	//	strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
	//	m_pDcmImage = new DicomImage(strFullPathA);
	//}

	//flip(m_matRaw, m_matRaw, 1);

	//RecreateDcmData(m_nOriWidth, m_nOriHeight, 2);

	//CPoint ptCenter;
	//ptCenter.x = m_rtClient.Width() / 2;
	//ptCenter.y = m_rtClient.Height() / 2;
	//m_AnnotManager.Reverse(ptCenter);

	return TRUE;
}

BOOL CUniImage::FlipImage(BOOL bRecord)
{
	int nResult = 0;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	if (m_pImageDes != NULL)
	{
		if (flipimage(m_pImageDes, m_pImageDes) != NO_ERROR)
		{
			return FALSE;
		}
		if (bRecord == TRUE)
		{
			if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			{
				m_bReverse = !m_bReverse;
			}
			else
			{
				m_bFlip = !m_bFlip;
			}
		}
		if (m_pDcmImage)
		{
			if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
			{
				if (m_pDcmImageTmp == NULL)
				{
					m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
					if (m_pDcmImageTmp == NULL)
						return FALSE;
					else
						m_pDcmImageTmp->flipImage(0, 1);
				}
				else
				{
					m_pDcmImageTmp->flipImage(0, 1);
				}
			}
			nResult = m_pDcmImage->flipImage(0, 1);
		}
		CImgHist imgHist;
		imgHist.SetHist(IDT_FLIP);
		if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			imgHist.SetRotate(TRUE);
		else
			imgHist.SetRotate(FALSE);
		m_vImgHist.push_back(imgHist);
		//m_vImgHist.push_back(IDT_FLIP);
	}
	// Save Routine
	//int nResult = 0;
	//if (m_pDcmImage == NULL)
	//{
	//	CStringA strFullPathA;
	//	strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
	//	m_pDcmImage = new DicomImage(strFullPathA);
	//}

	//flip(m_matRaw, m_matRaw, 0);

	//RecreateDcmData(m_nOriWidth, m_nOriHeight, 2);
	//
	//CPoint ptCenter;
	//ptCenter.x = m_rtClient.Width() / 2;
	//ptCenter.y = m_rtClient.Height() / 2;
	//m_AnnotManager.Flip(ptCenter);

	return TRUE;
}

BOOL CUniImage::InverseImage(BOOL bRecord)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	if (m_pImageDes != NULL)
	{
		if (negative(m_pImageDes, m_pImageDes) != NO_ERROR)
		{
			return FALSE;
		}
		if (bRecord == TRUE)
			m_bNegative = !m_bNegative;

		/*
		if (m_pDcmImage)
		{	if (m_bNegative == TRUE)
		m_pDcmImage->setPresentationLutShape(ESP_Default);
		else
		m_pDcmImage->setPresentationLutShape(ESP_Inverse);


		if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
		{
		if (m_pDcmImageTmp == NULL)
		{
		int nWidth = m_pDcmImage->getWidth();
		nWidth *= GetWindowLevelSpeedUpRate(800);
		if (nWidth % 2) nWidth -= 1;
		m_pDcmImageTmp = m_pDcmImage->createScaledImage((const unsigned long)nWidth, 0, 3, TRUE);
		if (m_bNegative == TRUE)
		m_pDcmImageTmp->setPresentationLutShape(ESP_Default);
		else
		m_pDcmImageTmp->setPresentationLutShape(ESP_Inverse);
		}
		else
		{
		if (m_bNegative == TRUE)
		m_pDcmImageTmp->setPresentationLutShape(ESP_Default);
		else
		m_pDcmImageTmp->setPresentationLutShape(ESP_Inverse);
		}
		}
		}*/
	}
	// Save Routine
	////cv::invert(m_matRaw, m_matRaw);
	////m_matRaw = ~m_matRaw;
	//unsigned short* pData = (unsigned short*)m_matRaw.data;
	//int nSize = m_nOriWidth * m_nOriHeight;
	//int nMax = 4096;
	//for (int i = 0; i < nSize; i++)
	//{
	//	int nData = (*pData);
	//	int nResult = nMax - nData;
	//	if (nResult < 0) nResult = 0;
	//	if (nResult > nMax) nResult = 4095;
	//	(*pData) = nResult;
	//	pData++;
	//}

	//RecreateDcmData(m_nOriWidth, m_nOriHeight, 2);
	return TRUE;
}
/*
enum ES_PresentationLut
{
/// default shape (not explicitly set)
ESP_Default,
/// shape IDENTITY
ESP_Identity,
/// shape INVERSE
ESP_Inverse,
/// shape LIN OD
ESP_LinOD
};
*/
BOOL CUniImage::Rotate90(BOOL bRecord)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	if (m_pImageDes != NULL)
	{
		if (m_pImageDesTmp == NULL)
		{
			CreateImageTmp();
		}
		int rcode, rotwidth, rotlength;

		rotlength = m_pImageDes->endx - m_pImageDes->stx + 1;
		rotwidth = m_pImageDes->endy - m_pImageDes->sty + 1;
		copyimgdes(m_pImageDes, m_pImageDesTmp);

		rcode = allocimage(m_pImageDesTmp, rotwidth, rotlength,
			m_pImageDes->bmh->biBitCount);
		// 1 : counter clockwise
		if (rotate90(0, m_pImageDes, m_pImageDesTmp) == NO_ERROR)
		{
			freeimage(m_pImageDes);
			copyimgdes(m_pImageDesTmp, m_pImageDes);

			rcode = allocimage(m_pImageDes, rotwidth, rotlength, m_pImageDes->bmh->biBitCount);
			if (rcode == NO_ERROR)
			{
				copyimage(m_pImageDesTmp, m_pImageDes);
			}
			freeimage(m_pImageDesTmp);
			if (bRecord == TRUE)
				m_RotateAngle.Rotate90();

			if (m_pDcmImage)
			{
				if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
				{
					if (m_pDcmImageTmp == NULL)
					{
						m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
						if (m_pDcmImageTmp != NULL)
							m_pDcmImageTmp->rotateImage(90);
						else
							return FALSE;
					}
					else
						m_pDcmImageTmp->rotateImage(90);
				}
				m_pDcmImage->rotateImage(90);
			}
		}
		else
			return FALSE;

		CImgHist imgHist;
		imgHist.SetHist(IDT_ROTATE);
		if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			imgHist.SetRotate(TRUE);
		else
			imgHist.SetRotate(FALSE);
		m_vImgHist.push_back(imgHist);

	}
	// Save Routine
	//int nTemp = 0;
	//nTemp = m_nOriWidth;
	//m_nOriWidth = m_nOriHeight;
	//m_nOriHeight = nTemp;

	//m_matRaw.copyTo(m_matRawTemp);
	//m_matRaw.release();
	//AllocRaw(IP_RAW_ORIGINAL, m_nOriWidth, m_nOriHeight, CV_16UC1);
	//
	//cv::rotate(m_matRawTemp, m_matRaw, ROTATE_90_CLOCKWISE);
	//RecreateDcmData(m_nOriWidth, m_nOriHeight, 2);
	//m_matRawTemp.release();
	// Save Routine End

	//CPoint ptCenter;
	////ptCenter.x = m_rtClient.Width() / 2;
	////ptCenter.y = m_rtClient.Height() / 2;

	//ptCenter.x = ((m_rtClient.Width() - m_rtDisplay.Width()) / 2) + m_rtDisplay.Width() / 2;
	//ptCenter.y = ((m_rtClient.Height() - m_rtDisplay.Height()) / 2) + m_rtDisplay.Height() / 2;
	////ptCenter.x = m_rtDisplay.Width() / 2;
	////ptCenter.y = m_rtDisplay.Height() / 2;
	///*ptCenter.x = m_nOriHeight / 2;
	//ptCenter.y = m_nOriWidth / 2;*/
	//m_AnnotManager.RotateAnnot(ptCenter);

	return TRUE;
}

BOOL CUniImage::Rotate90C(BOOL bRecord)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	if (m_pImageDes != NULL)
	{
		if (m_pImageDesTmp == NULL)
		{
			CreateImageTmp();
		}
		int rcode, rotwidth, rotlength;

		rotlength = m_pImageDes->endx - m_pImageDes->stx + 1;
		rotwidth = m_pImageDes->endy - m_pImageDes->sty + 1;
		copyimgdes(m_pImageDes, m_pImageDesTmp);

		rcode = allocimage(m_pImageDesTmp, rotwidth, rotlength,
			m_pImageDes->bmh->biBitCount);
		// 1 : counter clockwise
		if (rotate90(1, m_pImageDes, m_pImageDesTmp) == NO_ERROR)
		{
			freeimage(m_pImageDes);
			copyimgdes(m_pImageDesTmp, m_pImageDes);

			rcode = allocimage(m_pImageDes, rotwidth, rotlength, m_pImageDes->bmh->biBitCount);
			if (rcode == NO_ERROR)
			{
				copyimage(m_pImageDesTmp, m_pImageDes);
			}
			freeimage(m_pImageDesTmp);
			if (bRecord == TRUE)
				m_RotateAngle.Rotate90C();

			if (m_pDcmImage)
			{
				if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
				{
					if (m_pDcmImageTmp == NULL)
					{
						m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
						if (m_pDcmImageTmp != NULL)
							m_pDcmImageTmp->rotateImage(-90);
						else
							return FALSE;
					}
					else
						m_pDcmImageTmp->rotateImage(-90);
				}
				m_pDcmImage->rotateImage(-90);
			}
		}
		CImgHist imgHist;
		imgHist.SetHist(IDT_ROTATE_COUNTER);
		if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
			imgHist.SetRotate(TRUE);
		else
			imgHist.SetRotate(FALSE);
		m_vImgHist.push_back(imgHist);
		//m_vImgHist.push_back(IDT_ROTATE_COUNTER);
	}
	//Save Routine
	//int nTemp = 0;
	//nTemp = m_nOriWidth;
	//m_nOriWidth = m_nOriHeight;
	//m_nOriHeight = nTemp;

	//m_matRaw.copyTo(m_matRawTemp);
	//m_matRaw.release();
	//AllocRaw(IP_RAW_ORIGINAL, m_nOriWidth, m_nOriHeight, CV_16UC1);

	//cv::rotate(m_matRawTemp, m_matRaw, ROTATE_90_CLOCKWISE);
	//RecreateDcmData(m_nOriWidth, m_nOriHeight, 2);
	//m_matRawTemp.release();
	//Save Routine

	return FALSE;
}

BOOL	CUniImage::Rotate180(BOOL bRecord)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	if (m_pImageDes != NULL)
	{
		if (m_pImageDesTmp == NULL)
		{
			CreateImageTmp();
		}
		int rcode, rotwidth, rotlength;

		rotwidth = m_pImageDes->endx - m_pImageDes->stx + 1;
		rotlength = m_pImageDes->endy - m_pImageDes->sty + 1;
		copyimgdes(m_pImageDes, m_pImageDesTmp);

		rcode = allocimage(m_pImageDesTmp, rotwidth, rotlength,
			m_pImageDes->bmh->biBitCount);
		// 1 : counter clockwise
		if (rotate(180, m_pImageDes, m_pImageDesTmp) == NO_ERROR)
		{
			freeimage(m_pImageDes);
			copyimgdes(m_pImageDesTmp, m_pImageDes);

			rcode = allocimage(m_pImageDes, rotwidth, rotlength, m_pImageDes->bmh->biBitCount);
			if (rcode == NO_ERROR)
			{
				copyimage(m_pImageDesTmp, m_pImageDes);
			}
			freeimage(m_pImageDesTmp);
			if (bRecord == TRUE)
				m_RotateAngle.Rotate180();

			if (m_pDcmImage)
			{
				if (m_pDcmImage->getHeight() > 1000 || m_pDcmImage->getWidth() > 1000)
				{
					if (m_pDcmImageTmp == NULL)
					{
						m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
						if (m_pDcmImageTmp != NULL)
							m_pDcmImageTmp->rotateImage(180);
						else
							return FALSE;
					}
					else
						m_pDcmImageTmp->rotateImage(180);
				}
				m_pDcmImage->rotateImage(180);
			}
			return TRUE;
		}
		else
			return FALSE;
	}
	return TRUE;
}


int CAngle::Rotate90()
{
	m_nAngle += 90;
	if (m_nAngle > 270)
	{
		m_nAngle = 0;
	}
	return m_nAngle;
}

int CAngle::Rotate90C()
{
	m_nAngle -= 90;
	if (m_nAngle < 0)
	{
		m_nAngle = 270;
	}
	return m_nAngle;
}
int CAngle::Rotate180()
{
	m_nAngle += 180;
	if (m_nAngle > 270)
	{
		m_nAngle = 0;
	}
	return m_nAngle;
}

BOOL CUniImage::WindowLevel(CPoint ptPoint)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		if (m_bThumbnail == TRUE)
		{
			strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename + L".thumb";
		}
		else
		{
			strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		}
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	int nWidth = 0, nLevel = 0;
	if (ptPoint.x == 0 && ptPoint.y == 0)
	{
		m_ptWindowLevel = ptPoint;
		return FALSE;
	}
	if (m_ptWindowLevel.x != 0 && m_ptWindowLevel.y != 0)
	{
		nWidth = ptPoint.x - m_ptWindowLevel.x;
		nLevel = m_ptWindowLevel.y - ptPoint.y;
		if (nWidth >= 0)
		{
			m_nWWidth += (nWidth);
		}
		else
		{
			m_nWWidth += (nWidth);
		}
		if (nLevel >= 0)
		{
			m_nWLevel += (nLevel);
		}
		else
		{
			m_nWLevel += (nLevel);
		}
	}
	//	if (m_nWWidth <= 0) m_nWWidth = 1;
	//	if (m_nWLevel <= 0) m_nWLevel = 1;

	m_ptWindowLevel = ptPoint;

	if (m_nWWidth < 1)
	{
		m_nWWidth = 1;
	}

	m_pDcmImage->setWindow(m_nWLevel, m_nWWidth);

	void* pData = NULL;
	int nImageWidth = 0, nImageHeight = 0, nLength = 0, rcode = 0;

	nImageWidth = m_pDcmImage->getWidth();
	nImageHeight = m_pDcmImage->getHeight();
	//TRACE(_T("WIDTH: %05d, LEVEL: %05d, Width Up: %05d, Level Up: %05d \n"), m_nWWidth, m_nWLevel, nWidth, nLevel);
	// Allocate space for an image
	freeimage(m_pImageDes);

	GetWinDIB(m_pDcmImage, m_pImageDes, nImageWidth, nImageHeight);

	if (m_bNegative) InverseImage(FALSE);

	if (m_bMonochrome == FALSE)
	{
		if (nWidth > 0)
		{
			//float fGamma = 1;
			for (int i = 0; i < nWidth; i++)
			{
				m_fGamma *= 0.99;
			}
			if (m_fGamma < 0.1) m_fGamma = 0.01;
			gammabrighten(m_fGamma, m_pImageDes, m_pImageDes);
		}
		else
		{
			//float fGamma = 1;
			nWidth *= -1;
			for (int i = 0; i < nWidth; i++)
			{
				m_fGamma *= 1.01;
			}
			if (m_fGamma > 1.9) m_fGamma = 1.99;
			gammabrighten(m_fGamma, m_pImageDes, m_pImageDes);
		}
		if (nLevel > 0)
		{
			m_nBrightChange += nLevel;
			if (m_nBrightChange > 255) m_nBrightChange = 255;
			changebright(m_nBrightChange, m_pImageDes, m_pImageDes);
		}
		else
		{
			m_nBrightChange += nLevel;
			if (m_nBrightChange < -255) m_nBrightChange = -255;
			changebright(m_nBrightChange, m_pImageDes, m_pImageDes);
		}
	}
	return TRUE;
}

// fRate should be smaller than 1 to speed up.
BOOL CUniImage::WindowLevelSpeed(CPoint ptPoint, int nScale)
{
	CString strLog;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		if (m_bThumbnail == TRUE)
		{
			strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename + L".thumb";
		}
		else
		{
			strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		}
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	if (ptPoint.x == 0 && ptPoint.y == 0)
	{
		m_ptWindowLevel = ptPoint;
		return FALSE;
	}
	strLog.Format(L"[W/L Speed 1] Point X: %d, Y: %d,  m_ptWindowLevel: %d, m_ptWindowLevel : %d] \n", ptPoint.x, ptPoint.y, m_ptWindowLevel.x, m_ptWindowLevel.y);
	UniTrace(strLog);
	if (m_ptWindowLevel.x != 0 && m_ptWindowLevel.y != 0)
	{
		int nWidth = ptPoint.x - m_ptWindowLevel.x;
		int nLevel = m_ptWindowLevel.y - ptPoint.y;
		strLog.Format(L"[W/L Speed 2] nWidth: %d, nLevel: %d] \n", nWidth, nLevel);
		UniTrace(strLog);
		if (nWidth >= 0)
		{
			m_nWWidth += (nWidth);
		}
		else
		{
			m_nWWidth += (nWidth);
		}
		if (nLevel >= 0)
		{
			m_nWLevel += (nLevel);
		}
		else
		{
			m_nWLevel += (nLevel);
		}
		strLog.Format(L"[W/L Speed 3] Window Width: %d, Window Level: %d] \n", m_nWWidth, m_nWLevel);
		UniTrace(strLog);
	}
	//	if (m_nWWidth <= 0) m_nWWidth = 1;
	//	if (m_nWLevel <= 0) m_nWLevel = 1;

	m_ptWindowLevel = ptPoint;

	if (m_pDcmImageTmp == NULL)
	{
		m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, nScale, 1);
		if (m_pDcmImageTmp == NULL)
			return FALSE;
	}

	if (m_nWWidth < 1)
	{
		m_nWWidth = 1;
	}

	m_pDcmImageTmp->setWindow(m_nWLevel, m_nWWidth);

	strLog.Format(L"[W/L Speed 4] WindowLevel Pt X: %d, WindowLevel Pt Y: %d,  Level: %d, Width : %d] \n", m_ptWindowLevel.x, m_ptWindowLevel.y, m_nWLevel, m_nWWidth);
	UniTrace(strLog);

	void* pData = NULL;
	int nImageWidth = 0, nImageHeight = 0, nLength = 0, rcode = 0;

	nImageWidth = m_pDcmImageTmp->getWidth();
	nImageHeight = m_pDcmImageTmp->getHeight();
	//TRACE(_T("WIDTH: %05d, LEVEL: %05d\n"), m_nWWidth, m_nWLevel);
	// Allocate space for an image
	freeimage(m_pImageDes);
	GetWinDIB(m_pDcmImageTmp, m_pImageDes, nImageWidth, nImageHeight);

	if (m_bNegative) InverseImage(FALSE);
	return TRUE;
}

float	CUniImage::GetWindowLevelSpeedUpRate(int nTargetResolution, int nType)
{
	float fReturn = 1.0;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	if (m_pDcmImage != NULL)
	{
		int nWidth = 0, nHeight = 0;
		nWidth = m_pDcmImage->getWidth();
		nHeight = m_pDcmImage->getHeight();
		if (nType == 0) // width
		{
			fReturn = (float)nTargetResolution / (float)nWidth;
		}
		else
		{
			fReturn = (float)nTargetResolution / (float)nHeight;

		}
	}
	return fReturn;
}

DicomImage*	CUniImage::CreateDcmScaled(DicomImage* pDcmImage, int nTarget, int nType) // 0 = fit to width, 1 = fit to height
{
	DicomImage* pDcmScaled = NULL;
	if (pDcmImage != NULL)
	{
		int nWidth = pDcmImage->getWidth();
		int nHeight = pDcmImage->getHeight();

		float fRate = GetWindowLevelSpeedUpRate(nTarget, nType);

		nWidth *= fRate;
		nHeight *= fRate;

		if (nWidth % 2) nWidth -= 1;
		if (nHeight % 2) nHeight -= 1;

		pDcmScaled = pDcmImage->createScaledImage((const unsigned long)nWidth, (const unsigned long)nHeight, 3, TRUE);
	}
	return pDcmScaled;
}
BOOL	CUniImage::SetRecalZoomRect()
{
	m_rtClient = CRect(0, 0, 0, 0);
	return TRUE;
}

BOOL	CUniImage::SetZoomWorking(BOOL bSet)
{
	if (bSet)
	{
		m_bZoomWorking = TRUE;
		return TRUE;
	}
	else
	{
		m_bZoomWorking = FALSE;
		return FALSE;
	}
}


CRect CUniImage::CalThumbDisplayRect(CRect rtClient)
{
	CRect rtReturn(0, 0, 0, 0);
	if (m_pImageDes == NULL) return m_rtDisplay;
	if (m_pImageDes->ibuff == NULL) return m_rtDisplay;
	if (m_rtClient == rtClient)
	{
		//	return m_rtDisplay;
	}

	m_rtClient = rtClient;

	INT nWidth = m_nOriWidth, nHeight = m_nOriHeight;
	INT nLeft = 0, nTop = 0, nRight = 0, nBottom = 0, nMoveHori = 0, nMoveVert = 0;
	float fBKWidth = 0.0, fBKHeight = 0.0, fWidth = 0.0, fHeight = 0.0;


	fBKWidth = rtClient.Width();
	fBKHeight = rtClient.Height();
	if (nWidth > 0 && nHeight > 0)
	{
		if (fBKWidth / nWidth > fBKHeight / nHeight)
		{
			m_fDisplayRate = fBKHeight / nHeight;
		}
		else
		{
			m_fDisplayRate = fBKWidth / nWidth;
		}
		// Get Display Size
		if (m_fDisplayRate > 0)
		{
			fWidth = nWidth;
			fHeight = nHeight;
			m_nDisplayWidth = fWidth * m_fDisplayRate;
			m_nDisplayHeight = fHeight * m_fDisplayRate;
		}
		// Get Display Rect
		if (m_nDisplayWidth > 0 && m_nDisplayHeight > 0)
		{
			int nTemp = rtClient.Width() - m_nDisplayWidth;

			if (nTemp > 0) 	nMoveHori = nTemp / 2;
			else nMoveHori = 0;

			nTemp = rtClient.Height() - m_nDisplayHeight;
			if (nTemp > 0)  nMoveVert = nTemp / 2;
			else nMoveVert = 0;
		}
		nLeft = rtClient.left + nMoveHori;
		nTop = rtClient.top + nMoveVert;
		nRight = rtClient.left + nMoveHori + m_nDisplayWidth;
		nBottom = rtClient.top + nMoveVert + m_nDisplayHeight;

		if (nLeft < 0) nLeft = 0;
		if (nTop < 0) nTop = 0;
		if (nRight < 0) nRight = 0;
		if (nBottom < 0)nBottom = 0;

		m_rtDisplay.SetRect(nLeft, nTop, nRight, nBottom);
		rtReturn = ApplyRotate(m_rtDisplay);
		rtReturn = rtReturn;
	}
	return	rtReturn;
}

void	CUniImage::Reset(BOOL bFit)
{
	// Zoom
	m_bZoom = FALSE;
	m_fZoomRate = 1.0;
	m_ptClickZoomStart = CPoint(0, 0);
	m_fPosX = 0.0;
	m_fPosY = 0.0;
	m_nDiffX = 0.0;
	m_nDiffY = 0.0;
	m_nZDiffX = 0; // for back to rtDisplay
	m_nZDiffY = 0; // for back to rtDisplay
				   // PAN
	m_ptClickPanStart = CPoint(0, 0);

	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_fOldPanMoveX = 0;
	m_fOldPanMoveY = 0;

	m_nFitOffsetX = 0, m_nFitOffsetY = 0;
	m_bFitRotate = FALSE;

	m_rtZoomDisplay = CalDisplayRect(m_rtClient);

	if (m_bNegative) InverseImage();
	if (bFit == FALSE)
	{
		// reverse, flip, rotate, rocate c need order to back to original.
		int nCount = m_vImgHist.size();
		//for (int i = nCount - 1; i >= 0; i--)
		//{
		//	CImgHist imgHist;
		//	imgHist = m_vImgHist.at(i);
		//	int nType = imgHist.GetType();
		//	switch (nType)
		//	{
		//	case IDT_REVERSE:
		//		ReverseImage();
		//		break;
		//	case IDT_FLIP:
		//		FlipImage();
		//		break;
		//	case IDT_ROTATE:
		//		Rotate90C();
		//		break;
		//	case IDT_ROTATE_COUNTER:
		//		Rotate90();
		//		break;

		//	default:
		//		break;
		//	}
		//}
		m_vImgHist.clear();

		m_nWWidth = m_nWWidthOriginal; m_nWLevel = m_nWLevelOriginal;
		if (m_pDcmImage == NULL)
		{
			CStringA strFullPathA;
			if (m_pObjectContent != NULL)
			{
				strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
			}
			m_pDcmImage = new DicomImage(strFullPathA);
		}

		if (m_pDcmImage)
		{
			m_pDcmImage->setWindow(m_nWLevelOriginal, m_nWWidthOriginal);

			void* pData = NULL;
			int nImageWidth = 0, nImageHeight = 0, nLength = 0, rcode = 0;

			nImageWidth = m_pDcmImage->getWidth();
			nImageHeight = m_pDcmImage->getHeight();

			// Allocate space for an image
			/*
			rcode = allocimage(m_pImageDes, nImageWidth, nImageHeight, 24);

			if (rcode == NO_ERROR)
			{
			pData = m_pImageDes->ibuff;
			}
			*/
			// fail when one of width / height is odd number. nLength will be 0.
			if (m_pImageDes == NULL)
			{
				CreateImage();
			}
			else
			{
				freeimage(m_pImageDes);
			}
			GetWinDIB(m_pDcmImage, m_pImageDes, nImageWidth, nImageHeight);

			SetCrop(FALSE);

			//nLength = m_pDcmImage->createWindowsDIB(pData, nImageWidth * nImageHeight * 3, 0, 24, 1, 1);
		}
	}
}
BOOL CUniImage::ResetLight(BOOL bFit)
{
	// Zoom
	m_bZoom = FALSE;
	m_fZoomRate = 1.0;
	m_ptClickZoomStart = CPoint(0, 0);
	m_fPosX = 0.0;
	m_fPosY = 0.0;
	m_nDiffX = 0.0;
	m_nDiffY = 0.0;
	m_nZDiffX = 0; // for back to rtDisplay
	m_nZDiffY = 0; // for back to rtDisplay
				   // PAN
	m_ptClickPanStart = CPoint(0, 0);

	m_fPanMoveX = 0;
	m_fPanMoveY = 0;
	m_fOldPanMoveX = 0;
	m_fOldPanMoveY = 0;

	m_nFitOffsetX = 0, m_nFitOffsetY = 0;
	m_bFitRotate = FALSE;

	m_rtZoomDisplay = CalDisplayRect(m_rtClient);

	if (m_bNegative) InverseImage();
	if (bFit == FALSE)
	{
		// reverse, flip, rotate, rocate c need order to back to original.
		int nCount = m_vImgHist.size();
		//for (int i = nCount - 1; i >= 0; i--)
		//{
		//	CImgHist imgHist;
		//	imgHist = m_vImgHist.at(i);
		//	int nType = imgHist.GetType();
		//	switch (nType)
		//	{
		//	case IDT_REVERSE:
		//		ReverseImage();
		//		break;
		//	case IDT_FLIP:
		//		FlipImage();
		//		break;
		//	case IDT_ROTATE:
		//		Rotate90C();
		//		break;
		//	case IDT_ROTATE_COUNTER:
		//		Rotate90();
		//		break;

		//	default:
		//		break;
		//	}
		//}
		m_vImgHist.clear();

		m_nWWidth = m_nWWidthOriginal; m_nWLevel = m_nWLevelOriginal;

		SetCrop(FALSE);

		if (m_matRawTemp.rows > 0 && m_matRawTemp.cols > 0)
		{
			m_matRaw.release();
			m_matRaw = m_matRawTemp.clone();
		}	
		if(m_nOriWidth == m_matRaw.cols && m_nOriHeight == m_matRaw.rows)
			RecreateDcmData();
		else
		{
			UniTrace(L"ResetLight::Diff Size with Orighnal");

			//RecreateDcmData(m_matRaw.cols, m_matRaw.rows, m_matRaw.cols * m_matRaw.rows * 2);
			RecreateDcmData(m_matRaw.cols, m_matRaw.rows, 2);
		}
	}
	return TRUE;
}

void	CUniImage::SetImgHist(int nType)
{
	int a;//m_vImgHist.push_back(nType);
}

// rtDisplay : rect to fit screen, rtZoomDisplay : rect after zoommed
CRect	CUniImage::ApplyRotate(CRect rtDisplay)
{
	CRect rtReturn(0, 0, 0, 0);
	if (m_RotateAngle.GetAngle() == 90 || m_RotateAngle.GetAngle() == 270)
	{
		int nCenterX = 0, nCenterY = 0;
		m_ptImageCenter.x = nCenterX = rtDisplay.left + (rtDisplay.Width() / 2);
		m_ptImageCenter.y = nCenterY = rtDisplay.top + (rtDisplay.Height() / 2);
		rtReturn.left = nCenterX - (rtDisplay.Height() / 2);
		rtReturn.top = nCenterY - (rtDisplay.Width() / 2);
		rtReturn.right = nCenterX + (rtDisplay.Height() / 2);
		rtReturn.bottom = nCenterY + (rtDisplay.Width() / 2);
	}
	else
		rtReturn = rtDisplay;

	return rtReturn;
}

BOOL	CUniImage::DeleteAnnotation()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		oldpos = pos;
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_bSelect == TRUE)
			{
				m_AnnotManager.m_Annotation.RemoveAt(oldpos);
			}
		}
	}
	return TRUE;
}

CCoordinateMsg CUniImage::PackCoordinateMsg()
{
	CCoordinateMsg msg;
	msg.m_nRotateAngle = m_RotateAngle.GetAngle();
	msg.m_nZoomDiffX = m_nDiffX; // for point zoom
	msg.m_nZoomDiffY = m_nDiffY; // for point zoom
	msg.m_fDisplayRate = m_fDisplayRate;
	msg.m_fZoomRate = m_fZoomRate;
	msg.m_bFlip = m_bFlip;
	msg.m_bReverse = m_bReverse;
	msg.m_fPanMoveX = m_fPanMoveX;
	msg.m_fPanMoveY = m_fPanMoveY;
	msg.m_nZDiffX = m_nZDiffX; // for back to rtDisplay
	msg.m_nZDiffY = m_nZDiffY; // for back to rtDisplay
	msg.m_bFitRotate = m_bFitRotate;
	msg.m_nFitOffsetX = m_nFitOffsetX;
	msg.m_nFitOffsetY = m_nFitOffsetY;
	//msg.m_ptImageCenter = m_ptImageCenter;
	if (m_fZoomRate != 1.0)
	{
		msg.m_ptImageCenter.x = m_rtZoomDisplay.left + (m_rtZoomDisplay.Width() / 2);
		msg.m_ptImageCenter.y = m_rtZoomDisplay.top + (m_rtZoomDisplay.Height() / 2);
		msg.m_ptImageCenter.x += (m_fPanMoveX * m_fZoomRate);
		msg.m_ptImageCenter.y += (m_fPanMoveY * m_fZoomRate);
		msg.m_rtDisplay = m_rtZoomDisplay;
	}
	else
	{
		msg.m_ptImageCenter.x = m_rtDisplay.left + (m_rtDisplay.Width() / 2);
		msg.m_ptImageCenter.y = m_rtDisplay.top + (m_rtDisplay.Height() / 2);
		msg.m_ptImageCenter.x += (m_fPanMoveX * m_fZoomRate);
		msg.m_ptImageCenter.y += (m_fPanMoveY * m_fZoomRate);
		msg.m_rtDisplay = m_rtDisplay;
	}
	m_ptImageCenter = msg.m_ptImageCenter;
	msg.m_fPixelSpacingX = m_fPixelSpacingX;
	msg.m_fPixelSpacingY = m_fPixelSpacingY;
	msg.m_rtClient = m_rtClient;

	msg.m_nWindowWidth = m_nWWidth;
	msg.m_nWindowLevel = m_nWLevel;
	msg.m_pUniImage = (void*) this;
	msg.m_ptDisplay.x = m_rtDisplay.left;
	msg.m_ptDisplay.y = m_rtDisplay.top;
	return msg;
}

CPoint CUniImage::RewindCoordinate(CPoint ptPoint, BOOL bRotateReverseFilp)
{
	CPoint ptReturn(0, 0);
	float fReturnX = 0.0, fReturnY = 0.0;
	ptReturn = ptPoint;
	CPoint ptImgCenter = m_ptImageCenter;


	if (bRotateReverseFilp)
	{
		// rotate
		if (m_RotateAngle.GetAngle() > 0)
		{
			ptReturn = RotatePoint(ptReturn, ptImgCenter, (float)m_RotateAngle.GetAngle() * (-1));
		}
		if (m_bReverse)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Flip(ptReturn, m_ptImageCenter);
			//	else
			ptReturn = Reverse(ptReturn, ptImgCenter);
		}
		if (m_bFlip)
		{
			//	if (m_nRotateAngle == 90 || m_nRotateAngle == 270)
			//		ptReturn = Reverse(ptReturn, m_ptImageCenter);
			//	else
			ptReturn = Flip(ptReturn, ptImgCenter);
		}
	}

	fReturnX = ptReturn.x;
	fReturnY = ptReturn.y;

	fReturnX -= (m_fPanMoveX * m_fZoomRate);
	fReturnY -= (m_fPanMoveY * m_fZoomRate);

	fReturnX += m_nDiffX;
	fReturnY += m_nDiffY;

	fReturnX -= m_nZDiffX;
	fReturnY -= m_nZDiffY;

	// zoom : current to fit to screen
	fReturnX /= m_fZoomRate;
	fReturnY /= m_fZoomRate;

	// zoom : fit screen to image
	fReturnX /= m_fDisplayRate;
	fReturnY /= m_fDisplayRate;

	ptReturn.x = fReturnX;
	ptReturn.y = fReturnY;

	return ptReturn;
}

CPoint	CUniImage::RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle)
{
	CPoint ptRotate(0, 0);

	fAngle = fAngle * PI / 180;
	double s = sin(fAngle);
	double c = cos(fAngle);

	// translate point back to origin:
	//ptTarget.x -= ptCenter.x;
	//ptTarget.y -= ptCenter.y;

	// rotate point
	double xnew = (double)ptTarget.x * c - (double)ptTarget.y * s;
	double ynew = (double)ptTarget.x * s + (double)ptTarget.y * c;

	// translate point back:
//	ptTarget.x = round(xnew + ptCenter.x);
//	ptTarget.y = round(ynew + ptCenter.y);

	return ptRotate = ptTarget;
}

CPoint CUniImage::Flip(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = point.x;
	ptReturn.y = center.y + (center.y - point.y);
	return ptReturn;
}

CPoint CUniImage::Reverse(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = center.x + (center.x - point.x);
	ptReturn.y = point.y;
	return ptReturn;
}

CRoiInfoMsg CUniImage::CalRoiEllipse(CPoint ptStart, CPoint ptEnd, BOOL bReal)
{
	CRoiInfoMsg msgReturn;
	// image already rotated.
	CDcmElement dcmEleRescaleIntercept, dcmEleRescaleSlope;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	// normalize pointer as left top to right bottom;
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	CPoint lt(0, 0), rb(0, 0);
	if (bReal == TRUE)
	{
		lt = ptStart;
		rb = ptEnd;
	}
	else
	{
		lt = RewindCoordinate(ptStart, TRUE);
		rb = RewindCoordinate(ptEnd, TRUE);
	}

	if (lt != rb)
	{
		NormalizePointer(&lt, &rb);


		// get the image matched point as 0, 0 base.
		CPoint ptDiff(0, 0);
		CRect  rtImage;

		//int nImageHeight = m_pImageDes->endy;

		if (m_bZoom) { rtImage = m_rtZoomDisplay; }
		else { rtImage = m_rtDisplay; }

		rtImage = ApplyRotate(rtImage);
		rtImage = ApplyPan(rtImage);

		CPoint pt1, pt2;

		pt1.x = rtImage.left; 		pt1.y = rtImage.top;
		pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

		m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
		m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

		pt1 = RewindCoordinate(pt1, TRUE);
		pt2 = RewindCoordinate(pt2, TRUE);

		NormalizePointer(&pt1, &pt2);

		ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
		lt -= ptDiff;		rb -= ptDiff;

		// 1. make dcm image copy or new dicom image from file.
		DicomImage* pDicom = NULL;
		const void* pData = NULL;

		EP_Interpretation epInterp = m_pDcmImage->getPhotometricInterpretation();

		if (epInterp == EPI_Monochrome1 || epInterp == EPI_Monochrome2)
		{
			pDicom = m_pDcmImage->createDicomImage();

			if (m_RotateAngle.GetAngle() > 0)
			{
				int nRotate = 360 - m_RotateAngle.GetAngle();
				pDicom->rotateImage(nRotate);
			}
			if (m_bFlip)
			{
				pDicom->flipImage(0, 1);
			}
			if (m_bReverse)
			{
				pDicom->flipImage(1, 0);
			}
		}
		else
		{
			msgReturn.m_nTotalPixelNo = 0;
			return msgReturn;
		}

		if (m_nFrameCount == 1)
		{
			msgReturn = CalROI(pDicom, R_ELLIPSE, &lt, &rb, 0);

			if (pDicom != NULL) delete pDicom;

			return msgReturn;
		}
		else // multiframe
		{
			msgReturn.m_nTotalPixelNo = 0;
			if (pDicom != NULL) delete pDicom;
			return msgReturn;
		}
	}
	else
	{
		if (m_nFrameCount == 1)
		{
			return msgReturn;
		}
	}
}

CRoiInfoMsg CUniImage::CalRoiRectangle(CPoint ptStart, CPoint ptEnd, BOOL bReal)
{
	CRoiInfoMsg msgReturn;
	// image already rotated.
	CDcmElement dcmEleRescaleIntercept, dcmEleRescaleSlope;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}
	// normalize pointer as left top to right bottom;
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	CPoint lt(0, 0), rb(0, 0);
	if (bReal == TRUE)
	{
		lt = ptStart;
		rb = ptEnd;
	}
	else
	{
		lt = RewindCoordinate(ptStart, TRUE);
		rb = RewindCoordinate(ptEnd, TRUE);
	}
	NormalizePointer(&lt, &rb);

	// get the image matched point as 0, 0 base.
	CPoint ptDiff(0, 0);
	CRect  rtImage;

	//int nImageHeight = m_pImageDes->endy;

	if (m_bZoom) { rtImage = m_rtZoomDisplay; }
	else { rtImage = m_rtDisplay; }

	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	CPoint pt1, pt2;

	pt1.x = rtImage.left; 		pt1.y = rtImage.top;
	pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

	m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
	m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

	pt1 = RewindCoordinate(pt1, TRUE);
	pt2 = RewindCoordinate(pt2, TRUE);

	NormalizePointer(&pt1, &pt2);

	ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
	lt -= ptDiff;		rb -= ptDiff;

	// 1. make dcm image copy or new dicom image from file.
	DicomImage* pDicom = NULL;
	const void* pData = NULL;

	EP_Interpretation epInterp = m_pDcmImage->getPhotometricInterpretation();

	if (epInterp == EPI_Monochrome1 || epInterp == EPI_Monochrome2)
	{
		pDicom = m_pDcmImage->createDicomImage();

		if (m_RotateAngle.GetAngle() > 0)
		{
			int nRotate = 360 - m_RotateAngle.GetAngle();
			pDicom->rotateImage(nRotate);
		}
		if (m_bFlip)
		{
			pDicom->flipImage(0, 1);
		}
		if (m_bReverse)
		{
			pDicom->flipImage(1, 0);
		}
	}
	else
	{
		msgReturn.m_nTotalPixelNo = 0;
		return msgReturn;
	}

	if (m_nFrameCount == 1)
	{
		msgReturn = CalROI(pDicom, R_RECTANGLE, &lt, &rb, 0);

		if (pDicom != NULL) delete pDicom;

		return msgReturn;
	}
	else // multiframe
	{
		msgReturn.m_nTotalPixelNo = 0;
		if (pDicom != NULL) delete pDicom;
		return msgReturn;
	}
}

CRoiInfoMsg CUniImage::CalRoiFree(LPPOINT ptPolygon, int nPolyIndex, BOOL bReal)
{

	CRoiInfoMsg msgReturn;
	// image already rotated.
	CDcmElement dcmEleRescaleIntercept, dcmEleRescaleSlope;

	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	// normalize pointer as left top to right bottom;
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	CPoint lt(0, 0), rb(0, 0);

	//lt = RewindCoordinate(ptStart, TRUE);
	//rb = RewindCoordinate(ptEnd, TRUE);
	if (bReal == TRUE)
	{
		for (int s = 0; s < nPolyIndex; s++)
		{
			ptPolygon[s] = ptPolygon[s];
		}
	}
	else
	{
		for (int s = 0; s < nPolyIndex; s++)
		{
			// TRACE(_T("Polygon In: %d, %d\n"), ptPolygon[s].x, ptPolygon[s].y);
			ptPolygon[s] = RewindCoordinate(ptPolygon[s], TRUE);
			// TRACE(_T("Polygon Rewinded: %d, %d\n"), ptPolygon[s].x, ptPolygon[s].y);
		}
	}

	//NormalizePointer(&lt, &rb);
	// get the image matched point as 0, 0 base.
	CPoint ptDiff(0, 0);
	CRect  rtImage;

	int nImageHeight = m_pImageDes->endy;

	if (m_bZoom) { rtImage = m_rtZoomDisplay; }
	else { rtImage = m_rtDisplay; }

	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	CPoint pt1, pt2;

	pt1.x = rtImage.left; 		pt1.y = rtImage.top;
	pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

	m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
	m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

	pt1 = RewindCoordinate(pt1, TRUE);
	pt2 = RewindCoordinate(pt2, TRUE);

	NormalizePointer(&pt1, &pt2);

	ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
	//	lt -= ptDiff;		rb -= ptDiff;

	for (int s = 0; s < nPolyIndex; s++)
	{
		CPoint ptTemp = ptPolygon[s];
		ptTemp -= ptDiff;
		ptPolygon[s] = ptTemp;
		TRACE(_T("Polygon: %d, %d\n"), ptTemp.x, ptTemp.y);
	}

	// 1. make dcm image copy or new dicom image from file.
	DicomImage* pDicom = NULL;
	const void* pData = NULL;

	EP_Interpretation epInterp = m_pDcmImage->getPhotometricInterpretation();

	if (epInterp == EPI_Monochrome1 || epInterp == EPI_Monochrome2)
	{
		pDicom = m_pDcmImage->createDicomImage();

		if (m_RotateAngle.GetAngle() > 0)
		{
			int nRotate = 360 - m_RotateAngle.GetAngle();
			pDicom->rotateImage(nRotate);
		}
		if (m_bFlip)
		{
			pDicom->flipImage(0, 1);
		}
		if (m_bReverse)
		{
			pDicom->flipImage(1, 0);
		}
	}
	else
	{
		msgReturn.m_nTotalPixelNo = 0;
		return msgReturn;
	}

	if (m_nFrameCount == 1)
	{
		msgReturn = CalROI(pDicom, R_FREE, NULL, NULL, nPolyIndex, ptPolygon);

		if (pDicom != NULL) delete pDicom;

		return msgReturn;
	}
	else // multiframe
	{
		msgReturn.m_nTotalPixelNo = 0;
		if (pDicom != NULL) delete pDicom;
		return msgReturn;
	}
}


BOOL	CUniImage::SetObjectContent(CObjectContent* pObjectContent)
{
	if (pObjectContent != NULL)
	{
		m_pObjectContent = pObjectContent;
		return TRUE;
	}
	return FALSE;
}


BOOL	CUniImage::NormalizePointer(CPoint* pt1, CPoint* pt2)
{
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;

	x1 = pt1->x;
	x2 = pt2->x;
	y1 = pt1->y;
	y2 = pt2->y;

	if (x1 < x2)
	{
		pt1->x = x1;
		pt2->x = x2;
	}
	else
	{
		pt1->x = x2;
		pt2->x = x1;
	}

	if (y1 < y2)
	{
		pt1->y = y1;
		pt2->y = y2;
	}
	else
	{
		pt1->y = y2;
		pt2->y = y1;
	}
	return TRUE;
}

CRoiInfoMsg CUniImage::CalROI(DicomImage* pDicom, int nRoiType, CPoint* pt1, CPoint* pt2, int nPolyIndex, LPPOINT pt3)
{
	CRoiInfoMsg msgReturn;
	// Check internal data type and get pointer.
	Uint8*  pDataUint8 = NULL;		Sint8*  pDataSint8 = NULL;
	Uint16* pDataUint16 = NULL;		Sint16* pDataSint16 = NULL;
	Uint32* pDataUint32 = NULL;		Sint32* pDataSint32 = NULL;

	Sint16 sData = 0;
	Uint16 uData = 0;
	int nEP_Representation = (pDicom->getInterData())->getRepresentation();

	switch (nEP_Representation)
	{
	case EPR_Uint8:
		pDataUint8 = (Uint8*)(pDicom->getInterData())->getData();
		break;
	case EPR_Sint8:
		pDataSint8 = (Sint8*)(pDicom->getInterData())->getData();
		break;
	case EPR_Uint16:
		pDataUint16 = (Uint16*)(pDicom->getInterData())->getData();
		//pDicom->setMinMaxWindow();
		//pDataSint16 = (Sint16*)(pDicom->getOutputData());
		break;
	case EPR_Sint16:
		pDataSint16 = (Sint16*)(pDicom->getInterData())->getData();
		//pDicom->setMinMaxWindow();
		//pDataSint16 = (Sint16*)(pDicom->getOutputData());
		break;
	case EPR_Uint32:
		pDataUint32 = (Uint32*)(pDicom->getInterData())->getData();
		break;
	case EPR_Sint32:
		pDataSint32 = (Sint32*)(pDicom->getInterData())->getData();
		break;
	}

	int nSize = pDicom->getOutputDataSize();
	int nWidth = pDicom->getWidth();
	int nHeight = pDicom->getHeight();
	int nBitDepth = pDicom->getDepth();

	// 3. make region.
	CRgn rgnSelect;
	if (nRoiType == R_RECTANGLE)
		rgnSelect.CreateRectRgn(pt1->x, pt1->y, pt2->x, pt2->y);
	else if (nRoiType == R_ELLIPSE)
		rgnSelect.CreateEllipticRgn(pt1->x, pt1->y, pt2->x, pt2->y);
	else if (nRoiType == R_FREE)
	{
		if (nPolyIndex < 5)
		{
			return msgReturn;
		}
		else
		{
			rgnSelect.CreatePolygonRgn(pt3, nPolyIndex, ALTERNATE);
		}
	}

	//CFile file(_T("E:\\phoenix_split2.raw"), CFile::modeCreate | CFile::modeWrite);

	WORD* pWord = NULL;
	WORD  wValue = 0, wTemp = 4096;

	int nValue = 0, nMax = 0, nMin = 32767, nIndex = 0, nValue2 = 0, nMask = 0;
	__int64 nSum = 0;
	vector<int> vRgnSelected;

	nMask = (1 << (m_pObjectContent->m_nBitStored)) - 1;

	if (nBitDepth > 8 && nBitDepth < 17) // 2byte data
	{
		for (int i = 0; i < nHeight; i++)
		{
			for (int j = 0; j < nWidth; j++)
			{
				switch (nEP_Representation)
				{
				case EPR_Uint8:
					nValue = *(pDataUint8 + ((i*nWidth) + j));
					break;
				case EPR_Sint8:
					nValue = *(pDataSint8 + ((i*nWidth) + j));
					break;
				case EPR_Uint16:
					nValue = *(pDataUint16 + ((i*nWidth) + j));
					//wValue = *(pDataUint16 + ((i*nWidth) + j));
					break;
				case EPR_Sint16:
					nValue = *(pDataSint16 + ((i*nWidth) + j));
					//wValue = *(pDataSint16 + ((i*nWidth) + j));
					break;
				case EPR_Uint32:
					nValue = *(pDataUint32 + ((i*nWidth) + j));
					break;
				case EPR_Sint32:
					nValue = *(pDataSint32 + ((i*nWidth) + j));
					break;
				}
				//TRACE(_T("Image Value : %d\n"), nValue);

				CPoint pt(j, i);
				if (rgnSelect.PtInRegion(pt) == TRUE)
				{
					//nValue = nValue & nMask;
					//nValue = (nValue * fRescaleSlope) + fRescaleIntercept;
					nSum += nValue;
					nIndex++; // Pixel No
					if (nMax < nValue) nMax = nValue; // Set Max
					if (nMin > nValue) nMin = nValue; // Set Min
					vRgnSelected.push_back(nValue);
					//TRACE(_T("Image Value : %d, %d\n"), nValue, uData);
					//file.Write(&wTemp, sizeof(wTemp));
				}
				else {
					//file.Write(&wValue, sizeof(wValue));
					//file.Write(&wValue, sizeof(wValue));
				}
			}
		}
	}

	//file.Close();
	if (nSum != 0 && nIndex != 0)
	{
		msgReturn.m_fAve = (float)nSum / (float)nIndex;
		msgReturn.m_fStd = 0;
		msgReturn.m_nMaxVal = nMax;
		msgReturn.m_nMinVal = nMin;
		msgReturn.m_nTotalPixelNo = nIndex;
		msgReturn.m_nSumVal = nSum;
		// std deviation
		double variance = 0;
		double stdDev = 0;
		__int64 powResult = 0;
		int nRgnNo = vRgnSelected.size();
		for (int k = 0; k < nRgnNo; k++)
		{
			powResult += pow((double)vRgnSelected[k] - msgReturn.m_fAve, (double)2);
		}
		variance = powResult / nRgnNo;
		stdDev = sqrt(variance);
		//TRACE(_T("Pow: %lf, Sigma: %lf, StdDev: %lf \n"), powResult, variance, stdDev);
		msgReturn.m_fStd = stdDev;
	}
	rgnSelect.DeleteObject();
	return msgReturn;
}

CString CUniImage::GetPixelData(CPoint pt, BOOL nType)
{
	CString strPixelData;
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		if (m_pObjectContent != NULL)
		{
			strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
			m_pDcmImage = new DicomImage(strFullPathA);
		}
		else
			return L"";		
	}

	if (nType = TRUE) // L button up: finish function.
	{
		if (m_pDcmImagePixel != NULL)
		{
			delete m_pDcmImagePixel;
			m_pDcmImagePixel = NULL;
			return strPixelData;
		}
		if (m_pImageDesTmp != NULL)
			freeimage(m_pImageDesTmp);
	}
	// START - To get real point - pt from orign (0, 0)
	pt = RewindCoordinate(pt, TRUE);

	// get the image matched point as 0, 0 base.
	CPoint ptDiff(0, 0);
	CRect  rtImage;

	int nImageHeight = m_pImageDes->endy;

	if (m_bZoom) { rtImage = m_rtZoomDisplay; }
	else { rtImage = m_rtDisplay; }

	// rotate and pan is done after zoom with other functions.
	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	CPoint pt1, pt2;

	pt1.x = rtImage.left; 		pt1.y = rtImage.top;
	pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

	// setting image center to rewind.
	m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
	m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

	pt1 = RewindCoordinate(pt1, TRUE);
	pt2 = RewindCoordinate(pt2, TRUE);

	NormalizePointer(&pt1, &pt2);
	// zoom display is shifted from orign (0, 0)
	ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
	pt -= ptDiff;
	// END - To get real point - pt from orign (0, 0)

	if (m_pDcmImagePixel == NULL)
	{
		m_pDcmImagePixel = m_pDcmImage->createDicomImage();

		if (m_RotateAngle.GetAngle() > 0)
		{
			int nRotate = 360 - m_RotateAngle.GetAngle();
			m_pDcmImagePixel->rotateImage(nRotate);
		}
		if (m_bFlip)
		{
			m_pDcmImagePixel->flipImage(0, 1);
		}
		if (m_bReverse)
		{
			m_pDcmImagePixel->flipImage(1, 0);
		}
	}

	// 1. make dcm image copy or new dicom image from file.
	DicomImage* pDicom = NULL;
	const void* pData = NULL;

	EP_Interpretation epInterp = m_pDcmImage->getPhotometricInterpretation();
	switch (epInterp)
	{
	case EPI_Monochrome1:
	case EPI_Monochrome2:
		if (m_nFrameCount == 1)
		{
			strPixelData = ExtractPointData(m_pDcmImagePixel, &pt);
			return strPixelData;
		}
		else
		{
			// MultiFrame 
			strPixelData = ExtractPointDataColor(m_pDcmImagePixel, &pt);
		}
		break;
	case EPI_RGB:
	case EPI_YBR_Full:
	case EPI_YBR_Full_422:
	case EPI_YBR_Partial_422:
		strPixelData = ExtractPointDataColor(m_pDcmImagePixel, &pt);
		break;
	default:
		strPixelData = _T("Wrong Image to display raw data");
	}
	return strPixelData;
}

CString CUniImage::ExtractPointData(DicomImage* pDicom, CPoint* pt)
{
	CString strReturn;
	// Check internal data type and get pointer.
	Uint8*  pDataUint8 = NULL;		Sint8*  pDataSint8 = NULL;
	Uint16* pDataUint16 = NULL;		Sint16* pDataSint16 = NULL;
	Uint32* pDataUint32 = NULL;		Sint32* pDataSint32 = NULL;

	Sint16 sData = 0;
	Uint16 uData = 0;
	if (pDicom != NULL)
	{
		int nEP_Representation = (pDicom->getInterData())->getRepresentation();

		switch (nEP_Representation)
		{
		case EPR_Uint8:
			pDataUint8 = (Uint8*)(pDicom->getInterData())->getData();
			break;
		case EPR_Sint8:
			pDataSint8 = (Sint8*)(pDicom->getInterData())->getData();
			break;
		case EPR_Uint16:
			pDataUint16 = (Uint16*)(pDicom->getInterData())->getData();
			//pDicom->setMinMaxWindow();
			//pDataSint16 = (Sint16*)(pDicom->getOutputData());
			break;
		case EPR_Sint16:
			pDataSint16 = (Sint16*)(pDicom->getInterData())->getData();
			//pDicom->setMinMaxWindow();
			//pDataSint16 = (Sint16*)(pDicom->getOutputData());
			break;
		case EPR_Uint32:
			pDataUint32 = (Uint32*)(pDicom->getInterData())->getData();
			break;
		case EPR_Sint32:
			pDataSint32 = (Sint32*)(pDicom->getInterData())->getData();
			break;
		}

		int nSize = pDicom->getOutputDataSize();
		int nWidth = pDicom->getWidth();
		int nHeight = pDicom->getHeight();
		int nBitDepth = pDicom->getDepth();


		//CFile file(_T("E:\\phoenix_split2.raw"), CFile::modeCreate | CFile::modeWrite);

		//	WORD* pWord = NULL;
		//	WORD  wValue = 0, wTemp = 4096;

		int nValue = 0, nValue2 = 0;// , nMask = 0;

									//nMask = (1 << (m_pObjectContent->m_nBitStored)) - 1;

		if (nBitDepth > 8 && nBitDepth < 17) // 2byte data
		{
			if (pt->x > 0 && pt->x < nWidth && pt->y >0 && pt->y < nHeight)
			{
				switch (nEP_Representation)
				{
				case EPR_Uint8:
					nValue = *(pDataUint8 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					break;
				case EPR_Sint8:
					nValue = *(pDataSint8 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					break;
				case EPR_Uint16:
					nValue = *(pDataUint16 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					//wValue = *(pDataUint16 + ((i*nWidth) + j));
					break;
				case EPR_Sint16:
					nValue = *(pDataSint16 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					//wValue = *(pDataSint16 + ((i*nWidth) + j));
					break;
				case EPR_Uint32:
					nValue = *(pDataUint32 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					break;
				case EPR_Sint32:
					nValue = *(pDataSint32 + ((pt->y*nWidth) + pt->x));
					strReturn.Format(_T("%d"), nValue);
					break;
				}
			}
		}
	}

	return strReturn;
}

CString CUniImage::ExtractPointDataColor(DicomImage* pDicom, CPoint* pt)
{
	CString strReturn;
	if (m_pImageDesTmp != NULL)
	{
		freeimage(m_pImageDesTmp);
	}
	else
	{
		CreateImageTmp();
	}
	if (pDicom != NULL)
	{
		void* pData = NULL;
		int rcode = 0, nWidth = 0, nHeight = 0, nLength = 0;
		nWidth = pDicom->getWidth();
		nHeight = pDicom->getHeight();
		/*
		rcode = allocimage(m_pImageDesTmp, nWidth, nHeight, 24);

		if (rcode == NO_ERROR)
		{
		pData = m_pImageDesTmp->ibuff;
		}
		pDicom->createWindowsDIB(pData, pDicom->getWidth() * pDicom->getHeight() * 3, m_nCurrentFrame, 24, 1, 1);
		*/
		nLength = GetWinDIB(pDicom, m_pImageDesTmp, nWidth, nHeight, m_nCurrentFrame);
		if (nLength > 0)
		{
			pData = m_pImageDesTmp->ibuff;
		}
		int nSize = pDicom->getOutputDataSize();
		int nBitDepth = pDicom->getDepth();

		int nValue = 0, nValue2 = 0;// , nMask = 0;

		unsigned char* pStart = (unsigned char*)pData;

		pt->y = nHeight - pt->y; // upside down because of bitmap data stroe

		DWORD dwValue1 = 0, dwValue2 = 0, dwValue3 = 0, dwValue = 0;
		unsigned char byte1 = 0, byte2 = 0, byte3 = 0;
		if (pt->x > 0 && pt->x < nWidth && pt->y >0 && pt->y < nHeight)
		{
			byte1 = *(pStart + ((pt->y*nWidth * 3) + (pt->x * 3)));		// B
			byte2 = *(pStart + ((pt->y*nWidth * 3) + (pt->x * 3) + 1)); // G
			byte3 = *(pStart + ((pt->y*nWidth * 3) + (pt->x * 3) + 2)); // R

			dwValue1 = byte1;
			dwValue1 = dwValue1 << 8;
			dwValue2 = byte2;
			dwValue2 = dwValue2 << 16;
			dwValue3 = byte3;

			dwValue = dwValue1 | dwValue2 | dwValue3;
		}

		//int R = 0, G = 0, B = 0;
		//R = GetRValue(dwValue);
		//G = GetGValue(dwValue);
		//B = GetBValue(dwValue);
		strReturn.Format(_T("RGB (%d, %d, %d)"), byte3, byte2, byte1);
	}

	return strReturn;
}
CUniImage* CUniImage::GetScaledCopy(float fScale)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	CUniImage* pUniImage = new CUniImage;
	pUniImage->m_bSelected = m_bSelected;
	pUniImage->m_fDisplayRate = m_fDisplayRate;
	pUniImage->m_nDisplayHeight = m_nDisplayHeight;
	pUniImage->m_nDisplayWidth = m_nDisplayWidth;
	pUniImage->m_rtClient = m_rtClient;
	pUniImage->m_rtDisplay = m_rtDisplay;
	pUniImage->m_rtZoomDisplay = m_rtZoomDisplay;
	pUniImage->m_bZoom = m_bZoom;
	pUniImage->m_bZoomWorking = m_bZoomWorking; // for pan.
	pUniImage->m_fZoomRate = m_fZoomRate;
	pUniImage->m_fOldZoomRate = m_fOldZoomRate;
	pUniImage->m_nZDiffX = m_nZDiffX;
	pUniImage->m_nZDiffY = m_nZDiffY;
	pUniImage->m_fPosX = m_fPosX;
	pUniImage->m_fPosY = m_fPosY;
	pUniImage->m_nDiffX = m_nDiffX;
	pUniImage->m_nDiffY = m_nDiffY;

	pUniImage->m_ptClickPanStart = m_ptClickPanStart;
	pUniImage->m_ptPanMove = m_ptPanMove;
	pUniImage->m_ptOldPanMove = m_ptOldPanMove;
	pUniImage->m_fPanMoveX = m_fPanMoveX;
	pUniImage->m_fPanMoveY = m_fPanMoveY;
	pUniImage->m_fOldPanMoveX = m_fOldPanMoveX;
	pUniImage->m_fOldPanMoveY = m_fOldPanMoveY;

	pUniImage->m_rtOldDisplay = m_rtOldDisplay;
	pUniImage->m_rtOldClient = m_rtOldClient;
	pUniImage->m_ptOldClickZoomStart = m_ptOldClickZoomStart;
	pUniImage->m_bFlip = m_bFlip;
	pUniImage->m_bReverse = m_bReverse;
	pUniImage->m_bNegative = m_bNegative;
	if (m_pDcmImage != NULL)
	{
		pUniImage->m_pDcmImage = CreateDcmScaled(m_pDcmImage, fScale);
	}
	if (m_pDcmImageTmp != NULL)
	{
		pUniImage->m_pDcmImageTmp = CreateDcmScaled(m_pDcmImageTmp, fScale);
	}
	if (m_pDcmImagePixel != NULL)
	{
		pUniImage->m_pDcmImagePixel = CreateDcmScaled(m_pDcmImagePixel, fScale);
	}
	pUniImage->m_ptWindowLevel = m_ptWindowLevel;
	pUniImage->m_nWWidth = m_nWWidth;
	pUniImage->m_nWLevel = m_nWLevel;

	pUniImage->m_bPan = m_bPan;

	pUniImage->m_nWWidthOriginal = m_nWWidthOriginal;
	pUniImage->m_nWLevelOriginal = m_nWLevelOriginal;
	pUniImage->m_fVariationX = m_fVariationX;
	pUniImage->m_fVariationY = m_fVariationY;

	pUniImage->m_nOriWidth = m_nOriWidth;
	pUniImage->m_nOriHeight = m_nOriHeight;

	pUniImage->m_fPixelSpacingX = m_fPixelSpacingX;
	pUniImage->m_fPixelSpacingY = m_fPixelSpacingY;
	pUniImage->m_fOldDisplayRate = m_fOldDisplayRate;

	pUniImage->m_nFrameCount = m_nFrameCount;
	pUniImage->m_nCurrentFrame = m_nCurrentFrame;

	pUniImage->m_pObjectContent = NULL;
	pUniImage->m_pImageDesMag = NULL;
	pUniImage->m_pImageDesTmp = NULL;

	if (m_pImageDes != NULL)
	{
		pUniImage->CreateImage();

		imgdes* pImgDes = pUniImage->GetImageDes();
		void* pData = NULL;
		int nWidth = 0, nHeight = 0, nLength = 0;
		nWidth = pUniImage->m_pDcmImage->getWidth();
		nHeight = pUniImage->m_pDcmImage->getHeight();
		pUniImage->m_nOriWidth = nWidth;
		pUniImage->m_nOriHeight = nHeight;
		// Allocate space for an image
		int rcode;

		GetWinDIB(pUniImage->m_pDcmImage, pImgDes, nWidth, nHeight);
		/*
		rcode = allocimage(pImgDes, nWidth, nHeight, 24);

		if (rcode == NO_ERROR)
		{
		pData = pImgDes->ibuff;
		}

		nLength = pUniImage->m_pDcmImage->createWindowsDIB(pData, nWidth * nHeight * 3, 0, 24, 1, 1);
		*/
		int a = 0;
	}
	return pUniImage;
}

DicomImage*	CUniImage::CreateDcmScaled(DicomImage* pDcmImage, float fRate)
{
	DicomImage* pDcmScaled = NULL;
	if (pDcmImage != NULL)
	{
		int nWidth = pDcmImage->getWidth();
		int nHeight = pDcmImage->getHeight();

		nWidth *= fRate;
		nHeight *= fRate;

		if (nWidth % 2) nWidth -= 1;
		if (nHeight % 2) nHeight -= 1;

		pDcmScaled = pDcmImage->createScaledImage((const unsigned long)nWidth, (const unsigned long)nHeight, 3, TRUE);
	}
	return pDcmScaled;
}

BOOL	CUniImage::GetImagePositionNOrientation()
{
	if (m_pObjectContent != NULL)
	{
		if (m_pObjectContent->m_strImageOrientation.GetLength() > 0 && m_pObjectContent->m_strImagePosition.GetLength() > 0)
		{
			CString strPos, strOri, strTemp1, strTemp2;
			strPos = m_pObjectContent->m_strImagePosition + _T('\\');
			strOri = m_pObjectContent->m_strImageOrientation + _T('\\');

			int nOrder = 0, nCount = 0;
			do {
				nOrder = strPos.Find('\\', 0);
				if (nOrder != -1)
				{

					strTemp1 = strPos.Left(nOrder);
					if (nCount < 3)
						m_fImagePosition[nCount++] = _ttof(strTemp1);
					else
						break;
					strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
					strPos = strTemp2;
				}
			} while (nOrder != -1);

			strTemp1.Empty(); strTemp2.Empty();
			nOrder = 0, nCount = 0;
			do {
				nOrder = strOri.Find('\\', 0);
				if (nOrder != -1)
				{

					strTemp1 = strOri.Left(nOrder);
					if (nCount < 6)
						m_fImageOrientation[nCount++] = _ttof(strTemp1);
					else
						break;
					strTemp2 = strOri.Right(strOri.GetLength() - nOrder - 1);
					strOri = strTemp2;
				}
			} while (nOrder != -1);

			return TRUE;
		}
	}
	return FALSE;
}


BOOL	CUniImage::SetDemographicInfo()
{

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CStudy* pStudy = NULL;
	CString strPatientAge, strPatientSex;
	CADemographicInfo* pDemoInfo = (CADemographicInfo*)m_AnnotManager.m_Annotation.GetHead();
	CDemographicManager* pDemoMan = pBox->m_pDemographicManager;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	
	if (pCapWnd != NULL)
	{
		if (pCapWnd->m_pCaptureBaseWnd != NULL)
		{
			pStudy = pCapWnd->m_pCaptureBaseWnd->GetStudyOpened(this->m_pObjectContent->m_nStudyKey);
		}
	}

	if (pStudy == NULL)
	{
		//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"SetDemographicInfo() : no study pointer");
		return FALSE;
	}
	if (m_strModality.IsEmpty())
	{
		m_strModality = pStudy->m_StudyContent.m_strModality;
		if (pDemoMan->CheckDefinedModality(m_strModality) == FALSE)
		{
			m_strModality = _T("Default");
		}
		//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"no modality name");
	}

	CString strFullPath = this->m_pObjectContent->m_strFullPath + this->m_pObjectContent->m_strFilename;
	OFString value;
	CStringA str;
	DcmFileFormat fileformat;
	str = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;
	//	CString strValue;
	OFCondition ofret = fileformat.loadFile(filename);

	if (ofret.good())
	{
		CUniDcmHeader UniDcm;
		CDcmElement DcmElement;
		CDemographicElement DemoElement;
		POSITION pos = pDemoMan->GetFirstPosition();
		while (pos)
		{
			CDemographicElement* pDemoEle = pDemoMan->GetNextDemographic(pos);
			DemoElement = (*pDemoEle);
			long nTag = DemoElement.GetTag();
			if (DemoElement.m_strModality == m_strModality)
			{
				if (nTag == UNI_DCM_PATIENTS_NAME)
				{
					CString strName;
					strName = pStudy->m_StudyContent.m_strPatientName + _T(" ") + pStudy->m_StudyContent.m_strPatientAge + _T(" ") + pStudy->m_StudyContent.m_strPatientSex;
					DemoElement.SetValue(strName);
					//	strValue.Format(L"UNI_DCM_PATIENTS_NAME: %s", DemoElement.GetValue());
					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
				}
				else if (nTag == UNI_DCM_PATIENT_ID)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientID);

					//	strValue.Format(L"UNI_DCM_PATIENT_ID: %s", DemoElement.GetValue());
					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
				}
				else if (nTag == UNI_DCM_STUDY_DATE)
				{

					if (pStudy->m_StudyContent.m_strStudyDttm.GetLength() > 0)
					{
						DemoElement.SetValue(pStudy->m_StudyContent.m_strStudyDttm);
					}
					/*
					CString strTemp;
					UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_STUDY_DATE, &DcmElement);// Dicom
					strTemp.Format(L"%d.%d.%d", DcmElement.strValue.Left(4), DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
					DemoElement.SetValue(DcmElement.strValue);
					*/
				}
				else if (nTag == UNI_DCM_CONTENT_TIME)
				{
					/*
					if (this->m_pObjectContent->m_strImageDttm.GetLength() > 0)
					{
					DemoElement.SetValue(this->m_pObjectContent->m_strImageDttm);
					}
					*/
					/*
					CString strTemp;
					UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_CONTENT_TIME, &DcmElement);// Dicom
					strTemp.Format(L"%d:%d:%d", DcmElement.strValue.Left(2), DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
					DemoElement.SetValue(DcmElement.strValue);
					*/
				}
				else if (nTag == UNI_DCM_PATIENTS_AGE)
				{
					// block because to add to next of patient name
					// strPatientAge = pStudy->m_StudyContent.m_strPatientAge;
					// DemoElement.SetValue();
				}
				else if (nTag == UNI_DCM_PATIENTS_SEX)
				{
					// block because to add to next of patient name
					// strPatientSex = pStudy->m_StudyContent.m_strPatientSex;
					// DemoElement.SetValue();
				}
				else if (nTag == UNI_DCM_PATIENTS_BIRTH_DATE)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientBirthDate);
				}
				else if (nTag == UNI_DCM_INSTITUTION_NAME)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strInstitution);
				}
				//else if (nTag == UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW)
				/*else if (nTag == DCM_PercentPhaseFieldOfView.getGroup() << 16 & DCM_PercentPhaseFieldOfView.getElement())
				{
					UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);
					float fFovRate = _tstof(DcmElement.strValue.GetBuffer(0));
					int nFovX = (float)this->m_fPixelSpacingX * (float)fFovRate * (float)this->m_nOriWidth / 100;
					int nFovY = (float)this->m_fPixelSpacingY * (float)fFovRate * (float)this->m_nOriHeight / 100;
					if (nFovX > 0 && nFovY > 0)
					{
						DcmElement.strValue.Format(L"%dmm x %dmm", nFovX, nFovY);
						DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
					}
					DemoElement.SetValue(DcmElement.strValue);
				}*/
				//else if (pDemoEle->m_nTag == UNI_DCM_MANUFACTURER)
				//else if (pDemoEle->m_nTag == UNI_DCM_SERIES_NUMBER)
				//else if (pDemoEle->m_nTag == UNI_DCM_INSTANCE_NUMBER)
				else
				{
					if (nTag != 0)
					{
						UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);// Dicom
																							 //TRACE(L"Set Demographic : %s, %s\n", pDemoEle->m_strDesc, DcmElement.strValue);
						if (DcmElement.strValue.IsEmpty() == FALSE)
						{
							if (DemoElement.GetDataType() == L"FLOAT")
							{
								DcmElement.strValue.Format(L"%.1f", _tstof(DcmElement.strValue.GetBuffer(0)));
							}
							if (DemoElement.GetDataType() == L"UINT")
							{
								DcmElement.strValue.Format(L"%d", _tstoi(DcmElement.strValue.GetBuffer(0)));
							}
							if (DemoElement.GetDataType() == L"DATE")
							{
								CString strTemp;
								strTemp.Format(L"%s.%s.%s", DcmElement.strValue.Left(4),
									DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
								DcmElement.strValue = strTemp;

							}
							if (DemoElement.GetDataType() == L"TIME")
							{
								CString strTemp;
								strTemp.Format(L"%s:%s:%s", DcmElement.strValue.Left(2),
									DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
								DcmElement.strValue = strTemp;
							}
							DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
						}
						DemoElement.SetValue(DcmElement.strValue);
					}
				}
				// copy
				CDemographicElement* pDemoNewEle = new CDemographicElement;
				(*pDemoNewEle) = DemoElement;
				pDemoInfo->AddTail(pDemoNewEle);

				DcmElement.Clear();
				DemoElement.Clean();
			}
		}
	}
	//else
	//{
	//	const char* ret = ofret.text();
	//	CStringA strRetA = ret, strFileNameA;
	//	CString strRet, strFileName;
	///	strRet = strRetA;
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"loading dicom file fail for demographic");
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strRet);
	//	strFileName = strFileNameA = filename;
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strFileName);
	//}
	fileformat.clear();
	return TRUE;
}

BOOL	CUniImage::SetDemographicInfo(CStudy* pStudy)
{

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CString strPatientAge, strPatientSex;
	CADemographicInfo* pDemoInfo = (CADemographicInfo*)m_AnnotManager.m_Annotation.GetHead();
	CDemographicManager* pDemoMan = pBox->m_pDemographicManager;
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	if (pStudy == NULL)
	{
		//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"SetDemographicInfo() : no study pointer");
		return FALSE;
	}

	if (m_strModality.IsEmpty())
	{
		m_strModality = pStudy->m_StudyContent.m_strModality;
		if (pDemoMan->CheckDefinedModality(m_strModality) == FALSE)
		{
			m_strModality = _T("Default");
		}
		//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"no modality name");
	}

	CString strFullPath = this->m_pObjectContent->m_strFullPath + this->m_pObjectContent->m_strFilename;
	OFString value;
	CStringA str;
	DcmFileFormat fileformat;
	str = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;
	//	CString strValue;
	OFCondition ofret = fileformat.loadFile(filename);

	if (ofret.good())
	{
		CUniDcmHeader UniDcm;
		CDcmElement DcmElement;
		CDemographicElement DemoElement;
		POSITION pos = pDemoMan->GetFirstPosition();
		while (pos)
		{
			CDemographicElement* pDemoEle = pDemoMan->GetNextDemographic(pos);
			DemoElement = (*pDemoEle);
			long nTag = DemoElement.GetTag();
			if (DemoElement.m_strModality == m_strModality)
			{
				if (nTag == UNI_DCM_PATIENTS_NAME)
				{
					CString strName;
					strName = pStudy->m_StudyContent.m_strPatientName + _T(" ") + pStudy->m_StudyContent.m_strPatientAge + _T(" ") + pStudy->m_StudyContent.m_strPatientSex;
					DemoElement.SetValue(strName);
					//	strValue.Format(L"UNI_DCM_PATIENTS_NAME: %s", DemoElement.GetValue());
					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
				}
				else if (nTag == UNI_DCM_PATIENT_ID)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientID);

					//	strValue.Format(L"UNI_DCM_PATIENT_ID: %s", DemoElement.GetValue());
					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
				}
				else if (nTag == UNI_DCM_STUDY_DATE)
				{

					if (pStudy->m_StudyContent.m_strStudyDttm.GetLength() > 0)
					{
						DemoElement.SetValue(pStudy->m_StudyContent.m_strStudyDttm);
					}
					/*
					CString strTemp;
					UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_STUDY_DATE, &DcmElement);// Dicom
					strTemp.Format(L"%d.%d.%d", DcmElement.strValue.Left(4), DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
					DemoElement.SetValue(DcmElement.strValue);
					*/
				}
				else if (nTag == UNI_DCM_CONTENT_TIME)
				{
					/*
					if (this->m_pObjectContent->m_strImageDttm.GetLength() > 0)
					{
					DemoElement.SetValue(this->m_pObjectContent->m_strImageDttm);
					}
					*/
					/*
					CString strTemp;
					UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_CONTENT_TIME, &DcmElement);// Dicom
					strTemp.Format(L"%d:%d:%d", DcmElement.strValue.Left(2), DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
					DemoElement.SetValue(DcmElement.strValue);
					*/
				}
				else if (nTag == UNI_DCM_PATIENTS_AGE)
				{
					// block because to add to next of patient name
					// strPatientAge = pStudy->m_StudyContent.m_strPatientAge;
					// DemoElement.SetValue();
				}
				else if (nTag == UNI_DCM_PATIENTS_SEX)
				{
					// block because to add to next of patient name
					// strPatientSex = pStudy->m_StudyContent.m_strPatientSex;
					// DemoElement.SetValue();
				}
				else if (nTag == UNI_DCM_PATIENTS_BIRTH_DATE)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientBirthDate);
				}
				else if (nTag == UNI_DCM_INSTITUTION_NAME)
				{
					DemoElement.SetValue(pStudy->m_StudyContent.m_strInstitution);
				}
				//else if (nTag == UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW)
				/*else if (nTag == DCM_PercentPhaseFieldOfView.getGroup() << 16 & DCM_PercentPhaseFieldOfView.getElement())
				{
				UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);
				float fFovRate = _tstof(DcmElement.strValue.GetBuffer(0));
				int nFovX = (float)this->m_fPixelSpacingX * (float)fFovRate * (float)this->m_nOriWidth / 100;
				int nFovY = (float)this->m_fPixelSpacingY * (float)fFovRate * (float)this->m_nOriHeight / 100;
				if (nFovX > 0 && nFovY > 0)
				{
				DcmElement.strValue.Format(L"%dmm x %dmm", nFovX, nFovY);
				DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
				}
				DemoElement.SetValue(DcmElement.strValue);
				}*/
				//else if (pDemoEle->m_nTag == UNI_DCM_MANUFACTURER)
				//else if (pDemoEle->m_nTag == UNI_DCM_SERIES_NUMBER)
				//else if (pDemoEle->m_nTag == UNI_DCM_INSTANCE_NUMBER)
				else
				{
					if (nTag != 0)
					{
						UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);// Dicom
																							 //TRACE(L"Set Demographic : %s, %s\n", pDemoEle->m_strDesc, DcmElement.strValue);
						if (DcmElement.strValue.IsEmpty() == FALSE)
						{
							if (DemoElement.GetDataType() == L"FLOAT")
							{
								DcmElement.strValue.Format(L"%.1f", _tstof(DcmElement.strValue.GetBuffer(0)));
							}
							if (DemoElement.GetDataType() == L"UINT")
							{
								DcmElement.strValue.Format(L"%d", _tstoi(DcmElement.strValue.GetBuffer(0)));
							}
							if (DemoElement.GetDataType() == L"DATE")
							{
								CString strTemp;
								strTemp.Format(L"%s.%s.%s", DcmElement.strValue.Left(4),
									DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
								DcmElement.strValue = strTemp;

							}
							if (DemoElement.GetDataType() == L"TIME")
							{
								CString strTemp;
								strTemp.Format(L"%s:%s:%s", DcmElement.strValue.Left(2),
									DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
								DcmElement.strValue = strTemp;
							}
							DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
						}
						DemoElement.SetValue(DcmElement.strValue);
					}
				}
				// copy
				CDemographicElement* pDemoNewEle = new CDemographicElement;
				(*pDemoNewEle) = DemoElement;
				pDemoInfo->AddTail(pDemoNewEle);

				DcmElement.Clear();
				DemoElement.Clean();
			}
		}
	}
	//else
	//{
	//	const char* ret = ofret.text();
	//	CStringA strRetA = ret, strFileNameA;
	//	CString strRet, strFileName;
	///	strRet = strRetA;
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"loading dicom file fail for demographic");
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strRet);
	//	strFileName = strFileNameA = filename;
	//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strFileName);
	//}
	fileformat.clear();
	return TRUE;
}

BOOL	CUniImage::SetDemographicInfoCapture(CStudy* pStudy, CSeries* pSeries)
{
	CString strLog;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CString strPatientAge, strPatientSex;
	try
	{
		//CADemographicInfo* pDemoInfo = (CADemographicInfo*)m_AnnotManager.m_Annotation.GetHead();
		CADemographicInfo* pDemoInfo = m_AnnotManager.GetDemographicInfo();
		//pDemoInfo->Reset();
		CDemographicManager* pDemoMan = pBox->m_pDemographicManager;
		//CStudyManager* pActiveStudy = pBox->GetExamList(EXAM_Activated);

		if (pStudy == NULL || pSeries == NULL)
		{
			strLog.Format(L"[SetDemographicInfoCapture]pStudy or pSeries is NULL\n");
			UniTrace(strLog);
			return FALSE;
		}
		if (pDemoInfo == NULL)
		{
			strLog.Format(L"[SetDemographicInfoCapture]Demo Info is NULL\n");
			UniTrace(strLog);
			return FALSE;
		}
		if (pDemoMan == NULL)
		{
			strLog.Format(L"[SetDemographicInfoCapture]Demo Man is NULL\n");
			UniTrace(strLog);
			return FALSE;
		}
		if (m_strModality.IsEmpty())
		{
			m_strModality = pStudy->m_StudyContent.m_strModality;
			if (pDemoMan->CheckDefinedModality(m_strModality) == FALSE)
			{
				m_strModality = _T("Default");
			}
		}

		OFString value;
		CStringA str;
		{
			CUniDcmHeader UniDcm;
			CDcmElement DcmElement;
			CDemographicElement DemoElement;
			//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic 1\n");
			//UniTrace(strLog);
			POSITION pos = pDemoMan->GetFirstPosition();
			while (pos)
			{
				CDemographicElement* pDemoEle = pDemoMan->GetNextDemographic(pos);
				if (pDemoEle != NULL)
				{
					DemoElement = (*pDemoEle);
					long nTag = DemoElement.GetTag();

					if (DemoElement.m_strModality == m_strModality)
					{
						if (nTag == UNI_DCM_PATIENTS_NAME)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");

							CString strName;
							strName = pStudy->m_StudyContent.m_strPatientName + _T(" ") + pStudy->m_StudyContent.m_strPatientAge + _T(" ") + pStudy->m_StudyContent.m_strPatientSex;
							strName.Format(L"%s %s %s", pStudy->m_StudyContent.m_strPatientName, pStudy->m_StudyContent.m_strPatientAge, pStudy->m_StudyContent.m_strPatientSex);
							DemoElement.SetValue(strName);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, strName);
							//UniTrace(strLog);
						}
						else if (nTag == UNI_DCM_PATIENT_ID)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							CString strPID;
							strPID.Format(L"%s", pStudy->m_StudyContent.m_strPatientID);
							DemoElement.SetValue(strPID);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, strPID);
							//UniTrace(strLog);
						}
						else if (nTag == UNI_DCM_STUDY_DATE)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							if (pStudy->m_StudyContent.m_strStudyDttm.GetLength() > 0)
							{
								DemoElement.SetValue(pStudy->m_StudyContent.m_strStudyDttm);
								//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, pStudy->m_StudyContent.m_strStudyDttm);
								//UniTrace(strLog);
							}
						}

						else if (nTag == UNI_DCM_PATIENTS_BIRTH_DATE)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientBirthDate);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, pStudy->m_StudyContent.m_strPatientBirthDate);
							//UniTrace(strLog);
						}
						else if (nTag == UNI_DCM_INSTITUTION_NAME)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							DemoElement.SetValue(pStudy->m_StudyContent.m_strInstitution);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, pStudy->m_StudyContent.m_strInstitution);
							//UniTrace(strLog);
						}
						else if (nTag == UNI_DCM_SERIES_NUMBER)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							CString strValue;
							strValue.Format(L"Series No : %d", pSeries->m_SeriesContent.m_nSeriesNo);
							DemoElement.SetValue(strValue);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, strValue);
							//UniTrace(strLog);
						}
						else if (nTag == UNI_DCM_INSTANCE_NUMBER)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							CString strValue;
							CImageObject* pIO = pSeries->GetImageObject(0);
							if (pIO != NULL)
							{
								strValue.Format(L"Image No : 1", pIO->m_ObjectContent.m_nImageNo);
								DemoElement.SetValue(strValue);

								//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, strValue);
								//UniTrace(strLog);
							}
						}
						else if (nTag == UNI_DCM_INSTITUTION_NAME)
						{
							//UniTrace(L"[SetDemographicInfoCapture]UNI_DCM_PATIENTS_NAME\n");
							DemoElement.SetValue(pStudy->m_StudyContent.m_strInstitution);

							//strLog.Format(L"[SetDemographicInfoCapture]Get Demographic Tag (%lld), Modality (%s), Value : %s\n", nTag, m_strModality, pStudy->m_StudyContent.m_strInstitution);
							//UniTrace(strLog);
						}
						//else if (nTag == UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW)
						/*else if (nTag == DCM_PercentPhaseFieldOfView.getGroup() << 16 & DCM_PercentPhaseFieldOfView.getElement())
						{
						UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);
						float fFovRate = _tstof(DcmElement.strValue.GetBuffer(0));
						int nFovX = (float)this->m_fPixelSpacingX * (float)fFovRate * (float)this->m_nOriWidth / 100;
						int nFovY = (float)this->m_fPixelSpacingY * (float)fFovRate * (float)this->m_nOriHeight / 100;
						if (nFovX > 0 && nFovY > 0)
						{
						DcmElement.strValue.Format(L"%dmm x %dmm", nFovX, nFovY);
						DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
						}
						DemoElement.SetValue(DcmElement.strValue);
						}*/
						//else if (pDemoEle->m_nTag == UNI_DCM_MANUFACTURER)
						//else if (pDemoEle->m_nTag == UNI_DCM_SERIES_NUMBER)
						//else if (pDemoEle->m_nTag == UNI_DCM_INSTANCE_NUMBER)
						//else
						//{
						//	if (nTag != 0 && m_pDSet != NULL)
						//	{
						//		UniDcm.GetHeaderInfo(m_pDSet, DemoElement.GetTag(), &DcmElement);// Dicom
						//		//TRACE(L"Set Demographic : %s, %s\n", pDemoEle->m_strDesc, DcmElement.strValue);
						//		if (DcmElement.strValue.IsEmpty() == FALSE)
						//		{
						//			if (DemoElement.GetDataType() == L"FLOAT")
						//			{
						//				DcmElement.strValue.Format(L"%.1f", _tstof(DcmElement.strValue.GetBuffer(0)));
						//			}
						//			if (DemoElement.GetDataType() == L"UINT")
						//			{
						//				DcmElement.strValue.Format(L"%d", _tstoi(DcmElement.strValue.GetBuffer(0)));
						//			}
						//			if (DemoElement.GetDataType() == L"DATE")
						//			{
						//				CString strTemp;
						//				strTemp.Format(L"%s.%s.%s", DcmElement.strValue.Left(4),
						//					DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
						//				DcmElement.strValue = strTemp;

						//			}
						//			if (DemoElement.GetDataType() == L"TIME")
						//			{
						//				CString strTemp;
						//				strTemp.Format(L"%s:%s:%s", DcmElement.strValue.Left(2),
						//					DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
						//				DcmElement.strValue = strTemp;
						//			}
						//			DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
						//		}
						//		DemoElement.SetValue(DcmElement.strValue);
						//	}
						//}
						// copy
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start\n");
						//UniTrace(strLog);
						CDemographicElement* pDemoNewEle = new CDemographicElement;
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start 1\n");
						//UniTrace(strLog);
						(*pDemoNewEle) = DemoElement;
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start 2: \n");
						//UniTrace(strLog);
						pDemoInfo->AddTail(pDemoNewEle);
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start 3\n");
						//UniTrace(strLog);
						DcmElement.Clear();
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add Start 4\n");
						//UniTrace(strLog);
						DemoElement.Clean();
						//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic Add End\n");
						//UniTrace(strLog);
					}
				}
			}
			//strLog.Format(L"[SetDemographicInfoCapture]Set Demographic End While");
			//UniTrace(strLog);
		}
	}
	catch (...)
	{
		strLog.Format(L"[SetDemographicInfoCapture] EXCEPTION !!!");
		UniTrace(strLog);
		return FALSE;
	}
	return TRUE;
}
BOOL	CUniImage::SetDemographicInfoPreview()
{

	//CUniDataBox* pBox = NULL;
	//pBox = CUniDataBox::GetInstance();

	//CString strPatientAge, strPatientSex;
	//CADemographicInfo* pDemoInfo = (CADemographicInfo*)m_AnnotManager.m_Annotation.GetHead();
	//CDemographicManager* pDemoMan = pBox->m_pDemographicManager;
	//CStudyManager* pActiveStudy = pBox->GetExamList(EXAM_LIST);
	//if (pActiveStudy == NULL)
	//{
	//	pActiveStudy = pBox->GetExamList(EXAM_CLOSE);
	//	if (pActiveStudy == NULL)
	//	{
	//		//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"SetDemographicInfo() : active study is not exist");
	//		return FALSE;
	//	}
	//}
	//CStudy* pStudy = pActiveStudy->GetStudy(this->m_pObjectContent->m_nStudyKey);

	//if (pStudy == NULL)
	//{
	//	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"SetDemographicInfo() : no study pointer");
	//	return FALSE;
	//}
	//if (m_strModality.IsEmpty())
	//{
	//	m_strModality = pStudy->m_StudyContent.m_strModality;
	//	if (pDemoMan->CheckDefinedModality(m_strModality) == FALSE)
	//	{
	//		m_strModality = _T("Default");
	//	}
	//	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"no modality name");
	//}

	//CString strFullPath = this->m_pObjectContent->m_strFullPath + this->m_pObjectContent->m_strFilename;
	//OFString value;
	//CStringA str;
	//DcmFileFormat fileformat;
	//str = strFullPath + L".thumb"; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	//const char * filename;
	//filename = str;
	////	CString strValue;
	//OFCondition ofret = fileformat.loadFile(filename);
	//if (fileformat.loadFile(filename).good())

	//	if (ofret.good())
	//	{
	//		CUniDcmHeader UniDcm;
	//		CDcmElement DcmElement;
	//		CDemographicElement DemoElement;
	//		POSITION pos = pDemoMan->GetFirstPosition();
	//		while (pos)
	//		{
	//			CDemographicElement* pDemoEle = pDemoMan->GetNextDemographic(pos);
	//			DemoElement = (*pDemoEle);
	//			long nTag = DemoElement.GetTag();
	//			if (DemoElement.m_strModality == m_strModality)
	//			{
	//				if (nTag == UNI_DCM_PATIENTS_NAME)
	//				{
	//					CString strName;
	//					strName = pStudy->m_StudyContent.m_strPatientName + _T(" ") + pStudy->m_StudyContent.m_strPatientAge + _T(" ") + pStudy->m_StudyContent.m_strPatientSex;
	//					DemoElement.SetValue(strName);
	//					//	strValue.Format(L"UNI_DCM_PATIENTS_NAME: %s", DemoElement.GetValue());
	//					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
	//				}
	//				else if (nTag == UNI_DCM_PATIENT_ID)
	//				{
	//					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientID);

	//					//	strValue.Format(L"UNI_DCM_PATIENT_ID: %s", DemoElement.GetValue());
	//					//	((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, strValue);
	//				}
	//				/*else if (nTag == UNI_DCM_STUDY_DATE)
	//				{
	//				//DemoElement.SetValue(pStudy->m_StudyContent.m_strStudyDttm);

	//				CString strTemp;
	//				UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_STUDY_DATE, &DcmElement);// Dicom
	//				strTemp.Format(L"%d.%d.%d", DcmElement.strValue.Left(4), DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
	//				DemoElement.SetValue(DcmElement.strValue);
	//				}
	//				else if (nTag == UNI_DCM_CONTENT_TIME)
	//				{
	//				//DemoElement.SetValue(this->m_pObjectContent->m_strImageDttm);

	//				CString strTemp;
	//				UniDcm.GetHeaderInfo(&fileformat, UNI_DCM_CONTENT_TIME, &DcmElement);// Dicom
	//				strTemp.Format(L"%d:%d:%d", DcmElement.strValue.Left(2), DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
	//				DemoElement.SetValue(DcmElement.strValue);
	//				}*/

	//				else if (nTag == UNI_DCM_PATIENTS_AGE)
	//				{
	//					// block because to add to next of patient name
	//					// strPatientAge = pStudy->m_StudyContent.m_strPatientAge;
	//					// DemoElement.SetValue();
	//				}
	//				else if (nTag == UNI_DCM_PATIENTS_SEX)
	//				{
	//					// block because to add to next of patient name
	//					// strPatientSex = pStudy->m_StudyContent.m_strPatientSex;
	//					// DemoElement.SetValue();
	//				}
	//				else if (nTag == UNI_DCM_PATIENTS_BIRTH_DATE)
	//				{
	//					DemoElement.SetValue(pStudy->m_StudyContent.m_strPatientBirthDate);
	//				}
	//				else if (nTag == UNI_DCM_INSTITUTION_NAME)
	//				{
	//					DemoElement.SetValue(pStudy->m_StudyContent.m_strInstitution);
	//				}
	//				else if (nTag == UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW)
	//				{
	//					UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);
	//					float fFovRate = _tstof(DcmElement.strValue.GetBuffer(0));
	//					int nFovX = (float)this->m_fPixelSpacingX * (float)fFovRate * (float)this->m_nOriWidth / 100;
	//					int nFovY = (float)this->m_fPixelSpacingY * (float)fFovRate * (float)this->m_nOriHeight / 100;
	//					if (nFovX > 0 && nFovY > 0)
	//					{
	//						DcmElement.strValue.Format(L"%dmm x %dmm", nFovX, nFovY);
	//						DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
	//					}
	//					DemoElement.SetValue(DcmElement.strValue);
	//				}
	//				//else if (pDemoEle->m_nTag == UNI_DCM_MANUFACTURER)
	//				//else if (pDemoEle->m_nTag == UNI_DCM_SERIES_NUMBER)
	//				//else if (pDemoEle->m_nTag == UNI_DCM_INSTANCE_NUMBER)
	//				else
	//				{
	//					if (nTag != 0)
	//					{
	//						UniDcm.GetHeaderInfo(&fileformat, DemoElement.GetTag(), &DcmElement);// Dicom
	//																							 //TRACE(L"Set Demographic : %s, %s\n", pDemoEle->m_strDesc, DcmElement.strValue);
	//						if (DcmElement.strValue.IsEmpty() == FALSE)
	//						{
	//							if (DemoElement.GetDataType() == L"FLOAT")
	//							{
	//								DcmElement.strValue.Format(L"%.1f", _tstof(DcmElement.strValue.GetBuffer(0)));
	//							}
	//							if (DemoElement.GetDataType() == L"UINT")
	//							{
	//								DcmElement.strValue.Format(L"%d", _tstoi(DcmElement.strValue.GetBuffer(0)));
	//							}
	//							if (DemoElement.GetDataType() == L"DATE")
	//							{
	//								CString strTemp;
	//								strTemp.Format(L"%s.%s.%s", DcmElement.strValue.Left(4),
	//									DcmElement.strValue.Mid(4, 2), DcmElement.strValue.Right(2));
	//								DcmElement.strValue = strTemp;

	//							}
	//							if (DemoElement.GetDataType() == L"TIME")
	//							{
	//								CString strTemp;
	//								strTemp.Format(L"%s:%s:%s", DcmElement.strValue.Left(2),
	//									DcmElement.strValue.Mid(2, 2), DcmElement.strValue.Right(2));
	//								DcmElement.strValue = strTemp;
	//							}
	//							DcmElement.strValue = DemoElement.GetPrefix() + DcmElement.strValue + DemoElement.GetPostfix();
	//						}
	//						DemoElement.SetValue(DcmElement.strValue);
	//					}
	//				}
	//				// copy
	//				CDemographicElement* pDemoNewEle = new CDemographicElement;
	//				(*pDemoNewEle) = DemoElement;
	//				pDemoInfo->AddTail(pDemoNewEle);

	//				DcmElement.Clear();
	//				DemoElement.Clean();
	//			}
	//		}
	//	}
	////	else
	////	{
	////		;//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"loading dicom file fail for demographic");
	////	}
	//fileformat.clear();

	return TRUE;
}
BOOL	CUniImage::SetUserControl(int nControl)
{
	if (nControl >= 0)
	{
		m_nUserControl = nControl;
	}
	else
		return FALSE;

	return TRUE;
}

BOOL	CUniImage::SetCoordinateMsg(CCoordinateMsg msg)
{
	m_RotateAngle.SetAngle(msg.m_nRotateAngle);
	m_nDiffX = msg.m_nZoomDiffX; // for point zoom
	m_nDiffY = msg.m_nZoomDiffY; // for point zoom
								 //m_nDiffX = 0;
								 //m_nDiffY = 0;
	m_fDisplayRate = msg.m_fDisplayRate;
	m_fZoomRate = msg.m_fZoomRate;
	m_fOldZoomRate = m_fZoomRate;
	m_bFlip = msg.m_bFlip;
	m_bReverse = msg.m_bReverse;
	m_fPanMoveX = msg.m_fPanMoveX;
	m_fPanMoveY = msg.m_fPanMoveY;
	m_fOldPanMoveX = msg.m_fPanMoveX;
	m_fOldPanMoveY = msg.m_fPanMoveY;
	//m_ptPanMove.x = msg.m_fPanMoveX;
	//m_ptPanMove.y = msg.m_fPanMoveY;
	m_bNegative = msg.m_bInverse;
	//m_nZDiffX = msg.m_nZDiffX;
	//m_nZDiffY = msg.m_nZDiffY;
	//	m_ptClickZoomStartOrigin.x = msg.m_ptClickStart.x;
	//	m_ptClickZoomStartOrigin.y = msg.m_ptClickStart.y;
	m_bPanDisplayRateCorrection = TRUE;
	m_bFitRotate = msg.m_bFitRotate;
	m_nFitOffsetX = msg.m_nFitOffsetX;
	m_nFitOffsetY = msg.m_nFitOffsetY;

	return TRUE;
}

BOOL CUniImage::BuildAnnotation(CString strAnnot)
{
	SplitAnnotation(strAnnot);
	int nCount = m_arrAnnot.GetCount();
	for (int i = 0; i < nCount; i++)
	{
		CStringArray arrTemp;
		CString strPos, strTemp1, strTemp2;
		strPos = m_arrAnnot.GetAt(i);
		int nOrder = 0;
		do {
			nOrder = strPos.Find('^', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);

		LoadAnnot(&arrTemp);

		arrTemp.RemoveAll();
	}
	return TRUE;
}

BOOL CUniImage::SplitAnnotation(CString strAnnot)
{
	CStringArray arrTemp;
	if (strAnnot.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		strPos = strAnnot;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
		/*
		nCount = arrVector.GetCount();
		for (int i = 0; i < nCount; i++)
		{
		CString strVec;
		strVec = arrVector.GetAt(i);
		float fVec = _tstoi(strVec.GetBuffer(0));
		pUniImage->m_vMultiFrameVector.push_back(fVec);
		}
		*/
		m_arrAnnot.RemoveAll();
		m_arrAnnot.Copy(arrTemp);
		arrTemp.RemoveAll();
		return TRUE;
	}
	return FALSE;
}

BOOL	CUniImage::LoadAnnot(CStringArray* pStrArr)
{
	m_AnnotManager.LoadAnnotation(pStrArr);
	return TRUE;
}
void CUniImage::SetZoomRate(float fZoomRate)
{
	m_fZoomRate = fZoomRate;
}

BOOL	CUniImage::SetWindowLevel(int nWidth, int nLevel)
{
	if (m_pDcmImage == NULL)
	{
		CStringA strFullPathA;
		strFullPathA = m_pObjectContent->m_strFullPath + m_pObjectContent->m_strFilename;
		m_pDcmImage = new DicomImage(strFullPathA);
	}

	m_nWLevel = nLevel;
	m_nWWidth = nWidth;

	m_pDcmImage->setWindow(m_nWLevel, m_nWWidth);

	void* pData = NULL;
	int nImageWidth = 0, nImageHeight = 0, nLength = 0, rcode = 0;

	nImageWidth = m_pDcmImage->getWidth();
	nImageHeight = m_pDcmImage->getHeight();
	//TRACE(_T("WIDTH: %05d, LEVEL: %05d, Width Up: %05d, Level Up: %05d \n"), m_nWWidth, m_nWLevel, nWidth, nLevel);
	// Allocate space for an image
	freeimage(m_pImageDes);
	/*
	rcode = allocimage(m_pImageDes, nImageWidth, nImageHeight, 24);

	if (rcode == NO_ERROR)
	{
	pData = m_pImageDes->ibuff;
	}
	// fail when one of width / height is odd number. nLength will be 0.
	nLength = m_pDcmImage->createWindowsDIB(pData, nImageWidth * nImageHeight * 3, 0, 24, 1, 1);
	*/
	GetWinDIB(m_pDcmImage, m_pImageDes, nImageWidth, nImageHeight);

	if (m_bNegative) InverseImage(FALSE);

	if (m_bMonochrome == FALSE)
	{
		if (nWidth > 0)
		{
			//float fGamma = 1;
			for (int i = 0; i < nWidth; i++)
			{
				m_fGamma *= 0.99;
			}
			if (m_fGamma < 0.1) m_fGamma = 0.01;
			gammabrighten(m_fGamma, m_pImageDes, m_pImageDes);
		}
		else
		{
			//float fGamma = 1;
			nWidth *= -1;
			for (int i = 0; i < nWidth; i++)
			{
				m_fGamma *= 1.01;
			}
			if (m_fGamma > 1.9) m_fGamma = 1.99;
			gammabrighten(m_fGamma, m_pImageDes, m_pImageDes);
		}
		if (nLevel > 0)
		{
			m_nBrightChange += nLevel;
			if (m_nBrightChange > 255) m_nBrightChange = 255;
			changebright(m_nBrightChange, m_pImageDes, m_pImageDes);
		}
		else
		{
			m_nBrightChange += nLevel;
			if (m_nBrightChange < -255) m_nBrightChange = -255;
			changebright(m_nBrightChange, m_pImageDes, m_pImageDes);
		}
	}
	return TRUE;
}

int 	CUniImage::GetWinDIB(DicomImage* pDicom, imgdes* pImgDes, int nWidth, int nHeight, int nFrame, int nBitPerPixel)
{
	int rcode, nByte = nBitPerPixel / 8, nLength = 0;
	void* pData = NULL;
	// For padding. below 3 lines come from inside of  createWindowDIB.
	const unsigned long col3 = static_cast<unsigned long>(nWidth) * nByte;
	// each line has to start at 32-bit-address, if 'padding' is true
	const int gap = static_cast<int>((4 - (col3 & 0x3)) & 0x3);
	const unsigned long count = (col3 + gap) * static_cast<unsigned long>(nHeight);

	//rcode = allocimage(m_pImageDes, nWidth+gap, nHeight, 24);
	int nWidth2 = ((nWidth * nByte) + gap) / nByte;
	rcode = allocimage(pImgDes, nWidth2, nHeight, nBitPerPixel);
	//rcode = allocimage(pImgDes, (nWidth * nByte) + gap, nHeight, nBitPerPixel / nByte);

	if (rcode == NO_ERROR)
	{
		pData = pImgDes->ibuff;
	}
	nLength = pDicom->createWindowsDIB(pData, ((nWidth * 3) + gap) * nHeight, nFrame, nBitPerPixel, 1, 1);
	return nLength;
	//int rcode, nByte = nBitPerPixel / 8, nLength = 0;
	//void* pData = NULL;
	//// For padding. below 3 lines come from inside of  createWindowDIB.
	//const unsigned long col3 = static_cast<unsigned long>(nWidth) * nByte;
	//// each line has to start at 32-bit-address, if 'padding' is true
	//const int gap = static_cast<int>((4 - (col3 & 0x3)) & 0x3);
	//const unsigned long count = (col3 + gap) * static_cast<unsigned long>(nHeight);

	////rcode = allocimage(m_pImageDes, nWidth+gap, nHeight, 24);
	//int nWidth2 = ((nWidth * nByte) + gap) / nByte;
	////rcode = allocimage(pImgDes, nWidth2, nHeight, nBitPerPixel);
	//rcode = allocimage(pImgDes, (nWidth * nByte) + gap, nHeight, nBitPerPixel);

	//if (rcode == TRUE)
	//{
	//	pData = pImgDes->ibuff;
	//}
	//nLength = pDicom->createWindowsDIB(pData, ((nWidth * 3) + gap) * nHeight, nFrame, nBitPerPixel, 1, 1);
	//if (nLength > 0)
	//{
	//	m_pImageDes->stx = 0;
	//	m_pImageDes->sty = 0;
	//	m_pImageDes->endx = nWidth - 1;
	//	m_pImageDes->endy = nHeight - 1;
	//	m_pImageDes->buffwidth = nWidth2*nHeight*nBitPerPixel/8;
	//	m_pImageDes->bmh.bmiHeader.biBitCount = 24;
	//	m_pImageDes->bmh.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	//	m_pImageDes->bmh.bmiHeader.biPlanes = 1;
	//	m_pImageDes->bmh.bmiHeader.biCompression = BI_RGB;
	//	m_pImageDes->bmh.bmiHeader.biWidth = nWidth;
	//	m_pImageDes->bmh.bmiHeader.biHeight = nHeight;
	//	m_pImageDes->bmh.bmiHeader.biSizeImage = 0;
	//	m_pImageDes->bmh.bmiHeader.biXPelsPerMeter = 0;
	//	m_pImageDes->bmh.bmiHeader.biYPelsPerMeter = 0;
	//	m_pImageDes->bmh.bmiHeader.biClrUsed = 0;
	//	m_pImageDes->bmh.bmiHeader.biClrImportant = 0;
	//}
	return nLength;
}
//
//BOOL CUniImage::freeimage(imgdes* ids)
//{
//	if (ids != NULL)
//	{
//		if (ids->ibuff != NULL)
//		{
//			delete [] ids->ibuff;
//			ids->ibuff = NULL;
//		}
//
//		ids->stx = 0, ids->sty = 0, ids->endx = 0, ids->endy = 0; /* Image area to be processed (pixel coords) */
//		ids->buffwidth = 0;            /* Image buffer width in bytes */
//		ids->palette = NULL; /* Address of palette associated with the image */
//		ids->colors = 0;           /* Palette colors */
//		ids->imgtype = 1;          /* Image type: bit 0 = 1 if image is grayscale */
//		int nSize = sizeof(BITMAPINFO);
//		memset(&ids->bmh, 0, nSize);
//		ids->bmh.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//		ids->bmh.bmiHeader.biPlanes = 1;
//		ids->bmh.bmiHeader.biCompression = BI_RGB;
//		ids->bmh.bmiHeader.biWidth = 0;
//		ids->bmh.bmiHeader.biHeight = 0;
//		ids->bmh.bmiHeader.biBitCount = 24;
//		ids->bmh.bmiHeader.biSizeImage = 0;
//		ids->bmh.bmiHeader.biXPelsPerMeter = 0;
//		ids->bmh.bmiHeader.biYPelsPerMeter = 0;
//		ids->bmh.bmiHeader.biClrUsed = 0;
//		ids->bmh.bmiHeader.biClrImportant = 0;
//	}
//	return TRUE;
//}
//
//BOOL CUniImage::allocimage(imgdes* ids, int nWidth, int nHeight, int biBitCount)
//{
//	if (biBitCount == 24)
//	{
//		ids->ibuff = new UCHAR[nWidth * nHeight * 3];
//	}
//	if (biBitCount == 32)
//	{
//		ids->ibuff = new UCHAR[nWidth * nHeight * 4];
//	}
//	if (ids->ibuff != NULL)
//	{
//		ids->stx = 0;
//		ids->sty = 0;
//		ids->endx = nWidth - 1;
//		ids->endy = nHeight - 1;
//		ids->buffwidth = nWidth * nHeight * (biBitCount/8);
//		ids->bmh.bmiHeader.biBitCount = 24;
//		ids->bmh.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//		ids->bmh.bmiHeader.biPlanes = 1;
//		ids->bmh.bmiHeader.biCompression = BI_RGB;
//		ids->bmh.bmiHeader.biWidth = nWidth;
//		ids->bmh.bmiHeader.biHeight = nHeight;
//		ids->bmh.bmiHeader.biSizeImage = 0;
//		ids->bmh.bmiHeader.biXPelsPerMeter = 0;
//		ids->bmh.bmiHeader.biYPelsPerMeter = 0;
//		ids->bmh.bmiHeader.biClrUsed = 0;
//		ids->bmh.bmiHeader.biClrImportant = 0;
//		return TRUE;
//	}
//
//	return FALSE;
//}
//
//BOOL CUniImage::copyimgdes(imgdes* src, imgdes* dest)
//{
//	//delete[] src->ibuff;
//
//	src->ibuff = NULL;
//	if (src != NULL && dest != NULL)
//	{
//		if (src->ibuff != NULL && dest->ibuff == NULL)
//		{
//			// Assign and Copy
//			// Assign and Copy
//			dest->ibuff = new UCHAR[src->endx * src->endy * src->bmh.bmiHeader.biBitCount];
//			memcpy(dest->ibuff, src->ibuff, sizeof(src->ibuff));
//		}
//		else if (src->ibuff != NULL && dest->ibuff != NULL)
//		{
//			// delete dest ibuff first
//			delete[] dest->ibuff;
//			dest->ibuff = NULL;
//			// Assign and Copy
//			dest->ibuff = new UCHAR[src->endx * src->endy * src->bmh.bmiHeader.biBitCount];
//			memcpy(dest->ibuff, src->ibuff, sizeof(src->ibuff));
//		}
//
//		dest->stx = src->stx;
//		dest->sty = src->sty;
//		dest->endx = src->endx;
//		dest->endy = src->endy; /* Image area to be processed (pixel coords) */
//		dest->buffwidth = src->buffwidth;            /* Image buffer width in bytes */
//		dest->palette = src->palette; /* Address of palette associated with the image */
//		dest->colors = src->colors;           /* Palette colors */
//		dest->imgtype = src->imgtype;          /* Image type: bit 0 = 1 if image is grayscale */
//
//		memset(&src->bmh, 0, sizeof(src->bmh));
//		dest->bmh.bmiHeader.biSize = src->bmh.bmiHeader.biSize;
//		dest->bmh.bmiHeader.biPlanes = src->bmh.bmiHeader.biPlanes;
//		dest->bmh.bmiHeader.biCompression = src->bmh.bmiHeader.biCompression;
//		dest->bmh.bmiHeader.biWidth = src->bmh.bmiHeader.biWidth;
//		dest->bmh.bmiHeader.biHeight = src->bmh.bmiHeader.biHeight;
//		dest->bmh.bmiHeader.biBitCount = src->bmh.bmiHeader.biBitCount;
//		dest->bmh.bmiHeader.biSizeImage = src->bmh.bmiHeader.biSizeImage;
//		dest->bmh.bmiHeader.biXPelsPerMeter = src->bmh.bmiHeader.biXPelsPerMeter;
//		dest->bmh.bmiHeader.biYPelsPerMeter = src->bmh.bmiHeader.biYPelsPerMeter;
//		dest->bmh.bmiHeader.biClrUsed = src->bmh.bmiHeader.biClrUsed;
//		dest->bmh.bmiHeader.biClrImportant = src->bmh.bmiHeader.biClrImportant;
//	}
//
//	return TRUE;
//}


//BOOL	CUniImage::CalPosition()
//{
//	BOOL bValue = FALSE;
//	for (int i = 0; i < 6; i++)
//	{
//		if (m_fImageOrientation[i] != 0)
//		{
//			bValue = TRUE;
//		}
//	}
//	if (bValue == TRUE)
//	{
//		m_strRight = GetOrientation(
//			CalRightPos(
//				acos(m_fImageOrientation[0])*(180 / PI),
//				acos(m_fImageOrientation[1])*(180 / PI),
//				acos(m_fImageOrientation[2])*(180 / PI),
//				acos(m_fImageOrientation[3])*(180 / PI),
//				acos(m_fImageOrientation[4])*(180 / PI),
//				acos(m_fImageOrientation[5])*(180 / PI))
//		);
//
//		m_strBottom = GetOrientation(
//			CalBottomPos(
//				acos(m_fImageOrientation[0])*(180 / PI),
//				acos(m_fImageOrientation[1])*(180 / PI),
//				acos(m_fImageOrientation[2])*(180 / PI),
//				acos(m_fImageOrientation[3])*(180 / PI),
//				acos(m_fImageOrientation[4])*(180 / PI),
//				acos(m_fImageOrientation[5])*(180 / PI))
//		);
//	}
//	else
//	{
//		m_strRight.Empty();
//		m_strBottom.Empty();
//	}
//
//	if (m_AnnotManager.m_Annotation.GetCount() > 0)
//	{
//		POSITION pos = m_AnnotManager.m_Annotation.GetHeadPosition();
//		while (pos)
//		{
//			CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
//			if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
//			{
//				CAImagePos* pImagePos = (CAImagePos*)pAnnot;
//				pImagePos->m_strOriRight = m_strRight;
//				pImagePos->m_strOriBottom = m_strBottom;
//				pImagePos->InitialPos();
//			}
//		}
//	}
//
//	return TRUE;
//}
//
//CString CUniImage::GetOrientation(int nOrientation)
//{
//	CString strPos;
//
//	if (nOrientation == LEFT)
//		strPos = L'L';
//
//	if (nOrientation == RIGHT)
//		strPos = L'R';
//
//	if (nOrientation == POSTERIOR)
//		strPos = L'P';
//
//	if (nOrientation == ANTERIOR)
//		strPos = L'A';
//
//	if (nOrientation == HEAD)
//		strPos = L'H';
//
//	if (nOrientation == FOOT)
//		strPos = L'F';
//
//	return strPos;
//}
//
//int CUniImage::CalRightPos(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ)
//{
//	int nReturn = 0;
//	int nImageType = GetImageType(fRowX, fRowY, fRowZ, fColX, fColY, fColZ);
//	switch (nImageType)
//	{
//	case AXIAL:
//		nReturn = AxialOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, TRUE);
//		break;
//	case SAGITTAL:
//		nReturn = SagittalOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, TRUE);
//		break;
//	case CORONAL:
//		nReturn = CoronalOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, TRUE);
//		break;
//	case WARN:
//		nReturn = 0;
//		break;
//	}
//	return nReturn;
//}
//int CUniImage::CalBottomPos(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ)
//{
//	int nReturn = 1;
//	int nImageType = GetImageType(fRowX, fRowY, fRowZ, fColX, fColY, fColZ);
//	switch (nImageType)
//	{
//	case AXIAL:
//		nReturn = AxialOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, FALSE);
//		break;
//	case SAGITTAL:
//		nReturn = SagittalOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, FALSE);
//		break;
//	case CORONAL:
//		nReturn = CoronalOrient(fRowX, fRowY, fRowZ, fColX, fColY, fColZ, FALSE);
//		break;
//	case WARN:
//		nReturn = 0;
//		//			AfxMessageBox(_T("Error: No match image type!"));
//		break;
//	}
//	return nReturn;
//}
//
////axial
//int CUniImage::AxialOrient(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ, BOOL bRight)
//{
//	int nRight, nBottom, nReturn;
//	if (DegAvailable(fRowX, 180.0) && DegAvailable(fRowY, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColY, 0.0))
//	{
//		nRight = RIGHT;
//		nBottom = POSTERIOR;
//	}
//	else if (DegAvailable(fRowX, 0.0) && DegAvailable(fRowY, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColY, 0.0))
//	{
//		nRight = LEFT;
//		nBottom = POSTERIOR;
//	}
//	else if (DegAvailable(fRowX, 180.0) && DegAvailable(fRowY, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColY, 180.0))
//	{
//		nRight = RIGHT;
//		nBottom = ANTERIOR;
//	}
//	else if (DegAvailable(fRowX, 0.0) && DegAvailable(fRowY, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColY, 180.0))
//	{
//		nRight = LEFT;
//		nBottom = ANTERIOR;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowY, 0.0) && DegAvailable(fColX, 0.0) && DegAvailable(fColY, 90.0))
//	{
//		nRight = POSTERIOR;
//		nBottom = LEFT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowY, 0.0) && DegAvailable(fColX, 180.0) && DegAvailable(fColY, 90.0))
//	{
//		nRight = POSTERIOR;
//		nBottom = RIGHT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowY, 180.0) && DegAvailable(fColX, 0.0) && DegAvailable(fColY, 90.0))
//	{
//		nRight = ANTERIOR;
//		nBottom = LEFT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowY, 180.0) && DegAvailable(fColX, 180.0) && DegAvailable(fColY, 90.0))
//	{
//		nRight = ANTERIOR;
//		nBottom = RIGHT;
//	}
//	else
//	{
//		nRight = LEFT;
//		nBottom = POSTERIOR;
//	}
//
//	if (bRight)
//		nReturn = nRight;
//	else
//		nReturn = nBottom;
//
//	return nReturn;
//}
////sagittal
//int CUniImage::SagittalOrient(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ, BOOL bRight)
//{
//	int nRight, nBottom, nReturn;
//	if (DegAvailable(fRowY, 0.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColY, 90.0) && DegAvailable(fColZ, 180.0))
//	{
//		nRight = POSTERIOR;
//		nBottom = FOOT;
//	}
//	else if (DegAvailable(fRowY, 180.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColY, 90.0) && DegAvailable(fColZ, 180.0))
//	{
//		nRight = ANTERIOR;
//		nBottom = FOOT;
//	}
//	else if (DegAvailable(fRowY, 0.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColY, 90.0) && DegAvailable(fColZ, 0.0))
//	{
//		nRight = POSTERIOR;
//		nBottom = HEAD;
//	}
//	else if (DegAvailable(fRowY, 180.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColY, 90.0) && DegAvailable(fColZ, 0.0))
//	{
//		nRight = ANTERIOR;
//		nBottom = HEAD;
//	}
//	else if (DegAvailable(fRowY, 90.0) && DegAvailable(fRowZ, 180.0) && DegAvailable(fColY, 180.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = FOOT;
//		nBottom = ANTERIOR;
//	}
//	else if (DegAvailable(fRowY, 90.0) && DegAvailable(fRowZ, 180.0) && DegAvailable(fColY, 0.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = FOOT;
//		nBottom = POSTERIOR;
//	}
//	else if (DegAvailable(fRowY, 90.0) && DegAvailable(fRowZ, 0.0) && DegAvailable(fColY, 180.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = HEAD;
//		nBottom = ANTERIOR;
//	}
//	else if (DegAvailable(fRowY, 90.0) && DegAvailable(fRowZ, 0.0) && DegAvailable(fColY, 0.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = HEAD;
//		nBottom = POSTERIOR;
//	}
//	else
//	{
//		nRight = POSTERIOR;
//		nBottom = FOOT;
//	}
//
//	if (bRight)
//		nReturn = nRight;
//	else
//		nReturn = nBottom;
//
//	return nReturn;
//}
//
//int CUniImage::CoronalOrient(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ, BOOL bRight)
//{
//	int nRight, nBottom, nReturn;
//	if (DegAvailable(fRowX, 0.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColZ, 180.0))
//	{
//		nRight = LEFT;
//		nBottom = FOOT;
//	}
//	else if (DegAvailable(fRowX, 180.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColZ, 180.0))
//	{
//		nRight = RIGHT;
//		nBottom = FOOT;
//	}
//	else if (DegAvailable(fRowX, 0.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColZ, 0.0))
//	{
//		nRight = LEFT;
//		nBottom = HEAD;
//	}
//	else if (DegAvailable(fRowX, 180.0) && DegAvailable(fRowZ, 90.0) && DegAvailable(fColX, 90.0) && DegAvailable(fColZ, 0.0))
//	{
//		nRight = RIGHT;
//		nBottom = HEAD;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowZ, 180.0) && DegAvailable(fColX, 180.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = FOOT;
//		nBottom = RIGHT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowZ, 180.0) && DegAvailable(fColX, 0.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = FOOT;
//		nBottom = LEFT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowZ, 0.0) && DegAvailable(fColX, 180.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = HEAD;
//		nBottom = RIGHT;
//	}
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fRowZ, 0.0) && DegAvailable(fColX, 0.0) && DegAvailable(fColZ, 90.0))
//	{
//		nRight = HEAD;
//		nBottom = LEFT;
//	}
//	else
//	{
//		nRight = LEFT;
//		nBottom = FOOT;
//	}
//
//	if (bRight)
//		nReturn = nRight;
//	else
//		nReturn = nBottom;
//
//	return nReturn;
//}
//
//int CUniImage::GetImageType(float fRowX, float fRowY, float fRowZ, float fColX, float fColY, float fColZ)
//{
//
//	int nReturn;
//
//	//the most simple but rough classification
//	if (DegAvailable(fRowZ, 90.0) && DegAvailable(fColZ, 90.0))
//		nReturn = AXIAL;
//	else if (DegAvailable(fRowX, 90.0) && DegAvailable(fColX, 90.0))
//		nReturn = SAGITTAL;
//	else if (DegAvailable(fRowY, 90.0) && DegAvailable(fColY, 90.0))
//		nReturn = CORONAL;
//	else
//	{
//		nReturn = WARN;
//	}
//
//	return nReturn;
//}
//
//
//BOOL CUniImage::DegAvailable(float fObject, float fDeg)
//{
//	BOOL bReturn;
//	float fUpper = fDeg + 43;
//	float fLower = fDeg - 43;
//
//	if (fObject > fLower && fObject < fUpper)
//		bReturn = TRUE;
//	else
//		bReturn = FALSE;
//
//	return bReturn;
//}

BOOL CUniImage::CreateDcmData(CImageInfo* pInfo, int nWidth, int nHeight, int nBytePerPixel)
{
	DcmDataset* dSet = NULL;
	CUniDcmHeader dHeader;
	dSet = new DcmDataset;
	void* pData = (void*)m_matRaw.data;
	int nSize = nWidth* nHeight * nBytePerPixel;
	CString strTmp;
	if (dSet != NULL)
	{
		/* this will be inserted automatically by dcmfileformat when write file based on information set.
		SetTagData(dSet, EVR_UL, 0x0002, 0x0000, L"");
		SetTagData(dSet, EVR_OB, 0x0002, 0x0001, L""); // file meta information version
		SetTagData(dSet, EVR_UI, 0x0002, 0x0002, L""); // media storage sop class uid
		SetTagData(dSet, EVR_UI, 0x0002, 0x0003, L""); // media storage sop nstance uid
		SetTagData(dSet, EVR_UI, 0x0002, 0x0010, L"1.2.840.10008.1.2.1"); // transfer syntax uid
		SetTagData(dSet, EVR_UI, 0x0002, 0x0012, L"1.2.276.0.7230010.3.0.3.6.2"); // implementation class uid
		SetTagData(dSet, EVR_SH, 0x0002, 0x0013, L"OFFIS_DCMTK_362 "); // implementation version name
		*/

		dHeader.SetTagData(dSet, EVR_CS, DCM_SpecificCharacterSet.getGroup(), DCM_SpecificCharacterSet.getElement(), pInfo->m_strInfoArray[CharacterSet]); // sop class uid
		// Patient C.7.1.1
		dHeader.SetTagData(dSet, EVR_PN, DCM_PatientName.getGroup(), DCM_PatientName.getElement(), pInfo->m_strInfoArray[PatientName]); // patient name 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_PatientID.getGroup(), DCM_PatientID.getElement(), pInfo->m_strInfoArray[PatientId]); // patient id 2
		CString strPatientBirthdate;
		strPatientBirthdate = pInfo->m_strInfoArray[PatientBirthDate];
		dHeader.SetTagData(dSet, EVR_DA, DCM_PatientBirthDate.getGroup(), DCM_PatientBirthDate.getElement(), strPatientBirthdate); // patient birthdate 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_PatientSex.getGroup(), DCM_PatientSex.getElement(), pInfo->m_strInfoArray[PatientSex]); // patient sex 2
		dHeader.SetTagData(dSet, EVR_AS, DCM_PatientAge.getGroup(), DCM_PatientAge.getElement(), pInfo->m_strInfoArray[PatientAge]); // patient age 2
		// Study
		// General Study C.7.2.1
		dHeader.SetTagData(dSet, EVR_UI, DCM_StudyInstanceUID.getGroup(), DCM_StudyInstanceUID.getElement(), pInfo->m_strInfoArray[StudyInstanceUID]); // study instance UID 1
		dHeader.SetTagData(dSet, EVR_DA, DCM_StudyDate.getGroup(), DCM_StudyDate.getElement(), pInfo->m_strInfoArray[StudyDate]); // 2
		dHeader.SetTagData(dSet, EVR_TM, DCM_StudyTime.getGroup(), DCM_StudyTime.getElement(), pInfo->m_strInfoArray[StudyTime]); // 2
		dHeader.SetTagData(dSet, EVR_PN, DCM_ReferringPhysicianName.getGroup(), DCM_ReferringPhysicianName.getElement(), pInfo->m_strInfoArray[ReferringPhysicianName]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_StudyID.getGroup(), DCM_StudyID.getElement(), pInfo->m_strInfoArray[StudyID]); // 2
		dHeader.SetTagData(dSet, EVR_SH, DCM_AccessionNumber.getGroup(), DCM_AccessionNumber.getElement(), pInfo->m_strInfoArray[AccessionNumber]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_StudyDescription.getGroup(), DCM_StudyDescription.getElement(), pInfo->m_strInfoArray[StudyDescription]); // study desc
		// General Series C.7.3.1
		dHeader.SetTagData(dSet, EVR_CS, DCM_Modality.getGroup(), DCM_Modality.getElement(), pInfo->m_strInfoArray[Modality]); // 1
		dHeader.SetTagData(dSet, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), pInfo->m_strInfoArray[SeriesInstanceUID]); // 1
		dHeader.SetTagData(dSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), pInfo->m_strInfoArray[SeriesNumber]); // 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_Laterality.getGroup(), DCM_Laterality.getElement(), pInfo->m_strInfoArray[Laterality]); // 2C L or R
		dHeader.SetTagData(dSet, EVR_DA, DCM_SeriesDate.getGroup(), DCM_SeriesDate.getElement(), pInfo->m_strInfoArray[SeriesDate]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_SeriesTime.getGroup(), DCM_SeriesTime.getElement(), pInfo->m_strInfoArray[SeriesTime]); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_PerformingPhysicianName.getGroup(), DCM_PerformingPhysicianName.getElement(), pInfo->m_strInfoArray[PerformingPhysicianName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_ProtocolName.getGroup(), DCM_ProtocolName.getElement(), pInfo->m_strInfoArray[ProtocolName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_SeriesDescription.getGroup(), DCM_SeriesDescription.getElement(), pInfo->m_strInfoArray[SeriesDescription]); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_OperatorsName.getGroup(), DCM_OperatorsName.getElement(), pInfo->m_strInfoArray[OperatorsName]); // 3
		dHeader.SetTagData(dSet, EVR_CS, DCM_BodyPartExamined.getGroup(), DCM_BodyPartExamined.getElement(), pInfo->m_strInfoArray[BodyPartExamined].MakeUpper()); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_PatientPosition.getGroup(), DCM_PatientPosition.getElement(), pInfo->m_strInfoArray[PatientPosition]); // 2C
		// DX Series C.8.11.1 - Modality
		// Frame of reference C.7.4.1 U
		// General Equipment C.7.5.1 M
		dHeader.SetTagData(dSet, EVR_LO, DCM_Manufacturer.getGroup(), DCM_Manufacturer.getElement(), pInfo->m_strInfoArray[Manufacturer]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_InstitutionName.getGroup(), DCM_InstitutionName.getElement(), pInfo->m_strInfoArray[InstitutionName]); // 3
		dHeader.SetTagData(dSet, EVR_SH, DCM_StationName.getGroup(), DCM_StationName.getElement(), pInfo->m_strInfoArray[StationName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_ManufacturerModelName.getGroup(), DCM_ManufacturerModelName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerModelName]); // 3
		// General Image C.7.6.1 M
		dHeader.SetTagData(dSet, EVR_UI, DCM_SOPClassUID.getGroup(), DCM_SOPClassUID.getElement(), pInfo->m_strInfoArray[SOPClassUID]); // sop class uid
		dHeader.SetTagData(dSet, EVR_UI, DCM_SOPInstanceUID.getGroup(), DCM_SOPInstanceUID.getElement(), pInfo->m_strInfoArray[SOPInstanceUID]); // sop instance uid
		dHeader.SetTagData(dSet, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), pInfo->m_strInfoArray[InstanceNumber]); // 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_PatientOrientation.getGroup(), DCM_PatientOrientation.getElement(), pInfo->m_strInfoArray[PatientOrientation]); // 2C
		dHeader.SetTagData(dSet, EVR_DA, DCM_ContentDate.getGroup(), DCM_ContentDate.getElement(), pInfo->m_strInfoArray[ContentDate]); // 2C
		dHeader.SetTagData(dSet, EVR_TM, DCM_ContentTime.getGroup(), DCM_ContentTime.getElement(), pInfo->m_strInfoArray[ContentTime]); // 2C
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageType.getGroup(), DCM_ImageType.getElement(), pInfo->m_strInfoArray[DICOMFILE::ImageType]); // 3

		dHeader.SetTagData(dSet, EVR_IS, DCM_AcquisitionNumber.getGroup(), DCM_AcquisitionNumber.getElement(), pInfo->m_strInfoArray[AcquisitionNumber]); // 3
		dHeader.SetTagData(dSet, EVR_DA, DCM_AcquisitionDate.getGroup(), DCM_AcquisitionDate.getElement(), pInfo->m_strInfoArray[AcquisitionDate]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_AcquisitionTime.getGroup(), DCM_AcquisitionTime.getElement(), pInfo->m_strInfoArray[AcquisitionTime]); // 3

		dHeader.SetTagData(dSet, EVR_IS, DCM_ImagesInAcquisition.getGroup(), DCM_ImagesInAcquisition.getElement(), pInfo->m_strInfoArray[ImagesInAcquisition]); // 3
		dHeader.SetTagData(dSet, EVR_LT, DCM_ImageComments.getGroup(), DCM_ImageComments.getElement(), pInfo->m_strInfoArray[ImageComments]); // 3

		// duplicate. SetTagData(dSet, EVR_CS, DCM_LossyImageCompression.getGroup(), DCM_LossyImageCompression.getElement(), pInfo->m_strInfoArray[LossyImageCompression); // 3
		// Image Pixel C.7.6.3 M
		dHeader.SetTagData(dSet, EVR_CS, DCM_PresentationIntentType.getGroup(), DCM_PresentationIntentType.getElement(), L"FOR PRESENTATION"); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_DetectorType.getGroup(), DCM_DetectorType.getElement(), L"SCINTILLATOR"); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_SamplesPerPixel.getGroup(), DCM_SamplesPerPixel.getElement(), pInfo->m_strInfoArray[SamplesPerPixel]); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_PhotometricInterpretation.getGroup(), DCM_PhotometricInterpretation.getElement(), pInfo->m_strInfoArray[PhotometricInterpretation]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), pInfo->m_strInfoArray[Rows]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), pInfo->m_strInfoArray[Columns]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_BitsAllocated.getGroup(), DCM_BitsAllocated.getElement(), pInfo->m_strInfoArray[BitsAllocated]); // 1

		dHeader.SetTagData(dSet, EVR_US, DCM_BitsStored.getGroup(), DCM_BitsStored.getElement(), pInfo->m_strInfoArray[BitsStored]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_HighBit.getGroup(), DCM_HighBit.getElement(), pInfo->m_strInfoArray[HighBit]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_PixelRepresentation.getGroup(), DCM_PixelRepresentation.getElement(), pInfo->m_strInfoArray[PixelRepresentation]); // 1
		dHeader.SetTagData(dSet, EVR_IS, DCM_PixelAspectRatio.getGroup(), DCM_PixelAspectRatio.getElement(), pInfo->m_strInfoArray[PixelAspectRatio]); // 1C
		// DX Anatomy Imaged C.8.11.2 M
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageLaterality.getGroup(), DCM_ImageLaterality.getElement(), pInfo->m_strInfoArray[ImageLaterlity]); // 1
		// DX Image C.8.11.3 M
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageType.getGroup(), DCM_ImageType.getElement(), pInfo->m_strInfoArray[DICOMFILE::ImageType]); // 1
		//SetTagData(dSet, EVR_US, DCM_SamplesPerPixel.getGroup(), DCM_SamplesPerPixel.getElement(), im); // 1
		//SetTagData(dSet, EVR_CS, DCM_PhotometricInterpretation.getGroup(), DCM_PhotometricInterpretation.getElement(), im); // 1
		//SetTagData(dSet, EVR_US, DCM_BitsAllocated.getGroup(), DCM_BitsAllocated.getElement(), im); // 1
		//SetTagData(dSet, EVR_US, DCM_BitsStored.getGroup(), DCM_BitsStored.getElement(), im); // 1
		//SetTagData(dSet, EVR_US, DCM_HighBit.getGroup(), DCM_HighBit.getElement(), im); // 1
		//SetTagData(dSet, EVR_US, DCM_PixelRepresentation.getGroup(), DCM_PixelRepresentation.getElement(), im); // 1

		dHeader.SetTagData(dSet, EVR_US, DCM_PixelRepresentation.getGroup(), DCM_PixelRepresentation.getElement(), L"0"); // 1

		dHeader.SetTagData(dSet, EVR_CS, DCM_BurnedInAnnotation.getGroup(), DCM_BurnedInAnnotation.getElement(), L"NO"); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_PixelIntensityRelationship.getGroup(), DCM_PixelIntensityRelationship.getElement(), L"LIN"); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_PixelIntensityRelationshipSign.getGroup(), DCM_PixelIntensityRelationshipSign.getElement(), L"1"); // 1


		dHeader.SetTagData(dSet, EVR_DS, DCM_RescaleIntercept.getGroup(), DCM_RescaleIntercept.getElement(), L"0.000"); // 1
		dHeader.SetTagData(dSet, EVR_DS, DCM_RescaleSlope.getGroup(), DCM_RescaleSlope.getElement(), L"1.000"); // 1
		dHeader.SetTagData(dSet, EVR_LO, DCM_RescaleType.getGroup(), DCM_RescaleType.getElement(), L"US"); // 1


		dHeader.SetTagData(dSet, EVR_CS, DCM_LossyImageCompression.getGroup(), DCM_LossyImageCompression.getElement(), pInfo->m_strInfoArray[LossyImageCompression]); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_PresentationLUTShape.getGroup(), DCM_PresentationLUTShape.getElement(), L"IDENTITY"); // 1
		
		CString strCenter, strWidth;
		strCenter = pInfo->m_strInfoArray[WindowCenter];
		strWidth = pInfo->m_strInfoArray[WindowWidth];
		dHeader.SetTagData(dSet, EVR_DS, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), pInfo->m_strInfoArray[WindowCenter]); // 1C
		dHeader.SetTagData(dSet, EVR_DS, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), pInfo->m_strInfoArray[WindowWidth]); // 1C
		dHeader.SetTagData(dSet, EVR_DS, DCM_PixelSpacing.getGroup(), DCM_PixelSpacing.getElement(), pInfo->m_strInfoArray[PixelSpacing]); // 1
																															   // DX Detector C.8.11.4
		dHeader.SetTagData(dSet, EVR_DS, DCM_ImagerPixelSpacing.getGroup(), DCM_ImagerPixelSpacing.getElement(), pInfo->m_strInfoArray[ImagerPixelSpacing]); // 1
		/**/	dHeader.SetTagData(dSet, EVR_CS, DCM_DetectorType.getGroup(), DCM_DetectorType.getElement(), pInfo->m_strInfoArray[DetectorType]); // 1 DIRECT SCINTILLATOR

		dHeader.SetTagData(dSet, EVR_SH, DCM_DetectorID.getGroup(), DCM_DetectorID.getElement(), pInfo->m_strInfoArray[DetectorID]); //3
		dHeader.SetTagData(dSet, EVR_LT, DCM_DetectorMode.getGroup(), DCM_DetectorMode.getElement(), pInfo->m_strInfoArray[DetectorMode]); // 3
		dHeader.SetTagData(dSet, EVR_DA, DCM_DateOfLastCalibration.getGroup(), DCM_DateOfLastCalibration.getElement(), pInfo->m_strInfoArray[DateOfLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_TimeOfLastCalibration.getGroup(), DCM_TimeOfLastCalibration.getElement(), pInfo->m_strInfoArray[TimeOfLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_IS, DCM_ExposuresOnDetectorSinceLastCalibration.getGroup(), DCM_ExposuresOnDetectorSinceLastCalibration.getElement(), pInfo->m_strInfoArray[ExposuresOnDetectorSinceLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_IS, DCM_ExposuresOnDetectorSinceManufactured.getGroup(), DCM_ExposuresOnDetectorSinceManufactured.getElement(), pInfo->m_strInfoArray[ExposuresOnDetectorSinceManufactured]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_DetectorManufacturerName.getGroup(), DCM_DetectorManufacturerName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerName]); // 1
		dHeader.SetTagData(dSet, EVR_LO, DCM_DetectorManufacturerModelName.getGroup(), DCM_DetectorManufacturerModelName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerModelName]); // 1
		// Acquisition Context C.7.6.14 M - Think it is not mandatory
	}

	if (pData != NULL)
	{
		//SetTagData(dSet, EVR_US, DCM_PixelData.getGroup(), DCM_PixelData.getElement(), im); // 1C
		OFCondition cond = dSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);
		if (cond.good())
		{
			E_TransferSyntax xfer(EXS_LittleEndianExplicit);
			m_pDcmImage = new DicomImage(dSet, xfer);
			if (m_pDcmImage != NULL)
			{
				m_pDSet = dSet;
				m_nFrameCount = m_pDcmImage->getFrameCount();
				GetWinDIBfromDSet(m_pDSet, nWidth, nHeight, 0, 24);
				return TRUE;
			}
		}
	}

	delete dSet;
	return FALSE;
}

BOOL CUniImage::WriteDcmDataOriginal(CString strFileName, CImageInfo* pInfo, int nWidth, int nHeight, int nBytePerPixel)
{
	DcmDataset* dSet = NULL;
	CUniDcmHeader dHeader;
	dSet = new DcmDataset;
	void* pData = (void*)m_matRawOriginal.data;
	int nSize = nWidth* nHeight * nBytePerPixel;
	if (dSet != NULL)
	{
		dHeader.SetTagData(dSet, EVR_CS, DCM_SpecificCharacterSet.getGroup(), DCM_SpecificCharacterSet.getElement(), pInfo->m_strInfoArray[CharacterSet]); // sop class uid
																																						   // Patient C.7.1.1
		dHeader.SetTagData(dSet, EVR_PN, DCM_PatientName.getGroup(), DCM_PatientName.getElement(), pInfo->m_strInfoArray[PatientName]); // patient name 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_PatientID.getGroup(), DCM_PatientID.getElement(), pInfo->m_strInfoArray[PatientId]); // patient id 2
		dHeader.SetTagData(dSet, EVR_DA, DCM_PatientBirthDate.getGroup(), DCM_PatientBirthDate.getElement(), pInfo->m_strInfoArray[PatientBirthDate]); // patient birthdate 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_PatientSex.getGroup(), DCM_PatientSex.getElement(), pInfo->m_strInfoArray[PatientSex]); // patient sex 2
		dHeader.SetTagData(dSet, EVR_AS, DCM_PatientAge.getGroup(), DCM_PatientAge.getElement(), pInfo->m_strInfoArray[PatientAge]); // patient age 2
																																	 // Study
																																	 // General Study C.7.2.1
		dHeader.SetTagData(dSet, EVR_UI, DCM_StudyInstanceUID.getGroup(), DCM_StudyInstanceUID.getElement(), pInfo->m_strInfoArray[StudyInstanceUID]); // study instance UID 1
		dHeader.SetTagData(dSet, EVR_DA, DCM_StudyDate.getGroup(), DCM_StudyDate.getElement(), pInfo->m_strInfoArray[StudyDate]); // 2
		dHeader.SetTagData(dSet, EVR_TM, DCM_StudyTime.getGroup(), DCM_StudyTime.getElement(), pInfo->m_strInfoArray[StudyTime]); // 2
		dHeader.SetTagData(dSet, EVR_PN, DCM_ReferringPhysicianName.getGroup(), DCM_ReferringPhysicianName.getElement(), pInfo->m_strInfoArray[ReferringPhysicianName]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_StudyID.getGroup(), DCM_StudyID.getElement(), pInfo->m_strInfoArray[StudyID]); // 2
		dHeader.SetTagData(dSet, EVR_SH, DCM_AccessionNumber.getGroup(), DCM_AccessionNumber.getElement(), pInfo->m_strInfoArray[AccessionNumber]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_StudyDescription.getGroup(), DCM_StudyDescription.getElement(), pInfo->m_strInfoArray[StudyDescription]); // study desc
																																					   // General Series C.7.3.1
		dHeader.SetTagData(dSet, EVR_CS, DCM_Modality.getGroup(), DCM_Modality.getElement(), pInfo->m_strInfoArray[Modality]); // 1
		dHeader.SetTagData(dSet, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), pInfo->m_strInfoArray[SeriesInstanceUID]); // 1
		dHeader.SetTagData(dSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), pInfo->m_strInfoArray[SeriesNumber]); // 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_Laterality.getGroup(), DCM_Laterality.getElement(), pInfo->m_strInfoArray[Laterality]); // 2C L or R
		dHeader.SetTagData(dSet, EVR_DA, DCM_SeriesDate.getGroup(), DCM_SeriesDate.getElement(), pInfo->m_strInfoArray[SeriesDate]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_SeriesTime.getGroup(), DCM_SeriesTime.getElement(), pInfo->m_strInfoArray[SeriesTime]); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_PerformingPhysicianName.getGroup(), DCM_PerformingPhysicianName.getElement(), pInfo->m_strInfoArray[PerformingPhysicianName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_ProtocolName.getGroup(), DCM_ProtocolName.getElement(), pInfo->m_strInfoArray[ProtocolName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_SeriesDescription.getGroup(), DCM_SeriesDescription.getElement(), pInfo->m_strInfoArray[SeriesDescription]); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_OperatorsName.getGroup(), DCM_OperatorsName.getElement(), pInfo->m_strInfoArray[OperatorsName]); // 3
		CString strtmp;
		strtmp = pInfo->m_strInfoArray[BodyPartExamined];
		dHeader.SetTagData(dSet, EVR_CS, DCM_BodyPartExamined.getGroup(), DCM_BodyPartExamined.getElement(), pInfo->m_strInfoArray[BodyPartExamined]); // 3
		dHeader.SetTagData(dSet, EVR_PN, DCM_PatientPosition.getGroup(), DCM_PatientPosition.getElement(), pInfo->m_strInfoArray[PatientPosition]); // 2C
																																					// DX Series C.8.11.1 - Modality
																																					// Frame of reference C.7.4.1 U
																																					// General Equipment C.7.5.1 M
		dHeader.SetTagData(dSet, EVR_LO, DCM_Manufacturer.getGroup(), DCM_Manufacturer.getElement(), pInfo->m_strInfoArray[Manufacturer]); // 2
		dHeader.SetTagData(dSet, EVR_LO, DCM_InstitutionName.getGroup(), DCM_InstitutionName.getElement(), pInfo->m_strInfoArray[InstitutionName]); // 3
		dHeader.SetTagData(dSet, EVR_SH, DCM_StationName.getGroup(), DCM_StationName.getElement(), pInfo->m_strInfoArray[StationName]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_ManufacturerModelName.getGroup(), DCM_ManufacturerModelName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerModelName]); // 3
																																											  // General Image C.7.6.1 M
		dHeader.SetTagData(dSet, EVR_UI, DCM_SOPClassUID.getGroup(), DCM_SOPClassUID.getElement(), pInfo->m_strInfoArray[SOPClassUID]); // sop class uid
		dHeader.SetTagData(dSet, EVR_UI, DCM_SOPInstanceUID.getGroup(), DCM_SOPInstanceUID.getElement(), pInfo->m_strInfoArray[SOPInstanceUID]); // sop instance uid
		dHeader.SetTagData(dSet, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), pInfo->m_strInfoArray[InstanceNumber]); // 2
		dHeader.SetTagData(dSet, EVR_CS, DCM_PatientOrientation.getGroup(), DCM_PatientOrientation.getElement(), pInfo->m_strInfoArray[PatientOrientation]); // 2C
		dHeader.SetTagData(dSet, EVR_DA, DCM_ContentDate.getGroup(), DCM_ContentDate.getElement(), pInfo->m_strInfoArray[ContentDate]); // 2C
		dHeader.SetTagData(dSet, EVR_TM, DCM_ContentTime.getGroup(), DCM_ContentTime.getElement(), pInfo->m_strInfoArray[ContentTime]); // 2C
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageType.getGroup(), DCM_ImageType.getElement(), pInfo->m_strInfoArray[DICOMFILE::ImageType]); // 3

		dHeader.SetTagData(dSet, EVR_IS, DCM_AcquisitionNumber.getGroup(), DCM_AcquisitionNumber.getElement(), pInfo->m_strInfoArray[AcquisitionNumber]); // 3
		dHeader.SetTagData(dSet, EVR_DA, DCM_AcquisitionDate.getGroup(), DCM_AcquisitionDate.getElement(), pInfo->m_strInfoArray[AcquisitionDate]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_AcquisitionTime.getGroup(), DCM_AcquisitionTime.getElement(), pInfo->m_strInfoArray[AcquisitionTime]); // 3

		dHeader.SetTagData(dSet, EVR_IS, DCM_ImagesInAcquisition.getGroup(), DCM_ImagesInAcquisition.getElement(), pInfo->m_strInfoArray[ImagesInAcquisition]); // 3
		dHeader.SetTagData(dSet, EVR_LT, DCM_ImageComments.getGroup(), DCM_ImageComments.getElement(), pInfo->m_strInfoArray[ImageComments]); // 3

																																			  // duplicate. SetTagData(dSet, EVR_CS, DCM_LossyImageCompression.getGroup(), DCM_LossyImageCompression.getElement(), pInfo->m_strInfoArray[LossyImageCompression); // 3
																																			  // Image Pixel C.7.6.3 M
		dHeader.SetTagData(dSet, EVR_US, DCM_SamplesPerPixel.getGroup(), DCM_SamplesPerPixel.getElement(), pInfo->m_strInfoArray[SamplesPerPixel]); // 1
		dHeader.SetTagData(dSet, EVR_CS, DCM_PhotometricInterpretation.getGroup(), DCM_PhotometricInterpretation.getElement(), pInfo->m_strInfoArray[PhotometricInterpretation]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), pInfo->m_strInfoArray[Rows]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), pInfo->m_strInfoArray[Columns]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_BitsAllocated.getGroup(), DCM_BitsAllocated.getElement(), pInfo->m_strInfoArray[BitsAllocated]); // 1

		dHeader.SetTagData(dSet, EVR_US, DCM_BitsStored.getGroup(), DCM_BitsStored.getElement(), pInfo->m_strInfoArray[BitsStored]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_HighBit.getGroup(), DCM_HighBit.getElement(), pInfo->m_strInfoArray[HighBit]); // 1
		dHeader.SetTagData(dSet, EVR_US, DCM_PixelRepresentation.getGroup(), DCM_PixelRepresentation.getElement(), pInfo->m_strInfoArray[PixelRepresentation]); // 1
		dHeader.SetTagData(dSet, EVR_IS, DCM_PixelAspectRatio.getGroup(), DCM_PixelAspectRatio.getElement(), pInfo->m_strInfoArray[PixelAspectRatio]); // 1C
																																					   // DX Anatomy Imaged C.8.11.2 M
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageLaterality.getGroup(), DCM_ImageLaterality.getElement(), pInfo->m_strInfoArray[ImageLaterlity]); // 1
																																				   // DX Image C.8.11.3 M
		dHeader.SetTagData(dSet, EVR_CS, DCM_ImageType.getGroup(), DCM_ImageType.getElement(), pInfo->m_strInfoArray[DICOMFILE::ImageType]); // 1
																																			 //SetTagData(dSet, EVR_US, DCM_SamplesPerPixel.getGroup(), DCM_SamplesPerPixel.getElement(), im); // 1
																																			 //SetTagData(dSet, EVR_CS, DCM_PhotometricInterpretation.getGroup(), DCM_PhotometricInterpretation.getElement(), im); // 1
																																			 //SetTagData(dSet, EVR_US, DCM_BitsAllocated.getGroup(), DCM_BitsAllocated.getElement(), im); // 1
																																			 //SetTagData(dSet, EVR_US, DCM_BitsStored.getGroup(), DCM_BitsStored.getElement(), im); // 1
																																			 //SetTagData(dSet, EVR_US, DCM_HighBit.getGroup(), DCM_HighBit.getElement(), im); // 1
																																			 //SetTagData(dSet, EVR_US, DCM_PixelRepresentation.getGroup(), DCM_PixelRepresentation.getElement(), im); // 1

		dHeader.SetTagData(dSet, EVR_CS, DCM_LossyImageCompression.getGroup(), DCM_LossyImageCompression.getElement(), pInfo->m_strInfoArray[LossyImageCompression]); // 1
		dHeader.SetTagData(dSet, EVR_DS, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), pInfo->m_strInfoArray[WindowCenter]); // 1C
		dHeader.SetTagData(dSet, EVR_DS, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), pInfo->m_strInfoArray[WindowWidth]); // 1C
		dHeader.SetTagData(dSet, EVR_DS, DCM_PixelSpacing.getGroup(), DCM_PixelSpacing.getElement(), pInfo->m_strInfoArray[PixelSpacing]); // 1
																																		   // DX Detector C.8.11.4
		dHeader.SetTagData(dSet, EVR_DS, DCM_ImagerPixelSpacing.getGroup(), DCM_ImagerPixelSpacing.getElement(), pInfo->m_strInfoArray[ImagerPixelSpacing]); // 1
		/**/	dHeader.SetTagData(dSet, EVR_CS, DCM_DetectorType.getGroup(), DCM_DetectorType.getElement(), pInfo->m_strInfoArray[DetectorType]); // 1 DIRECT SCINTILLATOR

		dHeader.SetTagData(dSet, EVR_SH, DCM_DetectorID.getGroup(), DCM_DetectorID.getElement(), pInfo->m_strInfoArray[DetectorID]); //3
		dHeader.SetTagData(dSet, EVR_LT, DCM_DetectorMode.getGroup(), DCM_DetectorMode.getElement(), pInfo->m_strInfoArray[DetectorMode]); // 3
		dHeader.SetTagData(dSet, EVR_DA, DCM_DateOfLastCalibration.getGroup(), DCM_DateOfLastCalibration.getElement(), pInfo->m_strInfoArray[DateOfLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_TM, DCM_TimeOfLastCalibration.getGroup(), DCM_TimeOfLastCalibration.getElement(), pInfo->m_strInfoArray[TimeOfLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_IS, DCM_ExposuresOnDetectorSinceLastCalibration.getGroup(), DCM_ExposuresOnDetectorSinceLastCalibration.getElement(), pInfo->m_strInfoArray[ExposuresOnDetectorSinceLastCalibration]); // 3
		dHeader.SetTagData(dSet, EVR_IS, DCM_ExposuresOnDetectorSinceManufactured.getGroup(), DCM_ExposuresOnDetectorSinceManufactured.getElement(), pInfo->m_strInfoArray[ExposuresOnDetectorSinceManufactured]); // 3
		dHeader.SetTagData(dSet, EVR_LO, DCM_DetectorManufacturerName.getGroup(), DCM_DetectorManufacturerName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerName]); // 1
		dHeader.SetTagData(dSet, EVR_LO, DCM_DetectorManufacturerModelName.getGroup(), DCM_DetectorManufacturerModelName.getElement(), pInfo->m_strInfoArray[DetectorManufacturerModelName]); // 1
																																															  // Acquisition Context C.7.6.14 M - Think it is not mandatory
	}

	if (pData != NULL)
	{
		//SetTagData(dSet, EVR_US, DCM_PixelData.getGroup(), DCM_PixelData.getElement(), im); // 1C
		OFCondition cond = dSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);
		if (cond.good())
		{
			CStringA strFullPathA;
			const char * filename;

			strFullPathA = strFileName; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
			filename = strFullPathA;

			E_TransferSyntax xfer(EXS_LittleEndianExplicit);

			DcmFileFormat fileformat(dSet, TRUE);
			OFCondition cond;
			cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

			if (cond.bad())
			{
				delete dSet;
				return FALSE;
			}
			else
			{
				delete dSet;
				return TRUE;
			}
		}
	}

	delete dSet;
	return FALSE;
}
	//DcmFileFormat dFileFormat(dSet);
	//OFCondition ec = dFileFormat.error();
	//if (ec.bad()) {
	//	delete dSet;
	//	dSet = NULL;
	//	return dSet;
	//}

	//CStringA strDirectoryA;
	//strDirectoryA = strFilename;

	//OFFilename oFilename;
	//oFilename.set(strDirectoryA);

	//ec = dFileFormat.saveFile(oFilename, EXS_LittleEndianExplicit);

	//if (ec.bad()) {
	//	delete dSet;
	//	dSet = NULL;
	//	return dSet;
	//}
//
//void CUniImage::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	CStringA strValueA;
//	CLangCode lang;
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	strValueA = strValue;
//	if (EVR == EVR_SH || EVR == EVR_LO || EVR == EVR_UC || EVR == EVR_ST || EVR == EVR_LT || EVR == EVR_PN || EVR == EVR_UT)
//	{
//		// Adjust charactor encoding
//		char* pEncodeStr = lang.EncodeFromUTF16(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode, strValue);
//		strValueA = pEncodeStr;
//		delete[] pEncodeStr;
//	}
//	dSet->putAndInsertString(dTag, strValueA);
//}
//
//void CUniImage::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	dSet->putAndInsertSint32(dTag, nValue);
//}


int 	CUniImage::GetWinDIBfromDSet(DcmDataset* dSet, int nWidth, int nHeight, int nFrame, int nBitPerPixel)
{
	E_TransferSyntax xfer(EXS_LittleEndianExplicit);
	if (m_pDcmImage == NULL)
	{
		m_pDcmImage = new DicomImage(dSet, xfer);
	}
	if (m_pDcmImage->getStatus() != EIS_Normal)
	{
		CString str;
		str.Format(_T("Error : %d"), m_pDcmImage->getStatus());
		//AfxMessageBox(str);
		return FALSE;
	}
	
	m_pDcmImage->setWindow(m_nWLevel, m_nWWidth);
	m_pDcmImage->showOverlay(0, EMO_Default); // show all overlay
											//pDcmImage->flipImage(0, 1);

	int rcode, nByte = nBitPerPixel / 8, nLength = 0;
	void* pData = NULL;
	// For padding. below 3 lines come from inside of  createWindowDIB.
	const unsigned long col3 = static_cast<unsigned long>(nWidth) * nByte;
	// each line has to start at 32-bit-address, if 'padding' is true
	const int gap = static_cast<int>((4 - (col3 & 0x3)) & 0x3);
	const unsigned long count = (col3 + gap) * static_cast<unsigned long>(nHeight);

	//rcode = allocimage(m_pImageDes, nWidth+gap, nHeight, 24);
	int nWidth2 = ((nWidth * nByte) + gap) / nByte;
	rcode = allocimage(m_pImageDes, nWidth2, nHeight, nBitPerPixel);
	
	//rcode = allocimage(m_pImageDes, (nWidth * nByte) + gap, nHeight, nBitPerPixel);

	if (m_pImageDes->ibuff != NULL)
	{
		pData = m_pImageDes->ibuff;
	}
	nLength = m_pDcmImage->createWindowsDIB(pData, ((nWidth * 3) + gap) * nHeight, nFrame, nBitPerPixel, 1, 1);
	//if (nLength > 0)
	//{
	//	m_pImageDes->stx = 0;
	//	m_pImageDes->sty = 0;
	//	m_pImageDes->endx = nWidth -1;
	//	m_pImageDes->endy = nHeight -1;
	//	m_pImageDes->buffwidth = nWidth2*nHeight*nBitPerPixel;
	//	m_pImageDes->bmh.bmiHeader.biBitCount			= 24;
	//	m_pImageDes->bmh.bmiHeader.biSize				= sizeof(BITMAPINFOHEADER);
	//	m_pImageDes->bmh.bmiHeader.biPlanes			= 1;
	//	m_pImageDes->bmh.bmiHeader.biCompression	= BI_RGB;
	//	m_pImageDes->bmh.bmiHeader.biWidth			= nWidth;
	//	m_pImageDes->bmh.bmiHeader.biHeight			= nHeight;
	//	m_pImageDes->bmh.bmiHeader.biSizeImage		= 0;
	//	m_pImageDes->bmh.bmiHeader.biXPelsPerMeter = 0;
	//	m_pImageDes->bmh.bmiHeader.biYPelsPerMeter = 0;
	//	m_pImageDes->bmh.bmiHeader.biClrUsed			= 0;
	//	m_pImageDes->bmh.bmiHeader.biClrImportant	= 0;
	//}
	return nLength;
}

BOOL CUniImage::AllocRaw(int nResultType, int nWidth, int nHeight, int nType)
{
	switch (nResultType)
	{
	case IP_RAW_ORIGINAL:
		//m_matRaw = Mat(nHeight, nWidth, nType);
		m_matRaw.create(nHeight, nWidth, nType);
		
		break;
	case IP_CLAHE:
		//m_matRawClahe = Mat(nHeight, nWidth, nType);
		m_matRawClahe.create(nHeight, nWidth, nType);
		break;
	case IP_BACKUP:
		//m_matRawClahe = Mat(nHeight, nWidth, nType);
		m_matRawBackup.create(nHeight, nWidth, nType);
		break;
	case IP_MAG:
		//m_matRawClahe = Mat(nHeight, nWidth, nType);
		m_matMag.create(nHeight, nWidth, nType);
		break;
	case IP_TEMP:
		m_matRawTemp.create(nHeight, nWidth, nType);
		break;
	default:
		break;
	}
	return TRUE;
}

BOOL CUniImage::CLAHE(int nWidth, int nHeight, int nType, int nClipLimit)
{
	Ptr<cv::CLAHE> clahe = createCLAHE();
	clahe->setClipLimit(nClipLimit);

	//UMat dst(3016, 1776, CV_16UC1);
	//Mat dst(3016, 1776, CV_16UC1);
	//Mat dst = MAT(nWidth, nHeight, nType);
	AllocRaw(IP_CLAHE, nWidth, nHeight, nType);

	//RawImage.data
	//	RawImageU = RawImage.getUMat(cv::ACCESS_READ);

	DWORD tkStart = 0, tkEnd = 0, tkElapse = 0;
	tkStart = GetTickCount();


	//for (int i = 0; i < 200; i++)
	{
		//clahe->apply(RawImage, dst);
		clahe->apply(m_matRaw, m_matRawClahe);
	}


	tkEnd = GetTickCount();

	//imshow("lena_CLAHE", dst);

	//	vector<int> compression_params;
	//	compression_params.push_back(CV_IMWRITE_PNG_COMPRESSION);
	//	compression_params.push_back(9);
	//imwrite("D:\\ConsoleTest\\i413_1776_3016_CLAHE.png", dst, compression_params);

	tkElapse = tkEnd - tkStart;

	CString str;
	str.Format(L"CLAHE time : %d \n", tkElapse);
	OutputDebugString(str);

	return TRUE;
}

BOOL CUniImage::CreateRawOriginal()
{
	if (m_matRaw.empty() == FALSE)
	{
		m_matRaw.copyTo(m_matRawOriginal);

		return TRUE;
	}
	return FALSE;
}
BOOL CUniImage::CreateRawBackup()
{
	if (m_matRaw.empty() == FALSE)
	{
		m_matRaw.copyTo(m_matRawBackup);

		return TRUE;
	}
	return FALSE;
}
BOOL CUniImage::CreateRawTemp()
{
	if (m_matRaw.empty() == FALSE)
	{
		m_matRaw.copyTo(m_matRawTemp);

		return TRUE;
	}
	return FALSE;
}
BOOL CUniImage::RecreateDcmData(int nWidth, int nHeight, int nBytePerPixel, int nWWidth, int nWLevel)
{
	CUniDcmHeader dHeader;
	DcmElement* pEle = NULL;
	if (m_matRawBackup.empty() == FALSE)
	{
		//	m_matRaw.release();
		//	m_matRawBackup.copyTo(m_matRaw);

		void* pData = (void*)m_matRaw.data;
		int nSize = nWidth* nHeight * nBytePerPixel;

		if (pData != NULL)
		{
			CString strWidth, strHeight, strWCenter, strWWidth;
			strWidth.Format(L"%d", nWidth);
			strHeight.Format(L"%d", nHeight);

			strWCenter.Format(L"%d", nWLevel);
			strWWidth.Format(L"%d", nWWidth);

			pEle = m_pDSet->remove(DCM_Rows);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), strHeight); // 1

			pEle = m_pDSet->remove(DCM_Columns);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), strWidth); // 1

			pEle = m_pDSet->remove(DCM_WindowWidth);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), strWWidth); // 1

			pEle = m_pDSet->remove(DCM_WindowCenter);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), strWCenter); // 1

			pEle = m_pDSet->remove(DCM_PixelData);
			if (pEle != NULL) delete pEle; pEle = NULL;
			OFCondition cond = m_pDSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);

			if (cond.good())
			{
				DicomImage* pDcmImage = NULL;
				E_TransferSyntax xfer(EXS_LittleEndianExplicit);
				pDcmImage = new DicomImage(m_pDSet, xfer);
				if (pDcmImage != NULL)
				{
					// Delete imgdes
					if (m_pImageDes->ibuff != NULL)
					{
						freeimage(m_pImageDes);
					}
					// delete m_pImageDes;
					// Assign new DicomImage
					m_pDcmImage = pDcmImage;
					m_nFrameCount = m_pDcmImage->getFrameCount();
					GetWinDIBfromDSet(m_pDSet, nWidth, nHeight, 0, 24);

					if (m_pDcmImageTmp != NULL)
					{
						delete m_pDcmImageTmp;
						m_pDcmImageTmp = NULL;
					}

					return TRUE;
				}
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CUniImage::RecreateDcmData()
{
	if (RecreateDcmData(m_nOriWidth, m_nOriHeight, m_nBytePerPixel) == TRUE)
	{
		return TRUE;
	}
	return FALSE;
}

BOOL CUniImage::RecreateDcmData(int nWidth, int nHeight, int nBytePerPixel)
{
	CUniDcmHeader dHeader;
	DcmElement* pEle = NULL;
	CString strLog;
	if (m_matRawBackup.empty() == FALSE)
	{
	//	m_matRaw.release();
		if (m_matRaw.rows == 0 && m_matRaw.cols == 0)
		{
			//UniTrace(L"RecreateDcmData::m_matRaw.rows == 0 && m_matRaw.cols == 0\n");
			m_matRaw = m_matRawBackup.clone();
		}
	//	m_matRawBackup.copyTo(m_matRaw);

		void* pData = (void*)m_matRaw.data;
		int nSize = nWidth* nHeight * nBytePerPixel;
		strLog.Format(L"RecreateDcmData::nWidth %d, nHeight %d, nBytePerPixel %d, nSize %d\n", nWidth, nHeight, nBytePerPixel, nSize);
		UniTrace(strLog);
		if (pData != NULL)
		{
			CString strWidth, strHeight;
			strWidth.Format(L"%d", nWidth);
			strHeight.Format(L"%d", nHeight);

			pEle = m_pDSet->remove(DCM_Rows);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), strHeight); // 1
			
			pEle = m_pDSet->remove(DCM_Columns);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), strWidth); // 1

			pEle = m_pDSet->remove(DCM_PixelData);
			
			if (pEle != NULL)
			{
				UniTrace(L"RecreateDcmData::delete pEle; pEle = NULL;\n");
				delete pEle; pEle = NULL;
			}
			UniTrace(L"RecreateDcmData::m_pDSet->putAndInsertUint8Array\n");
			OFCondition cond = m_pDSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);
			strLog.Format(L"RecreateDcmData:: cond is %d, %s\n", cond.good(), cond.text());
			UniTrace(strLog);
			if (cond.good())
			{
				DicomImage* pDcmImage = NULL;
				E_TransferSyntax xfer(EXS_LittleEndianExplicit);
				pDcmImage = new DicomImage(m_pDSet, xfer);
				if (pDcmImage != NULL)
				{
					// Delete imgdes
					if (m_pImageDes->ibuff != NULL)
					{
						freeimage(m_pImageDes);
					}
					// delete m_pImageDes;
					// Assign new DicomImage
					if (m_pDcmImage != NULL)
					{
						delete m_pDcmImage;
						m_pDcmImage = NULL;
						if (m_pDcmImageTmp != NULL)
						{
							delete m_pDcmImageTmp;
							m_pDcmImageTmp = NULL;
						}
					}
					m_pDcmImage = pDcmImage;
					m_nFrameCount = m_pDcmImage->getFrameCount();
					GetWinDIBfromDSet(m_pDSet, nWidth, nHeight, 0, 24);
					return TRUE;
				}
			}
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CUniImage::ReplaceTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue)
{
	DcmTag dTag;
	DcmVR  dVR;
	CStringA strValueA;
	DcmElement* pEle = NULL;
	dVR.setVR(EVR);
	dTag.setVR(dVR);
	dTag.setGroup(uGroup);
	dTag.setElement(uElement);
	strValueA = strValue;
	if (dSet != NULL)
	{
		pEle = dSet->remove(dTag);
		if (pEle != NULL) delete pEle; pEle = NULL;
		dSet->putAndInsertString(dTag, strValueA);
	}
	else
	{
		if (m_pDSet != NULL)
		{
			pEle = m_pDSet->remove(dTag);
			if (pEle != NULL) delete pEle; pEle = NULL;
			m_pDSet->putAndInsertString(dTag, strValueA);
		}
	}
	return TRUE;
}

BOOL CUniImage::ReplaceTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue)
{
	DcmTag dTag;
	DcmVR  dVR;
	DcmElement* pEle = NULL;
	dVR.setVR(EVR);
	dTag.setVR(dVR);
	dTag.setGroup(uGroup);
	dTag.setElement(uElement);
	if (dSet != NULL)
	{
		pEle = dSet->remove(dTag);
		if (pEle != NULL) delete pEle; pEle = NULL;
		dSet->putAndInsertSint32(dTag, nValue);
	}
	else
	{
		if (m_pDSet != NULL)
		{
			pEle = m_pDSet->remove(dTag);
			if (pEle != NULL) delete pEle; pEle = NULL;
			m_pDSet->putAndInsertSint32(dTag, nValue);
		}
	}
	return TRUE;
}
BOOL CUniImage::ReplaceTagData(DcmDataset* dSet, DcmTag dTag, CString strValue)
{
	CStringA strValueA;
	strValueA = strValue;
	DcmElement* pEle = NULL;
	if (dSet != NULL)
	{
		pEle = dSet->remove(dTag);
		if (pEle != NULL) delete pEle; pEle = NULL;
		dSet->putAndInsertString(dTag, strValueA);
	}
	else
	{
		if (m_pDSet != NULL)
		{
			pEle = m_pDSet->remove(dTag);
			if (pEle != NULL) delete pEle; pEle = NULL;
			m_pDSet->putAndInsertString(dTag, strValueA);
		}
	}
	return TRUE;
}
BOOL CUniImage::ReplaceTagData(DcmDataset* dSet, DcmTag dTag, int nValue)
{
	CUniDcmHeader dHeader;
	DcmElement* pEle = NULL;
	if (dSet != NULL)
	{
		pEle = dSet->remove(dTag);
		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(dSet, EVR_IS, dTag.getGroup(), dTag.getElement(), nValue);
		//dSet->putAndInsertSint32(dTag, nValue);
	}
	else
	{
		if (m_pDSet != NULL)
		{
			pEle = m_pDSet->remove(dTag);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_IS, dTag.getGroup(), dTag.getElement(), nValue);
			//m_pDSet->putAndInsertSint32(dTag, nValue, );
		}
	}
	return TRUE;
}
BOOL CUniImage::ReplaceDemographicEle(CString strTag, CString strValue)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		oldpos = pos;
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO)
			{
				CADemographicInfo* pDemographic = (CADemographicInfo*)pAnnot;

				POSITION pos = NULL;
				pos = pDemographic->m_DemoEleList.GetHeadPosition();
				while (pos)
				{
					CDemographicElement* pDemoEle = (CDemographicElement*)pDemographic->m_DemoEleList.GetNext(pos);
					if (pDemoEle->m_strTag == strTag)
					{
						CString strValue2;
						strValue2.Format(L"%s:%d", pDemoEle->m_strDesc, strValue);
						pDemoEle->m_strValue = strValue2;
						break;
					}
				}
				break;
			}
		}
	}
	return TRUE;
}
BOOL CUniImage::ReplaceDemographicEle(CString strTag, int nValue)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		oldpos = pos;
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO)
			{
				CADemographicInfo* pDemographic = (CADemographicInfo*)pAnnot;

				POSITION pos = NULL;
				pos = pDemographic->m_DemoEleList.GetHeadPosition();
				while (pos)
				{
					CDemographicElement* pDemoEle = (CDemographicElement*)pDemographic->m_DemoEleList.GetNext(pos);
					if (pDemoEle->m_strTag == strTag)
					{
						CString strValue;
						strValue.Format(L"%s:%d", pDemoEle->m_strDesc,  nValue);
						pDemoEle->m_strValue = strValue;
						break;
					}
				}
				break;
			}
		}
	}
	return TRUE;
}

BOOL CUniImage::LoadThumbnailJPG(CString strPath)
{
	JpegData jdat;
	int rcode;
	
	// Get info on the file we're to load 
	rcode = jpeginfo(strPath, &jdat);
	if (rcode != NO_ERROR) { // Fill structure 
		UniTrace(L"Thumbnail (JPG) Load Fail.(Err Code:%d for file structure, Path:%s)\n", rcode, strPath);
		return FALSE;
	}
	if (m_pImageDes->ibuff != NULL)
	{
		freeimage(m_pImageDes);
		m_pImageDes->ibuff = NULL;
	}

	// Allocate space for an image
	rcode = allocimage(m_pImageDes, (int)jdat.width, (int)jdat.length,
		jdat.vbitcount);
	if (rcode != NO_ERROR) {
		UniTrace(L"Thumbnail (JPG) Load Fail.(Err Code:%d for alloc memory, Path:%s)\n", rcode, strPath);
		return FALSE;
	}

	// Load image 
	rcode = loadjpg(strPath, m_pImageDes);
	if (rcode != NO_ERROR) {
		freeimage(m_pImageDes); // Free image on error
		UniTrace(L"Thumbnail (JPG) Load Fail.(Err Code:%d for load image, Path:%s)\n", rcode, strPath);
		return FALSE;
	}
	m_nOriWidth = (int)jdat.width;
	m_nOriHeight = (int)jdat.length;

	return TRUE;
}

BOOL CUniImage::FreeImgDes()
{
	if (m_pImageDes != NULL)
	{
		freeimage(m_pImageDes);
		if (m_pImageDes->ibuff != NULL)
		{
			freeimage(m_pImageDes);
		}
	}
	if (m_pImageDesMag != NULL)
	{
		freeimage(m_pImageDesMag);
		if (m_pImageDesMag->ibuff != NULL)
		{
			freeimage(m_pImageDesMag);
		}
	}

	if (m_pImageDesTmp != NULL)
	{
		freeimage(m_pImageDesTmp);
		if (m_pImageDesTmp->ibuff != NULL)
		{
			freeimage(m_pImageDesTmp);
		}
	}
	return TRUE;
}

BOOL CUniImage::ApplyImageManipulation(BOOL bWriteMarking)
{
	BOOL bApply = FALSE;

	CPoint ptCenter(0, 0);
	if (m_fZoomRate != 1.0)
	{
		ptCenter.x = m_rtZoomDisplay.left + (m_rtZoomDisplay.Width() / 2);
		ptCenter.y = m_rtZoomDisplay.top + (m_rtZoomDisplay.Height() / 2);
		ptCenter.x += (m_fPanMoveX * m_fZoomRate);
		ptCenter.y += (m_fPanMoveY * m_fZoomRate);
	}
	else
	{
		ptCenter.x = m_rtDisplay.left + (m_rtDisplay.Width() / 2);
		ptCenter.y = m_rtDisplay.top + (m_rtDisplay.Height() / 2);
		ptCenter.x += (m_fPanMoveX * m_fZoomRate);
		ptCenter.y += (m_fPanMoveY * m_fZoomRate);
	}
	int nCount = 0;

	m_bFlip = FALSE;
	m_bReverse = FALSE;

	 nCount = m_vImgHist.size();
	if (nCount > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			CImgHist imgHist = m_vImgHist[i];
			int nIM = imgHist.GetType();
			if (nIM == IDT_FLIP)
			{
				//int nCount = 0;
				//nCount = m_AnnotManager.m_Annotation.GetCount();
				//POSITION pos = NULL;
				//pos = m_AnnotManager.m_Annotation.GetHeadPosition();
				//while (pos)
				//{
				//	CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
				//	if (pAnnot->m_nObjectType == IDT_MARKING)
				//	{
				//		CAMarking* pMarking = (CAMarking*)pAnnot;
				//		if (imgHist.IsRotate() == TRUE)
				//		{
				//			pMarking->m_ptStart = Reverse(pMarking->m_ptStart, ptCenter);
				//			pMarking->m_ptEnd = Reverse(pMarking->m_ptEnd, ptCenter);
				//		}
				//		else
				//		{
				//			pMarking->m_ptStart = Flip(pMarking->m_ptStart, ptCenter);
				//			pMarking->m_ptEnd = Flip(pMarking->m_ptEnd, ptCenter);
				//		}
				//	}
				//}
				FlipRaw(IP_RAW_ORIGINAL);
				//FlipRaw(IP_BACKUP);
			}
			else if (nIM == IDT_REVERSE)
			{
				//int nCount = 0;
				//nCount = m_AnnotManager.m_Annotation.GetCount();
				//POSITION pos = NULL;
				//pos = m_AnnotManager.m_Annotation.GetHeadPosition();
				//while (pos)
				//{
				//	CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
				//	if (pAnnot->m_nObjectType == IDT_MARKING)
				//	{
				//		CAMarking* pMarking = (CAMarking*)pAnnot;
				//		if (imgHist.IsRotate() == TRUE)
				//		{
				//			pMarking->m_ptStart = Flip(pMarking->m_ptStart, ptCenter);
				//			pMarking->m_ptEnd = Flip(pMarking->m_ptEnd, ptCenter);
				//		}
				//		else
				//		{
				//			pMarking->m_ptStart = Reverse(pMarking->m_ptStart, ptCenter);
				//			pMarking->m_ptEnd = Reverse(pMarking->m_ptEnd, ptCenter);
				//		}
				//	}
				//}
				ReverseRaw(IP_RAW_ORIGINAL);
				//ReverseRaw(IP_BACKUP);
			}
			else if (nIM == IDT_ROTATE)
			{
//				int nCount = 0;
//				nCount = m_AnnotManager.m_Annotation.GetCount();
//				POSITION pos = NULL;
//				pos = m_AnnotManager.m_Annotation.GetHeadPosition();
////				m_AnnotManager.RotateAnnot(ptCenter);
//				while (pos)
//				{
//					CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
//					if (pAnnot->m_nObjectType == IDT_MARKING)
//					{
//						CAMarking* pMarking = (CAMarking*)pAnnot;
//						pMarking->m_ptRealStart = pMarking->RewindCoordinateFixCurrent(pMarking->m_ptStart);
//						pMarking->m_ptRealEnd = pMarking->RewindCoordinateFixCurrent(pMarking->m_ptEnd);
//						//pMarking->m_ptStart = RotatePoint(pMarking->m_ptStart, ptCenter, 90.0);
//						//pMarking->m_ptEnd = RotatePoint(pMarking->m_ptEnd, ptCenter, 90.0);
//					}
//				}
				RotateRaw(IP_RAW_ORIGINAL);
				//RotateRaw(IP_BACKUP);
			}
			else if (nIM = IDT_ROTATE_COUNTER)
			{
				//int nCount = 0;
				//nCount = m_AnnotManager.m_Annotation.GetCount();
				//POSITION pos = NULL;
				//////m_AnnotManager.RotateCAnnot(ptCenter);
				//pos = m_AnnotManager.m_Annotation.GetHeadPosition();
				//while (pos)
				//{
				//	CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
				//	if (pAnnot->m_nObjectType == IDT_MARKING)
				//	{
				//		CAMarking* pMarking = (CAMarking*)pAnnot;

				//		pMarking->m_ptRealStart = pMarking->RewindCoordinateFixCurrent(pMarking->m_ptStart);
				//		pMarking->m_ptRealEnd = pMarking->RewindCoordinateFixCurrent(pMarking->m_ptEnd);
				//		//pMarking->m_ptStart = RotatePoint(pMarking->m_ptStart, ptCenter, -90.0);
				//		//pMarking->m_ptEnd = RotatePoint(pMarking->m_ptEnd, ptCenter, -90.0);
				//	}
				//}
				RotateCRaw(IP_RAW_ORIGINAL);
				//RotateCRaw(IP_BACKUP);
			}
		}
		
		bApply = TRUE;
	}

//	BOOL bApply = FALSE;
	if (bWriteMarking == TRUE)
	{
		POSITION pos = NULL;
		pos = m_AnnotManager.m_Annotation.GetHeadPosition();
		while (pos)
		{
			CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
			if (pAnnot->m_nObjectType == IDT_MARKING)
			{
				CAMarking* pMarking = (CAMarking*)pAnnot;
				DrawMarking(pMarking);
				bApply = TRUE;
			}
			if (pAnnot->m_nObjectType == IDT_ARROW)
			{
				CAArrow* pArrow = (CAArrow*)pAnnot;
				DrawArrow(pArrow);
			}
		}
		DeleteAnnotationType(IDT_MARKING);
		DeleteAnnotationType(IDT_ARROW);
	}
	
	//ApplyImagemanipulationToBackup();


	m_vImgHist.clear();

	return bApply;
}

BOOL CUniImage::ApplyMarking()
{
	BOOL bApply = FALSE;
	POSITION pos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot->m_nObjectType == IDT_MARKING)
		{
			CAMarking* pMarking = (CAMarking*)pAnnot;
			DrawMarking(pMarking);
			bApply = TRUE;
		}
		if (pAnnot->m_nObjectType == IDT_ARROW)
		{
			CAArrow* pArrow = (CAArrow*)pAnnot;
			DrawArrow(pArrow);
		}
	}
	
	//DeleteAnnotationType(IDT_MARKING);

	return bApply;
}

BOOL CUniImage::RefreshDataset()
{
	CUniDcmHeader dHeader;
	if (m_matRaw.empty() == FALSE)
	{
		void* pData = (void*)m_matRaw.data;
		int nSize = m_nOriWidth* m_nOriHeight * m_nBytePerPixel;
		DcmElement* pEle = NULL;
		if (pData != NULL)
		{
			CString strWidth, strHeight;
			strWidth.Format(L"%d", m_nOriWidth);
			strHeight.Format(L"%d", m_nOriHeight);

			pEle = m_pDSet->remove(DCM_Rows);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), strHeight); // 1

			pEle = m_pDSet->remove(DCM_Columns);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), strWidth); // 1

			pEle = m_pDSet->remove(DCM_PixelData);
			if (pEle != NULL) delete pEle; pEle = NULL;
			OFCondition cond = m_pDSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);

			if (cond.good())
			{

				
				return TRUE;
				//DicomImage* pDcmImage = NULL;
				//E_TransferSyntax xfer(EXS_LittleEndianExplicit);
				//pDcmImage = new DicomImage(m_pDSet, xfer);
				//if (pDcmImage != NULL)
				//{
				//	// Delete imgdes
				//	if (m_pImageDes->ibuff != NULL)
				//	{
				//		freeimage(m_pImageDes);
				//	}
				//	// delete m_pImageDes;
				//	// Assign new DicomImage
				//	m_pDcmImage = pDcmImage;
				//	m_nFrameCount = m_pDcmImage->getFrameCount();
				//	GetWinDIBfromDSet(m_pDSet, nWidth, nHeight, 0, 24);
				//	return TRUE;
				//}
			}
			else
				return FALSE;
		}
		return FALSE;
	}
	return FALSE;
}
BOOL CUniImage::RefreshDataset(CSeries* pSeries)
{
	CUniDcmHeader dHeader;
	CString strSeriesNo;
	if (m_matRaw.empty() == FALSE)
	{
		void* pData = (void*)m_matRaw.data;
		int nSize = m_nOriWidth* m_nOriHeight * m_nBytePerPixel;
		DcmElement* pEle = NULL;
		if (pData != NULL)
		{
			CString strWidth, strHeight;
			strWidth.Format(L"%d", m_nOriWidth);
			strHeight.Format(L"%d", m_nOriHeight);

			pEle = m_pDSet->remove(DCM_Rows);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Rows.getGroup(), DCM_Rows.getElement(), strHeight); // 1

			pEle = m_pDSet->remove(DCM_Columns);
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_US, DCM_Columns.getGroup(), DCM_Columns.getElement(), strWidth); // 1

			//pEle = m_pDSet->remove(DCM_SeriesNumber);
			//if (pEle != NULL) delete pEle; pEle = NULL;
			//strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
			//dHeader.SetTagData(m_pDSet, EVR_IS, DCM_Columns.getGroup(), DCM_Columns.getElement(), strSeriesNo); // 1

			pEle = m_pDSet->remove(DCM_PixelData);
			if (pEle != NULL) delete pEle; pEle = NULL;
			OFCondition cond = m_pDSet->putAndInsertUint8Array(DCM_PixelData, OFreinterpret_cast(Uint8*, pData), nSize);

			if (cond.good())
			{


				return TRUE;
				//DicomImage* pDcmImage = NULL;
				//E_TransferSyntax xfer(EXS_LittleEndianExplicit);
				//pDcmImage = new DicomImage(m_pDSet, xfer);
				//if (pDcmImage != NULL)
				//{
				//	// Delete imgdes
				//	if (m_pImageDes->ibuff != NULL)
				//	{
				//		freeimage(m_pImageDes);
				//	}
				//	// delete m_pImageDes;
				//	// Assign new DicomImage
				//	m_pDcmImage = pDcmImage;
				//	m_nFrameCount = m_pDcmImage->getFrameCount();
				//	GetWinDIBfromDSet(m_pDSet, nWidth, nHeight, 0, 24);
				//	return TRUE;
				//}
			}
			else
				return FALSE;
		}
		return FALSE;
	}
	return FALSE;
}
BOOL CUniImage::FlipRaw(int nType)
{
	switch (nType)
	{
	case IP_RAW_ORIGINAL:
		cv::flip(m_matRaw, m_matRaw, 0);
		cv::flip(m_matRawBackup, m_matRawBackup, 0);
		//m_bFlip != m_bFlip;
		break;
	case IP_CLAHE:
		cv::flip(m_matRawClahe, m_matRawClahe, 0);
		break;
	case IP_BACKUP:
		cv::flip(m_matRawBackup, m_matRawBackup, 0);
		break;
	case IP_MAG:
		cv::flip(m_matMag, m_matMag, 0);
		break;
	default:
		break;
	}
	return TRUE;
}

BOOL CUniImage::ReverseRaw(int nType)
{
	switch (nType)
	{
	case IP_RAW_ORIGINAL:
		cv::flip(m_matRaw, m_matRaw, 1);
		cv::flip(m_matRawBackup, m_matRawBackup, 1);
		//m_bReverse = !m_bReverse;
		break;
	case IP_CLAHE:
		cv::flip(m_matRawClahe, m_matRawClahe, 1);
		break;
	case IP_BACKUP:
		cv::flip(m_matRawBackup, m_matRawBackup, 1);
		break;
	case IP_MAG:
		cv::flip(m_matMag, m_matMag, 1);
		break;
	default:
		break;
	}
	return TRUE;
}

BOOL CUniImage::RotateRaw(int nType)
{
	Mat matRawTemp;

	int nTemp = m_nOriWidth;
	m_nOriWidth = m_nOriHeight;
	m_nOriHeight = nTemp;

	switch (nType)
	{
	case IP_RAW_ORIGINAL:
		m_matRaw.copyTo(matRawTemp);
		m_matRaw.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRaw, ROTATE_90_CLOCKWISE);

		m_matRawBackup.copyTo(matRawTemp);
		m_matRawBackup.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawBackup, ROTATE_90_CLOCKWISE);

		m_RotateAngle.Rotate90();
		break;
	case IP_CLAHE:
		m_matRawClahe.copyTo(matRawTemp);
		m_matRawClahe.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawClahe, ROTATE_90_CLOCKWISE);
		break;
	case IP_BACKUP:
		m_matRawBackup.copyTo(matRawTemp);
		m_matRawBackup.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawBackup, ROTATE_90_CLOCKWISE);
		break;
	case IP_MAG:
		m_matMag.copyTo(matRawTemp);
		m_matMag.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matMag, ROTATE_90_CLOCKWISE);
		break;
	default:
		break;
	}
	return TRUE;
}

BOOL CUniImage::RotateCRaw(int nType)
{
	Mat matRawTemp;

	int nTemp = m_nOriWidth;
	m_nOriWidth = m_nOriHeight;
	m_nOriHeight = nTemp;

	switch (nType)
	{
	case IP_RAW_ORIGINAL:
		m_matRaw.copyTo(matRawTemp);
		m_matRaw.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRaw, ROTATE_90_COUNTERCLOCKWISE);

		m_matRawBackup.copyTo(matRawTemp);
		m_matRawBackup.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawBackup, ROTATE_90_COUNTERCLOCKWISE);

		m_RotateAngle.Rotate90C();
		break;
	case IP_CLAHE:
		m_matRawClahe.copyTo(matRawTemp);
		m_matRawClahe.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawClahe, ROTATE_90_COUNTERCLOCKWISE);
		break;
	case IP_BACKUP:
		m_matRawBackup.copyTo(matRawTemp);
		m_matRawBackup.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matRawBackup, ROTATE_90_COUNTERCLOCKWISE);		
		break;
	case IP_MAG:
		m_matMag.copyTo(matRawTemp);
		m_matMag.release();
		AllocRaw(nType, m_nOriWidth, m_nOriHeight, CV_16UC1);
		cv::rotate(matRawTemp, m_matMag, ROTATE_90_COUNTERCLOCKWISE);
		break;
	default:
		break;
	}
	return TRUE;
}
void CUniImage::DrawArrow(CAArrow* pArrow)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	int nMarkingColor = m_nWLevel * 2;

	CRect rtReal = CalRealLocNotNormalize(pArrow->m_ptStart, pArrow->m_ptEnd);

	CPoint ptStart(0, 0), ptEnd(0, 0);
	ptStart = rtReal.TopLeft();
	ptEnd = rtReal.BottomRight();

	Scalar colorArrow(nMarkingColor, nMarkingColor, nMarkingColor);

	arrowedLine(m_matRaw, cv::Point(ptStart.x, ptStart.y), cv::Point(ptEnd.x, ptEnd.y), colorArrow, 10, 8, 0, 0.15);
}

void CUniImage::DrawMarking(CAMarking* pMarking)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	//int nMarkingColor = pBox->m_pUserProfile->m_VD.m_nMarkingGrayLevel;
	int nMarkingColor = m_nWLevel * 2;
	int nTextHeight = pMarking->m_nTextHeight;
	CString strText = pMarking->m_strText;

	int fontFace = FONT_HERSHEY_SIMPLEX, thickness = 7, baseline = 0;
	double fontScale = 1, fontScaleX = 1, fontScaleY = 1, fontScaleText = 1, dTextHeight = 1.0;
	dTextHeight = nTextHeight;
	dTextHeight /= m_fDisplayRate;
	nTextHeight = dTextHeight;
	CStringA strTextA;
	strTextA = strText;
	String text;
	text = strTextA;
	
	CRect rtReal = CalRealLoc(pMarking->m_ptStart, pMarking->m_ptEnd);
	
	Rect rt(rtReal.left, rtReal.top,rtReal.Width(), rtReal.Height());
	Scalar colorRect(50, 50, 50), colorText(nMarkingColor, nMarkingColor, nMarkingColor);

	// draw the box
	// rectangle(m_matRaw, rt, colorRect, FILLED);

	// Get the drawn size of text scale.
	Size textSize = getTextSize(text, fontFace, fontScale, thickness, &baseline);
	
	fontScaleX = ((double)rtReal.Width() * 9 / 10) / ((double)textSize.width) * 0.75;
	fontScaleY = ((double)rtReal.Height()* 9 / 10) / ((double)textSize.height) * 0.75;
	fontScaleText = (double)nTextHeight / ((double)textSize.height) * 0.65;
//	if (fontScaleX > fontScaleY) // Use Y Scale.
	{
		//textSize = getTextSize(text, fontFace, fontScaleY, thickness, &baseline);
		textSize = getTextSize(text, fontFace, fontScaleText, thickness, &baseline);
		int textDistX = rt.width - textSize.width;
		int textDistY = rt.height - textSize.height;

		cv::Point textOrg;
		textOrg = rt.tl();
		textOrg.x += (textDistX / 2);
		textOrg.y += textSize.height + (textDistY / 2);

		//thickness *= (fontScaleY/2);
		thickness *= (fontScaleText / 2);
		if (thickness > 90) thickness = 90;
		// then put the text itself
		//putText(m_matRaw, text, textOrg, fontFace, fontScaleY, colorText, thickness, 8);
		putText(m_matRaw, text, textOrg, fontFace, fontScaleText, colorText, thickness, 8);
		
		//cv::Scalar color(255, 255, 255);
		//putTextK(m_matRaw, pMarking->m_strText, &pMarking->m_Font, rtReal, nTextHeight, textOrg, color);
	}
	//else // fontScaleY > fontScaleX
	//{
	//	textSize = getTextSize(text, fontFace, fontScaleX, thickness, &baseline);
	//	int textDistX = rt.width - textSize.width;
	//	int textDistY = rt.height - textSize.height;

	//	cv::Point textOrg;
	//	textOrg = rt.tl();
	//	textOrg.x += (textDistX / 2);
	//	textOrg.y += textSize.height + (textDistY / 2);

	//	thickness *= (fontScaleX/2);

	//	if (thickness > 90) thickness = 90;
	//	// then put the text itself
	//	putText(m_matRaw, text, textOrg, fontFace, fontScaleX, colorText, thickness, 8);
	//}
}

CRect CUniImage::CalRealLoc(CPoint ptDispLt, CPoint ptDispRb)
{
	CRect rtReturn;
	// normalize pointer as left top to right bottom;
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	CPoint lt(0, 0), rb(0, 0);
	//if (bReal == TRUE)
	//{
	//	lt = ptStart;
	//	rb = ptEnd;
	//}
	//else
	{
		lt = RewindCoordinate(ptDispLt, TRUE);
		rb = RewindCoordinate(ptDispRb, TRUE);
	}
	NormalizePointer(&lt, &rb);

	// get the image matched point as 0, 0 base.
	CPoint ptDiff(0, 0);
	CRect  rtImage;

	//int nImageHeight = m_pImageDes->endy;

	if (m_bZoom) { rtImage = m_rtZoomDisplay; }
	else { rtImage = m_rtDisplay; }

	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	CPoint pt1, pt2;

	pt1.x = rtImage.left; 		pt1.y = rtImage.top;
	pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

	m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
	m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

	pt1 = RewindCoordinate(pt1, TRUE);
	pt2 = RewindCoordinate(pt2, TRUE);

	NormalizePointer(&pt1, &pt2);

	ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
	lt -= ptDiff;		rb -= ptDiff;

	rtReturn.left = lt.x;
	rtReturn.top = lt.y;
	rtReturn.right = rb.x;
	rtReturn.bottom = rb.y;

	return rtReturn;
}

CRect CUniImage::CalRealLocNotNormalize(CPoint ptDispLt, CPoint ptDispRb)
{
	CRect rtReturn;
	// normalize pointer as left top to right bottom;
	int x1 = 0, x2 = 0, y1 = 0, y2 = 0;
	CPoint lt(0, 0), rb(0, 0);
	//if (bReal == TRUE)
	//{
	//	lt = ptStart;
	//	rb = ptEnd;
	//}
	//else
	{
		lt = RewindCoordinate(ptDispLt, TRUE);
		rb = RewindCoordinate(ptDispRb, TRUE);
	}
	//NormalizePointer(&lt, &rb);

	// get the image matched point as 0, 0 base.
	CPoint ptDiff(0, 0);
	CRect  rtImage;

	//int nImageHeight = m_pImageDes->endy;

	if (m_bZoom) { rtImage = m_rtZoomDisplay; }
	else { rtImage = m_rtDisplay; }

	rtImage = ApplyRotate(rtImage);
	rtImage = ApplyPan(rtImage);

	CPoint pt1, pt2;

	pt1.x = rtImage.left; 		pt1.y = rtImage.top;
	pt2.x = rtImage.right;  	pt2.y = rtImage.bottom;

	m_ptImageCenter.x = rtImage.left + rtImage.Width() / 2;
	m_ptImageCenter.y = rtImage.top + rtImage.Height() / 2;

	pt1 = RewindCoordinate(pt1, TRUE);
	pt2 = RewindCoordinate(pt2, TRUE);

	//NormalizePointer(&pt1, &pt2);

	ptDiff.x = pt1.x;	ptDiff.y = pt1.y;
	lt -= ptDiff;		rb -= ptDiff;

	rtReturn.left = lt.x;
	rtReturn.top = lt.y;
	rtReturn.right = rb.x;
	rtReturn.bottom = rb.y;

	return rtReturn;
}
BOOL CUniImage::CreateRawFromDcm()
{
	CString strReturn;
	// Check internal data type and get pointer.
	Uint8*  pDataUint8 = NULL;		Sint8*  pDataSint8 = NULL;
	Uint16* pDataUint16 = NULL;		Sint16* pDataSint16 = NULL;
	Uint32* pDataUint32 = NULL;		Sint32* pDataSint32 = NULL;

	Sint16 sData = 0;
	Uint16 uData = 0;
	if (m_pDcmImage != NULL)
	{
		int nEP_Representation = (m_pDcmImage->getInterData())->getRepresentation();

		switch (nEP_Representation)
		{
		case EPR_Uint8:
			pDataUint8 = (Uint8*)(m_pDcmImage->getInterData())->getData();
			break;
		case EPR_Sint8:
			pDataSint8 = (Sint8*)(m_pDcmImage->getInterData())->getData();
			break;
		case EPR_Uint16:
			pDataUint16 = (Uint16*)(m_pDcmImage->getInterData())->getData();
			//pDicom->setMinMaxWindow();
			//pDataSint16 = (Sint16*)(pDicom->getOutputData());
			break;
		case EPR_Sint16:
			pDataSint16 = (Sint16*)(m_pDcmImage->getInterData())->getData();
			//pDicom->setMinMaxWindow();
			//pDataSint16 = (Sint16*)(pDicom->getOutputData());
			break;
		case EPR_Uint32:
			pDataUint32 = (Uint32*)(m_pDcmImage->getInterData())->getData();
			break;
		case EPR_Sint32:
			pDataSint32 = (Sint32*)(m_pDcmImage->getInterData())->getData();
			break;
		}

		int nSize = m_pDcmImage->getOutputDataSize();
		int nWidth = m_pDcmImage->getWidth();
		int nHeight = m_pDcmImage->getHeight();
		int nBitDepth = m_pDcmImage->getDepth();

		if (nBitDepth > 8 && nBitDepth < 17) // 2byte data
		{
			switch (nEP_Representation)
			{
			case EPR_Uint8:
				if (nBitDepth == 16) // black panel?
				{
					AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_16UC1);
					memcpy(m_matRaw.data,(Uint16*)pDataUint8, nSize/2);
					CreateRawOriginal();
					CreateRawBackup();
				}
				else
					AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_8UC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_8UC1);
				break;
			case EPR_Sint8:
				AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_8SC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_8SC1);
				break;
			case EPR_Uint16:
				AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_16UC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_16UC1);
				memcpy(m_matRaw.data, pDataUint16, nSize);
				CreateRawOriginal();
				CreateRawBackup();
				break;
			case EPR_Sint16:
				AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_16SC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_16SC1);
				memcpy(m_matRaw.data, pDataSint16, nSize);
				CreateRawOriginal();
				CreateRawBackup();
				break;
			case EPR_Uint32:
				AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_32SC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_32SC1);
				break;
			case EPR_Sint32:
				AllocRaw(IP_RAW_ORIGINAL, nWidth, nHeight, CV_32SC1);
				//AllocRaw(IP_BACKUP, nWidth, nHeight, CV_32SC1);
				break;
			default:
				break;
			}
		}
		//m_pDcmImage
	}
	return TRUE;
}
BOOL CUniImage::AutoCrop(BOOL bWriteMarking)
{
	POSITION pos = NULL;
	CRect rtCrop;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot->GetOBType() == IDT_CROP)
		{
			CACrop* pCrop = (CACrop*)pAnnot;
			//CPoint ptStart, ptEnd;
			//ptStart = m_pUniImage->RewindCoordinate(pCrop->m_ptStart);jn	
			//ptEnd = m_pUniImage->RewindCoordinate(pCrop->m_ptEnd);
			//rtCrop.SetRect(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
			rtCrop = CalRealLoc(pCrop->m_ptStart, pCrop->m_ptEnd);
			if (rtCrop.left < 0) rtCrop.left = 0;
			if (rtCrop.top < 0) rtCrop.top = 0;
			if (rtCrop.right > m_nOriWidth) rtCrop.right = m_nOriWidth;
			if (rtCrop.bottom > m_nOriHeight) rtCrop.bottom = m_nOriHeight;
		}
	}
	// 2. Rearrange x value as multiple of 4.
	int nGap = 0, nTemp = 0;
	nTemp = rtCrop.Width() % 4;
	if (nTemp != 0)
	{
		if (nTemp == 1)
		{
			rtCrop.left += 1;
		}
		else if (nTemp == 2)
		{
			rtCrop.left += 1;
			rtCrop.right -= 1;
		}
		else if (nTemp == 3)
		{
			rtCrop.left += 2;
			rtCrop.right -= 1;
		}
	}

	CropImage(rtCrop, bWriteMarking);

	return TRUE;
}

BOOL CUniImage::CropImage(CRect rtCrop, BOOL bWriteMarking)
{
	int nWidthMinus = rtCrop.Width() % 4;
	int nHeightMinus = rtCrop.Height() % 4;
	rtCrop.right -= nWidthMinus;
	rtCrop.bottom -= nHeightMinus;

	CRect rtTemp;
	// 3. change image size

	//if (rtCrop.left + rtCrop.Width() > m_matRaw.cols)
	//{
	//	rtCrop.right = m_matRaw.cols - rtCrop.left;
	//}

	Rect cvRtCrop(rtCrop.left, rtCrop.top, rtCrop.Width(), rtCrop.Height());

	rtTemp = rtCrop;
	rtTemp.DeflateRect(2, 2, 2, 2);

	int nWidth = rtTemp.Width(), nHeight = rtTemp.Height();

	if ((nWidth < m_matRaw.cols) && (nHeight < m_matRaw.rows))
	{
		ApplyImageManipulation(bWriteMarking);

		m_matRaw(cvRtCrop).copyTo(m_matRaw);
		//m_matRawBackup.release();
		//CreateRawBackup();
		if(m_matRawBackup.rows > 0 && m_matRawBackup.cols > 0)
			m_matRawBackup(cvRtCrop).copyTo(m_matRawBackup);
		
		if (m_bCropType == 1)
		{
			//////////////////////////////////////////////////////////////
			// Circle Crop
			Mat mask(m_matRaw.size(), CV_8UC1, Scalar(0));
			Point Center(m_matRaw.cols / 2, m_matRaw.rows / 2);
			ellipse(mask, Center, Size(m_matRaw.cols / 2, m_matRaw.rows / 2), 0, 0, 360, Scalar(255, 255, 255), -1);

			cv::Mat imagePart = cv::Mat::zeros(m_matRaw.size(), m_matRaw.type());
			m_matRaw.copyTo(imagePart, mask);
			m_matRaw = imagePart;

			imagePart.release();
			mask.release();
			//////////////////////////////////////////////////////////////
		}

		// 4. Renew image width / height including DICOM.
		m_nOriWidth = rtCrop.Width();
		m_nOriHeight = rtCrop.Height();

	SetCropSizeCompensation(rtCrop.left, rtCrop.top);

		ApplyImageManipulation();

		//ApplyMarking();
		// Refresh m_pDSet
		RefreshDataset();
		// Refrest m_pDcmImage
		RefreshImage();

		GetWinDIBfromDSet(m_pDSet, m_nOriWidth, m_nOriHeight, 0, 24);

		SetCrop(TRUE);

		return TRUE;
	}
	return FALSE;
}


BOOL CUniImage::RefreshImage()
{
	// Delete Internally Used memory except MAT
	if (m_pImageDes != NULL)
	{
		freeimage(m_pImageDes);
		if (m_pImageDes != NULL)
		{
			if (m_pImageDes->ibuff != NULL)
			{
				freeimage(m_pImageDes);
			}
			delete m_pImageDes;
			m_pImageDes = NULL;
		}
	}
	m_pImageDes = NULL;

	if (m_pImageDesMag != NULL)
	{
		m_matRawBackup.release();
		m_matMag.release();
		freeimage(m_pImageDesMag);
		if (m_pImageDesMag != NULL)
		{
			if (m_pImageDesMag->ibuff != NULL)
			{
				freeimage(m_pImageDesMag);
			}
			delete m_pImageDesMag;
			m_pImageDesMag = NULL;
		}
	}
	m_pImageDesMag = NULL;

	if (m_pImageDesTmp != NULL)
	{
		freeimage(m_pImageDesTmp);
		if (m_pImageDesTmp != NULL)
		{
			if (m_pImageDesTmp->ibuff != NULL)
			{
				freeimage(m_pImageDesTmp);
			}
			delete m_pImageDesTmp;
		}
	}
	m_pImageDesTmp = NULL;

	if (m_pDcmImage != NULL)
	{
		delete m_pDcmImage;
	}
	m_pDcmImage = NULL;
	//////////////////////////////////////////////////////////////
	// Recreate some.

	if (m_pImageDes == NULL)
	{
		m_pImageDes = new imgdes;
	}
	if (m_pDcmImage == NULL)
	{
		m_pDcmImage = new DicomImage(m_pDSet, EXS_LittleEndianExplicit);
	}
	if (m_pDcmImageTmp != NULL)
	{
		delete m_pDcmImageTmp;
		m_pDcmImageTmp = CreateDcmScaled(m_pDcmImage, 800, 1);
	}
	return TRUE;
}

void CUniImage::DeleteAnnotationType(int nObType)
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		oldpos = pos;
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == nObType)
			{
				m_AnnotManager.m_Annotation.RemoveAt(oldpos);
				delete pAnnot;
				pAnnot = NULL;
			}
		}
	}
}

BOOL CUniImage::
BuildHistogram(BOOL bSqueeze, int nSqueezeX, int nSqueezeY)
{
	if (m_pHist != NULL)
	{
		unsigned char* pImage = (unsigned char*)m_matRaw.data;
		if (pImage != NULL)
		{
			double dmin = 0.0, dmax = 0.0;
			//cv::minMaxLoc(m_matRaw, &dmin, &dmax);
			dmax = m_nWLevel + m_nWWidth;
			m_pHist->BuildHistogram(pImage, 16.0, m_nOriWidth, m_nOriHeight, m_pHist->m_nThreshold);
			if (m_pHist->m_pHist != NULL)
			{
				if (bSqueeze == TRUE)
				{
					if (m_pHist->SqueezeHistogram(nSqueezeX, nSqueezeY) == TRUE)
						return TRUE;
				}
			}
		}
	
	}
	return FALSE;
}

BOOL CUniImage::CropRaw(int nWidth, int nHeight, int nCropWidth, int nCropHeight)
{
	Rect rect(nCropWidth, nCropHeight, nWidth - (nCropWidth*2), nHeight - (nCropHeight*2)); // left, top, width, height
	
	Mat subImage = m_matRaw(rect);
	
	subImage.copyTo(m_matRaw);
	//m_matRaw = subImage;

	return TRUE;
}

BOOL CUniImage::OutlineRaw(int nWidth, int nHeight, int nLineWidth)
{
	Rect rect(0, 0, nWidth, nHeight);
	double dMax = 0, dMin = 0;
	rectangle(m_matRaw, rect, Scalar(32700, 32700, 32700), nLineWidth);

	return TRUE;
}


BOOL CUniImage::SetWindowWidthLevel(int nWidth, int nLevel)
{
	DcmElement* pEle = NULL;

	CUniDcmHeader dHeader;

	if (m_pDSet != NULL)
	{
		CString strWCenter, strWWidth;

		strWCenter.Format(L"%d", nLevel);
		strWWidth.Format(L"%d", nWidth);

		pEle = m_pDSet->remove(DCM_WindowWidth);

		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), strWWidth); // 1

		pEle = m_pDSet->remove(DCM_WindowCenter);

		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), strWCenter); // 1
	}

	return TRUE;
}
BOOL CUniImage::ApplyCurWindowWidthLevel()
{
	DcmElement* pEle = NULL;

	CUniDcmHeader dHeader;

	if (m_pDSet != NULL)
	{
		CString strWCenter, strWWidth;

		strWCenter.Format(L"%d", m_nWLevel);
		strWWidth.Format(L"%d", m_nWWidth);

		pEle = m_pDSet->remove(DCM_WindowWidth);

		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), strWWidth); // 1

		pEle = m_pDSet->remove(DCM_WindowCenter);

		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(m_pDSet, EVR_DS, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), strWCenter); // 1
	}

	return TRUE;
}
BOOL CUniImage::ApplyImagemanipulationToBackup()
{
	Mat matDest;
	m_matRawBackup;
	int nCount = m_vImgHist.size();
	for (int i =0; i < nCount; i++)
	{
		CImgHist imgHist;
		imgHist = m_vImgHist.at(i);
		int nType = imgHist.GetType(), nTemp = 0;
		switch (nType)
		{
		case IDT_REVERSE:
			cv::flip(m_matRawBackup, matDest, 1);
			break;
		case IDT_FLIP:
			cv::flip(m_matRawBackup, matDest, 0);
			break;
		case IDT_ROTATE:
			cv::rotate(m_matRawBackup, matDest, ROTATE_90_CLOCKWISE);
			nTemp = m_nOriWidth;
			m_nOriWidth = m_nOriHeight;
			m_nOriHeight = nTemp;
			m_RotateAngle.SetAngle(0);
			break;
		case IDT_ROTATE_COUNTER:
			cv::rotate(m_matRawBackup, matDest, ROTATE_90_COUNTERCLOCKWISE);
			nTemp = m_nOriWidth;
			m_nOriWidth = m_nOriHeight;
			m_nOriHeight = nTemp;
			m_RotateAngle.SetAngle(0);
			break;

		default:
			break;
		}
		if (matDest.empty() == FALSE && m_matRawBackup.empty() == FALSE)
		{
			m_matRawBackup = matDest;
		}
	}
	m_vImgHist.clear();
	return TRUE;
}

BOOL CUniImage::DecreaseImageSize(int nDevide)
{
	Mat matDest;
	if (nDevide == 2 || nDevide == 4 || nDevide == 8)
	{
		if (m_bIPMode == FALSE)
		{
			int nXSpare = m_nOriWidth % nDevide;
			int nYSpare = m_nOriHeight % nDevide;
			if (nXSpare == 0 && nYSpare == 0)
			{
				m_nOriWidth /= nDevide;
				m_nOriHeight /= nDevide;

				cv::resize(m_matRaw, matDest, cv::Size(m_nOriWidth, m_nOriHeight), 0.0, 0.0, INTER_CUBIC);
				m_matRaw = matDest.clone();
				m_matRawBackup = matDest.clone();

				m_bIPMode = TRUE;

			}

			return TRUE;
		}
	}
	return FALSE;
}

BOOL CUniImage::ResetImageProcessing()
{
	m_matRaw = m_matRawOriginal.clone();
	m_matRawBackup = m_matRawOriginal.clone();
	return TRUE;
}

BOOL CUniImage::AddMarking(CString strText, int nPos, BOOL bSet)
{
	if (bSet == TRUE)
	{
		CRect rect;
		rect = GetMarkingPos(m_nAutoMarkingPos);
		int nTempX = 0;
		if (m_strMarkingText.GetLength() > 0)
		{
			if (m_strMarkingText.GetLength() > 1)
			{
				nTempX = rect.Width() * m_strMarkingText.GetLength() * 0.6;
				rect.right = rect.left + nTempX;
			}
			m_AnnotManager.AddMarking(m_strMarkingText, rect);
		}
	}
	else
	{
		m_strMarkingText = strText;
		//m_rtMarkingPos = rtPos;
		m_nAutoMarkingPos = nPos;
	}
	return TRUE;
}

BOOL CUniImage::AddMarkingFixed(CString strText, int nPos, BOOL bSet)
{
	m_strMarkingText = strText;
	m_nAutoMarkingPos = nPos;

	return TRUE;
}

CRect CUniImage::GetMarkingPos(int nPos)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (m_pImageDes != NULL && m_pImageDes->ibuff != NULL)
	{
		CRect rect;
		
		if (nPos == 0) // left top
		{
			rect.left = 0;
			rect.top = 0;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 1) // right top
		{
			rect.left = m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.top = 0;
			rect.right = m_rtDisplay.Width();
			rect.bottom = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
		}
		else if (nPos == 2) // left bottom
		{
			rect.left = 0;
			rect.top = m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			rect.bottom = m_rtDisplay.Height();
		}
		else if (nPos == 3) // right bottom
		{
			rect.left = m_rtDisplay.Width() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;;
			rect.top = m_rtDisplay.Height() - pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			rect.right = m_rtDisplay.Width();
			rect.bottom = m_rtDisplay.Height();
		}
		return rect;
	}
}
BOOL CUniImage::SetAutoWindowWidthLevel()
{

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0, nBlack = 0;
	double dMin = 0.0, dMax = 0.0;
	//minMaxLoc(m_matRaw, &dMin, &dMax);

	Mat equalized;
	// Create Histogram
	nDepth = pow(2.0, 16);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	//unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	//memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = m_nOriWidth * m_nOriHeight;

	unsigned char* pData = m_matRaw.data;
	//
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			//nCount += 1;
		}
	}

	// Create CDF
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 50)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
		{
			pCDF[i] = 0;
			nBlack += pHist[i];
		}
	
			//pCDF[i] += pHist[i];
	}
	__int64  nMin = 0, nMax = 0, nLowLimit = 0, nHighLimit = 0;
	nLowLimit = (nSize-nBlack) * 0.02;
	nHighLimit = (nSize-nBlack) * 0.98;
	for (int i = 0; i < nDepth; i++)
	{
		nMin = pCDF[i];
		if (nMin > nLowLimit)
		{
			dMin = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		nMax = pCDF[i];
		if (nMax > nHighLimit)
		{
			dMax = i;
			break;
		}
	}

	nWWidth = dMax - dMin;
	nWCenter = dMin + (nWWidth / 2);
	nWWidth = nWCenter * 2;
		 
	int nCompensateCenter=0, nCompensateWidth;
	if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 0) // 0 is Low, 1 is Middle, 2 is High
	{
		nCompensateCenter = 1000;
		nCompensateWidth = 2000;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 1)
	{
		nCompensateCenter = 2000;
		nCompensateWidth = 4000;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 3)
	{
		nCompensateCenter = 3000;
		nCompensateWidth = 6000;
	}
	nWCenter += nCompensateCenter;
	nWWidth += nCompensateWidth;

	SetWindowWidthLevel(nWWidth, nWCenter);
	
	m_nWWidth = nWWidth;
	m_nWLevel = nWCenter;

	delete[] pHist;
	delete[] pCDF;
	return TRUE;
}

BOOL CUniImage::SetAutoWindowWidthLevelAdaptive()
{

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0, nBlack = 0;
	double dMin = 0.0, dMax = 0.0;
	//minMaxLoc(m_matRaw, &dMin, &dMax);

	Mat equalized;
	// Create Histogram
	nDepth = pow(2.0, 16);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	//unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	//memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = m_nOriWidth * m_nOriHeight;

	unsigned char* pData = m_matRaw.data;
	//
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			//nCount += 1;
		}
	}

	// Create CDF
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 1000)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
		{
			pCDF[i] = 0;
			nBlack += pHist[i];
		}

		//pCDF[i] += pHist[i];
	}
	__int64  nMin = 0, nMax = 0, nLowLimit = 0, nHighLimit = 0;
	nLowLimit = (nSize - nBlack) * 0.02;
	nHighLimit = (nSize - nBlack) * 0.99;
	for (int i = 0; i < nDepth; i++)
	{
		nMin = pCDF[i];
		if (nMin > nLowLimit)
		{
			dMin = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		nMax = pCDF[i];
		if (nMax > nHighLimit)
		{
			dMax = i;
			break;
		}
	}
	nMin = dMin; nMax = dMax;
	__int64 nHistRangeMaxIndex = 0, nHistRangeMax = 0, nRangeCal = dMax * 0.6, nHistRangeMaxIndex2 = 0;
	for (int i = nMin; i < nMax; i = i + 500)
	{
		__int64 nHistSum = 0;
		int nCalMax = i + nRangeCal;
		for (int j = i; j < nCalMax; j++)
		{
			if (j >= nMax)
				break;
			nHistSum += pHist[j];
		}
		if (nHistRangeMax < nHistSum)
		{
			nHistRangeMax = nHistSum;
			nHistRangeMaxIndex = i + (nRangeCal / 2);
			nHistRangeMaxIndex2 = i;
		}
	}
	nMax = nHistRangeMaxIndex2 + nRangeCal;
	nRangeCal = dMax * 0.5;
	nHistRangeMax = 0;
	for (int i = nHistRangeMaxIndex2; i < nMax; i = i + 500)
	{
		__int64 nHistSum = 0;
		int nCalMax = i + nRangeCal;
		for (int j = i; j < nCalMax; j++)
		{
			if (j >= nMax)
				break;
			nHistSum += pHist[j];
		}
		if (nHistRangeMax < nHistSum)
		{
			nHistRangeMax = nHistSum;
			nHistRangeMaxIndex2 = i + (nRangeCal / 2);
		}
	}

	nWCenter = nHistRangeMaxIndex2;
	nWWidth = (nWCenter * 2) *0.95;

	int nCompensateCenter = 0, nCompensateWidth;
	if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 0) // 0 is Low, 1 is Middle, 2 is High
	{
		//nCompensateCenter = 500;
		//nCompensateWidth = 1000;
		nCompensateCenter = 0;
		nCompensateWidth = 0;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 1)
	{
		nCompensateCenter = 1000;
		nCompensateWidth = 2000;
	}
	else if (pBox->m_pUserProfile->m_ID.m_nBitDepthRescale == 3)
	{
		nCompensateCenter = 1500;
		nCompensateWidth = 3000;
	}
	nWCenter += nCompensateCenter;
	nWWidth += nCompensateWidth;

	SetWindowWidthLevel(nWWidth, nWCenter);

	m_nWWidth = nWWidth;
	m_nWLevel = nWCenter;

	delete[] pHist;
	delete[] pCDF;
	return TRUE;
}

BOOL CUniImage::GetMinMax(double &dMin, double &dMax)
{
	int nWidth = 0, nHeight = 0, nDepth = 0, nWCenter = 0, nWWidth = 0, nBlack = 0;
	//double dMin = 0.0, dMax = 0.0;
	//minMaxLoc(m_matRaw, &dMin, &dMax);

	Mat equalized;
	// Create Histogram
	nDepth = pow(2.0, 16);

	int* pHist = new int[nDepth];
	__int64* pCDF = new __int64[nDepth];
	//unsigned short* pLK = new unsigned short[nDepth];
	//	double* pDCDF = new double[nDepth];
	memset(pHist, 0, sizeof(int)* nDepth);
	memset(pCDF, 0, sizeof(__int64)* nDepth);
	//memset(pLK, 0, sizeof(unsigned short)* nDepth);
	//memset(pDCDF, 0, sizeof(double)* nDepth);

	int nSize = m_nOriWidth * m_nOriHeight;

	unsigned char* pData = m_matRaw.data;
	//
	for (int i = 0; i < nSize; i++)
	{
		unsigned short block = 0;
		memcpy(&block, &pData[i * 2], 2);
		if (block < nDepth)
		{
			pHist[block] += 1;
			//nCount += 1;
		}
	}

	// Create CDF
	for (int i = 0; i < nDepth; i++)
	{
		if (i > 50)
			pCDF[i] += (pCDF[i - 1] + pHist[i]);
		else
		{
			pCDF[i] = 0;
			nBlack += pHist[i];
		}

		//pCDF[i] += pHist[i];
	}
	__int64  nMin = 0, nMax = 0, nLowLimit = 0, nHighLimit = 0;
	nLowLimit = (nSize - nBlack) * 0.02;
	nHighLimit = (nSize - nBlack) * 0.99;
	for (int i = 0; i < nDepth; i++)
	{
		nMin = pCDF[i];
		if (nMin > nLowLimit)
		{
			dMin = i;
			break;
		}
	}
	for (int i = 0; i < nDepth; i++)
	{
		nMax = pCDF[i];
		if (nMax > nHighLimit)
		{
			dMax = i;
			break;
		}
	}
	return TRUE;
}

BOOL CUniImage::SaveRawFile(void* data, int byteSize, CString strPath)
{
	FILE *fp = nullptr;
	CStringA strPathA;

	strPathA = strPath;

	const char* path = strPathA;
	fopen_s(&fp, path, "w+b");

	if (fp == nullptr)
		return 0;

	fwrite(data, 1, byteSize, fp);
	fclose(fp);

	return TRUE;
}

CPoint CUniImage::CalCropSize(int nType, double dZoom)
{
	double dInch = 24.5, dX = 0.0, dY = 0.0;
	CPoint ptCrop;

	switch (nType)
	{
//	case ID_CROP_REGULARCROP:
//		break;
	case ID_CROP_8X10CROP:
		dX = 8.0 * 25.4 / m_fPixelSpacingX;
		dY = 10.0 * 25.4 / m_fPixelSpacingY;
		break;
	case ID_CROP_10X12CROP:
		dX = 10.0 * 25.4 / m_fPixelSpacingX;
		dY = 12.0 * 25.4 / m_fPixelSpacingY;
		break;
	case ID_CROP_10X14CROP:
		dX = 10.0 * 25.4 / m_fPixelSpacingX;
		dY = 14.0 * 25.4 / m_fPixelSpacingY;
		break;
	case ID_CROP_11X14CROP:
		dX = 11.0 * 25.4 / m_fPixelSpacingX;
		dY = 14.0 * 25.4 / m_fPixelSpacingY;
		break;
	case ID_CROP_14X14CROP:
		dX = 14.0 * 25.4 / m_fPixelSpacingX;
		dY = 14.0 * 25.4 / m_fPixelSpacingY;
		break;
	case ID_CROP_14X17CROP:
		dX = 14.0 * 25.4 / m_fPixelSpacingX;
		dY = 17.0 * 25.4 / m_fPixelSpacingY;
		break;
	default:
		break;
	}
	dX = dX * dZoom;
	dY = dY * dZoom;

	ptCrop.x = dX;
	ptCrop.y = dY;

	return ptCrop;
}

CPoint CUniImage::CalCropSize(int nWidth, int nHeight, double dZoom)
{
	double dInch = 24.5, dX = 0.0, dY = 0.0;
	CPoint ptCrop;

	dX = nWidth * 25.6 / m_fPixelSpacingX;
	dY = nHeight * 25.6 / m_fPixelSpacingY;

	dX = dX * dZoom;
	dY = dY * dZoom;

	ptCrop.x = dX;
	ptCrop.y = dY;

	return ptCrop;
}

void putTextK(cv::Mat &img, CString szText, CFont* font, CRect rtRoi, int nTextHeight, cv::Point p, cv::Scalar color)
{
	int nTextLength;
	HBITMAP hBitMap = NULL;
	BITMAP bitmap;

	if ((nTextLength = (int)wcslen(szText)) <= 0) return;
	if (p.x < 0 || p.x > img.cols || p.y < 0 || p.y > img.rows) return;

	HDC hTextDC = CreateCompatibleDC(NULL);
	
	HFONT hOldFont = (HFONT)SelectObject(hTextDC, font->GetSafeHandle());

	RECT rectText = { 0,0,rtRoi.Width(),rtRoi.Height() };
	DrawTextW(hTextDC, (LPCWSTR)szText, nTextLength, &rectText, DT_CALCRECT);

	
	
	
	//TextOutW(hTextDC, rtRoi.left + rtRoi.Width() / 2, rtRoi.top + ((rtRoi.Height() - nTextHeight) / 2), szText, szText.GetLength());
	//TextOutW(hTextDC, rtRoi.Width() / 2, ((rtRoi.Height() - nTextHeight) / 2), szText, szText.GetLength());
	//if (rectText.right > rectText.left && rectText.bottom > rectText.top)
	{
		BITMAPINFOHEADER bitmapInfoHeader;
		memset(&bitmapInfoHeader, 0, sizeof(BITMAPINFOHEADER));

		void * lpvBits = NULL;
		bitmapInfoHeader.biSize = sizeof(bitmapInfoHeader);
		bitmapInfoHeader.biWidth = rtRoi.Width();
		bitmapInfoHeader.biHeight = rtRoi.Height();
		bitmapInfoHeader.biPlanes = 1;
		bitmapInfoHeader.biBitCount = 24;
		bitmapInfoHeader.biCompression = BI_RGB;

		hBitMap = CreateDIBSection(hTextDC,
			(LPBITMAPINFO)&bitmapInfoHeader,
			0,
			(LPVOID*)&lpvBits,
			NULL,
			0);

		HBITMAP hOldBMP = (HBITMAP)SelectObject(hTextDC, hBitMap);
		if (hOldBMP != NULL)
		{
			int TEXT_RED = (int)color.val[2];
			int TEXT_GREEN = (int)color.val[1];
			int TEXT_BLUE = (int)color.val[0];
			

			SetTextColor(hTextDC, RGB(TEXT_RED, TEXT_GREEN, TEXT_BLUE));
			SetBkColor(hTextDC, RGB(0,0,0));
			SetBkMode(hTextDC, OPAQUE);
			//SetBkMode(hTextDC, TRANSPARENT);
			//::Rectangle(hTextDC, 0, 0, 300, 300);
			TextOutW(hTextDC, 0, nTextHeight/2, szText, szText.GetLength());
		//	DrawTextW(hTextDC, (LPCWSTR)szText, nTextLength, &rectText, DT_NOCLIP);
		}
		::SelectObject(hTextDC, hOldBMP);
	}

	::SelectObject(hTextDC, hOldFont);
	if (hTextDC) { ::DeleteDC(hTextDC); }
	if (hOldFont) {	::DeleteObject(hOldFont); }
	
	GetObject(hBitMap, sizeof(BITMAP), (LPSTR) &bitmap);
	
	// Copy image to destination
	uint8_t *pSrc = NULL;
	uint16_t *pDst = NULL, *pDst2 = NULL;
	int cn = img.channels();
	int cn2 = cn * 2;
	unsigned char b, g, r;
	b = color.val[0];
	g = color.val[1];
	r = color.val[2];

	Mat Bitmap(bitmap.bmWidth, bitmap.bmHeight, CV_8UC3);
	//imshow("Bitmap1", Bitmap);
	memcpy(Bitmap.data, (char*)bitmap.bmBits, bitmap.bmWidth * bitmap.bmHeight * 3);
	imshow("Bitmap2", Bitmap);
	cv::flip(Bitmap, Bitmap, 0);
	imshow("Bitmap3", Bitmap);
	Mat Marking(bitmap.bmWidth, bitmap.bmHeight, CV_16UC1);
	
	unsigned char value[3];
	unsigned short marking;
	
	for (int i = 0; i < bitmap.bmHeight; i++)
	{
		for (int j = 0; j < bitmap.bmWidth; j++)
		{
			memcpy(value, (unsigned char *)Bitmap.data + (3 * bitmap.bmWidth * i) + (j*3), 3);
			
			if (value > 0)
				marking = 60000;
			else 
				marking = 0;

			memcpy(Marking.data + (2 * bitmap.bmWidth * i) + (j*2), &marking, 2);
		}
	}

	imshow("Marking", Marking);

	// Flip upside down and 2 x Magnifying while copying
	//for (int nRow = bitmap.bmHeight - 1; nRow >= 0; nRow--)
	//{
	//	pDst = (uint16_t *)img.data + img.step * (p.y + (bitmap.bmHeight - nRow - 1) * 2) + 1 /*channel*/ * p.x;
	//	pDst2 = pDst + img.step;

	//	pSrc = (uint8_t *)(bitmap.bmBits) + bitmap.bmWidth * 3 * nRow;

	//	for (int nCol = 0; nCol < bitmap.bmWidth; nCol++)
	//	{
	//		if (*pSrc)
	//		{
	//			pDst[0] = b; pDst[1] = g; pDst[2] = r;
	//			pDst[3] = b; pDst[4] = g; pDst[5] = r;

	//			pDst2[0] = b; pDst2[1] = g; pDst2[2] = r;
	//			pDst2[3] = b; pDst2[4] = g; pDst2[5] = r;
	//		}
	//		pDst  += cn2;
	//		pDst2 += cn2;
	//		pSrc  += cn;
	//	}
	//}
	DeleteObject(hBitMap);

}

BOOL CUniImage::DeepCopyTo(CUniImage* pUniImageN)
{
	if (pUniImageN != NULL)
	{
		//(*pUniImageN) = (*this);

		if (m_pDSet != NULL)
		{
			pUniImageN->m_pDSet = (DcmDataset*) m_pDSet->clone();
		}
		if (m_matRaw.rows > 0 && m_matRaw.cols > 0)
		{
			pUniImageN->m_matRaw.release();
			pUniImageN->m_matRawBackup.release();
			pUniImageN->m_matRawOriginal.release();
			pUniImageN->m_matRawTemp.release();

			pUniImageN->m_matRaw = m_matRaw.clone();
			pUniImageN->m_matRawBackup = m_matRawBackup.clone();
			pUniImageN->m_matRawOriginal = m_matRawOriginal.clone();
			pUniImageN->m_matRawTemp = pUniImageN->m_matRaw.clone();
		}
		return TRUE;
	}
	return FALSE;	
}

BOOL CUniImage::SetPermanentRotateOnAnnotation()
{
	//POSITION pos = NULL;
	//pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	//while (pos)
	//{
	//	CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
	//	if (pAnnot != NULL)
	//	{
	//		pAnnot->m_nPermanentRotate += m_RotateAngle.GetAngle();
	//		pAnnot->m_nPermanentRotate = pAnnot->m_nPermanentRotate % 360;
	//	}
	//}
	return TRUE;
}

BOOL CUniImage::SetCropSizeCompensation(int nCompensationX, int nCompensationY)
{
	//POSITION pos = NULL;
	//pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	//while (pos)
	//{
	//	CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
	//	if (pAnnot != NULL)
	//	{
	//		if (pAnnot->m_nObjectType == IDT_MARKING)
	//		{
	//			CAMarking* pMarking = NULL;
	//			pMarking = (CAMarking*)pAnnot;
	//			pMarking->m_ptRealStart.x -= nCompensationX;
	//			pMarking->m_ptRealStart.y -= nCompensationY;

	//			pMarking->m_ptRealEnd.x -= nCompensationX;
	//			pMarking->m_ptRealEnd.y -= nCompensationY;
	//		}
	//	}
	//}
	return TRUE;
}

BOOL CUniImage::RemoveAnnotationExceptMarking()
{
	m_AnnotManager.DeleteAllAnnotExceptCropMarking();

	return TRUE;
}
BOOL CUniImage::MoveMarkingToInsideCrop()
{
	CACrop* pCrop = NULL;
	CAMarking* pMarking = NULL;
	CRect rtCrop;
	CPoint ptCrop1, ptCrop2, ptCrop3, ptCrop4, ptCenter, ptSelect, ptMove;
	float fDist1 = 0.0, fDist2 = 0.0, fDist3 = 0.0, fDist4 = 0.0;

	POSITION pos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();

	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_CROP)
			{
				pCrop = (CACrop*) pAnnot;
				break;
			}
		}
	}
	if (pCrop == nullptr) return false;
	ptCrop1 = pCrop->m_ptStart;
	ptCrop2 = pCrop->m_ptEnd;
	ptCrop3.x = pCrop->m_ptEnd.x;
	ptCrop3.y = pCrop->m_ptStart.y;
	ptCrop4.x = pCrop->m_ptStart.x;
	ptCrop4.y = pCrop->m_ptEnd.y;
	
	pos = NULL;
	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_MARKING)
			{
				CAMarking* pMarking = (CAMarking*)pAnnot;
				CPoint ptStart, ptEnd;
				NormalizePointer(&pMarking->m_ptStart, &pMarking->m_ptEnd);
				ptCenter.x = pMarking->m_ptStart.x + ((pMarking->m_ptEnd.x - pMarking->m_ptStart.x) / 2);
				//ptCenter.y = pMarking->m_ptStart.y + ((pMarking->m_ptEnd.x - pMarking->m_ptStart.x) / 2);
				ptCenter.y = pMarking->m_ptStart.y + ((pMarking->m_ptEnd.y - pMarking->m_ptStart.y) / 2);

				fDist1 = GetLength(ptCenter, ptCrop1);
				fDist2 = GetLength(ptCenter, ptCrop2);
				fDist3 = GetLength(ptCenter, ptCrop3);
				fDist4 = GetLength(ptCenter, ptCrop4);

				int nIndex = 0;
				if (fDist1 < fDist2 && fDist1 < fDist3 && fDist1 < fDist4)
				{
					nIndex = 1;
					ptSelect = ptCrop1;
				}
				else if (fDist2 < fDist1 && fDist2 < fDist3 && fDist2 < fDist4)
				{
					nIndex = 2;
					ptSelect = ptCrop2;
				}
				else if (fDist3 < fDist1 && fDist3 < fDist2 && fDist3 < fDist4)
				{
					nIndex = 3;
					ptSelect = ptCrop3;
				}
				else if (fDist4 < fDist1 && fDist4 < fDist2 && fDist4 < fDist3)
				{
					nIndex = 4;
					ptSelect = ptCrop4;
				}

				ptMove.x = ptSelect.x - ptCenter.x;
				ptMove.y = ptSelect.y - ptCenter.y;

				//if (ptMove.x > 0) ptMove.x += abs(pMarking->m_ptStart.x - pMarking->m_ptEnd.x);
				//if (ptMove.x < 0) ptMove.x -= abs(pMarking->m_ptStart.x - pMarking->m_ptEnd.x);
				//if (ptMove.y > 0) ptMove.y += abs(pMarking->m_ptStart.y - pMarking->m_ptEnd.y);
				//if (ptMove.y < 0) ptMove.y -= abs(pMarking->m_ptStart.y - pMarking->m_ptEnd.y);
				
				// Move to center
				pMarking->m_ptStart += ptMove;
				pMarking->m_ptEnd += ptMove;

				// Move inside.
				ptMove.x = abs(pMarking->m_ptStart.x - pMarking->m_ptEnd.x)/2;
				ptMove.y = abs(pMarking->m_ptStart.y - pMarking->m_ptEnd.y)/2;
				if (nIndex == 1) //m_ptStart
				{
					pMarking->m_ptStart.x += ptMove.x;
					pMarking->m_ptStart.y += ptMove.y;
					pMarking->m_ptEnd.x += ptMove.x;
					pMarking->m_ptEnd.y += ptMove.y;
				}
				else if (nIndex == 2) // m_ptEnd
				{
					pMarking->m_ptStart.x -= ptMove.x;
					pMarking->m_ptStart.y -= ptMove.y;
					pMarking->m_ptEnd.x -= ptMove.x;
					pMarking->m_ptEnd.y -= ptMove.y;
				}
				else if (nIndex == 3)
				{
					pMarking->m_ptStart.x -= ptMove.x;
					pMarking->m_ptStart.y += ptMove.y;
					pMarking->m_ptEnd.x -= ptMove.x;
					pMarking->m_ptEnd.y += ptMove.y;
				}
				else if (nIndex == 4)
				{
					pMarking->m_ptStart.x += ptMove.x;
					pMarking->m_ptStart.y -= ptMove.y;
					pMarking->m_ptEnd.x += ptMove.x;
					pMarking->m_ptEnd.y -= ptMove.y;
				}

				CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;
				pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
				pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);
				/////////////////////////////////////////////////////////////
				
				pMarking->KeepOldPoint();

				pMarking->m_bLocationCorrect = FALSE;
			}
		}
	}
	return TRUE;
}

float CUniImage::GetLength(CPoint ptStart, CPoint ptEnd)
{
	float fLength = 0.0;

	float fDistX = abs(ptEnd.x - ptStart.x);
	float fDistY = abs(ptEnd.y - ptStart.y);
	fLength = fabs(sqrt(fDistX*fDistX + fDistY*fDistY));

	return fLength;
}
BOOL CUniImage::ReplaceSeriesObjectUIDAndNo(CString strSeriesUID, CString strSOPUID, CString strSeriesNo, CString strImageNo)
{
		DcmElement* pEle = NULL;
	
		CUniDcmHeader dHeader;
	
		if (m_pDSet != NULL)
		{
			pEle = m_pDSet->remove(DCM_SeriesInstanceUID);
	
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strSeriesUID); // 1
	
			pEle = m_pDSet->remove(DCM_SOPInstanceUID);
	
			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_UI, DCM_SOPInstanceUID.getGroup(), DCM_SOPInstanceUID.getElement(), strSOPUID); // 1

			pEle = m_pDSet->remove(DCM_SeriesNumber);

			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo); // 1

			pEle = m_pDSet->remove(DCM_InstanceNumber);

			if (pEle != NULL) delete pEle; pEle = NULL;
			dHeader.SetTagData(m_pDSet, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo); // 1

			return TRUE;
		}
		return FALSE;
}

BOOL CUniImage::ReplaceTagValueInDSet(DcmTagKey tagKey, int dcmEVR, CString strValue)
{
	DcmElement* pEle = NULL;

	CUniDcmHeader dHeader;

	if (m_pDSet != NULL && strValue.GetLength() > 0)
	{
		pEle = m_pDSet->remove(tagKey);

		if (pEle != NULL) delete pEle; pEle = NULL;
		dHeader.SetTagData(m_pDSet, (DcmEVR) dcmEVR, tagKey.getGroup(), tagKey.getElement(), strValue); // 1

		return TRUE;
	}
	return FALSE;
}

BOOL CUniImage::ReplaceTagValueInFile(CString strFilepath, DcmTagKey tagKey, int dcmEVR, CString strValue)
{
	DcmElement* pEle = NULL;

	CStringA strPathA;
	CString strPath = strFilepath;
	CUniDcmHeader dHeader;
	DcmFileFormat fileformat;
	DcmDataset* pDSet = NULL;
	strPathA = strPath;
	OFCondition cond = fileformat.loadFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
	if (cond.good())
	{
		pDSet = fileformat.getDataset();
		if (pDSet != NULL)
		{
			cond = pDSet->loadAllDataIntoMemory();
			if (cond.good())
			{
				DcmElement* pEle = NULL;
				if (strValue.GetLength() > 0)
				{
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, (DcmEVR) dcmEVR, tagKey.getGroup(), tagKey.getElement(), strValue);
				}
				
				// Gen StudyInstanceUID, SeriesInstanceUID, SopInstanceUID, 

				pDSet->chooseRepresentation(EXS_LittleEndianExplicit, NULL);
				if (pDSet->canWriteXfer(EXS_LittleEndianExplicit))
				{
					OFCondition ofCond = fileformat.saveFile(strPathA.GetBuffer(0), EXS_LittleEndianExplicit);
					if (ofCond.bad())
					{
						UniTrace(L"[ReplaceTagValueInFile] Fail to save file.\n");
						return FALSE;
					}
				}
			}
			else
				UniTrace(L"[ReplaceTagValueInFile Fail to loading all dataset into memory.\n");
		}
		else
		{
			UniTrace(L"[ReplaceTagValueInFile] Fail to retrieve Dataset.\n");
		}
	}
	else
	{
		UniTrace(L"[ReplaceTagValueInFile] File load fail : %s\n", strPath);
	}
	fileformat.clear();

	return FALSE;
}

BOOL CUniImage::ClearAnnotation()
{
	m_AnnotManager.Clean();
	return TRUE;
}
void CUniImage::SetCrop(BOOL bSet)
{
	m_bCrop = bSet;
};
BOOL CUniImage::ChangeRawAs8Bit()
{
	int rcode, rows, cols;
	imgdes timage;

	rows = m_pImageDes->endy - m_pImageDes->sty + 1;
	cols = m_pImageDes->endx - m_pImageDes->stx + 1;
	//rcode = vmallocimage(&timage, cols, rows, 8, EM_XM_CM_);
	rcode = allocimage(&timage, rows, cols, 8);
	if (rcode == NO_ERROR)
	{
		/* Convert color 8- or 24-bit image to 8-bit grayscale */
		rcode = colortogray(m_pImageDes, &timage);
		if (rcode != NO_ERROR)
			return FALSE;

		BYTE* pBuf = timage.ibuff;
		flipimage(&timage, &timage);
		unsigned short* pData = (unsigned short*)m_matRaw.data;

		int nSize = m_matRaw.rows * m_matRaw.cols;
		for (int i = 0; i < nSize; i++)
		{
			(*pData++) = (((*pBuf++)*50));
		}
		freeimage(&timage);

		return TRUE;
	}
	return FALSE;
}
BOOL CUniImage::GetRawAs8Bit(Mat& matDest)
{
	int rcode, rows, cols;
	imgdes timage;

	rows = m_pImageDes->endy - m_pImageDes->sty + 1;
	cols = m_pImageDes->endx - m_pImageDes->stx + 1;
	//rcode = vmallocimage(&timage, cols, rows, 8, EM_XM_CM_);
	rcode = allocimage(&timage, rows, cols, 8);
	if (rcode == NO_ERROR)
	{
		/* Convert color 8- or 24-bit image to 8-bit grayscale */
		rcode = colortogray(m_pImageDes, &timage);
		if (rcode != NO_ERROR)
			return FALSE;

		BYTE* pBuf = timage.ibuff;
		flipimage(&timage, &timage);
		unsigned short* pData = (unsigned short*)matDest.data;

		int nSize = m_matRaw.rows * m_matRaw.cols;
		for (int i = 0; i < nSize; i++)
		{
			(*pData++) = (((*pBuf++) * 50) + 1000);
		}
		freeimage(&timage);

		return TRUE;
	}
	return FALSE;
}

Mat CUniImage::GetMatFromBitmap()
{
	int rcode, rows, cols;
	imgdes timage;

	rows = m_pImageDes->endy - m_pImageDes->sty + 1;
	cols = m_pImageDes->endx - m_pImageDes->stx + 1;

	Mat Channel3Mat(rows, cols, CV_8UC3);

	memcpy(Channel3Mat.data, m_pImageDes->ibuff, rows*cols * 3);

	cv::flip(Channel3Mat, Channel3Mat, 0);

	//cv::resize(Channel3Mat, Channel3Mat, Size(300, 300));

	//imshow("test", Channel3Mat);

	//waitKey(0);
	return Channel3Mat;
}
//
//BOOL CUniImage::SetWindowWidthLevel(int nWidth, int nLevel)
//{
//	DcmElement* pEle = NULL;
//
//	CUniDcmHeader dHeader;
//
//	if (m_pDSet != NULL)
//	{
//		CString strWCenter, strWWidth;
//
//		strWCenter.Format(L"%d", nLevel);
//		strWWidth.Format(L"%d", nWidth);
//
//		pEle = m_pDSet->remove(DCM_WindowWidth);
//
//		if (pEle != NULL) delete pEle; pEle = NULL;
//		dHeader.SetTagData(m_pDSet, EVR_US, DCM_WindowWidth.getGroup(), DCM_WindowWidth.getElement(), strWWidth); // 1
//
//		pEle = m_pDSet->remove(DCM_WindowCenter);
//
//		if (pEle != NULL) delete pEle; pEle = NULL;
//		dHeader.SetTagData(m_pDSet, EVR_US, DCM_WindowCenter.getGroup(), DCM_WindowCenter.getElement(), strWCenter); // 1
//	}
//
//	return TRUE;
//}
//BOOL CUniImage::SelectMarkingAtTheSameTime()
//{
//	POSITION pos = NULL;
//	pos = m_AnnotManager.m_Annotation.GetHeadPosition();
//	while (pos)
//	{
//		CAnnotation* pAnnot = (CAnnotation*)m_AnnotManager.m_Annotation.GetNext(pos);
//		if (pAnnot != NULL)
//		{
//			if (pAnnot->m_nObjectType == IDT_MARKING)
//			{
//				m_AnnotManager.m_nAnnotMode = ANNOT_MODE_SELECT_OB_MULTI;
//				pAnnot->SetSelectionType(SELECT_OBJECT);
//				pAnnot->SetMultiSelect(TRUE);
//				pAnnot->m_bSelect = TRUE;
//			}
//		}
//	}
//	return TRUE;
//}