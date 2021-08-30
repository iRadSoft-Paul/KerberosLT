#pragma once
#include "ImageProcessing.h"
class CIGaussianBlur :
	public CImageProcessing
{
public:
	CIGaussianBlur();
	~CIGaussianBlur();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIGaussianBlur& operator=(const CIGaussianBlur& IP);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);

	int m_nKSizeGaussian;
	double m_dSigma;
};

