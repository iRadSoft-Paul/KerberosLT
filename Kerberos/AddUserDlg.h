#pragma once
#include "afxwin.h"


// CAddUserDlg 대화 상자입니다.


class CAddUserDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddUserDlg)

public:
	CAddUserDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddUserDlg();

	CString m_strUserID;
	CString m_strUserPwd;
	CString m_strUserName;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_USER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edUserID;
	CEdit m_edUserPwd;
	CEdit m_edUserName;
	afx_msg void OnOk();
	virtual BOOL OnInitDialog();
};
