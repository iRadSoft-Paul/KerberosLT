// AssignImageProcessingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AssignImageProcessingDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"

// CAssignImageProcessingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAssignImageProcessingDlg, CDialogEx)

CAssignImageProcessingDlg::CAssignImageProcessingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ASSIGN_IP, pParent)
{
	m_fFontHeight = 20.0;
	m_strFontInputName = L"Tahoma";
}

CAssignImageProcessingDlg::~CAssignImageProcessingDlg()
{
	m_FontList.DeleteObject();
	m_FontButton.DeleteObject();
}

void CAssignImageProcessingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDOK, m_btnAssignImageProcessing);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDC_ASSIGN_IP, m_lcImageProcessing);
}


BEGIN_MESSAGE_MAP(CAssignImageProcessingDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAssignImageProcessingDlg::OnBtnAssignImageProcessing)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_NOTIFY(NM_CLICK, IDC_ASSIGN_IP, OnReportItemClickIP)
END_MESSAGE_MAP()


// CAssignImageProcessingDlg 메시지 처리기입니다.


void CAssignImageProcessingDlg::OnBtnAssignImageProcessing()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	if (m_strAlias.GetLength() > 0)
	{
		AddProcedureToAlias(m_strAlias);
	}

	CDialogEx::OnOK();
}


BOOL CAssignImageProcessingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_FontInput.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	m_FontList.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_FontList.GetLogFont(&m_lFontList);

	m_btnAssignImageProcessing.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCancel.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_lcImageProcessing.AddColumn(new CXTPReportColumn(0, L"Alias", 100));
	m_lcImageProcessing.AddColumn(new CXTPReportColumn(1, L"Assigned Procedure", 300));

	m_lcImageProcessing.AllowSort(TRUE);
	m_lcImageProcessing.GetReportHeader()->AllowColumnSort(TRUE);

	m_lcImageProcessing.ModifyStyle(0, WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_TABSTOP);;
	m_lcImageProcessing.GetReportHeader()->AllowColumnRemove(FALSE);
	m_lcImageProcessing.GetPaintManager()->m_bUseColumnTextAlignment = TRUE;
	m_lcImageProcessing.GetPaintManager()->SetColumnStyle(xtpReportColumnFlat);
	m_lcImageProcessing.SetTheme(xtpReportThemeVisualStudio2012Dark);
	m_lcImageProcessing.GetPaintManager()->SetTextFont(m_lFontList);
	m_lcImageProcessing.GetPaintManager()->SetCaptionFont(m_lFontList);

	UpdateList();

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CAssignImageProcessingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CAssignImageProcessingDlg::OnPaint()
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

	dc.SelectObject(poldbrush);
}

void CAssignImageProcessingDlg::OnReportItemClickIP(NMHDR * pNotifyStruct, LRESULT * result)
{
	XTP_NM_REPORTRECORDITEM* pItemNotify = (XTP_NM_REPORTRECORDITEM*)pNotifyStruct;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (!pItemNotify->pRow || !pItemNotify->pColumn)
		return;

	int nSelectIndex = pItemNotify->pRow->GetIndex();

	CXTPReportRecord  *pRecord;
	CXTPReportRecordItemText *pItem;
	CXTPReportRows *pRows = NULL;
	CXTPReportRow* pRow = NULL;

	__int64 nKey = 0;
	pRows = m_lcImageProcessing.GetRows();
	pRow = pRows->GetAt(nSelectIndex);

	if (pRows == NULL || pRow == NULL) return;

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(0);
	m_strAlias = pItem->GetValue();

	pItem = (CXTPReportRecordItemText*)pRow->GetRecord()->GetItem(1);
	m_strProcedures = pItem->GetValue();

}


void CAssignImageProcessingDlg::UpdateList()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_lcImageProcessing.ResetContent();

	CString strAlias, strProcedures;

	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en;
		en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];

		strAlias = en->strAlias;
		strProcedures = en->strProc;

		CXTPReportRecord *pRecord = m_lcImageProcessing.AddRecord(new CXTPReportRecord());

		CXTPReportRecordItemText *pItemAlias = new CXTPReportRecordItemText(strAlias);
		CXTPReportRecordItemText *pItemProcedures = new CXTPReportRecordItemText(strProcedures);

		pRecord->AddItem(pItemAlias);
		pRecord->AddItem(pItemProcedures);
	}
	m_lcImageProcessing.Populate();
	UpdateData(FALSE);

}

void CAssignImageProcessingDlg::AddProcedureToAlias(CString strAlias)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en;
		en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];

		if (en->strAlias == strAlias)
		{
			pBox->m_pUserProfile->m_ID.m_vIEnhance[i]->strProc += (m_strProcedureName + L"|");
			break;
		}
	}
}