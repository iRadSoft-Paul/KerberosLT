#include "stdafx.h"
#include "Brightness.h"


CIBrightness::CIBrightness()
{
	m_nType		= IP_BRIGHTNESS;		
	m_nIndex		= 0;
	m_bUse			= FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_dBrightness = 0;
	int j = 0;
	for (int i = 50; i < 101; i++)
	{
		m_nBrightness[i] = ((i - 50) * 100);
		m_nBrightness[50 - j++] = (m_nBrightness[i] * -1);
	}
}

CIBrightness::~CIBrightness()
{
	int a = 1;
}
void CIBrightness::Clean()
{
	int a = 1;
}
void CIBrightness::Run(CUniImage* pImage)
{
	Mat matDest;

	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			double dBrightness = 0.0;
			int nLevel = m_dBrightness;
			dBrightness = m_nBrightness[nLevel];

			if (pImage != NULL)
			{
				CString strTrace;
				strTrace.Format(L"CIBrightness::Run::(m_dBrightness:dBrightness Value) : (%d:%f)\n", nLevel, dBrightness);
				UniTrace(strTrace);
				pImage->m_matRaw.convertTo(matDest, -1, 1.0, dBrightness);
				pImage->m_matRaw = matDest;
			}
			matDest.release();
		}
	}
}

void CIBrightness::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}
CIBrightness& CIBrightness::operator=(const CIBrightness& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_dBrightness = ip.m_dBrightness;
	return *this;
}
void CIBrightness::Assign(const CImageProcessing& ip)
{
	CIBrightness* pIP = (CIBrightness*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_dBrightness = pIP->m_dBrightness;
}
void CIBrightness::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_dBrightness = msg.m_dBrightness;
}