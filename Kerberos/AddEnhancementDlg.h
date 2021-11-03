#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CAddEnhancementDlg 대화 상자입니다.

class CAddEnhancementDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddEnhancementDlg)

public:
	CAddEnhancementDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddEnhancementDlg();
	CString m_strAlias, m_strFreqStart, m_strGradient, m_strFreqEnd, m_strWidth, m_strHeight;
	int m_nBandPassReject;
	int m_nLKType;
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_ENHANCEMENT };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnOk();

	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	void SplitProcList(CString strUse, CStringArray& arrTemp);
	void SplitCropSize(CStringArray& arrTemp);
	CButton m_ckBandPass;
	CButton m_ckBandReject;
	afx_msg void OnCkBandPass();
	afx_msg void OnCkBandReject();

	BOOL m_bInitialize;
	int m_nLatitudeCurIndex, m_nShiftLKCurIndex, m_nContrastCurIndex, m_nGammaCurIndex;
	int m_nRescaleCurIndex, m_nBrightnessCurIndex, m_nMSECurIndex, m_nMarkingIndex, m_nMaskIndex;

	int m_nLatitudeIndex[101];
	int m_nShiftLKIndex[101];
	int m_nBrightnessIndex[101];
	float m_fContrastIndex[101];
	float m_fGammaIndex[101];
	float m_fRescaleIndex[101];
	float m_fMultiscaleIndex[50];

	CRect m_rtMarkingPos;

	BOOL m_bUseMedian;
	BOOL m_bUseAverage;
	BOOL m_bUseLookup;
	BOOL m_bUseDRC;
	BOOL m_bUseFFT;
	BOOL m_bUseContrast;
	BOOL m_bUseGamma;
	BOOL m_bUseClahe;
	BOOL m_bUseSharpening;
	BOOL m_bUseRescale;
	BOOL m_bUseGrid;
	BOOL m_bUseMSE;
	BOOL m_bUseBrightness;
	BOOL m_bUseMaskAdd;
	BOOL m_bFlip, m_bReverse, m_bRotate, m_bRotateC;
	int m_nAutoMarkingIndex;
	int m_nDetIndex;
	int m_nAutoMarkingPos;

	int m_nAutoPositioningIndex;
	CString m_strGridAlias;
	CString m_strMedian;
	CString m_strAverage;
	CString m_strLatitude;
	CString m_strShiftLK;
	CString m_strDRC;
	CString m_strDRCStr;
	CString m_strContrast;
	CString m_strGamma;
	CString m_strClahe;
	CString m_strClaheBox;
	CString m_strSharpening;
	CString m_strProc;
	CString m_strRescale;
	CString m_strMSE;
	CString m_strMSEDepth;
	CString m_strBrightness;
	CString m_strSharpenStrength;

	CString m_strDetectorAlias;
	CString m_strMask;

	CString m_strAutoCropSize;

	CXTPComboBox m_cbProcedure;
	CButton m_ckUseMedian;
	CButton m_ckUseAve;
	CButton m_ckUseLK;
	CButton m_ckUseDRC;
	CButton m_ckUseFFT;
	CButton m_ckUseContrast;
	CButton m_ckUseGamma;
	CButton m_ckUseClahe;
	CButton m_ckUseSharpening;
	CButton m_ckUseRescale;
	CButton m_ckUseMSE;
	CButton m_ckUseBrightness;

	CEdit m_edAlias;
	CEdit m_edWidth;
	CEdit m_edHeight;
	CEdit m_edFreqStart;
	CEdit m_edGradient;
	CEdit m_edFreqEnd;
	CEdit m_edMedian;
	CEdit m_edAverage;
	CEdit m_edLatitude;
	CEdit m_edShiftLK;
	CEdit m_edDRC;
	CEdit m_edDRCStr;
	CEdit m_edContrast;
	CEdit m_edGamma;
	CEdit m_edClahe;
	CEdit m_edSharpening;
	
	CEdit m_edRescale;
	CEdit m_edBrightness;
	CEdit m_edMSE;
	CEdit m_edMSEDepth;

	CSpinButtonCtrl m_scMedian;
	CSpinButtonCtrl m_scAverage;
	CSpinButtonCtrl m_scLatitude;
	CSpinButtonCtrl m_scShiftLK;
	CSpinButtonCtrl m_scDRC;
	CSpinButtonCtrl m_scDRCStr;
	CSpinButtonCtrl m_scContrast;
	CSpinButtonCtrl m_scGamma;
	CSpinButtonCtrl m_scClahe;
	CSpinButtonCtrl m_scSharpening;
	
	CSpinButtonCtrl m_scRescale;
	CSpinButtonCtrl m_scBrightness;
	CSpinButtonCtrl m_scMSE;
	CSpinButtonCtrl m_scMSEDepth;

	CComboBox m_cbProcSel;
	CComboBox m_cbLKType;
	CComboBox m_cbGridAliasAdd;

	afx_msg void OnSpSetAverage(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetClahe(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetContrast(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetDrc(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetFreqEnd(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetFreqStart(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetGamma(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetGradient(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetHeight(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetLatitude(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetMedian(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetSharpening(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetShiftLk(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetStr(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetWidth(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnChangeEdFreqStart();
	afx_msg void OnChangeEdFreqEnd();
	afx_msg void OnChangeEdWidth();
	afx_msg void OnChangeEdHeight();
	afx_msg void OnBtnAddProc();
	afx_msg void OnBtnDelProc();
	afx_msg void OnBnClickedCkUseLk();

	CButton m_ckUseGridAdd;
	afx_msg void OnSpSetMse(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnDeltaposSpMseSetDepth(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetRescale(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnSpSetBrightness(NMHDR *pNMHDR, LRESULT *pResult);
	CEdit m_edSharpenStrengthAdd;
	CSpinButtonCtrl m_spSharpenStrengthAdd;
	afx_msg void OnSpSetSharpenStrengthAdd(NMHDR *pNMHDR, LRESULT *pResult);
	CButton m_ckUseAutoFlip;
	CButton m_ckUseAutoReverse;
	CButton m_ckUseAutoRotate;
	CButton m_ckUseAutoRotateC;
	CComboBox m_cbAutoMarking;
	CEdit m_edAutoMarkingLeft;
	CEdit m_edAutoMarkingTop;
	CEdit m_edAutoMarkingRight;
	CEdit m_edAutoMarkingBottom;
	CEdit m_edClaheSetBox;
	CSpinButtonCtrl m_spinClaheSetBox;
	afx_msg void OnSpSetClaheBox(NMHDR *pNMHDR, LRESULT *pResult);
	CComboBox m_cbDetectorIP;
	CComboBox m_cbAutoMarkingPos;
	CComboBox m_cbAutoPositioningIndex;
	CEdit m_edMask;
	CSpinButtonCtrl m_spSetMask;
	CButton m_ckUseMaskAdd;
	afx_msg void OnSpSetMask(NMHDR *pNMHDR, LRESULT *pResult);
	CComboBox m_cbAutoCropSize;
	afx_msg void OnCbnSelchangeCbAutoCropSize();
	afx_msg void OnSelchangeCbDetectorIp();
};
