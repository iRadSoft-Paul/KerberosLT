#pragma once
#include "afxwin.h"


// CUpdateHardwareKeyDlg 대화 상자입니다.

class CUpdateHardwareKeyDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CUpdateHardwareKeyDlg)

public:
	CUpdateHardwareKeyDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CUpdateHardwareKeyDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_UPDATE_HD_KEY };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edUpdateHDKey;
	afx_msg void OnBtnUpdateHdKey();
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedBtnGetHid();
	CEdit m_edHID;
};
