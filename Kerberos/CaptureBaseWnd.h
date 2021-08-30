#pragma once
#include "CaptureParentWnd.h"
#include "UniPatientTabControl.h"
#include "UniXTPTabPaintManager.h"
#include "UniXTPTabPaintManagerColorSet.h"
#include "UniXTPTabPaintManagerTheme.h"
// CCaptureBaseWnd
class CPatient;	
class CStudy;
class CStudyWnd;
class CCaptureBaseWnd : public CCaptureParentWnd
{
	DECLARE_DYNAMIC(CCaptureBaseWnd)

public:
	CCaptureBaseWnd();
	virtual ~CCaptureBaseWnd();

	CUniPatientTabControl m_wndTabCtrl;
	CUniXTPTabPaintManager m_UniXTPPaintManager;
	BOOL m_bInitialized;
	CFont m_Font;
	LOGFONT m_lFont;
	float m_fFontHeight;
	CString m_strFontName, m_strTimerPID;
	UINT AddPatientWnd(CPatient* pPatient, BOOL bSetTab = TRUE);
	UINT AddStudyWnd(CStudy* pStudy);
	BOOL CloseAllStudy();
	BOOL CloseCurPatient();
	BOOL ClosePatient(int nIndex);
	BOOL ClosePatient(CString strPID);
	BOOL ClosePatientTimer(CString strPID);
	BOOL OpenDummyTimer();
	BOOL CreateDummy();
	void CalPosition();
	BOOL ActivateTab(CString strPID);
	CStudyWnd* GetCurStudyWnd();
	CStudyWnd* GetStudyWnd(BOOL bFirst = TRUE);
	BOOL CheckStudyOpened(__int64 nStudyKey);
	CStudy* GetStudyOpened(__int64 nStudyKey);
	void Clear();
	BOOL CheckSeries(CString strSeriesDesc);
	int GetPatientWndNum();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


