#include "stdafx.h"
#include "ILatitude.h"


CILatitude::CILatitude()
{
	m_nType = IP_LATITUDE;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_dGradient = 1;
}

CILatitude::~CILatitude()
{
}
void CILatitude::Clean()
{

}
void CILatitude::Run(CUniImage* pImage)
{
	if (m_bUse == TRUE)
	{
		;
	}
}
void CILatitude::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CILatitude& CILatitude::operator=(const CILatitude& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_dGradient = ip.m_dGradient;

	return *this;
}
void CILatitude::Assign(const CImageProcessing& ip)
{
	CILatitude* pIP = (CILatitude*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_dGradient = pIP->m_dGradient;

}
void CILatitude::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_dGradient = msg.m_dGradient;
}