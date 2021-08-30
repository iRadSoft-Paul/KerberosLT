#pragma once
#include "afxwin.h"

// CConfigViewerDlg 대화 상자입니다.

class CConfigViewerDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigViewerDlg)

public:
	CConfigViewerDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigViewerDlg();

	void Set();


// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_VIEWER };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CEdit m_edMarkingGrayLevel;
	CEdit m_edMarkingDefaultSizeX;
	CEdit m_edMarkingDefaultSizeY;
	CButton m_ckCropAll;
	afx_msg void OnBtnCropSize();
	CComboBox m_cbDefaultMarkingPos;
	CComboBox m_cbDefaultMarkingPos2;
	CButton m_ckSetDetWhenStudyTabClick;
	CButton m_ckWriteCalRawOnly;
	CEdit m_edKeepRawNum;
	afx_msg void OnBtnRemoveRawfile();
	CButton m_ckDelRawWhenProClose;
};
