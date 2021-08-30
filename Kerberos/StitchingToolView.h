#pragma once
#include "afxwin.h"
#include "afxcmn.h"



// CStitchingToolView 폼 뷰입니다.
class CStitchingWnd;
class CStitchingToolWnd;
class CStitchingToolFrame;
class CStitchingToolView : public CFormView
{
	DECLARE_DYNCREATE(CStitchingToolView)

protected:
	CStitchingToolView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CStitchingToolView();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORMVIEW_STITCHING_TOOL };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif
	CStitchingToolFrame* m_pParentFrame;
	CStitchingWnd* m_pStWnd;
	COLORREF m_bkCol;
	COLORREF m_outLineCol;
	int m_nOutline;
	BOOL m_bInitialized, m_bClear, m_bSoft;
	double m_dTrans;
	CBrush m_brCheck;
	CStitchingToolWnd* GetStToolWnd();
	CStitchingWnd* GetStWnd();
	void ResizeImageByInterpToDest(imgdes *image, imgdes*timage);
	void Initialize();
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);

	int m_nRadioSelect;
	CXTPComboBox m_cbStMovePixel;
	afx_msg void OnBtnStUp();
	afx_msg void OnBtnStLeft();
	afx_msg void OnBtnStRight();
	afx_msg void OnBtnStDown();
	afx_msg void OnBtnStStitching();
	afx_msg void OnBtnStSave();
	CXTPButton m_btnStUp;
	CXTPButton m_btnStLeft;
	CXTPButton m_btnStRight;
	CXTPButton m_btnStDown;
	CXTPButton m_btnStStitching;
	CXTPButton m_btnStSave;
	CXTPComboBox m_cbStMoveMul;
	afx_msg void OnBtnStPan();
	afx_msg void OnBtnStZoom();
	afx_msg void OnBtnStWL();
	afx_msg void OnBtnStFit();
	afx_msg void OnBtnStFitLR();
	afx_msg void OnBtnStTop();
	afx_msg void OnBtnStBottom();
	CXTPButton m_btnStTop;
	CXTPButton m_btnStBottom;
	CXTPButton m_btnStPan;
	CXTPButton m_btnStZoom;
	CXTPButton m_btnStWL;
	CXTPButton m_btnStFit;
	CXTPButton m_btnStFitLR;
	CSliderCtrl m_stSpinTrans;

	CXTPComboBox m_cbStTrans;
	afx_msg void OnCbStTransparency();
	CXTPEdit m_edMovePixelDisp;
	afx_msg void OnSelchangeCbStMoveMul();
	afx_msg void OnSelchangeCbStMovePixel();
	CXTPButton m_btnStPreview;
	afx_msg void OnBnClickedRadio1();
	afx_msg void OnBnClickedRadio2();
	afx_msg void OnBnClickedRadio3();
	CButton m_ckClear;
	CButton m_ckSoft;
	CXTPComboBox m_cbStClear;
	CXTPComboBox m_cbStSoft;
	CStatic m_stPostProcessing;
	afx_msg void OnBtnStPreview();
	afx_msg void OnBtnStSaveOnly();
	CXTPButton m_btnStClose;
	CXTPButton m_btnStSaveOnly;
	afx_msg void OnBtnStClose();
	CButton m_ckShowGuide;
	afx_msg void OnCkStShowGuide();
};


