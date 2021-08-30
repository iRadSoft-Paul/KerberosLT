// Patient.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "Patient.h"
#include "Study.h"
#include "StudyManager.h"

// CPatient

CPatient::CPatient()
{
	m_pStudyManager = NULL;
	m_pStudyManager = new CStudyManager;
	m_pStudyManager->Initialize();
	m_bDummy = FALSE;
}

CPatient::~CPatient()
{
	// StudyManager only keep the pointer of studies
	if (m_pStudyManager != NULL)
	{
		m_pStudyManager->Clean();
		delete m_pStudyManager;
		m_pStudyManager = NULL;
	}
}


// CPatient 멤버 함수

CPatient& CPatient::operator = (const CPatient& pat)
{
	if (this == &pat) return *this;

	m_strPatientID = pat.m_strPatientID;
	m_strPatientName = pat.m_strPatientName;
	m_strBirthdate = pat.m_strBirthdate;
	m_strAge = pat.m_strAge;
	m_strSex = pat.m_strSex;
	m_bDummy = pat.m_bDummy;

	if (pat.m_pStudyManager != NULL)
	{
		if (pat.m_pStudyManager->m_pStudyList != NULL)
		{
			POSITION pos = pat.m_pStudyManager->m_pStudyList->GetHeadPosition();
			while (pos)
			{
				CObject* ob = pat.m_pStudyManager->m_pStudyList->GetNext(pos);
				m_pStudyManager->m_pStudyList->AddTail(ob);
			}
		}
	}
	return *this;
}

void CPatient::Clean()
{
	if (m_pStudyManager != NULL)
	{
		m_pStudyManager->Clean();
		delete m_pStudyManager;
		m_pStudyManager = NULL;
	}
}

void CPatient::AddStudy(CStudy* pStudy)
{
	if (m_pStudyManager != NULL)
	{
		m_pStudyManager->AddStudy(pStudy);
	}
}

CStudy* CPatient::GetStudy(__int64 nStudyKey)
{
	CStudy* pStudy = NULL;
	if (m_pStudyManager != NULL)
	{
		pStudy = m_pStudyManager->GetStudy(nStudyKey);
	}
	return pStudy;
}

CStudy* CPatient::GetStudy(int nIndex)
{
	CStudy* pStudy = NULL;
	if (m_pStudyManager != NULL)
	{
		pStudy = m_pStudyManager->GetStudy(nIndex);
	}
	return pStudy;
}


CPatientManager::CPatientManager()
{
	m_pPatientList = NULL;
	m_pPatientList = new CObList;
}

CPatientManager::~CPatientManager()
{
	if(m_pPatientList != NULL)
	{
		DeleteAllPatient();
		delete m_pPatientList;
		m_pPatientList = NULL;
	}
}

void CPatientManager::Clean()
{
	if (m_pPatientList != NULL)
	{
		DeleteAllPatient();
		delete m_pPatientList;
		m_pPatientList = NULL;
	}
}

int		CPatientManager::GetSize()
{
	int nSize = 0;
	if (m_pPatientList != NULL)
	{
		nSize = m_pPatientList->GetCount();
	}
	return nSize;
}

CPatient* CPatientManager::GetPatient(int nIndex)
{
	POSITION pos = NULL;
	CPatient* pPatient = NULL;
	int nPatientIndex = 0;
	if (m_pPatientList != NULL)
	{
		pos = m_pPatientList->GetHeadPosition();
		while (pos != NULL)
		{
			pPatient = (CPatient*)m_pPatientList->GetNext(pos);
			if (nIndex == nPatientIndex++)
			{
				return pPatient;
			}
		}
	}
	return NULL;
}

CPatient* CPatientManager::GetPatient(CString strPID)
{
	POSITION pos = NULL;
	CPatient* pPatient = NULL;
	if (m_pPatientList != NULL)
	{
		pos = m_pPatientList->GetHeadPosition();
		while (pos != NULL)
		{
			pPatient = (CPatient*)m_pPatientList->GetNext(pos);
			if (pPatient != NULL)
			{
				if (strPID == pPatient->m_strPatientID)
				{
					return pPatient;
				}
			}
		}
	}
	return NULL;
}

BOOL CPatientManager::AddPatient(CPatient* pPatient)
{
	if (m_pPatientList != NULL && pPatient != NULL)
	{
		CPatient* pPatExist = GetPatient(pPatient->m_strPatientID);
		if (pPatExist == NULL)
		{
			m_pPatientList->AddTail((CObject*)pPatient);
			return TRUE;
		}
		else
			return FALSE;
	}
	else
		return FALSE;
}

CPatient* CPatientManager::DeletePatient(int nIndex) // return val is the pointer haven't finished loading image. need to be closed.
{
	POSITION pos = NULL, old_pos = NULL;
	CPatient* pPatient = NULL;
	int nPatientIndex = 0;
	if (m_pPatientList != NULL)
	{
		pos = m_pPatientList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pPatient = (CPatient*)m_pPatientList->GetNext(pos);
			if (pPatient != NULL)
			{
				if (nIndex == nPatientIndex++)
				{
					//if (pPatient->CheckLoadComplete() == TRUE)
					//{
						pPatient->Clean();
						delete pPatient;
						m_pPatientList->RemoveAt(old_pos);
						return NULL;
					//}
					//else
					//{
					//	// 1. Move the pointer
					//	// 2. Remove the item on the list
					//	m_pPatientList->RemoveAt(old_pos);
					//	return pPatient;
					//}
				}
			}
		}
	}
}

CPatient* CPatientManager::DeletePatient(CString strPID)
{
	POSITION pos = NULL, old_pos = NULL;
	CPatient* pPatient = NULL;
	if (m_pPatientList != NULL)
	{
		pos = m_pPatientList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pPatient = (CPatient*)m_pPatientList->GetNext(pos);
			if (pPatient != NULL)
			{
				if (strPID == pPatient->m_strPatientID)
				{
					//if (pStudy->CheckLoadComplete() == TRUE)
					//{
						pPatient->Clean();
						delete pPatient;
						pPatient = NULL;
						m_pPatientList->RemoveAt(old_pos);
						return NULL;
					//}
					//else
					//{
					//	// Remove the item on the list
					//	m_pStudyList->RemoveAt(old_pos);
					//	return pStudy;
					//}

				}
			}
		}
	}
}

BOOL CPatientManager::DeleteAllPatient()
{
	POSITION pos = NULL, old_pos = NULL;
	CPatient* pPatient = NULL;
	if (m_pPatientList != NULL)
	{
		pos = m_pPatientList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pPatient = (CPatient*)m_pPatientList->GetNext(pos);
			if (pPatient != NULL)
			{
				//if (pPatient->CheckLoadComplete() == TRUE)
				//{
					pPatient->Clean();
					delete pPatient;
					pPatient = NULL;
					m_pPatientList->RemoveAt(old_pos);
				//}
			}
		}
	}
	if (m_pPatientList->GetCount() == 0)
		m_pPatientList->RemoveAll();
	
	return TRUE;
}