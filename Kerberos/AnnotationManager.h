#pragma once
#include "Annotation.h"
// CAnnotationManager 명령 대상입니다.
class CUniImage;
class CADemographicInfo;
class CAnnotationManager : public CObject
{
public:
	CAnnotationManager();
	CAnnotationManager(CWnd* pWnd);
	virtual ~CAnnotationManager();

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
	CString m_strPackedAnnot;
	CUniImage* m_pParentImage;

	CPoint m_ptLBtnDown;
	CPoint m_ptLBtnUp;
	//CFont* m_pFontDemographic;
	//CFont* m_pFontRuler;
	//CFont* m_pFontImagePos;
	// Operation
	void AddHead(CObject* pObject);
	void AddTail(CObject* pObject);
	void DrawAll(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0), CRect rtDisplay = CRect(0, 0, 0, 0), UINT nDraw = 1);
	//void DrawAllPrint(CPaintDC* pDC, CSize szDiff, CRect rtClient = CRect(0, 0, 0, 0));
	void DrawAllPrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, CRect rtDisplay = CRect(0, 0, 0, 0), UINT nDrawType = 0);
	void DrawAllPrintScreen(CPaintDC* pDC, CRect rtClient = CRect(0, 0, 0, 0), CRect rtDisplay = CRect(0, 0, 0, 0));
	CObject* FindAnnotation(CPoint ptSelect);

	void SetDrawCommand(int nComm) { m_nDrawCommand = nComm; };
	void SetParentWnd(CWnd* pWnd) { m_pParentWnd = pWnd; };
	//void ModifyAnnotation(CPoint ptSelect, )
	void ClearSelection();
	BOOL CheckSelection(UINT nFlags, CPoint point);
	int  GetSelectedOBType(UINT nFlags, CPoint point);
	BOOL SetCoordinateCorrection(CCoordinateMsg msg);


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

	void PackAnnotation();
	void LoadAnnotation(CStringArray* pStrArr);
	BOOL NormalizePointer(CPoint* pt1, CPoint* pt2);
	void DrawAllDicomPrint(CPaintDC* pDC, CRect rtClient, CRect rtDisplay, BOOL bDrawAnnot, BOOL bDrawInfo);
	BOOL IsCropSizeMove();
public:	
	void RotateAnnot(CPoint ptCenter);
	void RotateCAnnot(CPoint ptCenter);
	
	void Flip(CPoint ptCenter);
	void Reverse(CPoint ptCenter);

	CPoint ReversePoint(CPoint point, CPoint center);
	CPoint FlipPiont(CPoint point, CPoint center);
	CPoint RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle);

	BOOL CheckCropExist();
	BOOL RemoveCrop();
	BOOL AddMarking(CString strText, CRect rtPos);
	BOOL DeleteAllAnnotExceptCropMarking();
	BOOL NormalizeCrop();
	CAnnotationManager& operator=(CAnnotationManager& am);
	void CopyTo(CAnnotationManager* pAM);
	CAnnotation* FindSelectedAnnotation();
	BOOL RemoveDemographic();
	CADemographicInfo* GetDemographicInfo();
};


