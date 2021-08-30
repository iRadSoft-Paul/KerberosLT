#pragma once
#include "ImageProcessing.h"
class CIMedianBlur :
	public CImageProcessing
{
public:
	CIMedianBlur();
	~CIMedianBlur();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIMedianBlur& operator=(const CIMedianBlur& IP);
	virtual void Clean();
	int m_nKSize;
	virtual void Assign(const CImageProcessing& ip);
};

