#pragma once


// CDetectorStatusWnd

class CDetectorStatusWnd : public CWnd
{
	DECLARE_DYNAMIC(CDetectorStatusWnd)

public:
	CDetectorStatusWnd();
	virtual ~CDetectorStatusWnd();
	COLORREF m_outLineCol;
	COLORREF m_bkCol;
	int m_nOutline;
	CFont m_Font;

	int m_nType;
	CString m_strName;
	CRect m_rtName;
	CRect m_rtImageNetwork;
	CRect m_rtImageBattery;

	CBitmap m_bmpWifi1;
	CBitmap m_bmpWifi2;
	CBitmap m_bmpWifi3;
	CBitmap m_bmpEthernet;
	CBitmap m_bmpDisconnect;

	CBitmap m_bmpBattery1;
	CBitmap m_bmpBattery2;
	CBitmap m_bmpBattery3;
	CBitmap m_bmpPlugIn;

	BOOL m_bStop;

	int m_nBatteryCharge;
	int m_nBatteryPercent;
	BOOL m_bBatteryUse;

	int m_nWifiSignal;
	BOOL  m_bUseWifi; // connected or disconnected

	BOOL m_bEthernet;
	BOOL m_bWifiAvailable; // supported or not.

	int m_nDetIndex;

	BOOL m_bInitialized;

	void SetDetIndex(int nIndex) { m_nDetIndex = nIndex; };
	void SetAutoCrop();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


