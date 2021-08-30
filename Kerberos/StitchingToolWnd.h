#pragma once


// CStitchingToolWnd
class CStitchingWnd;
class CStitchingToolFrame;
class CStitchingToolWnd : public CWnd
{
	DECLARE_DYNAMIC(CStitchingToolWnd)

public:
	CStitchingToolWnd();
	virtual ~CStitchingToolWnd();
	CStitchingToolFrame* m_pStToolFrame;
	CStitchingWnd* m_pStWnd;
	BOOL m_bInitialized;
	
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


