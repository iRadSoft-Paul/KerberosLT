// StudyManager.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "StudyManager.h"

#include "Study.h"

// CStudyManager

CStudyManager::CStudyManager()
{
	m_pStudyList = NULL;

}

CStudyManager::~CStudyManager()
{

}

// CStudyManager member functions
BOOL CStudyManager::Initialize()
{
	m_pStudyList = new CObList;

	return TRUE;
}

void CStudyManager::Clean()
{
	if (m_pStudyList != NULL)
	{
		DeleteAllStudy();
		delete m_pStudyList;
		m_pStudyList = NULL;
	}
}

int	CStudyManager::GetSize()
{
	if (m_pStudyList != NULL)
	{
		return m_pStudyList->GetCount();
	}
	return 0;
}

CStudy* CStudyManager::GetStudy(int nIndex)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	int nStudyIndex = 0;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (nIndex == nStudyIndex++)
			{
				return pStudy;
			}
		}
	}
	return NULL;
}

CStudy* CStudyManager::GetStudy(__int64 nStudyKey)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nStudyKey == pStudy->GetStudyKey())
				{
					return pStudy;
				}
			}
		}
	}
	return NULL;
}

CStudy* CStudyManager::GetStudy(CString strStudyInstanceUID)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (strStudyInstanceUID == pStudy->GetStudyInstanceUID())
				{
					return pStudy;
				}
			}
		}
	}
	return NULL;
}

BOOL CStudyManager::AddStudy(CStudy* pStudy)
{
	if (m_pStudyList != NULL && pStudy != NULL)
	{
		m_pStudyList->AddTail((CObject*)pStudy);
		return TRUE;
	}
	else
		return FALSE;
}

CStudy* CStudyManager::DeleteStudy(int nIndex)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	int nStudyIndex = 0;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nIndex == nStudyIndex++)
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						m_pStudyList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// 1. Move the pointer
						// 2. Remove the item on the list
						m_pStudyList->RemoveAt(old_pos);
						return pStudy;
					}
				}
			}
		}
	}
	return NULL;
}

CStudy* CStudyManager::DeleteStudy(__int64 nStudyKey)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nStudyKey == pStudy->GetStudyKey())
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						pStudy = NULL;
						m_pStudyList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// Remove the item on the list
						m_pStudyList->RemoveAt(old_pos);
						return pStudy;
					}

				}
			}
		}
	}
	return NULL;
}

CStudy* CStudyManager::DeleteStudy(CString strStudyInstanceUID)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (strStudyInstanceUID == pStudy->GetStudyInstanceUID())
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						pStudy = NULL;
						m_pStudyList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// Remove the item on the list
						m_pStudyList->RemoveAt(old_pos);
						return pStudy;
					}
				}
			}
		}
	}
	return NULL;
}

BOOL CStudyManager::DeleteAllStudy()
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pStudyList != NULL)
	{
		pos = m_pStudyList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pStudyList->GetNext(pos);
			if (pStudy != NULL)
			{
				//if (pStudy->CheckLoadComplete() == TRUE)
				{
					pStudy->Clean();
					delete pStudy;
					pStudy = NULL;
					m_pStudyList->RemoveAt(old_pos);
				}
			}
		}
	}
	if (m_pStudyList != NULL)
	{
		if (m_pStudyList->GetCount() == 0)
			m_pStudyList->RemoveAll();
	}
	return TRUE;
}