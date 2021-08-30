#pragma once
#include "afxwin.h"


// CFreeRotateInputDlg 대화 상자입니다.

class CFreeRotateInputDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CFreeRotateInputDlg)

public:
	CFreeRotateInputDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CFreeRotateInputDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ROTATE_FREE };
#endif
	int m_nDegree;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edFreeRotateInput;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	virtual void OnOK();
};
