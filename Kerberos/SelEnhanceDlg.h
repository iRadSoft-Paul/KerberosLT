#pragma once
#include "afxwin.h"


// CSelEnhanceDlg 대화 상자입니다.

class CSelEnhanceDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSelEnhanceDlg)

public:
	CSelEnhanceDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSelEnhanceDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SEL_ENHANCE	};
#endif
	CString m_strSelDefault;
	CString m_strSel1st;
	CString m_strSel2nd;
	CString m_strSel3rd;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cbSel1St;
	CComboBox m_cbSel2nd;
	CComboBox m_cbSel3rd;
	CComboBox m_cbSelDefault;
	CEdit m_edSel1st;
	CEdit m_edSel2nd;
	CEdit m_edSel3rd;
	CEdit m_edSelDefault;
	afx_msg void OnOk();
	virtual BOOL OnInitDialog();
	afx_msg void OnSelchangeDefault();
	afx_msg void OnSelchange1st();
	afx_msg void OnSelchange2nd();
	afx_msg void OnSelchange3rd();
};
