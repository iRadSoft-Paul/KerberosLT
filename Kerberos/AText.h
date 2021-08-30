#pragma once
#include "Annotation.h"
// CAText 명령 대상입니다.

class CAText : public CAnnotation
{
public:
	CAText();
	virtual ~CAText();
	BOOL m_bMultiLine;
	int m_nTextHeight;
	int m_nTextWidth;
	CString m_strText;
	CPoint m_ptDistance;
	int m_nLineNo;
	int m_nPos;
	enum POS {
		POS_LEFT = 0,
		POS_TOP = 1,
		POS_RIGHT = 2,
		POS_BOTTOM = 3
	};

	CFont m_Font;
	COLORREF m_crFont;
	int m_nFontSize;
	CString m_strFontName;
	CRect m_rtGuide;
	CRect m_rtGuideGrip[4];
	CStringArray m_arrText;
	int m_nFontHeightMin;
	int m_nFontHeightMax;
	int m_fFontHeight;
	void SetFont(CString strFontName, COLORREF crFont, int nFontSize);
	void SetFreeFont(CString strFontName, int nFontHeight, COLORREF crFont = RGB(0, 0, 0), int nFontWidth = 0);
	void ApplyFont();
	void DrawGripRect(CClientDC* pDC, CRect rtGuide, int nRadius);
	void SetText(CString strText);
	void SetTextPos(CPoint ptPos);
	void SetMultiLine(int nLineNo, BOOL bSet = TRUE);
	void SetMinMaxFontSize(int nMin, int nMax);
	virtual void Draw(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0));
	virtual void DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	virtual void DrawObject(CClientDC* pDC);
	virtual void DrawGuide(CClientDC* pDC);
	virtual void DrawGuideGrip(CClientDC* pDC);
	virtual BOOL CheckSelection(UINT nFlags, CPoint point);

	virtual BOOL PtInSelectPoint(CPoint ptMouse);
	virtual BOOL PtInSelectObject(CPoint ptMouse);

	virtual CPoint ApplyCoordinateMsg(CPoint point, BOOL bCurrent = TRUE);	// ori(real image) to screen
	virtual CPoint RewindCoordinate(CPoint point, BOOL bCurrent = TRUE);		// screen to ori(real image)
	virtual void SetCoordinateMsg(CCoordinateMsg msg);
};


