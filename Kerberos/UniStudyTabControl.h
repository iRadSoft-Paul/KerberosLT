#pragma once
#include "XTToolkitPro.h"

class CUniStudyTabControl : public CXTPTabControl
{
public:
	CUniStudyTabControl();
	~CUniStudyTabControl();
	BOOL DeleteAllTabItem();
	BOOL DeleteAllSelectedPatientTabItem(CString strPatientID);
	BOOL CloseCurStudy();
	BOOL CloseCurPatientStudy(CString strPatientID);
	BOOL CloseStudy(int nIndex);
	BOOL CloseStudy(__int64 nStudyKey);
	BOOL DeleteActiveStudy(__int64 nStudyKey);
	void RefreshStudySize();
	int GetStudyNum();
	void KillPlayTimer();
	void PageUpDown(BOOL bUP);
	void GetItemMetrics(CSize* lpszNormal, CSize* lpszMin /*= NULL*/, CSize* lpszMax /*= NULL*/) const
	{
		if (lpszMin) *lpszMin = CSize(50, 30);
	}
	virtual void DrawTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl);
	virtual BOOL DrawParentBackground(CDC* pDC, CRect rc);
	virtual void OnItemClick(CXTPTabManagerItem* pItem);
	virtual void OnNavigateButtonClick(UINT nID);
	virtual void OnNavigateButtonClick(CXTPTabManagerNavigateButton* pButton);
	virtual void DrawNavigateButton(
		CDC* pDC,
		CXTPTabManagerNavigateButton* pButton,
		CRect& rc
	);

	DECLARE_MESSAGE_MAP()
	afx_msg void OnDestroy();
};

