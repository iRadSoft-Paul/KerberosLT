#pragma once
#include "ImageProcessing.h"

class CIEdgeEnhance :
	public CImageProcessing
{
public:
	CIEdgeEnhance();
	~CIEdgeEnhance();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIEdgeEnhance& operator=(const CIEdgeEnhance& IP);
	virtual void Clean();
	int m_nBoxSize;
	virtual void Assign(const CImageProcessing& ip);
};

