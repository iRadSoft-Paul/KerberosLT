#pragma once
#include "ImageProcessing.h"
class CIBrightness :
	public CImageProcessing
{
public:
	CIBrightness();
	~CIBrightness();
	double m_dBrightness;
	int m_nBrightness[101];
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIBrightness& operator=(const CIBrightness& IP);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

