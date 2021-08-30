#pragma once
#include "ImageProcessing.h"
class CIShiftLookup :
	public CImageProcessing
{
public:
	CIShiftLookup();
	~CIShiftLookup();
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIShiftLookup& operator=(const CIShiftLookup& IP);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

