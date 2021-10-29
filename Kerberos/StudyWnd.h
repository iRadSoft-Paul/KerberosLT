#pragma once
#include <afxole.h>
#include "LayoutManager.h"
#include "LayoutCBManager.h"
using namespace std;

// CStudyWnd
class CStudy;
class CThumbWnd;
class CSeries;
class CSeriesWnd;
class CUniImage;
class CUniImageManager;
class CFavoriteToolbar;
class CStudyWnd : public CWnd
{
	DECLARE_DYNAMIC(CStudyWnd)

public:
	CStudyWnd();
	virtual ~CStudyWnd();
	BOOL Clean();

	void DrawBasicWnd(CPaintDC* pDC);
	int m_nOutline;
	COLORREF m_outLineCol;
	COLORREF m_bkCol;

	// Attribute
public:
	CObList			m_SeriesWndList;
	CLayoutManager	m_SeriesLayout;
	CUniImageManager* m_pThumbImageManager;
	int				m_nDefaultSeriesWndNo;
	BOOL			m_bInitialized;
	int m_nRow;
	int m_nCol;

	CThumbWnd*		m_pThumbWnd;
	CRect			m_rtThumbWnd;
	int				m_nThumbHeight;
	int				m_nThumbType;
	CStudy*			m_pStudy;
	//CUniTabControl m_wndTabControl;
	int m_nCurSeries;
	int m_nCurSeriesWnd;
	int	m_nSlaveIndex;

	CSeries* m_pCurProcedure;
	BOOL m_bCrop;
	CFavoriteToolbar* m_pFavoriteToolbar;
	int m_nFavoriteWidth;
	CUniImage* m_pUniImageMarking;

	// Operation
public:
	void AddSeriesWnd(CSeriesWnd* pSeriesWnd);

	CSeriesWnd* GetSeriesWnd(int nIndex);
	CSeriesWnd* GetCurSeriesWnd();

	int GetSeriesWndNum();
	BOOL DestorySeriesWnd(int nIndex);
	BOOL DestoryAllSeriesWnd();
	BOOL RecalThumbWndRect(CRect rtClient);
	BOOL RecalSeriesWndRect(CRect rtClient);
	BOOL ChangeSeriesLayout(int nRow, int nCol);
	BOOL ChangeImageLayout(int nRow, int nCol, BOOL bReturn = FALSE);
	BOOL ChangeImageLayout(int nRow, int nCol, int nSelectedImageNo, BOOL bReturn);
	//BOOL AddTabWnd(LPCTSTR lpszTitle, int nIcon, int nWndNum);
	BOOL SetUniImageManager(CUniImageManager* pUniImageManager, int nSeriesIndex);
	// 통합시 변경 필요
	BOOL CreateThumbImage(CUniImageManager* pUniImageManager);
	BOOL AddThumbImage(CUniImage* pUniImage);
	BOOL SetThumbImage();
	BOOL SetStudy(CStudy* pStudy);
	BOOL SetStudyCompare(__int64 nMasterStudyKey, vector<CStudy*>& vStudyP);
	BOOL SetSeriesLayout(int nRow, int nCol);

	BOOL SetSeries(int nSeriesWndNo, int nSeriesNo);
	BOOL SetMergeSeries(int nSeriesWndNo, int nSeriesNo);
	__int64 GetStudyKey();

	void KillPlayTimer();
	BOOL SaveImagePS(BOOL bDispMsg = TRUE);
	void PageUpDown(BOOL bUP);
	void ApplyLayout(CSeriesWnd* pSeriesWnd);
	void ExportImage();

	BOOL SetSlaveIndex(int nIndex);
	int  GetSlaveIndex();
	void RefreshStudyWnd();
	BOOL ExpandSeriesWnd(int nSeriesWndNo);

	CSeries* CheckCurProcedure();
	CSeries* GetCurProcedure(BOOL bSetDetector = TRUE);
	BOOL SetActiveProcedure(int nIndex);
	BOOL CheckImageTaken(int nIndex);
	//CSeries* GetFirstProcedure();
	
	void SetCurProcedure();
	void UpdateThumbnailStatus(CSeries* pSeries = NULL);
	BOOL ChangeSeriesOrder(CSeries* pSeries, int nUpDown);

	BOOL CleanSeriesWnd(int nIndex);
	BOOL DeleteSeries(CString strSeriesInstanceUID);
	void ResetCurImgRecv();
	void SetCurImgRecv(CSeries* pSeries);
	void FindandSetCurImgRecv(BOOL bSetSeries = TRUE);
	void ResetThumbImgSelection();

	BOOL SaveStudy();
	void LoadThumbnail();
	BOOL SetCropOnImageWnd(int nType);
	BOOL SetCropOnImageWndAuto();
	void SetCrop(BOOL bCrop) { m_bCrop = bCrop; };
	CRect GetFavoriteRect(CRect rt);
	void RefreshImageWnd();
	BOOL ClearSameImageOnCrop(CUniImage* pImage);
	BOOL SetCurImgFlip();
	BOOL SetCurImgReverse();
	BOOL SetCurImgRotateL();
	BOOL SetCurImgRotateR();
	BOOL SetCurImgInverse();
	BOOL SetCurImageReset();
	BOOL SetCurImgFit();
	BOOL AddMarking(CUniImage* pUniImage);

	void DIsableImageWnd();
	void EnableImageWnd();
	BOOL SetCropAll(int nType, CRect rtCrop, float fDisplayRate);
	void SetCropRect(CUniImage* pUniImage, CRect rtCrop, float fDisplayRate);
	BOOL SetCropOnImageWnd(CString strCropSize);
	BOOL SetDetector(CSeries* pSeries);
	BOOL SetMarkingL();
	BOOL SetMarkingR();
	CRect GetMarkingPos(CUniImage* pUniImage); // left
	CRect GetMarkingPos2(CUniImage* pUniImage); // right

	BOOL RotateFree(int nDegree);
	BOOL SaveStudyOnly();
	BOOL SaveStudyOnlyExceptCrop();
	void UpdateThumbnailImage(CSeries* pSeries);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


