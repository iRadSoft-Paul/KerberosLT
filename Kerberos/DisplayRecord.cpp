#include "stdafx.h"
#include "DisplayRecord.h"


#include "stdafx.h"
//#include "UniView.h"
#include "DisplayRecord.h"


// CDisplayRecord

IMPLEMENT_DYNAMIC(CDisplayRecord, CCmdTarget)

CDisplayRecord::CDisplayRecord()
{
	//	CreateItems();
}

BOOL CDisplayRecord::AddDisplayColumnText(CString strColumn)
{
	CXTPReportRecordItemText* pRecordItemText = NULL;
	if (strColumn.GetLength())
	{
		pRecordItemText = new CXTPReportRecordItemText(strColumn);
		pRecordItemText->SetTextColor(COLORREF(RGB(240, 240, 240)));
		//pRecordItemText->SetBackgroundColor(COLORREF(RGB(240, 0, 0)));
		pRecordItemText->SetAlignment(xtpColumnTextVCenter | xtpColumnTextCenter);
		AddItem(pRecordItemText);
		return TRUE;
	}
	return FALSE;
}
BOOL CDisplayRecord::AddDisplayColumnIcon(CString strColumn, int nIndex)
{
	CXTPReportRecordItemText* pRecordItemIcon = NULL;
	if (strColumn.GetLength())
	{
		pRecordItemIcon = new CXTPReportRecordItemText(strColumn);
		pRecordItemIcon->SetIconIndex(nIndex);
		pRecordItemIcon->SetTooltip(strColumn);
		pRecordItemIcon->SetTextColor(COLORREF(RGB(240, 240, 240)));
		pRecordItemIcon->SetAlignment(xtpColumnTextVCenter | xtpColumnTextCenter);
		AddItem(pRecordItemIcon);
		return TRUE;
	}

	return FALSE;
}
CDisplayRecord::~CDisplayRecord()
{
}


BEGIN_MESSAGE_MAP(CDisplayRecord, CCmdTarget)
END_MESSAGE_MAP()

// Create record fields using empty values
void CDisplayRecord::CreateItems()
{
	AddItem(new CXTPReportRecordItemText(_T(""))); // patient id
	AddItem(new CXTPReportRecordItemText(_T(""))); // patient name
	AddItem(new CXTPReportRecordItemText(_T(""))); // sex
	AddItem(new CXTPReportRecordItemText(_T(""))); // body part
	AddItem(new CXTPReportRecordItemText(_T(""))); // study dttm
	AddItem(new CXTPReportRecordItemText(_T(""))); // procedure
	AddItem(new CXTPReportRecordItemText(_T(""))); // modality
}
// Operation
// Overridden callback method, where we can customize any drawing item metrics.
void CDisplayRecord::GetItemMetrics(XTP_REPORTRECORDITEM_DRAWARGS* pDrawArgs, XTP_REPORTRECORDITEM_METRICS* pItemMetrics)
{
	//pDrawArgs->pItem->SetTextColor(COLORREF(RGB(255, 255, 255)));
	//pItemMetrics->pFont = pDrawArgs->pControl->GetPaintManager()->GetTextFont();
	//pItemMetrics->pFont = &pDrawArgs->pControl->GetPaintManager()->m_xtpFontBoldText;
	//pItemMetrics->clrForeground = COLORREF(RGB(255, 255, 255));
	//CXTPReportRecord::GetItemMetrics(pDrawArgs, pItemMetrics);
}
void CDisplayRecord::DoPropExchange(CXTPPropExchange *pPX)
{

}

// CDisplayRecord message handlers
BOOL CDisplayRecord::SetRead(BOOL bRead)
{
	BOOL bUpdate = FALSE;

	/*if (m_pItemIcon->m_bRead != bRead)
	{
		bUpdate = TRUE;
		m_pItemIcon->m_bRead = bRead;
		m_pItemIcon->UpdateReadIcon();
	}*/

	return bUpdate;
}