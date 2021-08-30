#pragma once
#include <vector>
using namespace std;
#define ST_PATIENT_ID				0
#define ST_PATIENT_NAME				1
#define ST_STUDY_DATE				2
#define ST_PATIENT_BIRTH_DATE		3
#define ST_PATIENT_SEX				4
#define ST_PATIENT_AGE				5
#define ST_MODALITY					6
#define ST_STUDY_DTTM				7
#define ST_STUDY_DESC				8
#define ST_ACCESS_NO				9
#define ST_BODY_PART				10
#define ST_AETITLE					11
#define ST_INSTITUTION				12
#define ST_STUDY_INSTANCE_UID		13
#define ST_STUDY_LEVEL				14
#define ST_REPORT_CREATER			15
#define ST_DICTATOR					16
#define ST_TRANSCRIBER				17
#define ST_APPROVER					18
#define ST_APPROVER2				19
#define ST_MODIFIER					20
#define ST_CREATE_DTTM				21
#define ST_MODIFIED_DTTM			22
#define ST_DICTATE_DTTM				23
#define ST_TRANSCRIBE_DTTM			24
#define ST_APPROVE_DTTM				25
#define ST_APPROVE2_DTTM			26
#define ST_READING					27
#define ST_CONCLUSION				28
class CStudyData
{
public:
	CStudyData();
	~CStudyData();
	CStudyData& operator=(const CStudyData& sd);
// Attribute
	int m_nDataID;
	CString m_strDesc;
	CString m_strValue;
// Operation
};

class CStudy;
class CStudyDataManager
{
public:
	CStudyDataManager();
	~CStudyDataManager();
// Attribute
	CStudy* m_pStudy;
	vector <CStudyData> m_vStudyData;
// Operation
	void Initialize();
	void SetStudy(CStudy* pStudy);
	CString GetStudyData(int nID);
	void Clear();
};
