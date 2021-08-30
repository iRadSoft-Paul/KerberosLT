#pragma once
#include "afxwin.h"


// CImportDlg 대화 상자입니다.

class CImportDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CImportDlg)

public:
	CImportDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CImportDlg();

	CStringArray m_csaList;

	BOOL Import(CString strFilename);
	BOOL FromTempToSpool();
	BOOL MoveToDest(CString strSrc, CString strDest);
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IMPORT_IMAGE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
//	CComboBox m_cbSelDetector;
	CComboBox m_cbSelDetector;
	CButton m_btnImportImage;
	afx_msg void OnOk();
	afx_msg void OnBtnImportImage();
	virtual BOOL OnInitDialog();
	afx_msg void OnBtnDeleteImage();
	CStatic m_stScanInfo;
	afx_msg void OnBtnScanImage();
};
