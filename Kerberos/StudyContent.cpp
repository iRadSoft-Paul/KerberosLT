#include "stdafx.h"
#include "StudyContent.h"
#include "definition.h"


CStudyContent::CStudyContent()
{
	m_nStudyKey = -1; m_nSeriesCount = 0; m_nImageCount = 0;
	m_nStudyLevel = 0;
	m_nOrderKey = -1;
	m_nMergeKey = -1;
	m_nMemoKey = -1;
	m_nAssignedUserKey = -1;
	m_nReferDoctorKey = -1;
	m_nConsultDoctorKey = -1;
	m_nAttendDoctorKey = -1;
	m_nPriority = 1;
	m_nProgCur = 0;
	m_nProgTotal = 0;
}


CStudyContent::~CStudyContent()
{
}

CStudyContent& CStudyContent::operator = (const CStudyContent& sc)
{
	if (this == &sc) return *this;

	m_nStudyKey = sc.m_nStudyKey;
	m_strPatientID = sc.m_strPatientID;
	m_strPatientName = sc.m_strPatientName;
	m_strPatientBirthDate = sc.m_strPatientBirthDate;
	m_strPatientSex = sc.m_strPatientSex;
	m_strPatientAge = sc.m_strPatientAge;
	m_strModality = sc.m_strModality;
	m_strStudyDttm = sc.m_strStudyDttm;
	m_strStudyDesc = sc.m_strStudyDesc;
	m_strAccessNo = sc.m_strAccessNo;
	m_strBodyPart = sc.m_strBodyPart;
	m_strAETitle = sc.m_strAETitle;
	m_strInstitution = sc.m_strInstitution;
	m_strInstitutionAddress = sc.m_strInstitutionAddress;
	m_strStudyInstanceUID = sc.m_strStudyInstanceUID;
	m_nSeriesCount = sc.m_nSeriesCount;
	m_nImageCount = sc.m_nImageCount;
	m_strStudyLevel = sc.m_strStudyLevel;
	m_nStudyLevel = sc.m_nStudyLevel;

	//new
	m_nOrderKey = sc.m_nOrderKey;
	m_nMergeKey = sc.m_nMergeKey;
	m_nMemoKey = sc.m_nMemoKey;
	m_strUpdateDttm = sc.m_strUpdateDttm;
	m_nAssignedUserKey = sc.m_nAssignedUserKey;
	m_nReferDoctorKey = sc.m_nReferDoctorKey;
	m_nConsultDoctorKey = sc.m_nConsultDoctorKey;
	m_nAttendDoctorKey = sc.m_nAttendDoctorKey;
	m_nPriority = sc.m_nPriority;
	m_strRegistrationNo = sc.m_strRegistrationNo;
	m_strRequestDepartment = sc.m_strRequestDepartment;

	m_strAssignedUserName = sc.m_strAssignedUserName;
	m_strReferDoctorName = sc.m_strReferDoctorName;
	m_strConsultDoctorName = sc.m_strConsultDoctorName;
	m_strAttendDoctorName = sc.m_strAttendDoctorName;

	m_strAssignedUserID = sc.m_strAssignedUserID;
	m_strReferDoctorID = sc.m_strReferDoctorID;
	m_strConsultDoctorID = sc.m_strConsultDoctorID;
	m_strAttendDoctorID = sc.m_strAttendDoctorID;

	m_strSpecialty = sc.m_strSpecialty;
	m_strSpecialNeeds = sc.m_strSpecialNeeds;
	m_strComments = sc.m_strComments;
	m_strReserved1 = sc.m_strReserved1;
	m_strReserved2 = sc.m_strReserved2;
	m_strReserved3 = sc.m_strReserved3;

	m_nProgCur = sc.m_nProgCur;
	m_nProgTotal = sc.m_nProgTotal;

	m_strProcedureCode = sc.m_strProcedureCode;
	m_strDestination = sc.m_strDestination;
	m_strScheduledStation = sc.m_strScheduledStation;

	return *this;
}
void CStudyContent::Clean()
{

}

CString CStudyContent::GetStudyContent(int nID)
{
	CString strReturn;
	switch (nID)
	{
	case STUDY_KEY:
		TCHAR studyKey[32];  ZeroMemory(studyKey, 32);
		_itow(m_nStudyKey, studyKey, 10);
		strReturn = studyKey;
		break;
	case PATIENT_ID:
		strReturn = m_strPatientID;
		break;
	case PATIENT_NAME:
		strReturn = m_strPatientName;
		break;
	case PATIENT_SEX:
		strReturn = m_strPatientSex;
		break;
	case PATIENT_BIRTHDATE:
		strReturn = m_strPatientBirthDate;
		break;
	case PATIENT_AGE:
		strReturn = m_strPatientAge;
		break;
	case STUDY_DATETIME:
		strReturn = m_strStudyDttm;
		break;
	case ACCESSION_NO:
		strReturn = m_strAccessNo;
		break;
	case MODALITY:
		strReturn = m_strModality;
		break;
	case STUDY_DESCRIPTION:
		strReturn = m_strStudyDesc;
		break;
	case STUDY_INSTANCE_UID:
		strReturn = m_strStudyInstanceUID;
		break;
	case BODY_PART:
		strReturn = m_strBodyPart;
		break;
	case INSTITUTION_NAME:
		strReturn = m_strInstitution;
		break;
	case STUDY_SERIES_COUNT:
		TCHAR seriesCount[32];  ZeroMemory(seriesCount, 32);
		_itow(m_nSeriesCount, seriesCount, 10);
		strReturn = seriesCount;
		break;
	case STUDY_IMAGE_COUNT:
		TCHAR imageCount[32];  ZeroMemory(imageCount, 32);
		_itow(m_nImageCount, imageCount, 10);
		strReturn = imageCount;
		break;
	case STUDY_LEVEL:
		strReturn = m_strStudyLevel;
		break;
	case ORDER_KEY:
		TCHAR orderKey[32];  ZeroMemory(orderKey, 32);
		_itow(m_nOrderKey, orderKey, 10);
		strReturn = orderKey;
		break;
	case MERGE_KEY:
		TCHAR mergeKey[32];  ZeroMemory(mergeKey, 32);
		_itow(m_nMergeKey, mergeKey, 10);
		strReturn = mergeKey;
		break;
	case UPDATE_DTTM:
		strReturn = m_strUpdateDttm;
		break;
	case REGISTRATION_NO:
		strReturn = m_strRegistrationNo;
		break;
	case ASSIGNED_USER:
		strReturn = m_strAssignedUserName;
		break;
	case PRIORITY:
		if (m_nPriority == 0) strReturn = L"LOW";
		else if (m_nPriority == 1) strReturn = L"NORMAL";
		else strReturn = L"HIGH";
		break;
	case MEMO:
		TCHAR memoKey[32];  ZeroMemory(memoKey, 32);
		_itow(m_nMemoKey, memoKey, 10);
		strReturn = memoKey;
		break;
	case REQUEST_DEPARTMENT:
		strReturn = m_strRequestDepartment;
		break;
	case REFER_DOCTOR:
		strReturn = m_strReferDoctorName;
		break;
	case CONSULT_DOCTOR:
		strReturn = m_strConsultDoctorName;
		break;
	case ATTEND_DOCTOR:
		strReturn = m_strAttendDoctorName;
		break;
	case SPECIALTY:
		strReturn = m_strSpecialty;
		break;
	case SPECIAL_NEEDS:
		strReturn = m_strSpecialNeeds;
		break;
	case COMMENTS:
		strReturn = m_strComments;
		break;
	case RESERVED1:
		strReturn = m_strReserved1;
		break;
	case RESERVED2:
		strReturn = m_strReserved2;
		break;
	case RESERVED3:
		strReturn = m_strReserved3;
		break;
	case PROC_CODE:
		strReturn = m_strProcedureCode;
		break;
	case DESTINATION:
		strReturn = m_strDestination;
		break;
	case SCHEDULED_STATION:
		strReturn = m_strScheduledStation;
		break;
	default:
		break;
	}
	return strReturn;
}

BOOL CStudyContent::TransStudyLevel()
{
	if (m_nStudyLevel > 0)
	{
		switch (m_nStudyLevel)
		{
		case STS_MWL:
			m_strStudyLevel = _T("Order");
		case STS_EXAM:
			m_strStudyLevel = _T("Exam");
			break;
		case STS_SENT:
			m_strStudyLevel = _T("Sent");
			break;
		case STS_SENT_FAIL:
			m_strStudyLevel = _T("Fail toSent");
			break;
		default:
			return FALSE;
		}
	}
	return TRUE;
}
int CStudyContent::GetStudyLevel()
{
	if (m_nStudyLevel > 0)
	{
		return m_nStudyLevel;
	}
	else
		return -1;
}