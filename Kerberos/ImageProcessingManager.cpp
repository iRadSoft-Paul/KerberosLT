#include "stdafx.h"
#include "ImageProcessingManager.h"


CImageProcessingManager::CImageProcessingManager()
{
}


CImageProcessingManager::~CImageProcessingManager()
{
	Clean();
}

void CImageProcessingManager::AddIP(CImageProcessing* pIP)
{
	if (pIP != NULL)
	{
		m_vIP.push_back(pIP);
	}
}

CImageProcessing* CImageProcessingManager::GetIPbyIndex(int nIndex)
{
	int nSize = m_vIP.size();
	for (int i = 0; i < nSize; i++)
	{
		CImageProcessing* pIP = NULL;
		pIP = m_vIP[i];
		if (pIP != NULL)
		{
			if (i == nIndex)
				return pIP;
		}
	}
	return NULL;
}

CImageProcessing* CImageProcessingManager::GetIPbyType(int nType)
{
	int nSize = m_vIP.size();
	for (int i = 0; i < nSize; i++)
	{
		CImageProcessing* pIP = NULL;
		pIP = m_vIP[i];
		if (pIP != NULL)
		{
			if (pIP->m_nType == nType)
				return pIP;
		}
	}
	return NULL;
}

void CImageProcessingManager::Clean()
{
	int nSize = m_vIP.size();
	for (int i = 0; i < nSize; i++)
	{
		CImageProcessing* pIP = NULL;
		pIP = m_vIP[i];
		if (pIP != NULL)
		{
			pIP->Clean();
			delete pIP;
			pIP = NULL;
		}
	}
	m_vIP.clear();
}

void CImageProcessingManager::SetImageProc(CImageProcessing* pIP)
{
	if (pIP != NULL)
	{
		int nType = pIP->GetIPType();
		int nSize = m_vIP.size();
		for (int i = 0; i < nSize; i++)
		{
			if (nType == m_vIP[i]->GetIPType())
			{
				m_vIP[i]->Assign(*pIP);
				//*(m_vIP[i]) = *pIP;
				break;
			}
		}
	}
}