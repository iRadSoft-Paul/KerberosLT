#pragma once
#include "ImageProcessing.h"
class CILatitude :
	public CImageProcessing
{
public:
	CILatitude();
	~CILatitude();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual void Clean();
	virtual CILatitude& operator=(const CILatitude& IP);
	double m_dGradient;

	virtual void Assign(const CImageProcessing& ip);
};

