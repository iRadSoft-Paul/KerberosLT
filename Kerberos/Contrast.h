#pragma once
#include "ImageProcessing.h"
class CIContrast :
	public CImageProcessing
{
public:
	CIContrast();
	~CIContrast();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIContrast& operator=(const CIContrast& IP);
	virtual void Clean();

	double m_dContrast, m_dBright;
	virtual void Assign(const CImageProcessing& ip);
};

