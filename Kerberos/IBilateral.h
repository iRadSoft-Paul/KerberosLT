#pragma once
#include "ImageProcessing.h"
class CIBilateral :
	public CImageProcessing
{
public:
	CIBilateral();
	~CIBilateral();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIBilateral& operator=(const CIBilateral& IP);

	double m_dSigma;
	int m_nWidth, m_nHeight;


	double kernelRadius;
	double ** kernelD;
	double *gaussSimilarity;

	void InitializeBilateralFilter(CUniImage* pImage, double sigmaD, double sigmaR);

	void apply(CUniImage* pImage, int i, int j);
	bool isInsideBoundaries(int m, int n);
	double similarity(int p, int s);
	double gauss(double sigma, int x, int y);
	double getSpatialWeight(int m, int n, int i, int j);

	void calGaussSimilarity(int nLength, double nTwoSigmaRSquared);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

