#pragma once

#include "PrintPreviewWnd.h"
#include "tinyxml2.h"
// CPrintWnd
class CStudy;
class CMasterWnd;
class CPrintBarDlg;
class CStudyDataManager;
class CUniImageManager;
class CAPrintStaticText;
class CPrintWnd : public CWnd
{
	DECLARE_DYNAMIC(CPrintWnd)

public:
	CPrintWnd();
	virtual ~CPrintWnd();

// variable
	CMasterWnd* m_pMasterWnd;
	CStudy* m_pStudy;
	CPrintBarDlg* m_pPrintBarDlg;
	CStudyDataManager* m_pStudyDataManager;
	CUniImageManager* m_pUniImageManager;

	CObList m_PreViewWndList;
	CPrintPreviewWnd* m_pPreview; // current preview
	CRect m_rtPreview;
	CRect m_rtScreenA4;

	float m_fMMperPixelX;
	float m_fMMperPixelY;

	float m_fMarginRateX;
	float m_fMarginRateY;

	int   m_nMarginX;
	int   m_nMarginY;

	imgdes * m_pImgDes;
	BOOL m_bLoadBMP;

	CSize m_szPaper;
	int   m_nType;

	float m_fDisplayRate;
	float m_fDisplayRateX;
	float m_fDisplayRateY;

	float m_fPanMoveX;
	float m_fPanMoveY;

	POSITION m_PosPreview;

	int m_nControlPartHeight;

	CButton* m_pBtnPrev;
	CButton* m_pBtnNext;
	CButton* m_pBtnPageNo;
	CRect m_rtBtnPrev;
	CRect m_rtBtnNext;
	CRect m_rtPageNoDisp;
	CString m_strPageNo;

	CRect m_rtImageClient;
	int m_nRow;
	int m_nCol;
	BOOL m_bInclInfo;
	BOOL m_bInclAnnot;
	int m_nPrintType;
	int m_nTotalPrintImage;
	int m_nImageInPage;
	int m_nTotalPageNo;
	int m_nCurrentPageNo;
	BOOL m_bImagePrintMode;

	CAPrintStaticText* m_pAnnotPageNo;
	int m_nStartPage;
	int m_nEndPage;
	int m_nPrintRange;
// operation

	void CreatePreview(CPaper paper);
	void ClosePreview();

	void AddNewPreview();
	void DeleteCurPreview();
	CPrintPreviewWnd* GetNextPreview();
	CPrintPreviewWnd* GetPrevPreview();
	void OnPrevPreview();
	void OnNextPreview();
	void SetFirstPreview();
	void ShowAllPreview(BOOL bShow);

	void CalPreviewRect(CRect rtClient, CSize szPaper);
	void SetPaperType(int nType);
	int   GetPaperType();
	CSize GetPaperSize();
	void SetTool(int nType);
	void SetDrawComm(int nType);

	void UnselectAll();
	void DeleteSelectedAnnot();

	void Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	int GetPageNo(CPrintPreviewWnd* pPreview);
	void Print(CDC* pDC, CSize szDiff);
	void PrintImage(CDC* pDC, CSize szDiff);

	void SetPageNo(int nIndex, int nCount);
	BOOL Load(CString str);
	BOOL LoadImageTemplate(CString str, int nRow, int nCol,int nDefaultImagePrint, BOOL bInclImageInfo,BOOL bInclAnnot);
	void SetStudy(CStudy* pStudy);
	void SetDlgBar(CPrintBarDlg* pDlgBar);
	void GetPreviewClientWnd(CRect* pClientRect);
	void CalControlPart();
	CString SetInfoBar(CString strText);
	CString GetCurTime();
	CString GetCurDate();
	void SetPageNo(BOOL bImagePrint = FALSE);
	int GetKeyImageNo(CStudy* pStudy);
	int GetSelectedImageNo(CStudy* pStudy);
	void SetAllImage(CStudy* pStudy);
	void SetKeyImage(CStudy* pStudy);
	void SetSelectedImage(CStudy* pStudy);
	void SetImagePrintingType(int nType);
	void SetImagePrintMode(BOOL bImagePrintMode) { m_bImagePrintMode = bImagePrintMode; };
	void DICOMPrintImage();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg LRESULT OnPrintImageScrollNext(WPARAM wParam, LPARAM lParam);
	afx_msg LRESULT OnPrintImageScrollPrev(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDestroy();
};


