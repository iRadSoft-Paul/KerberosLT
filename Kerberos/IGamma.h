#pragma once
#include "ImageProcessing.h"
class CIGamma :
	public CImageProcessing
{
public:
	CIGamma();
	~CIGamma();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIGamma& operator=(const CIGamma& IP);
	int m_nGammaPoint;
	double m_dGamma[101];
	//void LUT16(Mat& src, Mat& dest, Mat& table);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

