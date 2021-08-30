#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CConfigNetworkDlg 대화 상자입니다.

class CConfigNetworkDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigNetworkDlg)

public:
	CConfigNetworkDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigNetworkDlg();
	void Set();
// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_NETWORK };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CIPAddressCtrl m_cfg_IP_Addr;
	CEdit m_cfg_AET_ed;
	CEdit m_cfg_PortNo_ed;
	CListCtrl m_cfgServerInfoList;
	afx_msg void OnBtnCfgSvrUp();
	afx_msg void OnBtnCfgSvrDown();
	afx_msg void OnBtnCfgSvrAdd();
	afx_msg void OnBtnCfgSvrDel();
	afx_msg void OnBtnCfgSvrEdit();
	CButton m_ckMWLSearchTitleNet;
	CButton m_ckMWLAutoSearchNet;
	CComboBox m_cbMWLAutoSearchSecNet;
	CButton m_ckAutoSendCloseExam;
	CButton m_ckSendAsASeries;
	CButton m_ckSendWhenSave;
	CEdit m_edDcmSendInterval;
};
