#pragma once


// CSelectIPOptionDlg 대화 상자입니다.

class CSelectIPOptionDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSelectIPOptionDlg)

public:
	CSelectIPOptionDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CSelectIPOptionDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_IP_SETTING_RANGE };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	int m_Radio;
	afx_msg void OnOk();
};
