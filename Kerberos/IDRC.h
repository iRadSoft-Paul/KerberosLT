#pragma once
#include "ImageProcessing.h"
class CIDRC :
	public CImageProcessing
{
public:
	CIDRC();
	~CIDRC();
	int m_nBoxSize;
	int m_nStrength;
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIDRC& operator=(const CIDRC& IP);
	virtual void Clean();
	unsigned short* CreateGammaTable(double dMin, double dMax, double dGamma, BOOL bReverse = TRUE);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	virtual void Assign(const CImageProcessing& ip);
};

