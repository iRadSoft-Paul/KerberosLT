#pragma once
#include "ImageProcessing.h"
class CIAverageBlur :
	public CImageProcessing
{
public:
	CIAverageBlur();
	~CIAverageBlur();

	int m_nBoxSize;

	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIAverageBlur& operator=(const CIAverageBlur& IP);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

