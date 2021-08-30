#include "stdafx.h"
#include "StudyQueueSend.h"

extern CRITICAL_SECTION g_CritSendQueue;

CStudyQueueObject::CStudyQueueObject()
{
	m_nTry = 0;
}

CStudyQueueObject::~CStudyQueueObject()
{
	m_Study.Clean();
}

CStudyQueueObject& CStudyQueueObject::operator=(CStudyQueueObject& ob)
{
	if (this == &ob) return *this;

	m_Study		= ob.m_Study;
	m_strAET	= ob.m_strAET;
	m_strIPAddr	= ob.m_strIPAddr;
	m_strPortNo	= ob.m_strPortNo;
	m_nTry		= ob.m_nTry;

	return *this;
}

CStudyQueueSend::CStudyQueueSend()
{
	m_nTryLimit = 3;
}

CStudyQueueSend::~CStudyQueueSend()
{
	
	int nSize = m_vStudyQueue.size();
	for (int i = 0; i < nSize; i++)
	{
		CStudyQueueObject* sq = m_vStudyQueue[i];
		delete sq;
		sq = NULL;
	}
	m_vStudyQueue.clear();
}

int CStudyQueueSend::GetCount()
{
	return m_vStudyQueue.size();
}

CStudyQueueObject* CStudyQueueSend::GetStudyObject(int nIndex)
{
	int nSize = m_vStudyQueue.size();
	if (nIndex < nSize)
		return m_vStudyQueue.at(nIndex);
	else
		return NULL;
}

BOOL CStudyQueueSend::AddStudyObject(CStudy* pStudy, CString strAET, CString strIPAddr, CString strPort)
{
	if (pStudy != NULL && strAET.GetLength() > 0 && strIPAddr.GetLength() > 0 && strPort.GetLength() > 0)
	{
		try
		{
			EnterCriticalSection(&g_CritSendQueue);

			CStudyQueueObject* sq = new CStudyQueueObject;

			sq->m_Study = (*pStudy);
			sq->m_strAET = strAET;
			sq->m_strIPAddr = strIPAddr;
			sq->m_strPortNo = strPort;

			m_vStudyQueue.push_back(sq);

			CString strLog;
			strLog.Format(L"StudyObject(%s) is added. AET(%s), IP(%s), Port(%s)\n", pStudy->m_StudyContent.m_strStudyInstanceUID, strAET, strIPAddr, strPort);
			UniTrace(strLog);

			LeaveCriticalSection(&g_CritSendQueue);
			return TRUE;
		}
		catch (...)
		{
			LeaveCriticalSection(&g_CritSendQueue);
			return FALSE;
		}
	}
	else
	{
		return FALSE;
	}
}

int CStudyQueueSend::RemoveOverTry()
{
	try
	{
		EnterCriticalSection(&g_CritSendQueue);

		int nSize = m_vStudyQueue.size(), nCountDel = 0;;
		//for (int i = 0; i < nSize; i++)
		for (int i = nSize - 1; i >= 0; i--) // reverse access becasue of erase make crash.
		{
			if (m_vStudyQueue[i]->m_nTry > m_nTryLimit)
			{
				CString strLog;
				strLog.Format(L"StudyObject(%s) is removed because it's try count is over limit(%d).\n", m_vStudyQueue[i]->m_Study.m_StudyContent.m_strStudyInstanceUID, m_nTryLimit);
				UniTrace(strLog);

				CStudyQueueObject* sq = m_vStudyQueue[i];
				delete sq;
				sq = NULL;

				m_vStudyQueue.erase(m_vStudyQueue.begin() + i);
				nCountDel++;
			}
		}
		LeaveCriticalSection(&g_CritSendQueue);
		return nCountDel;
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSendQueue);
		return -1;
	}
}

BOOL CStudyQueueSend::RemoveStudyObject(CString strStudyInstanceUID)
{
	try
	{
		EnterCriticalSection(&g_CritSendQueue);

		int nSize = m_vStudyQueue.size(), nCountDel = 0;
		for (int i = 0; i < nSize; i++)
		{
			if (m_vStudyQueue[i]->m_Study.m_StudyContent.m_strStudyInstanceUID == strStudyInstanceUID)
			{
				CString strLog;
				strLog.Format(L"StudyObject(%s) is removed.\n", strStudyInstanceUID);
				UniTrace(strLog);

				CStudyQueueObject* sq = m_vStudyQueue[i];
				delete sq;
				sq = NULL;

				m_vStudyQueue.erase(m_vStudyQueue.begin() + i);
				LeaveCriticalSection(&g_CritSendQueue);
				return TRUE;
			}
		}
		LeaveCriticalSection(&g_CritSendQueue);
		return FALSE;
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSendQueue);
		return FALSE;
	}

}

BOOL CStudyQueueSend::RemoveStudyObject(__int64 nStudyKey)
{
	try
	{
		EnterCriticalSection(&g_CritSendQueue);

		int nSize = m_vStudyQueue.size(), nCountDel = 0;
		for (int i = 0; i < nSize; i++)
		{
			if (m_vStudyQueue[i]->m_Study.m_StudyContent.m_nStudyKey == nStudyKey)
			{
				CString strLog;
				strLog.Format(L"StudyObject(%s) is removed.\n", m_vStudyQueue[i]->m_Study.m_StudyContent.m_strStudyInstanceUID);
				UniTrace(strLog);

				CStudyQueueObject* sq = m_vStudyQueue[i];
				delete sq;
				sq = NULL;

				m_vStudyQueue.erase(m_vStudyQueue.begin() + i);
				LeaveCriticalSection(&g_CritSendQueue);
				return TRUE;
			}
		}
		LeaveCriticalSection(&g_CritSendQueue);
		return FALSE;
	}
	catch (...)
	{
		LeaveCriticalSection(&g_CritSendQueue);
		return FALSE;
	}
}