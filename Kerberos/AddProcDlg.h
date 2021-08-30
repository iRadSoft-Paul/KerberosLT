#pragma once
#include "afxwin.h"

using namespace std;
// CAddProcDlg 대화 상자입니다.

class CAddProcDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddProcDlg)

public:
	CAddProcDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddProcDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_PROC_CODE };
#endif
	CString m_strProcCode;
	CString m_strProcDesc;
	vector<pair<CString, CString>> m_vProcCodeAndDesc;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	CEdit m_edProcCodeAdd;
	CEdit m_edProcDescAdd;
	afx_msg void OnBtnImportProcCode();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CXTPButton m_btnOK;
	CXTPButton m_btnCancel;
	CXTPButton m_btnImportProcCode;
};
