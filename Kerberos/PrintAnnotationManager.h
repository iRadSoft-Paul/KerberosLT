#pragma once

#include "Annotation.h"
//#include "Line.h"

// CAPrintAnnotationManager command target

class CAPrintAnnotationManager : public CObject
{
public:
	CAPrintAnnotationManager();
	CAPrintAnnotationManager(CWnd* pWnd);
	virtual ~CAPrintAnnotationManager();

	void Clean();
// Attribute
public:
	CObList m_Annotation;
	int m_nDrawCommand = 0;
	int m_nAnnotMode = 0;

	//CLine* m_pLineTemp;
	CAnnotation* m_pAnnot;
	CWnd* m_pParentWnd;

	BOOL m_bLButtonDown;
	BOOL m_bLButtonUp;
	BOOL m_bMouseMove;
	CPoint m_ptBase; // to moving selected annotation.
	int m_nDistX;
	int m_nDistY;

	CCoordinateMsg m_CoordMsg;
	CObAttribute m_obAttribute;

	int m_nGridSize;
	//int m_nGridSizeX;
	//int m_nGridSizeY;

// Operation
	void AddHead(CObject* pObject);
	void AddTail(CObject* pObject);
	void DrawAll(CPaintDC* pDC, CRect rtClient = CRect(0,0,0,0));
	void DrawAllPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient = CRect(0, 0, 0, 0));
	//void DrawAllPrint(CPaintDC* pDC, CSize szDiff, float fDisplayRateX, float fDisplayRateY, CRect rtClient = CRect(0, 0, 0, 0));
	CObject* FindAnnotation(CPoint ptSelect);

	void SetDrawCommand(int nComm) { m_nDrawCommand = nComm; };
	void SetParentWnd(CWnd* pWnd) {m_pParentWnd = pWnd; };
	//void ModifyAnnotation(CPoint ptSelect, )
	void ClearSelection();
	BOOL CheckSelection(UINT nFlags, CPoint point);
	int  GetSelectedOBType(UINT nFlags, CPoint point);
	BOOL SetCoordinateCorrection(CCoordinateMsg msg);
	
	BOOL GetObAttribute();
	BOOL SetObAttribute(CObAttribute attribute);
	BOOL DeleteAnnotation();
// Event Manager
	void OnLButtonDblClk(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonDown(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonUp(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnMouseMove(UINT nFlags, CPoint point, CClientDC* pDC);

public: // event support func
	void OnLButtonDownNew(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonDownSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonDownSelectObject(UINT nFlags, CPoint point, CClientDC* pDC);

	void OnLButtonUpNew(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonUpSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnLButtonUpSelectObject(UINT nFlags, CPoint point, CClientDC* pDC);

	void OnMouseMoveNew(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnMouseMoveSelectGrip(UINT nFlags, CPoint point, CClientDC* pDC);
	void OnMouseMoveSelectObject(UINT nFlags, CPoint point, CClientDC* pDC);

	void CheckAnnotMode(CPoint point);
// Object
	CObject* CreateObject(int nOBType);
	CStringW IntToString(int nNum);
};

// Function
// 1. Create : click lbutton
// 2. Draw
// 3. Move / Modification : after selection body or point
// 4. Delete
// 5. Save / Load as string

