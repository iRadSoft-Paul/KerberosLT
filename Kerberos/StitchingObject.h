#pragma once
#include "ImageObject.h"
// CStitchingObject 명령 대상입니다.
using namespace cv;
using namespace std;

class CImageObject;
class CStitchingObject : public CObject
{
public:
	CStitchingObject();
	virtual ~CStitchingObject();

	CImageObject * m_pIO;
	CRect m_rtDisplay, m_rtDisplayFit, m_rtDisplayTotal;
	CRect m_rtTarget;
	CPoint m_ptMove;
	Mat m_matColor, m_matLaplacianSrc;
	double m_dZoomRate, m_dZoomClient, m_dMax, m_dRatio;
	int m_nIndex;

	BOOL SetImageObject(CImageObject* pIO);
	CRect CalDrawRect(CRect rtClient, int nIndex, int nTotal);
	CRect CalDrawRect(CRect rtClient, int nIndex, int nTotal, double dZoomClient);
	CRect CalDrawRect(CRect rtClient, int nIndex, int nTotal, double dZoomClient, double dZoomUser);
	CRect CalDrawRect(CRect rtClient);
	void Clean();
	void MoveImage(int nMoveX, int nMoveY);

	int GetZoomedMoveX();
	int GetZoomedMoveY();

	void WindowLevel(CPoint point);
	void WindowLevelSpeed(CPoint point);
	void ExtractLaplacianSrc(cv::Rect rt);
	void CreateMatColorFromRaw();

};


