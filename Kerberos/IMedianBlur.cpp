#include "stdafx.h"
#include "IMedianBlur.h"


CIMedianBlur::CIMedianBlur()
{
	m_nType = IP_MEDIAN_BLUR;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nKSize = 3;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CIMedianBlur::~CIMedianBlur()
{
}
void CIMedianBlur::Clean()
{

}
void CIMedianBlur::Run(CUniImage* pImage)
{
	Mat matDest;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			// Median
			medianBlur(pImage->m_matRaw, matDest, m_nKSize);
			pImage->m_matRaw = matDest;
			matDest.release();
		}
	}
}

void CIMedianBlur::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIMedianBlur& CIMedianBlur::operator=(const CIMedianBlur& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nKSize = ip.m_nKSize;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}
void CIMedianBlur::Assign(const CImageProcessing& ip)
{
	CIMedianBlur* pIP = (CIMedianBlur*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_nKSize = pIP->m_nKSize;

}
void CIMedianBlur::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nKSize = msg.m_nKSize;
}