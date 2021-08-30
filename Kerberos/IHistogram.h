#pragma once
#include "ImageProcessing.h"
class CIHistogram : public CImageProcessing
{
public:
	CIHistogram();
	~CIHistogram();
	int* m_pHist;
	int* m_pHistSqueeze;
	int m_nWidth, m_nHeight, m_nMaxHist, m_nMinHist, m_nMaxVal, m_nMinVal;
	int m_nSqueezeX, m_nSqueezeY;
	double  m_dBitDepth;
	BOOL m_bBuildHistogram;

	int m_nThreshold;
	CFont m_FontThreshold;
	COLORREF m_clrFontThreshold;


	void SetInfo(double m_dBitDepth, int nWidth, int nHeight, int nThreshold = 10);
	BOOL BuildHistogram(unsigned short* pImage, double dBitDepth = 16.0, int nWidth = 0, int nHeight = 0, int nThreshold = 10, double dMax = 0);
	BOOL BuildHistogram(unsigned char* pImage, double dBitDepth = 8.0, int nWidth = 0, int nHeight = 0, int nThreshold = 10, double dMax = 0);

	BOOL SqueezeHistogram(int nSqueezeX, int nSqueezeY, int nThreshold = 10);
	int* GetHistogram();
	int* GetHistogramSqueeze();

	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIHistogram& operator=(const CIHistogram& ip);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

