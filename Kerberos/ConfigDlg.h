#pragma once

#include "ConfigBasicDlg.h"
#include "ConfigWorklistDlg.h"
#include "ConfigImgProcessDlg.h"
#include "ConfigViewerDlg.h"
#include "ConfigToolDlg.h"
#include "ConfigAnnotDlg.h"
#include "ConfigNetworkDlg.h"
#include "ConfigProcedure.h"
#include "UniTabCtrl.h"
#include "afxcmn.h"
// CConfigDlg 대화 상자입니다.

class CConfigDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigDlg)

public:
	CConfigDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigDlg();

	CConfigBasicDlg				m_pageBasic;
	CConfigWorklistDlg			m_pageWorklist;
	CConfigImgProcessDlg	m_pageImgProcess;
	CConfigViewerDlg			m_pageViewer;
	//CConfigToolDlg				m_pageTool;
	CConfigAnnotDlg			m_pageAnnot;
	CConfigNetworkDlg			m_pageNetwork;
	//CConfigProcedureDlg		m_pageProcedure;
	CWnd* m_pWndShow;

	void UpdateAll();
	void HideAll();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_DLG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CUniTabCtrl m_tabConfig;
	virtual void OnOK();
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	afx_msg void OnSelchangeTabConfig(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnClose();
	afx_msg void OnPaint();
};
