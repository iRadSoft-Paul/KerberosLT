#include "stdafx.h"
#include "IShiftLookup.h"


CIShiftLookup::CIShiftLookup()
{
	m_nType = IP_SHIFT_LOOKUP;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
}


CIShiftLookup::~CIShiftLookup()
{
}

void CIShiftLookup::Clean()
{

}
void CIShiftLookup::Run(CUniImage* pImage)
{
	Mat matDest;

	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			//pImage->m_matRaw.convertTo(matDest, -1, m_dContrast, dBright);
			pImage->m_matRaw = matDest;
		}
		matDest.release();
	}
}
void CIShiftLookup::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIShiftLookup& CIShiftLookup::operator=(const CIShiftLookup& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;

	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}
void CIShiftLookup::Assign(const CImageProcessing& ip)
{
	CIShiftLookup* pIP = (CIShiftLookup*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
}
void CIShiftLookup::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;

	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
}