#pragma once


// CCaptureParentWnd

class CCaptureParentWnd : public CWnd
{
	DECLARE_DYNAMIC(CCaptureParentWnd)

public:
	CCaptureParentWnd();
	virtual ~CCaptureParentWnd();

	int m_nOutline;
	COLORREF m_outLineCol;
	COLORREF m_bkCol;

	virtual void DrawBasicWnd(CPaintDC* pDC);
protected:
	DECLARE_MESSAGE_MAP()
};


