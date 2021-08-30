#pragma once
#include "UniMasterTabWnd.h"

const int nToolWidth = 200;
const int nToolWidthShort = 200;
const int nProcessWidth = 200;
const int nStatusHeight = 100;
const int nControlHeight = 100;

// CCaptureWnd
class CPatient;
class CCaptureProcessWnd;
class CCaptureStatusWnd;
class CCaptureToolWnd;
class CCaptureBaseWnd;
class CCaptureControlWnd;
class CCaptureWnd : public CUniMasterTabWnd
{
	DECLARE_DYNAMIC(CCaptureWnd)

public:
	CCaptureWnd();
	virtual ~CCaptureWnd();
	BOOL m_bInitialized;
	CRect m_rtTool;
	CRect m_rtProcess;
	CRect m_rtStatus;
	CRect m_rtCaptureBase;
	CRect m_rtControl;
	
	CCaptureToolWnd* m_pToolWnd;
	CCaptureProcessWnd* m_pProcessWnd;
	CCaptureStatusWnd* m_pCaptureStatusWnd;
	CCaptureBaseWnd* m_pCaptureBaseWnd;
	CCaptureControlWnd* m_pControlWnd;

	BOOL m_bIPExpand;

	BOOL OpenPatientTab(CPatient* pPatient);

	void Clear();
	void CalWndRect();
	void SetExpandIP();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


