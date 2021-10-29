#pragma once

#include <XTToolkitPro.h>
using namespace std;
const int DetStatusBtnNum = 5;
// CCaptureDetectorStatusWnd
class CDetector;
class CCaptureDetectorStatusWnd : public CWnd
{
	DECLARE_DYNAMIC(CCaptureDetectorStatusWnd)

public:
	CCaptureDetectorStatusWnd();
	virtual ~CCaptureDetectorStatusWnd();

	COLORREF m_bkColor;
	COLORREF m_bkActColor;
	COLORREF m_FontCol;
	COLORREF m_FontColAct;
	COLORREF m_OutCol;

	BOOL m_bActive;
	int m_nCreateIndex;
	int m_nOutline;
	float m_fFontHeight;
	CFont m_Font;
	CString m_strFontName;
	CString m_strText;

	CWnd* m_pParent;
	
	vector<CRect> m_vBtnRect;
	vector<CXTPButton*> m_vBtn;
	BOOL m_bInitialize;

	CStatic* m_pPlugIn;
	HICON m_nIcon;
	CRect m_rtPlugIn;

	CBitmap m_bmpPlugIn;
	CBitmap m_bmpPlugOut;
	CBitmap m_bmpPlugOutNoConn;

	BOOL m_bConnect;
	CDetector* m_pDet;
	void SetParent(CWnd* pParent);
	void SetText(CString strText);
	void SetFontRenew(CString strFontName, float fFontHeight, COLORREF colFontBk, COLORREF colFontAct);
	void SetBkCol(COLORREF colBk, COLORREF colAc);
	void SetOutline(COLORREF colOut, int nOutline);
	void SetActive(BOOL bAct);
	void SetCreateIndex(int nIndex);
	void CalBtnRect();

	void DXDControl();
	void DXDControl2();
	void HADControl();
	void RAYControl();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnClose();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
};


