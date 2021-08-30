#pragma once


// CConfigProcedure 대화 상자입니다.

class CConfigProcedureDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigProcedureDlg)

public:
	CConfigProcedureDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigProcedureDlg();
	void Set();
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_PROCEDURE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
};
