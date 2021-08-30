#pragma once


// CConfigToolDlg 대화 상자입니다.

class CConfigToolDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigToolDlg)

public:
	CConfigToolDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigToolDlg();
	void Set();
// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_TOOL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
