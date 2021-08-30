#pragma once


// CAdminSettingDlg 대화 상자입니다.

class CAdminSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAdminSettingDlg)

public:
	CAdminSettingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAdminSettingDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADMIN_SETTING };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnAdminPwdChange();
	afx_msg void OnBtnDemoLicInsert();
	afx_msg void OnBtnDetectorSetting();
	afx_msg void OnBtnHardwareKeyUpdate();
};
