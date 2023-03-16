#pragma once
#include "afxwin.h"
#include <XTToolkitPro.h>   // Codejock Software Components

const int nCaptureProcessHeight = 400;
const int nBtnHeight = 40;
// CCaptureProcessView 폼 뷰입니다.
class CStudy;
class CStudyWnd;
class CSeries;
class CCaptureProcessFrame;
class CCaptureProcessView : public CFormView
{
	DECLARE_DYNCREATE(CCaptureProcessView)

protected:
	CCaptureProcessView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CCaptureProcessView();

public:
	CCaptureProcessFrame* m_pProcessFrame;
	CXTPReportControl m_lcProcedureSteps;
	CRect					m_rtProcedureSteps, m_rtProcedureStepsOutline;
	CRect m_rtUp, m_rtDown, m_rtAdd, m_rtDel;

	CFont m_FontButton;
	CFont m_FontList;
	LOGFONT m_lFontList;
	int m_nSelectedIndex;

	COLORREF m_bkCol, m_outLineCol;
	int m_nOutline;

	void UpdateView();
	void DrawBasicWnd(CPaintDC* pDC);
	void CalRect();
	BOOL m_bInitialized;

	CStudy* m_pStudy;
	CStudyWnd* m_pStudyWnd;
	BOOL SetStudy(CStudy* pStudy);
	BOOL SetStudyWnd(CStudyWnd* pStudyWnd);
	BOOL SetCurProcedure(CSeries* pCurSeries);
public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CAPTUREPROCESSVIEW };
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
	CXTPButton m_btnCapUp;
	CXTPButton m_btnCapDown;
	CXTPButton m_btnCapAdd;
	CXTPButton m_btnCapDel;

	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnReportItemClick(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportDrop(NMHDR *pNotifyStruct, LRESULT *pResult);

	virtual void OnInitialUpdate();
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	afx_msg void OnBtnReady();
};


