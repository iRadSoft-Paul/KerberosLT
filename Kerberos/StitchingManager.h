#pragma once
using namespace std;
using namespace cv;

#include <vector>
class CStudy;
class CSeries;
class CStudyWnd;
class CImageObject;
class CStitchingObject;
class CStitchingManager
{
public:
	CStitchingManager();
	~CStitchingManager();
	
	CStudy* m_pStitchingStudy;
	CStudyWnd* m_pTargetStudyWnd;
	CSeries* m_pSeriesAdd;
	CStitchingObject* m_pStitchingResult;
	vector<CString> m_vCheckedSeriesInstanceUID;
	vector<CStitchingObject*> m_vStitchingObs;
	int m_nPrevMove, m_nIndex;
	double m_dPrevZoomUser;
	BOOL m_bClear, m_bSoft, m_bShowGuide;
	double m_dClear, m_dSoft;
	void Initialize();
	void Clean();
	void StartWorknig();
	void StopWorking();
	void CleanStitchingResult();
	BOOL IsWorking();
	BOOL SetStitching(CStudyWnd* pStudyWnd);
	BOOL m_bStitchingWorking;

	void Draw(CPaintDC* pDC, CRect rtClient, double dTransparency);
	void DrawCtrlWnd(CPaintDC* pDC, CRect rtClient, double dZoomClinet, double dTransparency, CPoint ptPan = CPoint(0, 0), double dZoomUser = 1.0, CPoint ptZoom = CPoint(0, 0));
	void DrawBlack(CPaintDC* pDC, CRect rtClient);
	void DrawOutline(CPaintDC* pDC, CRect rtClient, int nPenWidth, COLORREF clLine);
	void DrawImageEach(CPaintDC* pDC, CRect rtClient);
	void MoveStitchingObject(int nIndex, int nMoveX, int nMoveY);
	void DrawImageTarget(CPaintDC* pDC, CRect rtClient);

	BOOL CheckThumbnail(CStudyWnd* pStudyWnd);
	BOOL CheckSize(CStudyWnd* pStudyWnd);
	BOOL CopyStudyForStitching(CStudyWnd* pStudyWnd);
	BOOL AddStitchingProcedure(CStudyWnd* pStudyWnd);

	BOOL BuildStitchingObject();
	BOOL UpdateStitchingObject();
	BOOL PreviewStitchingObject();

	BOOL CancelStitching(CStudy* pStudy);
	void DrawImageEachTransparent(CPaintDC* pDC, CRect rtClient, double dTransparency);
	void DrawImageEachTransparentCtrlWnd(CPaintDC* pDC, CRect rtClient, double dZoomClient, double dTransparency, CPoint ptPan = CPoint(0, 0), double dZoomUser = 1.0, CPoint ptZoom = CPoint(0,0) );
	
	double GetFitXYRate(CRect rtClient);
	BOOL TopStObject(int nIndex);
	BOOL BottomStObject(int nIndex);
	BOOL RearrangeGrayscale();
	void WindowLevel(int nIndex, CPoint pt);
	void WindowLevelSpeed(int nIndex, CPoint pt);
	BOOL LaplacianComposition();
	BOOL AutoCrop();
	void PostProcessing();
	BOOL CheckOverlapped();
	void InitializedStitchingResult();
	BOOL AlphaBlend();
};


