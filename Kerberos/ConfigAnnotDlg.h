#pragma once

#include <XTToolkitPro.h>
#include "afxwin.h"


// CConfigAnnotDlg 대화 상자입니다.

class CConfigAnnotDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigAnnotDlg)

public:
	CConfigAnnotDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigAnnotDlg();

	void Set();
	int MinMaxFontSize(int nSize);
	int MinMaxPenWidth(int nSize);

// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;
	CString m_strFontName;
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_ANNOT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	CXTPColorPicker m_cfgMeasureLine;
	CXTPColorPicker m_cfgMeasureFont;
	CEdit m_cfgMeasureFontEdit;
	CEdit m_cfgMeasureLineEdit;
	CXTPColorPicker m_cfgLineFont;
	CEdit m_cfgLineFontEdit;
	CXTPColorPicker m_cfgLineLine;
	CEdit m_cfgLineLineEdit;
	CXTPColorPicker m_cfgAngleFont;
	CEdit m_cfgAngleFontEdit;
	CXTPColorPicker m_cfgAngleLine;
	CEdit m_cfgAngleLineEdit;
	CXTPColorPicker m_cfgArrowFont;
	CEdit m_cfgArrowFontEdit;
	CXTPColorPicker m_cfgArrowLine;
	CEdit m_cfgArrowLineEdit;
	CXTPColorPicker m_cfgEllipseFont;
	CEdit m_cfgEllipseFontEdit;
	CXTPColorPicker m_cfgEllipseLine;
	CEdit m_cfgEllipseLineEdit;
	CXTPColorPicker m_cfgPolyFont;
	CEdit m_cfgPolyFontEdit;
	CXTPColorPicker m_cfgPolyLine;
	CEdit m_cfgPolyLineEdit;
	CXTPColorPicker m_cfgRectFont;
	CEdit m_cfgRectFontEdit;
	CXTPColorPicker m_cfgRectLine;
	CEdit m_cfgRectLineEdit;
};
