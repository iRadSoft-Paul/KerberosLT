#include "stdafx.h"
#include "Contrast.h"


CIContrast::CIContrast()
{
	m_nType = IP_CONTRAST;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_dContrast = 0.0;
	m_dBright = 0.0;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CIContrast::~CIContrast()
{
}
void CIContrast::Clean()
{

}
void CIContrast::Run(CUniImage* pImage)
{
	Mat matDest;
	double dBright = 0.0;
	
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			CString strTrace;
			strTrace.Format(L"CIContrast::Run::(m_dContrast Value) : (%f)\n", m_dContrast);
			UniTrace(strTrace);
			pImage->m_matRaw.convertTo(matDest, -1, m_dContrast, dBright);
			pImage->m_matRaw = matDest;
		}
		matDest.release();
	}
}
void CIContrast::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIContrast& CIContrast::operator=(const CIContrast& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_dContrast = ip.m_dContrast;
	m_dBright = ip.m_dBright;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}

void CIContrast::Assign(const CImageProcessing& ip)
{
	CIContrast* pIP = (CIContrast*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_dContrast = pIP->m_dContrast;
	m_dBright = pIP->m_dBright;
}

void CIContrast::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_dContrast = msg.m_dContrast;
	m_dBright = msg.m_dBright;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
}