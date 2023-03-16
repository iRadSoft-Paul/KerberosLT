#pragma once
#include "UniImage.h"

#define IP_BRIGHTNESS						100
#define IP_CONTRAST							200
#define IP_GAMMA							300
#define IP_FFT								400
#define IP_GAUSSIAN_BLUR					500
#define IP_LOOKUP_TABLE						600	
#define IP_MEDIAN_BLUR						700
#define IP_SHARPEN							800
#define IP_BILATERAL						900
#define IP_PIXEL_TUNE						1000
#define IP_EDGE_ENHANCE				1100
#define IP_LATITUDE							1200
#define IP_AVERAGE							1300
#define IP_ENHANCE_DRC					1400
#define IP_ENHANCE_FREQ_START		1500
#define IP_ENHANCE_FREQ_END		1600
#define IP_ENHANCE_GRADIENT			1700
#define IP_HISTOGRAM					1800
#define IP_CLAHE_DEFAULT				1900
#define IP_SHIFT_LOOKUP					2000
#define IP_HIST_THRESHOLD				2100
#define IP_DYNAMIC_RANGE_COMP				2200
#define IP_RESCALE							2300
#define IP_GRID_REMOVE						2400
#define IP_MULTISCALE						2500
#define IP_SIGMOIDE_EXPAND					2600
#define IP_MASK								2700
class CIPMsg {
public:
	CIPMsg() {
		m_nType = 0;
		m_nIndex = 0;
		m_bUse = FALSE;
		m_dSigmaBilateral = 1;
		m_nKSize = 3;
		m_nKSizeGaussian = 1;
		m_dSigma = 2;
		m_dContrast = 1.0;
		m_dBright = 0.0;
		m_nMinValue = 32167;
		m_nMaxValue = 32167;
		//m_dGamma = 1.0;
		m_nGammaPoint = 50;
		m_nRescalePoint = 50;
		m_dGradient = 1.0;
		m_nThreshold = 1;
		m_nLookupType = 11; // 11 LINEAR, 22 SIGMOID
		m_nSharpening = 1;
		m_nShiftLK = 0;
		m_nClahe = 1;
		m_nClaheBox = 1;
		m_nBoxSize = 3;
		m_nDRCBoxSize = 12;
		m_nDRCStrength = 2;
		m_nFreqStart = 60;
		m_nFreqEnd = 200;
		m_nGradientN = 2;
		m_nBandPassReject = 0;
		m_bUseGrid = FALSE;
		m_nMultiscalePoint = 5;
		m_nMultiscaleDepth = 5;
		m_dBrightness = 0.0;
		m_nSharpenStrength = 1;
		m_nMask = 0;
	};
	~CIPMsg() {};
	CIPMsg& operator=(const CIPMsg& msg);
	int m_nType;
	int m_nIndex;
	int m_bUse;
	int m_bUseGrid;
	int m_nMinValue;
	int m_nMaxValue;
	double m_dSigmaBilateral; // For bilateral
	int m_nKSize;  // For median, only 3 and 5 can be for 16UC.
	int m_nKSizeGaussian;
	double m_dSigma; // For Gaussian?
	double m_dContrast, m_dBright;
	//double m_dGamma;
	int m_nGammaPoint;
	int m_nRescalePoint;
	double m_dGradient; // For Latitude.
	int m_nThreshold; // Histogram
	int m_nLookupType; // for Lookup table type;
	int m_nSharpening;
	int m_nSharpenStrength;
	int m_nShiftLK;
	int m_nClahe, m_nClaheBox;
	int m_nBoxSize; // average filter
	int m_nDRCBoxSize;
	int m_nDRCStrength;
	int m_nFreqStart;	 // FFT
	int m_nFreqEnd;	 // FFT
	int m_nGradientN;	 // FFT
	int m_nBandPassReject;
	int m_nMultiscalePoint;
	int m_nMultiscaleDepth;
	int m_nMask;
	double m_dBrightness;
	CString m_strProc;
	CString m_strGridAlias;
};

class CImageProcessing
{
public:
	CImageProcessing();
	virtual ~CImageProcessing();
	int m_nType;
	int m_nIndex;
	int m_bUse;
	int m_nMinValue;
	int m_nMaxValue;

	void SetIPType(int nType)	{ m_nType = nType; };
	void SetIndex(int nIndex)	{ m_nIndex = nIndex; };
	void SetUse(BOOL bUse)		{ m_bUse = bUse; };
	
	int GetIPType()		{ return m_nType; };
	int GetIndex()		{ return m_nIndex; };
	int IsUse()				{ return m_bUse; };
	

	virtual void Run(CUniImage* pImage);
	virtual void DrawSpecific(CPaintDC* pDC, CRect rtDraw);
	virtual void SetVariable(CIPMsg msg);
	virtual CImageProcessing& operator=(const CImageProcessing& IP);
	virtual void Clean();
	virtual void Assign(const CImageProcessing& ip);
};

