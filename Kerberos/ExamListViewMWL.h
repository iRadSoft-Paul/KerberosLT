#pragma once

#include <XTToolkitPro.h>
#include <vector>
#include <deque>
#include "afxwin.h"

#define MAX_ATT 30

using namespace std;

// CExamListView 폼 뷰입니다.
class CModalityWorklistFrame;
class CUniAttManager;
class CStudy;
class CSeries;
class CImageObject;
class CBuildExamArgMWL
{
public:
	CModalityWorklistFrame* m_pWorklistFrm;
	CStudy* m_pStudy;
	CBuildExamArgMWL();
	~CBuildExamArgMWL();
};

// CExamListViewMWL 폼 뷰입니다.
class CStudyWnd;
class CSearchViewMWL;
class CExamListViewMWL : public CFormView
{
	DECLARE_DYNCREATE(CExamListViewMWL)

protected:
	CExamListViewMWL();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CExamListViewMWL();

public:
	CModalityWorklistFrame* m_pWorklistFrame;
	CXTPReportColumn* m_pReportColumn[MAX_ATT];
	//CXTPOfficeBorder<CXTPReportControl, false> m_wndExamList;
	CXTPReportControl m_wndExamList;

	CFont m_Font;
	LOGFONT m_lFont;

	float m_fFontHeight;
	CString m_strFontName;

	int m_nStudyAttributeOrder[MAX_ATT];
	int m_nUseAttNum;
	BOOL m_bInitialUpdated;

	CUniAttManager* m_pUniAttManager;

	__int64 m_nCurSelectedStudyKey;
	deque<CStudy*> m_dequeExamOpen;

	void UpdateView();
	void UpdateViewMWL();

	BOOL CheckSelectedExam();
	BOOL					BuildExam(CStudy* pStudy);
	CStudy*				BuildStudy(CStudy* pStudy);
	CSeries*				BuildSeries(CStudy* pStudy, vector<pair<__int64, CString>>& proc);
	CImageObject*		BuildImageObject(CSeries* pSeries, int nIndex = -1);
	CImageObject*		BuildImageAttribute(CImageObject* pIO, int nIndex = -1);
	
	XTPReportLineStyle GetReportLineStyle(int nStyle);

	vector<__int64> CheckOnlySelectedExam();
	BOOL EditInfo(BOOL bPermanent = FALSE);
	CSearchViewMWL* GetSearchV();
	CStudyWnd* GetStudyWndInCurPatient(BOOL bFirst = TRUE);
	void CorrectStudyDttm(CStudy* pStudy);
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_EXAMLIST_VIEW_MWL };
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
	virtual void OnInitialUpdate();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnReportItemDBClick(NMHDR * pNotifyStruct, LRESULT * result);
};


