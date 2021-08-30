#pragma once
#include "ImageProcessing.h"
class CIPixelTune :
	public CImageProcessing
{
public:
	CIPixelTune();
	~CIPixelTune();
	int m_nBkMax;
	int m_nStMinPt, m_nStMin, m_nThresholdNum;
	int* m_pHist;
	unsigned short *m_pStretch;
	int m_nWidth, m_nHeight, m_nMaxHist, m_nMinHist, m_nMaxVal, m_nMinVal;
	int m_nBkNum;
	int m_nThreshold;
	double  m_dBitDepth;
	CString m_strProc;

	void SetInfo(double m_dBitDepth, int nWidth, int nHeight, int nThreshold = 10);
	BOOL BuildHistogram(unsigned char* pImage, double dBitDepth = 8.0, int nWidth = 0, int nHeight = 0, int nThreshold = 10);
	int GetSaturation(unsigned char* pImage, double dBitDepth, int nWidth, int nHeight);
	int ReverseFindZero(unsigned char* pImage, double dBitDepth, int nWidth, int nHeight, double dMax);
	BOOL CreateStretch(CUniImage* pImage, double dBitDepth, int nStMin, int nStMax, int nBk);
	void LUT16(Mat& src, Mat& dest, unsigned short* usTable, int nMax = 0);
	virtual void Clean();
	
	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CIPixelTune& operator=(const CIPixelTune& IP);
	void Invert(CUniImage* pImage, double dMin, double dMax);
	int CheckBkInv(int nThreshold, int nValue, int nBitDepth);

	virtual void Assign(const CImageProcessing& ip);
	BOOL AverageLine(vector<int>& vLineNo, CUniImage* pImage);
};

