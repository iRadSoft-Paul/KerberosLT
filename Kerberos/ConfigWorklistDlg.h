#pragma once
#include "afxwin.h"
#include <XTToolkitPro.h>

// CConfigWorklistDlg 대화 상자입니다.

class CConfigWorklistDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigWorklistDlg)

public:
	CConfigWorklistDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigWorklistDlg();
	void Set();
// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;

#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_WORKLIST };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	CXTPFontComboBox m_cbUniWorklistFont;
	CXTPFontComboBox m_cbMWLFont;
	CXTPFontComboBox m_cbEditFont;
	CComboBox m_cbUniWorklistFontSize;
	CComboBox m_cbMWLFontSize;
	CComboBox m_cbEditFontSize;
	CComboBox m_cbSearchLimit;
	CComboBox m_cbDefaultSearchLevel;
	CComboBox m_cbDefaultSearchDuration;
	CComboBox m_cbUniWlsAutoRefresh;
	CComboBox m_cbMWLAutoRefresh;
	CButton m_ckCloseWorklist;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
//	CComboBox m_edEditHGrid;
//	CComboBox m_cfgEditHGrid;
//	CEdit m_cfgEditRawHeight;
//	CComboBox m_cfgEditVGrid;
	CComboBox m_cbEditHGrid;
	CEdit m_edEditRowHeight;
	CComboBox m_cbEditVGrid;
//	CComboBox m_cbMWLHGRID;
	CEdit m_edMWLRowHeight;
	CComboBox m_cbMWLHGrid;
	CComboBox m_cbMWLVGrid;
//	CComboBox m_cbUniWorksHGrid;
	CComboBox m_cbUniWorklistHGrid;
	CEdit m_edUniWorklistRowHeight;
	CComboBox m_cbUniWorklistVGrid;
	CComboBox m_cfgWlsDefault;
	CButton m_ckBlockRegisterMWL;
};
