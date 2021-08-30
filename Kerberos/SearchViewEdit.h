#pragma once
#include "afxwin.h"
#include "SearchView.h"


// CSearchViewEdit 폼 뷰입니다.
class CEditFrame;
class CUniAttManager;
class CUniWorklistFrame;
class CExamListViewEdit;
class CThumbView;
class CSearchViewEdit : public CFormView
{
	DECLARE_DYNCREATE(CSearchViewEdit)

protected:
	CSearchViewEdit();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CSearchViewEdit();

public:
	CEditFrame* m_pWorklistFrame;
	CFont m_FontInput;
	CFont m_FontButton;
	CString m_strFontInputName;
	float m_fFontHeight;
	float m_fFontHeightBtn;
	BOOL m_bInitialize;
	CStringArray m_arrSearchCondition;

	vector<CRect> m_vBtnRect;
	CRect m_rtBtnDateRange;
	CRect m_rtBtnStudyStatus;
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

	int m_nViewLoc;
	CButton* m_pBtnCheckSearchDeleted;
	CRect m_rtCheckSearchDeleted;
	// Method
	void CalBtnRect();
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
	void SetViewLoc(int nLoc);
	int   GetViewLoc() { return m_nViewLoc; };
	void SetFocusWnd();
	
	CExamListViewEdit* GetExamListVEditL();
	CExamListViewEdit* GetExamListVEditR();
	CThumbView* GetThumbVL();
	CThumbView* GetThumbVR();
	void SetFocusTimer();

	void OnBtnMatch();

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SEARCH_VIEW_EDIT };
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
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	CXTPComboBox m_cbSearchType1;
	CUniEdit m_edSearchType1;
	CDatePickerCombo m_cbSearchDateFrom;
	CDatePickerCombo m_cbSearchDateTo;
	CXTPButton m_btnSearch;
	CXTPButton m_btnCapture;
	CXTPButton m_btnClear;
	CStaticVisual2012Dark m_stDash;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnInitialUpdate();
	afx_msg void OnBtnSearch();
	afx_msg void OnBtnCapture();
	afx_msg void OnBtnClear();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
};


