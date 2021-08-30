#pragma once


// CMagWnd
class CUniImage;
class CMagWnd : public CWnd
{
	DECLARE_DYNAMIC(CMagWnd)
	CUniImage* m_pUniImage;
	CPoint m_ptPoint;
	CSize m_szMag;
	CRect m_rtMag;
	BOOL m_bResizeImage;
public:
	CMagWnd();
	virtual ~CMagWnd();
	BOOL Create(CRect rect, CWnd* pParentWnd);
	BOOL SetImage(CUniImage* pUniImage);
	BOOL SetPosition(CPoint ptPoint);
	BOOL SetMagSize(CSize szMag);
	CRect CalSourceRect(CPoint ptPoint, CSize szMag, float fZoomRate);
	BOOL DrawImage(CPaintDC* pDC, CRect rtClient);
	BOOL FreeImage();

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
};


