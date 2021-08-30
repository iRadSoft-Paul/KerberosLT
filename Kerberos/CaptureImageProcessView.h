#pragma once
#include "ImageProcessing.h"
#include <XTToolkitPro.h>   // Codejock Software Components
#include "afxwin.h"
#include "afxcmn.h"

// CCaptureImageProcessView 폼 뷰입니다.
class CStudy;
class CStudyWnd;
class CSeries;
class CCaptureProcessFrame;
class CProcedure;
class CUniImage;
class CCaptureImageProcessView : public CFormView
{
	DECLARE_DYNCREATE(CCaptureImageProcessView)

protected:
	CCaptureImageProcessView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CCaptureImageProcessView();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CAPTURE_IMAGE_PROCESS_VIEW };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
public:
	CCaptureProcessFrame* m_pProcessFrame;
	COLORREF m_bkCol, m_outLineCol;
	int m_nOutline;
	BOOL m_bInitialized;

	void DrawBasicWnd(CPaintDC* pDC);
	void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	CFont m_Font, m_FontStatic, m_FontStaticTitle;

	CSeries* m_pSeries;
	void SetSeries(CSeries* pSeries); 

	CProcedure* m_pProc;
	CUniImage* m_pCurImage;
	CRect m_rtHist;
	CToolTipCtrl m_toolTip;



	CIPMsg BuildMsg(int nType);
	CXTPButton m_btnApply;
	CXTPButton m_btnEnhanceConfig;
	CXTPButton m_btnLookupConfig;
	//CXTPButton m_btnProcedureSelect;
	CXTPButton m_btnRefresh;
	CXTPButton m_btnSave;

	CXTPComboBox m_cbGridType;
	CXTPComboBox m_cbLookupTable;
	CXTPComboBox m_cbFreqEnhance;

	CXTPButton m_ckUseDRC;
	CXTPButton m_ckUseFreqEn;
	CXTPButton m_ckUseGradient;
	CXTPButton m_ckUseAverage;
	CXTPButton m_ckUseBilateral;
	CXTPButton m_ckUseClahe;
	CXTPButton m_ckUseContrast;
	CXTPButton m_ckUseGamma;
	CXTPButton m_ckUseGrid;
	CXTPButton m_ckUseLatitude;
	CXTPButton m_ckUseMedian;
	CXTPButton m_ckUseSharpening;
	CXTPButton m_ckUseHistThreshold;
	CXTPButton m_ckUseShiftLookup;
	CXTPButton m_ckUseBandPass;
	CXTPButton m_ckUseBandReject;
	CXTPButton m_ckUseRescale;
	CXTPButton m_ckUseMSE;
	CXTPButton m_ckUseBrightness;
	CXTPButton m_ckIPMode;

	CXTPScrollBar m_scDRC;
	CXTPScrollBar m_scFreqStart;
	CXTPScrollBar m_scFreqEnd;
	CXTPScrollBar m_scGradient;

	CXTPScrollBar m_scAverage;
	CXTPScrollBar m_scBilateral;
	CXTPScrollBar m_scClahe;
	CXTPScrollBar m_scContrast;

	CXTPScrollBar m_scGamma;
	CXTPScrollBar m_scLatitude;
	CXTPScrollBar m_scMedian;
	CXTPScrollBar m_scSharpening;
	CXTPScrollBar m_scHistThreshold;
	CXTPScrollBar m_scShiftLookup;
	CXTPScrollBar m_scRescale;
	CXTPScrollBar m_scMSE;
	CXTPScrollBar m_scBrightness;


	int m_nDRC;
	int m_nSpinValueDRC;	// DRC

	int m_nFreqStart;
	int m_nFreqEnd;
	int m_nGradient;
	int m_nBandPassReject;

	int m_nAverage;// Average
	int m_nBilateral;
	int m_nClahe;
	int m_nClaheBox;
	int m_nContrast;

	int m_nGamma;
	int m_nRescale;
	int m_nLatitude;
	int m_nMedian;
	int m_nSharpening;
	int m_nSharpenStrength;
	int m_nHistThreshold;
	int m_nShiftLK;
	int m_nMSE;
	int m_nSpinValueMSE;
	int m_nBrightness;

	int m_nUserUIMoveUp;
	int m_nMask;
	CXTPEdit m_edDRCStrength;
	CXTPEdit m_edMSEDepth;	
	CXTPEdit m_edSharpenStrength;
	CXTPEdit m_edClaheBox;

	CXTPSpinButtonCtrl m_spinMSEDepth;
	CXTPSpinButtonCtrl m_spinDRC;
	CXTPSpinButtonCtrl m_spinSharpenStrength;
	CXTPSpinButtonCtrl m_spinClaheBox;

	CStatic m_stImageProcessingParameters;
	CStatic m_stDRC;
	CStatic m_stFreqEn;
	CStatic m_stFreqStart;
	CStatic m_stFreqEnd;
	CStatic m_stGradient;
	CStatic m_stAverage;
	CStatic m_stBilateral;
	CStatic m_stClahe;
	CStatic m_stContrast;
	CStatic m_stGamma;
	CStatic m_stEnhance;
	CStatic m_stGeneralImageProcessing;
	CStatic m_stGrid;
	//CStatic m_stIpProcedure;
	CStatic m_stLatitude;
	CStatic m_stLookupTable;
	CStatic m_stMedian;
	CStatic m_stSharpening;
	CStatic m_stShiftLookup;
	CStatic m_stPreProcessing;
	CStatic m_stRescale;
	CStatic m_stMSE;
	CStatic m_stBrightness;

	void UpdateHistogram();
	
	void SetBilateralScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetMedianScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetAverageScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);

	void SetDRCScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetFreqStartScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetFreqEndScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetGradientScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	
	void SetContrastScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetLatitudeScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetCLAHEScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetSharpeningScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetGammaScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetHistThresholdScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetShiftLookupScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetRescaleScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetMSEScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetBrightnessScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void SetMaskScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	void DrawHist(CPaintDC* pDC);

	void ClearImageProcessingBoard();
	void SetScrollTooltip(int nType, float fValue, int nDisplayFloatingPoint = 0);
	void SetImageProcessingParameters(CString strProc);
	BOOL UpdateImageProcessingParameters(CString strProc);
	void UpdateControlPos();
	void ApplyIPMode(); 

	void ShowAdminUI();
	void ShowUserUI();

	//void UpdateSTLocUpDown(CStatic* pSt, int nMove);
	void UpdateSTLocUpDown(CWnd* pWnd, int nMove);
	void RegisterImageProcessingParameters(CString strAlias, CString strProc);

	void DisableBtn();
	void EnableBtn();

	void ResizeImageByInterpToDest(imgdes *image, imgdes*timage);
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);

	afx_msg void OnClose();
	afx_msg void OnPaint();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnCbnSelchangeCbLookupTable();
	afx_msg void OnBtnApply();
	afx_msg void OnBtnSave();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnBtnEnhanceConfig();
	afx_msg void OnEnChangeEdit3();
	afx_msg void OnBtnFreqEnRefresh();
	afx_msg void OnSpinDRC(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnCkUseBandPass();
	afx_msg void OnCkUseBandReject();
	afx_msg void OnSpinMseDepth(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnSpinSharpenStrength(NMHDR *pNMHDR, LRESULT *pResult);


	afx_msg void OnSpinClaheBox(NMHDR *pNMHDR, LRESULT *pResult);

	afx_msg void OnBtnLoad();
	CXTPButton m_btnLoad;
	CXTPScrollBar m_scMask;
	CXTPButton m_ckUseMask;
	CStatic m_stMask;
};


