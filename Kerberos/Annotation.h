#pragma once
#include "Definition.h"
// CAnnotation 명령 대상입니다.

class CAnnotation : public CObject
{
public:
	CAnnotation();
	virtual ~CAnnotation();
	int m_nObjectType;
	int m_nSelectionType; // 0 none, 1 point, 2 body
	BOOL m_bSelect;
	BOOL m_bMultiSelect;
	BOOL m_bDrawGuide;
	CPoint m_ptBase;
	CRect m_rtGuide;
	COLORREF m_crGuide;
	int m_nGuideThickness;
	int m_nGripRadius;
	COLORREF m_crGrip;
	CRect m_rtGrip[4];
	CCoordinateMsg m_CoordMsgOld;
	BOOL m_bMouseMove;
	BOOL m_bDrawGripRect;
	CPoint m_ptDisplay;
	CPoint m_ptRealDisplay;
	BOOL m_bLocationCorrect;
public:
	int		m_nRotateAngle;
	int		m_nZoomDiffX, m_nZoomDiffY;
	int		m_nZDiffX, m_nZDiffY;
	float	m_fZoomRate;		// zoom rate from fit image to image zoommed.
	float	m_fDisplayRate;		// compare between real image and fit image to layout.
	float	m_fOldZoomRate;		// zoom rate from fit image to image zoommed.
	float	m_fOldDisplayRate;		// compare between real image and fit image to layout.
	float	m_fRealZoomRate;	// fZoomRate * DisplayRate
	BOOL	m_bFlip;
	BOOL	m_bReverse;
	float	m_fPanMoveX;
	float	m_fPanMoveY;
	CPoint  m_ptImageCenter;
	CRect	m_rtDisplay;
	CRect	m_rtOldDisplay;
	CRect	m_rtClient;
	CRect	m_rtOldClient;

	float m_fPixelSpacingX;
	float m_fPixelSpacingY;

	int		m_nWindowWidth;
	int		m_nWindowLevel;
	void*   m_pUniImage;

	BOOL	m_bFitRotate;
	int		m_nFitOffsetX;
	int		m_nFitOffsetY;
	int		m_nPermanentRotate;
public:
	virtual void Draw(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0));
	virtual void DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	virtual void DrawPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient);
	virtual void DrawObject(CClientDC* pDC);
	virtual void DrawGuide(CClientDC* pDC);
	virtual void DrawGuideGrip(CClientDC* pDC);
	virtual int CheckSelection(UINT nFlags, CPoint point);
	//virtual void SetGuideRect(CRect rtGuide);
	//virtual void DrawObject(CClientDC* pDC);

	virtual BOOL PtInSelectPoint(CPoint ptMouse);
	virtual BOOL PtInSelectObject(CPoint ptMouse);

	virtual CPoint ApplyCoordinateMsg(CPoint point, BOOL bCurrent = TRUE);	// ori(real image) to screen
	virtual CPoint RewindCoordinate(CPoint point, BOOL bCurrent = TRUE);		// screen to ori(real image)
	virtual void KeepOldPoint();

	void SetSelectionType(int nSelect) { m_nSelectionType = nSelect; };
	int GetSelectionType() { return m_nSelectionType; };
	int GetOBType() { return m_nObjectType; };
	void SwapTwoPoint(CPoint& ptPointA, CPoint& ptPointB);
	void SwapTwoRect(CRect& rtRectA, CRect& rtRectB);
	void SetMultiSelect(BOOL bSet) { m_bMultiSelect = bSet; };
	BOOL GetMultiSelect() { return m_bMultiSelect; };

	void SetPtBase(CPoint point) { m_ptBase = point; };
	CPoint GetPtBase() { return m_ptBase; };
	void SetMouseMove(BOOL bMove) { m_bMouseMove = bMove; };
	virtual void SetCoordinateMsg(CCoordinateMsg msg);
	virtual void SetCoordinateJob();
	CPoint	RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle);
	CPoint Flip(CPoint point, CPoint center);
	CPoint Reverse(CPoint point, CPoint center);
	void SetDrawGripRect(BOOL bSet);
};


