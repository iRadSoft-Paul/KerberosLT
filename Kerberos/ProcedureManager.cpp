#include "stdafx.h"
#include "ProcedureManager.h"


CProcedureManager::CProcedureManager()
{

}

CProcedureManager::~CProcedureManager()
{
	Clean();
}

void CProcedureManager::Initialize()
{
	
}

void CProcedureManager::Clean()
{
	int nSize = m_vProc.size();
	for (int i = 0; i < nSize; i++)
	{
		CProcedure* pProc = m_vProc[i];
		if (pProc != NULL)
		{
			pProc->Clean();
			delete pProc;
			pProc = NULL;
		}
	}
	m_vProc.clear();
}

void CProcedureManager::AddProc(CProcedure* pProc)
{
	if (pProc != NULL)
	{
		m_vProc.push_back(pProc);
	}
}

CProcedure* CProcedureManager::GetProc(int nIndex)
{
	int nSize = m_vProc.size();
	for (int i = 0; i < nSize; i++)
	{
		CProcedure* pProc = m_vProc[i];
		if (pProc != NULL)
		{
			if (i == nIndex)
			{
				return pProc;
			}
		}
	}
	return NULL;
}

CProcedure* CProcedureManager::GetProc(CString strProcName)
{
	int nSize = m_vProc.size();
	for (int i = 0; i < nSize; i++)
	{
		CProcedure* pProc = m_vProc[i];
		if (pProc != NULL)
		{
			if (pProc->m_strProcName == strProcName)
			{
				return pProc;
			}
		}
	}
	for (int i = 0; i < nSize; i++)
	{
		CProcedure* pProc = m_vProc[i];
		if (pProc != NULL)
		{
			if (pProc->m_strProcName == L"Default")
			{
				return pProc;
			}
		}
	}
	return NULL;
}