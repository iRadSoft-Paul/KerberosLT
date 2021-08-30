// AnnotationManager.cpp : implementation file
//

#include "stdafx.h"
#include "Definition.h"
#include "PrintAnnotationManager.h"

// CAPrintAnnotationManager

//#include "BarDlg.h"
#include "MainFrm.h"

#include "StudyData.h"
#include "APrintInfoBar.h"
#include "APrintImageRect.h"
#include "APrintStaticText.h"
#include "APrintDynamicText.h"
#include "APrintRectangle.h"
#include "APrintLine.h"

CAPrintAnnotationManager::CAPrintAnnotationManager()
{
	//m_pLineTemp = NULL;
	m_pAnnot = NULL;
	m_bLButtonDown = FALSE;
	m_bLButtonUp = FALSE;
	m_nAnnotMode = ANNOT_MODE_NEW;	
	int m_nDistX = 0;
	int m_nDistY = 0;
	m_ptBase.SetPoint(0, 0);
	m_bMouseMove = FALSE;
	m_nGridSize = 30;
	//m_nGridSizeX = 10;
	//m_nGridSizeY = 10;
}

CAPrintAnnotationManager::CAPrintAnnotationManager(CWnd* pWnd)
{
	m_pParentWnd = pWnd;
	m_pAnnot = NULL;
}

CAPrintAnnotationManager::~CAPrintAnnotationManager()
{
	//Clean();
}

void CAPrintAnnotationManager::Clean()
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

BOOL CAPrintAnnotationManager::DeleteAnnotation()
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
			if (pAnnot->m_bSelect == TRUE)
			{
				delete pAnnot;
				m_Annotation.RemoveAt(oldpos);
			}
		}
	}
	return TRUE;
}
// CAPrintAnnotationManager member functions

void CAPrintAnnotationManager::DrawAll(CPaintDC* pDC, CRect rtClient)
{
	POSITION pos = NULL;
	pos= m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		pAnnot->Draw(pDC, rtClient);
	}
}

void CAPrintAnnotationManager::DrawAllPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient)
{
	POSITION pos = NULL;
	pos = m_Annotation.GetHeadPosition();
	while (pos != NULL)
	{
		CAnnotation* pAnnot = NULL;
		pAnnot = static_cast<CAnnotation*>(m_Annotation.GetNext(pos));
		pAnnot->DrawPrint(pDC, szDiff, rtClient);
	}
}
CObject* CAPrintAnnotationManager::CreateObject(int nOBType)
{
	if (nOBType == TOOL_LINE)
	{
		CAPrintLine* pLine = new CAPrintLine;
		pLine->m_nObjectType = TOOL_LINE;
		pLine->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pLine);
	}
	else if (nOBType == TOOL_RECT)
	{
		CAPrintRectangle* pRect = new CAPrintRectangle;
		pRect->m_nObjectType = TOOL_RECT;
		pRect->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pRect);
	}
	else if (nOBType == TOOL_STATIC_TEXT)
	{
		CAPrintStaticText* pText = new CAPrintStaticText;
		pText->m_nObjectType = TOOL_STATIC_TEXT;
		pText->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pText);
	}
	else if (nOBType == TOOL_DYNAMIC_TEXT)
	{
		CAPrintDynamicText* pText = new CAPrintDynamicText;
		pText->m_nObjectType = TOOL_DYNAMIC_TEXT;
		pText->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pText);
	}
	else if (nOBType == TOOL_IMAGE_RECT)
	{
		CAPrintImageRect* pText = new CAPrintImageRect;
		pText->m_nObjectType = TOOL_IMAGE_RECT;
		pText->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pText);
	}
	else if (nOBType == TOOL_INFO_BAR)
	{
		CAPrintInfoBar* pInfo = new CAPrintInfoBar;
		pInfo->m_nObjectType = TOOL_INFO_BAR;
		pInfo->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pInfo);
	}
	else if (nOBType == TOOL_INFO_BAR2)
	{
		CAPrintInfoBar* pInfo = new CAPrintInfoBar;
		pInfo->m_nObjectType = TOOL_INFO_BAR2;
		pInfo->SetAttribute(m_obAttribute);
		return static_cast<CObject*>(pInfo);
	}
}

CStringW CAPrintAnnotationManager::IntToString(int nNum)
{
	CStringW str; 	wchar_t wchar[40] = { 0, };
	_itow(nNum, wchar, 10);
	str = wchar;
	return str;
}

BOOL CAPrintAnnotationManager::SetObAttribute(CObAttribute attribute)
{
	m_obAttribute = attribute;
	return TRUE;
}

BOOL CAPrintAnnotationManager::GetObAttribute()
{
	CObAttribute attribute;
	// get from dialog.
//	CBarDlg* pBar;
/*	pBar = ((CMainFrame*)AfxGetMainWnd())->GetDlgBar();

	CString strLineThick, strComboSize, strRectWidth, strDataType;
	int nSel = 0;
	/////////////////////////////////////////////////////////
	attribute.m_colorPen = pBar->m_cpLineColor.GetColor();
	attribute.m_colorFont = pBar->m_cpTextColor.GetColor();
	attribute.m_colorRect = pBar->m_cpRectColor.GetColor();
	/////////////////////////////////////////////////////////
	nSel = pBar->m_wndComboLineThickness.GetCurSel();
	pBar->m_wndComboLineThickness.GetLBText(nSel, strLineThick);
	attribute.m_nPenWidth = _tstoi(strLineThick);
	/////////////////////////////////////////////////////////
	nSel = 0;
	nSel = pBar->m_wndComboRectThickness.GetCurSel();
	pBar->m_wndComboRectThickness.GetLBText(nSel, strRectWidth);
	attribute.m_nRectWidth = _tstoi(strRectWidth);
	/////////////////////////////////////////////////////////	
	nSel = 0;
	nSel = pBar->m_wndComboSize.GetCurSel();
	pBar->m_wndComboSize.GetLBText(nSel, strComboSize);
	attribute.m_nFontSize = _tstoi(strComboSize);
	/////////////////////////////////////////////////////////	
	CString strFont;
	pBar->m_wndComboFont.GetSelFont(strFont);
	attribute.m_strFont = strFont;
	/////////////////////////////////////////////////////////
	attribute.m_pImageDes = &(pBar->m_ImageDes);
	/////////////////////////////////////////////////////////
	pBar->m_editStaticText.GetWindowTextW(attribute.m_strStaticText);
	/////////////////////////////////////////////////////////
	nSel = 0;
	nSel = pBar->m_wndComboData.GetCurSel();
	CStudyData studydata = pBar->m_pStudyDataManager->m_vStudyData.at(nSel);
	attribute.m_strDynamicText = studydata.m_strValue;
	attribute.m_nStudyDateType = studydata.m_nDataID;
	/////////////////////////////////////////////////////////
	pBar->UpdateData();
	attribute.m_nAlign = pBar->m_nRadioAlignObject;
	/////////////////////////////////////////////////////////
	attribute.m_strInfoBar1 = pBar->GetInfoBar1();
	attribute.m_strInfoBar2 = pBar->GetInfoBar2();
	/////////////////////////////////////////////////////////
	attribute.m_nGridSize = m_nGridSize;
	/////////////////////////////////////////////////////////
	attribute.m_strImagePath = pBar->m_strImagePath;
	/////////////////////////////////////////////////////////
	SetObAttribute(attribute);
	*/
	return TRUE;
}

void CAPrintAnnotationManager::OnLButtonDblClk(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default


}


// New - create mode : when click any tool button.
// Single Select - selector
// Multi Select - with ctrl

void CAPrintAnnotationManager::OnLButtonDown(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	m_bLButtonDown = TRUE;
	m_bLButtonUp = FALSE;
	
	CheckAnnotMode(point);

	m_pParentWnd->SetFocus();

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


void CAPrintAnnotationManager::OnLButtonUp(UINT nFlags, CPoint point, CClientDC* pDC)
{
	// TODO: Add your message handler code here and/or call default
	CRect rtInvalidate;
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


void CAPrintAnnotationManager::OnMouseMove(UINT nFlags, CPoint point, CClientDC* pDC)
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
		if (m_bLButtonDown==TRUE)
			OnMouseMoveSelectObject(nFlags, point, pDC);
	}
}

void CAPrintAnnotationManager::CheckAnnotMode(CPoint point)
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
void CAPrintAnnotationManager::OnLButtonDownNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
//	CAMeasure*		pMeasure	= NULL;
//	CAArrow*		pArrow		= NULL;
//	CAAngle*		pAngle		= NULL;
	//	CAEllipse*		pEllipse	= NULL;
	//	CAPolygon*		pPolygon	= NULL;
	//	CAMarking*		pMarking	= NULL;
	//	CACalibration*	pCalibration = NULL;
	CAPrintRectangle*	pRectRoi	= NULL;
	CAPrintImageRect*   pImageRect = NULL;
	CAPrintStaticText*	pStaticText = NULL;
	CAPrintDynamicText* pDynamicText = NULL;
	CAPrintLine*		pLine		= NULL;
//	CAPrintText*		pText		= NULL;
	CAPrintInfoBar*		pInfo = NULL;


	GetObAttribute();

	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAPrintLine*>(CreateObject(TOOL_LINE));
			pLine = static_cast<CAPrintLine*>(m_pAnnot);
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);
			
			//point.x = point.x - (point.x % m_nGridSizeX);
			//point.y = point.y - (point.y % m_nGridSizeY);

			pLine->SetPointStart(point);
			pLine->SetPointEnd(point);
			
			CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;
			
			pLine->m_ptRealStart = pLine->RewindCoordinate(point);
			pLine->m_ptRealEnd = pLine->RewindCoordinate(point);
			// Stick to Grid
			pLine->m_ptRealStart.x = pLine->m_ptRealStart.x - (pLine->m_ptRealStart.x % m_nGridSize);
			pLine->m_ptRealStart.y = pLine->m_ptRealStart.y - (pLine->m_ptRealStart.y % m_nGridSize);

			pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
			pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
			//
			pLine->m_bSelect = TRUE;
			m_Annotation.AddTail(pLine);
			pLine->KeepOldPoint();
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAPrintRectangle*>(CreateObject(TOOL_RECT));
			pRectRoi = static_cast<CAPrintRectangle*>(m_pAnnot);
			pRectRoi->SetROIMode(TRUE);
				
			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pRectRoi->SetPointStart(point);
			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(point);
			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
			// Stick to Grid
			pRectRoi->m_ptRealStart.x = pRectRoi->m_ptRealStart.x - (pRectRoi->m_ptRealStart.x % m_nGridSize);
			pRectRoi->m_ptRealStart.y = pRectRoi->m_ptRealStart.y - (pRectRoi->m_ptRealStart.y % m_nGridSize);

			pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
			pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
			//
			pRectRoi->m_bSelect = TRUE;
			m_Annotation.AddTail(pRectRoi);
			pRectRoi->KeepOldPoint();
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAPrintImageRect*>(CreateObject(TOOL_IMAGE_RECT));
			pImageRect = static_cast<CAPrintImageRect*>(m_pAnnot);
			pImageRect->SetROIMode(TRUE);

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pImageRect->SetPointStart(point);
			pImageRect->SetPointEnd(point);

			CPoint pt1 = pImageRect->m_ptStart, pt2 = pImageRect->m_ptEnd;

			pImageRect->m_ptRealStart = pImageRect->RewindCoordinate(point);
			pImageRect->m_ptRealEnd = pImageRect->RewindCoordinate(point);

			// Stick to Grid
			pImageRect->m_ptRealStart.x = pImageRect->m_ptRealStart.x - (pImageRect->m_ptRealStart.x % m_nGridSize);
			pImageRect->m_ptRealStart.y = pImageRect->m_ptRealStart.y - (pImageRect->m_ptRealStart.y % m_nGridSize);

			pImageRect->m_ptRealEnd.x = pImageRect->m_ptRealEnd.x - (pImageRect->m_ptRealEnd.x % m_nGridSize);
			pImageRect->m_ptRealEnd.y = pImageRect->m_ptRealEnd.y - (pImageRect->m_ptRealEnd.y % m_nGridSize);
			//
			pImageRect->m_bSelect = TRUE;
			m_Annotation.AddTail(pImageRect);
			pImageRect->KeepOldPoint();
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAPrintStaticText*>(CreateObject(TOOL_STATIC_TEXT));
			pStaticText = static_cast<CAPrintStaticText*>(m_pAnnot);
			pStaticText->SetROIMode(TRUE);

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pStaticText->SetPointStart(point);
			pStaticText->SetPointEnd(point);

			CPoint pt1 = pStaticText->m_ptStart, pt2 = pStaticText->m_ptEnd;

			pStaticText->m_ptRealStart = pStaticText->RewindCoordinate(point);
			pStaticText->m_ptRealEnd = pStaticText->RewindCoordinate(point);

			// Stick to Grid
			pStaticText->m_ptRealStart.x = pStaticText->m_ptRealStart.x - (pStaticText->m_ptRealStart.x % m_nGridSize);
			pStaticText->m_ptRealStart.y = pStaticText->m_ptRealStart.y - (pStaticText->m_ptRealStart.y % m_nGridSize);

			pStaticText->m_ptRealEnd.x = pStaticText->m_ptRealEnd.x - (pStaticText->m_ptRealEnd.x % m_nGridSize);
			pStaticText->m_ptRealEnd.y = pStaticText->m_ptRealEnd.y - (pStaticText->m_ptRealEnd.y % m_nGridSize);
			//

			pStaticText->m_bSelect = TRUE;
			m_Annotation.AddTail(pStaticText);
			pStaticText->KeepOldPoint();
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			m_pAnnot = static_cast<CAPrintDynamicText*>(CreateObject(TOOL_DYNAMIC_TEXT));
			pDynamicText = static_cast<CAPrintDynamicText*>(m_pAnnot);
			pDynamicText->SetROIMode(TRUE);

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pDynamicText->SetPointStart(point);
			pDynamicText->SetPointEnd(point);

			CPoint pt1 = pDynamicText->m_ptStart, pt2 = pDynamicText->m_ptEnd;

			pDynamicText->m_ptRealStart = pDynamicText->RewindCoordinate(point);
			pDynamicText->m_ptRealEnd = pDynamicText->RewindCoordinate(point);

			// Stick to Grid
			pDynamicText->m_ptRealStart.x = pDynamicText->m_ptRealStart.x - (pDynamicText->m_ptRealStart.x % m_nGridSize);
			pDynamicText->m_ptRealStart.y = pDynamicText->m_ptRealStart.y - (pDynamicText->m_ptRealStart.y % m_nGridSize);

			pDynamicText->m_ptRealEnd.x = pDynamicText->m_ptRealEnd.x - (pDynamicText->m_ptRealEnd.x % m_nGridSize);
			pDynamicText->m_ptRealEnd.y = pDynamicText->m_ptRealEnd.y - (pDynamicText->m_ptRealEnd.y % m_nGridSize);
			//

			pDynamicText->m_bSelect = TRUE;
			m_Annotation.AddTail(pDynamicText);
			pDynamicText->KeepOldPoint();
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			if (m_nDrawCommand == TOOL_INFO_BAR)
				m_pAnnot = static_cast<CAPrintInfoBar*>(CreateObject(TOOL_INFO_BAR));
			else if (m_nDrawCommand == TOOL_INFO_BAR2)
				m_pAnnot = static_cast<CAPrintInfoBar*>(CreateObject(TOOL_INFO_BAR2));

			pInfo = static_cast<CAPrintInfoBar*>(m_pAnnot);
			pInfo->SetROIMode(TRUE);

			m_pAnnot->SetCoordinateMsg(m_CoordMsg);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pInfo->SetPointStart(point);
			pInfo->SetPointEnd(point);

			CPoint pt1 = pInfo->m_ptStart, pt2 = pInfo->m_ptEnd;

			pInfo->m_ptRealStart = pInfo->RewindCoordinate(point);
			pInfo->m_ptRealEnd = pInfo->RewindCoordinate(point);

			// Stick to Grid
			pInfo->m_ptRealStart.x = pInfo->m_ptRealStart.x - (pInfo->m_ptRealStart.x % m_nGridSize);
			pInfo->m_ptRealStart.y = pInfo->m_ptRealStart.y - (pInfo->m_ptRealStart.y % m_nGridSize);

			pInfo->m_ptRealEnd.x = pInfo->m_ptRealEnd.x - (pInfo->m_ptRealEnd.x % m_nGridSize);
			pInfo->m_ptRealEnd.y = pInfo->m_ptRealEnd.y - (pInfo->m_ptRealEnd.y % m_nGridSize);
			//

			pInfo->m_bSelect = TRUE;
			m_Annotation.AddTail(pInfo);
			pInfo->KeepOldPoint();
		}
		break;
	default:
		return;
	}
}

void CAPrintAnnotationManager::OnMouseMoveNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
//	CAArrow* pArrow = NULL;
	if (m_bLButtonDown == TRUE)
	{
		switch (m_nDrawCommand)
		{
		case TOOL_LINE:
			if (m_pAnnot != NULL)
			{	
				CAPrintLine* pLine = NULL;
				pLine = static_cast<CAPrintLine*>(m_pAnnot);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pLine->SetMouseMove(TRUE);
				pLine->SetPointEnd(point);

				CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;

				pLine->m_ptRealEnd = pLine->RewindCoordinate(point);

				// Stick to Grid
				pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
				pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
				//

				pLine->KeepOldPoint();
				
				m_pParentWnd->Invalidate(FALSE);
				//TRACE(_T("MOVE S: %03d, %03d, R: %03d, %03d\n"), pt1.x, pt1.y, m_pLineTemp->m_ptRealStart.x, m_pLineTemp->m_ptRealStart.y);
				//CRect rtClient;
				//m_pParentWnd->GetClientRect(&rtClient);
				//rtClient.DeflateRect(3,3);
				//m_pParentWnd->InvalidateRect(&rtClient, FALSE);
			}
			break;
		case TOOL_RECT:
			if (m_pAnnot != NULL)
			{
				CAPrintRectangle* pRectRoi = NULL;
				pRectRoi = static_cast<CAPrintRectangle*>(m_pAnnot);
				pRectRoi->SetMouseMove(TRUE);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pRectRoi->SetPointEnd(point);

				CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

				pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

				// Stick to grid
				pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
				pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
				//
				pRectRoi->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case TOOL_IMAGE_RECT:
			if (m_pAnnot != NULL)
			{
				CAPrintImageRect* pRectRoi = NULL;
				pRectRoi = static_cast<CAPrintImageRect*>(m_pAnnot);
				pRectRoi->SetMouseMove(TRUE);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pRectRoi->SetPointEnd(point);

				CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

				pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

				// Stick to Grid
				pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
				pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
				//

				pRectRoi->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case TOOL_STATIC_TEXT:
			if (m_pAnnot != NULL)
			{
				CAPrintStaticText* pRectRoi = NULL;
				pRectRoi = static_cast<CAPrintStaticText*>(m_pAnnot);
				pRectRoi->SetMouseMove(TRUE);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pRectRoi->SetPointEnd(point);

				CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

				pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

				// Stick to Grid
				pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
				pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
				//

				pRectRoi->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case TOOL_DYNAMIC_TEXT:
			if (m_pAnnot != NULL)
			{
				CAPrintDynamicText* pRectRoi = NULL;
				pRectRoi = static_cast<CAPrintDynamicText*>(m_pAnnot);
				pRectRoi->SetMouseMove(TRUE);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pRectRoi->SetPointEnd(point);

				CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

				pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

				// Stick to Grid
				pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
				pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
				//

				pRectRoi->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		case TOOL_INFO_BAR:
		case TOOL_INFO_BAR2:
			if (m_pAnnot != NULL)
			{
				CAPrintInfoBar* pInfo = NULL;
				pInfo = static_cast<CAPrintInfoBar*>(m_pAnnot);
				pInfo->SetMouseMove(TRUE);

			//	point.x = point.x - (point.x % m_nGridSizeX);
			//	point.y = point.y - (point.y % m_nGridSizeY);

				pInfo->SetPointEnd(point);

				CPoint pt1 = pInfo->m_ptStart, pt2 = pInfo->m_ptEnd;

				pInfo->m_ptRealEnd = pInfo->RewindCoordinate(point);

				// Stick to Grid
				pInfo->m_ptRealEnd.x = pInfo->m_ptRealEnd.x - (pInfo->m_ptRealEnd.x % m_nGridSize);
				pInfo->m_ptRealEnd.y = pInfo->m_ptRealEnd.y - (pInfo->m_ptRealEnd.y % m_nGridSize);
				//

				pInfo->KeepOldPoint();

				m_pParentWnd->Invalidate(FALSE);
			}
			break;
		default:
			return;
		}
	}
}

void CAPrintAnnotationManager::OnLButtonUpNew(UINT nFlags, CPoint point, CClientDC* pDC)
{
	CRect rtInvalidate;
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot != NULL)
		{
			CAPrintLine* pLine = NULL;
			pLine = static_cast<CAPrintLine*>(m_pAnnot);
			pLine->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pLine->SetPointEnd(point);

			CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;

			pLine->m_ptRealEnd = pLine->RewindCoordinate(point);

			// Stick to Grid
			pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
			pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
			//

			pLine->KeepOldPoint();
			pLine->SetDrawGripRect(TRUE);
			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot != NULL)
		{
			CAPrintRectangle* pRectRoi = NULL;
			pRectRoi = static_cast<CAPrintRectangle*>(m_pAnnot);
			pRectRoi->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			// Stick to grid
			pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
			pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
			//
			pRectRoi->KeepOldPoint();
			pRectRoi->SetDrawGripRect(TRUE);

			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot != NULL)
		{
			CAPrintImageRect* pRectRoi = NULL;
			pRectRoi = static_cast<CAPrintImageRect*>(m_pAnnot);
			pRectRoi->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			// Stick to grid
			pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
			pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
			//

			pRectRoi->m_bImageInserted = TRUE;

			pRectRoi->KeepOldPoint();
			pRectRoi->SetDrawGripRect(TRUE);

			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot != NULL)
		{
			CAPrintStaticText* pRectRoi = NULL;
			pRectRoi = static_cast<CAPrintStaticText*>(m_pAnnot);
			pRectRoi->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			// Stick to grid
			pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
			pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
			//

			pRectRoi->m_bShowText = TRUE;
			pRectRoi->KeepOldPoint();
			pRectRoi->SetDrawGripRect(TRUE);

			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot != NULL)
		{
			CAPrintDynamicText* pRectRoi = NULL;
			pRectRoi = static_cast<CAPrintDynamicText*>(m_pAnnot);
			pRectRoi->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pRectRoi->SetPointEnd(point);

			CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

			pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);

			// Stick to grid
			pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
			pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
			//

			pRectRoi->m_bShowText = TRUE;
			pRectRoi->KeepOldPoint();
			pRectRoi->SetDrawGripRect(TRUE);

			m_pParentWnd->Invalidate(FALSE);
			m_pAnnot = NULL;
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot != NULL)
		{
			CAPrintInfoBar* pInfo = NULL;
			pInfo = static_cast<CAPrintInfoBar*>(m_pAnnot);
			pInfo->SetMouseMove(FALSE);

		//	point.x = point.x - (point.x % m_nGridSizeX);
		//	point.y = point.y - (point.y % m_nGridSizeY);

			pInfo->SetPointEnd(point);

			CPoint pt1 = pInfo->m_ptStart, pt2 = pInfo->m_ptEnd;

			pInfo->m_ptRealEnd = pInfo->RewindCoordinate(point);

			// Stick to grid
			pInfo->m_ptRealEnd.x = pInfo->m_ptRealEnd.x - (pInfo->m_ptRealEnd.x % m_nGridSize);
			pInfo->m_ptRealEnd.y = pInfo->m_ptRealEnd.y - (pInfo->m_ptRealEnd.y % m_nGridSize);
			//

			pInfo->m_bShowText = TRUE;
			pInfo->KeepOldPoint();
			pInfo->SetDrawGripRect(TRUE);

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

void CAPrintAnnotationManager::OnLButtonDownSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));

				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;

					if (pLine->GetSelectionType() == SELECT_POINT)
					{
						if (pLine->m_bSelectStartPT == TRUE)
						{
							pLine->SwapTwoPoint(pLine->m_ptStart, pLine->m_ptEnd);
							pLine->SwapTwoPoint(pLine->m_ptRealStart, pLine->m_ptRealEnd);
							pLine->SwapTwoRect(pLine->m_rtGripStart, pLine->m_rtGripEnd);
						}

						pLine->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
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
				}
			}
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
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
				}
			}
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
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
				}
			}
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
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
				}
			}
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintInfoBar* pInfo = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfo = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));

				if (pInfo != NULL)
				{
					if (pInfo->m_nObjectType != TOOL_INFO_BAR && pInfo->m_nObjectType != TOOL_INFO_BAR2)
					{
						continue;
					}

					if (pInfo->GetSelectionType() == SELECT_POINT)
					{
						if (pInfo->m_bSelectStartPT == TRUE)
						{
							pInfo->SwapTwoPoint(pInfo->m_ptStart, pInfo->m_ptEnd);
							pInfo->SwapTwoPoint(pInfo->m_ptRealStart, pInfo->m_ptRealEnd);
							pInfo->SwapTwoRect(pInfo->m_rtGripStart, pInfo->m_rtGripEnd);
						}

						pInfo->KeepOldPoint();
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAPrintAnnotationManager::OnMouseMoveSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;

					if (pLine->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pLine->SetPointEnd(point);
						CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;
						pLine->m_ptRealEnd = pLine->RewindCoordinate(point);
						// Stick to grid
						pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
						pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						//pLine->DrawLineMove(pDC);
						pLine->KeepOldPoint();
					}
				}
			}
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
							continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintInfoBar* pInfoBar = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfoBar = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));
				if (pInfoBar != NULL)
				{
					if (pInfoBar->m_nObjectType != TOOL_INFO_BAR && pInfoBar->m_nObjectType != TOOL_INFO_BAR2)

					{
						continue;
					}
					if (pInfoBar->GetSelectionType() == SELECT_POINT)
					{
					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pInfoBar->SetPointEnd(point);
						CPoint pt1 = pInfoBar->m_ptStart, pt2 = pInfoBar->m_ptEnd;
						pInfoBar->m_ptRealEnd = pInfoBar->RewindCoordinate(point);
						// Stick to grid
						pInfoBar->m_ptRealEnd.x = pInfoBar->m_ptRealEnd.x - (pInfoBar->m_ptRealEnd.x % m_nGridSize);
						pInfoBar->m_ptRealEnd.y = pInfoBar->m_ptRealEnd.y - (pInfoBar->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);

						pInfoBar->KeepOldPoint();
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAPrintAnnotationManager::OnLButtonUpSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));

				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;

					if (pLine->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pLine->SetPointEnd(point);
						pLine->m_ptRealEnd = pLine->RewindCoordinate(point);
						// Stick to grid
						pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
						pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
						//
						rtInvalidate = pLine->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate);
						pLine->KeepOldPoint();
						pLine->m_bSelectStartPT = FALSE;
						pLine->m_bSelectEndPT = FALSE;
						//m_pLineTemp = NULL;
					}
				}
			}
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
							continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
						pRectRoi->m_bSelectStartPT = FALSE;
						pRectRoi->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
						pRectRoi->m_bSelectStartPT = FALSE;
						pRectRoi->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
						pRectRoi->m_bSelectStartPT = FALSE;
						pRectRoi->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));

				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
						continue;
					}
					if (pRectRoi->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pRectRoi->SetPointEnd(point);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(point);
						// Stick to grid
						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
						pRectRoi->m_bSelectStartPT = FALSE;
						pRectRoi->m_bSelectEndPT = FALSE;
					}
				}
			}
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			POSITION pos = NULL;
			CAPrintInfoBar* pInfo = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfo = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));

				if (pInfo != NULL)
				{
					if (pInfo->m_nObjectType != TOOL_INFO_BAR && pInfo->m_nObjectType != TOOL_INFO_BAR2)
					{
						continue;
					}
					if (pInfo->GetSelectionType() == SELECT_POINT)
					{
						CRect rtInvalidate;
						CPoint pt1 = pInfo->m_ptStart, pt2 = pInfo->m_ptEnd;

					//	point.x = point.x - (point.x % m_nGridSizeX);
					//	point.y = point.y - (point.y % m_nGridSizeY);

						pInfo->SetPointEnd(point);
						pInfo->m_ptRealEnd = pInfo->RewindCoordinate(point);
						// Stick to grid
						pInfo->m_ptRealEnd.x = pInfo->m_ptRealEnd.x - (pInfo->m_ptRealEnd.x % m_nGridSize);
						pInfo->m_ptRealEnd.y = pInfo->m_ptRealEnd.y - (pInfo->m_ptRealEnd.y % m_nGridSize);
						//
						m_pParentWnd->Invalidate(FALSE);
						pInfo->KeepOldPoint();
						pInfo->m_bSelectStartPT = FALSE;
						pInfo->m_bSelectEndPT = FALSE;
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
void CAPrintAnnotationManager::OnLButtonDownSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	//change color (selected)
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;
					if (pLine->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						//m_ptBase = pLine->RewindCoordinate(point);
						//pLine->SetPtBase(pLine->RewindCoordinate(point));
						pLine->SetPtBase(point);
						pLine->m_ptObMoveStart = pLine->m_ptStart;
						pLine->m_ptObMoveEnd = pLine->m_ptEnd;
					}
				}
			}
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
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
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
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
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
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
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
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
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintInfoBar* pInfo = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfo = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));
				if (pInfo != NULL)
				{
					if (pInfo->m_nObjectType != TOOL_INFO_BAR && pInfo->m_nObjectType != TOOL_INFO_BAR2)
					{
						continue;
					}
					if (pInfo->GetSelectionType() == SELECT_OBJECT)
					{
						// set base point to cal moving position.
						pInfo->SetPtBase(point);
						pInfo->m_ptObMoveStart = pInfo->m_ptStart;
						pInfo->m_ptObMoveEnd = pInfo->m_ptEnd;
					}
				}
			}
		}
		break;

	default:
		return;
	}
}

void CAPrintAnnotationManager::OnMouseMoveSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	int movex = 0, movey = 0;
	// cal moving distance x / y and apply to point
	CPoint ptMove(0, 0), ptNew(0, 0);

	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;

					if (pLine->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pLine->GetPtBase().x;
						ptMove.y = point.y - pLine->GetPtBase().y;

						CPoint ptStartTemp = pLine->m_ptObMoveStart + ptMove;
						CPoint ptEndTemp = pLine->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pLine->SetPointStart(ptStartTemp);
					//	pLine->SetPointEnd(ptEndTemp);
						pLine->SetPointStart(pLine->m_ptObMoveStart + ptMove);
						pLine->SetPointEnd(pLine->m_ptObMoveEnd + ptMove);


						CPoint pt1 = pLine->m_ptStart, pt2 = pLine->m_ptEnd;
						pLine->m_ptRealStart = pLine->RewindCoordinate(pt1);
						pLine->m_ptRealEnd = pLine->RewindCoordinate(pt2);

						// Stick to Grid
						pLine->m_ptRealStart.x = pLine->m_ptRealStart.x - (pLine->m_ptRealStart.x % m_nGridSize);
						pLine->m_ptRealStart.y = pLine->m_ptRealStart.y - (pLine->m_ptRealStart.y % m_nGridSize);

						pLine->m_ptRealEnd.x = pLine->m_ptRealEnd.x - (pLine->m_ptRealEnd.x % m_nGridSize);
						pLine->m_ptRealEnd.y = pLine->m_ptRealEnd.y - (pLine->m_ptRealEnd.y % m_nGridSize);
						//


						m_pParentWnd->Invalidate(FALSE);
						pLine->KeepOldPoint();
					}
				}
			}
		}
		break;

	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
							continue;
					}
						
					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pRectRoi->GetPtBase().x;
						ptMove.y = point.y - pRectRoi->GetPtBase().y;
					
					//	CPoint ptStartTemp = pRectRoi->m_ptObMoveStart + ptMove;
					//	CPoint ptEndTemp = pRectRoi->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pRectRoi->SetPointStart(ptStartTemp);
					//	pRectRoi->SetPointEnd(ptEndTemp);
						pRectRoi->SetPointStart(pRectRoi->m_ptObMoveStart + ptMove);
						pRectRoi->SetPointEnd(pRectRoi->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(pt1);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(pt2);

						// Stick to Grid
						pRectRoi->m_ptRealStart.x = pRectRoi->m_ptRealStart.x - (pRectRoi->m_ptRealStart.x % m_nGridSize);
						pRectRoi->m_ptRealStart.y = pRectRoi->m_ptRealStart.y - (pRectRoi->m_ptRealStart.y % m_nGridSize);

						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//

						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
						continue;
					}

					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pRectRoi->GetPtBase().x;
						ptMove.y = point.y - pRectRoi->GetPtBase().y;

					//	CPoint ptStartTemp = pRectRoi->m_ptObMoveStart + ptMove;
					//	CPoint ptEndTemp = pRectRoi->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pRectRoi->SetPointStart(ptStartTemp);
					//	pRectRoi->SetPointEnd(ptEndTemp);
						pRectRoi->SetPointStart(pRectRoi->m_ptObMoveStart + ptMove);
						pRectRoi->SetPointEnd(pRectRoi->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(pt1);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(pt2);

						// Stick to Grid
						pRectRoi->m_ptRealStart.x = pRectRoi->m_ptRealStart.x - (pRectRoi->m_ptRealStart.x % m_nGridSize);
						pRectRoi->m_ptRealStart.y = pRectRoi->m_ptRealStart.y - (pRectRoi->m_ptRealStart.y % m_nGridSize);

						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//

						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
						continue;
					}

					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pRectRoi->GetPtBase().x;
						ptMove.y = point.y - pRectRoi->GetPtBase().y;

					//	CPoint ptStartTemp = pRectRoi->m_ptObMoveStart + ptMove;
					//	CPoint ptEndTemp = pRectRoi->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pRectRoi->SetPointStart(ptStartTemp);
					//	pRectRoi->SetPointEnd(ptEndTemp);
						pRectRoi->SetPointStart(pRectRoi->m_ptObMoveStart + ptMove);
						pRectRoi->SetPointEnd(pRectRoi->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(pt1);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(pt2);

						// Stick to Grid
						pRectRoi->m_ptRealStart.x = pRectRoi->m_ptRealStart.x - (pRectRoi->m_ptRealStart.x % m_nGridSize);
						pRectRoi->m_ptRealStart.y = pRectRoi->m_ptRealStart.y - (pRectRoi->m_ptRealStart.y % m_nGridSize);

						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//

						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
						continue;
					}

					if (pRectRoi->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pRectRoi->GetPtBase().x;
						ptMove.y = point.y - pRectRoi->GetPtBase().y;

					//	CPoint ptStartTemp = pRectRoi->m_ptObMoveStart + ptMove;
					//	CPoint ptEndTemp = pRectRoi->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pRectRoi->SetPointStart(ptStartTemp);
					//	pRectRoi->SetPointEnd(ptEndTemp);
						pRectRoi->SetPointStart(pRectRoi->m_ptObMoveStart + ptMove);
						pRectRoi->SetPointEnd(pRectRoi->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pRectRoi->m_ptStart, pt2 = pRectRoi->m_ptEnd;
						pRectRoi->m_ptRealStart = pRectRoi->RewindCoordinate(pt1);
						pRectRoi->m_ptRealEnd = pRectRoi->RewindCoordinate(pt2);

						// Stick to Grid
						pRectRoi->m_ptRealStart.x = pRectRoi->m_ptRealStart.x - (pRectRoi->m_ptRealStart.x % m_nGridSize);
						pRectRoi->m_ptRealStart.y = pRectRoi->m_ptRealStart.y - (pRectRoi->m_ptRealStart.y % m_nGridSize);

						pRectRoi->m_ptRealEnd.x = pRectRoi->m_ptRealEnd.x - (pRectRoi->m_ptRealEnd.x % m_nGridSize);
						pRectRoi->m_ptRealEnd.y = pRectRoi->m_ptRealEnd.y - (pRectRoi->m_ptRealEnd.y % m_nGridSize);
						//

						m_pParentWnd->Invalidate(FALSE);
						pRectRoi->KeepOldPoint();
					}
				}
			}
		}
		break;
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintInfoBar* pInfo = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfo = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));
				if (pInfo != NULL)
				{
					if (pInfo->m_nObjectType != TOOL_INFO_BAR && pInfo->m_nObjectType != TOOL_INFO_BAR2)
					{
						continue;
					}

					if (pInfo->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtStart, rtEnd;
						//ptNew = pLine->RewindCoordinate(point);
						ptMove.x = point.x - pInfo->GetPtBase().x;
						ptMove.y = point.y - pInfo->GetPtBase().y;

					//	CPoint ptStartTemp = pInfo->m_ptObMoveStart + ptMove;
					//	CPoint ptEndTemp = pInfo->m_ptObMoveEnd + ptMove;

					//	ptStartTemp.x = ptStartTemp.x - (ptStartTemp.x % m_nGridSizeX);
					//	ptStartTemp.y = ptStartTemp.y - (ptStartTemp.y % m_nGridSizeY);

					//	ptEndTemp.x = ptEndTemp.x - (ptEndTemp.x % m_nGridSizeX);
					//	ptEndTemp.y = ptEndTemp.y - (ptEndTemp.y % m_nGridSizeY);

					//	pInfo->SetPointStart(ptStartTemp);
					//	pInfo->SetPointEnd(ptEndTemp);
						pInfo->SetPointStart(pInfo->m_ptObMoveStart + ptMove);
						pInfo->SetPointEnd(pInfo->m_ptObMoveEnd + ptMove);

						CPoint pt1 = pInfo->m_ptStart, pt2 = pInfo->m_ptEnd;
						pInfo->m_ptRealStart = pInfo->RewindCoordinate(pt1);
						pInfo->m_ptRealEnd = pInfo->RewindCoordinate(pt2);

						// Stick to Grid
						pInfo->m_ptRealStart.x = pInfo->m_ptRealStart.x - (pInfo->m_ptRealStart.x % m_nGridSize);
						pInfo->m_ptRealStart.y = pInfo->m_ptRealStart.y - (pInfo->m_ptRealStart.y % m_nGridSize);

						pInfo->m_ptRealEnd.x = pInfo->m_ptRealEnd.x - (pInfo->m_ptRealEnd.x % m_nGridSize);
						pInfo->m_ptRealEnd.y = pInfo->m_ptRealEnd.y - (pInfo->m_ptRealEnd.y % m_nGridSize);
						//

						m_pParentWnd->Invalidate(FALSE);
						pInfo->KeepOldPoint();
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

void CAPrintAnnotationManager::OnLButtonUpSelectObject(UINT nFlags, CPoint point, CClientDC* pDC)
{
	switch (m_nDrawCommand)
	{
	case TOOL_LINE:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintLine* pLine = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pLine = static_cast<CAPrintLine*>(m_Annotation.GetNext(pos));
				if (pLine != NULL)
				{
					if (pLine->m_nObjectType != TOOL_LINE)
						continue;
					if (pLine->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						rtInvalidate = pLine->CalInvalidateRegion();
						m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						pLine->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	case TOOL_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintRectangle* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintRectangle*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_RECT)
					{
							continue;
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
	case TOOL_IMAGE_RECT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintImageRect* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintImageRect*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_IMAGE_RECT)
					{
						continue;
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
	case TOOL_STATIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintStaticText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintStaticText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_STATIC_TEXT)
					{
						continue;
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
	case TOOL_DYNAMIC_TEXT:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintDynamicText* pRectRoi = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pRectRoi = static_cast<CAPrintDynamicText*>(m_Annotation.GetNext(pos));
				if (pRectRoi != NULL)
				{
					if (pRectRoi->m_nObjectType != TOOL_DYNAMIC_TEXT)
					{
						continue;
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
	case TOOL_INFO_BAR:
	case TOOL_INFO_BAR2:
		if (m_pAnnot == NULL)
		{
			// draw
			POSITION pos = NULL;
			CAPrintInfoBar* pInfo = NULL;
			pos = m_Annotation.GetHeadPosition();
			while (pos)
			{
				pInfo = static_cast<CAPrintInfoBar*>(m_Annotation.GetNext(pos));
				if (pInfo != NULL)
				{
					if (pInfo->m_nObjectType != TOOL_INFO_BAR && pInfo->m_nObjectType != TOOL_INFO_BAR2)
					{
						continue;
					}

					if (pInfo->GetSelectionType() == SELECT_OBJECT)
					{
						CRect rtInvalidate;
						//pLine->SetPointEnd(point);
						//rtInvalidate = pRectRoi->CalInvalidateRegion();
						//m_pParentWnd->InvalidateRect(rtInvalidate, FALSE);
						m_pParentWnd->Invalidate(FALSE);
						pInfo->SetPtBase(CPoint(0, 0));
					}
				}
			}
		}
		break;
	default:
		return;
	}
}

void CAPrintAnnotationManager::ClearSelection()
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

BOOL CAPrintAnnotationManager::CheckSelection(UINT nFlags, CPoint point)
{
	POSITION pos = NULL;
	int nOBType = 0;
	BOOL bCheck = FALSE;
	pos = m_Annotation.GetHeadPosition();
	while (pos)
	{
		CAnnotation* pAnnot = (CAnnotation*) m_Annotation.GetNext(pos);
		if (pAnnot->CheckSelection(nFlags, point))
		{
			bCheck = TRUE;
		}
	}
	// nothing selected?
	return bCheck;
}

int  CAPrintAnnotationManager::GetSelectedOBType(UINT nFlags, CPoint point)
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

BOOL CAPrintAnnotationManager::SetCoordinateCorrection(CCoordinateMsg msg)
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

