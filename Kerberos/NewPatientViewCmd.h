#pragma once

#include <vector>
#include "afxwin.h"
using namespace std;
const int gap_btn = 10;
const int num_btn = 3;
const int height_btn = 50;
#include <XTToolkitPro.h>   // Codejock Software Components

// CNewPatientViewCmd 폼 뷰입니다.
class CNewPatientFrame;
class CNewPatientView;
class CNewPatientViewCmd : public CFormView
{
	DECLARE_DYNCREATE(CNewPatientViewCmd)

protected:

	CNewPatientViewCmd();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CNewPatientViewCmd();
public:
	CNewPatientFrame* m_pNewPatientFrame;
	BOOL m_bInitialized;

	vector<CRect> m_vRectBtn;
	CFont m_FontBtn;
	
	void CalBtnRect();
public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_NEWPATIENT_CMD };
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
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	CXTPButton m_btnCapture;
	CXTPButton m_btnClear;
	CXTPButton m_btnEmergency;
	afx_msg void OnBtnCapture();
	afx_msg void OnBtnClear();
	afx_msg void OnBtnEmergency();
};


