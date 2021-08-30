#pragma once
#include "ImageProcessing.h"
class CIMSE :
	public CImageProcessing
{
public:
	CIMSE();
	~CIMSE();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIMSE& operator=(const CIMSE& IP);
	virtual void Clean();
	int m_nMultiscalePoint;
	int m_nMultiscaleDepth;
	double m_dMultiscale[50];
	//void LUT16(Mat& src, Mat& dest, Mat& table);
	Mat LaplacianPyramid(CUniImage* pImage, int nLevel);
	Mat EnhanceContrast(CUniImage* pImage, int nDiameter, int nGradient, int nCenter, double dStrength);
	unsigned short* CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	virtual void Assign(const CImageProcessing& ip);
};

