#pragma once
#include "ImageProcessing.h"
#include "UserProfile.h"

class CEnhanceDataSet;
class CIFFT :
	public CImageProcessing
{
public:
	CIFFT();
	~CIFFT();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIFFT& operator=(const CIFFT& IP);

	int m_nFreqStart;
	int m_nFreqEnd;
	int m_nGradient;
	int m_nBandPassReject;
	
	BOOL m_bUseGrid;
	CString m_strAlias;
	CString m_strProc;
	CString m_strGridAlias;
	CEnhanceDataSet m_en;
	double* m_dTable;
	double m_dDepth, m_dGamma;
	int m_nShiftLeft;

	void GridRemove(CUniImage* pImage);
	void HighPassEnhance(CUniImage* pImage); 
	void HighPassEnhance2(CUniImage* pImage);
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
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	void LUT_DOUBLE(Mat& src, Mat& dest, double* dTable);
	void SetHighPassMargin(Mat& src, int nMargin = 96);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

