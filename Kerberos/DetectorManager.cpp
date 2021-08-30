#include "stdafx.h"
#include "DetectorManager.h"


CDetectorManager::CDetectorManager()
{
	m_bLoadSetting = FALSE;
}


CDetectorManager::~CDetectorManager()
{
	Clean();
}

BOOL CDetectorManager::AddDetector(CDetector* pDet)
{
	m_vDetector.push_back(pDet);

	return TRUE;
}

BOOL CDetectorManager::Clean()
{
	if (m_vDetector.size())
	{
		for (int i = 0; i < m_vDetector.size(); i++)
		{
			CDetector* pDet = m_vDetector[i];
			pDet->Clear();
			delete pDet;
		}
		m_vDetector.clear();
	}
	return TRUE;
}

CDetector* CDetectorManager::GetDetector(int nIndex) // nIndex is 0 base
{
	int nCount = m_vDetector.size();
	if (nCount > nIndex)
	{
		CDetector* pDet = m_vDetector[nIndex];
		if (pDet != NULL)
		{
			return pDet;
		}
		else
			return NULL;
	}
	else
		return NULL;
}

int CDetectorManager::GetSize()
{
	int nSize = m_vDetector.size();
	return nSize;
}