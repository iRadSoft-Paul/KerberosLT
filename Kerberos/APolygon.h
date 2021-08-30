#pragma once
#include "Annotation.h"
#include "AText.h"
// CAPolygon 명령 대상입니다.

class CAPolygon : public CAnnotation
{
public:
	CAPolygon();
	CAPolygon(COLORREF crPen, COLORREF crFont, int nPenWidth, int nFontSizeFactor, CString strFontName = L"Arial");
	virtual ~CAPolygon();
	CPoint m_ptPolygon[4096];
	CPoint m_ptRealPolygon[4096];
	CPoint m_ptBasePolygon[4096];
	int	   m_nPolyIndex;
	//CRect  m_rtClient;


	CPoint m_ptStart;
	CPoint m_ptEnd;
	CPoint m_ptRealStart;
	CPoint m_ptRealEnd;
	CPoint m_ptOldStart;
	CPoint m_ptOldEnd;
	CRect m_rtGripStart;
	CRect m_rtGripEnd;
	CRect m_rtOldGripStart;
	CRect m_rtOldGripEnd;
	CPen m_Pen, *m_pOldPen;

	CPoint m_ptOriginBack;
	CPoint m_ptObMoveStart;
	CPoint m_ptObMoveEnd;
	int m_nDiffX, m_nDiffY;
	int m_nPenWidth;
	COLORREF m_crPen;

	int m_nRectRadius;
	BOOL m_bSelectStartPT;
	BOOL m_bSelectEndPT;

	CAText m_Text;
	BOOL m_bShutterMode;
	CRoiInfoMsg m_RoiInfoMsg;
	BOOL m_bROIMode;
	COLORREF m_crFont;
	CString m_strFontName;
	int m_nFontSizeFactor;
public:
	void DrawPolygonMove(CClientDC* pDC);

	void SetPointStart(CPoint ptStart, CPoint ptMove = CPoint(0, 0));// { m_ptStart = ptStart + ptMove; };
	void SetPointEnd(CPoint ptEnd, CPoint ptMove = CPoint(0, 0));// { m_ptEnd = ptEnd + ptMove; };
	CPoint GetPointStart() { return m_ptStart; };
	CPoint GetPointEnd() { return m_ptEnd; };


	void AddPoint(CPoint ptAdd);
	void MovePoint(CPoint ptMove);
	void CalScreenPoint();
	void CalScreenPrintPoint(CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType);
	void MoveClosing();

	void SetPointOldStart(CPoint ptStart);	// { m_ptOldStart = ptStart; };
	void SetPointOldEnd(CPoint ptEnd);		// { m_ptOldEnd = ptEnd; };
	CPoint GetPointOldStart() { return m_ptOldStart; };
	CPoint GetPointOldEnd() { return m_ptOldEnd; };

	CRect GetGripRectStart() { return m_rtGripStart; };
	CRect GetGripRectEnd() { return m_rtGripEnd; };

	void SetRectRadius(int nRadius) { m_nRectRadius = nRadius; };
	int GetRectRadius() { return m_nRectRadius; };
	void SetShutterMode(BOOL bSet) { m_bShutterMode = bSet; };
	BOOL GetShutterMode() { return m_bShutterMode; };
	void SetROIMode(BOOL bSet) { m_bROIMode = bSet; };

	CRect CalInvalidateRegion();
	void DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius = 2);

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
	virtual void KeepOldPoint();
	virtual void SetCoordinateMsg(CCoordinateMsg msg);
};


