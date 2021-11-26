// AnnotationManager.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AnnotationManager.h"
#include "Definition.h"
#include "ALine.h"
#include "AArrow.h"
#include "AMeasure.h"
#include "AAngle.h"
#include "ARectangle.h"
#include "AEllipse.h"
#include "APolygon.h"
//#include "TextInsertDlg.h"
#include "ImageWnd.h"
#include "UniImage.h"
#include "AMarking.h"
#include "ACalibration.h"
//#include "CalibrationDlg.h"
#include "UniDataBox.h"
#include "ARuler.h"
#include "ADemographicInfo.h"
#include  "UserProfile.h"
#include "AImagePos.h"
#include "ACrop.h"

// CAnnotationManager

CAnnotationManager::CAnnotationManager()
{
	m_pAnnot = NULL;
	m_bLButtonDown = FALSE;
	m_bLButtonUp = FALSE;
	m_nAnnotMode = ANNOT_MODE_NEW;
	int m_nDistX = 0;
	int m_nDistY = 0;
	m_ptBase.SetPoint(0, 0);
	m_bMouseMove = FALSE;
}
CAnnotationManager::CAnnotationManager(CWnd* pWnd)
{
	m_pParentWnd = pWnd;
	m_pAnnot = NULL;
}
CAnnotationManager::~CAnnotationManager()
{
}


// CAnnotationManager 멤버 함수

void CAnnotationManager::Clean()
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType >= 0 && pAnnot->m_nObjectType <= 2000)
			{
				if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO)
				{
					((CADemographicInfo*)pAnnot)->Reset();
				}
				delete pAnnot;
			}
			/*
			switch (pAnnot->m_nObjectType)
			{
			case IDT_DEMOGRAPHIC_INFO:
			delete (CADemographicInfo*)pAnnot;
			default:
			delete pAnnot;
			}
			*/
		}
	}
	m_Annotation.RemoveAll();
}
BOOL CAnnotationManager::RemoveDemographic()
{
	POSITION pos = NULL, pos_old = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pos_old = pos;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType >= 0 && pAnnot->m_nObjectType <= 2000)
			{
				if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO)
				{
					((CADemographicInfo*)pAnnot)->Reset();
					delete pAnnot;

					m_Annotation.RemoveAt(pos_old);

					return TRUE;
				}
			}
		}
	}
}

void CAnnotationManager::DrawAll(CPaintDC* pDC, CRect rtClient, CRect rtDisplay, UINT nDraw)
{
	POSITION pos = NULL;
	if (nDraw == 1)
	{
		pos = m_Annotation.GetHeadPosition();
		while (pos != NULL)
		{
			CAnnotation* pAnnot = NULL;
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
			if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
			else
			{
				if (pAnnot->m_nObjectType == IDT_RULER)
				{
					rtClient.right -= 45;
				}
				pAnnot->Draw(pDC, rtClient);
			}
		}
	}
	else if (nDraw == 0) // FALSE, Draw only ruler.
	{
		pos = m_Annotation.GetHeadPosition();
		while (pos != NULL)
		{
			CAnnotation* pAnnot = NULL;
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
			if (pAnnot->m_nObjectType == IDT_RULER)
			{
				rtClient.right -= 45;
				pAnnot->Draw(pDC, rtClient);
			}
			else if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
		}
	}
	else if (nDraw == 2) // FALSE, Draw only ruler.
	{
		pos = m_Annotation.GetHeadPosition();
		while (pos != NULL)
		{
			CAnnotation* pAnnot = NULL;
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
			if (pAnnot->m_nObjectType == IDT_RULER)
			{
				rtClient.right -= 45;
				pAnnot->Draw(pDC, rtClient);
			}
			else if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
		}
	}
}
void CAnnotationManager::DrawAllDicomPrint(CPaintDC* pDC, CRect rtClient, CRect rtDisplay, BOOL bDrawAnnot, BOOL bDrawInfo)
{
	POSITION pos = NULL;

	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (bDrawInfo == TRUE && bDrawAnnot == TRUE)
		{
			if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
			else
			{
				pAnnot->Draw(pDC, rtClient);
			}
		}
		else if (bDrawInfo == TRUE && bDrawAnnot == FALSE)
		{
			if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
			else
			{
				if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO || pAnnot->m_nObjectType == IDT_RULER)
				{
					pAnnot->Draw(pDC, rtClient);
				}
			}
		}
		else if (bDrawInfo == FALSE && bDrawAnnot == TRUE)
		{
			if (!(pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO) && !(pAnnot->m_nObjectType == IDT_IMAGE_POS))
			{
				pAnnot->Draw(pDC, rtClient);
			}
		}
		else if (bDrawInfo == FALSE && bDrawAnnot == FALSE)
		{
			if (pAnnot->m_nObjectType == IDT_RULER)
			{
				pAnnot->Draw(pDC, rtClient);
			}
		}
	}

}

void CAnnotationManager::DrawAllPrintScreen(CPaintDC* pDC, CRect rtClient, CRect rtDisplay)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pBox->m_pUserProfile != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO) // ruler, demographic
			{
				if (pBox->m_pUserProfile->m_bInclImageInfo == TRUE)
				{
					pAnnot->Draw(pDC, rtClient);
				}
			}
			else if (pAnnot->m_nObjectType == IDT_RULER)
			{
				pAnnot->Draw(pDC, rtClient);
			}
			else if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->Draw(pDC, rtDisplay);
			}
			else
			{
				;
				//if (pBox->m_pUserProfile->m_bInclAnnot == TRUE)
				//{
				//	pAnnot->Draw(pDC, rtClient);
				//}
			}
		}
	}
}

void CAnnotationManager::DrawAllPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, CRect rtDisplay, UINT nDrawType)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pBox->m_pUserProfile != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_DEMOGRAPHIC_INFO) // ruler, demographic
			{
				if (pBox->m_pUserProfile->m_bInclImageInfo == TRUE)
				{
					pAnnot->DrawPrint(pDC, rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);
				}
			}
			else if (pAnnot->m_nObjectType == IDT_RULER)
			{
				pAnnot->DrawPrint(pDC, rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);
			}
			else if (pAnnot->m_nObjectType == IDT_IMAGE_POS)
			{
				pAnnot->DrawPrint(pDC, rtDisplay, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);
			}
			else
			{
				;
				//if (pBox->m_pUserProfile->m_bInclAnnot == TRUE)
				//{
				//	pAnnot->DrawPrint(pDC, rtClient, szDiff, fDisplayRateX, fDisplayRateY, nDrawType);
				//}
			}
		}
	}
}

CObject* CAnnotationManager::CreateObject(int nOBType)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CConfigAnnotData* pAnnotD = NULL;
	pAnnotD = &pBox->m_pUserProfile->m_AD;
	if (nOBType == IDT_MEASURE)
	{
		CAMeasure* pMeasure = new CAMeasure(
			pAnnotD->m_configMeasure.m_crPen,
			pAnnotD->m_configMeasure.m_crFont,
			pAnnotD->m_configMeasure.m_nPenWidth,
			pAnnotD->m_configMeasure.m_nFontSizeFactor
		);
		pMeasure->m_nObjectType = IDT_MEASURE;
		return static_cast<CObject*>(pMeasure);
	}
	else if (nOBType == IDT_ARROW)
	{
		CAArrow* pArrow = new CAArrow(
			pAnnotD->m_configArrow.m_crPen,
			pAnnotD->m_configArrow.m_crFont,
			pAnnotD->m_configArrow.m_nPenWidth,
			pAnnotD->m_configArrow.m_nFontSizeFactor
		);
		pArrow->m_nObjectType = IDT_ARROW;
		return static_cast<CObject*>(pArrow);
	}
	else if (nOBType == IDT_ANGLE)
	{
		CAAngle* pAngle = new CAAngle(
			pAnnotD->m_configAngle.m_crPen,
			pAnnotD->m_configAngle.m_crFont,
			pAnnotD->m_configAngle.m_nPenWidth,
			pAnnotD->m_configAngle.m_nFontSizeFactor
		);
		pAngle->m_nObjectType = IDT_ANGLE;
		return static_cast<CObject*>(pAngle);
	}
	else if (nOBType == IDT_TEXT)
	{
		CALine* pText = new CALine(
			pAnnotD->m_configLine.m_crPen,
			pAnnotD->m_configLine.m_crFont,
			pAnnotD->m_configLine.m_nPenWidth,
			pAnnotD->m_configLine.m_nFontSizeFactor
		);
		pText->m_nObjectType = IDT_TEXT;
		return static_cast<CObject*>(pText);
	}
	else if (nOBType == IDT_RECTANGLE_ROI || nOBType == IDT_RECTANGLE_SHUTTER)
	{
		CARectangle* pRectRoi = new CARectangle(
			pAnnotD->m_configRect.m_crPen,
			pAnnotD->m_configRect.m_crFont,
			pAnnotD->m_configRect.m_nPenWidth,
			pAnnotD->m_configRect.m_nFontSizeFactor
		);
		if (nOBType == IDT_RECTANGLE_ROI)
			pRectRoi->m_nObjectType = IDT_RECTANGLE_ROI;
		else
			pRectRoi->m_nObjectType = IDT_RECTANGLE_SHUTTER;
		return static_cast<CObject*>(pRectRoi);
	}
	else if (nOBType == IDT_CROP)
	{
		CACrop* pCropRoi = new CACrop(
			pAnnotD->m_configRect.m_crPen,
			pAnnotD->m_configRect.m_crFont,
			pAnnotD->m_configRect.m_nPenWidth,
			pAnnotD->m_configRect.m_nFontSizeFactor
		);

		pCropRoi->m_nObjectType = IDT_CROP;

		return static_cast<CObject*>(pCropRoi);
	}
	else if (nOBType == IDT_OVAL_ROI || nOBType == IDT_OVAL_SHUTTER)
	{
		CAEllipse* pEllipse = new CAEllipse(
			pAnnotD->m_configEllipse.m_crPen,
			pAnnotD->m_configEllipse.m_crFont,
			pAnnotD->m_configEllipse.m_nPenWidth,
			pAnnotD->m_configEllipse.m_nFontSizeFactor
		);

		if (nOBType == IDT_OVAL_ROI)
			pEllipse->m_nObjectType = IDT_OVAL_ROI;
		else
			pEllipse->m_nObjectType = IDT_OVAL_SHUTTER;

		return static_cast<CObject*>(pEllipse);
	}
	else if (nOBType == IDT_FREE_ROI || nOBType == IDT_FREE_SHUTTER)
	{
		CAPolygon* pPolygon = new CAPolygon(
			pAnnotD->m_configPolygon.m_crPen,
			pAnnotD->m_configPolygon.m_crFont,
			pAnnotD->m_configPolygon.m_nPenWidth,
			pAnnotD->m_configPolygon.m_nFontSizeFactor
		);

		if (nOBType == IDT_FREE_ROI)
			pPolygon->m_nObjectType = IDT_FREE_ROI;
		else
			pPolygon->m_nObjectType = IDT_FREE_SHUTTER;

		return static_cast<CObject*>(pPolygon);
	}
	else if (nOBType == IDT_MARKING)
	{
		CAMarking* pMarking = new CAMarking;
		pMarking->m_nObjectType = IDT_MARKING;
		return static_cast<CObject*>(pMarking);
	}
	else if (nOBType == IDT_CALIBRATION)
	{
		CACalibration* pCalibration = new CACalibration;
		pCalibration->m_nObjectType = IDT_CALIBRATION;
		return static_cast<CObject*>(pCalibration);
	}
	else if (nOBType == IDT_RULER)
	{
		CARuler* pRuler = new CARuler;
		pRuler->m_nObjectType = IDT_RULER;
		//if (m_pFontRuler != NULL)
		//	pRuler->m_pFont = m_pFontRuler;
		return static_cast<CObject*>(pRuler);
	}
	else if (nOBType == IDT_DEMOGRAPHIC_INFO)
	{
		CADemographicInfo* pDemographic = new CADemographicInfo;
		pDemographic->m_nObjectType = IDT_DEMOGRAPHIC_INFO;
		//if (m_pFontDemographic != NULL)
		//	pDemographic->m_pFont = m_pFontDemographic;
		return static_cast<CObject*>(pDemographic);
	}
	else if (nOBType == IDT_IMAGE_POS)
	{
		CAImagePos* pImagePos = new CAImagePos;
		pImagePos->m_nObjectType = IDT_IMAGE_POS;
		//if (m_pFontImagePos != NULL)
		//	pImagePos->m_pFont = m_pFontImagePos;
		return static_cast<CObject*>(pImagePos);
	}
}

CStringW CAnnotationManager::IntToString(int nNum)
{
	CStringW str; 	wchar_t wchar[40] = { 0, };
	_itow(nNum, wchar, 10);
	str = wchar;
	return str;
}

void CAnnotationManager::OnLButtonDblClk(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default


}


// New - create mode : when click any tool button.
// Single Select - selector
// Multi Select - with ctrl

void CAnnotationManager::OnLButtonDown(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	m_bLButtonDown = TRUE;
	m_bLButtonUp = FALSE;

	m_ptLBtnDown = point;

	CheckAnnotMode(point);

	if (m_nAnnotMode == ANNOT_MODE_NEW)
	{
		OnLButtonDownNew(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_GRIP)
	{
		OnLButtonDownSelectGrip(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_OB_SINGLE || m_nAnnotMode == ANNOT_MODE_SELECT_OB_MULTI)
	{
		OnLButtonDownSelectObject(nFlags, point, pDC);
	}

}


void CAnnotationManager::OnLButtonUp(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	CRect rtInvalidate;

	m_ptLBtnUp = point;

	if (m_nAnnotMode == ANNOT_MODE_NEW)
	{
		OnLButtonUpNew(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_GRIP)
	{
		OnLButtonUpSelectGrip(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_OB_SINGLE || m_nAnnotMode == ANNOT_MODE_SELECT_OB_MULTI)
	{
		OnLButtonUpSelectObject(nFlags, point, pDC);
	}

	if (m_nAnnotMode == ANNOT_MODE_SELECT_OB_SINGLE || m_nAnnotMode == ANNOT_MODE_SELECT_OB_MULTI)
	{

	}
	else // draw new, modify and click empty space, initialize seletion of objects
	{
		POSITION pos = NULL;
		CAnnotation* pAnnot = NULL;
		pos = m_Annotation.GetHeadPosition();
		while (pos)
		{
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
			pAnnot->SetSelectionType(SELECT_NONE);
			pAnnot->SetMultiSelect(FALSE);
			m_pParentWnd->Invalidate(FALSE);
		}
	}
	m_bMouseMove = FALSE;
	m_bLButtonDown = FALSE;
	m_bLButtonUp = TRUE;
}


void CAnnotationManager::OnMouseMove(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	CRect rtInvalidate;
	// TRACE(_T("OnMouseMove: AnnotMode is %d \n"), m_nAnnotMode);
	if (m_nAnnotMode == ANNOT_MODE_NEW)
	{
		OnMouseMoveNew(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_GRIP)
	{
		OnMouseMoveSelectGrip(nFlags, point, pDC);
	}
	else if (m_nAnnotMode == ANNOT_MODE_SELECT_OB_SINGLE || m_nAnnotMode == ANNOT_MODE_SELECT_OB_MULTI)
	{
		if (m_bLButtonDown == TRUE)
			OnMouseMoveSelectObject(nFlags, point, pDC);
	}
}

void CAnnotationManager::CheckAnnotMode(CPoint point)
{
	// Control Key Check : need to be updated
	// Basic is new
	m_nAnnotMode = ANNOT_MODE_NEW;
	// If control is still down
	WORD wResult = ::GetKeyState(VK_CONTROL);
	BYTE btHigh = HIBYTE(wResult);
	if (btHigh & 0x01)
	{
		m_nAnnotMode = ANNOT_MODE_SELECT_OB_MULTI;

		POSITION pos = NULL;
		pos = m_Annotation.GetHeadPosition();
		while (pos)
		{
			CAnnotation* pAnnot = NULL;
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
			if (pAnnot->PtInSelectObject(point) == TRUE)
			{
				//m_nAnnotMode = ANNOT_MODE_SELECT_OB_SINGLE;
				m_nAnnotMode = ANNOT_MODE_SELECT_OB_MULTI;
				pAnnot->SetSelectionType(SELECT_OBJECT);
				pAnnot->SetMultiSelect(TRUE);
				pAnnot->m_bSelect = TRUE;
				break;
			}
		}
	}
	else
	{
		BOOL bNew = TRUE;
		POSITION pos = NULL;
		ClearSelection();
		pos = m_Annotation.GetHeadPosition();
		while (pos)
		{
			CAnnotation* pAnnot = NULL;
			pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));

			// point located at grip
			if (pAnnot->PtInSelectPoint(point) == TRUE)
			{
				bNew = FALSE;
				m_nAnnotMode = ANNOT_MODE_SELECT_GRIP;
				pAnnot->m_bSelect = TRUE;
				pAnnot->SetSelectionType(SELECT_POINT);
				break;
			} // ok
			else if (pAnnot->PtInSelectObject(point) == TRUE)
			{
				bNew = FALSE;
				m_nAnnotMode = ANNOT_MODE_SELECT_OB_SINGLE;
				pAnnot->m_bSelect = TRUE;
				pAnnot->SetSelectionType(SELECT_OBJECT);
				break;
			}
		}
		if (bNew) m_nAnnotMode = ANNOT_MODE_NEW;
	}
}


///////////////////////////////////////////////////////////////////////////////////////////
// New
void CAnnotationManager::OnLButtonDownNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CAMeasure*		pMeasure = NULL;
	CAArrow*			pArrow = NULL;
	CAAngle*			pAngle = NULL;
	CARectangle*		pRectRoi = NULL;
	CAEllipse*			pEllipse = NULL;
	CAPolygon*		pPolygon = NULL;
	CALine*				pText = NULL;
	CAMarking*		pMarking = NULL;
	CACalibration*	pCalibration = NULL;
	CACrop*			pCrop = NULL;
	
	int nTempX = 0;
	int nTempY = 0;

	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAMeasure*>(CreateObject(IDT_MEASURE));
			pMeasure = static_cast<CAMeasure*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pMeasure->SetPointStart(point);
			pMeasure->SetPointEnd(point);

			CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;

			pMeasure->m_ptRealStart = pMeasure->RewindCoordinate(point);
			pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(point);

			pMeasure->m_bSelect = TRUE;
			pMeasure->m_bDrawing = TRUE;
			m_Annotation.AddTail(pMeasure);
			pMeasure->KeepOldPoint();
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CACalibration*>(CreateObject(IDT_CALIBRATION));
			pCalibration = static_cast<CACalibration*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pCalibration->SetPointStart(point);
			pCalibration->SetPointEnd(point);

			CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;

			pCalibration->m_ptRealStart = pCalibration->RewindCoordinate(point);
			pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(point);

			pCalibration->m_bSelect = TRUE;
			m_Annotation.AddTail(pCalibration);
			pCalibration->KeepOldPoint();
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAArrow*>(CreateObject(IDT_ARROW));
			pArrow = static_cast<CAArrow*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pArrow->SetPointStart(point);
			pArrow->SetPointEnd(point);

			CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;

			pArrow->m_ptRealStart = pArrow->RewindCoordinate(point);
			pArrow->m_ptRealEnd = pArrow->RewindCoordinate(point);

			pArrow->m_bSelect = TRUE;
			m_Annotation.AddTail(pArrow);
			pArrow->KeepOldPoint();
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAAngle*>(CreateObject(IDT_ANGLE));
			pAngle = static_cast<CAAngle*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pAngle->SetPointStart(point);
			pAngle->SetPointEnd(point);
			pAngle->SetPointEnd2(point);

			//CPoint pt1 = pAngle->m_ptStart, pt2 = pAngle->m_ptEnd, pt3 = pAngle->m_ptEnd2;

			pAngle->m_ptRealStart = pAngle->RewindCoordinate(point);
			pAngle->m_ptRealEnd = pAngle->RewindCoordinate(point);
			pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);

			pAngle->m_bSelect = TRUE;
			m_Annotation.AddTail(pAngle);
			pAngle->KeepOldPoint();
		}
		else
		{
			pAngle = static_cast<CAAngle*>(m_pAnnot);
			if (pAngle->m_bFirstPos == TRUE)
			{
				pAngle->SetPointEnd2(point);
				pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
				pAngle->SetMouseMove(FALSE);
				pAngle->SetDrawGripRect(TRUE);
				pAngle->KeepOldPoint();
				m_pParentWnd->Invalidate(FALSE);
				m_pAnnot = NULL;
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CALine*>(CreateObject(IDT_TEXT));
			pText = static_cast<CALine*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pText->SetPointStart(point);
			pText->SetPointEnd(point);

			CPoint pt1 = pText->m_ptStart, pt2 = pText->m_ptEnd;

			pText->m_ptRealStart = pText->RewindCoordinate(point);
			pText->m_ptRealEnd = pText->RewindCoordinate(point);

			pText->m_bSelect = TRUE;
			m_Annotation.AddTail(pText);
			pText->KeepOldPoint();
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			if (m_nDrawCommand == IDT_RECTANGLE_SHUTTER)
			{
				m_pAnnot = static_cast<CARectangle*>(CreateObject(IDT_RECTANGLE_SHUTTER));
				pRectRoi = static_cast<CARectangle*>(m_pAnnot);
				pRectRoi->SetShutterMode(TRUE);
			}
			else
			{
				m_pAnnot = static_cast<CARectangle*>(CreateObject(IDT_RECTANGLE_ROI));
				pRectRoi = static_cast<CARectangle*>(m_pAnnot);
				pRectRoi->SetROIMode(TRUE);
			}

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pRectRoi->SetPointStart(point);
			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(point);
			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			pRectRoi->m_bSelect = TRUE;
			if (m_nDrawCommand == IDT_RECTANGLE_SHUTTER)
			{
				m_Annotation.AddHead(pRectRoi);
			}
			else
			{
				m_Annotation.AddTail(pRectRoi);
			}
			pRectRoi->KeepOldPoint();
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			if (CheckCropExist() == FALSE)
			{
				if (m_nDrawCommand == IDT_CROP)
				{
					m_pAnnot = static_cast<CACrop*>(CreateObject(IDT_CROP));
					pCrop = static_cast<CACrop*>(m_pAnnot);
					//pCrop->SetShutterMode(TRUE);
				}
				m_pAnnot->SetCoordinateMsg(m_CoordMsg);

				pCrop->SetPointStart(point);
				pCrop->SetPointEnd(point);

				CPoint pt1 = pCrop->m_ptStart, pt2 = pCrop->m_ptEnd;

				pCrop->m_ptRealStart = pCrop->RewindCoordinate(point);
				pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);

				pCrop->m_bSelect = TRUE;
				if (m_nDrawCommand == IDT_CROP)
				{
					m_Annotation.AddHead(pCrop);
				}
				pCrop->KeepOldPoint();
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			if (m_nDrawCommand == IDT_OVAL_SHUTTER)
			{
				m_pAnnot = static_cast<CAEllipse*>(CreateObject(IDT_OVAL_SHUTTER));
				pEllipse = static_cast<CAEllipse*>(m_pAnnot);
				pEllipse->SetShutterMode(TRUE);
			}
			else
			{
				m_pAnnot = static_cast<CAEllipse*>(CreateObject(IDT_OVAL_ROI));
				pEllipse = static_cast<CAEllipse*>(m_pAnnot);
				pEllipse->SetROIMode(TRUE);
			}

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pEllipse->SetPointStart(point);
			pEllipse->SetPointEnd(point);

			CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;

			pEllipse->m_ptRealStart = pEllipse->RewindCoordinate(point);
			pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(point);

			pEllipse->m_bSelect = TRUE;
			if (m_nDrawCommand == IDT_OVAL_SHUTTER)
			{
				m_Annotation.AddHead(pEllipse);
			}
			else
			{
				m_Annotation.AddTail(pEllipse);
			}
			pEllipse->KeepOldPoint();
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			if (m_nDrawCommand == IDT_FREE_SHUTTER)
			{
				m_pAnnot = static_cast<CAPolygon*>(CreateObject(IDT_FREE_SHUTTER));
				pPolygon = static_cast<CAPolygon*>(m_pAnnot);
				pPolygon->SetShutterMode(TRUE);
			}
			else
			{
				m_pAnnot = static_cast<CAPolygon*>(CreateObject(IDT_FREE_ROI));
				pPolygon = static_cast<CAPolygon*>(m_pAnnot);
				pPolygon->SetROIMode(TRUE);
			}

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			pPolygon->SetPointStart(point);
			pPolygon->SetPointEnd(point);

			CPoint pt1 = pPolygon->m_ptStart, pt2 = pPolygon->m_ptEnd;

			pPolygon->m_ptRealStart = pPolygon->RewindCoordinate(point);
			pPolygon->m_ptRealEnd = pPolygon->RewindCoordinate(point);

			pPolygon->AddPoint(pPolygon->m_ptRealEnd);

			pPolygon->m_bSelect = TRUE;
			if (m_nDrawCommand == IDT_FREE_SHUTTER)
			{
				m_Annotation.AddHead(pPolygon);
			}
			else
			{
				m_Annotation.AddTail(pPolygon);
			}
			pPolygon->KeepOldPoint();
		}
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAMarking*>(CreateObject(IDT_MARKING));
			pMarking = static_cast<CAMarking*>(m_pAnnot);
			pMarking->SetMousePoint(point);

			//pMarking->SetFont(_T("verdana"), RGB(255, 255, 255), 300);//_T("Arial Rounded MT Bold"); 
			pMarking->SetFont(_T("Arial"), RGB(255, 255, 255), 300);//_T("Arial Rounded MT Bold"); 
			pMarking->ApplyFont();
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

			if (pMarking->PopUpMarkingDlg() == FALSE)
			{
				delete pMarking;
				m_pAnnot = NULL;
				return;
			}

			CPoint pt1, pt2;
			if (pMarking->m_strText.GetLength() > 1)
			{
				nTempX = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX * pMarking->m_strText.GetLength() * 0.6;
				nTempY = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			}
			else
			{
				nTempX = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
				nTempY = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			}
			//nTempX = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
			//nTempY = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
			pMarking->m_nMarkSizeX = nTempX;
			pMarking->m_nMarkSizeY = nTempY;
			pt1.SetPoint(point.x - pMarking->m_nMarkSizeX / 2, point.y - pMarking->m_nMarkSizeY / 2);
			pt2.SetPoint(point.x + pMarking->m_nMarkSizeX / 2, point.y + pMarking->m_nMarkSizeY / 2);

			pMarking->SetPointStart(pt1);
			pMarking->SetPointEnd(pt2);

			pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
			pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);

			pMarking->m_bSelect = TRUE; 
			//if (pMarking->PopUpMarkingDlg() == FALSE)
			//{
			//	delete pMarking;
			//	m_pAnnot = NULL;
			//	return;
			//}
			m_Annotation.AddHead(pMarking);
			pMarking->KeepOldPoint();
			m_pParentWnd->Invalidate(FALSE);
		}
		break;
	default:
		return;
	}
}

void CAnnotationManager::OnMouseMoveNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CAArrow* pArrow = NULL;
	if (m_bLButtonDown == TRUE)
	{
		switch (m_nDrawCommand)
		{
		case IDT_MEASURE:
			if (m_pAnnot != NULL)
			{
				CAMeasure* pMeasure = NULL;
				pMeasure = static_cast<CAMeasure*>(m_pAnnot);
				pMeasure->SetMouseMove(TRUE);
				pMeasure->SetPointEnd(point);

				CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;

				pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(point);

				pMeasure->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
				//TRACE(_T("MOVE S: %03d, %03d, R: %03d, %03d\n"), pt1.x, pt1.y, m_pLineTemp->m_ptRealStart.x, m_pLineTemp->m_ptRealStart.y);
				//CRect rtClient;
				//m_pParentWnd->GetClientRect(&rtClient);
				//rtClient.DeflateRect(3,3);
				//m_pParentWnd->InvalidateRect(&rtClient, FALSE);
			}
			break;
		case IDT_CALIBRATION:
			if (m_pAnnot != NULL)
			{
				CACalibration* pCalibration = NULL;
				pCalibration = static_cast<CACalibration*>(m_pAnnot);
				pCalibration->SetMouseMove(TRUE);
				pCalibration->SetPointEnd(point);

				CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;

				pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(point);

				pCalibration->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_ARROW:
			if (m_pAnnot != NULL)
			{
				CAArrow* pArrow = NULL;
				pArrow = static_cast<CAArrow*>(m_pAnnot);
				pArrow->SetMouseMove(TRUE);
				pArrow->SetPointEnd(point);

				CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;

				pArrow->m_ptRealEnd = pArrow->RewindCoordinate(point);
				pArrow->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
				//CRect rtClient;
				///m_pParentWnd->GetClientRect(&rtClient);
				//rtClient.DeflateRect(3, 3);
				//m_pParentWnd->InvalidateRect(&rtClient, FALSE);
			}
			break;
		case IDT_ANGLE:
			if (m_pAnnot != NULL)
			{
				CAAngle* pAngle = NULL;
				pAngle = static_cast<CAAngle*>(m_pAnnot);

				if (pAngle->m_bFirstPos == FALSE)
				{
					pAngle->SetMouseMove(TRUE);
					pAngle->SetPointEnd(point);
					pAngle->SetPointEnd2(point);

					pAngle->m_ptRealEnd = pAngle->RewindCoordinate(point);
					pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
					pAngle->KeepOldPoint();
				}
				else
				{
					pAngle->SetMouseMove(TRUE);
					pAngle->SetPointEnd2(point);
					pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
					pAngle->KeepOldPoint();
				}
				m_pParentWnd->Invalidate(FALSE);
				//CRect rtClient;
				///m_pParentWnd->GetClientRect(&rtClient);
				//rtClient.DeflateRect(3, 3);
				//m_pParentWnd->InvalidateRect(&rtClient, FALSE);
			}
			break;
		case IDT_TEXT:
			if (m_pAnnot != NULL)
			{
				CALine* pText = NULL;
				pText = static_cast<CALine*>(m_pAnnot);
				pText->SetMouseMove(TRUE);
				pText->SetPointEnd(point);

				CPoint pt1 = pText->m_ptStart, pt2 = pText->m_ptEnd;

				pText->m_ptRealEnd = pText->RewindCoordinate(point);

				pText->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_RECTANGLE_ROI:
		case IDT_RECTANGLE_SHUTTER:
			if (m_pAnnot != NULL)
			{
				CARectangle* pRectRoi = NULL;
				pRectRoi = static_cast<CARectangle*>(m_pAnnot);
				pRectRoi->SetMouseMove(TRUE);
				pRectRoi->SetPointEnd(point);

				CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

				pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

				pRectRoi->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_CROP:
			if (m_pAnnot != NULL)
			{
				CACrop* pCrop = NULL;
				pCrop = static_cast<CACrop*>(m_pAnnot);
				pCrop->SetMouseMove(TRUE);
				pCrop->SetPointEnd(point);

				CPoint pt1 = pCrop->m_ptStart, pt2 = pCrop->m_ptEnd;

				pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);

				pCrop->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_OVAL_ROI:
		case IDT_OVAL_SHUTTER:
			if (m_pAnnot != NULL)
			{
				CAEllipse* pEllipse = NULL;
				pEllipse = static_cast<CAEllipse*>(m_pAnnot);
				pEllipse->SetMouseMove(TRUE);
				pEllipse->SetPointEnd(point);

				CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;

				pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(point);

				pEllipse->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_FREE_ROI:
		case IDT_FREE_SHUTTER:
			if (m_pAnnot != NULL)
			{
				CAPolygon* pPolygon = NULL;
				pPolygon = static_cast<CAPolygon*>(m_pAnnot);
				pPolygon->SetMouseMove(TRUE);
				pPolygon->SetPointEnd(point);

				CPoint pt1 = pPolygon->m_ptStart, pt2 = pPolygon->m_ptEnd;

				pPolygon->m_ptRealEnd = pPolygon->RewindCoordinate(point);

				pPolygon->AddPoint(pPolygon->m_ptRealEnd);

				pPolygon->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_MARKING:
			if (m_pAnnot != NULL)
			{
				CAMarking* pMarking = NULL;
				pMarking = static_cast<CAMarking*>(m_pAnnot);
				pMarking->SetMouseMove(TRUE);
				pMarking->SetMousePoint(point);
				/*	CPoint pt1, pt2;
				pt1.SetPoint(point.x - pMarking->m_nMarkSizeX / 2, point.y - pMarking->m_nMarkSizeY / 2);
				pt2.SetPoint(point.x + pMarking->m_nMarkSizeX / 2, point.y + pMarking->m_nMarkSizeY / 2);

				pMarking->SetPointStart(pt1);
				pMarking->SetPointEnd(pt2);

				pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
				pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);
				*/
				pMarking->KeepOldPoint();
				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		default:
			return;
		}
	}
	else
	{
		switch (m_nDrawCommand)
		{
		case IDT_MEASURE:
			break;
		case IDT_ARROW:
			break;
		case IDT_ANGLE:
			if (m_pAnnot != NULL)
			{
				CAAngle* pAngle = NULL;
				pAngle = static_cast<CAAngle*>(m_pAnnot);
				if (pAngle->m_bFirstPos == TRUE)
				{
					pAngle->SetMouseMove(TRUE);
					pAngle->SetPointEnd2(point);
					pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
					pAngle->KeepOldPoint();
				}
				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case IDT_MARKING:
			break;
		default:
			return;
		}
	}
}

void CAnnotationManager::OnLButtonUpNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CAArrow* pArrow = NULL;
	CRect rtInvalidate;
	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot != NULL)
		{
			CAMeasure* pMeasure = NULL;
			pMeasure = static_cast<CAMeasure*>(m_pAnnot);
			pMeasure->SetMouseMove(FALSE);
			pMeasure->SetPointEnd(point);

			CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;

			pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(point);

			//TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			pMeasure->m_bDrawing = FALSE;
			pMeasure->KeepOldPoint();
			pMeasure->SetDrawGripRect(TRUE);
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot != NULL)
		{
			//CACalibration* pCalibration = NULL;
			//pCalibration = static_cast<CACalibration*>(m_pAnnot);
			//pCalibration->SetMouseMove(FALSE);
			//pCalibration->SetPointEnd(point);

			//CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;

			//pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(point);

			////TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			//pCalibration->KeepOldPoint();
			//pCalibration->SetDrawGripRect(TRUE);
			//m_pAnnot = NULL;

			//// Cursor back /////////////////////////
			//CUniDataBox* pBox = NULL;
			//pBox = CUniDataBox::GetInstance();
			//pBox->SetTool(0);

			//((CImageWnd*)m_pParentWnd)->m_bToolIn = FALSE;
			//SetCursor(pBox->GetOldCursor());
			//ShowCursor(SW_SHOW);
			//////////////////////////////////////////

			//CCalibrationDlg dlg;
			//dlg.SetValue(pCalibration->GetLength(), pCalibration->m_fPixelSpacingX, pCalibration->m_fPixelSpacingY);
			//if (dlg.DoModal() == IDOK)
			//{
			//	// 0 : both, 1 : x, 2 : y
			//	int nType = dlg.GetInsertType();
			//	float fPixelValue = dlg.GetPixelValue();

			//	switch (nType)
			//	{
			//	case 0:
			//		((CImageWnd*)m_pParentWnd)->SetPixelSpacing(fPixelValue, fPixelValue);
			//		break;
			//	case 1:
			//		((CImageWnd*)m_pParentWnd)->SetPixelSpacing(fPixelValue, 0);
			//		break;
			//	case 2:
			//		((CImageWnd*)m_pParentWnd)->SetPixelSpacing(0, fPixelValue);
			//		break;
			//	default:
			//		break;
			//	}
			//}
			//pCalibration = (CACalibration*)m_Annotation.GetTail();
			//delete pCalibration;

			//m_Annotation.RemoveTail();
			//m_pParentWnd->Invalidate(FALSE);
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot != NULL)
		{
			CAArrow* pArrow = NULL;
			pArrow = static_cast<CAArrow*>(m_pAnnot);
			pArrow->SetMouseMove(FALSE);
			pArrow->SetPointEnd(point);

			CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;

			pArrow->m_ptRealEnd = pArrow->RewindCoordinate(point);

			//TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			pArrow->SetDrawGripRect(TRUE);
			pArrow->KeepOldPoint();
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot != NULL)
		{
			CAAngle* pAngle = NULL;
			pAngle = static_cast<CAAngle*>(m_pAnnot);
			pAngle->SetPointEnd2(point);
			pAngle->SetFirstPos(TRUE);
			pAngle->m_ptRealEnd = pAngle->RewindCoordinate(point);
			pAngle->KeepOldPoint();
			m_pParentWnd->Invalidate(FALSE);
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot != NULL)
		{
			CALine* pLine = NULL;
			pLine = static_cast<CALine*>(m_pAnnot);
			pLine->SetMouseMove(FALSE);
			pLine->SetPointEnd(point);

			CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;

			pLine->m_ptRealEnd = pLine->RewindCoordinate(point);

			//TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			pLine->KeepOldPoint();
			pLine->SetDrawGripRect(TRUE);
			m_pAnnot = NULL;
			m_pParentWnd->Invalidate(FALSE);

			//CTextInsertDlg textDlg;
			//if (textDlg.DoModal() == IDOK)
			//{
			//	pLine->m_strText = textDlg.GetText();
			//}
			m_pParentWnd->Invalidate(FALSE);
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot != NULL)
		{
			CARectangle* pRectRoi = NULL;
			pRectRoi = static_cast<CARectangle*>(m_pAnnot);
			pRectRoi->SetMouseMove(FALSE);
			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			//TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			pRectRoi->KeepOldPoint();
			pRectRoi->SetDrawGripRect(TRUE);
			if (m_nDrawCommand == IDT_RECTANGLE_ROI)
			{
				CRoiInfoMsg roiMsg;
				roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiRectangle(pRectRoi->m_ptStart, pRectRoi->m_ptEnd);
				pRectRoi->m_RoiInfoMsg = roiMsg;
				if (roiMsg.m_nTotalPixelNo == 0)
				{
					delete pRectRoi;
					m_Annotation.RemoveTail();
				}
			}
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_CROP:
		if (m_pAnnot != NULL)
		{
			CACrop* pCrop = NULL;
			pCrop = static_cast<CACrop*>(m_pAnnot);
			pCrop->SetMouseMove(FALSE);
			pCrop->SetPointEnd(point);

			CPoint pt1 = pCrop->m_ptStart, pt2 = pCrop->m_ptEnd;

			pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);

			pCrop->KeepOldPoint();
			pCrop->SetDrawGripRect(TRUE);

			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot != NULL)
		{
			CAEllipse* pEllipse = NULL;
			pEllipse = static_cast<CAEllipse*>(m_pAnnot);
			pEllipse->SetMouseMove(FALSE);
			pEllipse->SetPointEnd(point);

			CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;

			pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(point);

			//TRACE(_T("LBUN: %04d, %04d / %04d, %04d\n"), point.x, point.y, m_pLineTemp->m_ptRealStart, m_pLineTemp->m_ptRealEnd);
			pEllipse->KeepOldPoint();
			pEllipse->SetDrawGripRect(TRUE);
			if (m_nDrawCommand == IDT_OVAL_ROI)
			{
				CRoiInfoMsg roiMsg;
				roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiEllipse(pEllipse->m_ptStart, pEllipse->m_ptEnd);
				pEllipse->m_RoiInfoMsg = roiMsg;
				if (roiMsg.m_nTotalPixelNo == 0)
				{
					delete pEllipse;
					m_Annotation.RemoveTail();
				}
			}
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_pAnnot != NULL)
		{
			CAPolygon* pPolygon = NULL;
			pPolygon = static_cast<CAPolygon*>(m_pAnnot);
			pPolygon->SetMouseMove(FALSE);
			pPolygon->SetPointEnd(point);

			CPoint pt1 = pPolygon->m_ptStart, pt2 = pPolygon->m_ptEnd;

			pPolygon->m_ptRealEnd = pPolygon->RewindCoordinate(point);

			pPolygon->AddPoint(pPolygon->m_ptRealEnd);
			pPolygon->m_nPolyIndex -= 1; // l btn up mean that end of point. when set addPoint, increment of index will happen without data insert.
			pPolygon->KeepOldPoint();
			pPolygon->SetDrawGripRect(TRUE);
			if (m_nDrawCommand == IDT_FREE_ROI)
			{
				CRoiInfoMsg roiMsg;
				roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiFree(pPolygon->m_ptPolygon, pPolygon->m_nPolyIndex);
				pPolygon->m_RoiInfoMsg = roiMsg;
				if (roiMsg.m_nTotalPixelNo == 0)
				{
					delete pPolygon;
					m_Annotation.RemoveTail();
				}
			}
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case IDT_MARKING:
		if (m_pAnnot != NULL)
		{
			CAMarking* pMarking = NULL;
			pMarking = static_cast<CAMarking*>(m_pAnnot);
			pMarking->SetMouseMove(FALSE);
			pMarking->SetMousePoint(point);

			/*CPoint pt1, pt2;

			pt1.SetPoint(point.x - pMarking->m_nMarkSizeX / 2, point.y - pMarking->m_nMarkSizeY / 2);
			pt2.SetPoint(point.x + pMarking->m_nMarkSizeX / 2, point.y + pMarking->m_nMarkSizeY / 2);

			pMarking->SetPointStart(pt1);
			pMarking->SetPointEnd(pt2);

			pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
			pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);
			*/
			pMarking->m_bTextSetUp = TRUE;
			pMarking->KeepOldPoint();
			pMarking->SetDrawGripRect(TRUE);
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	default:
		return;
	}
}
///////////////////////////////////////////////////////////////////////////////////////////
// Select a point

void CAnnotationManager::OnLButtonDownSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CACrop*			pCrop = NULL;

	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));

				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;

					if (pMeasure->GetSelectionType() == SELECT_POINT)
					{
						if (pMeasure->m_bSelectStartPT == TRUE)
						{
							pMeasure->SwapTwoPoint(pMeasure->m_ptStart, pMeasure->m_ptEnd);
							pMeasure->SwapTwoPoint(pMeasure->m_ptRealStart, pMeasure->m_ptRealEnd);
							pMeasure->SwapTwoRect(pMeasure->m_rtGripStart, pMeasure->m_rtGripEnd);
						}
						pMeasure->m_bDrawing = TRUE;
						pMeasure->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));

				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;

					if (pCalibration->GetSelectionType() == SELECT_POINT)
					{
						if (pCalibration->m_bSelectStartPT == TRUE)
						{
							pCalibration->SwapTwoPoint(pCalibration->m_ptStart, pCalibration->m_ptEnd);
							pCalibration->SwapTwoPoint(pCalibration->m_ptRealStart, pCalibration->m_ptRealEnd);
							pCalibration->SwapTwoRect(pCalibration->m_rtGripStart, pCalibration->m_rtGripEnd);
						}

						pCalibration->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));

				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;

					if (pArrow->GetSelectionType() == SELECT_POINT)
					{
						if (pArrow->m_bSelectStartPT == TRUE)
						{
							pArrow->SwapTwoPoint(pArrow->m_ptStart, pArrow->m_ptEnd);
							pArrow->SwapTwoPoint(pArrow->m_ptRealStart, pArrow->m_ptRealEnd);
							pArrow->SwapTwoRect(pArrow->m_rtGripStart, pArrow->m_rtGripEnd);
						}

						pArrow->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ANGLE:
		break;
	case IDT_TEXT:
		/*if (m_pAnnot == NULL)
		{
		POSITION pos = NULL;
		CALine* pLine = NULL;
		pos = m_Annotation.GetHeadPosition();
		while (pos)
		{
		pLine = static_cast<CALine*>(m_Annotation.GetNext(pos));

		if (pLine != NULL)
		{
		if (pLine->m_nObjectType != IDT_TEXT)
		continue;

		if (pLine->GetSelectionType() == SELECT_POINT)
		{
		if (pLine->m_bSelectStartPT == TRUE)
		{
		//pLine->SwapTwoPoint(pLine->m_ptStart, pLine->m_ptEnd);
		//pLine->SwapTwoPoint(pLine->m_ptRealStart, pLine->m_ptRealEnd);
		//pLine->SwapTwoRect(pLine->m_rtGripStart, pLine->m_rtGripEnd);
		}
		pLine->KeepOldPoint();
		}
		}
		}
		}*/
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}

					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						if (pRectRoi->m_bSelectStartPT == TRUE)
						{
							pRectRoi->SwapTwoPoint(pRectRoi->m_ptStart, pRectRoi->m_ptEnd);
							pRectRoi->SwapTwoPoint(pRectRoi->m_ptRealStart, pRectRoi->m_ptRealEnd);
							pRectRoi->SwapTwoRect(pRectRoi->m_rtGripStart, pRectRoi->m_rtGripEnd);
						}

						pRectRoi->KeepOldPoint();
					}
					if (m_nDrawCommand == IDT_RECTANGLE_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiRectangle(pRectRoi->m_ptStart, pRectRoi->m_ptEnd);
						pRectRoi->m_RoiInfoMsg = roiMsg;
					}
				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));

				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}

					if (pCrop->GetSelectionType() == SELECT_POINT)
					{
						if (pCrop->m_bSelectStartPT == TRUE)
						{
							//pCrop->SwapTwoPoint(pCrop->m_ptStart, pCrop->m_ptEnd);
							//pCrop->SwapTwoPoint(pCrop->m_ptRealStart, pCrop->m_ptRealEnd);
							//pCrop->SwapTwoRect(pCrop->m_rtGripStart, pCrop->m_rtGripEnd);
						}

						pCrop->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));

				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}

					if (pEllipse->GetSelectionType() == SELECT_POINT)
					{
						if (pEllipse->m_bSelectStartPT == TRUE)
						{
							pEllipse->SwapTwoPoint(pEllipse->m_ptStart, pEllipse->m_ptEnd);
							pEllipse->SwapTwoPoint(pEllipse->m_ptRealStart, pEllipse->m_ptRealEnd);
							pEllipse->SwapTwoRect(pEllipse->m_rtGripStart, pEllipse->m_rtGripEnd);
						}

						pEllipse->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:

		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));

				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;

					if (pMarking->GetSelectionType() == SELECT_POINT)
					{
						pMarking->KeepOldPoint();
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAnnotationManager::OnMouseMoveSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));
				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;

					if (pMeasure->GetSelectionType() == SELECT_POINT)
					{
						pMeasure->SetPointEnd(point);
						CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;
						pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(point);

						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pMeasure->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));
				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;

					if (pCalibration->GetSelectionType() == SELECT_POINT)
					{
						pCalibration->SetPointEnd(point);
						CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;
						pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(point);

						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pCalibration->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));
				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;

					if (pArrow->GetSelectionType() == SELECT_POINT)
					{
						pArrow->SetPointEnd(point);
						CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;
						pArrow->m_ptRealEnd = pArrow->RewindCoordinate(point);

						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pArrow->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAAngle* pAngle = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pAngle = static_cast<CAAngle*>(m_Annotation.GetNext(pos));
				if (pAngle != NULL)
				{
					if (pAngle->m_nObjectType != IDT_ANGLE)
						continue;

					if (pAngle->GetSelectionType() == SELECT_POINT)
					{
						if (pAngle->m_bSelectStartPT == TRUE)
						{
							pAngle->SetPointStart(point);
							pAngle->m_ptRealStart = pAngle->RewindCoordinate(point);
						}
						else if (pAngle->m_bSelectEndPT == TRUE)
						{
							pAngle->SetPointEnd(point);
							pAngle->m_ptRealEnd = pAngle->RewindCoordinate(point);
						}
						else if (pAngle->m_bSelectEndPT2 == TRUE)
						{
							pAngle->SetPointEnd2(point);
							pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
						}
						pAngle->KeepOldPoint();
						m_pParentWnd->Invalidate(FALSE);

					}
				}
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CALine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CALine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != IDT_TEXT)
						continue;

					if (pLine->GetSelectionType() == SELECT_POINT)
					{
						if (pLine->m_bSelectStartPT)
						{
							pLine->SetPointStart(point);
							pLine->m_ptRealStart = pLine->RewindCoordinate(point);
						}
						else
						{
							pLine->SetPointEnd(point);
							pLine->m_ptRealEnd = pLine->RewindCoordinate(point);
						}
						m_pParentWnd->Invalidate(FALSE);
						pLine->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						pRectRoi->SetPointEnd(point);
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));
				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}
					if (pCrop->GetSelectionType() == SELECT_POINT)
					{
						if (pCrop->m_bResize == FALSE)
						{
							if (pCrop->m_rtGripStart.PtInRect(point) == TRUE)
							{
								pCrop->SetPointStart(point);
								pCrop->m_ptRealStart = pCrop->RewindCoordinate(point);
								pCrop->m_nGripPos = 0;
							}
							else if (pCrop->m_rtGripEnd.PtInRect(point) == TRUE)
							{
								pCrop->SetPointEnd(point);
								pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);
								pCrop->m_nGripPos = 1;
							}
							pCrop->m_bResize = TRUE;
						}
						else
						{
							if (pCrop->m_nGripPos == 0) // LT
							{
								pCrop->SetPointStart(point);
								pCrop->m_ptRealStart = pCrop->RewindCoordinate(point);
							}
							else if (pCrop->m_nGripPos == 1) // RB
							{
								pCrop->SetPointEnd(point);
								pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);
							}
						}
						
						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pCrop->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));
				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}
					if (pEllipse->GetSelectionType() == SELECT_POINT)
					{
						pEllipse->SetPointEnd(point);
						CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;
						pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(point);

						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pEllipse->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));
				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;

					if (pMarking->GetSelectionType() == SELECT_POINT)
					{
						if (pMarking->m_bSelectStartPT == TRUE)
						{
							// Fix the minimum size
							if (point.x > pMarking->m_ptEnd.x - 30 || point.y > pMarking->m_ptEnd.y - 30)
								continue;

							pMarking->SetPointStart(point);
							CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;
							pMarking->m_ptRealStart = pMarking->RewindCoordinate(point);
						}
						else
						{
							// Fix the minimum size
							if (point.x < pMarking->m_ptStart.x + 30 || point.y < pMarking->m_ptStart.y + 30)
								continue;
							pMarking->SetPointEnd(point);
							CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;
							pMarking->m_ptRealEnd = pMarking->RewindCoordinate(point);
						}
						pMarking->SetGripMove(TRUE);
						pMarking->SetMousePoint(point);
						m_pParentWnd->Invalidate(FALSE);

						pMarking->KeepOldPoint();
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAnnotationManager::OnLButtonUpSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));

				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;

					if (pMeasure->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;
						pMeasure->SetPointEnd(point);
						pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(point);

						rtInvalidate = pMeasure->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate);
						pMeasure->KeepOldPoint();
						pMeasure->m_bSelectStartPT = FALSE;
						pMeasure->m_bSelectEndPT = FALSE;
						pMeasure->m_bDrawing = FALSE;
						//m_pLineTemp = NULL;
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));

				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;

					if (pCalibration->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;
						pCalibration->SetPointEnd(point);
						pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(point);

						rtInvalidate = pCalibration->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate);
						pCalibration->KeepOldPoint();
						pCalibration->m_bSelectStartPT = FALSE;
						pCalibration->m_bSelectEndPT = FALSE;
						//m_pLineTemp = NULL;
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));

				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;

					if (pArrow->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;
						pArrow->SetPointEnd(point);
						pArrow->m_ptRealEnd = pArrow->RewindCoordinate(point);

						rtInvalidate = pArrow->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate);
						pArrow->KeepOldPoint();
						pArrow->m_bSelectStartPT = FALSE;
						pArrow->m_bSelectEndPT = FALSE;
						//m_pLineTemp = NULL;
					}
				}
			}
		}
		else
		{
			//	m_pLineTemp->SetPointEnd(point);
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAAngle* pAngle = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pAngle = static_cast<CAAngle*>(m_Annotation.GetNext(pos));
				if (pAngle != NULL)
				{
					if (pAngle->m_nObjectType != IDT_ANGLE)
						continue;

					if (pAngle->GetSelectionType() == SELECT_POINT)
					{
						if (pAngle->m_bSelectStartPT == TRUE)
						{
							pAngle->SetPointStart(point);
							pAngle->m_ptRealStart = pAngle->RewindCoordinate(point);
						}
						else if (pAngle->m_bSelectEndPT == TRUE)
						{
							pAngle->SetPointEnd(point);
							pAngle->m_ptRealEnd = pAngle->RewindCoordinate(point);
						}
						else if (pAngle->m_bSelectEndPT2 == TRUE)
						{
							pAngle->SetPointEnd2(point);
							pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(point);
						}
						pAngle->m_bSelectStartPT = FALSE;
						pAngle->m_bSelectEndPT = FALSE;
						pAngle->m_bSelectEndPT2 = FALSE;
						pAngle->KeepOldPoint();
						m_pParentWnd->Invalidate(FALSE);

					}
				}
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CALine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CALine*>(m_Annotation.GetNext(pos));

				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != IDT_TEXT)
						continue;

					if (pLine->GetSelectionType() == SELECT_POINT)
					{
						pLine->KeepOldPoint();
						pLine->m_bSelectStartPT = FALSE;
						pLine->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}
					if (m_nDrawCommand == IDT_RECTANGLE_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiRectangle(pRectRoi->m_ptStart, pRectRoi->m_ptEnd);
						pRectRoi->m_RoiInfoMsg = roiMsg;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->SetPointEnd(point);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

						//rtInvalidate = pRectRoi->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate);
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
						pRectRoi->m_bSelectStartPT = FALSE;
						pRectRoi->m_bSelectEndPT = FALSE;
						//m_pLineTemp = NULL;
					}


				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));

				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}

					if (pCrop->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						//CPoint pt1 = pCrop->m_ptStart, pt2 = pCrop->m_ptEnd;

						if (pCrop->m_nGripPos == 0) // LT
						{
							pCrop->SetPointStart(point);
							pCrop->m_ptRealStart = pCrop->RewindCoordinate(point);
						}
						else if (pCrop->m_nGripPos == 1) // RB
						{
							pCrop->SetPointEnd(point);
							pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);
						}
						pCrop->m_bResize = FALSE;

						//pCrop->SetPointEnd(point);
						//pCrop->m_ptRealEnd = pCrop->RewindCoordinate(point);

						//rtInvalidate = pRectRoi->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate);
						m_pParentWnd->Invalidate(FALSE);
						pCrop->KeepOldPoint();
						pCrop->m_bSelectStartPT = FALSE;
						pCrop->m_bSelectEndPT = FALSE;
						pCrop->m_bCropSizeMove = TRUE;
						//m_pLineTemp = NULL;
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));

				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}

					if (m_nDrawCommand == IDT_OVAL_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiEllipse(pEllipse->m_ptStart, pEllipse->m_ptEnd);
						pEllipse->m_RoiInfoMsg = roiMsg;
					}

					if (pEllipse->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;
						pEllipse->SetPointEnd(point);
						pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(point);

						//rtInvalidate = pEllipse->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate);
						m_pParentWnd->Invalidate(FALSE);
						pEllipse->KeepOldPoint();
						pEllipse->m_bSelectStartPT = FALSE;
						pEllipse->m_bSelectEndPT = FALSE;
						//m_pLineTemp = NULL;
					}

				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));

				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;
					if (pMarking->GetSelectionType() == SELECT_POINT)
					{
						CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;

						pMarking->SetGripMove(FALSE);
						pMarking->SetMousePoint(point);

						m_pParentWnd->Invalidate(FALSE);
						pMarking->KeepOldPoint();
						pMarking->m_bSelectStartPT = FALSE;
						pMarking->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	default:
		return;
	}
}
///////////////////////////////////////////////////////////////////////////////////////////
// Select a object
// 2 type : 1. lbdown (if select)> move 2. lbdown (if select) > lbup > lbdown move
void CAnnotationManager::OnLButtonDownSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	//change color (selected)
	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));
				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;
					if (pMeasure->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						//m_ptBase = pLine->RewindCoordinate(point);
						//pLine->SetPtBase(pLine->RewindCoordinate(point));
						pMeasure->SetPtBase(point);
						pMeasure->m_bDrawing = TRUE;
						pMeasure->m_ptObMoveStart = pMeasure->m_ptStart;
						pMeasure->m_ptObMoveEnd = pMeasure->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));
				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;
					if (pCalibration->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						//m_ptBase = pLine->RewindCoordinate(point);
						//pLine->SetPtBase(pLine->RewindCoordinate(point));
						pCalibration->SetPtBase(point);
						pCalibration->m_ptObMoveStart = pCalibration->m_ptStart;
						pCalibration->m_ptObMoveEnd = pCalibration->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));
				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;
					if (pArrow->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						//m_ptBase = pLine->RewindCoordinate(point);
						//pLine->SetPtBase(pLine->RewindCoordinate(point));
						pArrow->SetPtBase(point);
						pArrow->m_ptObMoveStart = pArrow->m_ptStart;
						pArrow->m_ptObMoveEnd = pArrow->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAAngle* pAngle = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pAngle = static_cast<CAAngle*>(m_Annotation.GetNext(pos));
				if (pAngle != NULL)
				{
					if (pAngle->m_nObjectType != IDT_ANGLE)
						continue;
					if (pAngle->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pAngle->SetPtBase(point);
						pAngle->m_ptObMoveStart = pAngle->m_ptStart;
						pAngle->m_ptObMoveEnd = pAngle->m_ptEnd;
						pAngle->m_ptObMoveEnd2 = pAngle->m_ptEnd2;
					}
				}
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CALine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CALine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != IDT_TEXT)
						continue;
					if (pLine->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pLine->SetPtBase(point);
						pLine->m_ptObMoveStart = pLine->m_ptStart;
						pLine->m_ptObMoveEnd = pLine->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pRectRoi->SetPtBase(point);
						pRectRoi->m_ptObMoveStart = pRectRoi->m_ptStart;
						pRectRoi->m_ptObMoveEnd = pRectRoi->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));
				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}
					if (pCrop->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pCrop->SetPtBase(point);
						pCrop->m_ptObMoveStart = pCrop->m_ptStart;
						pCrop->m_ptObMoveEnd = pCrop->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));
				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}
					if (pEllipse->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pEllipse->SetPtBase(point);
						pEllipse->m_ptObMoveStart = pEllipse->m_ptStart;
						pEllipse->m_ptObMoveEnd = pEllipse->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPolygon* pPolygon = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pPolygon = static_cast<CAPolygon*>(m_Annotation.GetNext(pos));
				if (pPolygon != NULL)
				{
					if (pPolygon->m_nObjectType != IDT_FREE_ROI)
					{
						if (pPolygon->m_nObjectType != IDT_FREE_SHUTTER)
							continue;
					}
					if (pPolygon->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pPolygon->SetPtBase(point);
						//pPolygon->m_ptObMoveStart = pPolygon->m_ptStart;
						//pPolygon->m_ptObMoveEnd = pPolygon->m_ptEnd;
					}
				}
			}
		}
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));
				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;
					if (pMarking->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						/////////////////////////////////////////////////////////////////////////////////////
						
						pMarking->m_bIgnoreReverseFlip = FALSE;

						pMarking->SetMousePoint(point);
						//m_pAnnot->SetCoordinateMsg(m_CoordMsg);

						CPoint pt1, pt2; int nTempX = 0, nTempY = 0;
						nTempX = pBox->m_pUserProfile->m_VD.m_nMarkingSizeX;
						nTempY = pBox->m_pUserProfile->m_VD.m_nMarkingSizeY;
						pt1.SetPoint(point.x - pMarking->m_nMarkSizeX / 2, point.y - pMarking->m_nMarkSizeY / 2);
						pt2.SetPoint(point.x + pMarking->m_nMarkSizeX / 2, point.y + pMarking->m_nMarkSizeY / 2);

						pMarking->SetPointStart(pt1);
						pMarking->SetPointEnd(pt2);

						pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
						pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);
						//////////////////////////////////////////////////////////////////////////////////////////
						pMarking->SetPtBase(point);
						pMarking->m_ptObMoveStart = pMarking->m_ptStart;
						pMarking->m_ptObMoveEnd = pMarking->m_ptEnd;
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAnnotationManager::OnMouseMoveSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	int movex = 0, movey = 0;
	// cal moving distance x / y and apply to point
	CPoint ptMove(0, 0), ptNew(0, 0);

	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));
				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;

					if (pMeasure->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pMeasure->GetPtBase().x;
						ptMove.y = point.y - pMeasure->GetPtBase().y;

						pMeasure->SetPointStart(pMeasure->m_ptObMoveStart + ptMove);
						pMeasure->SetPointEnd(pMeasure->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pMeasure->m_ptStart, pt2 = pMeasure->m_ptEnd;
						pMeasure->m_ptRealStart = pMeasure->RewindCoordinate(pt1);
						pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pMeasure->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));
				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;

					if (pCalibration->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pCalibration->GetPtBase().x;
						ptMove.y = point.y - pCalibration->GetPtBase().y;

						pCalibration->SetPointStart(pCalibration->m_ptObMoveStart + ptMove);
						pCalibration->SetPointEnd(pCalibration->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pCalibration->m_ptStart, pt2 = pCalibration->m_ptEnd;
						pCalibration->m_ptRealStart = pCalibration->RewindCoordinate(pt1);
						pCalibration->m_ptRealEnd = pCalibration->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pCalibration->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));
				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;

					if (pArrow->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pArrow->GetPtBase().x;
						ptMove.y = point.y - pArrow->GetPtBase().y;

						pArrow->SetPointStart(pArrow->m_ptObMoveStart + ptMove);
						pArrow->SetPointEnd(pArrow->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pArrow->m_ptStart, pt2 = pArrow->m_ptEnd;
						pArrow->m_ptRealStart = pArrow->RewindCoordinate(pt1);
						pArrow->m_ptRealEnd = pArrow->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pArrow->m_ptRealStart.x, pArrow->m_ptRealStart.y,
						//	pArrow->m_ptRealEnd.x, pArrow->m_ptRealEnd.y, pArrow->m_ptBase.x, pArrow->m_ptBase.y, pArrow->m_ptObMoveStart.x, pArrow->m_ptObMoveStart.y,
						//	pArrow->m_ptObMoveEnd.x, pArrow->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pArrow->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAAngle* pAngle = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pAngle = static_cast<CAAngle*>(m_Annotation.GetNext(pos));
				if (pAngle != NULL)
				{
					if (pAngle->m_nObjectType != IDT_ANGLE)
						continue;

					if (pAngle->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;

						ptMove.x = point.x - pAngle->GetPtBase().x;
						ptMove.y = point.y - pAngle->GetPtBase().y;

						pAngle->SetPointStart(pAngle->m_ptObMoveStart + ptMove);
						pAngle->SetPointEnd(pAngle->m_ptObMoveEnd + ptMove);
						pAngle->SetPointEnd2(pAngle->m_ptObMoveEnd2 + ptMove);

						CPoint pt1 = pAngle->m_ptStart, pt2 = pAngle->m_ptEnd, pt3 = pAngle->m_ptEnd2;
						pAngle->m_ptRealStart = pAngle->RewindCoordinate(pt1);
						pAngle->m_ptRealEnd = pAngle->RewindCoordinate(pt2);
						pAngle->m_ptRealEnd2 = pAngle->RewindCoordinate(pt3);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pAngle->m_ptRealStart.x, pAngle->m_ptRealStart.y,
						//	pAngle->m_ptRealEnd.x, pAngle->m_ptRealEnd.y, pAngle->m_ptBase.x, pAngle->m_ptBase.y, pAngle->m_ptObMoveStart.x, pAngle->m_ptObMoveStart.y,
						//	pAngle->m_ptObMoveEnd.x, pAngle->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pAngle->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CALine* pText = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pText = static_cast<CALine*>(m_Annotation.GetNext(pos));
				if (pText != NULL)
				{
					if (pText->m_nObjectType != IDT_TEXT)
						continue;

					if (pText->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pText->GetPtBase().x;
						ptMove.y = point.y - pText->GetPtBase().y;

						pText->SetPointStart(pText->m_ptObMoveStart + ptMove);
						pText->SetPointEnd(pText->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pText->m_ptStart, pt2 = pText->m_ptEnd;
						pText->m_ptRealStart = pText->RewindCoordinate(pt1);
						pText->m_ptRealEnd = pText->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pText->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}

					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pRectRoi->GetPtBase().x;
						ptMove.y = point.y - pRectRoi->GetPtBase().y;

						pRectRoi->SetPointStart(pRectRoi->m_ptObMoveStart + ptMove);
						pRectRoi->SetPointEnd(pRectRoi->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(pt1);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));
				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}
					if (pCrop->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pCrop->GetPtBase().x;
						ptMove.y = point.y - pCrop->GetPtBase().y;

						pCrop->SetPointStart(pCrop->m_ptObMoveStart + ptMove);
						pCrop->SetPointEnd(pCrop->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pCrop->m_ptStart, pt2 = pCrop->m_ptEnd;
						pCrop->m_ptRealStart = pCrop->RewindCoordinate(pt1);
						pCrop->m_ptRealEnd = pCrop->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pCrop->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));
				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}

					if (pEllipse->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pEllipse->GetPtBase().x;
						ptMove.y = point.y - pEllipse->GetPtBase().y;

						pEllipse->SetPointStart(pEllipse->m_ptObMoveStart + ptMove);
						pEllipse->SetPointEnd(pEllipse->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pEllipse->m_ptStart, pt2 = pEllipse->m_ptEnd;
						pEllipse->m_ptRealStart = pEllipse->RewindCoordinate(pt1);
						pEllipse->m_ptRealEnd = pEllipse->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						m_pParentWnd->Invalidate(FALSE);
						pEllipse->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPolygon* pPolygon = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pPolygon = static_cast<CAPolygon*>(m_Annotation.GetNext(pos));
				if (pPolygon != NULL)
				{
					if (pPolygon->m_nObjectType != IDT_FREE_ROI)
					{
						if (pPolygon->m_nObjectType != IDT_FREE_SHUTTER)
							continue;
					}

					if (pPolygon->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						CPoint pt1, pt2;
						pt1 = pPolygon->RewindCoordinate(point);
						pt2 = pPolygon->RewindCoordinate(pPolygon->GetPtBase());

						ptMove = pt1 - pt2;

						pPolygon->MovePoint(ptMove);

						m_pParentWnd->Invalidate(FALSE);
						pPolygon->KeepOldPoint();
					}
				}
			}
		}
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));
				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;

					if (pMarking->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pMarking->GetPtBase().x;
						ptMove.y = point.y - pMarking->GetPtBase().y;

						pMarking->SetPointStart(pMarking->m_ptObMoveStart + ptMove);
						pMarking->SetPointEnd(pMarking->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;
						pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
						pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);

						//TRACE(_T("REAL- S: %04d %04d, E: %04d %04d, BASE: %04d, %04d, ObMove- S: %04d, %04d, E: %04d, %04d\n"), pMeasure->m_ptRealStart.x, pMeasure->m_ptRealStart.y,
						//	pMeasure->m_ptRealEnd.x, pMeasure->m_ptRealEnd.y, pMeasure->m_ptBase.x, pMeasure->m_ptBase.y, pMeasure->m_ptObMoveStart.x, pMeasure->m_ptObMoveStart.y,
						//	pMeasure->m_ptObMoveEnd.x, pMeasure->m_ptObMoveEnd.y);

						//pMarking->SetMousePoint(point);
						m_pParentWnd->Invalidate(FALSE);
						pMarking->KeepOldPoint();
					}
				}
			}
		}
		break;
	default:
		return;
	}

	// save as original
}

void CAnnotationManager::OnLButtonUpSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case IDT_MEASURE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMeasure* pMeasure = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMeasure = static_cast<CAMeasure*>(m_Annotation.GetNext(pos));
				if (pMeasure != NULL)
				{
					if (pMeasure->m_nObjectType != IDT_MEASURE)
						continue;
					if (pMeasure->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						rtInvalidate = pMeasure->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						pMeasure->m_bDrawing = FALSE;
						pMeasure->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_CALIBRATION:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACalibration* pCalibration = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCalibration = static_cast<CACalibration*>(m_Annotation.GetNext(pos));
				if (pCalibration != NULL)
				{
					if (pCalibration->m_nObjectType != IDT_CALIBRATION)
						continue;
					if (pCalibration->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						rtInvalidate = pCalibration->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						pCalibration->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_ARROW:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAArrow* pArrow = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pArrow = static_cast<CAArrow*>(m_Annotation.GetNext(pos));
				if (pArrow != NULL)
				{
					if (pArrow->m_nObjectType != IDT_ARROW)
						continue;
					if (pArrow->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						rtInvalidate = pArrow->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						pArrow->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_ANGLE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAAngle* pAngle = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pAngle = static_cast<CAAngle*>(m_Annotation.GetNext(pos));
				if (pAngle != NULL)
				{
					if (pAngle->m_nObjectType != IDT_ANGLE)
						continue;
					if (pAngle->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						rtInvalidate = pAngle->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						pAngle->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CALine* pText = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pText = static_cast<CALine*>(m_Annotation.GetNext(pos));
				if (pText != NULL)
				{
					if (pText->m_nObjectType != IDT_MEASURE)
						continue;
					if (pText->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						//rtInvalidate = pText->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						m_pParentWnd->Invalidate(FALSE);
						pText->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CARectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CARectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != IDT_RECTANGLE_ROI)
					{
						if (pRectRoi->m_nObjectType != IDT_RECTANGLE_SHUTTER)
							continue;
					}

					if (m_nDrawCommand == IDT_RECTANGLE_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiRectangle(pRectRoi->m_ptStart, pRectRoi->m_ptEnd);
						pRectRoi->m_RoiInfoMsg = roiMsg;
					}

					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						//rtInvalidate = pRectRoi->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case IDT_CROP:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CACrop* pCrop = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pCrop = static_cast<CACrop*>(m_Annotation.GetNext(pos));
				if (pCrop != NULL)
				{
					if (pCrop->m_nObjectType != IDT_CROP)
					{
							continue;
					}
					if (pCrop->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;

						m_pParentWnd->Invalidate(FALSE);
						pCrop->SetPtBase(CPoint(0, 0));
						CPoint ptMove;
						
						ptMove.x = m_ptLBtnUp.x - m_ptLBtnDown.x;
						ptMove.y = m_ptLBtnUp.y - m_ptLBtnDown.y;

						POSITION pos2 = NULL;
						pos2 = m_Annotation.GetHeadPosition();
						while (pos2)
						{
							CAnnotation* pAnn = (CAnnotation*)m_Annotation.GetNext(pos2);
							if (pAnn->GetOBType() == IDT_MARKING)
							{
								CAMarking* pMarking = static_cast<CAMarking*>(pAnn);
								pMarking->m_ptStart += ptMove;
								pMarking->m_ptEnd += ptMove;

								CPoint pt1 = pMarking->m_ptStart, pt2 = pMarking->m_ptEnd;
								pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
								pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);

								m_pParentWnd->Invalidate(FALSE);
								pMarking->KeepOldPoint();
							}
						}
					}
				}
			}
		}
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAEllipse* pEllipse = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pEllipse = static_cast<CAEllipse*>(m_Annotation.GetNext(pos));
				if (pEllipse != NULL)
				{
					if (pEllipse->m_nObjectType != IDT_OVAL_ROI)
					{
						if (pEllipse->m_nObjectType != IDT_OVAL_SHUTTER)
							continue;
					}


					if (m_nDrawCommand == IDT_OVAL_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiEllipse(pEllipse->m_ptStart, pEllipse->m_ptEnd);
						pEllipse->m_RoiInfoMsg = roiMsg;
					}

					if (pEllipse->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						//rtInvalidate = pEllipse->CalInvalidateRegion();
						m_pParentWnd->Invalidate(FALSE);
						pEllipse->SetPtBase(CPoint(0, 0));
					}


				}
			}
		}
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPolygon* pPolygon = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pPolygon = static_cast<CAPolygon*>(m_Annotation.GetNext(pos));
				if (pPolygon != NULL)
				{
					if (pPolygon->m_nObjectType != IDT_FREE_ROI)
					{
						if (pPolygon->m_nObjectType != IDT_FREE_SHUTTER)
							continue;
					}
					if (pPolygon->GetSelectionType() == SELECT_OBJECT)
					{
						pPolygon->MoveClosing();
						pPolygon->SetPtBase(CPoint(0, 0));
					}
					if (m_nDrawCommand == IDT_FREE_ROI)
					{
						CRoiInfoMsg roiMsg;
						roiMsg = ((CImageWnd*)m_pParentWnd)->m_pUniImage->CalRoiFree(pPolygon->m_ptPolygon, pPolygon->m_nPolyIndex);
						pPolygon->m_RoiInfoMsg = roiMsg;

					}
					m_pParentWnd->Invalidate(FALSE);
				}
			}
		}
		break;
	case IDT_MARKING:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAMarking* pMarking = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pMarking = static_cast<CAMarking*>(m_Annotation.GetNext(pos));
				if (pMarking != NULL)
				{
					if (pMarking->m_nObjectType != IDT_MARKING)
						continue;

					if (pMarking->GetSelectionType() == SELECT_OBJECT)
					{
						pMarking->SetMousePoint(point);
						m_pParentWnd->Invalidate(FALSE);
						pMarking->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAnnotationManager::ClearSelection()
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		pAnnot->m_bMultiSelect = 0;
		pAnnot->m_bSelect = FALSE;
		pAnnot->m_nSelectionType = SELECT_NONE;
	}
	//m_pAnnot = NULL;
}

BOOL CAnnotationManager::CheckSelection(UINT nFlags, CPoint point)
{
	POSITION pos = NULL;
	int nOBType = 0;
	BOOL bCheck = FALSE;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnot->CheckSelection(nFlags, point))
		{
			bCheck = TRUE;
		}
	}
	// nothing selected?
	return bCheck;
}
//BOOL CAnnotationManager::CheckCropExist()
//{
//	POSITION pos = NULL;
//	BOOL bCheck = FALSE;
//
//	pos = m_Annotation.GetHeadPosition();
//	while (pos)
//	{
//		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
//		if (pAnnot->GetOBType() == IDT_CROP)
//		{
//			bCheck = TRUE;
//			break;
//		}
//	}
//	return bCheck;
//}
int  CAnnotationManager::GetSelectedOBType(UINT nFlags, CPoint point)
{
	POSITION pos = NULL;
	BOOL bChecked = FALSE;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnot->CheckSelection(nFlags, point) == TRUE)
		{
			return pAnnot->m_nObjectType;
		}
	}
	// nothing selected?
	return 0;
}

BOOL CAnnotationManager::SetCoordinateCorrection(CCoordinateMsg msg)
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		pAnnot->SetCoordinateMsg(msg);
	}
	m_CoordMsg = msg;
	return TRUE;
}

void CAnnotationManager::PackAnnotation()
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	m_strPackedAnnot.Empty();
	CPoint ptImageMove;

	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		switch (pAnnot->m_nObjectType)
		{
		case IDT_MEASURE:
		{
			CAMeasure* pMeasure = static_cast<CAMeasure*> (pAnnot);
			ptImageMove.x = pMeasure->m_rtDisplay.left;
			ptImageMove.y = pMeasure->m_rtDisplay.top;
			pMeasure->m_ptRealDisplay = pMeasure->RewindCoordinate(ptImageMove);

			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_MEASURE,
				pMeasure->m_ptRealStart.x - pMeasure->m_ptRealDisplay.x,
				pMeasure->m_ptRealStart.y - pMeasure->m_ptRealDisplay.y,
				pMeasure->m_ptRealEnd.x - pMeasure->m_ptRealDisplay.x,
				pMeasure->m_ptRealEnd.y - pMeasure->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}

		break;
		case IDT_ARROW:
		{
			CAArrow* pArrow = static_cast<CAArrow*> (pAnnot);
			ptImageMove.x = pArrow->m_rtDisplay.left;
			ptImageMove.y = pArrow->m_rtDisplay.top;
			pArrow->m_ptRealDisplay = pArrow->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_ARROW,
				pArrow->m_ptRealStart.x - pArrow->m_ptRealDisplay.x,
				pArrow->m_ptRealStart.y - pArrow->m_ptRealDisplay.y,
				pArrow->m_ptRealEnd.x - pArrow->m_ptRealDisplay.x,
				pArrow->m_ptRealEnd.y - pArrow->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_ANGLE:
		{
			CAAngle* pAngle = static_cast<CAAngle*> (pAnnot);
			ptImageMove.x = pAngle->m_rtDisplay.left;
			ptImageMove.y = pAngle->m_rtDisplay.top;
			pAngle->m_ptRealDisplay = pAngle->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^%d^%d^|", IDT_ANGLE,
				pAngle->m_ptRealStart.x - pAngle->m_ptRealDisplay.x,
				pAngle->m_ptRealStart.y - pAngle->m_ptRealDisplay.y,
				pAngle->m_ptRealEnd.x - pAngle->m_ptRealDisplay.x,
				pAngle->m_ptRealEnd.y - pAngle->m_ptRealDisplay.y,
				pAngle->m_ptRealEnd2.x - pAngle->m_ptRealDisplay.x,
				pAngle->m_ptRealEnd2.y - pAngle->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_TEXT:
		{
			CALine* pText = static_cast<CALine*> (pAnnot);
			ptImageMove.x = pText->m_rtDisplay.left;
			ptImageMove.y = pText->m_rtDisplay.top;
			pText->m_ptRealDisplay = pText->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^%s^|", IDT_TEXT,
				pText->m_ptRealStart.x - pText->m_ptRealDisplay.x,
				pText->m_ptRealStart.y - pText->m_ptRealDisplay.y,
				pText->m_ptRealEnd.x - pText->m_ptRealDisplay.x,
				pText->m_ptRealEnd.y - pText->m_ptRealDisplay.y,
				pText->m_strText);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_RECTANGLE_ROI:
		{
			CARectangle* pRectRoi = static_cast<CARectangle*> (pAnnot);
			ptImageMove.x = pRectRoi->m_rtDisplay.left;
			ptImageMove.y = pRectRoi->m_rtDisplay.top;
			pRectRoi->m_ptRealDisplay = pRectRoi->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_RECTANGLE_ROI,
				pRectRoi->m_ptRealStart.x - pRectRoi->m_ptRealDisplay.x,
				pRectRoi->m_ptRealStart.y - pRectRoi->m_ptRealDisplay.y,
				pRectRoi->m_ptRealEnd.x - pRectRoi->m_ptRealDisplay.x,
				pRectRoi->m_ptRealEnd.y - pRectRoi->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_RECTANGLE_SHUTTER:
		{
			CARectangle* pRectShutter = static_cast<CARectangle*> (pAnnot);
			ptImageMove.x = pRectShutter->m_rtDisplay.left;
			ptImageMove.y = pRectShutter->m_rtDisplay.top;
			pRectShutter->m_ptRealDisplay = pRectShutter->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_RECTANGLE_SHUTTER,
				pRectShutter->m_ptRealStart.x - pRectShutter->m_ptRealDisplay.x,
				pRectShutter->m_ptRealStart.y - pRectShutter->m_ptRealDisplay.y,
				pRectShutter->m_ptRealEnd.x - pRectShutter->m_ptRealDisplay.x,
				pRectShutter->m_ptRealEnd.y - pRectShutter->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_OVAL_ROI:
		{
			CAEllipse* pEllipse = static_cast<CAEllipse*> (pAnnot);
			ptImageMove.x = pEllipse->m_rtDisplay.left;
			ptImageMove.y = pEllipse->m_rtDisplay.top;
			pEllipse->m_ptRealDisplay = pEllipse->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_OVAL_ROI,
				pEllipse->m_ptRealStart.x - pEllipse->m_ptRealDisplay.x,
				pEllipse->m_ptRealStart.y - pEllipse->m_ptRealDisplay.y,
				pEllipse->m_ptRealEnd.x - pEllipse->m_ptRealDisplay.x,
				pEllipse->m_ptRealEnd.y - pEllipse->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_OVAL_SHUTTER:
		{
			CAEllipse* pOvalShutter = static_cast<CAEllipse*> (pAnnot);
			ptImageMove.x = pOvalShutter->m_rtDisplay.left;
			ptImageMove.y = pOvalShutter->m_rtDisplay.top;
			pOvalShutter->m_ptRealDisplay = pOvalShutter->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^%d^%d^%d^|", IDT_OVAL_SHUTTER,
				pOvalShutter->m_ptRealStart.x - pOvalShutter->m_ptRealDisplay.x,
				pOvalShutter->m_ptRealStart.y - pOvalShutter->m_ptRealDisplay.y,
				pOvalShutter->m_ptRealEnd.x - pOvalShutter->m_ptRealDisplay.x,
				pOvalShutter->m_ptRealEnd.y - pOvalShutter->m_ptRealDisplay.y);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_FREE_ROI:
		{
			CAPolygon* pPolygon = static_cast<CAPolygon*> (pAnnot);
			ptImageMove.x = pPolygon->m_rtDisplay.left;
			ptImageMove.y = pPolygon->m_rtDisplay.top;
			pPolygon->m_ptRealDisplay = pPolygon->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^", IDT_FREE_ROI,
				pPolygon->m_nPolyIndex);

			for (int i = 0; i < pPolygon->m_nPolyIndex; i++)
			{
				CString strCoord;
				strCoord.Format(L"%d^%d^",
					pPolygon->m_ptRealPolygon[i].x - pPolygon->m_ptRealDisplay.x,
					pPolygon->m_ptRealPolygon[i].y - pPolygon->m_ptRealDisplay.y);
				str += strCoord;
			}
			str += L"|";
			m_strPackedAnnot += str;
		}
		break;
		case IDT_FREE_SHUTTER:
		{
			CAPolygon* pFreeShutter = static_cast<CAPolygon*> (pAnnot);
			ptImageMove.x = pFreeShutter->m_rtDisplay.left;
			ptImageMove.y = pFreeShutter->m_rtDisplay.top;
			pFreeShutter->m_ptRealDisplay = pFreeShutter->RewindCoordinate(ptImageMove);
			CString str;
			str.Format(L"%d^%d^", IDT_FREE_SHUTTER,
				pFreeShutter->m_nPolyIndex);
			/*str.Format(L"%d^%d^%d^%d^%d^|", IDT_FREE_SHUTTER,
			pFreeShutter->m_ptRealStart.x,
			pFreeShutter->m_ptRealStart.y,
			pFreeShutter->m_ptRealEnd.x,
			pFreeShutter->m_ptRealEnd.y);
			*/
			for (int i = 0; i < pFreeShutter->m_nPolyIndex; i++)
			{
				CString strCoord;
				strCoord.Format(L"%d^%d^",
					pFreeShutter->m_ptRealPolygon[i].x - pFreeShutter->m_ptRealDisplay.x,
					pFreeShutter->m_ptRealPolygon[i].y - pFreeShutter->m_ptRealDisplay.y);
				str += strCoord;
			}
			str += L"|";

			m_strPackedAnnot += str;
		}
		break;
		case IDT_MARKING:
		{
			CAMarking* pMarking = static_cast<CAMarking*> (pAnnot);
			ptImageMove.x = pMarking->m_rtDisplay.left;
			ptImageMove.y = pMarking->m_rtDisplay.top;
			pMarking->m_ptRealDisplay = pMarking->RewindCoordinate(ptImageMove);

			CString str;
			CPoint ptCenter, ptStart, ptEnd;

			ptStart = pMarking->m_ptRealStart;
			ptEnd = pMarking->m_ptRealEnd;

			//NormalizePointer(&ptStart, &ptEnd);
			//ptCenter.x = ptStart.x + (ptEnd.x - ptStart.x);
			//ptCenter.y = ptStart.y + (ptEnd.y - ptStart.y);

			str.Format(L"%d^%d^%d^%d^%d^%s^|", IDT_MARKING,
				ptStart.x - pMarking->m_ptRealDisplay.x,
				ptStart.y - pMarking->m_ptRealDisplay.y,
				ptEnd.x - pMarking->m_ptRealDisplay.x,
				ptEnd.y - pMarking->m_ptRealDisplay.y,
				pMarking->m_strText);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_CALIBRATION:
		{
			CACalibration* pCalibration = static_cast<CACalibration*> (pAnnot);
			CString str;
			str.Format(L"%f^%f^|", IDT_MARKING,
				pCalibration->m_fPixelSpacingX,
				pCalibration->m_fPixelSpacingY);

			m_strPackedAnnot += str;
		}
		break;
		case IDT_RULER: // do not need to save but skip
		{

		}
		break;
		case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
		{

		}
		break;
		default:
			break;
		}
	}
}

void CAnnotationManager::LoadAnnotation(CStringArray* pStrArr)
{
	int nObjectType = _tstoi(pStrArr->GetAt(0));

	CPoint ptRealStart(0, 0), ptRealEnd(0, 0), ptRealEnd2(0, 0);
	CAnnotation* pAnnot = NULL;

	switch (nObjectType)
	{
	case IDT_MEASURE:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAMeasure*>(CreateObject(IDT_MEASURE));
		CAMeasure* pMeasure = static_cast<CAMeasure*>(pAnnot);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pMeasure->m_ptRealStart = ptRealStart;
		pMeasure->m_ptRealEnd = ptRealEnd;

		//pMeasure->m_bSelect = TRUE;
		pMeasure->SetDrawGripRect(TRUE);
		pMeasure->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pMeasure);
		pMeasure->KeepOldPoint();
	}
	break;
	case IDT_ARROW:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAArrow*>(CreateObject(IDT_ARROW));
		CAArrow* pArrow = static_cast<CAArrow*>(pAnnot);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pArrow->m_ptRealStart = ptRealStart;
		pArrow->m_ptRealEnd = ptRealEnd;

		//pArrow->m_bSelect = TRUE;
		pArrow->SetDrawGripRect(TRUE);
		pArrow->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pArrow);
		pArrow->KeepOldPoint();
	}
	break;
	case IDT_ANGLE:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));
		ptRealEnd2.x = _tstoi(pStrArr->GetAt(5));
		ptRealEnd2.y = _tstoi(pStrArr->GetAt(6));

		pAnnot = static_cast<CAAngle*>(CreateObject(IDT_ANGLE));
		CAAngle* pAngle = static_cast<CAAngle*>(pAnnot);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pAngle->m_ptRealStart = ptRealStart;
		pAngle->m_ptRealEnd = ptRealEnd;
		pAngle->m_ptRealEnd2 = ptRealEnd2;

		pAngle->SetMouseMove(FALSE);
		//pAngle->SetDrawGripRect(TRUE);
		pAngle->KeepOldPoint();
		//pAngle->m_bSelect = FALSE;
		pAngle->SetDrawGripRect(TRUE);
		pAngle->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pAngle);
		pAngle->KeepOldPoint();

	}
	break;
	case IDT_TEXT:
	{
		CString strText;
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));
		strText = pStrArr->GetAt(5);

		pAnnot = static_cast<CALine*>(CreateObject(IDT_TEXT));
		CALine* pText = static_cast<CALine*>(pAnnot);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pText->m_ptRealStart = ptRealStart;
		pText->m_ptRealEnd = ptRealEnd;
		pText->m_strText = strText;

		//pText->m_bSelect = TRUE;
		pText->SetDrawGripRect(TRUE);
		pText->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pText);
		pText->KeepOldPoint();
	}
	break;
	case IDT_RECTANGLE_ROI:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CARectangle*>(CreateObject(IDT_RECTANGLE_ROI));
		CARectangle* pRectRoi = static_cast<CARectangle*>(pAnnot);

		pRectRoi->SetROIMode(TRUE);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pRectRoi->m_ptRealStart = ptRealStart;
		pRectRoi->m_ptRealEnd = ptRealEnd;

		//pRectRoi->m_bSelect = TRUE;
		pRectRoi->SetDrawGripRect(TRUE);
		pRectRoi->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pRectRoi);
		pRectRoi->KeepOldPoint();
	}
	break;
	case IDT_RECTANGLE_SHUTTER:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CARectangle*>(CreateObject(IDT_RECTANGLE_SHUTTER));
		CARectangle* pRectRoi = static_cast<CARectangle*>(pAnnot);

		pRectRoi->SetShutterMode(TRUE);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pRectRoi->m_ptRealStart = ptRealStart;
		pRectRoi->m_ptRealEnd = ptRealEnd;

		//pRectRoi->m_bSelect = TRUE;
		pRectRoi->SetDrawGripRect(TRUE);
		pRectRoi->m_bLocationCorrect = TRUE;
		m_Annotation.AddHead(pRectRoi);
		pRectRoi->KeepOldPoint();
	}
	break;
	case IDT_OVAL_ROI:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAEllipse*>(CreateObject(IDT_OVAL_ROI));
		CAEllipse* pEllipse = static_cast<CAEllipse*>(pAnnot);
		pEllipse->SetROIMode(TRUE);

		pAnnot->SetCoordinateMsg(m_CoordMsg);



		pEllipse->m_ptRealStart = ptRealStart;
		pEllipse->m_ptRealEnd = ptRealEnd;

		//pEllipse->m_bSelect = TRUE;
		pEllipse->SetDrawGripRect(TRUE);
		pEllipse->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pEllipse);
		pEllipse->KeepOldPoint();
	}
	break;
	case IDT_OVAL_SHUTTER:
	{
		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAEllipse*>(CreateObject(IDT_OVAL_SHUTTER));
		CAEllipse* pEllipse = static_cast<CAEllipse*>(pAnnot);
		pEllipse->SetShutterMode(TRUE);

		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pEllipse->m_ptRealStart = ptRealStart;
		pEllipse->m_ptRealEnd = ptRealEnd;

		//pEllipse->m_bSelect = TRUE;
		pEllipse->SetDrawGripRect(TRUE);
		pEllipse->m_bLocationCorrect = TRUE;
		m_Annotation.AddHead(pEllipse);
		pEllipse->KeepOldPoint();
	}
	break;
	case IDT_FREE_ROI:
	{
		int nIndex = 0, nInternal = 0;
		CPoint ptPoly(0, 0);

		nIndex = _tstoi(pStrArr->GetAt(1));
		//ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		//ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAPolygon*>(CreateObject(IDT_FREE_ROI));
		CAPolygon* pPolygon = static_cast<CAPolygon*>(pAnnot);
		pPolygon->SetROIMode(TRUE);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		// i = 0 is type of annot
		// i = 1 is num of points. So, this starts from 0
		int nDoubleIndex = nIndex * 2;// becasue a point consist of x and y
		for (int i = 0; i < nDoubleIndex; i += 2) // point has two data : x, y
		{
			if (pStrArr->GetCount() <= i + 2) break;

			ptPoly.x = _tstoi(pStrArr->GetAt(i + 2));
			ptPoly.y = _tstoi(pStrArr->GetAt(i + 3));
			pPolygon->AddPoint(ptPoly);
		}

		pPolygon->m_nPolyIndex = nIndex;
		pPolygon->m_ptRealStart = pPolygon->m_ptRealPolygon[0];
		pPolygon->m_ptRealEnd = pPolygon->m_ptRealPolygon[nIndex - 1];

		//pPolygon->m_bSelect = TRUE;
		pPolygon->SetDrawGripRect(TRUE);
		pPolygon->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pPolygon);
		pPolygon->KeepOldPoint();
	}
	break;
	case IDT_FREE_SHUTTER:
	{
		int nIndex = 0, nInternal = 0;
		CPoint ptPoly(0, 0);

		nIndex = _tstoi(pStrArr->GetAt(1));
		//ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		//ptRealEnd.y = _tstoi(pStrArr->GetAt(4));

		pAnnot = static_cast<CAPolygon*>(CreateObject(IDT_FREE_SHUTTER));
		CAPolygon* pPolygon = static_cast<CAPolygon*>(pAnnot);
		pPolygon->SetShutterMode(TRUE);
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		// i = 0 is type of annot
		// i = 1 is num of points. So, this starts from 0
		int nDoubleIndex = nIndex * 2;// becasue a point consist of x and y
		for (int i = 0; i < nDoubleIndex; i += 2) // point has two data : x, y
		{
			if (pStrArr->GetCount() <= i + 2) break;

			ptPoly.x = _tstoi(pStrArr->GetAt(i + 2));
			ptPoly.y = _tstoi(pStrArr->GetAt(i + 3));
			pPolygon->AddPoint(ptPoly);
		}

		pPolygon->m_ptRealStart = pPolygon->m_ptRealPolygon[0];
		pPolygon->m_ptRealEnd = pPolygon->m_ptRealPolygon[nIndex - 1];

		//pPolygon->m_bSelect = TRUE;
		pPolygon->SetDrawGripRect(TRUE);
		pPolygon->m_bLocationCorrect = TRUE;
		m_Annotation.AddHead(pPolygon);
		pPolygon->KeepOldPoint();
	}
	break;
	case IDT_MARKING:
	{
		CString strText;

		ptRealStart.x = _tstoi(pStrArr->GetAt(1));
		ptRealStart.y = _tstoi(pStrArr->GetAt(2));
		ptRealEnd.x = _tstoi(pStrArr->GetAt(3));
		ptRealEnd.y = _tstoi(pStrArr->GetAt(4));
		strText = pStrArr->GetAt(5);

		pAnnot = static_cast<CAMarking*>(CreateObject(IDT_MARKING));
		CAMarking* pMarking = static_cast<CAMarking*>(pAnnot);
		//pMarking->SetMousePoint(point);

		//pMarking->m_ptPoint.x = _tstoi(pStrArr->GetAt(1));
		//pMarking->m_ptPoint.y = _tstoi(pStrArr->GetAt(2));
		//strText = pStrArr->GetAt(3);

		//pMarking->SetFont(_T("verdana"), RGB(255, 255, 255), 300);
		pMarking->SetFont(_T("Arial Rounded MT Bold"), RGB(255, 255, 255), 300);
		pMarking->ApplyFont();
		pAnnot->SetCoordinateMsg(m_CoordMsg);

		pMarking->m_ptRealStart = ptRealStart;
		pMarking->m_ptRealEnd = ptRealEnd;
		pMarking->m_strText = strText;
		pMarking->m_bTextSetUp = TRUE;
		//pMarking->m_bSelect = TRUE;
		pMarking->SetDrawGripRect(TRUE);
		pMarking->m_bLocationCorrect = TRUE;
		m_Annotation.AddTail(pMarking);
		pMarking->KeepOldPoint();

	}
	break;
	case IDT_CALIBRATION:
	{
		float fPixelSpacingX = 0.0, fPixelSpacingY = 0.0;
		fPixelSpacingX = _tstof(pStrArr->GetAt(1));
		fPixelSpacingY = _tstof(pStrArr->GetAt(2));
	}
	break;
	case IDT_RULER: // do not need to save but skip
	{

	}
	break;
	case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
	{

	}
	break;

	default:
		break;

	}
}


BOOL	CAnnotationManager::NormalizePointer(CPoint* pt1, CPoint* pt2)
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

void CAnnotationManager::RotateAnnot(CPoint ptCenter)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();

	CPoint ptImageMove;
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		int nOBType = pAnnot->GetOBType();
		switch (nOBType)
		{
		case IDT_MEASURE:
		{
			CAMeasure* pMeasure = static_cast<CAMeasure*> (pAnnot);
			CPoint ptRealCenter;
			ptRealCenter = pMeasure->RewindCoordinate(ptCenter);
			pMeasure->m_ptRealStart = RotatePoint(pMeasure->m_ptRealStart, ptRealCenter, 90);
			pMeasure->m_ptRealEnd = RotatePoint(pMeasure->m_ptRealEnd, ptRealCenter, 90);
			//pMeasure->m_ptRealStart = pMeasure->RewindCoordinate(RotatePoint(pMeasure->m_ptStart, ptCenter, 90));
			//pMeasure->m_ptRealEnd = pMeasure->RewindCoordinate(RotatePoint(pMeasure->m_ptEnd, ptCenter, 90));
		}
		break;
		case IDT_ARROW:
		{
			CAArrow* pArrow = static_cast<CAArrow*> (pAnnot);
			pArrow->m_ptRealStart = RotatePoint(pArrow->m_ptRealStart, ptCenter, 90);
			pArrow->m_ptRealEnd = RotatePoint(pArrow->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_ANGLE:
		{
			CAAngle* pAngle = static_cast<CAAngle*> (pAnnot);
			pAngle->m_ptRealStart = RotatePoint(pAngle->m_ptRealStart, ptCenter, 90);
			pAngle->m_ptRealEnd = RotatePoint(pAngle->m_ptRealEnd, ptCenter, 90);
			pAngle->m_ptRealEnd2 = RotatePoint(pAngle->m_ptRealEnd2, ptCenter, 90);
		}
		break;
		case IDT_TEXT:
		{
			CALine* pText = static_cast<CALine*> (pAnnot);
			pText->m_ptRealStart = RotatePoint(pText->m_ptRealStart, ptCenter, 90);
			pText->m_ptRealEnd = RotatePoint(pText->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_RECTANGLE_ROI:
		{
			CARectangle* pRectRoi = static_cast<CARectangle*> (pAnnot);
			pRectRoi->m_ptRealStart = RotatePoint(pRectRoi->m_ptRealStart, ptCenter, 90);
			pRectRoi->m_ptRealEnd = RotatePoint(pRectRoi->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_RECTANGLE_SHUTTER:
		{
			CARectangle* pRectShutter = static_cast<CARectangle*> (pAnnot);
		}
		break;
		case IDT_OVAL_ROI:
		{
			CAEllipse* pEllipse = static_cast<CAEllipse*> (pAnnot);
			pEllipse->m_ptRealStart = RotatePoint(pEllipse->m_ptRealStart, ptCenter, 90);
			pEllipse->m_ptRealEnd = RotatePoint(pEllipse->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_OVAL_SHUTTER:
		{
			CAEllipse* pOvalShutter = static_cast<CAEllipse*> (pAnnot);
		}
		break;
		case IDT_FREE_ROI:
		{
			CAPolygon* pPolygon = static_cast<CAPolygon*> (pAnnot);
			pPolygon->m_ptRealStart = RotatePoint(pPolygon->m_ptRealStart, ptCenter, 90);
			pPolygon->m_ptRealEnd = RotatePoint(pPolygon->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_FREE_SHUTTER:
		{
			CAPolygon* pFreeShutter = static_cast<CAPolygon*> (pAnnot);
		}
		break;
		case IDT_MARKING:
		{
			CAMarking* pMarking = static_cast<CAMarking*> (pAnnot);
			pMarking->m_ptRealStart = RotatePoint(pMarking->m_ptRealStart, ptCenter, 90);
			pMarking->m_ptRealEnd = RotatePoint(pMarking->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_CALIBRATION:
		{
			CACalibration* pCalibration = static_cast<CACalibration*> (pAnnot);
		}
		break;
		case IDT_RULER: // do not need to save but skip
		{

		}
		break;
		case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
		{

		}
		break;
	defualt:
		break;
		}
	}
}
void CAnnotationManager::RotateCAnnot(CPoint ptCenter)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();

	CPoint ptImageMove;
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		int nOBType = pAnnot->GetOBType();
		switch (nOBType)
		{
		case IDT_MEASURE:
		{
			CAMeasure* pMeasure = static_cast<CAMeasure*> (pAnnot);
			pMeasure->m_ptRealStart = RotatePoint(pMeasure->m_ptRealStart, ptCenter, 270);
			pMeasure->m_ptRealEnd = RotatePoint(pMeasure->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_ARROW:
		{
			CAArrow* pArrow = static_cast<CAArrow*> (pAnnot);
			pArrow->m_ptRealStart = RotatePoint(pArrow->m_ptRealStart, ptCenter, 270);
			pArrow->m_ptRealEnd = RotatePoint(pArrow->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_ANGLE:
		{
			CAAngle* pAngle = static_cast<CAAngle*> (pAnnot);
			pAngle->m_ptRealStart = RotatePoint(pAngle->m_ptRealStart, ptCenter, 270);
			pAngle->m_ptRealEnd = RotatePoint(pAngle->m_ptRealEnd, ptCenter, 270);
			pAngle->m_ptRealEnd2 = RotatePoint(pAngle->m_ptRealEnd2, ptCenter, 270);
		}
		break;
		case IDT_TEXT:
		{
			CALine* pText = static_cast<CALine*> (pAnnot);
			pText->m_ptRealStart = RotatePoint(pText->m_ptRealStart, ptCenter, 270);
			pText->m_ptRealEnd = RotatePoint(pText->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_RECTANGLE_ROI:
		{
			CARectangle* pRectRoi = static_cast<CARectangle*> (pAnnot);
			pRectRoi->m_ptRealStart = RotatePoint(pRectRoi->m_ptRealStart, ptCenter, 270);
			pRectRoi->m_ptRealEnd = RotatePoint(pRectRoi->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_RECTANGLE_SHUTTER:
		{
			CARectangle* pRectShutter = static_cast<CARectangle*> (pAnnot);
		}
		break;
		case IDT_OVAL_ROI:
		{
			CAEllipse* pEllipse = static_cast<CAEllipse*> (pAnnot);
			pEllipse->m_ptRealStart = RotatePoint(pEllipse->m_ptRealStart, ptCenter, 270);
			pEllipse->m_ptRealEnd = RotatePoint(pEllipse->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_OVAL_SHUTTER:
		{
			CAEllipse* pOvalShutter = static_cast<CAEllipse*> (pAnnot);
		}
		break;
		case IDT_FREE_ROI:
		{
			CAPolygon* pPolygon = static_cast<CAPolygon*> (pAnnot);
			pPolygon->m_ptRealStart = RotatePoint(pPolygon->m_ptRealStart, ptCenter, 90);
			pPolygon->m_ptRealEnd = RotatePoint(pPolygon->m_ptRealEnd, ptCenter, 90);
		}
		break;
		case IDT_FREE_SHUTTER:
		{
			CAPolygon* pFreeShutter = static_cast<CAPolygon*> (pAnnot);
		}
		break;
		case IDT_MARKING:
		{
			CAMarking* pMarking = static_cast<CAMarking*> (pAnnot);
			pMarking->m_ptRealStart = RotatePoint(pMarking->m_ptRealStart, ptCenter, 270);
			pMarking->m_ptRealEnd = RotatePoint(pMarking->m_ptRealEnd, ptCenter, 270);
		}
		break;
		case IDT_CALIBRATION:
		{
			CACalibration* pCalibration = static_cast<CACalibration*> (pAnnot);
		}
		break;
		case IDT_RULER: // do not need to save but skip
		{

		}
		break;
		case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
		{

		}
		break;
	defualt:
		break;
		}
	}
}
void CAnnotationManager::Flip(CPoint ptCenter)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	
	CPoint ptImageMove;
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		int nOBType = pAnnot->GetOBType();
		switch (nOBType)
		{
		case IDT_MEASURE:
		{
			CAMeasure* pMeasure = static_cast<CAMeasure*> (pAnnot);
			CPoint ptRealCenter;
			ptRealCenter = pMeasure->RewindCoordinate(ptCenter);
			pMeasure->m_ptRealStart = FlipPiont(pMeasure->m_ptRealStart, ptRealCenter);
			pMeasure->m_ptRealEnd = FlipPiont(pMeasure->m_ptRealEnd, ptRealCenter);
		}
		break;
		case IDT_ARROW:
		{
			CAArrow* pArrow = static_cast<CAArrow*> (pAnnot);
			pArrow->m_ptRealStart = FlipPiont(pArrow->m_ptRealStart, ptCenter);
			pArrow->m_ptRealEnd = FlipPiont(pArrow->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_ANGLE:
		{
			CAAngle* pAngle = static_cast<CAAngle*> (pAnnot);
			pAngle->m_ptRealStart = FlipPiont(pAngle->m_ptRealStart, ptCenter);
			pAngle->m_ptRealEnd = FlipPiont(pAngle->m_ptRealEnd, ptCenter);
			pAngle->m_ptRealEnd2 = FlipPiont(pAngle->m_ptRealEnd2, ptCenter);
		}
		break;
		case IDT_TEXT:
		{
			CALine* pText = static_cast<CALine*> (pAnnot);
			pText->m_ptRealStart = FlipPiont(pText->m_ptRealStart, ptCenter);
			pText->m_ptRealEnd = FlipPiont(pText->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_RECTANGLE_ROI:
		{
			CARectangle* pRectRoi = static_cast<CARectangle*> (pAnnot);
			pRectRoi->m_ptRealStart = FlipPiont(pRectRoi->m_ptRealStart, ptCenter);
			pRectRoi->m_ptRealEnd = FlipPiont(pRectRoi->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_RECTANGLE_SHUTTER:
		{
			CARectangle* pRectShutter = static_cast<CARectangle*> (pAnnot);
		}
		break;
		case IDT_OVAL_ROI:
		{
			CAEllipse* pEllipse = static_cast<CAEllipse*> (pAnnot);
			pEllipse->m_ptRealStart = FlipPiont(pEllipse->m_ptRealStart, ptCenter);
			pEllipse->m_ptRealEnd = FlipPiont(pEllipse->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_OVAL_SHUTTER:
		{
			CAEllipse* pOvalShutter = static_cast<CAEllipse*> (pAnnot);
		}
		break;
		case IDT_FREE_ROI:
		{
			CAPolygon* pPolygon = static_cast<CAPolygon*> (pAnnot);
			pPolygon->m_ptRealStart = FlipPiont(pPolygon->m_ptRealStart, ptCenter);
			pPolygon->m_ptRealEnd = FlipPiont(pPolygon->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_FREE_SHUTTER:
		{
			CAPolygon* pFreeShutter = static_cast<CAPolygon*> (pAnnot);
		}
		break;
		case IDT_MARKING:
		{
			CAMarking* pMarking = static_cast<CAMarking*> (pAnnot);
			pMarking->m_ptRealStart = FlipPiont(pMarking->m_ptRealStart, ptCenter);
			pMarking->m_ptRealEnd = FlipPiont(pMarking->m_ptRealEnd, ptCenter);
		}
		break;
		case IDT_CALIBRATION:
		{
			CACalibration* pCalibration = static_cast<CACalibration*> (pAnnot);
		}
		break;
		case IDT_RULER: // do not need to save but skip
		{

		}
		break;
		case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
		{

		}
		break;
		defualt:
			break;
		}
	}
}

void CAnnotationManager::Reverse(CPoint ptCenter)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();

	CPoint ptImageMove;
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		int nOBType = pAnnot->GetOBType();
		switch (nOBType)
		{
			case IDT_MEASURE:
			{
				CAMeasure* pMeasure = static_cast<CAMeasure*> (pAnnot);
				CPoint ptRealCenter;
				ptRealCenter = pMeasure->RewindCoordinate(ptCenter);
				pMeasure->m_ptRealStart = ReversePoint(pMeasure->m_ptRealStart, ptRealCenter);
				pMeasure->m_ptRealEnd = ReversePoint(pMeasure->m_ptRealEnd, ptRealCenter);
			}
			break;
			case IDT_ARROW:
			{
				CAArrow* pArrow = static_cast<CAArrow*> (pAnnot);
				pArrow->m_ptRealStart = ReversePoint(pArrow->m_ptRealStart, ptCenter);
				pArrow->m_ptRealEnd = ReversePoint(pArrow->m_ptRealEnd, ptCenter);
			}
			break;
			case IDT_ANGLE:
			{
				CAAngle* pAngle = static_cast<CAAngle*> (pAnnot);
				pAngle->m_ptRealStart = ReversePoint(pAngle->m_ptRealStart, ptCenter);
				pAngle->m_ptRealEnd = ReversePoint(pAngle->m_ptRealEnd, ptCenter);
				pAngle->m_ptRealEnd2 = ReversePoint(pAngle->m_ptRealEnd2, ptCenter);
			}
			break;
			case IDT_TEXT:
			{
				CALine* pText = static_cast<CALine*> (pAnnot);
				pText->m_ptRealStart = ReversePoint(pText->m_ptRealStart, ptCenter);
				pText->m_ptRealEnd = ReversePoint(pText->m_ptRealEnd, ptCenter);
			}
			break;
			case IDT_RECTANGLE_ROI:
			{
				CARectangle* pRectRoi = static_cast<CARectangle*> (pAnnot);
				pRectRoi->m_ptRealStart = ReversePoint(pRectRoi->m_ptRealStart, ptCenter);
				pRectRoi->m_ptRealEnd = ReversePoint(pRectRoi->m_ptRealEnd, ptCenter);
			}
				break;

			case IDT_RECTANGLE_SHUTTER:
			{
				CARectangle* pRectShutter = static_cast<CARectangle*> (pAnnot);
			}
			break;
			case IDT_OVAL_ROI:
			{
				CAEllipse* pEllipse = static_cast<CAEllipse*> (pAnnot);
				pEllipse->m_ptRealStart = ReversePoint(pEllipse->m_ptRealStart, ptCenter);
				pEllipse->m_ptRealEnd = ReversePoint(pEllipse->m_ptRealEnd, ptCenter);
			}
			break;
			case IDT_OVAL_SHUTTER:
			{
				CAEllipse* pOvalShutter = static_cast<CAEllipse*> (pAnnot);
			}
			break;
			case IDT_FREE_ROI:
			{
				CAPolygon* pPolygon = static_cast<CAPolygon*> (pAnnot);
				pPolygon->m_ptRealStart = ReversePoint(pPolygon->m_ptRealStart, ptCenter);
				pPolygon->m_ptRealEnd = ReversePoint(pPolygon->m_ptRealEnd, ptCenter);
			}
			break;
			case IDT_FREE_SHUTTER:
			{
				CAPolygon* pFreeShutter = static_cast<CAPolygon*> (pAnnot);
			}
			break;
			case IDT_MARKING:
			{
				CAMarking* pMarking = static_cast<CAMarking*> (pAnnot);
				pMarking->m_ptRealStart = ReversePoint(pMarking->m_ptRealStart, ptCenter);
				pMarking->m_ptRealEnd = ReversePoint(pMarking->m_ptRealEnd, ptCenter);
			}
			break;
			case IDT_CALIBRATION:
			{
				CACalibration* pCalibration = static_cast<CACalibration*> (pAnnot);
			}
			break;
			case IDT_RULER: // do not need to save but skip
			{
				int a = 1;
			}
			break;
			case IDT_DEMOGRAPHIC_INFO: // do not need to save but skip
			{
				int a = 1;
			}
			break;
		defualt:
			break;
		}
	}
}

CPoint CAnnotationManager::ReversePoint(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = center.x + (center.x - point.x);
	ptReturn.y = point.y;
	return ptReturn;
}
CPoint CAnnotationManager::FlipPiont(CPoint point, CPoint center)
{
	CPoint ptReturn(0, 0);
	ptReturn.x = point.x;
	ptReturn.y = center.y + (center.y - point.y);
	return ptReturn;
}

CPoint CAnnotationManager::RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle)
{
	CPoint ptRotate(0, 0);

	fAngle = fAngle * PI / 180;
	double s = sin(fAngle);
	double c = cos(fAngle);

	// translate point back to origin:
	ptTarget.x -= ptCenter.x;
	ptTarget.y -= ptCenter.y;

	// rotate point
	double xnew = (double)ptTarget.x * c - (double)ptTarget.y * s;
	double ynew = (double)ptTarget.x * s + (double)ptTarget.y * c;

	// translate point back:
	ptTarget.x = round(xnew + ptCenter.x);
	ptTarget.y = round(ynew + ptCenter.y);
	//ptTarget.x = xnew;
	//ptTarget.y = ynew;
	return ptRotate = ptTarget;
}

BOOL CAnnotationManager::CheckCropExist()
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnot->GetOBType() == IDT_CROP)
		{
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CAnnotationManager::RemoveCrop()
{
	POSITION pos = NULL, old_pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		old_pos = pos;
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnot->GetOBType() == IDT_CROP)
		{
			m_Annotation.RemoveAt(old_pos);
			CACrop* pCrop = (CACrop*)pAnnot;
			delete pCrop;
			pCrop = NULL;

			return TRUE;
		}
	}
	return FALSE;
}



BOOL CAnnotationManager::AddMarking(CString strText, CRect rtPos)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();


	m_pAnnot = static_cast<CAMarking*>(CreateObject(IDT_MARKING));
	CAMarking* pMarking = static_cast<CAMarking*>(m_pAnnot);

	pMarking->SetMousePoint(CPoint(rtPos.left, rtPos.top));

	pMarking->SetFont(_T("Arial"), RGB(255, 255, 255), 300);
	
	pMarking->ApplyFont();
	m_pAnnot->SetCoordinateMsg(m_CoordMsg);

	CPoint pt1, pt2;

	pt1.SetPoint(rtPos.left, rtPos.top);
	pt2.SetPoint(rtPos.right, rtPos.bottom);
	//pt1.SetPoint(point.x - pMarking->m_nMarkSizeX / 2, point.y - pMarking->m_nMarkSizeY / 2);
	//pt2.SetPoint(point.x + pMarking->m_nMarkSizeX / 2, point.y + pMarking->m_nMarkSizeY / 2);
	//pMarking->m_nRotateAngle = 0;
	pMarking->m_nPermanentRotate = pMarking->m_nRotateAngle * -1;
	pMarking->m_bIgnoreReverseFlip = TRUE;
	//pMarking->m_bAddInDirect = TRUE;
	pMarking->SetPointStart(pt1);
	pMarking->SetPointEnd(pt2);

	pMarking->m_ptRealStart = pMarking->RewindCoordinate(pt1);
	pMarking->m_ptRealEnd = pMarking->RewindCoordinate(pt2);

	pMarking->m_bSelect = TRUE;
	pMarking->m_strText = strText;
	pMarking->m_bTextSetUp = TRUE;
	pMarking->SetDrawGripRect(TRUE);
	pMarking->m_bLocationCorrect = TRUE;
	pMarking->m_bGripMove = TRUE;
	m_Annotation.AddTail(pMarking);
	

	pMarking->SetMouseMove(FALSE);
	pMarking->KeepOldPoint();
	
	m_pAnnot = NULL;

	return TRUE;
}

BOOL CAnnotationManager::DeleteAllAnnotExceptCropMarking()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		oldpos = pos;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType >= 0 && pAnnot->m_nObjectType <= 2000)
			{
				if (pAnnot->m_nObjectType != IDT_DEMOGRAPHIC_INFO && pAnnot->m_nObjectType != IDT_RULER
					&& pAnnot->m_nObjectType != IDT_IMAGE_POS && pAnnot->m_nObjectType != IDT_CROP && pAnnot->m_nObjectType != IDT_MARKING &&pAnnot->m_nObjectType != IDT_ARROW)
				{
					delete pAnnot;
					m_Annotation.RemoveAt(oldpos);
				}
			}
		}
	}
	return TRUE;
}

BOOL CAnnotationManager::NormalizeCrop()
{
	POSITION pos = NULL, oldpos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		oldpos = pos;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pAnnot != NULL)
		{
			if (pAnnot->m_nObjectType == IDT_CROP)
			{
				CACrop* pCrop = NULL;
				pCrop = (CACrop*)pAnnot;
				NormalizePointer(&pCrop->m_ptStart, &pCrop->m_ptEnd);
			}
		}
	}
	return TRUE;
}

CAnnotationManager& CAnnotationManager::operator=(CAnnotationManager& am)
{
	if (this == &am) return *this;

	//POSITION pos = NULL;
	//pos = am.m_Annotation.GetHeadPosition();
	//while (pos != NULL)
	//{
	//	CAnnotation* pAnnot = NULL;
	//	
	//	pAnnot = static_cast<CAnnotation*>(am.m_Annotation.GetNext(pos));
	//	if (pAnnot != NULL)
	//	{
	//		m_Annotation.AddTail(pAnnot);
	//	}
	//}

	return *this;
}

void CAnnotationManager::CopyTo(CAnnotationManager* pAM)
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;

		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		if (pAnnot != NULL)
		{
			CAnnotation* pAnnotN = NULL;
			pAnnotN = (CAnnotation*) CreateObject(pAnnot->GetOBType());
			pAM->m_Annotation.AddTail(pAnnotN);
		}
	}
}

CAnnotation* CAnnotationManager::FindSelectedAnnotation()
{
	POSITION pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnotTemp = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnotTemp != NULL)
		{
			if (pAnnotTemp->m_bSelect == TRUE)
			{
				return pAnnotTemp;
			}
		}
	}
	return NULL;
}

CADemographicInfo* CAnnotationManager::GetDemographicInfo()
{
	POSITION pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnotTemp = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnotTemp != NULL)
		{
			if (pAnnotTemp->m_nObjectType == IDT_DEMOGRAPHIC_INFO)
			{
				return (CADemographicInfo*) pAnnotTemp;
			}
		}
	}
	return NULL;
}

BOOL CAnnotationManager::IsCropSizeMove()
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*)m_Annotation.GetNext(pos);
		if (pAnnot->GetOBType() == IDT_CROP)
		{
			CACrop* pCrop = (CACrop*)pAnnot;
			if (pCrop->m_bCropSizeMove == TRUE)
			{
				pCrop->m_bCropSizeMove = FALSE;
				return TRUE;
			}
		}
	}
	return FALSE;
}