#pragma once

#include <afxole.h>

#include "LayoutManager.h"
#include "LayoutCBManager.h"

// CPrintSeriesWnd
class CSeries;
class CImageWnd;
class CUniComboBox;
class CLayoutComboBox;
class CUniImageManager;

class CPrintSeriesWnd : public CWnd
{
	DECLARE_DYNAMIC(CPrintSeriesWnd)

public:
	CPrintSeriesWnd();
	virtual ~CPrintSeriesWnd();
	BOOL Clean();
	// attribute
	CImageWnd* m_pImageWnd_DICOMPrint;
	CPtrList m_ImageWndList;
	CLayoutManager m_ImageLayout;
	CLayoutCBManager m_LayoutComboManager;
	CUniImageManager* m_pUniImageManager;

	//int m_nSeriesWndNo;
	int m_nImageWndNo;
	int m_nDefaultImageWndRow;
	int m_nDefaultImageWndCol;
	int m_nSeriesWndNo;
	BOOL m_bInitialized;

	int m_nRow;
	int m_nCol;

	CScrollBar m_Scrollbar;

	int m_nScrollbarWidth;
	int m_nSeriesTitleHeight;
	CSize m_szComboLayout;
	//CUniComboBox* m_pComboLayout;
	CLayoutComboBox* m_pComboLayout;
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

	CSeries* m_pSeries;
	// operation
	void PrintImages(CPaintDC* pDC, CSize szDiff, float fDisplayRateX, float fDisplayRateY, CRect rtClient = CRect(0, 0, 0, 0));
	void AddImageWnd(CImageWnd* pImageWnd);
	CImageWnd* GetImageWnd(int nIndex);
	int GetImageWndNum();
	BOOL DestoryImageWnd(int nIndex);
	BOOL DestoryAllImageWnd();
	CRect GetClientImageRect(CRect rtClient);
	CRect GetScrollRect(CRect rtClient);
	CRect GetComboLayoutRect(CRect rtClient);
	void SetSeriesWndNo(int nNo){ m_nSeriesWndNo = nNo; };
	void OnSelChange(CString strLayout);
	void ChangeImageLayout(int nRow, int nCol);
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
	BOOL SetImage(CSeries* pSeries);
	BOOL ChangeComboLayout(int nRow, int nCol);
	BOOL ChangeSeries(int nSeriesNo);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	BOOL SetScoutScroll();
	void KillPlayTimer();

	void OnPagePrev();
	void OnPageNext();
	void SetPageNum(int nPage);
	int GetTotalPage() { return m_nPageNum; };
	int GetCurPage() { return m_nCurPage; };
	void SetFirstPage();

	void DICOM_PrintImages(CString strPagePath, BOOL bDrawAnnot, BOOL bDrawInfo);

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg BOOL OnMouseWheel(UINT nFlags, short zDelta, CPoint pt);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
};


