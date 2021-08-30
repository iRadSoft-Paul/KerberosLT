#pragma once
#include "afxwin.h"


// CLoginLicenseDlg 대화 상자입니다.

class CLoginLicenseDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLoginLicenseDlg)

public:
	CLoginLicenseDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLoginLicenseDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOGIN_LICENSE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edSystemKey;
	CEdit m_edLicenseKey;
	afx_msg void OnBtnLicVerify();
	afx_msg void OnBtnLicReset();
	afx_msg void OnOk();
	virtual BOOL OnInitDialog();
};
