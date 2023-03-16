#include "stdafx.h"
#include "ImageProcessing.h"


CIPMsg& CIPMsg::operator=(const CIPMsg& msg)
{
	if (this == &msg) return *this;

	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_bUseGrid = msg.m_bUseGrid;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_dSigmaBilateral = msg.m_dSigmaBilateral;
	m_nKSize = msg.m_nKSize;
	m_nKSizeGaussian = msg.m_nKSizeGaussian;
	m_dSigma = msg.m_dSigma;
	m_dContrast = msg.m_dContrast;
	m_dBright = msg.m_dBright;
//	m_dGamma = msg.m_dGamma;
	m_nGammaPoint = msg.m_nGammaPoint;
	m_nRescalePoint = msg.m_nRescalePoint;
	m_nThreshold = msg.m_nThreshold;
	m_dGradient = msg.m_dGradient;
	m_nLookupType = msg.m_nLookupType;
	m_nSharpening = msg.m_nSharpening;
	m_nSharpenStrength = msg.m_nSharpenStrength;
	m_nClahe = msg.m_nClahe;
	m_nClaheBox = msg.m_nClaheBox;
	m_nShiftLK = msg.m_nShiftLK;
	m_nBoxSize = msg.m_nBoxSize;
	m_nDRCBoxSize = msg.m_nDRCBoxSize;
	m_nDRCStrength = msg.m_nDRCStrength;
	m_nFreqStart = msg.m_nFreqStart;
	m_nFreqEnd = msg.m_nFreqEnd;
	m_nGradientN = msg.m_nGradientN;
	m_nBandPassReject = msg.m_nBandPassReject;
	m_strProc = msg.m_strProc;
	m_strGridAlias = msg.m_strGridAlias;
	m_nMultiscalePoint = msg.m_nMultiscalePoint;
	m_nMultiscaleDepth = msg.m_nMultiscaleDepth;
	m_dBrightness = msg.m_dBrightness;
	
	m_nMask = msg.m_nMask;

	return *this;
}

CImageProcessing::CImageProcessing()
{
	m_nType = 0;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CImageProcessing::~CImageProcessing()
{

}

CImageProcessing& CImageProcessing::operator=(const CImageProcessing& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;

	return *this;
}

void CImageProcessing::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
}

void CImageProcessing::Run(CUniImage* pImage)
{

}

void CImageProcessing::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

void CImageProcessing::Clean()
{

}

void CImageProcessing::Assign(const CImageProcessing& ip)
{
	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
}