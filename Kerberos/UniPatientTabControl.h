#pragma once
#include "XTToolkitPro.h"


class CUniPatientTabControl : public CXTPTabControl
{
public:
	CUniPatientTabControl();
	~CUniPatientTabControl();

	BOOL DeleteAllTabItem();
	BOOL DeleteAllSelectedPatientTabItem(CString strPatientID);
	BOOL CloseCurPatient();

	BOOL ClosePatient(int nIndex);
	BOOL ClosePatient(CString strPID);
	
	
	BOOL DeleteActivePatient(CString strPID);
	void RefreshPatientWndSize();
	int GetPatientNum();

	void PageUpDown(BOOL bUP);
	void GetItemMetrics(CSize* lpszNormal, CSize* lpszMin /*= NULL*/, CSize* lpszMax /*= NULL*/) const
	{
		if (lpszMin) *lpszMin = CSize(50, 30);
	}
	virtual void DrawTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl);
	virtual BOOL DrawParentBackground(CDC* pDC,	CRect rc);
	virtual void OnItemClick(CXTPTabManagerItem* pItem);
	virtual void OnNavigateButtonClick(UINT nID);
	virtual void OnNavigateButtonClick(CXTPTabManagerNavigateButton* pButton);
	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();

};

