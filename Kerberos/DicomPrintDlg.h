#pragma once
#include "afxwin.h"
#include "afxcmn.h"
#include "resource.h"
#include <XTToolkitPro.h>

class CDicomPrintSetting
{
public:
	CDicomPrintSetting(){
		m_nBorderDensity = 0;
		m_nDestination = 0;
		m_nDispFormat = 0;
		m_nDispFormat2 = 0;
		m_nEmptyImageDensity = 0;
		m_nMagnification = 0;
		m_nMediumType = 0;
		m_nMinDensity = 0;
		m_nMaxDensity = 0;
		m_nNoOfCopy = 0;
		m_nPriority = 0;
		m_nResolutionID = 0;
		m_nSizeOfMedia = 0;
		m_nOrientation = 0;
		m_bSmoothImage = FALSE;
		m_bSupport12Bit = FALSE;
		m_bSupportCrop = FALSE;
		m_bSupportImage = FALSE;
		m_bSupportTrim = FALSE;
	};
	~CDicomPrintSetting(){};
	CDicomPrintSetting& operator=(const CDicomPrintSetting& s){
		if (this == &s) return *this;

		m_nBorderDensity = s.m_nBorderDensity;
		m_nDestination = s.m_nDestination;
		m_nDispFormat = s.m_nDispFormat;
		m_nDispFormat2 = s.m_nDispFormat2;
		m_nEmptyImageDensity = s.m_nEmptyImageDensity;
		m_nMagnification = s.m_nMagnification;
		m_nMediumType = s.m_nMediumType;
		m_nMinDensity = s.m_nMinDensity;
		m_nMaxDensity = s.m_nMaxDensity;
		m_nNoOfCopy = s.m_nNoOfCopy;
		m_nPriority = s.m_nPriority;
		m_nResolutionID = s.m_nResolutionID;
		m_nSizeOfMedia = s.m_nSizeOfMedia;
		m_nOrientation = s.m_nOrientation;
		m_bSmoothImage = s.m_bSmoothImage;
		m_bSupport12Bit = s.m_bSupport12Bit;
		m_bSupportCrop = s.m_bSupportCrop;
		m_bSupportImage = s.m_bSupportImage;
		m_bSupportTrim = s.m_bSupportTrim;

		m_strAETitle = s.m_strAETitle;
		m_strHostname = s.m_strHostname;
		m_strPortNo = s.m_strPortNo;

		return *this;
	}
	int m_nBorderDensity;
	int m_nDestination;
	int m_nDispFormat;
	int m_nDispFormat2;
	int m_nEmptyImageDensity;
	int m_nMagnification;
	int m_nMediumType;
	int m_nMinDensity;
	int m_nMaxDensity;
	int m_nNoOfCopy;
	int m_nPriority;
	int m_nResolutionID;
	int m_nSizeOfMedia;
	int m_nOrientation;
	int m_bSmoothImage;
	int m_bSupport12Bit;
	int m_bSupportCrop;
	int m_bSupportImage;
	int m_bSupportTrim;
	

	CString m_strAETitle;
	CString m_strHostname;
	CString m_strPortNo;
};

// CDicomPrintDlg dialog

class CDicomPrintDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDicomPrintDlg)

public:
	CDicomPrintDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDicomPrintDlg();

	void Initialize();
	void SetCBRect();
	int m_nRow;
	int m_nCol;
	CString CreateCfgFile(int nIndex, CString strFolderPath);
	BOOL CheckStringIsNum(CString str);
	void SetLayout(int nRow, int nCol){ m_nRow = nRow; m_nCol = nCol; };
	BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
// Dialog Data
	enum { IDD = IDD_DICOM_PRINT };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnPrint();
	afx_msg void OnBtnPrtSetting();
	afx_msg void OnOk();
	CButton m_btnPrint;
	CButton m_btnPrtSetting;
	CComboBox m_cbBorderDensity;
	CComboBox m_cbDest;
	CComboBox m_cbDispFormat;
	CComboBox m_cbEmptyImageDensity;
	CComboBox m_cbMag;
	CComboBox m_cbMaxDensity;
	CComboBox m_cbMediumType;
	CComboBox m_cbMinDensity;
	CComboBox m_cbNoOfCopy;
	CComboBox m_cbOrientation;
	CComboBox m_cbPriority;
	CComboBox m_cbResolutionID;
	CComboBox m_cbSizeOfMedia;
	CButton m_ckSmoothImage;
	CButton m_ckSupport12Bit;
	CButton m_ckSupportCrop;
	CButton m_ckSupportImage;
	CButton m_ckSupportTrim;
	CXTPListCtrl m_lcDicomPrintList;
	CProgressCtrl m_progDcmPrint;
	CStatic m_stStatusOfDcmPrint;
	virtual BOOL OnInitDialog();
	virtual void OnCancel();
	CComboBox m_cbDispFormat2;
	virtual BOOL OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult);
	afx_msg void OnClose();
	afx_msg void OnBtnPrtDelete();
	afx_msg void OnEditChangeBorderDensity();
	afx_msg void OnEditChangeEmptyImageDensity();
	afx_msg void OnEditChangeMaxDensity();
	afx_msg void OnEditChangeMinDensity();
	CStatic m_stDcmPrintNo;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
};

typedef struct {
	CProgressCtrl* pProg;
	CStatic* pSt;
	CStringA strFolderPathA;
	CStringA strCfgPathA;
} DCM_PRINT_PATH;