#include "stdafx.h"
#include "OrderManager.h"

#include "Study.h"


// COrderManager

COrderManager::COrderManager()
{
	m_pOrderList = NULL;
}

COrderManager::~COrderManager()
{

}

// COrderManager member functions
BOOL COrderManager::Initialize()
{
	m_pOrderList = new CObList;

	return TRUE;
}

void COrderManager::Clean()
{
	if (m_pOrderList != NULL)
	{
		DeleteAllOrder();
		delete m_pOrderList;
		m_pOrderList = NULL;
	}
}

int	COrderManager::GetSize()
{
	if (m_pOrderList != NULL)
	{
		return m_pOrderList->GetCount();
	}
	return 0;
}

CStudy* COrderManager::GetOrder(int nIndex)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	int nStudyIndex = 0;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (nIndex == nStudyIndex++)
			{
				return pStudy;
			}
		}
	}
	return NULL;
}

CStudy* COrderManager::GetOrder(__int64 nOrderKey)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nOrderKey == pStudy->m_StudyContent.m_nOrderKey)
				{
					return pStudy;
				}
			}
		}
	}
	return NULL;
}

CStudy* COrderManager::GetOrder(CString strStudyInstanceUID)
{
	POSITION pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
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

BOOL COrderManager::AddOrder(CStudy* pOrder)
{
	if (m_pOrderList != NULL && pOrder != NULL)
	{
		m_pOrderList->AddTail((CObject*)pOrder);
		return TRUE;
	}
	else
		return FALSE;
}

CStudy* COrderManager::DeleteOrder(int nIndex)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	int nStudyIndex = 0;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nIndex == nStudyIndex++)
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						m_pOrderList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// 1. Move the pointer
						// 2. Remove the item on the list
						m_pOrderList->RemoveAt(old_pos);
						return pStudy;
					}
				}
			}
		}
	}
	return NULL;
}

CStudy* COrderManager::DeleteOrder(__int64 nStudyKey)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (nStudyKey == pStudy->m_StudyContent.m_nOrderKey)
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						pStudy = NULL;
						m_pOrderList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// Remove the item on the list
						m_pOrderList->RemoveAt(old_pos);
						return pStudy;
					}

				}
			}
		}
	}
	return NULL;
}

CStudy* COrderManager::DeleteOrder(CString strStudyInstanceUID)
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (strStudyInstanceUID == pStudy->GetStudyInstanceUID())
				{
					if (pStudy->CheckLoadComplete() == TRUE)
					{
						pStudy->Clean();
						delete pStudy;
						pStudy = NULL;
						m_pOrderList->RemoveAt(old_pos);
						return NULL;
					}
					else
					{
						// Remove the item on the list
						m_pOrderList->RemoveAt(old_pos);
						return pStudy;
					}
				}
			}
		}
	}
	return NULL;
}

BOOL COrderManager::DeleteAllOrder()
{
	POSITION pos = NULL, old_pos = NULL;
	CStudy* pStudy = NULL;
	if (m_pOrderList != NULL)
	{
		pos = m_pOrderList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pStudy = (CStudy*)m_pOrderList->GetNext(pos);
			if (pStudy != NULL)
			{
				if (pStudy->CheckLoadComplete() == TRUE)
				{
					pStudy->Clean();
					delete pStudy;
					pStudy = NULL;
					m_pOrderList->RemoveAt(old_pos);
				}
			}
		}
	}
	if (m_pOrderList->GetCount() == 0)
		m_pOrderList->RemoveAll();

	return TRUE;
}