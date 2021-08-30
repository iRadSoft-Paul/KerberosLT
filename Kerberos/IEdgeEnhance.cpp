#include "stdafx.h"
#include "IEdgeEnhance.h"


CIEdgeEnhance::CIEdgeEnhance()
{
	m_nType = IP_EDGE_ENHANCE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nBoxSize = 1;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CIEdgeEnhance::~CIEdgeEnhance()
{
}
void CIEdgeEnhance::Clean()
{

}
void CIEdgeEnhance::Run(CUniImage* pImage)
{
	Mat matDest, matDest2;
	int nSize = m_nBoxSize * 3;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			boxFilter(pImage->m_matRaw, matDest, -1, Size(nSize, nSize));
			subtract(pImage->m_matRaw, matDest, matDest2);
			pImage->m_matRaw = matDest2;
		}
		matDest.release();
		matDest2.release();
	}
}
void CIEdgeEnhance::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIEdgeEnhance& CIEdgeEnhance::operator=(const CIEdgeEnhance& ip)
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

void CIEdgeEnhance::Assign(const CImageProcessing& ip)
{
	CIEdgeEnhance* pIP = (CIEdgeEnhance*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_nBoxSize = pIP->m_nBoxSize;

}
void CIEdgeEnhance::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nBoxSize = msg.m_nBoxSize;
}