#pragma once
#include "UniTabFactory.h"
#include "UniButton.h"
#include "DropTarget.h"
#include <XTToolkitPro.h>   // Codejock Software Components
#include <afxole.h>
// CThumbImgWnd
class CUniImage;
class CSeries;
class CXTPButton;
class CStudy;
class CThumbImgWnd :public CWnd, public CDropTarget
{
	DECLARE_DYNAMIC(CThumbImgWnd)

public:
	CThumbImgWnd();
	virtual ~CThumbImgWnd();
	// attribute
	CUniImage* m_pUniImage;
	int m_nDeflateImage;
	int m_nThumbNo;
	int m_nThumbTotalNo;
	float m_fFontHeight;
	int m_nThumbType;
	COleDataSource m_DataSrc;
	COleDropTarget m_DropTarget;
	TRACKMOUSEEVENT m_Tme;    // 마우스 위치를 알기 위한 구조체
	BOOL m_bMouseIn;
	BOOL m_bMouseLeave;
	BOOL m_bLButtonDown;
	BOOL m_bWndSelected;
	BOOL m_bWndChecked;
	BOOL m_bDrawEdge;
	BOOL m_bStartDrag;
	CFont m_Font;
	CFont m_FontProc;
	COLORREF m_crFont;
	CSeries* m_pSeries;
	CXTPButton* m_pXTPMenuBtn;;
	CXTPButton* m_pXTPCheck;
	BOOL m_bDisplay;
	BOOL m_bInitialized;
	BOOL m_bRegistered;
	CRect m_rtMenu;
	CRect m_rtChecked;
	CMenu m_Menu;
	CPoint m_ptMouseMove;
	CPoint m_ptLButtonDown;

	BOOL m_bEditMode;

	CUniButtonFactory m_UniBtnFac;
	CUniButton* m_pUniBtnMenu;
	static int CallbackNotify(int nBtnID, void* pBtnPack);
	BOOL CreateButton();
	BOOL ClearButton();
	// operation
	BOOL Clean();
	BOOL SetUniImagePointer(CUniImage* pUniImage);
	BOOL DrawSelecting(CPaintDC* pDC, CRect rtClient, BOOL bMouseIn);
	BOOL DrawMouseLeave(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave);
	BOOL DrawMouseSelected(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave);
	BOOL DrawImage(CPaintDC* pDC, CRect rtClient);
	BOOL DrawEdge(CPaintDC* pDC, CRect rtClient, BOOL bDraw);
	BOOL DrawSent(CPaintDC* pDC, CRect rtClient, BOOL bDraw);

	BOOL StartDrag();
	BOOL SetSeries(CSeries* pSeries);

	void ThumbUp(CSeries* pSeriesAdd = NULL, CThumbImgWnd* pThumb = NULL);
	void ThumbDown(CSeries* pSeriesAdd = NULL, CThumbImgWnd* pThumb = NULL);

	void SetThumbType(int nType) { m_nThumbType = nType; };

	void ThumbImgDelete();
	void AddProcForDelete(CString strPC);
	CSeries* AddProc(CString strPC, int nCompensation = 0);

	void DelProc();
	void DelProcSave();
	void DelProcClose();
	void RecoverImage();

	BOOL StartDragImageAssign();
	BOOL DragDropMove(CString strFilename);
	BOOL SendImage();
	BOOL SendImage(CStudy* pStudy);
	//virtual DROPEFFECT OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	//virtual void OnDragLeave(CWnd* pWnd);
	//virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	void RevokeDragDrop();
	void SetThumbEdit(BOOL bSet) { m_bEditMode = bSet; };

	CSeries* CopyProc(CSeries* pSeriesO);
	void ChangeProc(CSeries* pSeries);
	void ChangeProcStitching(CSeries* pSeries);
	BOOL GetChecked();
	CSeries* AddStitchingProc(CString strProc = L"STITCHING");
	CSeries* AddProcForStitching(CString strPC, int nCompensation);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnDestroy();
	afx_msg void OnBtnDropDown();


	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDropFiles(HDROP hDropInfo);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
};


