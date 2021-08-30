#pragma once
#include "Annotation.h"
//#include "APrintText.h"
// CAPrintImageRect command target

class CAPrintImageRect : public CAnnotation
{
public:
	CAPrintImageRect();
	virtual ~CAPrintImageRect();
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

//	CAPrintText m_Text;
	BOOL m_bShutterMode;
	BOOL m_bROIMode;
	CRoiInfoMsg m_RoiInfoMsg;

	imgdes m_ImageDes;
	BOOL m_bImageInserted;
	int m_nAlign;

	CString m_strImagePath;
public:

	int load_jpg(CString strFilePath, imgdes *image);
	int load_bmp(CString strFilePath, imgdes *image);
	BOOL LoadImageToInsert(CString strPath);

	void DrawRectMove(CClientDC* pDC);

	void SetPointStart(CPoint ptStart, CPoint ptMove = CPoint(0, 0));// { m_ptStart = ptStart + ptMove; };
	void SetPointEnd(CPoint ptEnd, CPoint ptMove = CPoint(0, 0));// { m_ptEnd = ptEnd + ptMove; };
	CPoint GetPointStart() { return m_ptStart; };
	CPoint GetPointEnd() { return m_ptEnd; };

	void SetPointOldStart(CPoint ptStart);	// { m_ptOldStart = ptStart; };
	void SetPointOldEnd(CPoint ptEnd);		// { m_ptOldEnd = ptEnd; };
	CPoint GetPointOldStart() { return m_ptOldStart; };
	CPoint GetPointOldEnd() { return m_ptOldEnd; };

	CRect GetGripRectStart() { return m_rtGripStart; };
	CRect GetGripRectEnd() { return m_rtGripEnd; };

	void SetRectRadius(int nRadius){ m_nRectRadius = nRadius; };
	int GetRectRadius(){ return m_nRectRadius; };
	void SetShutterMode(BOOL bSet) { m_bShutterMode = bSet; };
	void SetROIMode(BOOL bSet) { m_bROIMode = bSet; };
	BOOL GetShutterMode() { return m_bShutterMode; };

	CRect CalInvalidateRegion();
	CRect CalImagePosition(CRect rtClient, int nWidth, int nHeight, int nAlign = 0);

	void DrawGripRect(CClientDC* pDC, CPoint ptStart, CPoint ptEnd, int nRadius = 2);

	virtual void Draw(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0));
	virtual	void DrawPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient = CRect(0, 0, 0, 0));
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

	virtual void SetAttribute(CObAttribute attribute);
};

