#pragma once


// CMarkingDlg 대화 상자입니다.
#include <XTToolkitPro.h>
#include "UniXTPButton.h"
#include "afxwin.h"
class CMarkingDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CMarkingDlg)

public:
	CMarkingDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CMarkingDlg();

	CFont m_Font;
	CBrush m_brCheck;
	CString m_strText;
	CString m_strCurMarking;
	CString GetTextToInsert();
	CString m_strSelectedMarking;
	BOOL	m_bClose;

	BOOL GetCloseAction();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_MARKINGDLG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	DECLARE_MESSAGE_MAP()
public:
	CXTPListCtrl m_listMarking;
	CXTPEdit m_editMarking;
	afx_msg void OnBtnInsert();
	afx_msg void OnBtnDelete();
	afx_msg void OnBtnUp();
	afx_msg void OnBtnDown();
	virtual BOOL OnInitDialog();
	CButton m_ckDirectInsert;
	afx_msg void OnCkDirectInsert();
	afx_msg void OnClose();
	CXTPButton m_btnInsertMK;
	CXTPButton m_btnDeleteMK;
	CXTPButton m_btnUpMK;
	CXTPButton m_bkDownMK;
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};
