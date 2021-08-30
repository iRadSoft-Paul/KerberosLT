#pragma once
#include "DropTarget.h"
#include "UniButton.h"
// CImageWnd
class CUniButton;
class CMagWnd;
class CUniImage;
class CPlayCtrlWnd;
class CUniImgToDcm;
class CImageWnd : public CWnd, public CDropTarget
{
	DECLARE_DYNAMIC(CImageWnd)

public:
	CImageWnd();
	virtual ~CImageWnd();
	void DrawBasicWnd(CPaintDC* pDC);
	int m_nOutline;
	COLORREF m_outLineCol;
	COLORREF m_bkCol;

	CUniImage* m_pUniImage;
	int m_nDeflateImage;
	TRACKMOUSEEVENT m_Tme;    // 마우스 위치를 알기 위한 구조체
	BOOL m_bMouseIn;
	BOOL m_bMouseLeave;
	BOOL m_bLButtonDown;
	BOOL m_bWndSelected;
	BOOL m_bDrawEdge;
	BOOL m_bToolIn;
	BOOL m_bScoutSet;
	BOOL m_nScoutSet;
	BOOL m_bInitialized;
	CPoint m_ptLBtnDown;
	CPoint m_ptMouseMove;
	CPoint m_ptLBtnUp;
	CPoint m_ptBasePos;
	bool m_bZoom;
	double m_dZoomDist;
	double m_dZoomRate;
	int	m_nZoomDistX;
	int m_nZoomDistY;

	BOOL m_bPan;
	BOOL m_bMag;
	CMagWnd* m_pMagWnd;
	int m_nMagMoveCount;
	CPoint m_ptWindowLevel;
	CString m_strPixelData;
	BOOL m_bPixelSpout;
	CPlayCtrlWnd* m_pPlayCtrlWnd;
	CRect m_rtPlayCtrlWnd;
	BOOL m_bPlay;
	BOOL m_bYoyo;

	CString m_strModality;
	CRITICAL_SECTION m_critDraw;

	BOOL m_bPrintMode;
	BOOL m_bRButtonWindowing;
	BOOL m_bRButtonDown;
	BOOL m_nImageViewType;

	CPoint m_ptMouseMoveOld;

	CUniButton* m_pBtnCrop;
	CUniButton* m_pBtnCropCancel;
	CRect m_rtBtnCrop;
	CRect m_rtBtnCropCancel;

	CUniButtonFactory m_UniBtnFac;
	CUniImgToDcm* m_pImageToDcm;

	CPoint m_ptRButtonDown;
	// operation
	BOOL Clean();
	BOOL SetUniImagePointer(CUniImage* pUniImage); // only refer. do not keep the image.
	BOOL DrawSelecting(CPaintDC* pDC, CRect rtClient, BOOL bMouseIn);
	BOOL DrawMouseLeave(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave);
	BOOL DrawMouseSelected(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave);
	BOOL DrawImage(CPaintDC* pDC, CRect rtClient);
	BOOL DrawImagePrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType = 0);
	BOOL DrawEdge(CPaintDC* pDC, CRect rtClient, BOOL bDraw);
	BOOL DrawBackGround(CPaintDC* pDC, CRect rtClient);
	BOOL DeleteAnnotation();
	BOOL DrawKeyImage(CPaintDC* pDC, CRect rtClient);
	BOOL DrawPixelData(CPaintDC* pDC, CRect rtClient);
	BOOL SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY); // set pixel spacing for all image in study.
	BOOL CancelCrop(CUniImage* pImage);
	BOOL CancelCropInstant(CUniImage* pImage);
	void OnToolsLButtonDown(UINT nFlag, CPoint point, CClientDC* pDC = NULL);
	void OnToolsMouseMove(UINT nFlag, CPoint point, CClientDC* pDC = NULL);
	void OnToolsLButtonUp(UINT nFlag, CPoint point, CClientDC* pDC = NULL);
	void OnToolsLButtonDbClick(UINT nFlag, CPoint point, CClientDC* pDC = NULL);
	void OnZoom(UINT nFlag, CPoint point, int nMouseAct);
	void OnPan(UINT nFlag, CPoint point, int nMouseAct);
	void OnFit(UINT nFlag, CPoint point, int nMouseAct);
	void OnMag(UINT nFlag, CPoint point, int nMouseAct);
	void OnReverse(UINT nFlag, CPoint point, int nMouseAct);
	void OnInverse(UINT nFlag, CPoint point, int nMouseAct);
	void OnFlip(UINT nFlag, CPoint point, int nMouseAct);
	void OnRotate(UINT nFlag, CPoint point, int nMouseAct);
	void OnRotateC(UINT nFlag, CPoint point, int nMouseAct);
	void OnWindowLevel(UINT nFlag, CPoint point, int nMouseAct);
	void ZoomClosing();
	void CheckToolType();
	void OnMeasure(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnArrow(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnAngle(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnText(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);

	void OnOvalRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnRectangleRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnCrop(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnFreeRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);

	void OnMarking(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnKeyImage(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnPixelSpout(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnCalibration(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void OnInfo(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC = NULL);
	void SetScoutInfo();
	void CalPlayCtrlRect(CRect rtClient);

	void Flip();
	void Reverse();
	void Rotate();
	void RotateC();
	//void CreatePlayCtrlWnd();
	//void Play();
	//void Stop();
	//void Repeat();
	//void Yoyo();
	//void KillAllTimer();

	//void Forward();
	//void Backward();
	//void FPSUp();
	//void FPSDown();
	//void SetFramePos(int nFramePos);
	void SetModality(CString strModality) { m_strModality = strModality; };
	void SetPrintMode(BOOL bPrintMode) { m_bPrintMode = bPrintMode; };
	void SetViewMode(int nType) { m_nImageViewType = nType; };

	void CreateBitmapForDICOMPrint(CString strFilePath, int nIndex = 0, BOOL bDrawAnnot = FALSE, BOOL bDrawInfo = FALSE);
	void DrawImageForDicomPrint(CClientDC* pDC, CRect rtClient, CString strFilePath, int nIndex = 0, BOOL bDrawAnnot = FALSE, BOOL bDrawInfo = FALSE);

	BOOL GetDIBImagePointer(CBitmap &Bitmap, CDC& dc, BITMAPINFO* pih, unsigned char* pByte);

	void CalCropBtnLoc(CRect rtClient);
	void CreateCropBtn();
	void DestoryCropBtn();
	void SetCropRect(CRect rtCrop);
	CRect RegularCrop();
	void ClearCrop();
	static int CallbackNotify(int nBtnID, void* pBtnPack);
	BOOL CheckPtInCropRect(CPoint point);
	void Crop();
	void Fit(CRect rtClient);
	CRect CropSize(int nType);
	CRect CropSize(int nWidth, int nHeight);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnMove(int x, int y);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
	afx_msg void OnDropFiles(HDROP hDropInfo);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


