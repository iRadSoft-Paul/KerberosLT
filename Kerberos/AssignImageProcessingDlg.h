#pragma once
#include "afxwin.h"


// CAssignImageProcessingDlg 대화 상자입니다.

class CAssignImageProcessingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAssignImageProcessingDlg)

public:
	CAssignImageProcessingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAssignImageProcessingDlg();
	CFont m_FontInput;
	float m_fFontHeight;
	CString m_strFontInputName;

	CFont m_FontButton;
	CFont m_FontList;
	LOGFONT m_lFontList;
	CXTPReportControl m_lcImageProcessing;
	
	CString m_strProcedureName;
	CString m_strAlias, m_strProcedures;
	
	void UpdateList();
	void AddProcedureToAlias(CString strAlias);

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ASSIGN_IP };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnReportItemClickIP(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnBtnAssignImageProcessing();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CXTPButton m_btnAssignImageProcessing;
	CXTPButton m_btnCancel;
};
