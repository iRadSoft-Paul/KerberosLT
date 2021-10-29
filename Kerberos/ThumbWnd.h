#pragma once

#include <XTToolkitPro.h>
#include <vector>

using namespace std;
const int max_thumb_num = 50;
// CThumbWnd
class CUniImageManager;
class CThumbImgWnd;
class CStudy;
class CSeries;
class CThumbWnd : public CWnd
{
	DECLARE_DYNAMIC(CThumbWnd)

public:
	CThumbWnd();
	CThumbWnd(int nType);
	virtual ~CThumbWnd();
	int m_nType;

	CPtrList m_ImageWndList;
	//CLayoutManager m_ThumbLayout;
	CUniImageManager* m_pUniImageManager;

	BOOL m_bInitialized;
	int m_nDefaultThumbWndNo;
	int			m_nRow;
	int			m_nCol;
	//CScrollBar m_Scrollbar;
	CXTPScrollBar m_Scrollbar;
	int m_nScrollbarHeight;
	int m_nCurThumbnailNo;

	int m_nMaxSeries;
	int m_nAvailable;
	CSize m_szThumbnail;
	CRect m_rtThumb[max_thumb_num];
	int m_nPos;
	CStudy* m_pStudy;
	CSeries* m_pLastTakenSeries;
	CThumbImgWnd* m_pDelThumb;
	vector<CThumbImgWnd*> m_vDelThumb;
	BOOL m_bProcMove;
	CThumbImgWnd* m_pThumImageWndMoveStart;
	CPoint m_ptPointMoveStart;
	int m_nThumbNoMoveStart;

	BOOL m_bSelecting;
	BOOL m_bEditMode;

	BOOL Clean();
	void AddImageWnd(CThumbImgWnd* pImageWnd);
	CThumbImgWnd* AddImageWnd();
	CThumbImgWnd* GetImageWnd(int nIndex);
	int GetImageWndNum();
	int GetThumbNailNum();
	BOOL DestoryImageWnd(int nIndex);
	BOOL DestoryAllImageWnd();
	BOOL ResetImageSelection();
	BOOL SetUniImageManager(CUniImageManager* pUniImageManager);
	BOOL SetUniImageWnd();

	CRect GetScrollRect(CRect rtClient);
	BOOL SetThumbnailNum(int nNoSeries);

	void RecalThumbLayout(int nNoSeries);

	BOOL DeleteAllImage();
	BOOL CalThumbnailLayout(CRect rtClient);
	BOOL SetPos(int nPos);
	BOOL PosLeft();
	BOOL PosRight();

	BOOL SetStudy(CStudy* pStudy);
	CSeries* UpdateThumbnailStatus(CSeries* pSeries = NULL);
	BOOL ImageWndUp(CThumbImgWnd* pImgWnd);
	BOOL ImageWndDown(CThumbImgWnd* pImgWnd);
	void RefreshImageWnd();
	BOOL DeleteImageWnd(int nIndex);
	BOOL DeleteImageWnd(CThumbImgWnd* pThumb);
	void   CallDeleteImageWnd(CThumbImgWnd* pThumb);
	CSeries* AddProcedure(CStudy* pStudy, CString strProcedure);
	CSeries* CopyProcedure(CStudy* pStudy, CSeries* pSeriesO, CString strProcedure);
	CThumbImgWnd* GetLastImgWnd();
	void SetSelection(CSeries* pSeries, BOOL bSetSeries = TRUE);
	void UpdateWorklistThumbnailStatus();
	void ResetThumbImage();
	BOOL DeleteSeries(CString strSeriesInstanceUID);
	void SetThumbSelecting(BOOL bSelecting) { m_bSelecting = bSelecting; };
	BOOL GetThumbSelecting() { return m_bSelecting; };

	int GetSelectedWndNum();
	int GetThumbNum();
	CThumbImgWnd* GetThumbImageWnd(int nIndex);
	void AddDelProc(CThumbImgWnd* pThumbWnd);
	void DelProcClosing();
	void SetThumbEdit(BOOL bSet);
	void SendSelectedImage();
	void UpdateThumbnail();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnPaint();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	afx_msg void OnDestroy();
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnVScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
};


