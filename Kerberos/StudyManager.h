#pragma once

// CStudyManager 명령 대상입니다.

class CStudy;
class CStudyManager : public CObject
{
public:
	CStudyManager();
	virtual ~CStudyManager();

	BOOL Initialize();
	void Clean();
	CObList* m_pStudyList;

	int		GetSize();

	CStudy* GetStudy(int nIndex);
	CStudy* GetStudy(__int64 nStudyKey);
	CStudy* GetStudy(CString strStudyInstanceUID);

	BOOL AddStudy(CStudy* pStudy);

	CStudy* DeleteStudy(int nIndex); // return val is the pointer haven't finished loading image. need to be closed.
	CStudy* DeleteStudy(__int64 nStudyKey);
	CStudy* DeleteStudy(CString strStudyInstanceUID);
	BOOL DeleteAllStudy();
};


