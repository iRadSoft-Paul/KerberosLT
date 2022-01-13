#include "stdafx.h"
#include "IAverageBlur.h"


CIAverageBlur::CIAverageBlur()
{
	m_nType = IP_AVERAGE;
	m_nIndex = 0;
	m_bUse = FALSE;

	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nBoxSize = 3;
}


CIAverageBlur::~CIAverageBlur()
{
}

void CIAverageBlur::Clean()
{

}

void CIAverageBlur::Run(CUniImage* pImage)
{
	Mat matDest, matDest2;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			// DRC
			//boxFilter(pImage->m_matRaw, matDest, -1, cv::Size(m_nBoxSize, m_nBoxSize));
			//pImage->m_matRaw = matDest;
			//matDest.release();

			//boxFilter(pImage->m_matRaw, matDest, -1, Size(m_nBoxSize*10, m_nBoxSize * 10));
			//subtract(pImage->m_matRaw, matDest, matDest2);
			//cv::add(pImage->m_matRaw, matDest2, pImage->m_matRaw);
			//matDest.release();
			//matDest2.release();
			
			//////////////////////////////////////////////////
			// Denosing
			std::vector<float> h;
			h.push_back(m_nBoxSize * 1);
			fastNlMeansDenoising(pImage->m_matRaw, matDest, h, 15, 5, NORM_L1);
			//////////////////////////////////////////////////
			// Median
			//int nMedian = 1 + (m_nBoxSize * 2); // 3, 5, 7, 9, 11
			//medianBlur(pImage->m_matRaw, matDest, nMedian);
			//////////////////////////////////////////////////
			//Gaussian
			//cv::Size cvSize;

			//int nGaussianBox = 1 + (m_nBoxSize * 2); // 3, 5, 7, 9, 11

			//cvSize.width = nGaussianBox;
			//cvSize.height = cvSize.width;
			//GaussianBlur(pImage->m_matRaw, matDest, cvSize, 2);
			//////////////////////////////////////////////////
			pImage->m_matRaw = matDest;
			matDest.release();
		}
	}
}

void CIAverageBlur::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIAverageBlur& CIAverageBlur::operator=(const CIAverageBlur& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_nBoxSize = ip.m_nBoxSize;
	return *this;
}

void CIAverageBlur::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nBoxSize = msg.m_nBoxSize;
}

void CIAverageBlur::Assign(const CImageProcessing& ip)
{
	CIAverageBlur* pIP = (CIAverageBlur*)&ip;
	m_nType =		pIP->m_nType;
	m_nIndex =		pIP->m_nIndex;
	m_bUse =		pIP->m_bUse;
	m_nMinValue =	pIP->m_nMinValue;
	m_nMaxValue =	pIP->m_nMaxValue;
	m_nBoxSize =	pIP->m_nBoxSize;
}