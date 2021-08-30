#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CConfigBasicDlg 대화 상자입니다.

class CConfigBasicDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigBasicDlg)

public:
	CConfigBasicDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigBasicDlg();
	void Set();
	void UpdateUserList();
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_BASIC };
#endif
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;
	CComboBox m_cb2MonWls;
	CComboBox m_cb2MonView;
	CComboBox m_cbMWLLanguageDecode;
	CComboBox m_cbDICOMLanEncode;
	CEdit m_edModalityCode;
	CEdit m_edInstitutionName;

	CXTPListCtrl m_listUser;
	CXTPHeaderCtrl   m_header;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnNewUser();
	afx_msg void OnBtnEditUser();
	afx_msg void OnBtnDelUser();
	CButton m_ckProcMapByStudyDesc;
	afx_msg void OnBtnSelImgFolder();
	afx_msg void OnBtnSelRawFileFolder();
	CEdit m_cfgImageFolder;
	CEdit m_cfgRawFileFolder;
};
