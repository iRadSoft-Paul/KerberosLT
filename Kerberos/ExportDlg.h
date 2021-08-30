#pragma once
#include "afxwin.h"
#include <XTToolkitPro.h>   // Codejock Software Components

// CExportDlg dialog
class CStudy;
class CExportDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CExportDlg)

public:
	CExportDlg(CWnd* pParent = NULL, CStudy* pStudy = NULL);   // standard constructor
	virtual ~CExportDlg();

	CStudy* m_pStudy;
	CString m_strDirectory;
// Dialog Data
	enum { IDD = IDD_EXPORT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnExportFolder();
	afx_msg void OnBtnExport();
	CEdit m_edExportFolder;
	int m_nExportType;
	int m_nExportImageType;
	virtual BOOL OnInitDialog();
};
