// ToolWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ToolWnd.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "Mainfrm.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureBaseWnd.h"
#include "StudyWnd.h"
#include "SeriesWnd.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "StudyContent.h"
#include <TlHelp32.h>
#include "ConfigDlg.h"
#include "MsgBox.h"
#include "WorklistFrame.h"
#include "ChangeSeriesLayoutDlg.h"
#include "UniDcmStorageSCU.h"
#include "ThumbWnd.h"
#include "ThumbImgWnd.h"
#include "UniDcmHeader.h"
#include "DcmSendDlg.h"
#include "StudyManager.h"
#include "FreeRotateInputDlg.h"
#include "ImageWnd.h"
#include "ProcessWnd.h"
#include "CaptureImageProcessView.h"
#include "StitchingManager.h"
// CToolWnd

extern CRITICAL_SECTION g_CritSend;
extern CRITICAL_SECTION g_CritMWL;
extern CRITICAL_SECTION g_CritFBM;
extern CString g_strSpoolDirectory;
extern CString g_strErrorDirectory;
extern CString g_strLogDirectory;
extern CString g_strTempDirectory;
extern CString g_strTempImage;
extern CString g_strImageSpool;
extern int g_nSendRefCount;

extern BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL AccessFile(CString strPath);
extern UINT WINAPI ProcessImageSpool(void* pArgument);
CString GetFileName(CString strFullPath);
UINT WINAPI DcmSendStudy(void* pArgument);
UINT WINAPI DcmSendStudyThread(void* pArgument);
UINT WINAPI DcmSendObject(void* pArgument);
UINT WINAPI DcmSendObject(CImageObject* pIO, CString strCurSeriesInsanceUID, CString strFirstSeriesInsanceUID);

IMPLEMENT_DYNAMIC(CCaptureToolWnd, CWnd)

CCaptureToolWnd::CCaptureToolWnd()
{
	m_hZoom = NULL;
	m_hFit = NULL;
	m_hOldCursor = NULL;
}

CCaptureToolWnd::~CCaptureToolWnd()
{
	m_wndTaskPanel.DestroyWindow();
}


BEGIN_MESSAGE_MAP(CCaptureToolWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_MESSAGE(XTPWM_TASKPANEL_NOTIFY, OnTaskPanelNotify)
END_MESSAGE_MAP()



// CToolWnd 메시지 처리기입니다.




int CCaptureToolWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	ToolboxInitialization();
	// FOR TOOLBOX end.
	if (!CreateTaskPanel())
		return FALSE;

	m_bInitialized = TRUE;

	return 0;
}


void CCaptureToolWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureToolWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);

}


void CCaptureToolWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CRect rt;
		GetClientRect(rt);
		//rt.DeflateRect(3, 3, 3, 3);
		rt.DeflateRect(20, 3, 20, 20);
		m_wndTaskPanel.MoveWindow(&rt);
		m_wndTaskPanel.Invalidate(TRUE);
	}
}

BOOL CCaptureToolWnd::CreateTaskPanel()
{

	if (!m_wndTaskPanel.Create(WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_TABSTOP, CRect(0, 0, 0, 0), this, 60))
		return FALSE;

	// Bitmap Icons setting and read the bitmap by AddLinkItem( ID_xxxx, order of image)
	if (!m_wndTaskPanel.GetImageManager()->SetIcons(IDB_TOOLS, 0,52, CSize(32, 32)))
	{
		int a = 0;
	}

	m_wndTaskPanel.SetBehaviour(xtpTaskPanelBehaviourExplorer);
	m_wndTaskPanel.SetTheme(xtpTaskPanelThemeVisualStudio2012Dark);


	m_wndTaskPanel.SetSelectItemOnFocus(TRUE);
	m_wndTaskPanel.AllowDrag(TRUE);
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	//if (pBox->m_pUserProfile->m_VD.m_bToolLayoutImageWithText == TRUE)
	//{
	//	m_wndTaskPanel.SetItemLayout(xtpTaskItemLayoutImagesWithText);
	//}
	//else
	{
		m_wndTaskPanel.SetItemLayout(xtpTaskItemLayoutImages);
	}
	m_wndTaskPanel.SetColumnWidth(32);
	//m_wndTaskPanel.SetMultiColumn(TRUE);
	//m_wndTaskPanel.Set
	return TRUE;
}

void CCaptureToolWnd::ResetToolboxItems()
{


}


//////////////////////////////////////////////////////////////////////////////////
// TOOLBOX Functions start.
CXTPTaskPanelGroup* CCaptureToolWnd::CreateToolboxGroup(UINT nID)
{
	CXTPTaskPanelGroup* pFolder = m_wndTaskPanel.AddGroup(nID);

	/*CXTPTaskPanelGroupItem* pPointer = pFolder->AddLinkItem(ID_TOOLBOXITEM_POINTER, 0);
	pPointer->SetItemSelected(TRUE);
	pPointer->AllowDrag(FALSE);
	pPointer->AllowDrop(FALSE);
	pFolder->SetIconIndex(IDR_MAINFRAME);
	*/
	return pFolder;
}

void CCaptureToolWnd::ToolboxInitialization()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	m_wndTaskPanel.GetGroups()->Clear(FALSE);

	CFont font, fontitem;
	LOGFONT lfont, lfontitem;
	//font.CreatePointFont(110, _T("arial"));
	font.CreateFont(18, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	//fontitem.CreatePointFont(100, _T("arial"));
	fontitem.CreateFont(16, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	font.GetLogFont(&lfont);
	fontitem.GetLogFont(&lfontitem);


	CSize szIcon = CSize(32, 32);

	CXTPTaskPanelGroup* pFolderBasicFunctions = CreateToolboxGroup(IDT_BASIC_FUNCTIONS);
	pFolderBasicFunctions->SetIconSize(szIcon);
	pFolderBasicFunctions->SetItemFont(&lfont);
	CXTPTaskPanelGroupItem* pItem = pFolderBasicFunctions->AddLinkItem(IDT_WORKLIST, 0);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_WORKLIST));

	pItem = pFolderBasicFunctions->AddLinkItem(ID_TOOLBOXITEM_POINTER, 4);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(ID_TOOLBOXITEM_POINTER));
	
	// USE LATER.
	//pItem = pFolderBasicFunctions->AddLinkItem(IDT_TOOL_LAYOUT, 43);
	//pItem->SetItemFont(&lfontitem);
	//pItem->SetTooltip(pBox->LS(IDT_TOOL_LAYOUT));

	//pFolderBasicFunctions->AddLinkItem(IDT_SERIES_LAYOUT, -1);
	pItem = pFolderBasicFunctions->AddLinkItem(IDT_SAVE, 32);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_SAVE));

	pItem = pFolderBasicFunctions->AddLinkItem(IDT_SEND, 41);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_SEND));

	pItem = pFolderBasicFunctions->AddLinkItem(IDT_RESET, 31);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_RESET));


	pItem = pFolderBasicFunctions->AddLinkItem(IDT_CLOSE, 45);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_CLOSE));
	//pFolderBasicFunctions->AddLinkItem(IDT_TEST3, -1);
	pFolderBasicFunctions->SetExpanded(TRUE);

	CXTPTaskPanelGroup* pFolderCrop = CreateToolboxGroup(IDT_CROP_GROUP);

	pFolderCrop->SetIconSize(szIcon);
	pFolderCrop->SetItemFont(&lfont);

	pItem = pFolderCrop->AddLinkItem(IDT_CROP_RECT, 49);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_CROP_RECT));

	//pItem = pFolderCrop->AddLinkItem(IDT_CROP_VERT, 50);
	//pItem->SetItemFont(&lfontitem);
	//pItem->SetTooltip(pBox->LS(IDT_CROP_VERT));

	//pItem = pFolderCrop->AddLinkItem(IDT_CROP_HORI, 51);
	//pItem->SetItemFont(&lfontitem);
	//pItem->SetTooltip(pBox->LS(IDT_CROP_HORI));

	//CXTPTaskPanelGroup* pFolderMarking = CreateToolboxGroup(IDT_MARKING_GROUP);
	//pFolderMarking->SetIconSize(szIcon);
	//pFolderMarking->SetItemFont(&lfont);
	//pItem = pFolderMarking->AddLinkItem(IDT_MARKING, 28);

	pItem = pFolderCrop->AddLinkItem(IDT_MARKING_L, 50);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_MARKING_L));

	pItem = pFolderCrop->AddLinkItem(IDT_MARKING_R, 51);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_MARKING_R));

	pItem = pFolderCrop->AddLinkItem(IDT_MARKING, 28);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_MARKING));

	CXTPTaskPanelGroup* pFolderImageManipulation = CreateToolboxGroup(IDT_IMAGE_MANIPULATION);
	pFolderImageManipulation->SetIconSize(szIcon);
	pFolderImageManipulation->SetItemFont(&lfont);
	pItem = pFolderImageManipulation->AddLinkItem(IDT_ZOOM, 5);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_ZOOM));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_PAN, 6);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_PAN));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_FIT, 7);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_FIT));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_MAGNIFICATION, 8);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_MAGNIFICATION));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_REVERSE, 9);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_REVERSE));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_FLIP, 10);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_FLIP));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_INVERSE, 11);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_INVERSE));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_ROTATE, 12);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_ROTATE));
	pItem = pFolderImageManipulation->AddLinkItem(IDT_ROTATE_COUNTER, 13);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_ROTATE_COUNTER));

	pItem = pFolderImageManipulation->AddLinkItem(IDT_ROTATE_FREE, 1);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_ROTATE_FREE));
	
	pItem = pFolderImageManipulation->AddLinkItem(IDT_WIDTH_LEVEL, 14);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_WIDTH_LEVEL));
	//pFolderImageManipulation->AddLinkItem(IDT_IMAGE_SCROLL, 15);
	pFolderImageManipulation->SetExpanded(TRUE);

	//if (pBox->m_pUserProfile->m_pActionCodeM->CheckActionCode(ACT_ANNOTATION) == TRUE)
	{
		CXTPTaskPanelGroup* pFolderAnnotation = CreateToolboxGroup(IDT_ANNOTATION);
		pFolderAnnotation->SetIconSize(szIcon);
		pFolderAnnotation->SetItemFont(&lfont);
		pItem = pFolderAnnotation->AddLinkItem(IDT_MEASURE, 16);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_MEASURE));
		pItem = pFolderAnnotation->AddLinkItem(IDT_ARROW, 17);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_ARROW));
		pItem = pFolderAnnotation->AddLinkItem(IDT_ANGLE, 18);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_ANGLE));
		//pItem = pFolderAnnotation->AddLinkItem(IDT_TEXT, 19);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_TEXT));

		pItem = pFolderAnnotation->AddLinkItem(IDT_OVAL_ROI, 21);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_OVAL_ROI));
		pItem = pFolderAnnotation->AddLinkItem(IDT_RECTANGLE_ROI, 22);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_RECTANGLE_ROI));
		pItem = pFolderAnnotation->AddLinkItem(IDT_FREE_ROI, 23);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_FREE_ROI));
		pItem = pFolderAnnotation->AddLinkItem(IDT_PIXEL_SPOUT, 36);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_PIXEL_SPOUT));
		//pItem = pFolderAnnotation->AddLinkItem(IDT_OVAL_SHUTTER, 24);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_OVAL_SHUTTER));
		//pItem = pFolderAnnotation->AddLinkItem(IDT_RECTANGLE_SHUTTER, 25);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_RECTANGLE_SHUTTER));
		//pItem = pFolderAnnotation->AddLinkItem(IDT_FREE_SHUTTER, 26);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_FREE_SHUTTER));

		//pItem = pFolderAnnotation->AddLinkItem(IDT_KEY_IMAGE, 29);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_KEY_IMAGE));
		//pItem = pFolderAnnotation->AddLinkItem(IDT_CALIBRATION, 27);
		//pItem->SetItemFont(&lfontitem);
		//pItem->SetTooltip(pBox->LS(IDT_CALIBRATION));
		//pFolderAnnotation->SetExpanded(TRUE);
	}
	//if (pBox->m_pUserProfile->m_pActionCodeM->CheckActionCode(ACT_DIAGNOSTIC_TOOL) == TRUE)
	//{
	//	CXTPTaskPanelGroup* pFolderReadingSupport = CreateToolboxGroup(IDT_READING_SUPPORT);
	//	pFolderReadingSupport->SetIconSize(szIcon);
	//	pFolderReadingSupport->SetItemFont(&lfont);
	//	pItem = pFolderReadingSupport->AddLinkItem(IDT_PIXEL_SPOUT, 36);
	//	pItem->SetItemFont(&lfontitem);
	//	pItem->SetTooltip(pBox->LS(IDT_PIXEL_SPOUT));
	//	pItem = pFolderReadingSupport->AddLinkItem(IDT_SCOUT_LINE, 33);
	//	pItem->SetItemFont(&lfontitem);
	//	pItem->SetTooltip(pBox->LS(IDT_SCOUT_LINE));
	//	pFolderReadingSupport->SetExpanded(TRUE);
	//}

	CXTPTaskPanelGroup* pFolderAdditionalTool = CreateToolboxGroup(IDT_ADDITIONAL_TOOL);
	pFolderAdditionalTool->SetIconSize(szIcon);
	pFolderAdditionalTool->SetItemFont(&lfont);
//	if (pBox->m_pUserProfile->m_pActionCodeM->CheckActionCode(ACT_EXPORT) == TRUE)
	{
		pItem = pFolderAdditionalTool->AddLinkItem(IDT_PRINT, 38);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_PRINT));
	}
	{
		pItem = pFolderAdditionalTool->AddLinkItem(IDT_STITCHING, 37);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_STITCHING));
	}
	//pItem = pFolderAdditionalTool->AddLinkItem(IDT_REPORT, 39);
	//pItem->SetItemFont(&lfontitem);
	//pItem->SetTooltip(pBox->LS(IDT_REPORT));
//	if (pBox->m_pUserProfile->m_pActionCodeM->CheckActionCode(ACT_EXPORT) == TRUE)
	{
		pItem = pFolderAdditionalTool->AddLinkItem(IDT_EXPORT, 40);
		pItem->SetItemFont(&lfontitem);
		pItem->SetTooltip(pBox->LS(IDT_EXPORT));
	}
	//	pFolderAdditionalTool->AddLinkItem(IDT_DICOM_SEND, 41);
	//	pFolderAdditionalTool->AddLinkItem(IDT_DICOM_PRINT, 30);
	pItem = pFolderAdditionalTool->AddLinkItem(IDT_SETTING, 42);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_SETTING));

	pItem = pFolderAdditionalTool->AddLinkItem(IDT_INFO, 46);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_INFO));
	//pFolderAdditionalTool->SetExpanded(TRUE);

	pItem = pFolderAdditionalTool->AddLinkItem(IDT_MINIMIZE, 48);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_MINIMIZE));

	pItem = pFolderAdditionalTool->AddLinkItem(IDT_EXIT, 44);
	pItem->SetItemFont(&lfontitem);
	pItem->SetTooltip(pBox->LS(IDT_EXIT));
	pFolderAdditionalTool->SetExpanded(TRUE);

}

BOOL CCaptureToolWnd::TaskPanelFunction(UINT nId)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nId)
	{
	case IDT_WORKLIST:
			((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_SHOWMAXIMIZED);
		break;
	//case IDT_DICOMQR:
	//	break;
	//case IDT_DICOMDIR:
	//	break;
	//case IDT_RELATEDEXAM:
	//	break;
	case IDT_TOOL_LAYOUT:
		OnToolLayoutChange();
		break;
	//case IDT_SERIES_LAYOUT:
	//	break;
	case IDT_RESET:
		OnReset();
		break;
	case IDT_SAVE:
		OnSave();
		break;
	case ID_TOOLBOXITEM_POINTER:
		OnSelect();
		break;
	//case IDT_CLOSE:
	//	OnCloseExam();
	//	break;
	//case IDT_REPORT:
	//	OnReport();
	//	break;
	case IDT_ZOOM:
		OnZoom();
		break;
	case IDT_PAN:
		OnPan();
		break;
	case IDT_FIT:
		OnFit();
		break;
	case IDT_MAGNIFICATION:
		OnMag();
		break;
	case IDT_REVERSE:
		OnReverse();
		break;
	case IDT_FLIP:
		OnFlip();
		break;
	case IDT_INVERSE:
		OnInverse();
		break;
	case IDT_ROTATE:
		OnRotate();
		break;
	case IDT_ROTATE_COUNTER:
		OnRotateC();
		break;
	case IDT_WIDTH_LEVEL:
		OnWindowLevel();
		break;
	//case IDT_IMAGE_SCROLL:
	//	break;
	case IDT_MEASURE:
		OnMeasure();
		break;
	case IDT_ARROW:
		OnArrow();
		break;
	case IDT_ANGLE:
		OnAngle();
		break;
	//case IDT_TEXT:
	//	OnText();
	//	break;
	//case IDT_MEMO:
	//	break;
	case IDT_OVAL_ROI:
		OnOvalROI();
		break;
	case IDT_RECTANGLE_ROI:
		OnRectangle();
		break;
	case IDT_FREE_ROI:
		OnPolygon();
		break;
	//case IDT_OVAL_SHUTTER:
	//	OnOvalROIShutter();
	//	break;
	//case IDT_RECTANGLE_SHUTTER:
	//	OnRectangleShutter();
	//	break;
	//case IDT_FREE_SHUTTER:
	//	OnPolygonShutter();
	//	break;
	case IDT_MARKING:
		OnMarking();
		break;
	//case IDT_KEY_IMAGE:
	//	OnKeyImage();
	//	break;
	//case IDT_CALIBRATION:
	//	OnCalibration();
	//	break;
	//case IDT_SCOUT_LINE:
	//	OnScoutLine();
	//	break;
	case IDT_PIXEL_SPOUT:
		OnPixelSpout();
		break;
	//case IDT_PRINT:
	//	OnPrint();
	//	break;
	case IDT_PRINT:
		OnPrint();
		break;
	case IDT_SETTING:
		OnConfiguration();
		break;
	case IDT_EXIT:
		OnExit();
		break;
	case IDT_EXPORT:
		OnExport();
		break;
	case IDT_INFO:
		OnInfo();
		break;
	case IDT_MINIMIZE:
		OnMinimize();
		break;
	case IDT_CROP_RECT:
		OnCrop();
		break;
	case IDT_SEND:
		OnSend();
		break;
	case IDT_MARKING_L:
		OnMarkingL();
		break;
	case IDT_MARKING_R:
		OnMarkingR();
		break;
	case IDT_ROTATE_FREE:
		OnRotateFree();
		break;
	case IDT_CLOSE:
		OnClose();
		break;
	case IDT_STITCHING:
		OnStitching();
		break;
	default:
		return FALSE;
		break;
	}

	return TRUE;
}


LRESULT CCaptureToolWnd::OnTaskPanelNotify(WPARAM wParam, LPARAM lParam)
{
	switch (wParam)
	{
	case XTP_TPN_CLICK:
	{
		CXTPTaskPanelGroupItem* pItem = (CXTPTaskPanelGroupItem*)lParam;
		TRACE(_T("Click Event: pItem.Caption = %s, pItem.ID = %i\n"), pItem->GetCaption(), pItem->GetID());
		UINT nId = pItem->GetID();
		if (IsToggleButtons())
		{
			pItem->SetItemSelected(!pItem->IsItemSelected());
		}

		TaskPanelFunction(nId);

	}
	break;

	case XTP_TPN_RCLICK:

		OnTaskPanelRButtonDown((CXTPTaskPanelItem*)lParam);
		return TRUE;

	}
	return 0;
}
BOOL CCaptureToolWnd::IsToggleButtons()
{
	//return ((CToolBoxView*)GetActiveView())->m_wndPageLookAndBehaviour.m_bToggleButtons;
	return TRUE;
}

void CCaptureToolWnd::OnTaskPanelRButtonDown(CXTPTaskPanelItem* pItem)
{
	CPoint pt;
	GetCursorPos(&pt);

	CXTPTaskPanelGroup* pGroup = pItem->GetItemGroup();
	/*
	if (pItem->GetID() == ID_TOOLBOXITEM_POINTER)
	{
	pItem = pGroup;

	pt = pGroup->GetCaptionRect().CenterPoint();
	pt.Offset(0, -m_wndTaskPanel.GetScrollOffset());

	m_wndTaskPanel.ClientToScreen(&pt);
	}

	BOOL bGroup = pItem->GetType() == xtpTaskItemTypeGroup;


	ASSERT(pGroup);

	CMenu menu;
	menu.LoadMenu(IDR_POPUP_TOOLBOX);

	CMenu* pMenuPopup = menu.GetSubMenu(bGroup ? 1 : 0);

	if (pGroup->GetItemLayout() != xtpTaskItemLayoutImages)
	pMenuPopup->CheckMenuItem(ID_TOOLBOX_LISTVIEW, MF_CHECKED | MF_BYCOMMAND);

	CXTPTaskPanelItems* pItems = pItem->GetParentItems();

	if (pItem->GetIndex() == 0)
	pMenuPopup->EnableMenuItem(ID_TOOLBOX_MOVEUP, MF_DISABLED | MF_BYCOMMAND);

	if (pItem->GetIndex() == pItems->GetCount() - 1)
	pMenuPopup->EnableMenuItem(ID_TOOLBOX_MOVEDOWN, MF_DISABLED | MF_BYCOMMAND);

	if (!::IsClipboardFormatAvailable(CXTPTaskPanel::GetClipboardFormat()))
	pMenuPopup->EnableMenuItem(ID_EDIT_PASTE, MF_DISABLED | MF_BYCOMMAND);

	#ifdef _XTP_INCLUDE_COMMANDBARS
	int nReturn = CXTPCommandBars::TrackPopupMenu(pMenuPopup, TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, this);
	#else
	int nReturn = TrackPopupMenu(pMenuPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_RETURNCMD | TPM_NONOTIFY, pt.x, pt.y, 0, m_hWnd, 0);
	#endif

	switch (nReturn)
	{
	case ID_TOOLBOX_RENAME:
	OnRenameTaskPanelItem(pItem);
	break;

	case ID_TOOLBOX_ADDTAB:
	{
	CXTPTaskPanelGroup* pGroup = CreateToolboxGroup(0);
	m_wndTaskPanel.RenameItem(pGroup);
	}
	break;

	case ID_TOOLBOX_LISTVIEW:
	pGroup->SetItemLayout(pGroup->GetItemLayout() == xtpTaskItemLayoutImages ?
	xtpTaskItemLayoutDefault : xtpTaskItemLayoutImages);
	break;

	case ID_TOOLBOX_MOVEDOWN:
	case ID_TOOLBOX_MOVEUP:
	{
	CXTPTaskPanelItems* pItems = pItem->GetParentItems();
	pItems->Move(pItem, pItem->GetIndex() + (nReturn == ID_TOOLBOX_MOVEDOWN ? +1 : -1));
	}
	break;

	case ID_EDIT_COPY:
	pItem->CopyToClipboard();
	break;

	case ID_EDIT_PASTE:
	{
	CXTPTaskPanelItem* pItem = CXTPTaskPanelItem::PasteFromClipboard();
	if (pItem)
	{
	CXTPTaskPanelItems* pItems = pGroup->GetItems();
	pItems->InsertAt(pItems->GetCount(), pItem);
	}
	}
	break;

	case ID_EDIT_CUT:
	pItem->CopyToClipboard();

	case ID_TOOLBOX_DELETE:
	pItem->Remove();
	break;
	}
	*/
}

BOOL CCaptureToolWnd::OnZoom()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_ZOOM);
	return TRUE;
}

BOOL CCaptureToolWnd::OnFit()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//pBox->SetTool(IDT_FIT);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgFit();
		}
	}
	return TRUE;
}

BOOL CCaptureToolWnd::OnPan()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_PAN);
	return TRUE;
}

BOOL CCaptureToolWnd::OnMeasure()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_MEASURE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnArrow()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_ARROW);
	return TRUE;
}

BOOL CCaptureToolWnd::OnAngle()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_ANGLE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnRectangle()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//pBox->SetTool(IDT_RECTANGLE_ROI);
	pBox->SetTool(IDT_RECTANGLE_SHUTTER);
	return TRUE;
}

BOOL CCaptureToolWnd::OnOvalROI()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_OVAL_ROI);
	return TRUE;
}

BOOL CCaptureToolWnd::OnPolygon()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_FREE_ROI);
	return TRUE;
}

BOOL CCaptureToolWnd::OnMag()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_MAGNIFICATION);
	return TRUE;
}
BOOL CCaptureToolWnd::OnWindowLevel()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_WIDTH_LEVEL);
	return TRUE;
}

BOOL CCaptureToolWnd::OnMinimize()
{
	((CMainFrame*)AfxGetMainWnd())->ShowWindow(SW_MINIMIZE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnExit()
{
	CMsgBox dlg(((CMainFrame*)AfxGetMainWnd()));
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (dlg.MessageBox(pBox->LS(MSG_CLOSE), L"Warning", 0, MB_OKCANCEL, FALSE) == IDOK)
	{
		((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_HIDE);
		((CMainFrame*)AfxGetMainWnd())->ShowWindow(SW_HIDE);
		((CMainFrame*)AfxGetMainWnd())->PostMessage(WM_CLOSE, 0, 0);;
	}
	return TRUE;
}

BOOL CCaptureToolWnd::OnToolLayoutChange()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = NULL;
	CSeriesWnd* pSeriesWnd = NULL;
	if (pCapWnd != NULL)
	{
		pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pSeriesWnd = pStudyWnd->GetCurSeriesWnd();
		}
	}
	if (pSeriesWnd != NULL)
	{
		CChangeSeriesLayoutDlg dlg;

		if (dlg.DoModal() == IDOK)
		{
			int nRow = dlg.m_nCol;
			int nCol = dlg.m_nRow;

			pStudyWnd->ChangeSeriesLayout(nRow, nCol);
		}
	}
	

	//if (pBox->m_pUserProfile->m_VD.m_bToolLayoutImageWithText == TRUE)
	//{
	//	m_wndTaskPanel.SetItemLayout(xtpTaskItemLayoutImages);
	//	pBox->m_pUserProfile->m_VD.m_bToolLayoutImageWithText = FALSE;
	//}
	//else
	//{
	//	m_wndTaskPanel.SetItemLayout(xtpTaskItemLayoutImagesWithText);
	//	pBox->m_pUserProfile->m_VD.m_bToolLayoutImageWithText = TRUE;
	//}
	return TRUE;
}

BOOL CCaptureToolWnd::OnReverse()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgReverse();
		}
	}
	pBox->SetTool(IDT_REVERSE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnInverse()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgInverse();
		}
	}
	//pBox->SetTool(IDT_INVERSE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnFlip()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgFlip();
		}
	}
	//pBox->SetTool(IDT_FLIP);
	return TRUE;
}

BOOL CCaptureToolWnd::OnRotate()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgRotateR();
		}
	}
	//pBox->SetTool(IDT_ROTATE);
	return TRUE;
}

BOOL CCaptureToolWnd::OnRotateC()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCurImgRotateL();
		}
	}
	//pBox->SetTool(IDT_ROTATE_COUNTER);
	return TRUE;
}

BOOL CCaptureToolWnd::OnMarking()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_MARKING);
	return TRUE;
}

BOOL CCaptureToolWnd::OnSave()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox->SetTool(IDT_SAVE);
	CString strLog;
	
	if (pBox->GetLicenseType() == L"DEMO")
	{
		int nLimit = pFBM->CheckStudyCount();
		
		strLog.Format(L"Check Demo License Limitation: Current(%d), Limit(%d)", nLimit, pBox->GetDemoSaveLimit());
		
		UniTrace(strLog);
		
		if (nLimit > pBox->GetDemoSaveLimit())
		{
			AfxMessageBox(L"Demo license only save under limited exams. Please delete exam before save.");
			return FALSE;
		}
	}
	
	BeginWaitCursor();

	strLog.Format(L"[OnSave] Click Save Button\n");
	UniTrace(strLog);
	// Retrieve pointer of wnd.
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			if (pStudyWnd->m_pThumbWnd != NULL)
			{
				int nImageWnd = pStudyWnd->m_pThumbWnd->GetImageWndNum();
				for (int i = 0; i < nImageWnd; i++)
				{
					CThumbImgWnd* pThumbWnd = pStudyWnd->m_pThumbWnd->GetThumbImageWnd(i);
					if (pThumbWnd != NULL)
					{
						if (pThumbWnd->m_pUniImage != NULL && pThumbWnd->m_pUniImage->m_bImageDeleted == TRUE)
						{
							pThumbWnd->DelProcSave();
						}
					}
				}
				pStudyWnd->m_pThumbWnd->DelProcClosing();
			}

			if (pStudyWnd->m_pStudy != NULL)
			{
				strLog.Format(L"[OnSave] Save Study By Click (%s / %s)\n", pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID, pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc);
				UniTrace(strLog);
			}
			
			if (pStudyWnd->SaveStudy() == TRUE)
			{
				strLog.Format(L"[OnSave] Move and Register Study\n");
				UniTrace(strLog);
				//Move to Spool Directory
				FromTempToSpool();
				ProcessImageSpool(NULL);

				//////////////////////////////////////////////////////////////////
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				CString strDescRegister = pFBM->GetScheduledProcedureCodebyDescR(pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc);
				if (strDescRegister.GetLength() < 1)
				{
					if (AfxMessageBox(L"Do you want to register study description?", MB_OKCANCEL) == IDOK)
					{
						int nSeries = pStudyWnd->m_pStudy->GetSeriesNum();
						__int64 nSPCKey = -1;
						if (pFBM->InsertScheduledProcedureCode(pStudyWnd->m_pStudy->m_StudyContent.m_strProcedureCode, pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc, L"") == TRUE)
						{
							if (pFBM->GetScheduledProcedureCodeByDesc(pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc, nSPCKey) == TRUE)
							{
								// register series desc.
								int nIndex = 0;
								for (int i = 0; i < nSeries; i++)
								{
									__int64 nProcKey = -1;
									CString strProcedure;
									CSeries* pSeries = pStudyWnd->m_pStudy->GetSeries(i);
									strProcedure = pSeries->m_SeriesContent.m_strSeriesDesc;
									if (pFBM->GetProcKey(strProcedure, &nProcKey) == TRUE)
									{
										pFBM->InsertLinkSPCProc(nSPCKey, nProcKey, nIndex++);
									}
								}
							}
						}
					}
				}
				///////////////////////////////////////////////////////////////////
			}
			else
			{
				AfxMessageBox(L"Save Fail. Try Again as save only mode without registration of procedure.");
				strLog.Format(L"[OnSave] Save StudyOnly (Retry)\n");
				UniTrace(strLog);
				if (pStudyWnd->SaveStudyOnly() == TRUE)
				{
					strLog.Format(L"[OnSave] Move and Register StudyOnly(Retry)\n");
					UniTrace(strLog);
					//Move to Spool Directory
					FromTempToSpool();
					ProcessImageSpool(NULL);
				}
				else
				{
					strLog.Format(L"[OnSave] Save StudyOnlyExceptCrop (Retry)\n");
					UniTrace(strLog);
					if (pStudyWnd->SaveStudyOnlyExceptCrop() == TRUE)
					{
						strLog.Format(L"[OnSave] Move and Register StudyOnlyExceptCrop(Retry)\n");
						UniTrace(strLog);

						FromTempToSpool();
						ProcessImageSpool(NULL);

						AfxMessageBox(L"Only Saved Without Crop. Please check image and send it again.");

						return FALSE;
					}
					else
						AfxMessageBox(L"Save Fail. Images are not sent to destination. Please load raw image to recover");

					return FALSE;
				}
			}
			//Sleep(300);
			if (pBox->m_pUserProfile->m_ND.m_bSendWhenSave == TRUE)
			{
				if (AfxMessageBox(L"Do you want to send images?", MB_OKCANCEL) == IDOK)
				{
					if (pStudyWnd != nullptr)
						GeneralSend(pStudyWnd);
					//__int64 nStudyKey = -1;
					//if (pStudyWnd->m_pStudy != NULL)
					//{
					//	strLog.Format(L"[OnSave] Run DICOM Send Thread\n");
					//	UniTrace(strLog);

					//	CStudy* pCopyStudy;
					//	pCopyStudy = new CStudy;

					//	pCopyStudy->Initialize();
					//	(*pCopyStudy) = (*pStudyWnd->m_pStudy);
					//	pCopyStudy->ResetToLoad(); // sort series & images

					//	UINT dwThreadID = 0;
					//	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, DcmSendStudy, (void*)pCopyStudy, 0, &dwThreadID);
					//	if (hThread != NULL) {
					//		CloseHandle(hThread);
					//	}
					//}
				}
			}
		}
	}
	//Sleep(300);

	EndWaitCursor();
	
	return TRUE;
}

BOOL CCaptureToolWnd::SaveOnly(CStudyWnd* pStudyWnd)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	CString strLog;
	if (pBox->GetLicenseType() == L"DEMO")
	{
		int nLimit = pFBM->CheckStudyCount();
		if (nLimit > pBox->GetDemoSaveLimit())
		{
			AfxMessageBox(L"Demo license only save under 100 exams. Please delete exam before save.");
			return FALSE;
		}
	}

	if (pStudyWnd != NULL)
	{
		BeginWaitCursor();

		if (pStudyWnd->m_pStudy != NULL)
		{
			strLog.Format(L"[Save] Save Study Only Except Crop (%s / %s)\n", pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID, pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc);
			UniTrace(strLog);
		}
		else
			return FALSE;

		if (pStudyWnd->m_pThumbWnd != NULL)
		{
			int nImageWnd = pStudyWnd->m_pThumbWnd->GetImageWndNum();
			for (int i = 0; i < nImageWnd; i++)
			{
				CThumbImgWnd* pThumbWnd = pStudyWnd->m_pThumbWnd->GetThumbImageWnd(i);
				if (pThumbWnd != NULL)
				{
					if (pThumbWnd->m_pUniImage != NULL && pThumbWnd->m_pUniImage->m_bImageDeleted == TRUE)
					{
						pThumbWnd->DelProcSave();
					}
				}
			}
			pStudyWnd->m_pThumbWnd->DelProcClosing();
		}

		if (pStudyWnd->SaveStudyOnlyExceptCrop() == TRUE)
		{
//			AfxMessageBox(L"Only Saved Without Crop. Please check image and send it again.");

			strLog.Format(L"[Save] Move and Register StudyOnlyExceptCrop(Retry)\n");
			UniTrace(strLog);

			FromTempToSpool();

			ProcessImageSpool(NULL);

			return TRUE;
		}
		else
			AfxMessageBox(L"Save Fail. Images are not sent to destination. Please load raw image to recover");

		EndWaitCursor();
		return FALSE;
	}
	return FALSE;
}

BOOL CCaptureToolWnd::Save(CStudyWnd* pStudyWnd)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	
	CString strLog;

	if (pBox->GetLicenseType() == L"DEMO")
	{
		int nLimit = pFBM->CheckStudyCount();
		if (nLimit > pBox->GetDemoSaveLimit())
		{
			AfxMessageBox(L"Demo license only save under 100 exams. Please delete exam before save.");
			return FALSE;
		}
	}

	if (pStudyWnd != NULL)
	{
		BeginWaitCursor();

		if (pStudyWnd->m_pStudy != NULL)
		{
			strLog.Format(L"[Save] Save Study (%s / %s)\n", pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID, pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc);
			UniTrace(strLog);
		}
		if (pStudyWnd->m_pThumbWnd != NULL)
		{
			int nImageWnd = pStudyWnd->m_pThumbWnd->GetImageWndNum();
			for (int i = 0; i < nImageWnd; i++)
			{
				CThumbImgWnd* pThumbWnd = pStudyWnd->m_pThumbWnd->GetThumbImageWnd(i);
				if (pThumbWnd != NULL)
				{
					if (pThumbWnd->m_pUniImage != NULL && pThumbWnd->m_pUniImage->m_bImageDeleted == TRUE)
					{
						pThumbWnd->DelProcSave();
					}
				}
			}
			pStudyWnd->m_pThumbWnd->DelProcClosing();
		}

		if (pStudyWnd->SaveStudyOnly() == TRUE)
		{
			strLog.Format(L"[Save] Move and Register Study\n");
			UniTrace(strLog);

			//Move to Spool Directory
			FromTempToSpool();
			ProcessImageSpool(NULL);
		}
		else
		{
			AfxMessageBox(L"Save Fail. Try Again.");

			strLog.Format(L"[Save] Save StudyOnly (Retry)\n");
			UniTrace(strLog);

			if (pStudyWnd->SaveStudyOnly() == TRUE)
			{
				strLog.Format(L"[Save] Move and Register StudyOnly(Retry)\n");
				UniTrace(strLog);

				//Move to Spool Directory
				FromTempToSpool();
				ProcessImageSpool(NULL);
			}
			else
			{
				strLog.Format(L"[Save] Save StudyOnlyExceptCrop (Retry)\n");
				UniTrace(strLog);

				if (pStudyWnd->SaveStudyOnlyExceptCrop() == TRUE)
				{
					AfxMessageBox(L"Only Saved Without Crop. Please check image and send it again.");
					
					strLog.Format(L"[Save] Move and Register StudyOnlyExceptCrop(Retry)\n");
					UniTrace(strLog);
					
					FromTempToSpool();

					ProcessImageSpool(NULL);
					return FALSE;
				}
				else
					AfxMessageBox(L"Save Fail. Images are not sent to destination. Please load raw image to recover");

				return FALSE;
			}
		}
		Sleep(50);
		if (pBox->m_pUserProfile->m_ND.m_bSendWhenSave == TRUE)
		{
			__int64 nStudyKey = -1;
			if (pStudyWnd->m_pStudy != NULL)
			{
				strLog.Format(L"[Save] Run DICOM Send Thread\n");
				UniTrace(strLog);

				CStudy* pCopyStudy;
				pCopyStudy = new CStudy;

				pCopyStudy->Initialize();
				(*pCopyStudy) = (*pStudyWnd->m_pStudy);
				pCopyStudy->ResetToLoad(); // sort series & images

				UINT dwThreadID = 0;
				HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, DcmSendStudyThread, (void*)pCopyStudy, 0, &dwThreadID);
				if (hThread != NULL) {
					CloseHandle(hThread);
				}
			}
		}

		Sleep(600);

		EndWaitCursor();
		return TRUE;
	}
	return FALSE;
}

BOOL CCaptureToolWnd::GeneralSave(CStudyWnd* pStudyWnd)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	CString strLog;

	if (pBox->GetLicenseType() == L"DEMO")
	{
		int nLimit = pFBM->CheckStudyCount();
		if (nLimit > pBox->GetDemoSaveLimit())
		{
			AfxMessageBox(L"Demo license only save under 100 exams. Please delete exam before save.");
			return FALSE;
		}
	}

	if (pStudyWnd != NULL)
	{
		BeginWaitCursor();

		if (pStudyWnd->m_pStudy != NULL)
		{
			strLog.Format(L"[Save] Save Study (%s / %s)\n", pStudyWnd->m_pStudy->m_StudyContent.m_strPatientID, pStudyWnd->m_pStudy->m_StudyContent.m_strStudyDesc);
			UniTrace(strLog);
		}
		if (pStudyWnd->m_pThumbWnd != NULL)
		{
			int nImageWnd = pStudyWnd->m_pThumbWnd->GetImageWndNum();
			for (int i = 0; i < nImageWnd; i++)
			{
				CThumbImgWnd* pThumbWnd = pStudyWnd->m_pThumbWnd->GetThumbImageWnd(i);
				if (pThumbWnd != NULL)
				{
					if (pThumbWnd->m_pUniImage != NULL && pThumbWnd->m_pUniImage->m_bImageDeleted == TRUE)
					{
						pThumbWnd->DelProcSave();
					}
				}
			}
			pStudyWnd->m_pThumbWnd->DelProcClosing();
		}

		if (pStudyWnd->SaveStudyOnly() == TRUE)
		{
			strLog.Format(L"[Save] Move and Register Study\n");
			UniTrace(strLog);

			//Move to Spool Directory
			FromTempToSpool();
			ProcessImageSpool(NULL);
		}
		else
		{
			AfxMessageBox(L"Save Fail. Try Again.");

			strLog.Format(L"[Save] Save StudyOnly (Retry)\n");
			UniTrace(strLog);

			if (pStudyWnd->SaveStudyOnly() == TRUE)
			{
				strLog.Format(L"[Save] Move and Register StudyOnly(Retry)\n");
				UniTrace(strLog);

				//Move to Spool Directory
				FromTempToSpool();
				ProcessImageSpool(NULL);
			}
			else
			{
				strLog.Format(L"[Save] Save StudyOnlyExceptCrop (Retry)\n");
				UniTrace(strLog);

				if (pStudyWnd->SaveStudyOnlyExceptCrop() == TRUE)
				{
					AfxMessageBox(L"Only Saved Without Crop. Please check image and send it again.");

					strLog.Format(L"[Save] Move and Register StudyOnlyExceptCrop(Retry)\n");
					UniTrace(strLog);

					FromTempToSpool();

					ProcessImageSpool(NULL);
					return FALSE;
				}
				else
					AfxMessageBox(L"Save Fail. Images are not sent to destination. Please load raw image to recover");

				return FALSE;
			}
		}
		Sleep(50);
		//if (pBox->m_pUserProfile->m_ND.m_bSendWhenSave == TRUE)
		//{
		//	__int64 nStudyKey = -1;
		//	if (pStudyWnd->m_pStudy != NULL)
		//	{
		//		strLog.Format(L"[Save] Run DICOM Send Thread\n");
		//		UniTrace(strLog);

		//		CStudy* pCopyStudy;
		//		pCopyStudy = new CStudy;

		//		pCopyStudy->Initialize();
		//		(*pCopyStudy) = (*pStudyWnd->m_pStudy);
		//		pCopyStudy->ResetToLoad(); // sort series & images

		//		UINT dwThreadID = 0;
		//		HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, DcmSendStudy, (void*)pCopyStudy, 0, &dwThreadID);
		//		if (hThread != NULL) {
		//			CloseHandle(hThread);
		//		}
		//	}
		//}

		//Sleep(600);

		EndWaitCursor();
		return TRUE;
	}
	return FALSE;
}
BOOL CCaptureToolWnd::GeneralSend(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd != NULL)
	{
		CString strLog;
		BeginWaitCursor();

		__int64 nStudyKey = -1;
		if (pStudyWnd->m_pStudy != NULL)
		{
			strLog.Format(L"[GeneralSave] Run DICOM Send without thread\n");
			UniTrace(strLog);

			CStudy* pCopyStudy;
			pCopyStudy = new CStudy;

			pCopyStudy->Initialize();
			(*pCopyStudy) = (*pStudyWnd->m_pStudy);

			pCopyStudy->ResetToLoad(); // sort series & images

			DcmSendStudy((void*)pCopyStudy);

			//UINT dwThreadID = 0;
			//HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, DcmSendStudy, (void*)pCopyStudy, 0, &dwThreadID);
			//if (hThread != NULL) {
			//	CloseHandle(hThread);
			//}
		}
		else
		{
			strLog.Format(L"[GeneralSave] pStudyWnd->m_pStudy is NULL \n");
			UniTrace(strLog);
			return FALSE;
		}
		EndWaitCursor();
		return TRUE;
	}
	return FALSE;
}
BOOL CCaptureToolWnd::ThreadSend(CStudyWnd* pStudyWnd)
{
	if (pStudyWnd != NULL)
	{
		CString strLog;
		BeginWaitCursor();

		__int64 nStudyKey = -1;
		if (pStudyWnd->m_pStudy != NULL)
		{
			strLog.Format(L"[GeneralSave] Run DICOM Send with thread\n");
			UniTrace(strLog);

			CStudy* pCopyStudy;
			pCopyStudy = new CStudy;

			pCopyStudy->Initialize();
			(*pCopyStudy) = (*pStudyWnd->m_pStudy);

			pCopyStudy->ResetToLoad(); // sort series & images

			//DcmSendStudy((void*)pCopyStudy);

			UINT dwThreadID = 0;
			HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, DcmSendStudyThread, (void*)pCopyStudy, 0, &dwThreadID);
			if (hThread != NULL) {
				CloseHandle(hThread);
			}
		}
		else
		{
			strLog.Format(L"[GeneralSave] pStudyWnd->m_pStudy is NULL \n");
			UniTrace(strLog);
			return FALSE;
		}
		EndWaitCursor();
		return TRUE;
	}
	return FALSE;
}

BOOL CCaptureToolWnd::FromTempToSpool()
{
	BOOL bFail = FALSE;
	CString strSrc, strSrc2, strDest, strDest2;
	CStringArray csaList, csaListDestToMove, csaListDestDirectory;
	
	ScanDirectory(g_strTempImage, &csaList, _T("dcm"), TRUE);
	
	int nCount = csaList.GetCount();
	if (nCount > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			strSrc = csaList.GetAt(i);
			strDest = g_strImageSpool + GetFileName(strSrc);

			//strSrc2 = strSrc.Left(strSrc.GetLength() - 3) + L"raw";
			//strDest2 = g_strImageSpool + GetFileName(strSrc2);
			
			if (MoveToDest(strSrc, strDest) == FALSE)
			{
				bFail = TRUE;
				break;
			}
			//if (MoveToDest(strSrc2, strDest2) == FALSE)
			//{
			//	UniTrace(L"Failt to move Raw File to Spool Folder\n");
			//}
		}
	}
	return !bFail;
}

BOOL CCaptureToolWnd::MoveToDest(CString strSrc, CString strDest)
{
	CString strLog;
	if (MoveFileEx(strSrc, strDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
	{
		DWORD dwError = GetLastError();
		strLog.Format(L"Generated image moving fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, strDest);
		UniTrace(strLog);
		if (!g_strErrorDirectory.IsEmpty())
		{
			CString strFilename = strSrc.Right(strSrc.GetLength() - (strSrc.ReverseFind('\\') + 1));
			if (MoveFileEx(strSrc, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
			{
				DWORD dwError = GetLastError();
				strLog.Format(L"Uncompressed image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"Uncompressed image moved to Error Folder: src-'%s' dest-'%s' \n", strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
		}
		return FALSE;
	}
	else
	{
		strLog.Format(L"Moving generated image is successful from %s to %s \n", strSrc, strDest);
		UniTrace(strLog);
		return TRUE;
	}
}

//
//BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
//{
//	HANDLE hFindFile/*,hFindFile2*/;
//	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
//	CString strWildCardDirName = _T("\\*.*");
//
//	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
//	if (hFindFile != INVALID_HANDLE_VALUE)
//	{
//		do {
//			CString strFileName = stFindFileBuf.cFileName;
//			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
//			{
//
//				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
//				{
//					CString strPath2 = strPath + _T("\\") + strFileName;
//					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
//				}
//				else // file
//				{
//					CString str = strPath + _T("\\") + stFindFileBuf.cFileName;
//					if (strExtension == _T("*"))
//					{
//						strPathArray->Add(str);
//					}
//					else
//					{
//						if (AccessFile(str)) // available to read.
//						{
//							CString strFileExtension = str.Right(4);
//							if (strFileExtension.Left(1) == _T("."))
//							{
//								strFileExtension = strFileExtension.Right(3);
//								if (strFileExtension == strExtension)
//								{
//									strPathArray->Add(str);
//								}
//							}
//							else
//							{
//								continue;
//							}
//						}
//					}
//				}
//			}
//			if (strPathArray->GetCount() > 200)
//			{
//				break;
//			}
//		} while (FindNextFile(hFindFile, &stFindFileBuf));
//		FindClose(hFindFile);
//	}
//	return TRUE;
//}
//
//BOOL AccessFile(CString strPath) // full path
//{
//	if (strPath.GetLength())
//	{
//		HANDLE hFile = NULL;
//		hFile = CreateFile(strPath.GetBuffer(0), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
//		if (hFile == INVALID_HANDLE_VALUE)
//		{
//			return FALSE;
//		}
//		CloseHandle(hFile);
//	}
//	return TRUE;
//}

CString GetFileName(CString strFullPath)
{
	if (strFullPath.GetLength() > 0)
	{
		CString strTemp, strTemp2;
		strTemp = strFullPath.Left(strFullPath.ReverseFind(L'\\') + 1);
		strTemp2 = strFullPath.Right(strFullPath.GetLength() - (strFullPath.ReverseFind(L'\\') + 1));
		if (strTemp2.GetLength() > 0)
		{
			return strTemp2;
		}
		else
			return L"";
	}
}


BOOL CCaptureToolWnd::OnCrop()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_CROP);

	// Retrieve pointer of wnd.
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetCropOnImageWnd(0);			
		}
	}
	return TRUE;
}

BOOL CCaptureToolWnd::OnConfiguration()
{
	CConfigDlg dlg;
	
	dlg.DoModal();

	return TRUE;
}

BOOL CCaptureToolWnd::OnPrint()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	pBox->SetTool(0);
	SetCursor(pBox->GetOldCursor());

	ShowCursor(SW_HIDE);
	ShowCursor(SW_SHOW);

	ReleaseCapture();
	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->CreatePrintFrame();

	return TRUE;
}

BOOL CCaptureToolWnd::OnExport()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ExportImage();

	return TRUE;
}

BOOL CCaptureToolWnd::OnInfo()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_INFO);
	return TRUE;
}

BOOL CCaptureToolWnd::OnReset()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		//////////////////////////////////////////////////////////////////
		if (pCapWnd != NULL)
		{
			// Get current window pointer.
			if (pCapWnd->m_pProcessWnd != NULL &&pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame != NULL && pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView != NULL)
			{
				CCaptureImageProcessView* pIPView = pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView;
				pIPView->OnBtnLoad();
			}
		}
		return TRUE;
		//////////////////////////////////////////////////////////////////


		if (AfxMessageBox(pBox->LS(MSG_RESET_IP), MB_OKCANCEL) == IDOK)
		{
			CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
			if (pStudyWnd != NULL)
			{
				pStudyWnd->SetCurImageReset();
				
				CSeries* pSeries = pStudyWnd->m_pStudy->GetSeries(pStudyWnd->m_nCurSeries);
				if (pSeries != NULL)
				{
					pSeries->ResetLight();

					int nCount = pStudyWnd->GetSeriesWndNum();
					for (int i = 0; i < nCount; i++)
					{
						CSeriesWnd* pSeriesWnd = pStudyWnd->GetSeriesWnd(i);
						CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
						if (pImageWnd != NULL)
						{
							pImageWnd->m_pUniImage->SetCrop(FALSE);
							pImageWnd->EnableWindow(TRUE);
							pImageWnd->Invalidate(TRUE);
						}
						pSeriesWnd->Invalidate(TRUE);
					}
				}
			}
		}
	}
	
	return TRUE;
}
BOOL CCaptureToolWnd::Reset()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		if (AfxMessageBox(pBox->LS(MSG_RESET_IP), MB_OKCANCEL) == IDOK)
		{
			CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
			if (pStudyWnd != NULL)
			{
				pStudyWnd->SetCurImageReset();

				// Block becase of reset uniimage on thumbnail.
				CSeries* pSeries = pStudyWnd->m_pStudy->GetSeries(pStudyWnd->m_nCurSeries);
				pSeries->Reset();

				int nCount = pStudyWnd->GetSeriesWndNum();
				for (int i = 0; i < nCount; i++)
				{
					CSeriesWnd* pSeriesWnd = pStudyWnd->GetSeriesWnd(i);
					pSeriesWnd->Invalidate(FALSE);
				}
			}
		}
	}

	return TRUE;
}
BOOL CCaptureToolWnd::OnPixelSpout()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_PIXEL_SPOUT);
	return TRUE;
}

//UINT WINAPI DcmSend(void* pArgument)
//{
//	CStudy* pStudy = (CStudy*)pArgument;
//	if (pStudy != NULL)
//	{
//		int nSeries = pStudy->GetSeriesNum();
//		for (int i = 0; i < nSeries; i++)
//		{
//			CSeries* pSeries = pStudy->GetSeries(i);
//			if (pSeries)
//			{
//				CImageObject* pIO = pSeries->GetImageObject(0);
//				if (pIO)
//				{
//					CString strFullPath = pIO->m_ObjectContent.m_strFullPath;
//					BOOL bExist = FALSE;  int nTryCount = 0;
//					while (!bExist)
//					{
//						bExist = AccessFile(strFullPath);
//						if(nTryCount++ > 4);
//						break;
//						Sleep(600);
//					}
//					if (bExist == TRUE && nTryCount < 5)
//					{
//
//					}
//				}
//			}
//		}
//		
//
//	}
//
//
//	return 0;
//}
UINT WINAPI DcmSendStudyThread(void* pArgument)
{
	CStudy* pStudy = (CStudy*)pArgument;
	CStudy* pStudyReg = NULL;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	int nBreak = 0;
	
	g_nSendRefCount += 1;
	strLog.Format(L"[DcmSendStudyThread] Increased Send Ref Count : %d\n", g_nSendRefCount);
	UniTrace(strLog);
	EnterCriticalSection(&g_CritFBM);
	while (1)
	{
		
		pStudyReg = pFBM->SearchStudy(pStudy->m_StudyContent.m_strStudyInstanceUID);
		if (pStudyReg != NULL)
		{
			pFBM->BuildStudy(pStudyReg);
			strLog.Format(L"[DcmSendStudyThread] Succss to search study : %d\n", nBreak);
			UniTrace(strLog);
			break;
		}
		else
		{
			strLog.Format(L"[DcmSendStudyThread] Fail to search study : %d\n", nBreak);
			UniTrace(strLog);
			Sleep(600);
		}

		if (nBreak > 15)
		{
			LeaveCriticalSection(&g_CritFBM);
			strLog.Format(L"[DcmSendStudyThread] Fail to build Study to Registration\n", g_nSendRefCount);
			UniTrace(strLog);

			if (pStudyReg != NULL) delete pStudyReg;
			if (pStudy != NULL)
			{
				pStudy->Clean();
				delete pStudy;
			}
			g_nSendRefCount -= 1;
			strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d\n", g_nSendRefCount);
			UniTrace(strLog);		
			return 0;
		}
		nBreak++;
	}
	pStudy->Clean();
	delete pStudy;
	pStudy = pStudyReg;
	LeaveCriticalSection(&g_CritFBM);

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		pStudy->CreateBackup();
		pStudy->MergeSeriesInstanceUID();
	}
	else
	{
		pStudy->CreateBackup();
		pStudy->ReArrangeSeriesNo();
	}

	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	CString strMyAETitle;
	CString strMyHostAddress;
	UINT	uMyPortNo;

	CString strPeerAETitle;
	CString strPeerHostAddress;
	UINT	uPeerPortNo;

	UINT uTimeout;
	UINT uDimseTimeout;
	UINT uAcseTimeout;
	UINT uMaxReceivePDULength;
	UINT uMaxSendPDULength;
	CUniDcmStorageSCU::E_DecompressionMode DecompressionMode;
	T_DIMSE_BlockingMode BlockMode;

	//m_pSendStudyM = NULL;


	if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.GetLength() > 0)
		strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	else
	{
#ifdef VISION_MAKER
		strMyAETitle = _T("VISIONMAKER");
#else
		strMyAETitle = _T("UNIWORKS");
#endif
	}


	if (pBox->m_pUserProfile->m_ND.m_Net.m_strHostname.GetLength() > 0)
		strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	else
		strMyHostAddress = _T("127.0.0.1");

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo.GetLength() > 0)
		uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	else
		uMyPortNo = 104;

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
	BOOL bSet = FALSE;
	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		if (netDest.m_bDefaultSend == TRUE)
		{
			strPeerAETitle = netDest.m_strAETitle;
			strPeerHostAddress = netDest.m_strHostname;
			uPeerPortNo = _tstoi(netDest.m_strPortNo);
			bSet = TRUE;
			break;
		}
		else
			continue;
	}
	if (bSet == FALSE)
	{
		strPeerAETitle = _T("DCMRECV");
		strPeerHostAddress = _T("127.0.0.1");
		uPeerPortNo = 105;

		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();

			delete pStudy;
		}
		strLog.Format(L"[DcmSendStudyThread] Fail to set destination\n");
		UniTrace(strLog);

		g_nSendRefCount -= 1;
		strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d\n", g_nSendRefCount);
		UniTrace(strLog);
		return 0;
	}

	try
	{
		EnterCriticalSection(&g_CritSend);

		uTimeout = 0;
		uDimseTimeout = 0;
		uAcseTimeout = 30;
		uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
		uMaxSendPDULength = ASC_DEFAULTMAXPDU;
		BlockMode = DIMSE_BLOCKING;
		DecompressionMode = CUniDcmStorageSCU::DM_never;

		optPeer = strPeerHostAddress;
		const char *opt_peer = optPeer;

		optPeerTitle = strPeerAETitle;
		const char *opt_peerTitle = optPeerTitle;

		optOurTitle = strMyAETitle;
		const char *opt_ourTitle = optOurTitle;

		E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

		OFCmdUnsignedInt opt_port = uPeerPortNo;
		OFCmdUnsignedInt opt_timeout = uTimeout;
		OFCmdUnsignedInt opt_dimseTimeout = uDimseTimeout;
		OFCmdUnsignedInt opt_acseTimeout = uAcseTimeout;
		OFCmdUnsignedInt opt_maxReceivePDULength = uMaxReceivePDULength;
		OFCmdUnsignedInt opt_maxSendPDULength = uMaxSendPDULength;
		T_DIMSE_BlockingMode opt_blockMode = BlockMode;

		OFBool opt_showPresentationContexts = OFFalse;
		OFBool opt_haltOnInvalidFile = OFFalse;
		OFBool opt_haltOnUnsuccessfulStore = OFTrue;
		OFBool opt_allowIllegalProposal = OFTrue;
		OFBool opt_checkUIDValues = OFFalse;
		OFBool opt_multipleAssociations = OFTrue;
		CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = DecompressionMode;
		//if (m_ckDecomp.GetCheck() == BST_CHECKED)
		//{
		//	opt_decompressionMode = CUniDcmStorageSCU::DM_lossyAndLossless;
		//}

		OFBool opt_dicomDir = OFFalse;
		OFBool opt_scanDir = OFFalse;
		OFBool opt_recurse = OFFalse;
		const char *opt_scanPattern = "";
		const char *opt_reportFilename = "";

		CUniDcmStorageSCU storageSCU;
		OFCondition status;
		unsigned long numInvalidFiles = 0;

		/* set parameters used for processing the input files */
		storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
		storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

		/* set network parameters */
		storageSCU.setPeerHostName(opt_peer);
		storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
		storageSCU.setPeerAETitle(opt_peerTitle);
		storageSCU.setAETitle(opt_ourTitle);
		storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
		storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
		storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
		storageSCU.setDIMSEBlockingMode(opt_blockMode);
		storageSCU.setVerbosePCMode(opt_showPresentationContexts);
		storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
		storageSCU.setDecompressionMode(opt_decompressionMode);
		storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
		storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
		//storageSCU.setAETitle(opt_ourTitle);
		////////////////////////////////////////////////////////////
		storageSCU.removeAllSOPInstances();
		int nSeriesNo = pStudy->GetSeriesNum();
		for (int i = 0; i < nSeriesNo; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			int nImageNo = pSeries->GetImageNum();

			for (int j = 0; j < nImageNo; j++)
			{
				CImageObject* pIO = pSeries->GetImageObject(j);
				CStringA m_strFullPathA;

				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				const char* currentFilename = m_strFullPathA;
				status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
			}
		}
		/* add presentation contexts to be negotiated (if there are still any) */
		while ((status = storageSCU.addPresentationContexts()).good())
		{
			if (opt_multipleAssociations)
			{
				/* output information on the start of the new association */
				//if (dcmsendLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
				//{
				//	OFLOG_DEBUG(dcmsendLogger, OFString(65, '-') << OFendl
				//		<< "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				//else {
				//	OFLOG_INFO(dcmsendLogger, "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				(storageSCU.getAssociationCounter() + 1);
			}
			UniTraceA("[DcmSendStudyThread] initializing network ...\n");
			/* initialize network */
			status = storageSCU.initNetwork();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 //OFLOG_FATAL(dcmsendLogger, "cannot initialize network: " << status.text());
																				 ////cleanup();
																				 //return EXITCODE_CANNOT_INITIALIZE_NETWORK;
				LeaveCriticalSection(&g_CritSend);

				/*CString strPort;
				strPort.Format(L"%d", uPeerPortNo);
				pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);
				*/
				g_nSendRefCount -= 1;
				strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d\n", g_nSendRefCount);
				UniTrace(strLog);

				delete pStudy;
				return 0;
			}
			UniTraceA("[DcmSendStudyThread] negotiating network association ...\n");
			/* negotiate network association with peer */
			status = storageSCU.negotiateAssociation();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 // check whether we can continue with a new association
				if (status == NET_EC_NoAcceptablePresentationContexts)
				{
					strLogA.Format("[DcmSendStudyThread] cannot negotiate network association: %s\n", status.text());
					UniTraceA(strLogA);
					// check whether there are any SOP instances to be sent
					const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
					if (numToBeSent > 0)
					{
						;
						strLog.Format(L"[DcmSendStudyThread] trying to continue with a new association in order to send the remaining %d SOP Instances\n", numToBeSent);
						UniTrace(strLog);
					}
				}
				else {
					UniTraceA("[DcmSendStudyThread] cannot negotiate network association : %s\n", status.text());

					LeaveCriticalSection(&g_CritSend);

					CString strPort;
					strPort.Format(L"%d", uPeerPortNo);
					//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);
				}
				if (pStudy != NULL)
				{
					if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
						pStudy->Recover();
					else
						pStudy->Recover();
					//	pStudy->RollbackSeriesInstanceUID();

					delete pStudy;
				}
				g_nSendRefCount -= 1;
				strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d, negotiation fail\n", g_nSendRefCount);
				UniTrace(strLog);
				return 0;
			}
			if (status.good())
			{
				CString strNo;
				int nIndex = 0;
				int nSeriesNo = pStudy->GetSeriesNum();
				pStudy->m_StudyContent.m_nImageCount;

				for (int i = 0; i < nSeriesNo; i++)
				{
					CSeries* pSeries = pStudy->GetSeries(i);

					int nImageNo = pSeries->GetImageNum();

					for (int j = 0; j < nImageNo; j++)
					{
						CImageObject* pIO = pSeries->GetImageObject(j);
						CStringA m_strFullPathA;
						CString strFullPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						BOOL bExist = FALSE;  int nTryCount = 0;
						while (!bExist)
						{
							bExist = AccessFile(strFullPath);
							if (nTryCount++ > 4)
								break;
							if (bExist == FALSE)
								Sleep(600);
						}
						if (bExist == TRUE && nTryCount < 5)
						{
							const char* currentFilename = m_strFullPathA;
							storageSCU.removeAllSOPInstances();
							storageSCU.resetSentStatus(TRUE);
							storageSCU.SetPresentationContextCounter(0);
							status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
							if (status.good())
							{
								status = storageSCU.addPresentationContexts();
								if (status.good())
								{
									//OFLOG_INFO(dcmsendLogger, "sending SOP instances ...");
									/* send SOP instances to be transferred */
									status = storageSCU.sendSOPInstances();

									EnterCriticalSection(&g_CritFBM);
									CUniFBManager* pFBM = CUniFBManager::GetInstance();
									if (status.bad())
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, FALSE);
										strLogA.Format("[DcmSendStudyThread] cannot send SOP instance : %s\n", status.text());
										UniTraceA(strLogA);
										// handle certain error conditions (initiated by the communication peer)
										if (status == DUL_PEERREQUESTEDRELEASE)
										{
											// peer requested release (aborting)
											storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
										}
										else if (status == DUL_PEERABORTEDASSOCIATION)
										{
											// peer aborted the association
											storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
										}
									}
									else
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
										strLogA.Format("[DcmSendStudyThread] successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) \n", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
										UniTraceA(strLogA);
										nIndex++;
									}
									LeaveCriticalSection(&g_CritFBM);

									CUniDataBox* pBox = CUniDataBox::GetInstance();
									if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
									{
										int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
										Sleep(nInterval);
									}
									Sleep(200);
								}
								else
								{
									strLog.Format(L"[DcmSendStudyThread] Fail to add presentation context\n");
									UniTrace(strLog);
								}
							}
							else
							{
								strLog.Format(L"[DcmSendStudyThread] Fail to add dicom file\n");
								UniTrace(strLog);
							}
						}
					}
				}
				EnterCriticalSection(&g_CritFBM);
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				if (nIndex == nSeriesNo) // Sent All successfully
				{
					pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful
					
																					 //CString strDestPrev = pFBM->GetSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID);

																					 //if (strDestPrev.GetLength() > 0)
																					 //	strDestPrev += (L"/" + strPeerAETitle);
																					 //else
																					 //	strDestPrev = strPeerAETitle;
					CString strDestPrev = strPeerAETitle;
					if (pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev) == TRUE)
					{
						strLog.Format(L"[DcmSendStudyThread] Successful to UpdateSentDest\n");
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"[DcmSendStudyThread] Fail to UpdateSentDest\n");
						UniTrace(strLog);
					}
				}
				else
				{
					CString strPort;
					strPort.Format(L"%d", uPeerPortNo);
					//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);

					if (pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400) == TRUE) // Sent Fail.
					{
						strLog.Format(L"[DcmSendStudyThread] Successful to UpdateStudyLevel\n");
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"[DcmSendStudyThread] Successful to UpdateStudyLevel\n");
						UniTrace(strLog);
					}
				}
				LeaveCriticalSection(&g_CritFBM);
			}
			//		AfxMessageBox(L"Send Completed!");
			/* close current network association */
			storageSCU.releaseAssociation();
			/* check whether multiple associations are permitted */
			if (!opt_multipleAssociations)
				break;
		}
		storageSCU.resetSentStatus();

		// Local DB Test//////////////////////////////
		//CUniFBManager* pFBM = CUniFBManager::GetInstance();
		//CString strDestPrev = strPeerAETitle;
		//for (int i = 0; i < 10000; i++)
		//{
		//	EnterCriticalSection(&g_CritFBM);
		//	pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful
		//	LeaveCriticalSection(&g_CritFBM);
		//	Sleep(50);
		//	EnterCriticalSection(&g_CritFBM);
		//	pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev);
		//	LeaveCriticalSection(&g_CritFBM);
		//}
		////////////////////////////////////

		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();
			//	pStudy->RollbackSeriesInstanceUID();

			delete pStudy;
		}
		LeaveCriticalSection(&g_CritSend);
	}
	catch (...)
	{
		CString strPort;
		strPort.Format(L"%d", uPeerPortNo);
		//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);
		g_nSendRefCount -= 1;
		strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d\n", g_nSendRefCount);
		UniTrace(strLog);
		LeaveCriticalSection(&g_CritSend);
		return FALSE;
	}
	g_nSendRefCount -= 1;
	strLog.Format(L"[DcmSendStudyThread] Decreased Send Ref Count : %d\n", g_nSendRefCount);
	UniTrace(strLog);
	return TRUE;
}
UINT WINAPI DcmSendStudy(void* pArgument)
{
	CStudy* pStudy = (CStudy*)pArgument;
	CStudy* pStudyReg = NULL;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nBreak=0;

	

	while (1)
	{
		pStudyReg = pFBM->SearchStudy(pStudy->m_StudyContent.m_strStudyInstanceUID);
		if (pStudyReg != NULL)
		{
			pFBM->BuildStudy(pStudyReg);
			break;
		}
		else
			Sleep(600);

		if (nBreak > 5)
		{
			if (pStudyReg != NULL) delete pStudyReg;
			if (pStudy != NULL) delete pStudy;
			return 0;
		}
		nBreak++;
	}
	pStudy->Clean();
	delete pStudy;
	pStudy = pStudyReg;

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		pStudy->CreateBackup();
		pStudy->MergeSeriesInstanceUID();
	}
	else
	{
		pStudy->CreateBackup();
		pStudy->ReArrangeSeriesNo();
	}
		
	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	CString strMyAETitle, strLog;
	CString strMyHostAddress;
	UINT	uMyPortNo;

	CString strPeerAETitle;
	CString strPeerHostAddress;
	UINT	uPeerPortNo;

	UINT uTimeout;
	UINT uDimseTimeout;
	UINT uAcseTimeout;
	UINT uMaxReceivePDULength;
	UINT uMaxSendPDULength;
	CUniDcmStorageSCU::E_DecompressionMode DecompressionMode;
	T_DIMSE_BlockingMode BlockMode;

	//m_pSendStudyM = NULL;
	
	
	if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.GetLength() > 0)
		strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	else
	{
#ifdef VISION_MAKER
		strMyAETitle = _T("VISIONMAKER");
#else
		strMyAETitle = _T("UNIWORKS");
#endif
	}
		
	
	if(pBox->m_pUserProfile->m_ND.m_Net.m_strHostname.GetLength() > 0)
		strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	else
		strMyHostAddress = _T("127.0.0.1");

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo.GetLength() > 0)
		uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	else
		uMyPortNo = 104;

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
	BOOL bSet = FALSE;
	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		if (netDest.m_bDefaultSend == TRUE)
		{
			strPeerAETitle = netDest.m_strAETitle;
			strPeerHostAddress = netDest.m_strHostname;
			uPeerPortNo = _tstoi(netDest.m_strPortNo);
			bSet = TRUE;
			break;
		}
		else
			continue;
	}
	if (bSet == FALSE)
	{
		strPeerAETitle = _T("DCMRECV");
		strPeerHostAddress = _T("127.0.0.1");
		uPeerPortNo = 105;

		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();

			delete pStudy;
		}

		return 0;
	}

	try
	{
		EnterCriticalSection(&g_CritSend);

		uTimeout = 0;
		uDimseTimeout = 0;
		uAcseTimeout = 30;
		uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
		uMaxSendPDULength = ASC_DEFAULTMAXPDU;
		BlockMode = DIMSE_BLOCKING;
		DecompressionMode = CUniDcmStorageSCU::DM_never;

		optPeer = strPeerHostAddress;
		const char *opt_peer = optPeer;

		optPeerTitle = strPeerAETitle;
		const char *opt_peerTitle = optPeerTitle;

		optOurTitle = strMyAETitle;
		const char *opt_ourTitle = optOurTitle;

		E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

		OFCmdUnsignedInt opt_port = uPeerPortNo;
		OFCmdUnsignedInt opt_timeout = uTimeout;
		OFCmdUnsignedInt opt_dimseTimeout = uDimseTimeout;
		OFCmdUnsignedInt opt_acseTimeout = uAcseTimeout;
		OFCmdUnsignedInt opt_maxReceivePDULength = uMaxReceivePDULength;
		OFCmdUnsignedInt opt_maxSendPDULength = uMaxSendPDULength;
		T_DIMSE_BlockingMode opt_blockMode = BlockMode;

		OFBool opt_showPresentationContexts = OFFalse;
		OFBool opt_haltOnInvalidFile = OFFalse;
		OFBool opt_haltOnUnsuccessfulStore = OFTrue;
		OFBool opt_allowIllegalProposal = OFTrue;
		OFBool opt_checkUIDValues = OFFalse;
		OFBool opt_multipleAssociations = OFTrue;
		CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = DecompressionMode;
		//if (m_ckDecomp.GetCheck() == BST_CHECKED)
		//{
		//	opt_decompressionMode = CUniDcmStorageSCU::DM_lossyAndLossless;
		//}

		OFBool opt_dicomDir = OFFalse;
		OFBool opt_scanDir = OFFalse;
		OFBool opt_recurse = OFFalse;
		const char *opt_scanPattern = "";
		const char *opt_reportFilename = "";

		CUniDcmStorageSCU storageSCU;
		OFCondition status;
		unsigned long numInvalidFiles = 0;

		/* set parameters used for processing the input files */
		storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
		storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

		/* set network parameters */
		storageSCU.setPeerHostName(opt_peer);
		storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
		storageSCU.setPeerAETitle(opt_peerTitle);
		storageSCU.setAETitle(opt_ourTitle);
		storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
		storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
		storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
		storageSCU.setDIMSEBlockingMode(opt_blockMode);
		storageSCU.setVerbosePCMode(opt_showPresentationContexts);
		storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
		storageSCU.setDecompressionMode(opt_decompressionMode);
		storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
		storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
		//storageSCU.setAETitle(opt_ourTitle);
		////////////////////////////////////////////////////////////
		storageSCU.removeAllSOPInstances();
		int nSeriesNo = pStudy->GetSeriesNum();
		for (int i = 0; i < nSeriesNo; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			int nImageNo = pSeries->GetImageNum();

			for (int j = 0; j < nImageNo; j++)
			{
				CImageObject* pIO = pSeries->GetImageObject(j);
				CStringA m_strFullPathA;

				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				const char* currentFilename = m_strFullPathA;
				status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
			}
		}
		/* add presentation contexts to be negotiated (if there are still any) */
		while ((status = storageSCU.addPresentationContexts()).good())
		{
			if (opt_multipleAssociations)
			{
				/* output information on the start of the new association */
				//if (dcmsendLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
				//{
				//	OFLOG_DEBUG(dcmsendLogger, OFString(65, '-') << OFendl
				//		<< "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				//else {
				//	OFLOG_INFO(dcmsendLogger, "starting association #" << (storageSCU.getAssociationCounter() + 1));
				//}
				(storageSCU.getAssociationCounter() + 1);
			}
			UniTraceA("initializing network ...");
			/* initialize network */
			status = storageSCU.initNetwork();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 //OFLOG_FATAL(dcmsendLogger, "cannot initialize network: " << status.text());
																				 ////cleanup();
																				 //return EXITCODE_CANNOT_INITIALIZE_NETWORK;
				LeaveCriticalSection(&g_CritSend);

				/*CString strPort;
				strPort.Format(L"%d", uPeerPortNo);
				pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);
*/

				delete pStudy;
				return 0;
			}
			UniTraceA("negotiating network association ...");
			/* negotiate network association with peer */
			status = storageSCU.negotiateAssociation();
			if (status.bad())
			{
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
																				 // check whether we can continue with a new association
				if (status == NET_EC_NoAcceptablePresentationContexts)
				{
					strLogA.Format("cannot negotiate network association: %s", status.text());
					UniTraceA(strLogA);
					// check whether there are any SOP instances to be sent
					const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
					if (numToBeSent > 0)
					{
						;
						strLog.Format(L"trying to continue with a new association in order to send the remaining %d SOP Instances", numToBeSent);
						UniTrace(strLog);
					}
				}
				else {
					UniTraceA("cannot negotiate network association : %s", status.text());
					LeaveCriticalSection(&g_CritSend);

					CString strPort;
					strPort.Format(L"%d", uPeerPortNo);
					//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);
				}
				if (pStudy != NULL)
				{
					if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
						pStudy->Recover();
					else
						pStudy->Recover();
					//	pStudy->RollbackSeriesInstanceUID();

					delete pStudy;
				}
				return 0;
			}
			if (status.good())
			{
				CString strNo;
				int nIndex = 0;
				int nSeriesNo = pStudy->GetSeriesNum();
				pStudy->m_StudyContent.m_nImageCount;

				for (int i = 0; i < nSeriesNo; i++)
				{
					CSeries* pSeries = pStudy->GetSeries(i);

					int nImageNo = pSeries->GetImageNum();

					for (int j = 0; j < nImageNo; j++)
					{
						CImageObject* pIO = pSeries->GetImageObject(j);
						CStringA m_strFullPathA;
						CString strFullPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
						BOOL bExist = FALSE;  int nTryCount = 0;
						while (!bExist)
						{
							bExist = AccessFile(strFullPath);
							if (nTryCount++ > 4)
								break;
							if (bExist == FALSE)
								Sleep(600);
						}
						if (bExist == TRUE && nTryCount < 5)
						{
							const char* currentFilename = m_strFullPathA;
							storageSCU.removeAllSOPInstances();
							storageSCU.resetSentStatus(TRUE);
							storageSCU.SetPresentationContextCounter(0);
							status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
							if (status.good())
							{
								status = storageSCU.addPresentationContexts();
								if (status.good())
								{
									//OFLOG_INFO(dcmsendLogger, "sending SOP instances ...");
									/* send SOP instances to be transferred */
									status = storageSCU.sendSOPInstances();
									CUniFBManager* pFBM = CUniFBManager::GetInstance();
									if (status.bad())
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, FALSE);
										strLogA.Format("cannot send SOP instance : %s", status.text());
										UniTraceA(strLogA);
										// handle certain error conditions (initiated by the communication peer)
										if (status == DUL_PEERREQUESTEDRELEASE)
										{
											// peer requested release (aborting)
											storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
										}
										else if (status == DUL_PEERABORTEDASSOCIATION)
										{
											// peer aborted the association
											storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
										}
									}
									else
									{
										pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
										strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
										UniTraceA(strLogA);
										nIndex++;
									}
									CUniDataBox* pBox = CUniDataBox::GetInstance();
									if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
									{
										int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
										Sleep(nInterval);
									}
									Sleep(200);
								}
							}
						}
					}
				}
				CUniFBManager* pFBM = CUniFBManager::GetInstance();
				if (nIndex == nSeriesNo) // Sent All successfully
				{
					pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful

					//CString strDestPrev = pFBM->GetSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID);

					//if (strDestPrev.GetLength() > 0)
					//	strDestPrev += (L"/" + strPeerAETitle);
					//else
					//	strDestPrev = strPeerAETitle;
					CString strDestPrev = strPeerAETitle;
					pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev);
				}
				else
				{
					CString strPort;
					strPort.Format(L"%d", uPeerPortNo);
					//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);

					pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
				}
			}
			//		AfxMessageBox(L"Send Completed!");
			/* close current network association */
			storageSCU.releaseAssociation();
			/* check whether multiple associations are permitted */
			if (!opt_multipleAssociations)
				break;
		}
		storageSCU.resetSentStatus();

		// Local DB Test//////////////////////////////
		//CUniFBManager* pFBM = CUniFBManager::GetInstance();
		//CString strDestPrev = strPeerAETitle;
		//for (int i = 0; i < 10000; i++)
		//{
		//	EnterCriticalSection(&g_CritFBM);
		//	pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful
		//	LeaveCriticalSection(&g_CritFBM);
		//	Sleep(50);
		//	EnterCriticalSection(&g_CritFBM);
		//	pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev);
		//	LeaveCriticalSection(&g_CritFBM);
		//}
		////////////////////////////////////

		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();
			//	pStudy->RollbackSeriesInstanceUID();

			delete pStudy;
		}
		LeaveCriticalSection(&g_CritSend);
	}
	catch (...)
	{
		CString strPort;
		strPort.Format(L"%d", uPeerPortNo);
		//pBox->m_StudyQueueSend.AddStudyObject(pStudy, strPeerAETitle, strPeerHostAddress, strPort);

		LeaveCriticalSection(&g_CritSend);
	}

	return TRUE;
}
//storageSCU.clear();
//storageSCU.freeNetwork();
//storageSCU.closeAssociation();
//storageSCU.releaseAssociation();

/* make sure that everything is cleaned up properly */
//cleanup();

UINT WINAPI DcmSendObject(void* pArgument)
//BOOL CDcmSendDlg::Send(CStudy* pStudy)
{
	CImageObject* pIO = NULL;
	pIO = (CImageObject*) pArgument;
	
	CString strLog;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();

	int nBreak = 0;

	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	CString strMyAETitle;
	CString strMyHostAddress;
	UINT	uMyPortNo;

	CString strPeerAETitle;
	CString strPeerHostAddress;
	UINT	uPeerPortNo;

	UINT uTimeout;
	UINT uDimseTimeout;
	UINT uAcseTimeout;
	UINT uMaxReceivePDULength;
	UINT uMaxSendPDULength;
	CUniDcmStorageSCU::E_DecompressionMode DecompressionMode;
	T_DIMSE_BlockingMode BlockMode;

	//m_pSendStudyM = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.GetLength() > 0)
		strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	else
	{
#ifdef VISION_MAKER
		strMyAETitle = _T("VISIONMAKER");
#else
		strMyAETitle = _T("UNIWORKS");
#endif
	}


	if (pBox->m_pUserProfile->m_ND.m_Net.m_strHostname.GetLength() > 0)
		strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	else
		strMyHostAddress = _T("127.0.0.1");

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo.GetLength() > 0)
		uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	else
		uMyPortNo = 104;

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
	BOOL bSet = FALSE;
	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		if (netDest.m_bDefaultSend == TRUE)
		{
			strPeerAETitle = netDest.m_strAETitle;
			strPeerHostAddress = netDest.m_strHostname;
			uPeerPortNo = _tstoi(netDest.m_strPortNo);
			bSet = TRUE;
			break;
		}
		else
			continue;
	}
	if (bSet == FALSE)
	{
		strPeerAETitle = _T("DCMRECV");
		strPeerHostAddress = _T("127.0.0.1");
		uPeerPortNo = 105;
		return 0;
	}

	try
	{
		EnterCriticalSection(&g_CritSend);

		uTimeout = 0;
		uDimseTimeout = 0;
		uAcseTimeout = 30;
		uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
		uMaxSendPDULength = ASC_DEFAULTMAXPDU;
		BlockMode = DIMSE_BLOCKING;
		DecompressionMode = CUniDcmStorageSCU::DM_never;

		optPeer = strPeerHostAddress;
		const char *opt_peer = optPeer;

		optPeerTitle = strPeerAETitle;
		const char *opt_peerTitle = optPeerTitle;

		optOurTitle = strMyAETitle;
		const char *opt_ourTitle = optOurTitle;

		E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

		OFCmdUnsignedInt opt_port = uPeerPortNo;
		OFCmdUnsignedInt opt_timeout = uTimeout;
		OFCmdUnsignedInt opt_dimseTimeout = uDimseTimeout;
		OFCmdUnsignedInt opt_acseTimeout = uAcseTimeout;
		OFCmdUnsignedInt opt_maxReceivePDULength = uMaxReceivePDULength;
		OFCmdUnsignedInt opt_maxSendPDULength = uMaxSendPDULength;
		T_DIMSE_BlockingMode opt_blockMode = BlockMode;

		OFBool opt_showPresentationContexts = OFFalse;
		OFBool opt_haltOnInvalidFile = OFFalse;
		OFBool opt_haltOnUnsuccessfulStore = OFTrue;
		OFBool opt_allowIllegalProposal = OFTrue;
		OFBool opt_checkUIDValues = OFFalse;
		OFBool opt_multipleAssociations = OFTrue;

		CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = DecompressionMode;

		OFBool opt_dicomDir = OFFalse;
		OFBool opt_scanDir = OFFalse;
		OFBool opt_recurse = OFFalse;
		const char *opt_scanPattern = "";
		const char *opt_reportFilename = "";

		CUniDcmStorageSCU storageSCU;
		OFCondition status;
		unsigned long numInvalidFiles = 0;

		/* set parameters used for processing the input files */
		storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
		storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

		/* set network parameters */
		storageSCU.setPeerHostName(opt_peer);
		storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
		storageSCU.setPeerAETitle(opt_peerTitle);
		storageSCU.setAETitle(opt_ourTitle);
		storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
		storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
		storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
		storageSCU.setDIMSEBlockingMode(opt_blockMode);
		storageSCU.setVerbosePCMode(opt_showPresentationContexts);
		storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
		storageSCU.setDecompressionMode(opt_decompressionMode);
		storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
		storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
		//storageSCU.setAETitle(opt_ourTitle);
		////////////////////////////////////////////////////////////

		storageSCU.removeAllSOPInstances();

		CStringA m_strFullPathA;
		m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
		const char* currentFilename = m_strFullPathA;
		status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);

		////////////////////////////////////////////////////////////
		/* add presentation contexts to be negotiated (if there are still any) */
		while ((status = storageSCU.addPresentationContexts()).good())
		{
			if (opt_multipleAssociations)
			{
				(storageSCU.getAssociationCounter() + 1);
			}
			UniTraceA("initializing network ...");
			/* initialize network */
			status = storageSCU.initNetwork();
			UniTraceA("negotiating network association ...");
			/* negotiate network association with peer */
			status = storageSCU.negotiateAssociation();
			if (status.bad())
			{
				 // check whether we can continue with a new association
				if (status == NET_EC_NoAcceptablePresentationContexts)
				{
					strLogA.Format("cannot negotiate network association: %s", status.text());
					UniTraceA(strLogA);
					// check whether there are any SOP instances to be sent
					const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
					if (numToBeSent > 0)
					{
						strLog.Format(L"trying to continue with a new association in order to send the remaining %d SOP Instances", numToBeSent);
						UniTrace(strLog);
					}
				}
				else {
					UniTraceA("cannot negotiate network association : %s", status.text());
					return 0;
				}
			}
			if (status.good())
			{
				CString strNo;
				int nIndex = 0;


				CStringA m_strFullPathA;
				CString strFullPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				BOOL bExist = FALSE;  int nTryCount = 0;
				while (!bExist)
				{
					bExist = AccessFile(strFullPath);
					if (nTryCount++ > 4)
						break;
					if (bExist == FALSE)
						Sleep(600);
				}
				if (bExist == TRUE && nTryCount < 5)
				{
					const char* currentFilename = m_strFullPathA;
					storageSCU.removeAllSOPInstances();
					storageSCU.resetSentStatus(TRUE);
					storageSCU.SetPresentationContextCounter(0);
					status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
					if (status.good())
					{
						status = storageSCU.addPresentationContexts();
						if (status.good())
						{
							UniTraceA("sending SOP instances ..");
							/* send SOP instances to be transferred */
							status = storageSCU.sendSOPInstances();
							CUniFBManager* pFBM = CUniFBManager::GetInstance();
							if (status.bad())
							{
								pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
								strLogA.Format("cannot send SOP instance : %s", status.text());
								UniTraceA(strLogA);
								// handle certain error conditions (initiated by the communication peer)
								if (status == DUL_PEERREQUESTEDRELEASE)
								{
									// peer requested release (aborting)
									storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
								}
								else if (status == DUL_PEERABORTEDASSOCIATION)
								{
									// peer aborted the association
									storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
								}
								if (pIO->m_pUniImage != NULL)
									pIO->m_pUniImage->m_bImageSent = FALSE;
								if (pIO->m_pUniThumb != NULL)
									pIO->m_pUniThumb->m_bImageSent = FALSE;
							}
							else
							{
								strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer,opt_port);
								UniTraceA(strLogA);
								if(pIO->m_pUniImage != NULL)
									pIO->m_pUniImage->m_bImageSent = TRUE;
								if(pIO->m_pUniThumb != NULL)
									pIO->m_pUniThumb->m_bImageSent = TRUE;
								pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
								nIndex++;
							}
							CUniDataBox* pBox = CUniDataBox::GetInstance();
							if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
							{
								int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
								Sleep(nInterval);
							}
						}
					}
				}
				////////////////////////////////////////////////////////////////////////////
			}
			/* close current network association */
			storageSCU.releaseAssociation();
			/* check whether multiple associations are permitted */
			if (!opt_multipleAssociations)
				break;
		}
		storageSCU.resetSentStatus();

		LeaveCriticalSection(&g_CritSend);
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSend);
	}
	return TRUE;
}

UINT WINAPI DcmSendObject(CImageObject* pIO, CString strCurSeriesInsanceUID, CString strFirstSeriesInsanceUID)
//BOOL CDcmSendDlg::Send(CStudy* pStudy)
{
	//CImageObject* pIO = NULL;
	//pIO = (CImageObject*)pArgument;

	CString strLog;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();

	int nBreak = 0;

	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	CString strMyAETitle;
	CString strMyHostAddress;
	UINT	uMyPortNo;

	CString strPeerAETitle;
	CString strPeerHostAddress;
	UINT	uPeerPortNo;

	UINT uTimeout;
	UINT uDimseTimeout;
	UINT uAcseTimeout;
	UINT uMaxReceivePDULength;
	UINT uMaxSendPDULength;
	CUniDcmStorageSCU::E_DecompressionMode DecompressionMode;
	T_DIMSE_BlockingMode BlockMode;

	//m_pSendStudyM = NULL;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.GetLength() > 0)
		strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	else
	{
#ifdef VISION_MAKER
		strMyAETitle = _T("VISIONMAKER");
#else
		strMyAETitle = _T("UNIWORKS");
#endif
	}


	if (pBox->m_pUserProfile->m_ND.m_Net.m_strHostname.GetLength() > 0)
		strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	else
		strMyHostAddress = _T("127.0.0.1");

	if (pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo.GetLength() > 0)
		uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	else
		uMyPortNo = 104;

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
	BOOL bSet = FALSE;
	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		if (netDest.m_bDefaultSend == TRUE)
		{
			strPeerAETitle = netDest.m_strAETitle;
			strPeerHostAddress = netDest.m_strHostname;
			uPeerPortNo = _tstoi(netDest.m_strPortNo);
			bSet = TRUE;
			break;
		}
		else
			continue;
	}
	if (bSet == FALSE)
	{
		strPeerAETitle = _T("DCMRECV");
		strPeerHostAddress = _T("127.0.0.1");
		uPeerPortNo = 105;
		return 0;
	}

	try
	{
		EnterCriticalSection(&g_CritSend);

		uTimeout = 0;
		uDimseTimeout = 0;
		uAcseTimeout = 30;
		uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
		uMaxSendPDULength = ASC_DEFAULTMAXPDU;
		BlockMode = DIMSE_BLOCKING;
		DecompressionMode = CUniDcmStorageSCU::DM_never;

		optPeer = strPeerHostAddress;
		const char *opt_peer = optPeer;

		optPeerTitle = strPeerAETitle;
		const char *opt_peerTitle = optPeerTitle;

		optOurTitle = strMyAETitle;
		const char *opt_ourTitle = optOurTitle;

		E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

		OFCmdUnsignedInt opt_port = uPeerPortNo;
		OFCmdUnsignedInt opt_timeout = uTimeout;
		OFCmdUnsignedInt opt_dimseTimeout = uDimseTimeout;
		OFCmdUnsignedInt opt_acseTimeout = uAcseTimeout;
		OFCmdUnsignedInt opt_maxReceivePDULength = uMaxReceivePDULength;
		OFCmdUnsignedInt opt_maxSendPDULength = uMaxSendPDULength;
		T_DIMSE_BlockingMode opt_blockMode = BlockMode;

		OFBool opt_showPresentationContexts = OFFalse;
		OFBool opt_haltOnInvalidFile = OFFalse;
		OFBool opt_haltOnUnsuccessfulStore = OFTrue;
		OFBool opt_allowIllegalProposal = OFTrue;
		OFBool opt_checkUIDValues = OFFalse;
		OFBool opt_multipleAssociations = OFTrue;

		CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = DecompressionMode;

		OFBool opt_dicomDir = OFFalse;
		OFBool opt_scanDir = OFFalse;
		OFBool opt_recurse = OFFalse;
		const char *opt_scanPattern = "";
		const char *opt_reportFilename = "";

		CUniDcmStorageSCU storageSCU;
		OFCondition status;
		unsigned long numInvalidFiles = 0;

		/* set parameters used for processing the input files */
		storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
		storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

		/* set network parameters */
		storageSCU.setPeerHostName(opt_peer);
		storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
		storageSCU.setPeerAETitle(opt_peerTitle);
		storageSCU.setAETitle(opt_ourTitle);
		storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
		storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
		storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
		storageSCU.setDIMSEBlockingMode(opt_blockMode);
		storageSCU.setVerbosePCMode(opt_showPresentationContexts);
		storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
		storageSCU.setDecompressionMode(opt_decompressionMode);
		storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
		storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
		//storageSCU.setAETitle(opt_ourTitle);
		////////////////////////////////////////////////////////////

		storageSCU.removeAllSOPInstances();

		CStringA m_strFullPathA;
		m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
		const char* currentFilename = m_strFullPathA;
		status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);

		////////////////////////////////////////////////////////////
		/* add presentation contexts to be negotiated (if there are still any) */
		while ((status = storageSCU.addPresentationContexts()).good())
		{
			if (opt_multipleAssociations)
			{
				(storageSCU.getAssociationCounter() + 1);
			}
			UniTraceA("initializing network ...");
			/* initialize network */
			status = storageSCU.initNetwork();
			UniTraceA("negotiating network association ...");
			/* negotiate network association with peer */
			status = storageSCU.negotiateAssociation();
			if (status.bad())
			{
				// check whether we can continue with a new association
				if (status == NET_EC_NoAcceptablePresentationContexts)
				{
					strLogA.Format("cannot negotiate network association: %s", status.text());
					UniTraceA(strLogA);
					// check whether there are any SOP instances to be sent
					const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
					if (numToBeSent > 0)
					{
						strLog.Format(L"trying to continue with a new association in order to send the remaining %d SOP Instances", numToBeSent);
						UniTrace(strLog);
					}
				}
				else {
					UniTraceA("cannot negotiate network association : %s", status.text());
					return 0;
				}
			}
			if (status.good())
			{
				CString strNo;
				int nIndex = 0;


				CStringA m_strFullPathA;
				CString strFullPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				BOOL bExist = FALSE;  int nTryCount = 0;
				while (!bExist)
				{
					bExist = AccessFile(strFullPath);
					if (nTryCount++ > 4)
						break;
					if (bExist == FALSE)
						Sleep(600);
				}
				if (bExist == TRUE && nTryCount < 5)
				{
					const char* currentFilename = m_strFullPathA;
					storageSCU.removeAllSOPInstances();
					storageSCU.resetSentStatus(TRUE);
					storageSCU.SetPresentationContextCounter(0);
					status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
					if (status.good())
					{
						status = storageSCU.addPresentationContexts();
						if (status.good())
						{
							UniTraceA("sending SOP instances ..");
							/* send SOP instances to be transferred */
							status = storageSCU.sendSOPInstances();
							CUniFBManager* pFBM = CUniFBManager::GetInstance();
							if (status.bad())
							{
								pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
								strLogA.Format("cannot send SOP instance : %s", status.text());
								UniTraceA(strLogA);
								// handle certain error conditions (initiated by the communication peer)
								if (status == DUL_PEERREQUESTEDRELEASE)
								{
									// peer requested release (aborting)
									storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
								}
								else if (status == DUL_PEERABORTEDASSOCIATION)
								{
									// peer aborted the association
									storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
								}
								if (pIO->m_pUniImage != NULL)
									pIO->m_pUniImage->m_bImageSent = FALSE;
								if (pIO->m_pUniThumb != NULL)
									pIO->m_pUniThumb->m_bImageSent = FALSE;
							}
							else
							{
								strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
								UniTraceA(strLogA);
								if (pIO->m_pUniImage != NULL)
									pIO->m_pUniImage->m_bImageSent = TRUE;
								if (pIO->m_pUniThumb != NULL)
									pIO->m_pUniThumb->m_bImageSent = TRUE;
								pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
								nIndex++;
							}
							CUniDataBox* pBox = CUniDataBox::GetInstance();
							if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
							{
								int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
								Sleep(nInterval);
							}
						}
					}
				}
				////////////////////////////////////////////////////////////////////////////
			}
			/* close current network association */
			storageSCU.releaseAssociation();
			/* check whether multiple associations are permitted */
			if (!opt_multipleAssociations)
				break;
		}
		storageSCU.resetSentStatus();

		LeaveCriticalSection(&g_CritSend);
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSend);
	}
	return TRUE;
}

void ChangeSeriesInstanceUID(CImageObject* pIO, CString strSeriesInstanceUID, CString strSeriesNo, CString strImageNo)
{
	CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

	OFString value;
	CStringA str;
	str = strFilepath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;
	CUniDcmHeader uniDcm;
	DcmFileFormat fileformat;
	if (fileformat.loadFile(filename).good())
	{
		//strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
		//strImageNo.Format(L"%d", 1);
		//strFirstSeriesInstanceUID.Format(L"%s%d", strPrefix, nSeriesIndex + 1);
		DcmDataset *dataset = fileformat.getDataset();
		OFCondition cond = dataset->loadAllDataIntoMemory();
		if (cond.good())
		{
			dataset->remove(DCM_SeriesInstanceUID);
			dataset->remove(DCM_SeriesNumber);
			dataset->remove(DCM_InstanceNumber);
			uniDcm.SetTagData(dataset, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
			uniDcm.SetTagData(dataset, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo);
			uniDcm.SetTagData(dataset, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strSeriesInstanceUID);
			fileformat.saveFile(filename);
			fileformat.clear();
		}
	}
}

BOOL CCaptureToolWnd::OnSend()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CStudyManager* pStudyM = NULL, *pNewStudyM = NULL;
	//pBox->SetTool(IDT_FIT);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		pNewStudyM = new CStudyManager;
		pNewStudyM->Initialize();
		if (pStudyWnd != NULL)
		{
			if (pStudyWnd->m_pStudy != NULL)
			{
				CDcmSendDlg dlg;

				CStudy* pCopyStudy = new CStudy;

				pCopyStudy->Initialize();
				(*pCopyStudy) = (*pStudyWnd->m_pStudy);
				pCopyStudy->ResetToLoad(); // sort series & images

				if (pNewStudyM->AddStudy(pCopyStudy) == TRUE)
				{
					int nSize = pNewStudyM->GetSize();
					//////////////////////////////////////////////////
					/*for (int i = 0; i < nSize; i++)
					{
						CStudy* pStudy = pNewStudyM->GetStudy(i);
						if (pStudy != NULL)
						{
							if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
							{
								pStudy->CreateBackup();
								pStudy->MergeSeriesInstanceUID();
							}
							else
							{
								pStudy->CreateBackup();
								pStudy->ReArrangeSeriesNo();
							}
						}
					}*/
					Sleep(500);
					//////////////////////////////////////////////////
					dlg.SetStudyM(pNewStudyM);
					dlg.DoModal();
					//////////////////////////////////////////////////
					/*for (int i = 0; i < nSize; i++)
					{
						CStudy* pStudy = pNewStudyM->GetStudy(i);
						if (pStudy != NULL)
						{
							if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
								pStudy->Recover();
							else
								pStudy->Recover();
						}
					}*/
					//////////////////////////////////////////////////
				}
			}
		}
		if (pNewStudyM != NULL)
		{
			pNewStudyM->Clean();
			delete pNewStudyM;
			pNewStudyM = NULL;
		}
	}
	return TRUE;
}


BOOL CCaptureToolWnd::OnMarkingL()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//pBox->SetTool(IDT_FIT);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetMarkingL();
		}
	}
	pBox->SetTool(ID_TOOLBOXITEM_POINTER);
	return TRUE;
}
BOOL CCaptureToolWnd::OnMarkingR()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//pBox->SetTool(IDT_FIT);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			pStudyWnd->SetMarkingR();
		}
	}
	pBox->SetTool(ID_TOOLBOXITEM_POINTER);
	return TRUE;
}

BOOL CCaptureToolWnd::OnRotateFree()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));


	CFreeRotateInputDlg dlg;
	if (dlg.DoModal() == IDOK)
	{
		if (dlg.m_nDegree != 0)
		{
			if (pCapWnd != NULL)
			{
				// Get current window pointer.
				CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
				if (pStudyWnd != NULL)
				{
					pStudyWnd->RotateFree(dlg.m_nDegree);
				}
			}
		}
	}
	return TRUE;
}

BOOL CCaptureToolWnd::OnClose()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//pBox->SetTool(IDT_FIT);
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		if (pCapWnd->m_pCaptureBaseWnd != NULL)
		{
			CString str;
			str.Format(L"Please SAVE before Close. This button will NOT SAVE/SEND. Would you like to close all current patient exam?");
			if (AfxMessageBox(str, MB_OKCANCEL) == IDOK)
			{
				pCapWnd->m_pCaptureBaseWnd->CloseCurPatient();
			}
		}
		
		// Get current window pointer.
		//CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		//if (pStudyWnd != NULL)
		//{
		//	
		//	;// pStudyWnd->SetMarkingR();
		//}
	}
	pBox->SetTool(ID_TOOLBOXITEM_POINTER);
	return TRUE;
}

BOOL CCaptureToolWnd::OnSelect()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->PostMessage(WM_KEYDOWN, VK_ESCAPE);
	pBox->SetTool(ID_TOOLBOXITEM_POINTER);
	SetCursor(LoadCursor(NULL, IDC_ARROW));
	return TRUE;
}

BOOL CCaptureToolWnd::OnStitching()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	SetCursor(LoadCursor(NULL, IDC_WAIT));

	// Check Select Thumbnail.
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if (pStudyWnd != NULL)
		{
			if (SaveOnly(pStudyWnd) == TRUE)
			{
				CStitchingManager* pStMan = pBox->GetStMan();
				if (pStMan)
				{
					if (pStMan->IsWorking() == FALSE)
					{
						pStMan->StartWorknig();
						if (pStMan->SetStitching(pStudyWnd) == TRUE)
						{
							
							((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->ActiveTabWnd(4);
						}
						else
						{
							return FALSE;
						}
					}
					else
					{
						AfxMessageBox(L"Please close previous stitching job.");
						return FALSE;
					}
				}
			}
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));

	return TRUE;
}