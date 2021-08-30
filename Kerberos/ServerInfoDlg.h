#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CServerInfoDlg 대화 상자입니다.

class CServerInfoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CServerInfoDlg)

public:
	CServerInfoDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CServerInfoDlg();

	CString m_strIPAddr;
	CString m_strAETitle;
	CString m_strPortNo;
	BOOL m_bDefaultWls;
	BOOL m_bDefaultDICOMSend;

	BOOL m_bEditDlg;
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SERVER_INFO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CIPAddressCtrl m_cfgIPAddr;
	CEdit m_cfgAET;
	CEdit m_cfgPortNo;
	afx_msg void OnBtnOk();
	CButton m_ckDefaultWls;
	CButton m_ckDefaultDICOMSend;
	afx_msg void OnCkDefaultWls();
	afx_msg void OnCkDefaultDicomSend();
	virtual BOOL OnInitDialog();
};
