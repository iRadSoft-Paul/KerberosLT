#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CPrintBarDlg dialog
class CPrintWnd;
class CFreeLayoutWnd;
class CPrintFrame;
class CPrintBarDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CPrintBarDlg)

public:
	CPrintBarDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CPrintBarDlg();

	CString m_strReportTempDirectory;
	CString m_strImageTempDirectory;
	CStringArray m_arrReportTemplate;
	CStringArray m_arrImageTemplate;

	int m_nDefaultPrintImage;
	CPrintWnd* m_pPrintWnd;
	CString m_strLoadXml;
	CFreeLayoutWnd* m_pFreeLayoutWnd;
	CRect m_rtFreeLayoutWnd;
	int m_nRow;
	int m_nCol;
	CString m_strSelectedTemplate;
	BOOL m_bMouseIn;
	int m_nPrintRange;
	int m_nStartPage;
	int m_nEndPage;
	CPrintFrame* m_pPrintFrame;

	CBrush m_btnBrush;

// operation
	BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive = TRUE);
	BOOL AccessFile(CString strPath);

	BOOL CreateEx(CWnd* pParentWnd, CWnd* pPrintWnd);
	BOOL LoadTemplateXML();
	void SetLayout(int nRow, int nCol);
	void SetImagePrintingType(int nType);
	void SetEnChangeEditPrintStart();
	void SetEnChangeEditPrintEnd();
	void DisplaySelectedImage();
	// 	ScanDirectory(m_strReadFolder, &csaList, _T("xml"), TRUE);
// Dialog Data
	enum { IDD = IDD_PRINT_DIALOGBAR_DLG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
//	CStatic m_stImageTempList;
//	CStatic m_stInclInfo;
//	CStatic m_stReportTempList;
	CButton m_btnImagePrint;
//	CButton m_btnReportPrint;
//	CButton m_ckPrintAfterReport;
//	CButton m_ckPrintAnnot;
	CButton m_ckPrintImageInfo;
	CButton m_ckInExam;
	CListCtrl m_lcImageTempList;
	//CListCtrl m_lcReportTempList;
	CComboBox m_cbPrintImageLayout;
//	afx_msg void OnBnClickedBtnReportPrint();
	afx_msg void OnBnClickedBtnImagePrint();
	//afx_msg void OnCkPrintAfterReport();
	afx_msg void OnCkPrintImageInfo();
	//afx_msg void OnCkPrintAnnot();
	afx_msg void OnCkInExam();
	afx_msg void OnRadioInclImage(UINT nID);
	afx_msg void OnRadioPrintRange(UINT nID);
	afx_msg void OnCbLayoutSelect();
	afx_msg LRESULT OnFreeLayoutSelected(WPARAM wParam, LPARAM lParam);
	virtual BOOL OnInitDialog();
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	//CButton m_btnFlip;
	//CButton m_btnInverse;
	//CButton m_btnPan;
	//CButton m_btnRotate90;
	//CButton m_btnRotateMinus90;
	//CButton m_btnReverse;
	//CButton m_btnWidthLevel;
	//CButton m_btnZoom;
	//afx_msg void OnBtnPrintZoom();
	//afx_msg void OnBtnPrintPan();
	//afx_msg void OnBtnPrintReverse();
	//afx_msg void OnBtnPrintFlip();
	//afx_msg void OnBtnPrintInverse();
	//afx_msg void OnBtnPrintRotate90();
	//afx_msg void OnBtnPrintRotateMinus90();
	//afx_msg void OnBtnPrintWidthLevel();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

//	afx_msg void OnEnChangeEditPrintStart();
//	afx_msg void OnEnChangeEditPrintEnd();
	CEdit m_editStartPage;
	CEdit m_editEndPage;
	CStatic m_stImageManipulation;
	afx_msg void OnBnClickedBtnClosePrint();
	CButton m_btnDICOMPrint;
	afx_msg void OnBtnDicomPrint();
//	afx_msg void OnBtnTemplateManager();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
};
