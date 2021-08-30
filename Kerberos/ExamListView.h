#pragma once
#include <XTToolkitPro.h>
#include <vector>
#include <deque>
#include "afxwin.h"

#define MAX_ATT 30

using namespace std;

// CExamListView 폼 뷰입니다.
class CUniWorklistFrame;
class CUniAttManager;
class CStudy;
class CSeries;
class CImageObject;
class CBuildExamArg
{
public:
	CUniWorklistFrame* m_pWorklistFrm;
	CStudy* m_pStudy;
	CBuildExamArg();
	~CBuildExamArg();
};
class CSearchView;
class CThumbView;
class CExamListView : public CFormView
{
	DECLARE_DYNCREATE(CExamListView)

protected:
	CExamListView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CExamListView();

public:
	CUniWorklistFrame* m_pWorklistFrame;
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
	CSearchView* GetSearchV();
	CThumbView* GetThumbV();
	
	void LoadThumbnail(CStudy* pStudy);

	BOOL CheckSelectedExam();
	BOOL BuildExam(CStudy* pStudy);
	BOOL DeleteExam(BOOL bPermanent = FALSE);
	XTPReportLineStyle GetReportLineStyle(int nStyle);

	BOOL EditInfo(BOOL bPermanent = FALSE);

	vector<__int64> CheckOnlySelectedExam();
	BOOL PrepareStudy(CStudy* pStudy);
	CSeries*				BuildSeries(CStudy* pStudy);
	CImageObject*		BuildImageObject(CSeries* pSeries, int nIndex = -1);
	CImageObject*		BuildImageAttribute(CImageObject* pIO, int nIndex = -1);
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_EXAM_LIST_VIEW };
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
	afx_msg void OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemDBClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemRClick(NMHDR * pNotifyStruct, LRESULT * result);
	virtual void OnInitialUpdate();
	void SetDummyHeaderAndData();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnChangeStatusOrdered();
	afx_msg void OnChangeStatusExam();
	afx_msg void OnChangeStatusSent();
	afx_msg void OnChangeStatusSentFail();
};

