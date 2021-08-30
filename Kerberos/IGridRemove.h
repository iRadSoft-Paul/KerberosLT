#pragma once
#include "ImageProcessing.h"
#include "UserProfile.h"

class CEnhanceDataSet;
class CIGridRemove :
	public CImageProcessing
{
public:
	CIGridRemove();
	~CIGridRemove();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIGridRemove& operator=(const CIGridRemove& IP);
	virtual void Clean();
	
	int m_nFreqStart;
	int m_nFreqEnd;
	int m_nGradient;
	int m_nBandPassReject;

	BOOL m_bUseGrid;
	CString m_strAlias;
	CString m_strProc;
	CString m_strGridAlias;
	CEnhanceDataSet m_en;


	void GridRemove(CUniImage* pImage);
	void HighPassEnhance(CUniImage* pImage);
	void shuffleDFT(Mat& src);
	void displayDFT(Mat& src);
	Mat getEnhance(Size size, float fValueR, float fValueV);
	Mat getIdealLowPassFilter(Size size);
	Mat getCrossFilter(Size size);
	Mat getBandPassFilter(Size size, double dDist, double dGradient = 2.0, double dDistReject = 30);
	Mat getButterWorthFilter(Size size, double dDist, double dGradient = 2.0);
	Mat getHighPassFilter(Size size, double dDistReject = 60, double dGradient = 2.0, double dStrength = 1.0);
	Mat getEnhance(Size size);
	Mat getIdealGridFilter(Size size, int nDistX, int nDistY, int nRadius);
	Mat getIdealGridFilter85(Size size, int nDistX, int nDistY, int nRadius);
	Mat getIdealGridFilter103(Size size, int nDistX, int nDistY, int nRadius);
	Mat getGridFilterDefault(Size size);
	Mat getGridFilter85(Size size);
	Mat getGridFilter85Rough(Size size);
	Mat getGridFilter103(Size size);
	Mat getGridFilter85H(Size size);
	Mat getGridFilter103H(Size size);
	//Mat getIdealGridFilter103(Size size, int nDistX, int nDistY, int nRadius);
	Mat getIdealGridFilter85Rect(Size size, int nDistX, int nDistY, int nRadius);
	virtual void Assign(const CImageProcessing& ip);
	BOOL AverageLine(vector<int>& vLineNo, CUniImage* pImage);
};

