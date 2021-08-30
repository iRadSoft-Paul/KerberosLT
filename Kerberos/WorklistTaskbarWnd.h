#pragma once
#include "EchoStatusWnd.h"
#include "DetectorStatusWnd.h"

// CWorklistTaskbarWnd

class CWorklistTaskbarWnd : public CWnd
{
	DECLARE_DYNAMIC(CWorklistTaskbarWnd)

public:
	CWorklistTaskbarWnd();
	virtual ~CWorklistTaskbarWnd();

	CRect m_rtProgress;
	CRect m_rtProgressContent;
	CRect m_rtDayTime;
	CProgressCtrl* m_pProgStorage;
	
	BOOL m_bInitialize;

	CRect m_rtEchoWorklistWnd;
	CRect m_rtEchoStorageWnd;

	CEchoStatusWnd m_echoWorklistWnd;
	CEchoStatusWnd m_echoStorageWnd;

	CRect m_rtDetStatusWnd1;
	CRect m_rtDetStatusWnd2;
	CRect m_rtDetStatusWnd3;

	CDetectorStatusWnd m_detStatusWnd1;
	CDetectorStatusWnd m_detStatusWnd2;
	CDetectorStatusWnd m_detStatusWnd3;

	CString m_strDirectoryName;
	long long m_lFreeBytesAvailable;
	long long m_lTotalNumberOfBytes;
	long long m_lTotalNumberOfFreeBytes;
	int m_nStorageUsagePercent;

	CString m_strDisplayStorageUsage;
	CString m_strDate, m_strTime, m_strDateTime;

	CFont m_Font;

	BOOL m_bRunEcho;

	BOOL CalStorageUsage();
	BOOL GetCurrentDayTime();
	void CalStatusWnd();
	void DispUsedDetWnd();
	void SetRunEcho(BOOL bSet);
	void SetDetectorAlias();

	void RefreshDetStatusWnd();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


