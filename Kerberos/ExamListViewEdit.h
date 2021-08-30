#pragma once


#include <XTToolkitPro.h>
#include <vector>
#include <deque>
#include "afxwin.h"

#define MAX_ATT 30

using namespace std;

// CExamListViewEdit 폼 뷰입니다.
class CUniAttManager;
class CStudy;
class CSeries;
class CImageObject;
class CEditFrame;
class CThumbView;
class CSearchViewEdit;
class CExamListViewEdit : public CFormView
{
	DECLARE_DYNCREATE(CExamListViewEdit)

protected:
	CExamListViewEdit();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CExamListViewEdit();

public:
	CEditFrame* m_pWorklistFrame;

	CXTPReportColumn* m_pReportColumn[MAX_ATT];
	CXTPReportControl m_wndExamList;

	CFont m_Font;
	LOGFONT m_lFont;

	float m_fFontHeight;
	CString m_strFontName;

	int m_nStudyAttributeOrder[MAX_ATT];
	int m_nUseAttNum;
	BOOL m_bInitialUpdated;

	int m_nViewLoc;

	CUniAttManager* m_pUniAttManager;

	__int64 m_nCurSelectedStudyKey;
	deque<CStudy*> m_dequeExamOpen;

	void UpdateView(int nLoc);
	
	void SetViewLoc(int nLoc);
	int   GetViewLoc() { return m_nViewLoc; }; // 0 is left, 1 is right

	CThumbView* GetThumbVL();
	CThumbView* GetThumbVR();
	CSearchViewEdit* GetSearchVEditL();
	CSearchViewEdit* GetSearchVEditR();

	void LoadThumbnail(CStudy* pStudy);
	BOOL DeleteExam();
	XTPReportLineStyle GetReportLineStyle(int nStyle);

	vector<__int64> CheckOnlySelectedExam();
	BOOL EditInfo(BOOL bPermanent = FALSE);
	BOOL CreateNewExam();
	BOOL Copy();
	BOOL Paste();
	BOOL CheckSelectedExam();
	BOOL CheckSelectedExamMatch();
	BOOL BuildExam(CStudy* pStudy);
	BOOL PrepareStudy(CStudy* pStudy);
	BOOL PrepareMatch(CStudy* pStudy);

	CSeries*				BuildSeries(CStudy* pStudy);
	CImageObject*		BuildImageObject(CSeries* pSeries, int nIndex = -1);
	CImageObject*		BuildImageAttribute(CImageObject* pIO, int nIndex = -1);

	CStudy* BuildStudyMWL(CStudy* pStudy);
	CSeries* BuildSeriesMWL(CStudy* pStudy, vector<pair<__int64, CString>>& proc);
	CImageObject*		BuildImageObjectMWL(CSeries* pSeries, int nIndex);
	CImageObject*		BuildImageAttributeMWL(CImageObject* pIO, int nIndex);
	
	void SelectRow(__int64 nStudyKey);
	void OnSelectReportItemClick();
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_EXAMLIST_VIEW_EDIT };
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
	afx_msg void OnReportItemRClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemDBClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnChangeStatusOrder();
	afx_msg void OnChangeStatusExam();
	afx_msg void OnChangeStatusSent();
	afx_msg void OnChangeStatusSentFail();
};


