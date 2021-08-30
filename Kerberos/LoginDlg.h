#pragma once
#include "afxwin.h"


// CLoginDlg 대화 상자입니다.

class CLoginDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CLoginDlg)

public:
	CLoginDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CLoginDlg();

	CFont m_FontLogin;
	imgdes* m_pImageDes;
	imgdes* m_pImageDesBack;

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_LOGIN };
#endif
	float m_fFontHeight;
	int m_nWindowWidth;
	int m_nWindowHeight;

	CPoint m_ptMoveTitle;

	CRect m_rtTitle;
	CRect m_rtLoginId;
	CRect m_rtLoginPwd;
	CRect m_rtLoginIdTitle;
	CRect m_rtLoginPwdTitle;

	CRect m_rtAdmin;
	CRect m_rtOK;
	CRect m_rtCancel;
	CRect m_rtLogo;
	CRect m_rtLoginBack;

	int load_bmp(CString strFilePath, imgdes *image);
	int load_jpg(CString strFilePath, imgdes *image);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edLoginId;
	CEdit m_edLoginPwd;
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	CStatic m_stLoginId;
	CStatic m_stLoginPwd;
	afx_msg void OnBtnAdmin();
//	afx_msg void OnBtnLicense();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CButton m_btnAdmin;
	CButton m_btnOK;
	CButton m_btnCancel;
	CStatic m_stLogo;
	//CStatic m_stLoginBack;
};
