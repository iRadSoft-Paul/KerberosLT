#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "tinyxml2.h"

using namespace std;


// CCaptureControlView 폼 뷰입니다.
class CCaptureControlFrame;
class CCaptureControlView : public CFormView
{
	DECLARE_DYNCREATE(CCaptureControlView)

protected:
	CCaptureControlView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CCaptureControlView();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CAPTURE_CONTROL_FRAME };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

	CCaptureControlFrame* m_pControlFrame;

	CFont m_FontDigit;
	CFont m_FontUnit;
	LOGFONT m_lFontList;
	//int m_nSelectedIndex;

	COLORREF m_bkCol, m_outLineCol;
	int m_nOutline;

	CString m_strKV, m_strmA, m_strms, m_strmAs;
	float m_fKV, m_fMA, m_fMS, m_fMAS, m_fFontHeight;
	void DrawBasicWnd(CPaintDC* pDC);
	BOOL LoadExposeXml(CString strPath);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CXTPEdit m_edKV;
	//CEdit m_edKV;
	CXTPEdit m_edMA;
	CXTPEdit m_edMAS;
	CXTPEdit m_edMS;

	CXTPSpinButtonCtrl m_spKV;
	CXTPSpinButtonCtrl m_spMA;
	CXTPSpinButtonCtrl m_spMAS;
	CXTPSpinButtonCtrl m_spMS;

	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual void OnInitialUpdate();
	afx_msg void OnPaint();
	afx_msg void OnDeltaposSpKv(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpMa(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpMas(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpMs(NMHDR *pNMHDR, LRESULT *pResult);
	CStatic m_stKV;
	CStatic m_stMA;
	CStatic m_stMAS;
	CStatic m_stMS;
	CXTPButton m_btnReady;
	CXTPButton m_btnShot;
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnBtnShot();
	afx_msg void OnBtnReady();
	afx_msg LRESULT OnExposeUpdate(WPARAM wParam, LPARAM lParam);
	//UINT OnExposeUpdate(WPARAM wParam, LPARAM lParam);;
};


