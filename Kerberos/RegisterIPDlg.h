#pragma once
#include "afxwin.h"


// CRegisterIPDlg 대화 상자입니다.

class CRegisterIPDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CRegisterIPDlg)

public:
	CRegisterIPDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CRegisterIPDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_REGISTER_IP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CString m_strAlias;
	CEdit m_edRegisterAlias;
	afx_msg void OnBtnOk();
};
