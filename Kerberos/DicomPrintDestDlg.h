#pragma once
#include "afxwin.h"


// CDicomPrintDestDlg dialog

class CDicomPrintDestDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDicomPrintDestDlg)

public:
	CDicomPrintDestDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDicomPrintDestDlg();

	CString m_strAETitle, m_strHostname, m_strPortNo;
// Dialog Data
	enum { IDD = IDD_DICOM_PRINT_DEST };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnOk();
	CEdit m_edAETitle;
	CEdit m_edHostname;
	CEdit m_edPortNo;
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	virtual void OnCancel();
};
