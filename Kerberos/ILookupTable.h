#pragma once
#include "ImageProcessing.h"

enum {
	LINEAR = 11,
	SIGMOID = 22
} ;

class CILookupTable :
	public CImageProcessing
{
public:
	CILookupTable();
	~CILookupTable();

	unsigned short* m_pLookupTarget;
	unsigned short* m_pLookupAll;
	double* m_pSigmoid;
	double* m_pSigmoidExpand;
	int m_nLookupLength;
	int m_nMin;
	int m_nMax;
	int m_dGradiant;
	int m_nShiftLK;
	int m_nLookupType;
	int m_nExceedLookupLength;
	void CalLookup(int nType);


	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CILookupTable& operator=(const CILookupTable& IP);
	virtual void Clean();
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	void CopyLut(unsigned short* pSrc, unsigned short* pDest, int nMin, int nMax, int nSrcLength, int nDestLength);
	void Clear();
	void ShiftLookup();
	void CalLinear(double dGradiant, int nMin, int nMax);
	void CalShiftLinear(int nMinX, int nMinY, int nMaxX, int nMaxY);
	void CalSigmoid(double dSigmoidEndPt, double dX0);
	void CalSigmoidExpand(double dSigmoidEndPt, double dX0);

	virtual void Assign(const CImageProcessing& ip);
};

