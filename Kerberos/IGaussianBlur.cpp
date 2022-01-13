#include "stdafx.h"
#include "IGaussianBlur.h"


CIGaussianBlur::CIGaussianBlur()
{
	m_nType = IP_GAUSSIAN_BLUR;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nKSizeGaussian = 1;
	m_dSigma = 2;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CIGaussianBlur::~CIGaussianBlur()
{

}
void CIGaussianBlur::Clean()
{

}
void CIGaussianBlur::Run(CUniImage* pImage)
{
	Mat matDest;
	cv::Size cvSize;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			//fastNlMeansDenoising(pImage->m_matRaw, matDest, 10, 7, 21);
			cvSize.width = m_nKSizeGaussian * 2;
			cvSize.height = cvSize.width;
			GaussianBlur(pImage->m_matRaw, matDest, cvSize, m_dSigma);
			pImage->m_matRaw = matDest;
			matDest.release();
		}
	}
}
void CIGaussianBlur::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIGaussianBlur& CIGaussianBlur::operator=(const CIGaussianBlur& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nKSizeGaussian = ip.m_nKSizeGaussian;
	m_dSigma = ip.m_dSigma;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}
void CIGaussianBlur::Assign(const CImageProcessing& ip)
{
	CIGaussianBlur* pIP = (CIGaussianBlur*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;

	m_nKSizeGaussian = pIP->m_nKSizeGaussian;
	m_dSigma = pIP->m_dSigma;
}
void CIGaussianBlur::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nKSizeGaussian = msg.m_nKSizeGaussian;
	m_dSigma = msg.m_dSigma;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
}