#pragma once
#include "ImageProcessing.h"

class CISigmoidExpand :
	public CImageProcessing
{
public:
	CISigmoidExpand();
	~CISigmoidExpand();
	unsigned short* m_pLookupTarget;
	unsigned short* m_pLookupAll;
	int m_nLookupLength;
	int m_dGradiant;

	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CISigmoidExpand& operator=(const CISigmoidExpand& IP);
	virtual void Clean();
	int m_nRescalePoint;
	double m_dRescale[101];
	//void LUT16(Mat& src, Mat& dest, Mat& table);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax);
	void CalSigmoidExpand(double dSigmoidEndPt, double dX0);
	void ShiftLR(int nMove);
	virtual void Assign(const CImageProcessing& ip);
};

