#pragma once
class CStudyContent
{
public:
	CStudyContent();
	~CStudyContent();

public:
	__int64 m_nStudyKey;
	CString m_strPatientID;
	CString m_strPatientName;
	CString m_strPatientBirthDate;
	CString m_strPatientSex;
	CString m_strPatientAge;
	CString m_strModality;
	CString m_strStudyDttm;
	CString m_strStudyDesc;
	CString m_strAccessNo;
	CString m_strBodyPart;
	CString m_strAETitle;
	CString m_strInstitution;
	CString m_strInstitutionAddress;
	CString m_strStudyInstanceUID;
	CString m_strStudyLevel;

	int m_nSeriesCount;
	int m_nImageCount;
	int m_nStudyLevel;
	int m_nProgCur;
	int m_nProgTotal;
	// new information
	__int64 m_nOrderKey;
	__int64 m_nMergeKey;
	__int64 m_nMemoKey;
	__int64 m_nAssignedUserKey;
	__int64 m_nReferDoctorKey;
	__int64 m_nConsultDoctorKey;
	__int64 m_nAttendDoctorKey;
	int		m_nPriority;
	CString m_strUpdateDttm;
	CString m_strRegistrationNo;
	CString m_strRequestDepartment;
	CString m_strAssignedUserName;
	CString m_strReferDoctorName;
	CString m_strConsultDoctorName;
	CString m_strAttendDoctorName;
	CString m_strAssignedUserID;
	CString m_strReferDoctorID;
	CString m_strConsultDoctorID;
	CString m_strAttendDoctorID;
	CString m_strSpecialty;
	CString m_strSpecialNeeds;
	CString m_strComments;
	CString m_strReserved1;
	CString m_strReserved2;
	CString m_strReserved3;

	CString m_strProcedureCode;
	CString m_strDestination;

	CString m_strScheduledStation;

	CString GetStudyContent(int nID);
	CStudyContent& operator=(const CStudyContent& sc);
	void Clean();
	BOOL TransStudyLevel();
	int GetStudyLevel();
};

