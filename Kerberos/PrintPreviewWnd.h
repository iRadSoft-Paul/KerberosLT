#pragma once

#include "PrintAnnotationManager.h"
#include <vector>
using namespace std;

class CPaper
{
	CSize m_szA4;
	CSize m_szB5;
	CSize m_szA3;
	CSize m_szB4;
	CSize m_sz8INX10IN;
	CSize m_sz10INX12IN;
	CSize m_sz10INX14IN;
	CSize m_sz11INX14IN;
	CSize m_sz14INX14IN;
	CSize m_sz14INX17IN;
public:
	CPaper(){
		m_nWidth = 0;
		m_nHeight = 0;
		m_nMargin = 100; // Default Margin. Left/Right/Top/Bottom. This is added because of physical margin of printer.
		// MM_LOMETRIC use 0.1mm unit.
		m_szA4.cx = 2100;
		m_szA4.cy = 2970;

		m_szB5.cx = 1820;
		m_szB5.cy = 2570;

		m_szA3.cx = 2970;
		m_szA3.cy = 4200;

		m_szB4.cx = 2570;
		m_szB4.cy = 3640;

		m_sz8INX10IN.cx = 2032;
		m_sz8INX10IN.cy = 2540;

		m_sz10INX12IN.cx = 2540;
		m_sz10INX12IN.cy = 3048;

		m_sz10INX14IN.cx = 2540;
		m_sz10INX14IN.cy = 3556;

		m_sz11INX14IN.cx = 2794;
		m_sz11INX14IN.cy = 3556;

		m_sz14INX14IN.cx = 3556;
		m_sz14INX14IN.cy = 3556;

		m_sz14INX17IN.cx = 3556;
		m_sz14INX17IN.cy = 4318;
	};
	~CPaper(){};

	int m_nType;
	int m_nWidth;
	int m_nHeight;
	int m_nMargin;
	void SetPaperType(int nType);
	int GetPaperType(){ return m_nType; };
	CSize GetPaperSize(int nType);
	CSize GetPaperSize();
	void SetMargin(int nMargin) { m_nMargin = nMargin; };
	int GetMargin() { return m_nMargin; };
	CPaper& operator=(const CPaper& p){
		if (this == &p) return *this;

		m_nType = p.m_nType;
		m_nWidth = p.m_nWidth;
		m_nHeight = p.m_nHeight;
		m_nMargin = p.m_nMargin;

		m_szA4 = p.m_szA4;
		m_szB5 = p.m_szB5;
		m_szA3 = p.m_szA3;
		m_szB4 = p.m_szB4;

		m_sz8INX10IN = p.m_sz8INX10IN;
		m_sz10INX12IN = p.m_sz10INX12IN;
		m_sz10INX14IN = p.m_sz10INX14IN;
		m_sz11INX14IN = p.m_sz11INX14IN;
		m_sz14INX14IN = p.m_sz14INX14IN;
		m_sz14INX17IN = p.m_sz14INX17IN;

		return *this;
	}
};
// CPrintPreviewWnd
class CPrintSeriesWnd;
class CUniImageManager;
class CAPrintStaticText;
class CPrintPreviewWnd : public CWnd
{
	DECLARE_DYNAMIC(CPrintPreviewWnd)

public:
	CPrintPreviewWnd();
	virtual ~CPrintPreviewWnd();

	CPrintSeriesWnd* m_pSeriesWnd;


	CPaper m_Paper;
	BOOL   m_bMouseIn;

	float m_fDisplayRateX;
	float m_fDisplayRateY;
	float m_fDisplayRate;

	float m_fPanMoveX;
	float m_fPanMoveY;

	int m_nToolType = 0;
	CAPrintAnnotationManager m_AnnotationManager;

	int m_nGridSize;
	vector<CPoint> m_vGridHStart;
	vector<CPoint> m_vGridHEnd;

	vector<CPoint> m_vGridVStart;
	vector<CPoint> m_vGridVEnd;

	int m_nPageNo;
	BOOL m_bDrawPageNo;
	BOOL m_bImagePrint;
	BOOL m_bInitialized;
	CRect m_rtClient;
	CAPrintStaticText* m_pAnnotPage; 
public:
	void InvalidateImages(BOOL bAll);
	void PrintImage(CDC* pDC, CSize szDiff);
	void OnPrevPage();
	void OnNextPage();
	void SetPageNo(int nPage = 1){ m_nPageNo = nPage; };
	void SetDrawPageNo(BOOL bTrue = TRUE){ m_bDrawPageNo = bTrue; };
	BOOL GetDrawPageNo() {	return m_bDrawPageNo;};
	void Clean();
	void SetPaperType(int nType);
	void SetPaperMargin(int nMargin);
	CSize GetPaperSize();
	int   GetPaperType();
	void SetTool(int nType);
	void SetDrawComm(int nType);
	void DeleteAnnotation();
	void PackCoordinateMsg();
	void CalGridLine(CRect rtClient, int nGridSize);
	void DrawGrid(CClientDC* pDC);
	void DrawPageNo(CClientDC* pDC);

	void SetSeriesUniImageManager(CUniImageManager* pUniImageManager);
	void SetSeriesLayout(int nRow, int nCol);
	void SetSeriesClientRect(CRect rtImageClient);
	void SetSeriesWndPosition(CRect rtImageClient);

	void OnToolsLBtnDown(UINT nFlags, CPoint point, CClientDC* pDC = NULL);
	void OnToolsLBtnUp(UINT nFlags, CPoint point, CClientDC* pDC = NULL);
	void OnToolsMouseMove(UINT nFlags, CPoint point, CClientDC* pDC = NULL);

	void OnLine(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnRectangle(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnImageRect(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnStaticText(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnDynamicText(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnInfoBar(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);
	void OnInfoBar2(UINT nFlags, CPoint point, int nBtnType, CClientDC* pDC = NULL);

	void DICOMPrintImage(CString strPagePath, BOOL bDrawAnnot, BOOL bDrawInfo);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
};


