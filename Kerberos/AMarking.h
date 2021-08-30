#pragma once
#include "ARectangle.h"
// CAMarking 명령 대상입니다.

class CAMarking : public CARectangle
{
public:
	CAMarking();
	virtual ~CAMarking();
	BOOL m_bMultiLine;
	int m_nTextHeight;
	int m_nTextWidth;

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
	CString m_strText;

	int m_nMarkSizeX;
	int m_nMarkSizeY;
	CPoint m_ptPoint;
	BOOL m_bTextSetUp;
	BOOL m_bGripMove;
	CRect m_rtInitial;
	int m_nInvalidCount;
	BOOL m_bAddInDirect;

	BOOL m_bIgnoreReverseFlip;

	void SetFont(CString strFontName, COLORREF crFont, int nFontSize);
	void ApplyFont();
	void DrawGripRect(CClientDC* pDC, CRect rtGuide, int nRadius);
	void SetText(CString strText);
	void SetTextPos(CPoint ptPos);
	void SetMultiLine(int nLineNo, BOOL bSet = TRUE);

	void DrawMove(CClientDC* pDC);
	void DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius = 2);
	void SetMousePoint(CPoint ptPoint);
	void CalFontSize(CClientDC* pDC, CFont* oldfont);
	void SetInitialRect();
	void SetGripMove(BOOL bSet) { m_bGripMove = bSet; };
	BOOL NormalizePointer(CPoint* pt1, CPoint* pt2);
	BOOL NormalizePrintPointer(CPoint* pt1, CPoint* pt2);

	BOOL PopUpMarkingDlg();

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
	virtual void SetCoordinateJob();
	virtual void KeepOldPoint();
	CPoint RewindCoordinateFixCurrent(CPoint point, BOOL bCurrent = TRUE);
	virtual void SetCoordinateMsg(CCoordinateMsg msg);
};


