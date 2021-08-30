#pragma once


#include "UniStudyTabControl.h"
#include "UniXTPTabPaintManager.h"
#include "UniXTPTabPaintManagerColorSet.h"
#include "UniXTPTabPaintManagerTheme.h"

// CPatientWnd
class CStudy;
class CPatient;
class CPatientWnd : public CWnd
{
	DECLARE_DYNAMIC(CPatientWnd)

public:
	CPatientWnd();
	virtual ~CPatientWnd();
	void DrawBasicWnd(CPaintDC* pDC);

	CPatient* m_pPatient;
	int m_nOutline;
	COLORREF m_outLineCol;
	COLORREF m_bkCol;

	CUniStudyTabControl m_wndTabCtrl;
	CUniXTPTabPaintManager m_UniXTPPaintManager;
	//CUniXTPTabPaintManagerColorSet m_UniXTPPaintManagerColorSet;
	//CUniXTPTabPaintManagerTheme m_UniXTPTabPaintManagerTheme;
	BOOL m_bInitialized;
	CFont m_Font;
	LOGFONT m_lFont;
	float m_fFontHeight;
	CString m_strFontName;

	UINT AddStudyWnd(CStudy* pStudy, BOOL bSetTab = TRUE);
	BOOL CloseAllStudy();
	BOOL CloseCurStudy();


	void CalPosition();
	BOOL ActivateTab(__int64 nStudyKey);

	void Clear();
	void SaveAll();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
};


