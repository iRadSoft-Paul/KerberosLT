#pragma once
#include "ImageProcessing.h"
class CISharpening :
	public CImageProcessing
{
public:
	CISharpening();
	~CISharpening();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CISharpening& operator=(const CISharpening& IP);
	virtual void Clean();

	virtual void Assign(const CImageProcessing& ip);

	int m_nSharpen;
	double m_nSharpenStrength;
//	Mat m_mask5, m_mask9;
};

