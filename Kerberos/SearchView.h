#pragma once
#include "WorklistIconButton.h"
#include "afxwin.h"
#include "DatePickerCombo.h"
#include "StaticVisual2012Dark.h"

#include "UniEdit.h"
#include "UniButton.h"

#include <XTToolkitPro.h>   // Codejock Software Components
#include <vector>

using namespace std;

const int gapBtn = 5;
const int MAX_SEARCH_COMBO = 8;
const int SEARCH_GENERAL = 0;
const int SEARCH_DATA_CONTROL = 1;

enum searchCond
{
	PID			= 2300,
	PNAME		= 2301,
	ACN			= 2302,
	PBIRTH		= 2303,
	BPART		= 2304,
	MD			= 2305,
	SDESC		= 2306
};

// CSearchView 폼 뷰입니다.
class CUniAttManager;
class CUniWorklistFrame;
class CThumbView;
class CExamListView;
class CSearchView : public CFormView
{
	DECLARE_DYNCREATE(CSearchView)

protected:
	CSearchView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CSearchView();

public:
	CUniWorklistFrame* m_pWorklistFrame;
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


	int m_nSearchFilterOrder[MAX_SEARCH_COMBO];
	CUniAttManager* m_pUniAttManager;
	BOOL m_bInitialFocus;
	int m_nInitialFocus;
	int m_nSearchViewType;
	int m_nSearchComboNo;
	int m_nExamStatus;
	// Method
	void LayoutSearchControls();
	static int CallbackNotify(int nBtnID, void* pBtnPack);
	void CreateBtn();
	void ClearBtn();
	void Search(CString strQuery);
	CString BuildPartialQuery(int nID, CString strValue);
	CString DateChecker(CString strDate);
	int			DateSplitterCheck(CString strDate, CString strSplitter);
	BOOL	CheckAvailableYear(CString strYear);
	BOOL	CheckAvailableDate(CString strDate);
	BOOL	CheckAvailableMonth(CString strMonth);
	CString  GetYear(CString strDate, CString strSplitter);
	CString  GetMonth(CString strDate, CString strSplitter);
	CString  GetDate(CString strDate, CString strSplitter);
	void SendTabMsg();
	void SetFocusWnd();
	CExamListView* GetExamListV();
	CThumbView* GetThumbV();

	BOOL ApplyDefaultSearchLevel();
	BOOL ApplyDefualtSearchDuration();
	void SetFocusTimer();

	void TestSearch();
	void RunTestSearch();
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SEARCH_VIEW };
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
	virtual void OnInitialUpdate();
	CXTPComboBox m_cbSearchCondition1;
	CXTPComboBox m_cbSearchCondition2;
	CUniEdit m_edSearchCondition1;
	CUniEdit m_edSearchCondition2;
	CWorklistIconButton m_btnSearch;
	CWorklistIconButton m_btnCapture;
	CWorklistIconButton m_btnClear;
	CDatePickerCombo m_cbDateFrom;
	CDatePickerCombo m_cbDateTo;
	CStaticVisual2012Dark m_stTo;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnBtnSearch();
	afx_msg void OnBtnCapture();
	afx_msg void OnBtnClear();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


