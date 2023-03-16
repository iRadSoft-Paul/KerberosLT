// AddProcedureDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AddProcedureDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"
#include <stdlib.h>

// CAddProcedureDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddProcedureDlg, CDialogEx)

CAddProcedureDlg::CAddProcedureDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADD_PROC, pParent)
{
	m_fFontHeight = 20.0;
	m_strFontInputName = L"Tahoma";

	m_nSelectedIndexPC = 0;
	m_nSelectedIndexBP = 0;
	m_nSelectedIndexPS = 0;
	m_nSelectedIndexSBP = 0;
	//m_nSelectedList = 0;

	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = FALSE;
	m_bClickedSBP = FALSE;

	m_bChangeProc = FALSE;
	m_bStitchingProc = FALSE;
}

CAddProcedureDlg::~CAddProcedureDlg()
{
	m_FontList.DeleteObject();
	m_FontButton.DeleteObject();
}

void CAddProcedureDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_BODYPART_AP, m_edBodyPartAp);
	DDX_Control(pDX, IDC_ED_PROCEDURE_AP, m_edProcedureAp);
	DDX_Control(pDX, IDC_AP_BODYPART, m_stBodyPartAp);
	DDX_Control(pDX, IDC_AP_PROC, m_stProcedureAp);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_ADD_PROC_BP_LIST, m_lcBodyPart);
	DDX_Control(pDX, IDC_ADD_PROC_PC_LIST, m_lcProcedure);
	DDX_Control(pDX, IDC_ADD_PROC_SEL_PROC_LIST, m_lcProcedureSteps);
	DDX_Control(pDX, IDC_ADD_PROC_SUB_BP_LIST, m_lcSubBodyPart);
	DDX_Control(pDX, IDC_AP_SEL_PROC, m_stApSelProc);
	DDX_Control(pDX, IDC_AP_SUB_BODY_PART, m_stApSubBodyPart);
	DDX_Control(pDX, IDC_BTN_ADD_SEL_PROC, m_btnAddSelProc);
	DDX_Control(pDX, IDC_BTN_DEL_SEL_PROC, m_btnDelSelProc);
}


BEGIN_MESSAGE_MAP(CAddProcedureDlg, CDialogEx)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_NOTIFY(NM_CLICK, IDC_ADD_PROC_BP_LIST, OnReportItemClickBP)
	ON_NOTIFY(NM_CLICK, IDC_ADD_PROC_SUB_BP_LIST, OnReportItemClickSBP)
	ON_NOTIFY(NM_CLICK, IDC_ADD_PROC_PC_LIST, OnReportItemClickPROC)
	ON_NOTIFY(NM_CLICK, IDC_ADD_PROC_SEL_PROC_LIST, OnReportItemClickPS)
	
	ON_BN_CLICKED(IDC_BTN_ADD_SEL_PROC, &CAddProcedureDlg::OnBtnAddSelProc)
	ON_BN_CLICKED(IDC_BTN_DEL_SEL_PROC, &CAddProcedureDlg::OnBtnDelSelProc)
END_MESSAGE_MAP()


// CAddProcedureDlg 메시지 처리기입니다.


HBRUSH CAddProcedureDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


BOOL CAddProcedureDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	pBox->m_pUserProfile->m_vPairPSAdd.clear();

	m_FontInput.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	m_stApSelProc.ShowWindow(SW_HIDE);
	m_stBodyPartAp.ShowWindow(SW_HIDE);
	m_stApSubBodyPart.ShowWindow(SW_HIDE);
	m_stProcedureAp.ShowWindow(SW_HIDE);
	//m_stBodyPartAp.SetText(L"BodyPart : ");
	//m_stProcedureAp.SetText(L"Procedure : "); 
	m_edBodyPartAp.ShowWindow(SW_HIDE);
	m_edBodyPartAp.SetFont(&m_FontInput);
	m_edProcedureAp.SetFont(&m_FontInput);
	m_edProcedureAp.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnOK.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCancel.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnAddSelProc.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnDelSelProc.SetTheme(xtpControlThemeVisualStudio2012Dark);


	m_lcBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcBodyPart.AddColumn(new CXTPReportColumn(1, L"Body Part", 250));
	m_lcProcedure.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcProcedure.AddColumn(new CXTPReportColumn(1, L"Procedures", 250));
	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcProcedureSteps.AddColumn(new CXTPReportColumn(1, L"Procedure Steps", 250));
	m_lcSubBodyPart.AddColumn(new CXTPReportColumn(0, L"Key", 30))->SetVisible(FALSE);
	m_lcSubBodyPart.AddColumn(new CXTPReportColumn(1, L"Sub-Body Part", 250));
	//m_behavior = xtpReportBehaviorCodejockDefault;

	m_FontList.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_FontList.GetLogFont(&m_lFontList);

	m_lcBodyPart.AllowSort(TRUE);
	m_lcBodyPart.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcSubBodyPart.AllowSort(TRUE);
	m_lcSubBodyPart.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcProcedure.AllowSort(TRUE);
	m_lcProcedure.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcProcedureSteps.EnableDragDrop(_T("Proceduresteps"), xtpReportAllowDrag | xtpReportAllowDrop | xtpReportAllowDragMove);
	//	m_lcProcedureSteps.GetReportHeader()->AllowColumnSort(TRUE);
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

	UpdateData(FALSE);

	RefreshBP();

	if (m_bChangeProc)
	{
		SetWindowTextW(L"Change Procedures");
		m_btnOK.SetWindowTextW(L"CHANGE");
	}
	if (m_bStitchingProc)
	{
		m_bChangeProc = TRUE;
		SetWindowTextW(L"Select Stitching Procedure Name");
		m_btnOK.SetWindowTextW(L"Go to Stitching");
	}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

CString CAddProcedureDlg::GetProcedure()
{
	return m_strProcedure;
}

CString CAddProcedureDlg::GetBodyPart()
{
	return m_strBodyPart;
}

void CAddProcedureDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
}


void CAddProcedureDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_edBodyPartAp.GetWindowTextW(m_strBodyPart);
	
	m_edProcedureAp.GetWindowTextW(m_strProcedure);

	pBox->m_pUserProfile->m_vPairPSAdd.clear();

	if (m_bChangeProc)
	{
		CString strKey, strContent;
		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;
		__int64 nKey = 0;
		pRows = m_lcProcedureSteps.GetRows();

		if (pRows->GetCount() == 1)
		{
			pRow = pRows->GetAt(0);
			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strKey = pItem->GetValue();
			nKey = _tstoi64(strKey);
			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
			strContent = pItem->GetValue();

			pair<__int64, CString> pairTemp;
			pairTemp.first = nKey;
			pairTemp.second = strContent;

			pBox->m_pUserProfile->m_vPairPSAdd.clear();
			pBox->m_pUserProfile->m_vPairPSAdd.push_back(pairTemp);
			m_strChangedProcedure = strContent;
		}
		else
		{
				AfxMessageBox(L"Please select procedure!!");
				return;
		}
	}
	else
	{
		CString strKey, strContent;
		CXTPReportRecord  *pRecord;
		CXTPReportRecordItemText *pItem;
		CXTPReportRows *pRows = NULL;
		CXTPReportRow* pRow = NULL;
		__int64 nKey = 0, nCount = 0;
		pRows = m_lcProcedureSteps.GetRows();

		nCount = pRows->GetCount();
		for (int i = 0; i < nCount; i++)
		{
			pRow = pRows->GetAt(i);
			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
			strKey = pItem->GetValue();
			nKey = _tstoi64(strKey);
			pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
			strContent = pItem->GetValue();

			pair<__int64, CString> pairTemp;
			pairTemp.first = nKey;
			pairTemp.second = strContent;

			pBox->m_pUserProfile->m_vPairPSAdd.push_back(pairTemp);

		}
		if(nCount < 1)
		{
			AfxMessageBox(L"Please select procedure!!");
			return;
		}
	}
	CDialogEx::OnOK();
}


void CAddProcedureDlg::OnReportItemClickBP(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	//m_nSelectedList = ps_type::BODYPART;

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
	if (pFBM->GetSubBodyPartList(nKey) == TRUE)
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

void CAddProcedureDlg::OnReportItemClickSBP(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	//m_nSelectedList = ps_type::BODYPART;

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

	if (pFBM->GetProcedureLinkedBP(nKey) == TRUE)
	{
		UpdatePC();
	}
}

void CAddProcedureDlg::OnReportItemClickPROC(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	//m_nSelectedList = ps_type::PROCEDURE;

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

	if (m_bChangeProc == FALSE)
	{
		pBox->m_pUserProfile->m_vPairPSAdd.push_back(pairTemp);
	}
	else
	{
		pBox->m_pUserProfile->m_vPairPSAdd.clear();
		pBox->m_pUserProfile->m_vPairPSAdd.push_back(pairTemp);
		m_strChangedProcedure = strContent;
	}

	UpdatePS();
}

void CAddProcedureDlg::OnReportItemClickPS(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;

	//m_nSelectedList = ps_type::PROCEDURESTEP;
	m_bClickedPC = FALSE;
	m_bClickedBP = FALSE;
	m_bClickedPS = TRUE;
	m_bClickedSBP = FALSE;

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	m_nSelectedIndexPS = nSelectIndex;

}


// Data to UI
void CAddProcedureDlg::UpdateBP()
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
void CAddProcedureDlg::UpdateSBP()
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

void CAddProcedureDlg::UpdatePC()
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

void CAddProcedureDlg::UpdatePS()
{
	m_lcProcedureSteps.ResetContent();

	CString strKey, strContent;
	CUniDataBox* pBox = NULL;

	pBox = CUniDataBox::GetInstance();
	vector<pair<__int64, CString>>* pPS = NULL;

	pPS = &(pBox->m_pUserProfile->m_vPairPSAdd);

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


void CAddProcedureDlg::RefreshBP()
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

void CAddProcedureDlg::OnBtnAddSelProc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strProcAdd;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	m_edProcedureAp.GetWindowTextW(strProcAdd);

	pair<__int64, CString> pairTemp;
	pairTemp.first = -1; pairTemp.second = strProcAdd;

	pBox->m_pUserProfile->m_vPairPSAdd.push_back(pairTemp);
	
	UpdatePS();
}


void CAddProcedureDlg::OnBtnDelSelProc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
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

		pRows = m_lcProcedureSteps.GetRows();

		if (pRows == NULL) return;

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

void CAddProcedureDlg::RetrievePS()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	pBox = CUniDataBox::GetInstance();
	CString strValue;
	//if (m_nSelectedList == ps_type::PROCEDURESTEP)
	//{
		vector<pair<__int64, CString>>* pPS = NULL;
		pPS = &(pBox->m_pUserProfile->m_vPairPSAdd);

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
	//}
}