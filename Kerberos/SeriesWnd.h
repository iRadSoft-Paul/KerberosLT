#pragma once

#include <afxole.h>
#include <XTToolkitPro.h>
#include "LayoutManager.h"
#include "LayoutCBManager.h"
#include "UniImage.h"
// CSeriesWnd
class CSeries;
class CImageWnd;

class CLayoutComboBox;
class CUniImageManager;
class CFreeLayoutWnd;
class CFavoriteToolbar;
class CSeriesWnd : public CWnd
{
	DECLARE_DYNAMIC(CSeriesWnd)

public:
	CSeriesWnd();
	virtual ~CSeriesWnd();
	void DrawBasicWnd(CPaintDC* pDC);
	int m_nOutline;
	COLORREF m_outLineCol;
	COLORREF m_bkCol;

	BOOL Clean();
public:
	CPtrList m_ImageWndList;
	CLayoutManager m_ImageLayout;
	CUniImageManager* m_pUniImageManager;

	//int m_nSeriesWndNo;
	int m_nImageWndNo;
	int m_nDefaultImageWndRow;
	int m_nDefaultImageWndCol;
	int m_nSeriesWndNo;
	BOOL m_bInitialized;

	int m_nRow;
	int m_nCol;

	CXTPScrollBar m_Scrollbar;

	int m_nScrollbarWidth;
	int m_nSeriesTitleHeight;
	CSize m_szComboLayout;
	//CUniComboBox* m_pComboLayout;
	//CLayoutComboBox* m_pComboLayout;
	CXTPComboBox* m_pComboLayout;
	//CUniNoScrollComboBox* m_pSeriesSelectCombo;
	CXTPComboBox* m_pSeriesSelectCombo;
	int m_nDefaultLayoutIndex;

	// Page no will be displayed
	int m_nCurPage;
	int m_nImageNumOnPage;
	int m_nImageNum;
	int m_nPageNum;
	int m_nImageNumOnLastPage;
	int m_nImageStart;
	int m_nImageEnd;

	// Selection
	BOOL m_bSelecting;
	BOOL m_bAllInvalidate;

	CRect m_rtImageWndArea;
	CRect m_rtScrollbar;
	CRect m_rtToolbar;
	CSeries* m_pSeries;
	CFavoriteToolbar* m_pFavoriteToolbar;
	CFreeLayoutWnd* m_pFreeLayoutWnd;
	CRect m_rtFreeLayoutWnd;
	BOOL m_bImageLayoutReturn;
	int m_nOldRow;
	int m_nOldCol;

	CXTPButton* m_pBtnCheckSyncScroll;
	CXTPButton* m_pBtnCheckSelectAll;
	CXTPButton* m_pBtnCheckShowDemographic;
	CXTPButton* m_pBtnHistoryExam;
	CXTPButton* m_pBtnWorklistCall;
	int m_nCheckWidth;
	int m_nType;
	int m_nFavoriteWidth;
	// Operations
public:
	void AddImageWnd(CImageWnd* pImageWnd);
	CImageWnd* GetImageWnd(int nIndex);
	int GetImageWndNum();
	BOOL DestoryImageWnd(int nIndex);
	BOOL DestoryAllImageWnd();
	CRect GetClientImageRect(CRect rtClient);
	CRect GetScrollRect(CRect rtClient);
	CRect GetComboLayoutRect(CRect rtClient, int nType = 0);
	void SetSeriesWndNo(int nNo) { m_nSeriesWndNo = nNo; };
	void OnSelChange(CString strLayout);
	void ChangeImageLayout(int nRow, int nCol, BOOL bReturn = FALSE);
	BOOL ExpandImageWndNo(int nRow, int nCol);

	BOOL SetUniImageManager(CUniImageManager* pUniImageManager);
	BOOL SetUniImageWnd();
	int GetPageNum(int nImageNum, int nImageNumOnPage);
	int GetImageNumOnLastPage(int nImageNum, int nImageNumOnPage);
	int CalCurPage(int nRow, int nCol);
	void EmptyImagePtr();
	void ResetImageSelection();
	void SetSelecting(BOOL bSelecting) { m_bSelecting = bSelecting; };
	BOOL GetSelecting() { return m_bSelecting; };
	void SetAllInvalidate(BOOL bAllInvalidate) { m_bAllInvalidate = bAllInvalidate; };
	BOOL GetAllInvalidate() { return m_bAllInvalidate; };
	void AllImageWndInvalidate(BOOL bErase);

	CRect CalImageWndArea(CRect rtClient);
	BOOL SetSeries(CSeries* pSeries);
	BOOL SetMergeSeries(CSeries* pSeries);
	BOOL SetMergeImage(CSeries* pSeries);
	BOOL SetImage(CSeries* pSeries);
	BOOL ChangeComboLayout(int nRow, int nCol);
	BOOL ChangeSeries(int nSeriesNo);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	BOOL SetScoutScroll();
	void KillPlayTimer();
	void CreateFreeLayout(int nType);
	void PageUp();
	void PageDown();
	CRect GetCheckLayout(int nType, CRect rtClient);
	void ApplySelectAll(CUniImage* pUniImage, CAction act);

	BOOL SyncGetCheck();
	BOOL DemographicGetCheck();
	BOOL SelectAllGetCheck();
	BOOL ClearImageWnd();
	BOOL SelectAll();
	BOOL UnSelectAll();
	BOOL SetSeriesDesc(CString strSeriesDesc);
	BOOL RemoveAllSeriesDesc();
	BOOL SetCurSel(int nSel);
	BOOL SetCurSelByDesc(CString strDesc);
	void SetPage(int nPage);
	BOOL ResetImageLink();
	CRect GetFavoriteRect(CRect rt);
	CImageWnd* GetSelectedImageWnd();
	void ReplaceUniImage(CUniImage* pOldImage, CUniImage* pNewImage, BOOL bDelete = TRUE);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnMouseHWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg LRESULT  OnFreeLayoutSelected(WPARAM wParam, LPARAM lParam);
	afx_msg void OnDropdownFreeLayout();
	afx_msg void OnSetfocusFreeLayout();
	afx_msg void OnCheckSelectAll();
	afx_msg void OnCheckShowInfo();
	afx_msg void OnCheckSync();
	afx_msg void OnBtnHistory();
	afx_msg void OnBtnWorklistCall();
	afx_msg void OnViewWorklist();
	afx_msg void OnSelChangeSeriesSelect();
};


