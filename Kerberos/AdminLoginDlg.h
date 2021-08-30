#pragma once
#include "afxwin.h"


// CAdminLoginDlg 대화 상자입니다.

class CAdminLoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAdminLoginDlg)

public:
	CAdminLoginDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAdminLoginDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOGIN_ADMIN };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnOk();
	CEdit m_edAdminPwd;
	CEdit m_edAdminPwdCur;
};
