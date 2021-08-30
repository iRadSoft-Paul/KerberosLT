#pragma once
#include "Annotation.h"
#include "AText.h"
// CARuler

class CARuler : public CAnnotation
{
public:
	CARuler();
	virtual ~CARuler();

	CPoint m_ptStart;
	CPoint m_ptEnd;
	CPoint m_ptRealStart;
	CPoint m_ptRealEnd;

	CPen m_Pen, *m_pOldPen;

	CPoint m_ptOriginBack;
	CPoint m_ptObMoveStart;
	CPoint m_ptObMoveEnd;
	int m_nDiffX, m_nDiffY;
	int m_nPenWidth;
	COLORREF m_crPen;

	CAText m_Text;
	//CFont  m_Font;
	CFont* m_pFont;
	CFont m_Font;
	int m_nGap;
	int m_nTickLength;
	int nTick;
	// pixel num for each tick.
	float m_fPixelNumX;
	float m_fPixelNumY;
	float m_fRealPixelNumX;
	float m_fRealPixelNumY;
public:
	void DrawRuler(CClientDC* pDC);
	void DrawRulerPrint(CClientDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	void DrawLine(CClientDC* pDC);
	void CalDrawPosition(CRect rtClient);
	void CalDrawPrintPosition(CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	void CalTickAndGap(CRect rtClient);
	void SetPointStart(CPoint ptStart, CPoint ptMove = CPoint(0, 0));// { m_ptStart = ptStart + ptMove; };
	void SetPointEnd(CPoint ptEnd, CPoint ptMove = CPoint(0, 0));// { m_ptEnd = ptEnd + ptMove; };
	CPoint GetPointStart() { return m_ptStart; };
	CPoint GetPointEnd() { return m_ptEnd; };

	virtual void KeepOldPoint();

	virtual void Draw(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0));
	virtual void DrawPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	virtual void DrawObject(CClientDC* pDC);
	virtual void DrawGuide(CClientDC* pDC);
	virtual void DrawGuideGrip(CClientDC* pDC);
	virtual BOOL PtInSelectPoint(CPoint ptMouse);
	virtual BOOL PtInSelectObject(CPoint ptMouse);
	virtual BOOL CheckSelection(UINT nFlags, CPoint point);

	virtual CPoint ApplyCoordinateMsg(CPoint point, BOOL bCurrent = TRUE);	// ori(real image) to screen
	virtual CPoint RewindCoordinate(CPoint point, BOOL bCurrent = TRUE);		// screen to ori(real image)
	virtual void SetCoordinateJob();
	virtual void SetCoordinateMsg(CCoordinateMsg msg);
};


