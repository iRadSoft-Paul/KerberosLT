#pragma once
#include "afxwin.h"


// CIEnhanceConfigDlg 대화 상자입니다.

class CIEnhanceConfigDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CIEnhanceConfigDlg)

public:
	CIEnhanceConfigDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CIEnhanceConfigDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ENHANCE_CONFIG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cbEnhanceDefault;
	CComboBox m_cbEnhance1st;
	CComboBox m_cbEnhance2nd;
	CComboBox m_cbEnhance3rd;
};
