#pragma once
#include "afxcmn.h"
#include "afxwin.h"

using namespace std;
// CConfigImgProcessDlg 대화 상자입니다.
class CEnhanceDataSet;
class CConfigImgProcessDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigImgProcessDlg)

public:
	CConfigImgProcessDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigImgProcessDlg();
	void Set();
// 대화 상자 데이터입니다.
	CFont m_Font;
	int m_nFontHeight;

	CString m_strFontName;
	CStringArray m_arrListRaw;

	int m_nLatitudeIndex[101];
	int m_nShiftLKIndex[101];
	int m_nBrightnessIndex[101];
	float m_fContrastIndex[101];
	float m_fGammaIndex[101];
	float m_fRescaleIndex[101];
	float m_fMultiscaleIndex[50];
	BOOL CheckExist(CString strAlias);
	
	BOOL RefreshEnList(int nRowSelected = 0);
	BOOL RefreshGFList();
	cv::Mat CreateEnhanceFilter(cv::Size size, double dDiameter, double dGradient, double dStrength);
	
	BOOL WriteEnhanceFilter(cv::Mat& matFilter, CString strAlias);


#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_IMG_PROCESS };
#endif
	BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
	BOOL AccessFile(CString strPath); // full path
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnBtnCreate();
	afx_msg void OnBtnDelete();
	CListCtrl m_listEnhancement;
//	CButton m_btnRadioCropNone;
	int m_nRadioCropSel;
	CComboBox m_cbCropLineWidth;
	afx_msg void OnBtnEditEn();
	CComboBox m_cbGridFilterList;
	
	afx_msg void OnBtnGridFilterDel();
	afx_msg void OnBtnGridFilterAdd();
	afx_msg void OnBtnGridFilterEdit();
	CComboBox m_cbBitDepthRescale;
	CButton m_ckUseRough85LineGridFilter;
	CComboBox m_cbBoostFilterCreation;
};
