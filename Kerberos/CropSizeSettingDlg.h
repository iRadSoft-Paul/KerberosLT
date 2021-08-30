#pragma once
#include "afxcmn.h"
#include "afxwin.h"


// CCropSizeSettingDlg 대화 상자입니다.

class CCropSizeSettingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CCropSizeSettingDlg)

public:
	CCropSizeSettingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CCropSizeSettingDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CROP_SETTING };
#endif
	CFont m_Font;

	void SplitCropSize(CStringArray& arrTemp);
	CString PackCropSize();

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CXTPListCtrl m_listCropSize;
	CXTPEdit m_edCropWidth;
	CXTPEdit m_edCropHeight;
	CXTPButton m_btnAddCropSize;
	CXTPButton m_btnDelCropSize;
	CXTPButton m_btnCropSizeUp;
	CXTPButton m_btnCropSizeDown;

	afx_msg void OnBtnOk();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	CXTPButton m_btnOK;
	afx_msg void OnBtnAddCropSize();
	afx_msg void OnBtnDelCropSize();
	afx_msg void OnBtnCropSizeUp();
	afx_msg void OnBtnCropSizeDown();
};
