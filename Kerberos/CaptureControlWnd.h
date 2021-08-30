#pragma once
#include "CaptureParentWnd.h"
#include <vector>
#include <XTToolkitPro.h>
using namespace std;

class CUniMasterTabTitle;
class CUniMasterTabWnd;
const int ControlDetStatusBtnNum = 5;
enum CONTROL_WND {
	C_TOOL = 0,
	C_PROC01 = 1,
	C_PROC02 = 2
};

// CCaptureControlWnd
class CCaptureControlFrame;
class CCaptureControlWnd : public CCaptureParentWnd
{
	DECLARE_DYNAMIC(CCaptureControlWnd)

public:
	CCaptureControlWnd();
	virtual ~CCaptureControlWnd();

	void CalControlRect();
	BOOL m_bInitialized;
	
	vector<CXTPButton*> m_vBtnControl;
	vector<CRect*> m_vRectControl;

	vector <CRect> m_vTabRect;
	vector <CUniMasterTabTitle*> m_vTabTitle;

	vector<CRect> m_vBtnRect;
	vector<CXTPButton*> m_vBtn;

	vector<CRect> m_vXrayConsoleRect;
	vector<CRect> m_vBtnUpDownRect;
	vector<CXTPButton*> m_vBtnUpDown;



	CFont m_Font;

	CCaptureControlFrame* m_pControlFrame;


	void CalBtnRect();
	void DrawXrayConsole(CPaintDC* pDC);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnDestroy();
	afx_msg void OnBtnReconnect();
	afx_msg void OnBtnReset();
	afx_msg void OnBtnRawOpen();
	afx_msg void OnBtnTemp01();
	afx_msg void OnBtnTemp02();
};


