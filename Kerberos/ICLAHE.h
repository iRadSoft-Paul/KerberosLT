#pragma once
#include "ImageProcessing.h"
class CICLAHE :
	public CImageProcessing
{
public:
	CICLAHE();
	~CICLAHE();
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void Run(CUniImage* pImage);
	virtual void SetVariable(CIPMsg msg);
	virtual CICLAHE& operator=(const CICLAHE& IP);
	virtual void Clean();
	int m_nClahe, m_nClaheBox;
	Mat equalizeHistogram(CUniImage* pImage);
	Mat LaplacianPyramid(CUniImage* pImage, int nLevel);
	Mat equalizeHistogram(Mat& matSrc, int nWidth, int nHeight, int nBitDepth);
	Mat BBHE(CUniImage* pImage);
	Mat equalizeHistogramExceptBk(CUniImage* pImage);
	Mat equalizeHistogramEnhanceGradiant(CUniImage* pImage);
	Mat equalizeHistogramAverage(CUniImage* pImage);
	unsigned short* CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse = TRUE);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	virtual void Assign(const CImageProcessing& ip);
	void shuffleDFT(Mat& src);
	void displayDFT(Mat& src);
};

