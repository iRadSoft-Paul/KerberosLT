#pragma once
#include "XTToolkitPro.h"
//#include "definition.h"
// CDisplayRecord command target

class CDisplayRecord : public CXTPReportRecord
{
	DECLARE_DYNAMIC(CDisplayRecord)

public:
	CDisplayRecord();

	BOOL AddDisplayColumnText(CString strColumn);
	BOOL AddDisplayColumnIcon(CString strColumn, int nIndex);
	// Construct record object from detailed values on each field for worklist, 7 item
	//CDisplayRecord(CString strPatientID, CString strPatientName, CString strSex, int nAge, CString strBodyPart, CString strStudyDttm, CString strProcedure, CString strModality);
	//CDisplayRecord(CString strTag, CString strTagName, CString strVR, CString strVM, CString strLength, CString strValue);
	// Clean up internal objects
	virtual ~CDisplayRecord();

	// Create record fields using empty values
	virtual void CreateItems();
	//operation
	// Overridden callback method, where we can customize any drawing item metrics.
	virtual void GetItemMetrics(XTP_REPORTRECORDITEM_DRAWARGS* pDrawArgs, XTP_REPORTRECORDITEM_METRICS* pItemMetrics);
	virtual void DoPropExchange(CXTPPropExchange *pPX);
	// Set message as read
	BOOL SetRead(BOOL bRead);
protected:
	DECLARE_MESSAGE_MAP()
};

