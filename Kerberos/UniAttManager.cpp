#include "stdafx.h"
#include "UniAttManager.h"
#include "UniAttribute.h"
#include "definition.h"

CUniAttManager::CUniAttManager()
{
	m_pAttList = NULL;
	m_pAttList = new CObList;
}

CUniAttManager::~CUniAttManager()
{
	POSITION pos = NULL;
	CUniAttribute* pAtt = NULL;
	if (m_pAttList != NULL)
	{
		pos = m_pAttList->GetHeadPosition();
		while (pos != NULL)
		{
			pAtt = (CUniAttribute*)m_pAttList->GetNext(pos);
			if (pAtt != NULL)
			{
				delete pAtt;
				pAtt = NULL;
			}
		}
		m_pAttList->RemoveAll();
		delete m_pAttList;
	}
}

BOOL CUniAttManager::Initialize()
{
	CUniAttribute *pAtt = NULL;

	pAtt = CreateAttribute(STUDY_KEY, _T("Study Key"), _T("study_key"), 0, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_ID, _T("Patient ID"), _T("patient_id"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_NAME, _T("Patient Name"), _T("patient_name"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_AGE, _T("Age"), _T("age"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_SEX, _T("Sex"), _T("sex"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_BIRTHDATE, _T("Birthdate"), _T("patient_birthdate"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PATIENT_SSN, _T("SSN"), _T("ssn"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(OTHER_PATIENT_ID, _T("Other Patient ID"), _T("other_patient_id"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// study
	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_DATETIME, _T("Study Date/Time"), _T("study_dttm"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(ACCESSION_NO, _T("Accession NO"), _T("access_no"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(MODALITY, _T("Modality"), _T("modality"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(BODY_PART, _T("Body Part"), _T("bodypart"), 80, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_DESCRIPTION, _T("Study Desc"), _T("study_desc"), 200, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_INSTANCE_UID, _T("Study Instance UID"), _T("study_instance_uid"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_ID, _T("Study ID"), _T("study_id"), 50, FALSE); // not yet implemented in DB.
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_COMMENTS, _T("Study Comments"), _T("study_comments"), 50, FALSE); // not yet implemented in DB.
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(INSTITUTION_NAME, _T("Institution"), _T("institution"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_SERIES_COUNT, _T("Series Count"), _T("series_count"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_IMAGE_COUNT, _T("Image Count"), _T("image_count"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Series
	pAtt = NULL;
	pAtt = CreateAttribute(SERIES_INSTANCE_UID, _T("Series Instance UId"), _T("series_instance_uid"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SERIES_NO, _T("Series NO"), _T("series_no"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SERIES_DATE_TIME, _T("Series Date/Time"), _T("series_dttm"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SERIES_DESCRIPTION, _T("Series Description"), _T("series_desc"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SERIES_IMAGE_COUNT, _T("Image Count"), _T("image_count"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Image
	pAtt = NULL;
	pAtt = CreateAttribute(SOP_INSTANCE_UID, _T("SOP Instance UID"), _T("sop_instance_uid"), 100, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Report Reading
//	pAtt = NULL;
//	pAtt = CreateAttribute(REPORT_READING, _T("Reading"), _T("reading"), 50, FALSE);
//	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Report Conclusion
//	pAtt = NULL;
//	pAtt = CreateAttribute(REPORT_CONCLUSION, _T("Conclusion"), _T("conclusion"), 50, FALSE);
//	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Report Conclusion
	pAtt = NULL;
	pAtt = CreateAttribute(STUDY_LEVEL, _T("Study Status"), _T("study_level"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	// Additional
	pAtt = NULL;
	pAtt = CreateAttribute(ORDER_KEY, _T("Order Key"), _T("order_key"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(MERGE_KEY, _T("Merge Key"), _T("merge_key"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(UPDATE_DTTM, _T("Update Date/Time"), _T("update_dttm"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(REGISTRATION_NO, _T("Registration No"), _T("registration_no"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(AETITLE, _T("AE TITLE"), _T("aetitle"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(ASSIGNED_USER, _T("Assigned User"), _T("assigned_user"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(PRIORITY, _T("Priority"), _T("priority"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(MEMO, _T("Memo"), _T("memo_key"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(REQUEST_DEPARTMENT, _T("Department"), _T("request_department"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(REFER_DOCTOR, _T("Refer Doctor"), _T("refer_doctor_name"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(CONSULT_DOCTOR, _T("Consult Doctor"), _T("consult_doctor_name"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(ATTEND_DOCTOR, _T("Attend Doctor"), _T("attend_doctor_name"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SPECIALTY, _T("Specialty"), _T("specialty"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SPECIAL_NEEDS, _T("Special Needs"), _T("special_needs"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(COMMENTS, _T("Comments"), _T("comments"), 30, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(RESERVED1, _T("Reserved1"), _T("reserved1"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(RESERVED2, _T("Reserved2"), _T("reserved2"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(RESERVED3, _T("Reserved3"), _T("reserved3"), 50, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(DESTINATION, _T("Destination"), _T("destination"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);


	pAtt = NULL;
	pAtt = CreateAttribute(SCHEDULED_STATION, _T("Station"), _T("station"), 70, FALSE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);
	/*
	pAtt = NULL;
	pAtt = CreateAttribute(INSTANCE_NO, _T("Instance NO"), _T("image_no"), TRUE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(CONTENT_DATE_TIME, _T(""), _T(""), TRUE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);

	pAtt = NULL;
	pAtt = CreateAttribute(SOP_CLASS_UID, _T(""), _T(""), TRUE);
	if (pAtt != NULL) m_pAttList->AddTail((CObject*)pAtt);
	*/
	return TRUE;
}

CUniAttribute* CUniAttManager::CreateAttribute(int nID, CString strName, CString strDBColumn, int nHeaderColumnWidth, BOOL bUse)
{
	CUniAttribute* pAtt = NULL;
	pAtt = new CUniAttribute;
	pAtt->SetBasicAtt(nID, strName, strDBColumn, nHeaderColumnWidth, bUse);
	return pAtt;
}

BOOL CUniAttManager::SetAttributeUse(int nID, BOOL bUse)
{
	POSITION pos = NULL;
	CUniAttribute* pAtt = NULL;
	pos = m_pAttList->GetHeadPosition();
	while (pos != NULL)
	{
		pAtt = (CUniAttribute*)m_pAttList->GetNext(pos);
		if (pAtt->m_nID == nID)
		{
			pAtt->m_bUse = bUse;
			return TRUE;
		}
	}
	return FALSE;
}

CUniAttribute* CUniAttManager::GetAttribute(int nID)
{
	POSITION pos = NULL;
	CUniAttribute* pAtt = NULL;
	pos = m_pAttList->GetHeadPosition();
	while (pos != NULL)
	{
		pAtt = (CUniAttribute*)m_pAttList->GetNext(pos);
		if (pAtt->m_nID == nID)
		{
			return pAtt;
		}
	}
	return NULL;
}

CUniAttribute* CUniAttManager::GetAttribute(CString strName)
{
	POSITION pos = NULL;
	CUniAttribute* pAtt = NULL;
	pos = m_pAttList->GetHeadPosition();
	while (pos != NULL)
	{
		pAtt = (CUniAttribute*)m_pAttList->GetNext(pos);
		if (pAtt->m_strName == strName)
		{
			return pAtt;
		}
	}
	return NULL;
}
int CUniAttManager::GetSize()
{
	int nSize = m_pAttList->GetCount();
	return nSize;
}