#pragma once

// CPatient 명령 대상입니다.
class CStudy;
class CStudyManager;
class CPatient : public CObject
{
public:
	CPatient();
	virtual ~CPatient();

	// StudyManager only keep the pointer of studies
	CStudyManager* m_pStudyManager;

	CString m_strPatientID;
	CString m_strPatientName;
	CString m_strBirthdate;
	CString m_strAge;
	CString m_strSex;
	BOOL m_bDummy;

	void Clean();
	CPatient& operator=(const CPatient& pat);
	void AddStudy(CStudy* pStudy);
	CStudy* GetStudy(__int64 nStudyKey);
	CStudy* GetStudy(int nIndex);
	CStudyManager* GetStudyManager() { return m_pStudyManager; };
	void SetDummy(BOOL bDummy) { m_bDummy = bDummy; };
	BOOL IsDummy() { if (m_bDummy == TRUE) return TRUE; else return FALSE; };
};

class CPatientManager
{
public:
	CPatientManager();
	virtual ~CPatientManager();

	
	CObList* m_pPatientList;


	void	Clean();
	int		GetSize();

	CPatient* GetPatient(int nIndex);
	CPatient* GetPatient(CString strPID);
	

	BOOL AddPatient(CPatient* pPatient);

	CPatient* DeletePatient(int nIndex); // return val is the pointer haven't finished loading image. need to be closed.
	CPatient* DeletePatient(CString strPID);
	
	BOOL DeleteAllPatient();
};
