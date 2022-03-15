#pragma once
#include "ImageProcessing.h"
class CIRescale :
	public CImageProcessing
{
public:
	CIRescale();
	~CIRescale();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIRescale& operator=(const CIRescale& IP);
	virtual void Clean();
	int m_nRescalePoint;
	int m_nMask;
	int m_bMask;
	__int64 GetCDF(CUniImage* pImage);
	double m_dRescale[101];
	//void LUT16(Mat& src, Mat& dest, Mat& table);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	void Invert(Mat* matRaw, double dMin, double dMax);
	virtual void Assign(const CImageProcessing& ip);
};

