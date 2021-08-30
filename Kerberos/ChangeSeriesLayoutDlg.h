#pragma once
#include "afxwin.h"


// CChangeSeriesLayoutDlg 대화 상자입니다.

class CChangeSeriesLayoutDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CChangeSeriesLayoutDlg)

public:
	CChangeSeriesLayoutDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CChangeSeriesLayoutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CHANGE_SERIES_LAYOUT };
#endif
	int m_nCol, m_nRow;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_cbChangeSeriesLayoutCol;
	CComboBox m_cbChangeSeriesLayoutRow;
	afx_msg void OnOk();
	virtual BOOL OnInitDialog();
};
