// NewPatientView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "NewPatientView.h"
#include "NewPatientFrame.h"
#include "definition.h"
#include "UniFBManager.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "DisplayRecord.h"
#include <stdlib.h>
#include "Patient.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "MasterWnd.h"
#include "MainFrm.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "ProcessWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "CaptureStatusWnd.h"
#include "WorklistFrame.h"
#include "CaptureImageProcessView.h"
#include "AddProcDlg.h"
#include <ATLComTime.h>
#include "AssignImageProcessingDlg.h"

// CNewPatientView

IMPLEMENT_DYNCREATE(CNewPatientView, CFormView)

CNewPatientView::CNewPatientView()
	: CFormView(IDD_NEWPATIENT_VIEW)
{
	m_pNewPatientFrame = NULL;
	m_bInitialized = FALSE;
	m_nSelectedIndexSPC = 0;
	m_nSelectedIndexPC = 0;
	m_nSelectedIndexBP = 0;
	m_nSelectedIndexPS = 0;
	m_nSelectedIndexSBP = 0;
	m_nSelectedList = 0;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;
	m_bUseStudyDescAsBodyPart = FALSE;
}

CNewPatientView::~CNewPatientView()
{
	m_FontList.DeleteObject();
	m_FontButton.DeleteObject();
	m_vRectPatInfoTitle.clear();
	m_vRectPatInfoInput.clear();
	m_vRectBtn.clear();
	m_vRectBtnPC.clear();
	m_vRectGen.clear(); 
}

void CNewPatientView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ST_PI_NP, m_stPatientInformation);
	DDX_Control(pDX, IDC_ST_SPC_NP, m_stScheduledProcedureCode);
	DDX_Control(pDX, IDC_ST_PS_NP, m_stProcedureStep);
	DDX_Control(pDX, IDC_ST_PID_NP, m_stPatientID);
	DDX_Control(pDX, IDC_ST_PNAME_NP, m_stPatientName);
	DDX_Control(pDX, IDC_ST_BDATE_NP, m_stBDate);
	DDX_Control(pDX, IDC_ST_ACN_NP, m_stACN);
	DDX_Control(pDX, IDC_ST_SEX_NP, m_stSex);
	DDX_Control(pDX, IDC_ST_AGE_NP, m_stAge);
	DDX_Control(pDX, IDC_ST_RPHY_NP, m_stRefPhys);
	DDX_Control(pDX, IDC_ST_SDESC_NP, m_stSDesc);
	DDX_Control(pDX, IDC_ED_ACN_NP, m_edACN);
	DDX_Control(pDX, IDC_ED_AGE_NP, m_edAge);
	DDX_Control(pDX, IDC_ED_BDATE_NP, m_edBDate);
	DDX_Control(pDX, IDC_ED_PID_NP, m_edPID);
	DDX_Control(pDX, IDC_ED_PNAME_NP, m_edPName);
	DDX_Control(pDX, IDC_ED_RPHY_NP, m_edRPhy);
	DDX_Control(pDX, IDC_ED_SDESC_NP, m_edSDesc);
	DDX_Control(pDX, IDC_ED_SEARCH_SPC_NP, m_edSearchSPC);
	DDX_Control(pDX, IDC_ED_SEX_NP, m_edSex);
	DDX_Control(pDX, IDC_LC_BP_NP, m_lcBodyPart);
	DDX_Control(pDX, IDC_LC_PROC_NP, m_lcProcedure);
	DDX_Control(pDX, IDC_LC_PROCST_NP, m_lcProcedureSteps);
	DDX_Control(pDX, IDC_LC_PROJ_NP, m_lcSubBodyPart);
	DDX_Control(pDX, IDC_LC_SPC_NP, m_lcScheduledProcCode);
	DDX_Control(pDX, IDC_BTN_SEARCH_SPC_NP, m_btnSearchSPC);
	DDX_Control(pDX, IDC_BTN_ADD_SPC_NP, m_btnAddProcSPC);
	DDX_Control(pDX, IDC_BTN_DEL_SPC_NP, m_btnDelSCP);
	DDX_Control(pDX, IDC_CB_SEARCH_SPC_NP, m_cbSearchSPC);
	DDX_Control(pDX, IDC_BTN_ADD_PC_NP, m_btnAddProcPS);
	DDX_Control(pDX, IDC_BTN_DEL_PC_NP, m_btnDelPS);
	DDX_Control(pDX, IDC_BTN_GEN_ACN_NP, m_btnGenACN);
	DDX_Control(pDX, IDC_BTN_GEN_AGE_NP, m_btnGenAge);
	DDX_Control(pDX, IDC_BTN_GEN_BDATE_NP, m_btnGenBDate);
	DDX_Control(pDX, IDC_BTN_GEN_PID_NP, m_btnGenPID);
	DDX_Control(pDX, IDC_BTN_GEN_PNAME_NP, m_btnGenPName);
	DDX_Control(pDX, IDC_BTN_GEN_SEX_NP, m_btnGenSex);
	DDX_Control(pDX, IDC_BTN_CLEAR_SPC_NP, m_btnClear);
	DDX_Control(pDX, IDC_BTN_ADD_PROC_DLG_SPC_NP, m_btnAddProcDlg);
	DDX_Control(pDX, IDC_BTN_UPDATE_SPC_NP, m_btnUpdateSpc);


	DDX_Control(pDX, IDC_ED_PC_NP, m_edPC);
	DDX_Control(pDX, IDC_BTN_UPDATE_PC_NP, m_btnUpdatePC);
	DDX_Control(pDX, IDC_BTN_CLEAR_PC_NP, m_btnClearPC);
	DDX_Control(pDX, IDC_BTN_ASSIGN_PC_NP, m_btnAssignImageProcessiongPC);
	DDX_Control(pDX, IDC_CB_SELECT_LIST_NP, m_cbSelectList);
}

BEGIN_MESSAGE_MAP(CNewPatientView, CFormView)
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_ERASEBKGND()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_SEARCH_SPC_NP, &CNewPatientView::OnBtnSearch)
	ON_BN_CLICKED(IDC_BTN_CLEAR_SPC_NP, &CNewPatientView::OnClearSpc)
	ON_BN_CLICKED(IDC_BTN_ADD_SPC_NP, &CNewPatientView::OnBtnAddSpc)
	ON_BN_CLICKED(IDC_BTN_DEL_SPC_NP, &CNewPatientView::OnBtnDelSpc)
	ON_NOTIFY(NM_CLICK, IDC_LC_SPC_NP, OnReportItemClickSPC)
	ON_NOTIFY(NM_CLICK, IDC_LC_BP_NP, OnReportItemClickBP)
	ON_NOTIFY(NM_CLICK, IDC_LC_PROC_NP, OnReportItemClickPROC)
	ON_NOTIFY(NM_CLICK, IDC_LC_PROCST_NP, OnReportItemClickPS)
	ON_NOTIFY(NM_CLICK, IDC_LC_PROJ_NP, OnReportItemClickSBP)
	ON_BN_CLICKED(IDC_BTN_UPDATE_SPC_NP, &CNewPatientView::OnBtnUpdateSpc)
	ON_BN_CLICKED(IDC_BTN_ADD_PC_NP, &CNewPatientView::OnBtnAddPC)
	ON_BN_CLICKED(IDC_BTN_DEL_PC_NP, &CNewPatientView::OnBtnDelPC)
	ON_BN_CLICKED(IDC_BTN_UPDATE_PC_NP, &CNewPatientView::OnBtnUpdatePC)
	ON_BN_CLICKED(IDC_BTN_CLEAR_PC_NP, &CNewPatientView::OnBtnClearPC)
	ON_BN_CLICKED(IDC_BTN_ASSIGN_PC_NP, &CNewPatientView::OnBtnAssignImageProcessiongPC)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_LC_SPC_NP, OnReportDropSPC)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_LC_BP_NP, OnReportDropBP)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_LC_PROC_NP, OnReportDropPC)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_LC_PROCST_NP, OnReportDropPS)
	ON_NOTIFY(XTP_NM_REPORT_DROP, IDC_LC_PROJ_NP, OnReportDropSBP)
	ON_NOTIFY(NM_KEYDOWN, IDC_LC_SPC_NP, OnReportKeyDownSPC)
	ON_NOTIFY(NM_KEYDOWN, IDC_LC_BP_NP, OnReportKeyDownBP)
	ON_NOTIFY(NM_KEYDOWN, IDC_LC_PROC_NP, OnReportKeyDownPC)
	ON_NOTIFY(NM_KEYDOWN, IDC_LC_PROCST_NP, OnReportKeyDownPS)
	ON_NOTIFY(NM_KEYDOWN, IDC_LC_PROJ_NP, OnReportKeyDownSBP)
	ON_CBN_SELCHANGE(IDC_CB_SELECT_LIST_NP, &CNewPatientView::OnCbnSelectList)
	ON_BN_CLICKED(IDC_BTN_GEN_ACN_NP, &CNewPatientView::OnBtnGenAcn)
	ON_BN_CLICKED(IDC_BTN_GEN_PID_NP, &CNewPatientView::OnBtnGenPID)
	ON_BN_CLICKED(IDC_BTN_ADD_PROC_DLG_SPC_NP, &CNewPatientView::OnBtnAddProcDlgSpcNp)
END_MESSAGE_MAP()

// CNewPatientView 진단입니다.

#ifdef _DEBUG
void CNewPatientView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CNewPatientView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CNewPatientView 메시지 처리기입니다.


void CNewPatientView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CSize scrollSize(0, 0);
	SetScrollSizes(MM_TEXT, scrollSize);

	m_stPatientInformation.SetText(L"Patient Information");
	m_stPatientInformation.DrawOutline(TRUE);
	m_stScheduledProcedureCode.SetText(L"Scheduled Procedure Code");
	m_stScheduledProcedureCode.DrawOutline(TRUE);
	m_stProcedureStep.SetText(L"Procedure Steps");
	m_stProcedureStep.DrawOutline(TRUE);

	m_stPatientID.SetText(L"Patient ID (*)");
	m_stPatientName.SetText(L"Patient Name (*)");
	m_stBDate.SetText(L"Birthdate(ex:YYYY-MM-DD,*)");
	m_stACN.SetText(L"Accession Number (*)");
	m_stSex.SetText(L"Sex (*, ex: M or F)");
	m_stAge.SetText(L"Age (ex: 10)");
	m_stRefPhys.SetText(L"Referring Physician");
	m_stSDesc.SetText(L"Study Description");

	// UniEdit
	m_edACN;
	m_edAge;
	m_edBDate;
	m_edPID;
	m_edPName;
	m_edRPhy;
	m_edSDesc;
	m_edSearchSPC;
	m_edSex;


	// ListCtrl
	m_lcBodyPart;
	m_lcProcedure;
	m_lcProcedureSteps;
	m_lcSubBodyPart;
	m_lcScheduledProcCode;

	//m_lcScheduledProcCode.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(TRUE);
	m_lcScheduledProcCode.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcScheduledProcCode.AddColumn(new CXTPReportColumn(1, L"Proc Code", 90));
	m_lcScheduledProcCode.AddColumn(new CXTPReportColumn(2, L"Proc Desc", 210));
	//m_lcBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(TRUE);
	m_lcBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcBodyPart.AddColumn(new CXTPReportColumn(1, L"Body Part", 250));
	//m_lcProcedure.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(TRUE);
	m_lcProcedure.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcProcedure.AddColumn(new CXTPReportColumn(1, L"Procedures", 250));
	//m_lcProcedureSteps.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(TRUE);
	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(1, L"Procedure Steps", 250));
	m_lcSubBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	//m_lcSubBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(TRUE);
	m_lcSubBodyPart.AddColumn(new CXTPReportColumn(1, L"Sub-Body Part", 250));
	//m_behavior = xtpReportBehaviorCodejockDefault;


	m_lcScheduledProcCode.AllowSort(TRUE);
	//m_lcScheduledProcCode.AllowEdit(TRUE);
	//m_lcScheduledProcCode.EditOnClick(FALSE);
	//m_lcScheduledProcCode.EditOnDoubleClick(TRUE);
	//m_lcScheduledProcCode.m_bSortedDragDrop = FALSE;
	//m_lcScheduledProcCode.EnableDragDrop(_T("NewPatientView"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	m_lcScheduledProcCode.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcBodyPart.AllowSort(TRUE);
//	m_lcBodyPart.AllowEdit(TRUE);
//	m_lcBodyPart.EditOnClick(FALSE);
//	m_lcBodyPart.EditOnDoubleClick(TRUE);
//	m_lcBodyPart.m_bSortedDragDrop = FALSE;
	//m_lcBodyPart.EnableDragDrop(_T("BodyPart"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	m_lcBodyPart.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcProcedure.AllowSort(TRUE);
//	m_lcProcedure.AllowEdit(TRUE);
//	m_lcProcedure.EditOnClick(FALSE);
//	m_lcProcedure.EditOnDoubleClick(TRUE);
//	m_lcProcedure.m_bSortedDragDrop = FALSE;
	//m_lcProcedure.EnableDragDrop(_T("Procedure"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	m_lcProcedure.GetReportHeader()->AllowColumnSort(TRUE);

//	m_lcProcedureSteps.AllowSort(TRUE);
//	m_lcProcedureSteps.AllowEdit(TRUE);
//	m_lcProcedureSteps.EditOnClick(FALSE);
//	m_lcProcedureSteps.EditOnDoubleClick(TRUE);
	//m_lcProcedureSteps.m_bSortedDragDrop = FALSE;
	m_lcProcedureSteps.EnableDragDrop(_T("Proceduresteps"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
//	m_lcProcedureSteps.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcSubBodyPart.AllowSort(TRUE);
	//	m_lcSubBodyPart.AllowEdit(TRUE);
	//	m_lcSubBodyPart.EditOnClick(FALSE);
	//	m_lcSubBodyPart.EditOnDoubleClick(TRUE);
	//	m_lcSubBodyPart.m_bSortedDragDrop = FALSE;
	// m_lcSubBodyPart.EnableDragDrop(_T("BodyPart"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	m_lcSubBodyPart.GetReportHeader()->AllowColumnSort(TRUE);

	// Button
	m_btnSearchSPC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnClear.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnAddProcSPC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnDelSCP.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnUpdateSpc.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnAddProcDlg.SetTheme(xtpControlThemeVisualStudio2012Dark);
	// Combo
	m_cbSearchSPC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbSelectList.SetTheme(xtpControlThemeVisualStudio2012Dark);
	// Button
	m_btnAddProcPS.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnDelPS.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnClearPC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnUpdatePC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnAssignImageProcessiongPC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnDownPS.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnUpPS.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_btnGenACN.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnGenAge.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnGenBDate.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnGenPID.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnGenPName.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnGenSex.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_FontButton.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	
	m_FontList.CreateFont(24, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");

	m_btnSearchSPC.SetFont(&m_FontButton);
	m_btnClear.SetFont(&m_FontButton);
	m_btnAddProcSPC.SetFont(&m_FontButton);
	m_btnDelSCP.SetFont(&m_FontButton);
	m_btnUpdateSpc.SetFont(&m_FontButton);
	m_btnAddProcDlg.SetFont(&m_FontButton);

	m_btnAddProcPS.SetFont(&m_FontButton);
	m_btnDelPS.SetFont(&m_FontButton);
	m_btnClearPC.SetFont(&m_FontButton);
	m_btnUpdatePC.SetFont(&m_FontButton);
	m_btnAssignImageProcessiongPC.SetFont(&m_FontButton);

	m_btnGenACN.SetFont(&m_FontButton);
	m_btnGenAge.SetFont(&m_FontButton);
	m_btnGenBDate.SetFont(&m_FontButton);
	m_btnGenPID.SetFont(&m_FontButton);
	m_btnGenPName.SetFont(&m_FontButton);
	m_btnGenSex.SetFont(&m_FontButton);


	m_cbSearchSPC.AddString(L"Proc Code");
	m_cbSearchSPC.AddString(L"Proc Desc");
	m_cbSearchSPC.SetCurSel(0);
	m_edSearchSPC.SetEditType(1);
	m_edSearchSPC.SetType(3);
	m_edPC.SetEditType(1);
	m_edPC.SetType(3);
	m_cbSelectList.AddString(L"Procedure Steps");
	m_cbSelectList.AddString(L"Procedures");
	m_cbSelectList.AddString(L"Sub-Body Part");
	m_cbSelectList.AddString(L"Body Part");
	m_cbSelectList.SetCurSel(0);
	/*
	m_btnGenACN;
	m_btnGenAge;
	m_btnGenBDate;
	m_btnGenPID;
	m_btnGenPName;
	m_btnGenSex;
*/
	m_edACN.SetFont(&m_FontButton);
	m_edAge.SetFont(&m_FontButton);
	m_edBDate.SetFont(&m_FontButton);
	m_edPID.SetFont(&m_FontButton);
	m_edPName.SetFont(&m_FontButton);
	m_edRPhy.SetFont(&m_FontButton);
	m_edSDesc.SetFont(&m_FontButton);
	m_edSearchSPC.SetFont(&m_FontButton);
	m_edSex.SetFont(&m_FontButton);
	m_edPC.SetFont(&m_FontButton);
	// List Setting

	m_FontList.GetLogFont(&m_lFontList);

	m_lcBodyPart.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);;
	m_lcBodyPart.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcBodyPart.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcBodyPart.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcBodyPart.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcBodyPart.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcBodyPart.GetPaintManager()->SetCaptionFont(m_lFontList);

	m_lcProcedure.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_lcProcedure.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcProcedure.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcProcedure.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcProcedure.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcProcedure.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcProcedure.GetPaintManager()->SetCaptionFont(m_lFontList);

	m_lcProcedureSteps.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_lcProcedureSteps.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcProcedureSteps.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcProcedureSteps.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcProcedureSteps.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcProcedureSteps.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcProcedureSteps.GetPaintManager()->SetCaptionFont(m_lFontList);

	m_lcSubBodyPart.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_lcSubBodyPart.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcSubBodyPart.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcSubBodyPart.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcSubBodyPart.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcSubBodyPart.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcSubBodyPart.GetPaintManager()->SetCaptionFont(m_lFontList);

	m_lcScheduledProcCode.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);
	m_lcScheduledProcCode.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcScheduledProcCode.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcScheduledProcCode.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcScheduledProcCode.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcScheduledProcCode.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcScheduledProcCode.GetPaintManager()->SetCaptionFont(m_lFontList);
	m_lcScheduledProcCode.GetPaintManager()->SetDrawGridForEmptySpace(TRUE);

	UpdateData(FALSE);

	enum
	{
		ColumnCount = 1,
		RecordCount = 5,
	};
	// Populate
	m_lcScheduledProcCode.Populate();
	RefreshBP();

	CRect rt;
	m_cbSelectList.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSelectList.MoveWindow(rt);

	m_cbSearchSPC.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSearchSPC.MoveWindow(rt);

	int nSel = m_cbSelectList.GetCurSel();
	if (nSel == 0)
	{
		m_nSelectedList = ps_type::PROCEDURESTEP;
		m_btnAddProcPS.EnableWindow(FALSE);
		m_btnUpdatePC.EnableWindow(TRUE);
		m_edPC.EnableWindow(FALSE);
	}

	m_bInitialized = TRUE;
}
BOOL CNewPatientView::IsThereSameString(vector<CSpc>*  pData, CString strValue)
//BOOL CNewPatientView::IsThereSameString(vector<pair<__int64, CString>>* pData, CString strValue)
{
	BOOL bSame = FALSE;
	if (strValue.GetLength() > 0)
	{
		int nCount = pData->size();
		for (int i = 0; i < nCount; i++)
		{
			CString strContent;
			//strContent = pData->at(i).second;
			strContent = pData->at(i).m_strSPC;
			if (strContent.CompareNoCase(strValue) == 0)
			{
				bSame = TRUE;
				break;
			}
		}
	}
	return bSame;
}

BOOL CNewPatientView::IsThereSameString(vector<pair<__int64, CString>>* pData, CString strValue)
{
	BOOL bSame = FALSE;
	if (strValue.GetLength() > 0)
	{
		int nCount = pData->size();
		for (int i = 0; i < nCount; i++)
		{
			CString strContent;
			strContent = pData->at(i).second;
			if (strContent.CompareNoCase(strValue) == 0)
			{
				bSame = TRUE;
				break;
			}
		}
	}
	return bSame;
}
BOOL CNewPatientView::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	return CFormView::PreTranslateMessage(pMsg);
}


void CNewPatientView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	CRect rt, rtInflate;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	brush.CreateSolidBrush(DEFAULT_BK_COL);
	//brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);

	CPen pen, *poldpen = NULL;
	//CBrush brush, *poldbrush = NULL;
	//brush.CreateSolidBrush(NULL_BRUSH);
	brush.CreateStockObject(NULL_BRUSH);
	pen.CreatePen(PS_SOLID, 1, COLORREF(RGB(200, 200, 200)));
	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);

	for (int i = 0; i < newpatient_view_num; i++)
	//	dc.Rectangle(m_rtInternalSplit[i]);

	for (int i = 0; i < newpatient_info_num; i++)
	{
	//	dc.Rectangle(m_vRectPatInfoTitle[i]);
	//	dc.Rectangle(m_vRectPatInfoInput[i]);
	}
	// 0, 1
	//dc.Rectangle(m_rtSearchCondition);
	//dc.Rectangle(m_rtSearchConditionInput);
	rtInflate = m_rtSearchResult;
	rtInflate.InflateRect(1, 1, 1, 1);
	dc.Rectangle(rtInflate);
	for (int i = 0; i < 5; i++)
	{
		dc.Rectangle(m_vRectBtn[i]);
	}
	// 1, 0 and 1, 1
	rtInflate = m_rtBodyPart;
	rtInflate.InflateRect(1, 1, 1, 1);
	dc.Rectangle(rtInflate);
	//dc.Rectangle(m_rtBodyPart);
	rtInflate = m_rtProcedure;
	rtInflate.InflateRect(1, 1, 1, 1);
	dc.Rectangle(rtInflate);
	//dc.Rectangle(m_rtProcedure);
	rtInflate = m_rtSubBodyPart;
	rtInflate.InflateRect(1, 1, 1, 1);
	dc.Rectangle(rtInflate);
	//dc.Rectangle(m_rtProjection);
	rtInflate = m_rtProcSteps;
	rtInflate.InflateRect(1, 1, 1, 1);
	dc.Rectangle(rtInflate);
	//dc.Rectangle(m_rtProcSteps);
	for (int i = 0; i < 4; i++)
	{
	//	dc.Rectangle(m_vRectBtnPC[i]);
	}
	// group
	for (int i = 0; i < 3; i++)
		dc.Rectangle(m_rtGroup[i]);

	dc.SelectObject(poldpen);
	dc.SelectObject(poldbrush);
	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	SetFocusWnd();
}


void CNewPatientView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CalControlRect();

		MoveControl();
	}
}


BOOL CNewPatientView::OnEraseBkgnd(CDC* pDC)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	return CFormView::OnEraseBkgnd(pDC);
}


HBRUSH CNewPatientView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	if (pWnd->GetDlgCtrlID() == m_edACN.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edAge.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edBDate.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edPID.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edPName.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edRPhy.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edSDesc.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edSearchSPC.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edSex.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	if (pWnd->GetDlgCtrlID() == m_edPC.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL);
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

void CNewPatientView::CalControlRect()
{
	CRect rtClient, rtInit;
	GetClientRect(rtInit);
	rtInit.top += 30;
	rtClient = rtInit;
	int nWidth = 0, nHeight = 0;
	nWidth = rtClient.Width()/2;
	nHeight = rtClient.Height()/2;
	m_rtInternalSplit[0].SetRect(rtClient.left,					rtClient.top,					rtClient.left + nWidth,					rtClient.top+ nHeight);
	m_rtInternalSplit[1].SetRect(rtClient.left + nWidth,	rtClient.top,					rtClient.left + rtClient.Width(),		rtClient.top + nHeight);
	m_rtInternalSplit[2].SetRect(rtClient.left,					rtClient.top + nHeight,	rtClient.left + rtClient.Width(),		rtClient.top + rtClient.Height());
	//m_rtInternalSplit[3].SetRect(rtClient.left + nWidth,	rtClient.top + nHeight,	rtClient.left + rtClient.Width(),		rtClient.top + rtClient.Height());
	// 0, 0
	
	// Group rect and Internal itmes
	for (int i = 0; i < newpatient_view_num; i++)
	{
		CRect rt;
		rt = m_rtInternalSplit[i];
		rt.DeflateRect(gap_group, gap_group, gap_group, gap_group);
		// Group
		m_rtGroup[i] = rt;
		// Internal items
		m_rtInternalSplit[i].DeflateRect(gap_big_rect, gap_big_rect, gap_big_rect, gap_big_rect);
	}
	
	nHeight = m_rtInternalSplit[0].Height() / newpatient_info_num;
	nWidth = m_rtInternalSplit[0].Width() / 2;
	// 0, 0
	m_vRectPatInfoTitle.clear();
	m_vRectPatInfoInput.clear();
	m_vRectGen.clear();
	for (int i = 0; i < newpatient_info_num; i++)
	{
		CRect rt;
		// Title
		rt.SetRect(m_rtInternalSplit[0].left, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth - 10, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
		rt.DeflateRect(deflact, deflact, deflact, deflact);
		m_vRectPatInfoTitle.push_back(rt);
		// Input
		rt.SetRect(m_rtInternalSplit[0].left + nWidth - 10, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth + nWidth - 70, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
		rt.DeflateRect(deflact, deflact, deflact, deflact);
		m_vRectPatInfoInput.push_back(rt);
		// Gen
		if (i < gen_num)
		{
			rt.SetRect(m_rtInternalSplit[0].left + nWidth + nWidth - 70, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth + nWidth, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
			rt.DeflateRect(deflact, deflact, deflact, deflact);
			m_vRectGen.push_back(rt);
		}
	}

	// 0, 1
	// Serch Line
	CRect rt;
	nWidth = m_rtInternalSplit[1].Width() / 3;
	nHeight = m_rtInternalSplit[1].Height() / 8;

	rt.SetRect(m_rtInternalSplit[1].left, m_rtInternalSplit[1].top, m_rtInternalSplit[1].left + nWidth, m_rtInternalSplit[1].top + nHeight);
	rt.DeflateRect(deflact, deflact, deflact, deflact); m_rtSearchCondition = rt;

	rt.SetRect(m_rtInternalSplit[1].left + nWidth, m_rtInternalSplit[1].top, m_rtInternalSplit[1].left + nWidth*2, m_rtInternalSplit[1].top + nHeight);
	rt.DeflateRect(deflact, deflact, deflact, deflact); m_rtSearchConditionInput = rt;
	// List
	rt.SetRect(m_rtInternalSplit[1].left, m_rtInternalSplit[1].top + nHeight, m_rtInternalSplit[1].left + nWidth * 2, m_rtInternalSplit[1].bottom);
	rt.DeflateRect(deflact, deflact, deflact, deflact);
	m_rtSearchResult = rt;
	// add, del, up, down
	m_vRectBtn.clear();
	for (int i = 0; i < 5; i++)
	{
		rt.SetRect(m_rtInternalSplit[1].left + nWidth * 2, m_rtInternalSplit[1].top + nHeight * (i), m_rtInternalSplit[1].left + nWidth * 3, m_rtInternalSplit[1].top + nHeight*(i + 1));
		rt.DeflateRect(deflact, deflact, deflact, deflact);
		//if (i == 4) rt.SetRect(0, 0, 0, 0);
		m_vRectBtn.push_back(rt);
	}
	// 1, 0 + 1, 1
	nWidth = m_rtInternalSplit[2].Width() / newpatient_bottom_num;
	nHeight = m_rtInternalSplit[2].Height() / 8;
	rt.SetRect(m_rtInternalSplit[2].left, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth, m_rtInternalSplit[2].bottom);
	rt.DeflateRect(deflact, deflact, deflact, deflact);
	m_rtBodyPart = rt;
	rt.SetRect(m_rtInternalSplit[2].left + nWidth, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 2, m_rtInternalSplit[2].bottom);
	rt.DeflateRect(deflact, deflact, deflact, deflact);
	m_rtSubBodyPart = rt;
	rt.SetRect(m_rtInternalSplit[2].left + nWidth * 2, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 3, m_rtInternalSplit[2].bottom);
	rt.DeflateRect(deflact, deflact, deflact, deflact);
	m_rtProcedure = rt;

	//m_rtProjection.SetRect(0, 0, 0, 0);
	rt.SetRect(m_rtInternalSplit[2].left + nWidth * 3, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 4, m_rtInternalSplit[2].bottom);
	rt.DeflateRect(deflact, deflact, deflact, deflact);
	m_rtProcSteps = rt;
	m_vRectBtnPC.clear();
	for (int i = 0; i < 7; i++)
	{
		rt.SetRect(m_rtInternalSplit[2].left + nWidth * 4, m_rtInternalSplit[2].top + (nHeight*(i)), m_rtInternalSplit[2].left + nWidth * 5, m_rtInternalSplit[2].top + (nHeight*(i+1)));
		rt.DeflateRect(deflact, deflact, deflact, deflact);
		m_vRectBtnPC.push_back(rt);
	}
	m_FontButton.DeleteObject();
	nHeight = 45;
	m_FontButton.CreateFont(nHeight- font_height_control, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");


	m_stPatientInformation.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stScheduledProcedureCode.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stProcedureStep.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stPatientID.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stPatientName.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stBDate.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stACN.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stSex.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stAge.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stRefPhys.SetFont(L"Tahoma", nHeight - font_height_control);
	m_stSDesc.SetFont(L"Tahoma", nHeight - font_height_control);

	m_btnSearchSPC.SetFont(&m_FontButton);
	m_btnAddProcSPC.SetFont(&m_FontButton);
	m_btnDelSCP.SetFont(&m_FontButton);
	m_btnClear.SetFont(&m_FontButton);
	m_btnAddProcDlg.SetFont(&m_FontButton);
	m_btnUpdateSpc.SetFont(&m_FontButton);

	m_btnAddProcPS.SetFont(&m_FontButton);
	m_btnDelPS.SetFont(&m_FontButton);
	m_btnClearPC.SetFont(&m_FontButton);
	m_btnUpdatePC.SetFont(&m_FontButton);
	m_btnAssignImageProcessiongPC.SetFont(&m_FontButton);
	//m_btnDownPS.SetFont(&m_FontButton);
	//m_btnUpPS.SetFont(&m_FontButton);

	m_btnGenACN.SetFont(&m_FontButton);
	m_btnGenAge.SetFont(&m_FontButton);
	m_btnGenBDate.SetFont(&m_FontButton);
	m_btnGenPID.SetFont(&m_FontButton);
	m_btnGenPName.SetFont(&m_FontButton);
	m_btnGenSex.SetFont(&m_FontButton);

	m_edACN.SetFont(&m_FontButton);
	m_edAge.SetFont(&m_FontButton);
	m_edBDate.SetFont(&m_FontButton);
	m_edPID.SetFont(&m_FontButton);
	m_edPName.SetFont(&m_FontButton);
	m_edRPhy.SetFont(&m_FontButton);
	m_edSDesc.SetFont(&m_FontButton);
	m_edSearchSPC.SetFont(&m_FontButton);
	m_edSex.SetFont(&m_FontButton);
	m_edPC.SetFont(&m_FontButton);

	m_cbSearchSPC.SetFont(&m_FontButton);
	m_cbSelectList.SetFont(&m_FontButton);
}
/*
void CNewPatientView::CalControlRect()
{
CRect rtClient, rtInit;
GetClientRect(rtInit);
rtInit.top += 30;
rtClient = rtInit;
int nWidth = 0, nHeight = 0;
nWidth = rtClient.Width()/2;
nHeight = rtClient.Height()/2;
m_rtInternalSplit[0].SetRect(rtClient.left,					rtClient.top,					rtClient.left + nWidth,					rtClient.top+ nHeight);
m_rtInternalSplit[1].SetRect(rtClient.left + nWidth,	rtClient.top,					rtClient.left + rtClient.Width(),		rtClient.top + nHeight);
m_rtInternalSplit[2].SetRect(rtClient.left,					rtClient.top + nHeight,	rtClient.left + rtClient.Width(),		rtClient.top + rtClient.Height());
//m_rtInternalSplit[3].SetRect(rtClient.left + nWidth,	rtClient.top + nHeight,	rtClient.left + rtClient.Width(),		rtClient.top + rtClient.Height());
// 0, 0

// Group rect and Internal itmes
for (int i = 0; i < newpatient_view_num; i++)
{
CRect rt;
rt = m_rtInternalSplit[i];
rt.DeflateRect(gap_group, gap_group, gap_group, gap_group);
// Group
m_rtGroup[i] = rt;
// Internal items
m_rtInternalSplit[i].DeflateRect(gap_big_rect, gap_big_rect, gap_big_rect, gap_big_rect);
}

nHeight = m_rtInternalSplit[0].Height() / newpatient_info_num;
nWidth = m_rtInternalSplit[0].Width() / 2;
// 0, 0
m_vRectPatInfoTitle.clear();
m_vRectPatInfoInput.clear();
m_vRectGen.clear();
for (int i = 0; i < newpatient_info_num; i++)
{
CRect rt;
// Title
rt.SetRect(m_rtInternalSplit[0].left, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth - 10, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_vRectPatInfoTitle.push_back(rt);
// Input
rt.SetRect(m_rtInternalSplit[0].left + nWidth - 10, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth + nWidth - 70, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_vRectPatInfoInput.push_back(rt);
// Gen
if (i < gen_num)
{
rt.SetRect(m_rtInternalSplit[0].left + nWidth + nWidth - 70, m_rtInternalSplit[0].top + (nHeight * i), m_rtInternalSplit[0].left + nWidth + nWidth, m_rtInternalSplit[0].top + (nHeight * (i + 1)));
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_vRectGen.push_back(rt);
}
}

// 0, 1
// Serch Line
CRect rt;
nWidth = m_rtInternalSplit[1].Width() / 3;
nHeight = m_rtInternalSplit[1].Height() / 8;

rt.SetRect(m_rtInternalSplit[1].left, m_rtInternalSplit[1].top, m_rtInternalSplit[1].left + nWidth, m_rtInternalSplit[1].top + nHeight);
rt.DeflateRect(deflact, deflact, deflact, deflact); m_rtSearchCondition = rt;

rt.SetRect(m_rtInternalSplit[1].left + nWidth, m_rtInternalSplit[1].top, m_rtInternalSplit[1].left + nWidth*2, m_rtInternalSplit[1].top + nHeight);
rt.DeflateRect(deflact, deflact, deflact, deflact); m_rtSearchConditionInput = rt;
// List
rt.SetRect(m_rtInternalSplit[1].left, m_rtInternalSplit[1].top + nHeight, m_rtInternalSplit[1].left + nWidth * 2, m_rtInternalSplit[1].bottom);
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_rtSearchResult = rt;
// add, del, up, down
m_vRectBtn.clear();
for (int i = 0; i < 5; i++)
{
rt.SetRect(m_rtInternalSplit[1].left + nWidth * 2, m_rtInternalSplit[1].top + nHeight * (i), m_rtInternalSplit[1].left + nWidth * 3, m_rtInternalSplit[1].top + nHeight*(i + 1));
rt.DeflateRect(deflact, deflact, deflact, deflact);
if (i == 4) rt.SetRect(0, 0, 0, 0);
m_vRectBtn.push_back(rt);
}
// 1, 0 + 1, 1
nWidth = m_rtInternalSplit[2].Width() / newpatient_bottom_num;
nHeight = m_rtInternalSplit[2].Height() / 8;
rt.SetRect(m_rtInternalSplit[2].left, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 2, m_rtInternalSplit[2].bottom);
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_rtBodyPart = rt;
rt.SetRect(m_rtInternalSplit[2].left + nWidth*2, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 4, m_rtInternalSplit[2].bottom);
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_rtProcedure = rt;
//rt.SetRect(m_rtInternalSplit[2].left + nWidth * 3, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 4, m_rtInternalSplit[2].bottom);
//rt.DeflateRect(deflact, deflact, deflact, deflact);
//m_rtProjection = rt;
m_rtProjection.SetRect(0, 0, 0, 0);
rt.SetRect(m_rtInternalSplit[2].left + nWidth * 4, m_rtInternalSplit[2].top, m_rtInternalSplit[2].left + nWidth * 6, m_rtInternalSplit[2].bottom);
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_rtProcSteps = rt;
m_vRectBtnPC.clear();
for (int i = 0; i < 6; i++)
{
rt.SetRect(m_rtInternalSplit[2].left + nWidth * 6, m_rtInternalSplit[2].top + (nHeight*(i)), m_rtInternalSplit[2].left + nWidth * 7, m_rtInternalSplit[2].top + (nHeight*(i+1)));
rt.DeflateRect(deflact, deflact, deflact, deflact);
m_vRectBtnPC.push_back(rt);
}
m_FontButton.DeleteObject();
m_FontButton.CreateFont(nHeight- font_height_control, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");


m_stPatientInformation.SetFont(L"Tahoma", nHeight - font_height_control);
m_stScheduledProcedureCode.SetFont(L"Tahoma", nHeight - font_height_control);
m_stProcedureStep.SetFont(L"Tahoma", nHeight - font_height_control);
m_stPatientID.SetFont(L"Tahoma", nHeight - font_height_control);
m_stPatientName.SetFont(L"Tahoma", nHeight - font_height_control);
m_stBDate.SetFont(L"Tahoma", nHeight - font_height_control);
m_stACN.SetFont(L"Tahoma", nHeight - font_height_control);
m_stSex.SetFont(L"Tahoma", nHeight - font_height_control);
m_stAge.SetFont(L"Tahoma", nHeight - font_height_control);
m_stRefPhys.SetFont(L"Tahoma", nHeight - font_height_control);
m_stSDesc.SetFont(L"Tahoma", nHeight - font_height_control);

m_btnSearchSPC.SetFont(&m_FontButton);
m_btnAddProcSPC.SetFont(&m_FontButton);
m_btnDelSCP.SetFont(&m_FontButton);
m_btnClear.SetFont(&m_FontButton);
m_btnUpdateSpc.SetFont(&m_FontButton);

m_btnAddProcPS.SetFont(&m_FontButton);
m_btnDelPS.SetFont(&m_FontButton);
m_btnClearPC.SetFont(&m_FontButton);
m_btnUpdatePC.SetFont(&m_FontButton);
m_btnRefreshPC.SetFont(&m_FontButton);
//m_btnDownPS.SetFont(&m_FontButton);
//m_btnUpPS.SetFont(&m_FontButton);

m_btnGenACN.SetFont(&m_FontButton);
m_btnGenAge.SetFont(&m_FontButton);
m_btnGenBDate.SetFont(&m_FontButton);
m_btnGenPID.SetFont(&m_FontButton);
m_btnGenPName.SetFont(&m_FontButton);
m_btnGenSex.SetFont(&m_FontButton);

m_edACN.SetFont(&m_FontButton);
m_edAge.SetFont(&m_FontButton);
m_edBDate.SetFont(&m_FontButton);
m_edPID.SetFont(&m_FontButton);
m_edPName.SetFont(&m_FontButton);
m_edRPhy.SetFont(&m_FontButton);
m_edSDesc.SetFont(&m_FontButton);
m_edSearchSPC.SetFont(&m_FontButton);
m_edSex.SetFont(&m_FontButton);
m_edPC.SetFont(&m_FontButton);

m_cbSearchSPC.SetFont(&m_FontButton);
m_cbSelectList.SetFont(&m_FontButton);
}
*/
void CNewPatientView::MoveControl()
{
	// Group
	CRect rt;
	int nHeight = m_vRectPatInfoTitle[0].Height();
	rt.SetRect(m_rtGroup[0].left, m_rtGroup[0].top - nHeight, m_rtGroup[0].left + 300, m_rtGroup[0].top + 1);
	m_stPatientInformation.MoveWindow(rt);

	rt.SetRect(m_rtGroup[1].left, m_rtGroup[1].top - nHeight, m_rtGroup[1].left + 400, m_rtGroup[1].top + 1);
	m_stScheduledProcedureCode.MoveWindow(rt);
	
	rt.SetRect(m_rtGroup[2].left, m_rtGroup[2].top - nHeight, m_rtGroup[2].left + 300, m_rtGroup[2].top + 1);
	m_stProcedureStep.MoveWindow(rt);
	// 0, 0
	m_stACN.MoveWindow(m_vRectPatInfoTitle[0]);
	m_stPatientID.MoveWindow(m_vRectPatInfoTitle[1]);
	m_stPatientName.MoveWindow(m_vRectPatInfoTitle[2]);
	m_stBDate.MoveWindow(m_vRectPatInfoTitle[3]);
	m_stAge.MoveWindow(m_vRectPatInfoTitle[4]);
	m_stSex.MoveWindow(m_vRectPatInfoTitle[5]);
	m_stSDesc.MoveWindow(m_vRectPatInfoTitle[6]);
	m_stRefPhys.MoveWindow(m_vRectPatInfoTitle[7]);

	m_edACN.MoveWindow(m_vRectPatInfoInput[0]);
	m_edPID.MoveWindow(m_vRectPatInfoInput[1]);
	m_edPName.MoveWindow(m_vRectPatInfoInput[2]);
	m_edBDate.MoveWindow(m_vRectPatInfoInput[3]);
	m_edAge.MoveWindow(m_vRectPatInfoInput[4]);
	m_edSex.MoveWindow(m_vRectPatInfoInput[5]);
	m_edSDesc.MoveWindow(m_vRectPatInfoInput[6]);
	m_edRPhy.MoveWindow(m_vRectPatInfoInput[7]);
	
	m_btnGenACN.MoveWindow(m_vRectGen[0]);
	m_btnGenPID.MoveWindow(m_vRectGen[1]);
	m_btnGenPName.MoveWindow(CRect(0,0,0,0));
	m_btnGenBDate.MoveWindow(CRect(0, 0, 0, 0));
	m_btnGenAge.MoveWindow(CRect(0, 0, 0, 0));
	m_btnGenSex.MoveWindow(CRect(0, 0, 0, 0));
	//m_btnGenPName.MoveWindow(m_vRectGen[2]);
	//m_btnGenBDate.MoveWindow(m_vRectGen[3]);
	//m_btnGenAge.MoveWindow(m_vRectGen[4]);
	//m_btnGenSex.MoveWindow(m_vRectGen[5]);
	

	// 0, 1
	//m_stScheduledProcedureCode.MoveWindow(m_rtGroup[1]);
	m_cbSearchSPC.MoveWindow(m_rtSearchCondition);
	m_edSearchSPC.MoveWindow(m_rtSearchConditionInput);
	m_btnSearchSPC.MoveWindow(m_vRectBtn[0]);
	m_btnClear.MoveWindow(m_vRectBtn[1]);
	m_btnAddProcSPC.MoveWindow(m_vRectBtn[2]);
	m_btnDelSCP.MoveWindow(m_vRectBtn[3]);
	m_btnAddProcDlg.MoveWindow(m_vRectBtn[4]);
	m_btnUpdateSpc.MoveWindow(CRect(0,0,0,0));
	m_lcScheduledProcCode.MoveWindow(m_rtSearchResult);

	// 1,1 and 1, 0
	//m_stProcedureStep.MoveWindow(m_rtGroup[2]);
	m_lcBodyPart.MoveWindow(m_rtBodyPart);
	m_lcProcedure.MoveWindow(m_rtProcedure);
	m_lcSubBodyPart.MoveWindow(m_rtSubBodyPart);
	m_lcProcedureSteps.MoveWindow(m_rtProcSteps);

	m_cbSelectList.MoveWindow(m_vRectBtnPC[0]);
	m_edPC.MoveWindow(m_vRectBtnPC[1]);
	m_btnClearPC.MoveWindow(m_vRectBtnPC[2]);
	m_btnAddProcPS.MoveWindow(m_vRectBtnPC[3]);
	m_btnDelPS.MoveWindow(m_vRectBtnPC[4]);
	m_btnUpdatePC.MoveWindow(m_vRectBtnPC[5]);
	
	m_btnAssignImageProcessiongPC.MoveWindow(m_vRectBtnPC[6]);


	m_cbSelectList.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSelectList.MoveWindow(rt);
	m_cbSelectList.Invalidate();

	m_cbSearchSPC.GetWindowRect(rt);
	ScreenToClient(&rt);
	rt.bottom += 200;
	m_cbSearchSPC.MoveWindow(rt);
	m_cbSearchSPC.Invalidate();
}

void CNewPatientView::SetFocusWnd()
{
	m_edACN.SetFocus();
	m_edPID.SetFocus();
	m_edPName.SetFocus();
	m_edBDate.SetFocus();
	m_edAge.SetFocus();
	m_edSex.SetFocus();
	m_edSDesc.SetFocus();
	m_edRPhy.SetFocus();
	m_edSearchSPC.SetFocus();

	m_edACN.SetFocus();
}

void CNewPatientView::OnBtnSearch()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	
	CString strQuery;

	int nCurSel = m_cbSearchSPC.GetCurSel();
	
	m_edSearchSPC.GetWindowTextW(strQuery);

	if (strQuery.Find(L"'") >  -1)
		strQuery.Replace(L"'", L"''");

	if(nCurSel == 0)
	{
		if (strQuery.IsEmpty())
			pFBM->GetScheduledProcedureCode(L"");
		else
		{
			pFBM->GetScheduledProcedureCode(strQuery);
		}
	}
	else // Proc Desc
	{
		if (strQuery.IsEmpty())
			pFBM->GetScheduledProcedureCode(L"");
		else
		{
			pFBM->GetScheduledProcedureCodebyDesc(strQuery);
		}
	}

	UpdateSPC();
}

void CNewPatientView::UpdateSPC()
{
	m_lcScheduledProcCode.ResetContent();

	CString strKey, strContent, strDesc;
	
	CDisplayRecord* pDispRecord = NULL;
	CUniDataBox* pBox = NULL;

	pBox = CUniDataBox::GetInstance();
	//vector<pair<__int64, CString>>* pSPC = NULL;
	vector<CSpc>* pSPC = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);

	if (pSPC->size() > 0)
	{
		int nSize = pSPC->size();
		for (int i = 0; i < nSize; i++)
		{
			//strKey.Format(L"%ld", pSPC->at(i).first);
			//strContent = pSPC->at(i).second;
			strKey.Format(L"%ld", pSPC->at(i).m_nKey);
			strContent = pSPC->at(i).m_strSPC;
			strDesc = pSPC->at(i).m_strDesc;
			CXTPReportRecord *pRecord = m_lcScheduledProcCode.AddRecord(new CXTPReportRecord());
			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);
			CXTPReportRecordItemText *pItemDesc = new CXTPReportRecordItemText(strDesc);
			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
			pRecord->AddItem(pItemDesc);

			pDispRecord = NULL;
		}
	}
	m_lcScheduledProcCode.Populate();
	UpdateData(FALSE);
}



void CNewPatientView::OnClearSpc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_edSearchSPC.SetWindowTextW(L"");
	InvalidateRect(m_rtSearchConditionInput, FALSE);
	ClearSPC();

	//m_edSearchSPC.Invalidate();
}


void CNewPatientView::OnBtnAddSpc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strSPC, strSPDesc, strTemp;
	BOOL bSame = FALSE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	//vector<pair<__int64, CString>>* pSPC = NULL;
	vector<CSpc>* pSPC = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);
	//RetrieveSPC(); // UI to data
	m_edSearchSPC.GetWindowTextW(strTemp);

	if (strTemp.Find(L",") > 0)
	{
		strSPC = strTemp.Left(strTemp.Find(L","));
		strSPDesc = strTemp.Right(strTemp.GetLength() - strTemp.Find(L",") - 1);
	}
	else if(strTemp.Find(L"/") > 0)
	{
		strSPC = strTemp.Left(strTemp.Find(L"/"));
		strSPDesc = strTemp.Right(strTemp.GetLength() - strTemp.Find(L"/") - 1);
	}
	else if (strTemp.Find(L" ") > 0)
	{
		strSPC = strTemp.Left(strTemp.Find(L" "));
		strSPDesc = strTemp.Right(strTemp.GetLength() - strTemp.Find(L" ") - 1);
	}
	else // Nothing to Find.
	{
		strSPC = strTemp;
	}
	strSPC.Trim(L" ");
	strSPDesc.Trim(L" ");
	if (strSPC.GetLength() > 0)
	{
		//bSame = IsThereSameString(pSPC, strSPC);

		//if (bSame == FALSE) // add at end of list
		{
			CString strBodyPart = GetCurBodyPart();
			if (pFBM->InsertScheduledProcedureCode(strSPC, strSPDesc, strBodyPart) == TRUE)
			{
				if (pFBM->GetScheduledProcedureCode(L"") == TRUE)
				{
					UpdateSPC();
				}
				else
				{
					UniTrace(L"Fail to get SPC");
				}
			}
			else
			{
				UniTrace(L"Fail to Insert SPC");
			}
		/*	vector<pair<__int64, CString>>::iterator it;

			pair<__int64, CString> pairTemp;
			pairTemp.first = 0;
			pairTemp.second = strSPC;

			if (pSPC->size() == 0)
			{
				it = pSPC->begin() + m_nSelectedIndexSPC;
				pSPC->push_back(pairTemp);
			}
			else
			{
				if (pSPC->size() <= m_nSelectedIndexSPC)
					m_nSelectedIndexSPC = pSPC->size() - 1;

				it = pSPC->begin() + m_nSelectedIndexSPC + 1;
				pSPC->insert(it, pairTemp);
				m_nSelectedIndexSPC += 1;
			}
			

			m_lcScheduledProcCode.SetSelectionState(m_nSelectedIndexSPC, 1);*/

			m_edSearchSPC.SetFocus();
		}
		//else // Just Return
		//{
		//	UniTrace(L"Same SPC is existing");
		//	return;
		//}
	}
}


void CNewPatientView::OnBtnDelSpc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strSPC;
	BOOL bSame = FALSE;
	__int64 nKey = 0;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	vector<CSpc>* pSPC = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);
	
	if (AfxMessageBox(L"Do you want to delete selected code?", MB_OKCANCEL) == IDCANCEL)
	{
		return;
	}


	vector<pair<__int64, CString>>::iterator it;
	if (m_nSelectedIndexSPC < pSPC->size())
	{
		CString strValue;
		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;

		pRows = m_lcScheduledProcCode.GetRows();
		int nCount = pRows->GetCount();
		vector<int> vDelIndex;
		/////////////////////////////////////////////////////////////
		for (int i = nCount - 1; i >= 0; i--)
		{
			pRow = pRows->GetAt(i);
			if (pRow->IsSelected())
			{
				pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
				strValue = pItem->GetValue();
				nKey = _tstoi64(strValue);

				pFBM->DeleteScheduleProcedureCode(nKey);

				//pRows->RemoveAt(i);
				vDelIndex.push_back(i);
				if (pFBM->GetScheduledProcedureCode(L"") == TRUE)
				{
					UniTrace(L"Successful to get SPC");
					//UpdateSPC();
				}
				else
				{
					UniTrace(L"Fail to get SPC");
				}
			}
		}
		for (int i = 0; i < vDelIndex.size(); i++)
		{
			int nIndex = vDelIndex[i];
			pRows->RemoveAt(nIndex);
		}
		UpdateSPC();
		/////////////////////////////////////////////////////////////
	}
}
/*
CString strSPC;
BOOL bSame = FALSE;
__int64 nKey = 0;
CUniDataBox* pBox = CUniDataBox::GetInstance();
CUniFBManager* pFBM = CUniFBManager::GetInstance();
//vector<pair<__int64, CString>>* pSPC = NULL;
vector<CSpc>* pSPC = NULL;
pSPC = &(pBox->m_pUserProfile->m_vPairSPC);

vector<pair<__int64, CString>>::iterator it;
if (m_nSelectedIndexSPC < pSPC->size())
{
//it = pSPC->begin() + m_nSelectedIndexSPC;

//pSPC->erase(it);

//UpdateSPC();
CString strValue;
CXTPReportRecord  *pRecord;
CXTPReportRecordItemText *pItem;
CXTPReportRows *pRows = NULL;
CXTPReportRow* pRow = NULL;

pRows = m_lcScheduledProcCode.GetRows();
int nCount = pRows->GetCount();

pRow = pRows->GetAt(m_nSelectedIndexSPC);

if (pRows == NULL || pRow == NULL) return;

pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
strValue = pItem->GetValue();
nKey = _tstoi64(strValue);

pFBM->DeleteScheduleProcedureCode(nKey);

pRows->RemoveAt(m_nSelectedIndexSPC);
if (pFBM->GetScheduledProcedureCode(L"") == TRUE)
{
	UpdateSPC();
}
else
{
	UniTrace(L"Fail to get SPC");
}
//RetrieveSPC();
//UpdateSPC();
	}
*/

void CNewPatientView::OnReportItemClickSPC(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSPC = TRUE;
	m_bClickedSBP = FALSE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexSPC = nSelectIndex;

	// Get the key of SPC
	__int64 nKey = 0;
	nKey = GetCurSelKey(ps_type::SCHEDULEDPROC);
	if (nKey < 0) {
		AfxMessageBox(L"Checking Fail");
		return;
	}
	// If there is list of linked procedure, update it.
	pFBM->GetProcedureLinkedSPC(nKey);
	// Then update!
	UpdatePS();
	// Need to update procedure steps.

	int nSize = pBox->m_pUserProfile->m_vPairSPC.size();
	for (int i = 0; i < nSize; i++)
	{
		if (pBox->m_pUserProfile->m_vPairSPC.at(i).m_nKey == nKey)
		{
			CString strBodyPart;
			strBodyPart = pBox->m_pUserProfile->m_vPairSPC.at(i).m_strBodyPart;
			SetCurBodyPart(strBodyPart);
			break;
		}
	}
}

void CNewPatientView::OnBtnUpdateSpc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	//vector<pair<__int64, CString>>* pSPC = NULL;
	//pBox = CUniDataBox::GetInstance();
	//pSPC = &(pBox->m_pUserProfile->m_vPairSPC);
	//CString strValue;

	//CXTPReportRecord  *pRecord;
	//CXTPReportRecordItemText *pItem;
	//CXTPReportRows *pRows = NULL;
	//CXTPReportRow* pRow = NULL;

	//pRows = m_lcScheduledProcCode.GetRows();
	//pSPC->clear();

	//for (int i = 0; i < pRows->GetCount(); i++)
	//{
	//	pRow = pRows->GetAt(i);
	//	pRecord = pRow->GetRecord();
	//	pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
	//	strValue = pItem->GetValue();
	//	pair<__int64, CString> pairTemp;
	//	pairTemp.second = strValue;

	//	pSPC->push_back(pairTemp);
	//}
	//pFBM->DeleteScheduleProcedureCode(0);
	//pFBM->InsertAllSPC();
}

void CNewPatientView::OnReportItemClickBP(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	//m_nSelectedList = ps_type::BODYPART;

	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = TRUE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexBP = nSelectIndex;
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	__int64 nKey = 0;
	pRows = m_lcBodyPart.GetRows();
	pRow = pRows->GetAt(m_nSelectedIndexBP);

	if (pRows == NULL || pRow == NULL) return;

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
	strKey = pItem->GetValue();
	nKey = _tstoi64(strKey);

	//if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
	if(pFBM->GetSubBodyPartList(nKey) == TRUE)
	{
		UpdateSBP();
	}
	vector<pair<__int64, CString>>* pSBP = NULL;
	pSBP = &(pBox->m_pUserProfile->m_vPairSBP);
	int nCount = pSBP->size();
	pBox->m_pUserProfile->m_vPairPC.clear();
	for (int i = 0; i < nCount; i++)
	{
		__int64 nKey = pSBP->at(i).first;
		pFBM->GetProcedureLinkedBP(nKey, FALSE);
	}
	UpdatePC();
}

void CNewPatientView::OnReportItemClickSBP(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	//m_nSelectedList = ps_type::BODYPART;

	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = TRUE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexSBP = nSelectIndex;
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	__int64 nKey = 0;
	pRows = m_lcSubBodyPart.GetRows();
	pRow = pRows->GetAt(m_nSelectedIndexSBP);

	if (pRows == NULL || pRow == NULL) return;

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
	strKey = pItem->GetValue();
	nKey = _tstoi64(strKey);

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
	m_strSelectedSBP = pItem->GetValue();

	if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
	{
		UpdatePC();
	}
}

void CNewPatientView::OnReportItemClickPROC(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	//m_nSelectedList = ps_type::PROCEDURE;
	
	m_bClickedSPC = FALSE;
	m_bClickedPC = TRUE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexPC = nSelectIndex;

	CString strKey, strContent;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	__int64 nKey = 0;
	pRows = m_lcProcedure.GetRows();
	pRow = pRows->GetAt(m_nSelectedIndexPC);

	if (pRows == NULL || pRow == NULL) return;

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
	strKey = pItem->GetValue();
	nKey = _tstoi64(strKey);
	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
	strContent = pItem->GetValue();
	

	pRecord = m_lcProcedureSteps.AddRecord(new CXTPReportRecord());

	CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
	CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);

	pRecord->AddItem(pItemKey);
	pRecord->AddItem(pItemContent);
	
	pair<__int64, CString> pairTemp;
	pairTemp.first = nKey;
	pairTemp.second = strContent;

	pBox->m_pUserProfile->m_vPairPS.push_back(pairTemp);
	
	UpdatePS();
}

void CNewPatientView::OnReportItemClickPS(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	//m_nSelectedList = ps_type::PROCEDURESTEP;

	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = TRUE;
	m_bClickedSBP = FALSE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexPS = nSelectIndex;
	
}

void CNewPatientView::OnBtnAddPC()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CString strValue;
	BOOL bSame = FALSE;
	if (m_nSelectedList == ps_type::BODYPART)
	{
		//if (m_bClickedBP)
		{
			vector<pair<__int64, CString>>* pBP = NULL;
			pBP = &(pBox->m_pUserProfile->m_vPairBP);
			m_edPC.GetWindowTextW(strValue);
			//RetrieveBP();
			if (strValue.GetLength() > 0)
			{
				bSame = IsThereSameString(pBP, strValue);

				if (bSame == FALSE) // add at end of list
				{
					if (pFBM->InsertBodyPart(strValue) == TRUE)
					{
						if (pFBM->GetBodyPart(L"") == TRUE)
						{
							UpdateBP();
						}
					}
					else
					{
						UniTrace(L"Fail to Insert Body Part");
					}
					//m_lcBodyPart.SetSelectionState(m_nSelectedIndexBP, 1);
				
					m_edPC.SetFocus();
				}
				else // Just Return
					return;
			}
		}

	}
	if (m_nSelectedList == ps_type::SUB_BODYPART)
	{
		//if (m_bClickedBP)
		{
			vector<pair<__int64, CString>>* pSBP = NULL;
			pSBP = &(pBox->m_pUserProfile->m_vPairSBP);
			m_edPC.GetWindowTextW(strValue);
			//RetrieveBP();
			if (strValue.GetLength() > 0)
			{
				bSame = IsThereSameString(pSBP, strValue);

				if (bSame == FALSE) // add at end of list
				{
					__int64 nParentKey = -1;
					CString strKey;
					CXTPReportRecord  *pRecord;
					CXTPReportRecordItemText *pItem;
					CXTPReportRows *pRows = NULL;
					CXTPReportRow* pRow = NULL;
					pRows = m_lcBodyPart.GetRows();
					pRow = pRows->GetAt(m_nSelectedIndexBP);

					if (pRows == NULL || pRow == NULL) return;

					pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
					strKey = pItem->GetValue();
					nParentKey = _tstoi64(strKey);

					if (pFBM->InsertBodyPart(strValue, nParentKey) == TRUE)
					{
						if (pFBM->GetSubBodyPartList(nParentKey) == TRUE)
						{
							UpdateSBP();
						}
					}
					else
					{
						UniTrace(L"Fail to Insert Sub Body Part");
					}
					//m_lcBodyPart.SetSelectionState(m_nSelectedIndexBP, 1);

					m_edPC.SetFocus();
				}
				else // Just Return
					return;
			}
		}
	}
	else if (m_nSelectedList == ps_type::PROCEDURE)
	{
		//if (m_bClickedPC)
		{
			vector<pair<__int64, CString>>* pPC = NULL;
			pPC = &(pBox->m_pUserProfile->m_vPairPC);
			
			m_edPC.GetWindowTextW(strValue);

			if (strValue.GetLength() > 0)
			{
				bSame = IsThereSameString(pPC, strValue);

				if (bSame == FALSE) // add at end of list
				{
					strValue = m_strSelectedSBP + L" " + strValue;

					if (pFBM->InsertProcedure(strValue) == TRUE)
					{
						
						// Get selected body part key from UI
						CString strKey;
						CXTPReportRecord  *pRecord;
						CXTPReportRecordItemText *pItem;
						CXTPReportRows *pRows = NULL;
						CXTPReportRow* pRow = NULL;
						__int64 nKey = 0, nProcKey = 0;
						pRows = m_lcSubBodyPart.GetRows();
						pRow = pRows->GetAt(m_nSelectedIndexSBP);

						if (pRows == NULL || pRow == NULL) return;

						pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
						strKey = pItem->GetValue();
						nKey = _tstoi64(strKey);
						pFBM->GetProcKey(strValue, &nProcKey);
						pFBM->InsertLinkBPProc(nKey, nProcKey);

						if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
						{
							UpdatePC();
						}
					}
					else
					{
						UniTrace(L"Insert Procedure Fail");
					}

					pFBM->BuildProcedureList();

					m_edPC.SetFocus();
				}
				else // Just Return
					return;
			}
		}
	}
	else if (m_nSelectedList == ps_type::PROCEDURESTEP)
	{
	}
}

//vector<pair<__int64, CString>>::iterator it;
//if (m_nSelectedIndexPC < pPC->size())
//{
//	it = pPC->begin() + m_nSelectedIndexPC;
//	pPC->erase(it);

void CNewPatientView::OnBtnDelPC()
{
	CString strValue;
	__int64 nKey = 0;
	BOOL bSame = FALSE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_nSelectedList == ps_type::BODYPART)
	{
		if (m_bClickedBP)
		{
			CString strValue;
			CXTPReportRecord  *pRecord;
			CXTPReportRecordItemText *pItem;
			CXTPReportRows *pRows = NULL;
			CXTPReportRow* pRow = NULL;

			pRows = m_lcBodyPart.GetRows();
			pRow = pRows->GetAt(m_nSelectedIndexBP);
			
			if (pRows == NULL || pRow == NULL) return;

			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strValue = pItem->GetValue();
			nKey = _tstoi64(strValue);
			pFBM->DeleteBodyPart(nKey);
			pRows->RemoveAt(m_nSelectedIndexBP);
			if (pFBM->GetBodyPart(L"") == TRUE)
			{
				UpdateBP();
			}
			else
			{
				UniTrace(L"Fail to get SPC");
			}
		}
	}
	if (m_nSelectedList == ps_type::SUB_BODYPART)
	{
		if (m_bClickedSBP)
		{
			CString strValue;
			CXTPReportRecord  *pRecord;
			CXTPReportRecordItemText *pItem;
			CXTPReportRows *pRows = NULL;
			CXTPReportRow* pRow = NULL;

			pRows = m_lcSubBodyPart.GetRows();
			pRow = pRows->GetAt(m_nSelectedIndexSBP);

			if (pRows == NULL || pRow == NULL) return;

			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strValue = pItem->GetValue();
			nKey = _tstoi64(strValue);
			pFBM->DeleteBodyPart(nKey);
			//pRows->RemoveAt(m_nSelectedIndexSBP);

			CString strKey;
			__int64 nKey = 0;
			pRows = m_lcBodyPart.GetRows();
			pRow = pRows->GetAt(m_nSelectedIndexBP);

			if (pRows == NULL || pRow == NULL) return;

			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strKey = pItem->GetValue();
			nKey = _tstoi64(strKey);

			//if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
			if (pFBM->GetSubBodyPartList(nKey) == TRUE)
			{
				UpdateSBP();
			}
			else
			{
				UniTrace(L"Fail to get SPC");
			}
		}
	}
	else if (m_nSelectedList == ps_type::PROCEDURE)
	{
		if (m_bClickedPC)
		{
			CString strValue;
			CXTPReportRecord  *pRecord;
			CXTPReportRecordItemText *pItem;
			CXTPReportRows *pRows = NULL;
			CXTPReportRow* pRow = NULL;

			pRows = m_lcProcedure.GetRows();
			pRow = pRows->GetAt(m_nSelectedIndexPC);
			
			if (pRows == NULL || pRow == NULL) return;

			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strValue = pItem->GetValue();
			nKey = _tstoi64(strValue);
			pFBM->DeleteProcedure(nKey);
			
			pRows = m_lcBodyPart.GetRows();
			pRow = pRows->GetAt(m_nSelectedIndexBP);
			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strValue = pItem->GetValue();
			nKey = _tstoi64(strValue);

			if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
			{
				UpdatePC();
			}
			pFBM->BuildProcedureList();
			/*if (pFBM->GetBodyPart(L"") == TRUE)
			{
				UpdateBP();
			}
			else
			{
				UniTrace(L"Fail to get SPC");
			}*/
		}
	}
	else if (m_nSelectedList == ps_type::PROCEDURESTEP)
	{
		if (m_bClickedPS)
		{
			//vector<pair<__int64, CString>>::iterator it;
			//it = pBox->m_pUserProfile->m_vPairPS.begin() + m_nSelectedIndexPS;
			//if(m_nSelectedIndexPS < pBox->m_pUserProfile->m_vPairPS.size())
			//	pBox->m_pUserProfile->m_vPairPS.erase(it);

			//UpdatePS();
			CString strValue;
			CXTPReportRecord  *pRecord;
			CXTPReportRecordItemText *pItem;
			CXTPReportRows *pRows = NULL;
			CXTPReportRow* pRow = NULL;

			pRows =  m_lcProcedureSteps.GetRows();
			
			if (pRows == NULL ) return;

			int nCount = pRows->GetCount();
			if (m_nSelectedIndexPS < nCount)
			{
				pRows->RemoveAt(m_nSelectedIndexPS);
				//pRow = pRows->GetAt(m_nSelectedIndexPC);
				//pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
				//strValue = pItem->GetValue();
				RetrievePS();
				UpdatePS();
			}
		}
	}
}


void CNewPatientView::OnBtnUpdatePC()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;
	if (m_nSelectedList == ps_type::PROCEDURESTEP)
	{
		// Insert Current Keys to Link with SPC
		__int64 nSPCKey = 0, nProcKey = 0;
		nSPCKey = GetCurSelKey(ps_type::SCHEDULEDPROC);
		if (nSPCKey < 0) {
			AfxMessageBox(L"Update Fail");
			return;
		}
		RetrievePS();
		pFBM->DeleteAllProcedureInLinkedSPC(nSPCKey);
		BOOL bFail = FALSE;
		int nCount = pBox->m_pUserProfile->m_vPairPS.size();
		for (int i = 0; i < nCount; i++)
		{
			nProcKey = pBox->m_pUserProfile->m_vPairPS.at(i).first;
			if (pFBM->InsertLinkSPCProc(nSPCKey, nProcKey, i) == FALSE)
			{
				bFail = TRUE;
			}
			else
			{
				bFail = FALSE;
			}
		}
		if (bFail)
			AfxMessageBox(L"Update Fail");
		else
			AfxMessageBox(L"Update Successul");
	}
}


void CNewPatientView::OnBtnClearPC()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pPS = &(pBox->m_pUserProfile->m_vPairPS);

	m_edPC.SetWindowTextW(L"");
	InvalidateRect(m_vRectBtnPC[0], FALSE);

	int nSel = m_cbSelectList.GetCurSel();
	if (nSel == 0)
	{
		pPS->clear();
		UpdatePS();
	}
}
// Data to UI
void CNewPatientView::UpdateBP()
{
	m_lcBodyPart.ResetContent();

	CString strKey, strContent;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pBP = NULL;

	pBP = &(pBox->m_pUserProfile->m_vPairBP);

	if (pBP->size() > 0)
	{
		int nSize = pBP->size();
		for (int i = 0; i < nSize; i++)
		{
			strKey.Format(L"%ld", pBP->at(i).first);
			strContent = pBP->at(i).second;

			CXTPReportRecord *pRecord = m_lcBodyPart.AddRecord(new CXTPReportRecord());
			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);
			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
		}
	}
	m_lcBodyPart.Populate();
	UpdateData(FALSE);
}
// Data to UI
void CNewPatientView::UpdateSBP()
{
	m_lcSubBodyPart.ResetContent();

	CString strKey, strContent;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pSBP = NULL;

	pSBP = &(pBox->m_pUserProfile->m_vPairSBP);

	if (pSBP->size() > 0)
	{
		int nSize = pSBP->size();
		for (int i = 0; i < nSize; i++)
		{
			strKey.Format(L"%ld", pSBP->at(i).first);
			strContent = pSBP->at(i).second;

			CXTPReportRecord *pRecord = m_lcSubBodyPart.AddRecord(new CXTPReportRecord());
			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);
			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
		}
	}
	m_lcSubBodyPart.Populate();
	UpdateData(FALSE);
}

void CNewPatientView::UpdatePC()
{
	m_lcProcedure.ResetContent();

	CString strKey, strContent;
	CUniDataBox* pBox = NULL;

	pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pPC = NULL;

	pPC = &(pBox->m_pUserProfile->m_vPairPC);

	if (pPC->size() > 0)
	{
		int nSize = pPC->size();
		for (int i = 0; i < nSize; i++)
		{
			strKey.Format(L"%lld", pPC->at(i).first);
			strContent = pPC->at(i).second;

			CXTPReportRecord *pRecord = m_lcProcedure.AddRecord(new CXTPReportRecord());

			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);

			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
		}
	}
	m_lcProcedure.Populate();
	UpdateData(FALSE);
}

void CNewPatientView::UpdatePS()
{
	m_lcProcedureSteps.ResetContent();

	CString strKey, strContent;
	CUniDataBox* pBox = NULL;

	pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pPS = NULL;

	pPS = &(pBox->m_pUserProfile->m_vPairPS);

	if (pPS->size() > 0)
	{
		int nSize = pPS->size();
		for (int i = 0; i < nSize; i++)
		{
			strKey.Format(L"%lld", pPS->at(i).first);
			strContent = pPS->at(i).second;

			CXTPReportRecord *pRecord = m_lcProcedureSteps.AddRecord(new CXTPReportRecord());

			CXTPReportRecordItemText *pItemKey = new CXTPReportRecordItemText(strKey);
			CXTPReportRecordItemText *pItemContent = new CXTPReportRecordItemText(strContent);

			pRecord->AddItem(pItemKey);
			pRecord->AddItem(pItemContent);
		}
	}
	m_lcProcedureSteps.Populate();
	UpdateData(FALSE);
}

void CNewPatientView::OnBtnAssignImageProcessiongPC()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CAssignImageProcessingDlg dlg;

	if (m_bClickedPC)
	{
		CString strValue;
		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;

		pRows = m_lcProcedure.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexPC);

		if (pRows == NULL || pRow == NULL) return;

		pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
		strValue = pItem->GetValue();

		if (strValue.GetLength() > 0)
		{
			dlg.m_strProcedureName = strValue;
			
			if (dlg.DoModal() == IDOK)
			{
				AfxMessageBox(L"Assigning Image Processing parameter is successful.");
			}
		}
	}
}


void CNewPatientView::RetrieveSPC()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;

	//vector<pair<__int64, CString>>* pSPC = NULL;
	/*vector<CSpc>* pSPC = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);

	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;

	pRows = m_lcScheduledProcCode.GetRows();
	pSPC->clear();

	for (int i = 0; i < pRows->GetCount(); i++)
	{
		pRow = pRows->GetAt(i);
		pRecord = pRow->GetRecord();
		pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
		strValue = pItem->GetValue();
		pair<__int64, CString> pairTemp;
		CSpc spc;
		pairTemp.second = strValue;

		pSPC->push_back(pairTemp);
	}*/
}

void CNewPatientView::RetrieveBP()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;
	if (m_nSelectedList == ps_type::BODYPART)
	{
		vector<pair<__int64, CString>>* pBP = NULL;
		pBP = &(pBox->m_pUserProfile->m_vPairBP);

		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;

		pRows = m_lcBodyPart.GetRows();
		pBP->clear();

		for (int i = 0; i < pRows->GetCount(); i++)
		{
			pRow = pRows->GetAt(i);
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			pair<__int64, CString> pairTemp;
			pairTemp.second = strValue;

			pBP->push_back(pairTemp);
		}
	}
}

void CNewPatientView::RetrievePC()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;
	if (m_nSelectedList == ps_type::PROCEDURE)
	{
		vector<pair<__int64, CString>>* pPC = NULL;
		pPC = &(pBox->m_pUserProfile->m_vPairPC);

		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;

		pRows = m_lcProcedure.GetRows();
		pPC->clear();

		for (int i = 0; i < pRows->GetCount(); i++)
		{
			pRow = pRows->GetAt(i);
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			pair<__int64, CString> pairTemp;
			pairTemp.second = strValue;

			pPC->push_back(pairTemp);
		}
	}
}

void CNewPatientView::RetrievePS()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;
	if (m_nSelectedList == ps_type::PROCEDURESTEP)
	{
		vector<pair<__int64, CString>>* pPS = NULL;
		pPS = &(pBox->m_pUserProfile->m_vPairPS);

		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;

		pRows = m_lcProcedureSteps.GetRows();
		pPS->clear();

		for (int i = 0; i < pRows->GetCount(); i++)
		{
			pRow = pRows->GetAt(i);
			pRecord = pRow->GetRecord();
			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(0));
			strValue = pItem->GetValue();
			pair<__int64, CString> pairTemp;
			pairTemp.first = _tstoi64(strValue);

			pItem = reinterpret_cast<CXTPReportRecordItemText*>(pRecord->GetItem(1));
			strValue = pItem->GetValue();
			pairTemp.second = strValue;

			pPS->push_back(pairTemp);
		}
	}
}

void CNewPatientView::OnReportDropSPC(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	//m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;
}

void CNewPatientView::OnReportDropBP(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	//m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;


}
void CNewPatientView::OnReportDropPC(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	///m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;

}
void CNewPatientView::OnReportDropPS(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	//m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;

}
void CNewPatientView::OnReportDropSBP(NMHDR *pNotifyStruct, LRESULT *pResult)
{
	XTP_NM_REPORTDRAGDROP *pItemNotify = reinterpret_cast<XTP_NM_REPORTDRAGDROP *>(pNotifyStruct);

	//m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedSPC = FALSE;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	int nSelectIndex = pItemNotify->pTargetRecord->GetIndex();
	//m_nSelectedIndexSPC = nSelectIndex;

}


void CNewPatientView::OnReportKeyDownSPC(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	LPNMKEY lpNMKey = (LPNMKEY)pNotifyStruct;
	
	//if (!GetReportCtrl().GetFocusedRow())
	//	return;

	int nSelectedIndex = m_lcScheduledProcCode.GetFocusedRow()->GetIndex();
	
	//m_nSelectedIndexSPC = nSelectedIndex;
	
	m_bClickedSPC = TRUE;

	if (lpNMKey->nVKey == VK_RETURN)
	{
		;
	}
}
void CNewPatientView::OnReportKeyDownBP(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	LPNMKEY lpNMKey = (LPNMKEY)pNotifyStruct;

	//if (!GetReportCtrl().GetFocusedRow())
	//	return;

	int nSelectedIndex = m_lcBodyPart.GetFocusedRow()->GetIndex();
	
	m_nSelectedIndexBP = nSelectedIndex;

	m_bClickedBP = TRUE;

	if (lpNMKey->nVKey == VK_RETURN)
	{
		;
	}
}

void CNewPatientView::OnReportKeyDownSBP(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	LPNMKEY lpNMKey = (LPNMKEY)pNotifyStruct;

	//if (!GetReportCtrl().GetFocusedRow())
	//	return;

	int nSelectedIndex = m_lcSubBodyPart.GetFocusedRow()->GetIndex();

	m_nSelectedIndexSBP = nSelectedIndex;

	m_bClickedSBP = TRUE;

	if (lpNMKey->nVKey == VK_RETURN)
	{
		;
	}
}

void CNewPatientView::OnReportKeyDownPC(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	LPNMKEY lpNMKey = (LPNMKEY)pNotifyStruct;

	//if (!GetReportCtrl().GetFocusedRow())
	//	return;

	int nSelectedIndex = m_lcProcedure.GetFocusedRow()->GetIndex();

	m_nSelectedIndexPC = nSelectedIndex;

	m_bClickedPC = TRUE;


	if (lpNMKey->nVKey == VK_RETURN)
	{
		;
	}
}
void CNewPatientView::OnReportKeyDownPS(NMHDR * pNotifyStruct, LRESULT * /*result*/)
{
	LPNMKEY lpNMKey = (LPNMKEY)pNotifyStruct;

	//if (!GetReportCtrl().GetFocusedRow())
	//	return;

	int nSelectedIndex = m_lcProcedureSteps.GetFocusedRow()->GetIndex();

	m_nSelectedIndexPS = nSelectedIndex;

	m_bClickedPS = TRUE;

	if (lpNMKey->nVKey == VK_RETURN)
	{
		;
	}
}

void CNewPatientView::RefreshBP()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	if (pFBM->GetBodyPart(L"") == TRUE)
	{
		UpdateBP();
	}
	else
	{
		UniTrace(L"RefreshBP:Fail to get bodypart");
	}
}

void CNewPatientView::OnCbnSelectList()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nSel = m_cbSelectList.GetCurSel();
	if (nSel == 0)
	{
		m_nSelectedList = ps_type::PROCEDURESTEP;
		m_btnAddProcPS.EnableWindow(FALSE);
		m_btnUpdatePC.EnableWindow(TRUE);
		m_btnDelPS.EnableWindow(TRUE);
		m_edPC.EnableWindow(FALSE);
	}
	else if (nSel == 1)
	{
		m_nSelectedList = ps_type::PROCEDURE;
		m_btnAddProcPS.EnableWindow(TRUE);
		m_btnUpdatePC.EnableWindow(FALSE);
		m_btnDelPS.EnableWindow(TRUE);
		m_edPC.EnableWindow(TRUE);
	}
	else if (nSel == 2)
	{
		m_nSelectedList = ps_type::SUB_BODYPART;
		m_btnAddProcPS.EnableWindow(TRUE);
		m_btnUpdatePC.EnableWindow(FALSE);
		m_btnDelPS.EnableWindow(TRUE);
		m_edPC.EnableWindow(TRUE);
	}
	else if (nSel == 3)
	{
		m_nSelectedList = ps_type::BODYPART;
		m_btnAddProcPS.EnableWindow(TRUE);
		m_btnUpdatePC.EnableWindow(FALSE);
		m_btnDelPS.EnableWindow(TRUE);
		m_edPC.EnableWindow(TRUE);
	}
	else if (nSel == 3)
	{
		m_nSelectedList = ps_type::SCHEDULEDPROC;
		m_btnAddProcPS.EnableWindow(FALSE);
		m_btnUpdatePC.EnableWindow(FALSE);
		m_btnDelPS.EnableWindow(FALSE);
		m_edPC.EnableWindow(TRUE);
	}
}

__int64 CNewPatientView::GetCurSelKey(int nType)
{
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	__int64 nKey = 0;

	switch (nType)
	{
	case ps_type::BODYPART:
		pRows = m_lcBodyPart.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexBP);
		
		break;
	case ps_type::PROCEDURE:
		pRows = m_lcProcedure.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexPC);
		break;
	case ps_type::PROCEDURESTEP:
		pRows = m_lcProcedureSteps.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexPS);
		break;
	case ps_type::SCHEDULEDPROC:
		pRows = m_lcScheduledProcCode.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexSPC);
		break;
	case ps_type::SUB_BODYPART:
		pRows = m_lcSubBodyPart.GetRows();
		pRow = pRows->GetAt(m_nSelectedIndexSBP);
		break;
	default:
		break;
	}
	if (pRow != NULL)
	{
		pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
		strKey = pItem->GetValue();
		nKey = _tstoi64(strKey);
	}
	else
		nKey = -1;
	

	return nKey;
}

BOOL CNewPatientView::ClearAllInput()
{
	m_edACN.SetWindowTextW(L"");
	m_edAge.SetWindowTextW(L"");
	m_edBDate.SetWindowTextW(L"");
	m_edPID.SetWindowTextW(L"");
	m_edPName.SetWindowTextW(L"");
	m_edRPhy.SetWindowTextW(L"");
	m_edSDesc.SetWindowTextW(L"");
	m_edSearchSPC.SetWindowTextW(L"");
	m_edSex.SetWindowTextW(L"");
	m_edSearchSPC.SetWindowTextW(L"");
	m_edPC.SetWindowTextW(L"");
	m_edACN.Invalidate();
	m_edAge.Invalidate();
	m_edBDate.Invalidate();
	m_edPID.Invalidate();
	m_edPName.Invalidate();
	m_edRPhy.Invalidate();
	m_edSDesc.Invalidate();
	m_edSearchSPC.Invalidate();
	m_edSex.Invalidate();
	m_edSearchSPC.Invalidate();
	m_edPC.Invalidate();
	for (int i = 0; i < m_vRectPatInfoInput.size(); i++)
	{
		InvalidateRect(m_vRectPatInfoInput[i]);
	}
	//InvalidateRect(m_rtSearchConditionInput);
	//InvalidateRect();
	
	//Invalidate(FALSE);
	return TRUE;
}

BOOL CNewPatientView::PrepareCapture()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CPatient* pPatient = new CPatient;
	CPatient* pPatExist = NULL;
	CString strAcn, strRPhy, strStudyDesc, strValue, strTemp;

	// Get demographic information
	 m_edPID.GetWindowTextW(pPatient->m_strPatientID);
	 m_edPName.GetWindowTextW(pPatient->m_strPatientName);
	 m_edACN.GetWindowTextW(strAcn);
	 m_edSex.GetWindowTextW(strTemp);
	 if (strTemp.GetLength() > 0)
	 {
		 if (strTemp.MakeUpper() == L"M" || strTemp.MakeUpper() == L"F")
		 {
			 pPatient->m_strSex = strTemp.MakeUpper();
		 }
		 else
		 {
			 AfxMessageBox(L"Please check 'Sex' is not correct");
			 delete pPatient;
			 return FALSE;
		 }
	 }
	 
	 m_edAge.GetWindowTextW(strTemp);
	 if (strTemp.GetLength() > 0)
	 {
		 int nAge = _tstoi(strTemp);
		 if (nAge > -1 && nAge < 150)
		 {
			 pPatient->m_strAge = strTemp;
		 }
		 //else
		 //{
			// AfxMessageBox(L"Please check 'Age' is not correct");
			// delete pPatient;
			// return FALSE;
		 //}
	 }
	 m_edRPhy.GetWindowTextW(strRPhy);
	 //m_edSDesc.GetWindowTextW(strStudyDesc);
	 m_edBDate.GetWindowTextW(pPatient->m_strBirthdate);

	 if (pPatient->m_strBirthdate.GetLength() < 1)
	 {
		 AfxMessageBox(L"Please check 'Birthdate' is not correct or is empty");
		 delete pPatient;
		 return FALSE;
	 }
	 else
	 {
		 CString strValidate;
		 strValidate = ValidateBirthdate(pPatient->m_strBirthdate);
		 if (strValidate.GetLength() < 1)
		 {
			 AfxMessageBox(L"Please check 'Birthdate' is not correct or is empty");
			 delete pPatient;
			 return FALSE;
		 }
		 if (pPatient->m_strAge.IsEmpty())
		 {
			 pPatient->m_strAge = CalPatientAge(pPatient->m_strBirthdate);
		 }
		 pPatient->m_strBirthdate = strValidate;
	 }


	 // Get procedure information
	 CXTPReportRecord  *pRecord;
	 CXTPReportRecordItemText *pItem;
	 CXTPReportRows *pRows = NULL;
	 CXTPReportRow* pRow = NULL;

	 // Create
	 CStudy* pStudy = BuildStudy(pPatient);
	 if (pStudy != NULL)
	 {
		 BuildSeries(pStudy);
	 }
	 else
	 {
		 delete pPatient;
		 return FALSE;
	 }
	
	 CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));

	 // Add to Patient Manager
	 CPatientManager* pPatMan = NULL;
	 pPatMan = pBox->GetPatientList(PAT_TYPE::PACT);
	 if (pPatMan->AddPatient(pPatient) == TRUE)
	 {
		 // Link CPatient and CStudy
		 // Added
		 pPatient->AddStudy(pStudy);
		 pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pPatient);
		 pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pStudy);
	 }
	 else
	 {
		 // Link CPatient and CStudy
		 pPatExist = pPatMan->GetPatient(pPatient->m_strPatientID);
		 pPatExist->AddStudy(pStudy);
		 delete pPatient;
		 pPatient = pPatExist;
		 pCapWnd->m_pCaptureBaseWnd->AddStudyWnd(pStudy);
	 }
	 
	 pCapWnd->m_pProcessWnd->m_pCaptureProcessFrame->m_pImageProcessView->SetSeries(pStudy->GetSeries(0));
	 pCapWnd->m_pCaptureStatusWnd->SetStudy(pStudy);
	 
	 //pCapWnd->m_pCaptureStatusWnd->SetStudyWnd(pStudyWnd);

	// Close Dummy
	 pCapWnd->m_pCaptureBaseWnd->ClosePatient(L"DUMMY");
	 ((CMainFrame*)AfxGetMainWnd())->m_pWorklistFrame->ShowWindow(SW_HIDE);
	return TRUE;
}

CStudy* CNewPatientView::BuildStudy(CPatient*  pPatient)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CStudy* pStudy = new CStudy;
	CString strAcn;

	m_edACN.GetWindowTextW(strAcn);
	
	pStudy->Initialize();

	COleDateTime Datetime;
	CString strDate, strTime, strDateTime;
	Datetime = COleDateTime::GetCurrentTime();
	//strDate.Fromat(Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	strDateTime.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strDate.Format(_T("%04d%02d%02d"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay());
	strTime.Format(_T("%02d%02d%02d"), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	pStudy->m_StudyContent.m_nStudyKey = 100000000 + (pBox->m_nIndexStudyKey++);
	pStudy->m_StudyContent.m_strPatientID = pPatient->m_strPatientID;
	pStudy->m_StudyContent.m_strPatientName = pPatient->m_strPatientName;
	pStudy->m_StudyContent.m_strPatientSex = pPatient->m_strSex;
	pStudy->m_StudyContent.m_strPatientBirthDate = pPatient->m_strBirthdate;
	pStudy->m_StudyContent.m_strPatientAge = pPatient->m_strAge;
	pStudy->m_StudyContent.m_strStudyInstanceUID = pBox->GenStudyInstanceUID();
	//pStudy->m_StudyContent.m_strModality = pBox->m_strModality;

	if (pBox->m_pUserProfile->m_BD.m_strModalityCode.GetLength() > 0)
	{
		pStudy->m_StudyContent.m_strModality = pBox->m_pUserProfile->m_BD.m_strModalityCode;
	}
	else
		pStudy->m_StudyContent.m_strModality = pBox->m_strModality;

	pStudy->m_StudyContent.m_strAccessNo = strAcn;
	pStudy->m_StudyContent.m_strStudyDesc = GetSPCName(); // proc code
	//pStudy->m_StudyContent.m_strBodyPart = GetCurBodyPart(); // body part
	if (m_bUseStudyDescAsBodyPart == TRUE)
	{
		CString strFirstDesc, strTemp;
		strTemp = pStudy->m_StudyContent.m_strStudyDesc.Left(pStudy->m_StudyContent.m_strStudyDesc.Find(L' '));
		strFirstDesc = strTemp.Trim(L' ');
		pStudy->m_StudyContent.m_strBodyPart = strFirstDesc; // body part
	}
	else
		pStudy->m_StudyContent.m_strBodyPart = L""; // body part

	pStudy->m_StudyContent.m_strStudyDttm = strDateTime;
	int nSeriesNum = GetPSNum();
	pStudy->m_StudyContent.m_nImageCount = nSeriesNum;
	pStudy->m_StudyContent.m_nSeriesCount = nSeriesNum;
	pStudy->m_StudyContent.m_nStudyLevel = STS_MWL;
	
	if (nSeriesNum == 0 || pPatient->m_strPatientID.IsEmpty() || strAcn.IsEmpty() || pPatient->m_strPatientName.IsEmpty() 
		|| pPatient->m_strSex.IsEmpty() || pPatient->m_strAge.IsEmpty())
	{
		AfxMessageBox(L"필요 정보가 누락되었습니다.");
		delete pStudy;
		return NULL;
	}

	return pStudy;
}

CSeries* CNewPatientView::BuildSeries(CStudy* pStudy)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CSeries* pSeries = NULL;
	CString strUID;
	int nCount = GetPSNum();
	for (int i = 0; i < nCount; i++)
	{
		pSeries = new CSeries;
		pSeries->Initialize();

		pSeries->m_SeriesContent.m_nSeriesKey = 200000000 + (pBox->m_nIndexSeriesKey++);
		pSeries->m_SeriesContent.m_nSeriesNo = 100 * (i + 1);
		pSeries->m_SeriesContent.m_nStudyKey = pStudy->m_StudyContent.m_nStudyKey;
		pSeries->m_SeriesContent.m_strSeriesDttm = pStudy->m_StudyContent.m_strStudyDttm;

		strUID.Format(L"%s.%d", pBox->GenSeriesInstanceUID(pStudy->m_StudyContent.m_strStudyInstanceUID), i + 1);
		pSeries->m_SeriesContent.m_strSeriesInstanceUID = strUID;
		pSeries->m_SeriesContent.m_nImageCount = 1;
		pSeries->m_SeriesContent.m_strSeriesDesc = GetPS(i);
		pSeries->m_SeriesContent.m_strModality = pStudy->m_StudyContent.m_strModality;
		*(pSeries->m_pProc) = *(pBox->GetProcM()->GetProc(pSeries->m_SeriesContent.m_strSeriesDesc));
		pSeries->SetImageProcessingParameters(TRUE);
		if (i == 0)
		{
			pSeries->m_bCurImageReceive = TRUE;
		}
		CImageObject* pIO = BuildImageObject(pSeries, i);
		BuildImageAttribute(pIO, i);
		pStudy->AddSeries(pSeries);
	}
	return pSeries;
}

CImageObject*		CNewPatientView::BuildImageObject(CSeries* pSeries, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = NULL;
	pImageObject = new CImageObject;

	pImageObject->m_ObjectContent.m_nObjectKey = 300000000 + (pBox->m_nIndexObjectKey++);
	pImageObject->m_ObjectContent.m_nStudyKey = pSeries->m_SeriesContent.m_nStudyKey;
	pImageObject->m_ObjectContent.m_nSeriesKey = pSeries->m_SeriesContent.m_nSeriesKey;
	pImageObject->m_ObjectContent.m_nImageKey = 400000000 + (pBox->m_nIndexImageKey++);;
	pImageObject->m_ObjectContent.m_strSOPInstanceUID = pBox->GenSOPInstanceUID(pSeries->m_SeriesContent.m_strSeriesInstanceUID, nIndex);
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_strFilename = L"";
	pImageObject->m_ObjectContent.m_strObjectPath = L"";
	pImageObject->m_ObjectContent.m_strVolumeCode = L"";
	pImageObject->m_ObjectContent.m_nVolCode = 0;
	pImageObject->m_ObjectContent.m_strModality = pSeries->m_SeriesContent.m_strModality;
	pImageObject->m_ObjectContent.m_strFullPath = L"";
	pImageObject->m_ObjectContent.m_nImageNo = 1;

	pSeries->AddImageObject(pImageObject);
	
	return pImageObject;
}

CImageObject*		CNewPatientView::BuildImageAttribute(CImageObject* pIO, int nIndex)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CImageObject* pImageObject = pIO;

	//pImageObject->m_ObjectContent.m_nImageKey = pImageObject->m_ObjectContent.m_nImageKey;
	pImageObject->m_ObjectContent.m_nImageNo = nIndex;
	pImageObject->m_ObjectContent.m_strImageDttm = L"";
	pImageObject->m_ObjectContent.m_strPhotometricInterpret = pBox->m_ImageSpec.m_strPhotometricInterpret;
	pImageObject->m_ObjectContent.m_nWindowCenter = pBox->m_ImageSpec.m_nWindowCenter;
	pImageObject->m_ObjectContent.m_nWindowWidth = pBox->m_ImageSpec.m_nWindowWidth;
	pImageObject->m_ObjectContent.m_fPixelSpacingX = pBox->m_ImageSpec.m_fPixelSpacingX;
	pImageObject->m_ObjectContent.m_fPixelSpacingY = pBox->m_ImageSpec.m_fPixelSpacingY;
	pImageObject->m_ObjectContent.m_nBitAllocated = pBox->m_ImageSpec.m_nBitAllocated;
	pImageObject->m_ObjectContent.m_nBitStored = pBox->m_ImageSpec.m_nBitStored;
	pImageObject->m_ObjectContent.m_nHighBit = pBox->m_ImageSpec.m_nHighBit;
	pImageObject->m_ObjectContent.m_nSamplePerPixel = pBox->m_ImageSpec.m_nSamplePerPixel;
	pImageObject->m_ObjectContent.m_nNoFrame = 1;
	pImageObject->m_ObjectContent.m_strImagePosition = L"";
	pImageObject->m_ObjectContent.m_strImageOrientation = L"";
	pImageObject->m_ObjectContent.m_fSliceThickness = 0.0;
	pImageObject->m_ObjectContent.m_strAnnotation = L"";
	pImageObject->m_ObjectContent.m_nKeyMark = 0;
	pImageObject->m_ObjectContent.m_nUserControl = 0;

	return pImageObject;
}

//m_edACN;
//m_edAge;
//m_edBDate;
//m_edPID;
//m_edPName;
//m_edRPhy;
//m_edSDesc;
//m_edSearchSPC;
//m_edSex;
//m_edSearchSPC;
//m_edPC.SetEditType;

BOOL CNewPatientView::Emergency()
{
	OnBtnGenAcn();
	m_edAge.SetWindowTextW(L"39");
	m_edBDate.SetWindowTextW(L"1980-01-24");
	OnBtnGenPID();
	m_edPName.SetWindowTextW(L"John Doe");
	m_edRPhy.SetWindowTextW(L"");
	m_edSDesc.SetWindowTextW(L"");
	m_edSex.SetWindowTextW(L"M");
	for (int i = 0; i < m_vRectPatInfoInput.size(); i++)
	{
		InvalidateRect(m_vRectPatInfoInput[i]);
	}
	//InvalidateRect(m_vRectGen[0]);
	//InvalidateRect(m_vRectGen[1]);
	//InvalidateRect(m_vRectGen[2]);
	//InvalidateRect(m_vRectGen[3]);
	//InvalidateRect(m_vRectGen[4]);
	//InvalidateRect(m_vRectGen[5]);
	//InvalidateRect(m_vRectGen[6]);
	//InvalidateRect(m_vRectGen[7]);

	return TRUE;
}

void CNewPatientView::OnBtnGenAcn()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strAcn, strPrefix;
	//Sleep(100);
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();

	srand(GetTickCount());
	//int nRandom = 0;
	//nRandom = rand();
	//strAcn.Format(L"ACN%08d", nRandom);
	strAcn.Format(L"V%04d%02d%02d%02d%02d%02d", dateTime.GetYear(), dateTime.GetMonth(), dateTime.GetDay(), dateTime.GetHour(), dateTime.GetMinute(), dateTime.GetSecond());
	m_edACN.SetWindowTextW(strAcn);
	InvalidateRect(m_vRectPatInfoInput[0]);
}


void CNewPatientView::OnBtnGenPID()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strAcn, strPrefix;
	Sleep(100);
	srand(GetTickCount());
	int nRandom = 0;
	nRandom = rand();
	strAcn.Format(L"PID%08d", nRandom);
	m_edPID.SetWindowTextW(strAcn);
	InvalidateRect(m_vRectPatInfoInput[1]);
}

CString CNewPatientView::GetCurBodyPart()
{
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CString strBodyPart;
	
	pRows = m_lcBodyPart.GetRows();
	pRow = pRows->GetAt(m_nSelectedIndexBP);
	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
	strBodyPart = pItem->GetValue();
	
	return strBodyPart;
}


BOOL CNewPatientView::SetCurBodyPart(CString strBodyPart)
{
	CString strKey;
	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;
	CString strSelectedBodyPart;

	pRows = m_lcBodyPart.GetRows();

	int nCount = pRows->GetCount();
	//m_nSelectedIndexBP
	for (int i = 0; i < nCount; i++)
	{
		pRow = pRows->GetAt(i);
		pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
		strSelectedBodyPart = pItem->GetValue();
		if (strSelectedBodyPart.CompareNoCase(strBodyPart) == 0) // same string
		{
			pRows->SetFocusedRowIndex(i);
			m_nSelectedIndexBP = i;
			return TRUE;
		}
	}
	return FALSE;
}

int		CNewPatientView::GetPSNum()
{
	CXTPReportRows *pRows = NULL;
	int nCount = 0;
	pRows = m_lcProcedureSteps.GetRows();
	nCount = pRows->GetCount();
	return nCount;
}

CString CNewPatientView::GetSPCName()
{
	CXTPReportRows *pRows = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	CString strSPCName;
	int nIndex = 0;

	pRows = m_lcScheduledProcCode.GetRows();
	nIndex = pRows->GetFocusedRowIndex();
	
	CXTPReportRow* pRow = pRows->GetFocusedRow();
	m_edSDesc.GetWindowTextW(strSPCName);
	if (strSPCName.IsEmpty())
	{
		if (pRow != NULL)
		{
			pRecord = pRow->GetRecord();
			pItem = (CXTPReportRecordItemText*)pRecord->GetItem(2);
			strSPCName = pItem->GetValue();
			m_bUseStudyDescAsBodyPart = FALSE;
		}
		else
		{
			pRows = m_lcProcedureSteps.GetRows();
			int nCount = pRows->GetCount();
			for (int i = 0; i < nCount; i++)
			{
				pRow = pRows->GetAt(i);
				pRecord = pRow->GetRecord();
				pItem = (CXTPReportRecordItemText*)pRecord->GetItem(1);
				strSPCName += pItem->GetValue() + L"/";
				m_bUseStudyDescAsBodyPart = TRUE;
			}
		}
	}
	else
	{
		m_bUseStudyDescAsBodyPart = FALSE;
	}
	
	strSPCName.TrimRight(L"/");
	return strSPCName;
}

CString		CNewPatientView::GetPS(int nIndex)
{
	CXTPReportRows *pRows = NULL;
	CXTPReportRecord  *pRecord = NULL;
	CXTPReportRecordItemText *pItem = NULL;
	CXTPReportRow* pRow = NULL;
	CString strValue;
		
	pRows = m_lcProcedureSteps.GetRows();
	pRow = pRows->GetAt(nIndex);
	pRecord = pRow->GetRecord();
	pItem = (CXTPReportRecordItemText*) pRecord->GetItem(1);

	strValue = pItem->GetValue();
	
	return strValue;
}

BOOL CNewPatientView::ClearSPC()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	pBox->m_pUserProfile->m_vPairSPC.clear();
	m_lcScheduledProcCode.ResetContent();
	m_lcScheduledProcCode.Populate();
	return TRUE;
}

void CNewPatientView::OnBtnAddProcDlgSpcNp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strSPC, strSPDesc, strBodyPart, strTemp;
	
	BOOL bSame = FALSE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	vector<CSpc>* pSPC = NULL;
	pSPC = &(pBox->m_pUserProfile->m_vPairSPC);

	CAddProcDlg dlg;
	if (dlg.DoModal() == IDOK)
	{
		strSPC = dlg.m_strProcCode;
		strSPDesc = dlg.m_strProcDesc;

		if (strSPC.GetLength() > 0)
		{
			//bSame = IsThereSameString(pSPC, strSPC);

			//if (bSame == FALSE) // add at end of list
			{
				CString strBodyPart = GetCurBodyPart();
				if (pFBM->InsertScheduledProcedureCode(strSPC, strSPDesc, strBodyPart) == TRUE)
				{
					if (pFBM->GetScheduledProcedureCode(L"") == TRUE)
					{
						UpdateSPC();
					}
					else
					{
						UniTrace(L"Fail to get SPC");
					}
				}
				else
				{
					UniTrace(L"Fail to Insert SPC");
				}

				m_edSearchSPC.SetFocus();
			}
			//else // Just Return
			//{
			//	UniTrace(L"Same SPC is existing");
			//	return;
			//}
		}
		else if (dlg.m_vProcCodeAndDesc.size() > 0)
		{
			int nSize = dlg.m_vProcCodeAndDesc.size();
			for (int i = 0; i < nSize; i++)
			{
				strSPC = dlg.m_vProcCodeAndDesc[i].first;
				strSPDesc = dlg.m_vProcCodeAndDesc[i].second;
				if (strSPC.GetLength() > 0)
				{
					//bSame = IsThereSameString(pSPC, strSPC);

					//if (bSame == FALSE) // add at end of list
					//{
						//CString strBodyPart = GetCurBodyPart();
						if (pFBM->InsertScheduledProcedureCode(strSPC, strSPDesc, L"") == TRUE)
						{
							if (pFBM->GetScheduledProcedureCode(L"") == TRUE)
							{
								UpdateSPC();
							}
							else
							{
								UniTrace(L"Fail to get SPC");
							}
						}
						else
						{
							UniTrace(L"Fail to Insert SPC");
						}


					//}
					//else // Just Return
					//{
					//	UniTrace(L"Same SPC is existing");
					//	//return;
					//}
				}
			}
			m_edSearchSPC.SetFocus();
		}
	}
}


CString CNewPatientView::ValidateBirthdate(CString strBirthdate)
{
	CString strReturn, strYear, strMonth, strDay;
	int nYear=0, nMonth=0, nDay = 0;
	if (strBirthdate.GetLength() == 10)
	{
		strYear = strBirthdate.Left(4);
		strMonth = strBirthdate.Mid(5, 2);
		strDay = strBirthdate.Right(2);

		nYear = _tstoi(strYear);
		nMonth = _tstoi(strMonth);
		nDay = _tstoi(strDay);

		if ((nYear > 1900 && nYear < 2200) && (nMonth > 0 && nMonth < 13) && (nDay > 0 && nDay < 32))
		{
			strReturn = strBirthdate;
		}
	}
	else if (strBirthdate.GetLength() == 8)
	{ 
		strYear = strBirthdate.Left(4);
		strMonth = strBirthdate.Mid(4, 2);
		strDay = strBirthdate.Right(2);

		nYear = _tstoi(strYear);
		nMonth = _tstoi(strMonth);
		nDay = _tstoi(strDay);
		
		if ((nYear > 1900 && nYear < 2200) && (nMonth > 0 && nMonth < 13) && (nDay > 0 && nDay < 32))
		{
			strReturn.Format(L"%s-%s-%s",strYear, strMonth, strDay);
		}
	}
	return strReturn;
}

CString CNewPatientView::CalPatientAge(CString strBirthdate)
{
	COleDateTime dateTime;
	dateTime = COleDateTime::GetCurrentTime();

	CString strReturn, strYear, strMonth, strDay;
	int nYear = 0, nMonth = 0, nDay = 0, nAge = 0;
	if (strBirthdate.GetLength() == 10)
	{
		strYear = strBirthdate.Left(4);
		strMonth = strBirthdate.Mid(5, 2);
		strDay = strBirthdate.Right(2);

		nYear = _tstoi(strYear);
		nMonth = _tstoi(strMonth);
		nDay = _tstoi(strDay);

		nAge = dateTime.GetYear() - nYear;
		if (dateTime.GetMonth() - nMonth > 0)
		{
			;// nAge is ok
		}
		else if (dateTime.GetMonth() - nMonth == 0)
		{
			if (dateTime.GetDay() - nDay >= 0)
			{
				;// nAge is ok.
			}
			else
			{
				nAge -= 1;
			}
		}
		else
		{
			nAge -= 1;
		}
	}
	else if (strBirthdate.GetLength() == 8)
	{
		strYear = strBirthdate.Left(4);
		strMonth = strBirthdate.Mid(4, 2);
		strDay = strBirthdate.Right(2);

		nYear = _tstoi(strYear);
		nMonth = _tstoi(strMonth);
		nDay = _tstoi(strDay);
		nAge = dateTime.GetYear() - nYear;
		if (dateTime.GetMonth() - nMonth > 0)
		{
			;// nAge is ok
		}
		else if (dateTime.GetMonth() - nMonth == 0)
		{
			if (dateTime.GetDay() - nDay >= 0)
			{
				;// nAge is ok.
			}
			else
			{
				nAge -= 1;
			}
		}
		else
		{
			nAge -= 1;
		}
	}

	strReturn.Format(L"%d", nAge);
	
	return strReturn;
}