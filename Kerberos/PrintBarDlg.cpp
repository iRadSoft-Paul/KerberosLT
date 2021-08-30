// PrintBarDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "PrintBarDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "PrintWnd.h"
#include "FreeLayoutWnd.h"
#include "Definition.h"
#include "MainFrm.h"
#include "resource.h"
#include "APrintStaticText.h"
#include "PrintFrame.h"
//#include "DicomPrintDlg.h"


// CPrintBarDlg dialog

IMPLEMENT_DYNAMIC(CPrintBarDlg, CDialogEx)

CPrintBarDlg::CPrintBarDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CPrintBarDlg::IDD, pParent)
	, m_nPrintRange(0)
{
	m_nDefaultPrintImage = -1;
	m_pPrintWnd = NULL;
	m_pFreeLayoutWnd = NULL;
	m_rtFreeLayoutWnd = CRect(0, 0, 0, 0);
	m_nRow = 1;
	m_nCol = 1;
	m_bMouseIn = FALSE;
	m_nPrintRange = -1;
	m_nStartPage = 1;
	m_nEndPage = 1;
	m_pPrintFrame = NULL;
	m_btnBrush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
}

CPrintBarDlg::~CPrintBarDlg()
{
	if (m_pFreeLayoutWnd != NULL)
	{
		m_pFreeLayoutWnd->DestroyWindow();
		delete m_pFreeLayoutWnd;
		m_pFreeLayoutWnd = NULL;
	}
	m_btnBrush.DeleteObject();
}

void CPrintBarDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//DDX_Control(pDX, IDC_ST_IMAGE_TEMP_LIST, m_stImageTempList);
	//DDX_Control(pDX, IDC_ST_INCL_INFO, m_stInclInfo);
	//DDX_Control(pDX, IDC_ST_REPORT_TEMP_LIST, m_stReportTempList);
	DDX_Control(pDX, IDC_BTN_IMAGE_PRINT, m_btnImagePrint);
	//DDX_Control(pDX, IDC_BTN_REPORT_PRINT, m_btnReportPrint);
	//DDX_Control(pDX, IDC_CK_PRINT_AFTER_REPORT, m_ckPrintAfterReport);
	//DDX_Control(pDX, IDC_CK_PRINT_ANNOT, m_ckPrintAnnot);
	DDX_Control(pDX, IDC_CK_PRINT_IMAGE_INFO, m_ckPrintImageInfo);
	DDX_Control(pDX, IDC_IMAGE_TEMP_LIST, m_lcImageTempList);
	//DDX_Control(pDX, IDC_REPORT_TEMP_LIST, m_lcReportTempList);
	DDX_Control(pDX, IDC_CB_PRINT_IMAGE_LAYOUT, m_cbPrintImageLayout);
	DDX_Control(pDX, IDC_CK_IN_EXAM, m_ckInExam);
	DDX_Radio(pDX, IDC_RADIO_ALL_IMAGE, m_nDefaultPrintImage);
	//DDX_Control(pDX, IDC_BTN_PFLIP, m_btnFlip);
	//DDX_Control(pDX, IDC_BTN_PINVERSE, m_btnInverse);
	//DDX_Control(pDX, IDC_BTN_PPAN, m_btnPan);
	//DDX_Control(pDX, IDC_BTN_PR90, m_btnRotate90);
	//DDX_Control(pDX, IDC_BTN_PR90MINUS, m_btnRotateMinus90);
	//DDX_Control(pDX, IDC_BTN_PREVERSE, m_btnReverse);
	//DDX_Control(pDX, IDC_BTN_PWL, m_btnWidthLevel);
	//DDX_Control(pDX, IDC_BTN_PZOOM, m_btnZoom);
	DDX_Radio(pDX, IDC_RADIO_PRINT_ALL, m_nPrintRange);
	DDX_Control(pDX, IDC_EDIT_PRINT_START, m_editStartPage);
	DDX_Control(pDX, IDC_EDIT_PRINT_END, m_editEndPage);
	//DDX_Control(pDX, IDC_ST_IMAGE_MANIPULATION, m_stImageManipulation);
	DDX_Control(pDX, IDC_BTN_DICOM_PRINT, m_btnDICOMPrint);
}


BEGIN_MESSAGE_MAP(CPrintBarDlg, CDialogEx)
	//ON_BN_CLICKED(IDC_BTN_REPORT_PRINT, &CPrintBarDlg::OnBnClickedBtnReportPrint)
	ON_BN_CLICKED(IDC_BTN_IMAGE_PRINT, &CPrintBarDlg::OnBnClickedBtnImagePrint)
	//ON_BN_CLICKED(IDC_CK_PRINT_AFTER_REPORT, &CPrintBarDlg::OnCkPrintAfterReport)
	ON_BN_CLICKED(IDC_CK_PRINT_IMAGE_INFO, &CPrintBarDlg::OnCkPrintImageInfo)
	//ON_BN_CLICKED(IDC_CK_PRINT_ANNOT, &CPrintBarDlg::OnCkPrintAnnot)
	ON_BN_CLICKED(IDC_CK_IN_EXAM, &CPrintBarDlg::OnCkInExam)
	ON_CBN_DROPDOWN(IDC_CB_PRINT_IMAGE_LAYOUT, &CPrintBarDlg::OnCbLayoutSelect)
	ON_CBN_SETFOCUS(IDC_CB_PRINT_IMAGE_LAYOUT, &CPrintBarDlg::OnCbLayoutSelect)
	ON_MESSAGE(WM_FREE_LAYOUT_SELECTED, &CPrintBarDlg::OnFreeLayoutSelected)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO_ALL_IMAGE, IDC_RADIO_SELECTED_IMAGE, &CPrintBarDlg::OnRadioInclImage)
	ON_CONTROL_RANGE(BN_CLICKED, IDC_RADIO_PRINT_ALL, IDC_RADIO_PRINT_SEL, &CPrintBarDlg::OnRadioPrintRange)
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSELEAVE()
	ON_WM_MOUSEHOVER()
	//ON_BN_CLICKED(IDC_BTN_PZOOM, &CPrintBarDlg::OnBtnPrintZoom)
	//ON_BN_CLICKED(IDC_BTN_PPAN, &CPrintBarDlg::OnBtnPrintPan)
	//ON_BN_CLICKED(IDC_BTN_PREVERSE, &CPrintBarDlg::OnBtnPrintReverse)
	//ON_BN_CLICKED(IDC_BTN_PFLIP, &CPrintBarDlg::OnBtnPrintFlip)
	//ON_BN_CLICKED(IDC_BTN_PINVERSE, &CPrintBarDlg::OnBtnPrintInverse)
	//ON_BN_CLICKED(IDC_BTN_PR90, &CPrintBarDlg::OnBtnPrintRotate90)
	//ON_BN_CLICKED(IDC_BTN_PR90MINUS, &CPrintBarDlg::OnBtnPrintRotateMinus90)
	//ON_BN_CLICKED(IDC_BTN_PWL, &CPrintBarDlg::OnBtnPrintWidthLevel)
//	ON_EN_CHANGE(IDC_EDIT_PRINT_START, &CPrintBarDlg::OnEnChangeEditPrintStart)
//	ON_EN_CHANGE(IDC_EDIT_PRINT_END, &CPrintBarDlg::OnEnChangeEditPrintEnd)
ON_BN_CLICKED(IDC_BTN_CLOSE_PRINT, &CPrintBarDlg::OnBnClickedBtnClosePrint)
ON_BN_CLICKED(IDC_BTN_DICOM_PRINT, &CPrintBarDlg::OnBtnDicomPrint)
//ON_BN_CLICKED(IDC_BTN_TEMPLATE_MANAGER, &CPrintBarDlg::OnBtnTemplateManager)
ON_WM_CTLCOLOR()
ON_WM_PAINT()
END_MESSAGE_MAP()


// CPrintBarDlg message handlers


//void CPrintBarDlg::OnBnClickedBtnReportPrint()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//
//	//if (pBox->m_pUserProfile->m_pProductLicense->CheckAvailableFunc(FCT_EXP_REPORT) == FALSE)
//	//{
//	//	return;
//	//}
//	CPrintDialog dlg(TRUE);
//	dlg.DoModal();
//	DEVMODE *pDevMode = (DEVMODE *)::GlobalLock(dlg.m_pd.hDevMode);
//	if (pDevMode) 	{
//		// Setup priting direction.
//		//pDevMode->dmOrientation = DMORIENT_LANDSCAPE;		// print 3 copies
//		//pDevMode->dmCopies = 3;		
//		::GlobalUnlock(dlg.m_pd.hDevMode);
//	}
//	CDC dc;
//
//	HDC printDC = dlg.CreatePrinterDC();
//	int nHorz = ::GetDeviceCaps(printDC, HORZSIZE);
//	int nVert = ::GetDeviceCaps(printDC, VERTSIZE);
//
//	int nPaperType = m_pPrintWnd->m_nType + 1;
//
//	CPaper paper;
//
//	int nWidth = paper.GetPaperSize(nPaperType).cx / 10;
//	int nHeight = paper.GetPaperSize(nPaperType).cy / 10;
//
//	int nMarginX = nWidth - nHorz;
//	int nMarginY = nHeight - nVert;
//
//	if (nMarginX % 2 == 1) nMarginX += 1;
//	if (nMarginY % 2 == 1) nMarginY += 1;
//
//	nMarginX *= 10 / 2; // because of both side
//	nMarginY *= 10 / 2;
//
//	CSize szDiff(0, 0);
////	szDiff.cx = m_DlgBar.GetMargin() - nMarginX;
////	szDiff.cy = m_DlgBar.GetMargin() - nMarginY;
//	szDiff.cx = 100 - nMarginX;
//	szDiff.cy = 100 - nMarginY;
//
//	//Createfont
//	if (dc.Attach(printDC))	{
//
//		DOCINFO di;
//		memset(&di, 0x00, sizeof(DOCINFO));
//		di.cbSize = sizeof(DOCINFO);
//		di.lpszDocName = L"UniView Paper Print";		// 프린트 잡을 하나 연다.		
//		dc.StartDoc(&di);
//
//		m_pPrintWnd->Print(&dc, szDiff);
//
//		dc.EndDoc();
//		dc.DeleteDC();
//	}
//
//	//m_btnZoom.ShowWindow(SW_HIDE);
//	//m_btnPan.ShowWindow(SW_HIDE);
//	//m_btnReverse.ShowWindow(SW_HIDE);
//	//m_btnFlip.ShowWindow(SW_HIDE);
//	//m_btnInverse.ShowWindow(SW_HIDE);;
//	//m_btnRotate90.ShowWindow(SW_HIDE);
//	//m_btnRotateMinus90.ShowWindow(SW_HIDE);
//	//m_btnWidthLevel.ShowWindow(SW_HIDE);
//	m_stImageManipulation.ShowWindow(SW_HIDE);
//}


void CPrintBarDlg::OnBnClickedBtnImagePrint()
{
	// TODO: Add your control notification handler code here
	CPrintDialog dlg(TRUE);
	dlg.DoModal();
	DEVMODE *pDevMode = (DEVMODE *)::GlobalLock(dlg.m_pd.hDevMode);
	if (pDevMode) 	{
		// Setup priting direction.
		//pDevMode->dmOrientation = DMORIENT_LANDSCAPE;		// print 3 copies
		//pDevMode->dmCopies = 3;		
		::GlobalUnlock(dlg.m_pd.hDevMode);
	}
	CDC dc;

	HDC printDC = dlg.CreatePrinterDC();
	int nHorz = ::GetDeviceCaps(printDC, HORZSIZE);
	int nVert = ::GetDeviceCaps(printDC, VERTSIZE);

	int nPaperType = m_pPrintWnd->m_nType + 1;

	CPaper paper;

	int nWidth = paper.GetPaperSize(nPaperType).cx / 10;
	int nHeight = paper.GetPaperSize(nPaperType).cy / 10;

	int nMarginX = nWidth - nHorz;
	int nMarginY = nHeight - nVert;

	if (nMarginX % 2 == 1) nMarginX += 1;
	if (nMarginY % 2 == 1) nMarginY += 1;

	nMarginX *= 10 / 2; // because of both side
	nMarginY *= 10 / 2;

	CSize szDiff(0, 0);
	//	szDiff.cx = m_DlgBar.GetMargin() - nMarginX;
	//	szDiff.cy = m_DlgBar.GetMargin() - nMarginY;
	szDiff.cx = 100 - nMarginX;
	szDiff.cy = 100 - nMarginY;

	SetEnChangeEditPrintStart();
	SetEnChangeEditPrintEnd();

	//Createfont
	if (dc.Attach(printDC))	{

		DOCINFO di;
		memset(&di, 0x00, sizeof(DOCINFO));
		di.cbSize = sizeof(DOCINFO);
		di.lpszDocName = L"UniView Paper Print";		// 프린트 잡을 하나 연다.		
		dc.StartDoc(&di);

		m_pPrintWnd->PrintImage(&dc, szDiff);

		dc.EndDoc();
		dc.DeleteDC();
	}
}


//void CPrintBarDlg::OnCkPrintAfterReport()
//{
//	// TODO: Add your control notification handler code here
//	//CUniDataBox* pBox = NULL;
//	//pBox = CUniDataBox::GetInstance();
//	//if (m_ckPrintAfterReport.GetCheck() == BST_CHECKED)
//	//{
//	//	pBox->m_pUserProfile->m_bPrintAfterReport = TRUE;
//	//}
//	//else
//	//{
//	//	pBox->m_pUserProfile->m_bPrintAfterReport = FALSE;
//	//}
//}


void CPrintBarDlg::OnCkPrintImageInfo()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (m_ckPrintImageInfo.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_bInclImageInfo = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_bInclImageInfo = FALSE;
	}
	m_pPrintWnd->m_pPreview->InvalidateImages(FALSE);
}
BOOL CPrintBarDlg::CreateEx(CWnd* pParentWnd, CWnd* pPrintWnd)
{
	if (pParentWnd == NULL || pPrintWnd == NULL)
	{
		return FALSE;
	}
	m_pPrintWnd = (CPrintWnd*) pPrintWnd;
	this->Create(IDD_PRINT_DIALOGBAR_DLG, pParentWnd);
	return TRUE;
}

//void CPrintBarDlg::OnCkPrintAnnot()
//{
//	// TODO: Add your control notification handler code here
//	//CUniDataBox* pBox = NULL;
//	//pBox = CUniDataBox::GetInstance();
//	//if (m_ckPrintAnnot.GetCheck() == BST_CHECKED)
//	//{
//	//	pBox->m_pUserProfile->m_bInclAnnot = TRUE;
//	//}
//	//else
//	//{
//	//	pBox->m_pUserProfile->m_bInclAnnot = FALSE;
//	//}
//	//m_pPrintWnd->m_pPreview->InvalidateImages(FALSE);
//}


BOOL CPrintBarDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CString strLoadXml;

	// get xml folder
	m_strReportTempDirectory = pBox->m_pUserProfile->m_strPrintTemplateLoc;
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, m_strReportTempDirectory);
	m_strImageTempDirectory = pBox->m_pUserProfile->m_strPrintImageTemplateLoc;
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, m_strImageTempDirectory);
	m_strReportTempDirectory.TrimRight(L"\\");
	m_strImageTempDirectory.TrimRight(L"\\");
	// read xml file
	ScanDirectory(m_strReportTempDirectory, &m_arrReportTemplate, L"xml");
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, m_strReportTempDirectory);
	ScanDirectory(m_strImageTempDirectory, &m_arrImageTemplate, L"xml");
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, m_strImageTempDirectory);

	// update list control

	//m_lcReportTempList.InsertColumn(0, _T("Template Name"), LVCFMT_LEFT, 300);
	//m_listProcedure.SetBkColor(BK_COLOR);
	//m_listProcedure.SetTextColor(TEXT_COLOR_WHITE);
	//m_listProcedure.SetTextBkCoAlor(BK_COLOR);
	//m_lcReportTempList.SetExtendedStyle(m_lcReportTempList.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);
	//m_listProcedure.SetTextFont(strFont, nSize, bBold);

	//int nReportTemplate = m_arrReportTemplate.GetCount();
	//for (int i = 0; i < nReportTemplate; i++)
	//{
	//	// Insert the first item
	//	LVITEM lvi;
	//	CString strItem;
	//	//lvi.mask = LVIF_IMAGE | LVIF_TEXT;
	//	lvi.mask = LVIF_TEXT;
	//	strItem = m_arrReportTemplate.GetAt(i);
	//	strItem = strItem.Right(strItem.GetLength() - strItem.ReverseFind('\\') - 1);
	//	lvi.iItem = i;
	//	lvi.iSubItem = 0;
	//	lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
	//	//lvi.iImage = i % 8;		// There are 8 images in the image list
	//	m_lcReportTempList.InsertItem(&lvi);
	//}

	LVITEM tempItem;
	tempItem.mask = LVIF_STATE;
	tempItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED | LVIS_ACTIVATING;
	tempItem.state = LVIS_SELECTED | LVIS_FOCUSED | LVIS_ACTIVATING;

	//// Set Selection of Default file
	//int nPrintDefault = _tstoi(pBox->m_pUserProfile->m_strPrintDefaultNo);

	//if (nPrintDefault >= 0)
	//{
	//	m_lcImageTempList.SetItemState(nPrintDefault, &tempItem);
	//	// load default xml to display.
	//	m_strLoadXml = m_arrReportTemplate.GetAt(nPrintDefault);
	//}//


	m_lcImageTempList.InsertColumn(0, _T("Template Name"), LVCFMT_LEFT, 300);
	//m_listProcedure.SetBkColor(BK_COLOR);
	//m_listProcedure.SetTextColor(TEXT_COLOR_WHITE);
	//m_listProcedure.SetTextBkCoAlor(BK_COLOR);
	m_lcImageTempList.SetExtendedStyle(m_lcImageTempList.GetExtendedStyle() | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);
	//m_listProcedure.SetTextFont(strFont, nSize, bBold);

	int nImageTemplate = m_arrImageTemplate.GetCount();
	for (int i = 0; i < nImageTemplate; i++)
	{
		// Insert the first item
		LVITEM lvi;
		CString strItem;
		//lvi.mask = LVIF_IMAGE | LVIF_TEXT;
		lvi.mask = LVIF_TEXT;
		strItem = m_arrImageTemplate.GetAt(i);

		strItem = strItem.Right(strItem.GetLength() - strItem.ReverseFind('\\') - 1);
		lvi.iItem = i;
		lvi.iSubItem = 0;
		lvi.pszText = (LPTSTR)(LPCTSTR)(strItem);
		//lvi.iImage = i % 8;		// There are 8 images in the image list
		m_lcImageTempList.InsertItem(&lvi);
	}

	// Set Selection of Default file
	int nPrintImageDefault = _tstoi(pBox->m_pUserProfile->m_strPrintImagetDefaultNo);
	if (nPrintImageDefault >= 0)
	{
		m_lcImageTempList.SetItemState(nPrintImageDefault, &tempItem);
	}//
	m_lcImageTempList.UpdateData(FALSE);

	m_nDefaultPrintImage = pBox->m_pUserProfile->m_nDefaultImagePrint;
	if (nPrintImageDefault >= 0)
	{
		m_lcImageTempList.SetItemState(nPrintImageDefault, &tempItem);
		// load default xml to display.
		m_strLoadXml = m_arrImageTemplate.GetAt(nPrintImageDefault);
	}//
	//if (pBox->m_pUserProfile->m_bPrintAfterReport)
	//{
	//	m_ckPrintAfterReport.SetCheck(BST_CHECKED);
	//}
	if (pBox->m_pUserProfile->m_bInclImageInfo)
	{
		m_ckPrintImageInfo.SetCheck(BST_CHECKED);
	}
	//if (pBox->m_pUserProfile->m_bInclAnnot)
	//{
	//	m_ckPrintAnnot.SetCheck(BST_CHECKED);
	//}
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"4-11");
	m_cbPrintImageLayout.AddString(L"1X1");
	m_cbPrintImageLayout.SetCurSel(0);

	CRect rtComboLayout;
	GetDlgItem(IDC_CB_PRINT_IMAGE_LAYOUT)->GetWindowRect(&rtComboLayout);
	ScreenToClient(&rtComboLayout);
	rtComboLayout.left = rtComboLayout.right - 180;
	rtComboLayout.top = rtComboLayout.bottom;
	rtComboLayout.bottom = rtComboLayout.top + 180;
	m_rtFreeLayoutWnd = rtComboLayout;
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"4-12");
	pBox->m_pUserProfile->GetPrintImageLayout(&m_nRow, &m_nCol);
	SetLayout(m_nRow, m_nCol);

	if (pBox->m_pUserProfile->m_bInExam == FALSE)
	{
		m_ckInExam.SetCheck(FALSE);
	}
	else
		m_ckInExam.SetCheck(TRUE);


	//m_ckPrintAfterReport.ShowWindow(SW_HIDE);

	m_nPrintRange = 0;

	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"4-13");
//	m_editStartPage.SetWindowTextW(L"0");
//	m_editStartPage.EnableWindow(FALSE);
	
//	m_editEndPage.SetWindowTextW(L"0");
//	m_editEndPage.EnableWindow(FALSE);

	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(L"0");
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(L"0");
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->EnableWindow(FALSE);
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->EnableWindow(FALSE);
	SetEnChangeEditPrintStart();
	SetEnChangeEditPrintEnd();
	//((CMainFrame*)AfxGetMainWnd())->m_pLogManager->WriteLogEntry(0, L"4-14");
	UpdateData(FALSE);

	//LoadTemplateXML();
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CPrintBarDlg::ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do{
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString str = strPath + _T("\\") + stFindFileBuf.cFileName;
					if (strExtension == _T("*"))
					{
						strPathArray->Add(str);
					}
					else
					{
						if (AccessFile(str)) // available to read.
						{
							CString strFileExtension = str.Right(4);
							if (strFileExtension.Left(1) == _T("."))
							{
								strFileExtension = strFileExtension.Right(3);
								strFileExtension.MakeLower();
								
								CString strExtensionTemp = strExtension;
								strExtensionTemp.MakeLower();

								if (strFileExtension == strExtensionTemp)
								{
									strPathArray->Add(str);
								}
							}
							else
							{
								continue;
							}
						}
					}
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

BOOL CPrintBarDlg::AccessFile(CString strPath) // full path
{
	if (strPath.GetLength())
	{
		HANDLE hFile = NULL;
		hFile = CreateFile(strPath.GetBuffer(0), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return FALSE;
		}
		CloseHandle(hFile);
	}
	return TRUE;
}

void CPrintBarDlg::OnRadioInclImage(UINT nID)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nID)
	{
	case IDC_RADIO_ALL_IMAGE:
		pBox->m_pUserProfile->m_nDefaultImagePrint = 0;
		break;
	//case IDC_RADIO_KEY_IMAGE:
	//	pBox->m_pUserProfile->m_nDefaultImagePrint = 1;
	//	break;
	case IDC_RADIO_SELECTED_IMAGE:
		pBox->m_pUserProfile->m_nDefaultImagePrint = 2;
		break;
	default:
		break;
	}
	if (m_pPrintWnd != NULL)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		m_pPrintWnd->ClosePreview();
		m_pPrintWnd->LoadImageTemplate(m_strSelectedTemplate, m_nRow, m_nCol,
			pBox->m_pUserProfile->m_nDefaultImagePrint,
			pBox->m_pUserProfile->m_bInclImageInfo,
			FALSE);
			//pBox->m_pUserProfile->m_bInclAnnot);
		m_pPrintWnd->SetImagePrintMode(TRUE);
		if (m_pPrintWnd->m_pAnnotPageNo != NULL)
		{
			m_pPrintWnd->m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		}
		m_pPrintWnd->SetPageNo(m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		m_pPrintWnd->Invalidate();
	}

}

void CPrintBarDlg::OnRadioPrintRange(UINT nID)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CString strTemp;
	int nPage = 0;
	switch (nID)
	{
	case IDC_RADIO_PRINT_ALL:
		m_nPrintRange = 0;
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->EnableWindow(FALSE);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->EnableWindow(FALSE);
		break;
	case IDC_RADIO_PRINT_CUR:
		m_nPrintRange = 1;
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->EnableWindow(FALSE);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->EnableWindow(FALSE);
		break;
	case IDC_RADIO_PRINT_SEL:
		m_nPrintRange = 2;
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->EnableWindow(TRUE);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->EnableWindow(TRUE);
	//	strTemp.Format(L"%d", m_pPrintWnd->m_nCurrentPageNo);
	//	m_editStartPage.SetWindowTextW(strTemp);
		//((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strTemp);
	//	strTemp.Format(L"%d", m_pPrintWnd->m_nTotalPageNo);
	//	m_editEndPage.SetWindowTextW(strTemp);
		//((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strTemp);
		break;
	default:
		break;
	}
	SetEnChangeEditPrintStart();
	SetEnChangeEditPrintEnd();
	m_pPrintWnd->m_nPrintRange = m_nPrintRange;
}

BOOL CPrintBarDlg::LoadTemplateXML()
{
	m_pPrintWnd->Load(m_strLoadXml);
	return TRUE;
}

BOOL CPrintBarDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class
	NMHDR* pNMHDR = (NMHDR*)lParam;
	//if (wParam == IDC_REPORT_TEMP_LIST)
	//{
	//	if (pNMHDR->code == NM_CLICK)
	//	{
	//		NMITEMACTIVATE* pNMItemActivate = (NMITEMACTIVATE*)lParam;
	//		if (pNMItemActivate->iItem >= 0)
	//		{
	//			//int nSelected = m_lcReportTempList.GetSelectedColumn();
	//			CString str = m_arrReportTemplate.GetAt(pNMItemActivate->iItem);
	//			if (m_pPrintWnd != NULL)
	//			{

	//				m_pPrintWnd->ClosePreview();

	//				m_pPrintWnd->Load(str);

	//				m_pPrintWnd->SetImagePrintMode(FALSE);

	//				CUniDataBox* pBox = NULL;
	//				pBox = CUniDataBox::GetInstance();
	//				pBox->m_pUserProfile->m_strPrintDefaultNo.Format(L"%d", pNMItemActivate->iItem);

	//				CString strTemp;
	//				strTemp.Format(L"%d", 1);

	//				((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strTemp);

	//				strTemp.Format(L"%d", m_pPrintWnd->m_nTotalPageNo);
	//				((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strTemp);

	//				SetEnChangeEditPrintStart();
	//				SetEnChangeEditPrintEnd();
	//			}
	//		}
	//	}
	//}
	if (wParam == IDC_IMAGE_TEMP_LIST)
	{
		if (pNMHDR->code == NM_CLICK)
		{
			NMITEMACTIVATE* pNMItemActivate = (NMITEMACTIVATE*)lParam;
			if (pNMItemActivate->iItem >= 0)
			{
				CUniDataBox* pBox = NULL;
				pBox = CUniDataBox::GetInstance();

				int nSelected = m_lcImageTempList.GetSelectedColumn();
				m_strSelectedTemplate = m_arrImageTemplate.GetAt(pNMItemActivate->iItem);
				if (m_pPrintWnd != NULL)
				{
					m_pPrintWnd->ClosePreview();
					m_pPrintWnd->LoadImageTemplate(m_strSelectedTemplate, m_nRow, m_nCol,
						pBox->m_pUserProfile->m_nDefaultImagePrint,
						pBox->m_pUserProfile->m_bInclImageInfo,
						FALSE);
						//pBox->m_pUserProfile->m_bInclAnnot);
						m_pPrintWnd->SetImagePrintMode(TRUE);

						CString strTemp;
						strTemp.Format(L"%d", 1);
						((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strTemp);
						strTemp.Format(L"%d", m_pPrintWnd->m_nTotalPageNo);
						((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strTemp);

						SetEnChangeEditPrintStart();
						SetEnChangeEditPrintEnd();
					
						m_pPrintWnd->Invalidate();
				}
				CString strTempNo;
				strTempNo.Format(L"%d", pNMItemActivate->iItem);
				pBox->m_pUserProfile->m_strPrintImagetDefaultNo = strTempNo;
			}
		}
	}
	return CDialog::OnNotify(wParam, lParam, pResult);
}

afx_msg void CPrintBarDlg::OnCbLayoutSelect()
{
	if (m_pFreeLayoutWnd == NULL)
	{
		m_pFreeLayoutWnd = new CFreeLayoutWnd;
		m_pFreeLayoutWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN,  CRect(0, 0, 0, 0), this, 3500, NULL);
		m_pFreeLayoutWnd->ShowWindow(SW_SHOW);
		m_pFreeLayoutWnd->MoveWindow(m_rtFreeLayoutWnd);
		m_pFreeLayoutWnd->SetFocus();
		m_pFreeLayoutWnd->SetCapture();
	}
	else
	{
		m_pFreeLayoutWnd->DestroyWindow();
		m_pFreeLayoutWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), this, 3500, NULL);
		m_pFreeLayoutWnd->ShowWindow(SW_SHOW);
		m_pFreeLayoutWnd->MoveWindow(m_rtFreeLayoutWnd);
		m_pFreeLayoutWnd->SetFocus();
		m_pFreeLayoutWnd->SetCapture();
	}
}

void CPrintBarDlg::SetLayout(int nRow, int nCol)
{
	CString strLayout;
	m_nRow = nRow;
	m_nCol = nCol;
	strLayout.Format(L"%dX%d", nRow, nCol);
	m_cbPrintImageLayout.DeleteString(0);
	m_cbPrintImageLayout.AddString(strLayout);
	m_cbPrintImageLayout.SetCurSel(0);
	
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->m_pUserProfile->SetPrintImageLayout(m_nRow, m_nCol);
}

LRESULT CPrintBarDlg::OnFreeLayoutSelected(WPARAM wParam, LPARAM lParam)
{
	SetLayout(wParam, lParam);
	if (m_pPrintWnd != NULL)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		m_pPrintWnd->ClosePreview();
		m_pPrintWnd->LoadImageTemplate(m_strSelectedTemplate, m_nRow, m_nCol,
			pBox->m_pUserProfile->m_nDefaultImagePrint,
			pBox->m_pUserProfile->m_bInclImageInfo,
			FALSE);
			//pBox->m_pUserProfile->m_bInclAnnot);
		m_pPrintWnd->SetImagePrintMode(TRUE);

		if (m_pPrintWnd->m_pAnnotPageNo != NULL)
		{
			m_pPrintWnd->m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		}
		m_pPrintWnd->SetPageNo(m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		m_pPrintWnd->Invalidate();
	}
	return 0;
}

void CPrintBarDlg::OnCkInExam()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_ckInExam.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_bInExam = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_bInExam = FALSE;
	}
	if (m_pPrintWnd != NULL)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		m_pPrintWnd->ClosePreview();
		m_pPrintWnd->LoadImageTemplate(m_strSelectedTemplate, m_nRow, m_nCol,
			pBox->m_pUserProfile->m_nDefaultImagePrint,
			pBox->m_pUserProfile->m_bInclImageInfo,
			FALSE);
			//pBox->m_pUserProfile->m_bInclAnnot);
		m_pPrintWnd->SetImagePrintMode(TRUE);
		if (m_pPrintWnd->m_pAnnotPageNo != NULL)
		{
			m_pPrintWnd->m_pAnnotPageNo->m_strStaticText.Format(L"%d / %d", m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		}
		m_pPrintWnd->SetPageNo(m_pPrintWnd->m_nCurrentPageNo, m_pPrintWnd->m_nTotalPageNo);
		m_pPrintWnd->Invalidate();
	}
}

void CPrintBarDlg::SetImagePrintingType(int nType)
{
	m_nDefaultPrintImage = nType;
	
	CButton* pRadio = NULL;
	/*(CButton*)GetDlgItem(IDC_RADIO_KEY_IMAGE);
	pRadio->SetCheck(BST_UNCHECKED);*/
	pRadio = (CButton*)GetDlgItem(IDC_RADIO_SELECTED_IMAGE);
	pRadio->SetCheck(BST_UNCHECKED);
	pRadio = (CButton*)GetDlgItem(IDC_RADIO_ALL_IMAGE);
	pRadio->SetCheck(BST_UNCHECKED);

	switch (m_nDefaultPrintImage)
	{
	case 0:
		pRadio = (CButton*)GetDlgItem(IDC_RADIO_ALL_IMAGE);
		pRadio->SetCheck(BST_CHECKED);
		break;
	//case 1:
	//	pRadio = (CButton*)GetDlgItem(IDC_RADIO_KEY_IMAGE);
	//	pRadio->SetCheck(BST_CHECKED);
	//	break;
	case 2:
		pRadio = (CButton*)GetDlgItem(IDC_RADIO_SELECTED_IMAGE);
		pRadio->SetCheck(BST_CHECKED);
		break;
	}
}

void CPrintBarDlg::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	if (!m_bMouseIn)
	{
		TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
		Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
		Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
		TrackMouseEvent(&Tme);
	}
	CDialogEx::OnMouseMove(nFlags, point);
}


void CPrintBarDlg::OnMouseLeave()
{
	// TODO: Add your message handler code here and/or call default
	m_bMouseIn = FALSE;
	//this->SendMessage(WM_KEYDOWN, VK_ESCAPE, 0);
	(CMainFrame*)AfxGetMainWnd()->SendMessage(WM_KEYDOWN, VK_ESCAPE, 0);
/*	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(0);
	
	//SetCursor(LoadCursor(NULL, IDC_ARROW));
	SetCursor(pBox->GetOldCursor());
	//SetCursor(NULL);
	ShowCursor(SW_HIDE);
	ShowCursor(SW_SHOW);
	ReleaseCapture();
	*/
	CDialogEx::OnMouseLeave();
}


void CPrintBarDlg::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: Add your message handler code here and/or call default
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	if (!m_bMouseIn)
	{
		m_bMouseIn = TRUE;
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_LEAVE;
		Tme.hwndTrack = this->GetSafeHwnd();
		Tme.dwHoverTime = 10;
		TrackMouseEvent(&Tme);
		Invalidate(FALSE);
	}
	CDialogEx::OnMouseHover(nFlags, point);
}

//
//void CPrintBarDlg::OnBtnPrintZoom()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_ZOOM);
//}
//
//
//void CPrintBarDlg::OnBtnPrintPan()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_PAN);
//}
//
//
//void CPrintBarDlg::OnBtnPrintReverse()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_REVERSE);
//}
//
//
//void CPrintBarDlg::OnBtnPrintFlip()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_FLIP);
//}
//
//
//void CPrintBarDlg::OnBtnPrintInverse()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_INVERSE);
//}
//
//
//void CPrintBarDlg::OnBtnPrintRotate90()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_ROTATE);
//}
//
//
//void CPrintBarDlg::OnBtnPrintRotateMinus90()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_ROTATE_COUNTER);
//}
//
//
//void CPrintBarDlg::OnBtnPrintWidthLevel()
//{
//	// TODO: Add your control notification handler code here
//	CUniDataBox* pBox = NULL;
//	pBox = CUniDataBox::GetInstance();
//	pBox->SetTool(IDT_WIDTH_LEVEL);
//}


BOOL CPrintBarDlg::PreTranslateMessage(MSG* pMsg)
{
	// TODO: Add your specialized code here and/or call the base class
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE)
		{
			CUniDataBox* pBox = NULL;
			pBox = CUniDataBox::GetInstance();
			pBox->SetTool(0);
			ReleaseCapture();
			//SetCursor(LoadCursor(NULL, IDC_ARROW));
			SetCursor(pBox->GetOldCursor());
			//SetCursor(NULL);
			ShowCursor(SW_HIDE);
			ShowCursor(SW_SHOW);

			return TRUE;
		}
		if (pMsg->wParam == VK_RETURN)
		{
			return TRUE;
		}
		if (pMsg->wParam == VK_DELETE)
		{
			;
		}
	}
	return CDialogEx::PreTranslateMessage(pMsg);
}

/*
void CPrintBarDlg::OnEnChangeEditPrintStart()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here

	CString strStart, strEnd;

	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->GetWindowTextW(strStart);

	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->GetWindowTextW(strEnd);

	m_nStartPage = _tstoi(strStart);
	m_nEndPage = _tstoi(strEnd);
	BOOL bReset = FALSE;

	// 1. start & end should be greater than 1
	if (m_nStartPage < 1)
	{
		m_nStartPage = 1;
		bReset = TRUE;
	}
	if (m_nEndPage < 1)
	{
		m_nEndPage = 1;
		bReset = TRUE;
	}
	
	// 2. start should be lower than end
	if (m_nStartPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nStartPage = m_pPrintWnd->m_nTotalPageNo;
		bReset = TRUE;
	}
	if (m_nEndPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nEndPage = m_pPrintWnd->m_nTotalPageNo;
		bReset = TRUE;
	}
	
	// 3. start & end should be lower than total page no
	if (m_nStartPage > m_nEndPage)
	{
		if (m_nStartPage <= m_pPrintWnd->m_nTotalPageNo)
		{
			m_nEndPage = m_nStartPage;
		}
		bReset = TRUE;
	}

	strStart.Format(L"%d", m_nStartPage);
	strEnd.Format(L"%d", m_nEndPage);

	if (bReset)
	{

		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strStart);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strEnd);
	}

	m_pPrintWnd->m_nStartPage = m_nStartPage;
	m_pPrintWnd->m_nEndPage = m_nEndPage;
}
*/

void CPrintBarDlg::SetEnChangeEditPrintStart()
{
	CString strStart, strEnd;

	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->GetWindowTextW(strStart);

	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->GetWindowTextW(strEnd);

	m_nStartPage = _tstoi(strStart);
	m_nEndPage = _tstoi(strEnd);
	BOOL bReset = FALSE;

	// 1. start & end should be greater than 1
	if (m_nStartPage < 1)
	{
		m_nStartPage = 1;
		bReset = TRUE;
	}
	if (m_nEndPage < 1)
	{
		m_nEndPage = 1;
		bReset = TRUE;
	}

	// 2. start should be lower than end
	if (m_nStartPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nStartPage = m_pPrintWnd->m_nTotalPageNo;
		bReset = TRUE;
	}
	if (m_nEndPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nEndPage = m_pPrintWnd->m_nTotalPageNo;
		bReset = TRUE;
	}

	// 3. start & end should be lower than total page no
	if (m_nStartPage > m_nEndPage)
	{
		if (m_nStartPage <= m_pPrintWnd->m_nTotalPageNo)
		{
			m_nEndPage = m_nStartPage;
		}
		bReset = TRUE;
	}

	strStart.Format(L"%d", m_nStartPage);
	strEnd.Format(L"%d", m_nEndPage);

	if (bReset)
	{

		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strStart);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strEnd);
	}

	m_pPrintWnd->m_nStartPage = m_nStartPage;
	m_pPrintWnd->m_nEndPage = m_nEndPage;
}

/*
void CPrintBarDlg::OnEnChangeEditPrintEnd()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialogEx::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	CString strStart, strEnd;
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->GetWindowTextW(strStart);
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->GetWindowTextW(strEnd);
	
	BOOL bReset = FALSE;

	m_nStartPage = _tstoi(strStart);
	m_nEndPage = _tstoi(strEnd);

	// 1. start & end should be greater than 1
	if (m_nStartPage < 1)
	{
		m_nStartPage = 1;
	}
	if (m_nEndPage < 1)
	{
		m_nEndPage = 1;
	}

	// 2. start should be lower than end
	if (m_nStartPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nStartPage = m_pPrintWnd->m_nTotalPageNo;
	}
	if (m_nEndPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nEndPage = m_pPrintWnd->m_nTotalPageNo;
	}

	// 3. start & end should be lower than total page no
	if (m_nStartPage > m_nEndPage)
	{
		m_nStartPage = m_nEndPage;
	}

	strStart.Format(L"%d", m_nStartPage);
	strEnd.Format(L"%d", m_nEndPage);

	if (bReset)
	{
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strStart);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strEnd);
	}
	m_pPrintWnd->m_nStartPage = m_nStartPage;
	m_pPrintWnd->m_nEndPage = m_nEndPage;
}
*/
void CPrintBarDlg::SetEnChangeEditPrintEnd()
{
	CString strStart, strEnd;
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->GetWindowTextW(strStart);
	((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->GetWindowTextW(strEnd);

	BOOL bReset = FALSE;

	m_nStartPage = _tstoi(strStart);
	m_nEndPage = _tstoi(strEnd);

	// 1. start & end should be greater than 1
	if (m_nStartPage < 1)
	{
		m_nStartPage = 1;
	}
	if (m_nEndPage < 1)
	{
		m_nEndPage = 1;
	}

	// 2. start should be lower than end
	if (m_nStartPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nStartPage = m_pPrintWnd->m_nTotalPageNo;
	}
	if (m_nEndPage > m_pPrintWnd->m_nTotalPageNo)
	{
		m_nEndPage = m_pPrintWnd->m_nTotalPageNo;
	}

	// 3. start & end should be lower than total page no
	if (m_nStartPage > m_nEndPage)
	{
		m_nStartPage = m_nEndPage;
	}

	strStart.Format(L"%d", m_nStartPage);
	strEnd.Format(L"%d", m_nEndPage);

	if (bReset)
	{
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strStart);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strEnd);
	}
	m_pPrintWnd->m_nStartPage = m_nStartPage;
	m_pPrintWnd->m_nEndPage = m_nEndPage;
}

void CPrintBarDlg::OnBnClickedBtnClosePrint()
{
	// TODO: Add your control notification handler code here
	//GetParent()->SendMessage(WM_CLOSE, 0, 0);
	//((CPrintFrame*)GetParent())->Close();
	if (m_pPrintFrame != NULL)
	{
		m_pPrintFrame->Close();
	}
}


void CPrintBarDlg::OnBtnDicomPrint()
{
	// TODO: Add your control notification handler code here
	SetCursor(LoadCursor(NULL, IDC_WAIT));
	m_pPrintWnd->DICOMPrintImage();
	SetCursor(LoadCursor(NULL, IDC_ARROW));
	CDicomPrintDlg dlg(this);
	dlg.SetLayout(m_nRow, m_nCol);
	dlg.DoModal();
}


//void CPrintBarDlg::OnBtnTemplateManager()
//{
//	// TODO: Add your control notification handler code here
//	//CPhoenixApp* pApp = NULL;
//	//pApp = ((CPhoenixApp*)AfxGetApp());
//
//	//CString strArg, strAppDirectory;
//	//CStringA strArgA;
//
//	//strAppDirectory = pApp->GetCurrentDirectory();
//	//strArg.Format(L"%sPrintTemplateManager.exe duawlsgml ghkdrywns ghkdrygus", strAppDirectory);
//
//	//strArgA = strArg;
//	////Run
//	//WinExec(strArgA, SW_SHOW);
//}

void CPrintBarDlg::DisplaySelectedImage()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nSelected = m_lcImageTempList.GetSelectedColumn();
	m_strSelectedTemplate = m_arrImageTemplate.GetAt(nSelected);
	if (m_pPrintWnd != NULL)
	{
		m_pPrintWnd->ClosePreview();
		m_pPrintWnd->LoadImageTemplate(m_strSelectedTemplate, m_nRow, m_nCol,
			pBox->m_pUserProfile->m_nDefaultImagePrint,
			pBox->m_pUserProfile->m_bInclImageInfo,
			FALSE);
		//pBox->m_pUserProfile->m_bInclAnnot);
		m_pPrintWnd->SetImagePrintMode(TRUE);

		CString strTemp;
		strTemp.Format(L"%d", 1);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_START))->SetWindowTextW(strTemp);
		strTemp.Format(L"%d", m_pPrintWnd->m_nTotalPageNo);
		((CEdit*)GetDlgItem(IDC_EDIT_PRINT_END))->SetWindowTextW(strTemp);

		SetEnChangeEditPrintStart();
		SetEnChangeEditPrintEnd();

		m_pPrintWnd->Invalidate();
	}
	CString strTempNo;
	strTempNo.Format(L"%d", nSelected);
	pBox->m_pUserProfile->m_strPrintImagetDefaultNo = strTempNo;

}

HBRUSH CPrintBarDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
		case CTLCOLOR_BTN:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			//CRect rt;
			//GetClientRect(rt);

			//CBrush brush, *poldbrush = NULL, brushTitle;

			//brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
			//poldbrush = pDC->SelectObject(&brush);

			//pDC->Rectangle(&rt);
			//pDC->SelectObject(poldbrush);

			return  (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CPrintBarDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	pen.CreatePen(PS_SOLID, 4, DEFAULT_BK_COL_LIGHT);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	dc.Rectangle(&rt);

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}
