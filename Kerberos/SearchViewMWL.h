#pragma once
#include "WorklistIconButton.h"
#include "DatePickerCombo.h"
#include "StaticVisual2012Dark.h"

#include "UniEdit.h"
#include "UniButton.h"

#include <XTToolkitPro.h>   // Codejock Software Components
#include <vector>
#include "afxwin.h"

using namespace std;

const int gapBtnMWL = 5;
const int MAX_SEARCH_COMBO_MWL = 6;
const int SEARCH_GENERAL_MWL = 0;
const int SEARCH_DATA_CONTROL_MWL = 1;

// CSearchViewMWL 폼 뷰입니다.
class CFindQuery;
class CUniAttManager;
class CModalityWorklistFrame;
class CStudyManager;
class CSearchViewMWL : public CFormView
{
	DECLARE_DYNCREATE(CSearchViewMWL)

protected:
	CSearchViewMWL();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CSearchViewMWL();

public:
	CModalityWorklistFrame* m_pWorklistFrame;
	CFont m_FontInput;
	CFont m_FontButton;
	CString m_strFontInputName;
	float m_fFontHeight;
	float m_fFontHeightBtn;
	BOOL m_bInitialize;
	CStringArray m_arrSearchCondition;

	vector<CRect> m_vBtnRect;


	CUniButton* m_pBtnDateRange;
	CUniButton* m_pBtnStudyStatus;
	CUniButtonFactory m_UniBtnFac;
	//vector<CUniButton*> m_vUniBtn;
	vector<CXTPButton*> m_vUniBtn;


	int m_nSearchFilterOrder[MAX_SEARCH_COMBO_MWL];
	CUniAttManager* m_pUniAttManager;
	BOOL m_bInitialFocus;
	int m_nInitialFocus;
	int m_nSearchViewType;
	int m_nSearchComboNo;
	int m_nExamStatus;

	int m_nCurAutoSearch;
	BOOL m_bAutoSearchStarted;
	BOOL m_bSearching;
	// Method
	void LayoutSearchControls();
	static int CallbackNotify(int nBtnID, void* pBtnPack);
	void CreateBtn();
	void ClearBtn();
	void Search(CString strQuery);
	void FindQuery(CFindQuery* pFindQuery);
	CString BuildPartialQuery(int nID, CString strValue);
	CString DateCheckerMWL(CString strDate);
	int			DateSplitterCheck(CString strDate, CString strSplitter);
	BOOL	CheckAvailableYear(CString strYear);
	BOOL	CheckAvailableDate(CString strDate);
	BOOL	CheckAvailableMonth(CString strMonth);
	CString  GetYear(CString strDate, CString strSplitter);
	CString  GetMonth(CString strDate, CString strSplitter);
	CString  GetDate(CString strDate, CString strSplitter);

	void SendTabMsg();
	void SetFocusWnd();
	BOOL ApplyDefualtSearchDuration();
	void SetFocusTimer();
	void SearchTimer();

	void RegisterMWL(CStudyManager* pExamList);

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SEARCH_VIEW_MWL };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	CXTPComboBox m_cbSearchMWLType1;
	CXTPComboBox m_cbSearchMWLType2;
	CUniEdit m_edSearchMWLType1;
	CUniEdit m_edSearchMWLType2;
	CDatePickerCombo m_cbSearchMWLDateTo;
	CDatePickerCombo m_cbSearchMWLDateFrom;
	CWorklistIconButton m_btnCapture;
	CWorklistIconButton m_btnSearch;
	CWorklistIconButton m_btnClear;
	afx_msg void OnBtnSearch();
	afx_msg void OnBtnCapture();
	afx_msg void OnBtnClear();
	CStaticVisual2012Dark m_stToMWL;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


