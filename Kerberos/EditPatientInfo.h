#pragma once
#include "afxwin.h"


// CEditPatientInfo 대화 상자입니다.

class CEditPatientInfo : public CDialogEx
{
	DECLARE_DYNAMIC(CEditPatientInfo)

public:
	CEditPatientInfo(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CEditPatientInfo();

	CString m_strPID;
	CString m_strPName;
	CString m_strACN;
	CString m_strBDate;
	CString m_strAge;
	CString m_strBodyPart;
	CString m_strStudyDesc;
	int m_nSex; // M : 0, F : 1, O(Other) : 2

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_EDIT_EXAM_INFO };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edPID;
	CEdit m_edPName;
	CEdit m_edACN;
	CEdit m_edBDate;
	CEdit m_edAge;
	CEdit m_edBodyPart;
	CEdit m_edStudyDesc;
//	int m_radioSex;

	virtual BOOL OnInitDialog();
	virtual void OnOK();
	int m_nRadioSex;
	afx_msg void OnBtnCalAgeEdit();
	afx_msg void OnChangeEdAge();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CXTPButton m_btnOK;
	CXTPButton m_btnCancel;
};
