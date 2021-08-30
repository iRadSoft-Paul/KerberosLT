#pragma once
#define IMAGELAYOUT_ROW_MAX 9
#define IMAGELAYOUT_COL_MAX 9
#define THUMBLAYOUT_ROW_MAX 3
#define THUMBLAYOUT_COL_MAX 30
#define DEMOGRAPHIC_ROW_MAX 20
#define DEMOGRAPHIC_COL_MAX 7

class CLayoutManager
{
public:
	CLayoutManager();
	~CLayoutManager();
	UINT m_nImageRow;	 // max == 9
	UINT m_nImageCol;	 // max == 9
	CRect m_rtImageRegion;
	CRect m_rtImageLayout[IMAGELAYOUT_ROW_MAX][IMAGELAYOUT_COL_MAX];
	CRect m_rtImgLayout[IMAGELAYOUT_ROW_MAX*IMAGELAYOUT_COL_MAX];
	CRect m_rtDemographicLayout[DEMOGRAPHIC_ROW_MAX*DEMOGRAPHIC_COL_MAX]; // 20 * 7
																		  // row col -->
																		  // | 1  2  3  4
																		  // V 5  6  7  8
																		  //   9 10 11 12

	CRect GetImageRect(UINT nRow, UINT nCol);
	CRect GetImageRect(int nIndex); // nRow starts from 1. nCol is same.
	CRect GetDemographicRect(int nIndex);
	BOOL SetImageRect(UINT nRow, UINT nCol, CRect rtRect);

	BOOL SetImageRow(UINT nRow) {
		if (nRow > 0 && nRow <= IMAGELAYOUT_ROW_MAX) { m_nImageRow = nRow; return TRUE; }
		else return FALSE;
	};
	BOOL SetImageCol(UINT nCol) {
		if (nCol > 0 && nCol <= IMAGELAYOUT_ROW_MAX) { m_nImageCol = nCol; return TRUE; }
		else return FALSE;
	};
	BOOL SetThumbImageRow(UINT nRow) {
		if (nRow > 0 && nRow <= THUMBLAYOUT_ROW_MAX) { m_nImageRow = nRow; return TRUE; }
		else return FALSE;
	};
	BOOL SetThumbImageCol(UINT nCol) {
		if (nCol > 0 && nCol <= THUMBLAYOUT_COL_MAX) { m_nImageCol = nCol; return TRUE; }
		else return FALSE;
	};
	BOOL SetDemographicRow(UINT nRow) {
		if (nRow > 0 && nRow <= DEMOGRAPHIC_ROW_MAX) { m_nImageRow = nRow; return TRUE; }
		else return FALSE;
	};
	BOOL SetDemographicCol(UINT nCol) {
		if (nCol > 0 && nCol <= DEMOGRAPHIC_COL_MAX) { m_nImageCol = nCol; return TRUE; }
		else return FALSE;
	};

	// lead new
	INT GetImageRow() { return m_nImageRow; };
	INT GetImageCol() { return m_nImageCol; };

	BOOL RecalLayout(CRect rtClient);
	BOOL RecalLayoutDemographic(CRect rtClient, int nDemoRow, int nDemoCol);
	BOOL RecalLayoutDemographicUpDown(CRect rtClient, int nDemoRow, int nDemoCol, int nMaxHeight);
};

