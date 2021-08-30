#pragma once
#include "Study.h"

class CStudyQueueObject
{
public:
	CStudyQueueObject();
	~CStudyQueueObject();
	CStudy m_Study;
	CString m_strAET;
	CString m_strIPAddr;
	CString m_strPortNo;
	int m_nTry;

	CStudyQueueObject& operator=(CStudyQueueObject& ob);
};

class CStudyQueueSend
{
public:
	CStudyQueueSend();
	~CStudyQueueSend();

	int m_nTryLimit;

	vector<CStudyQueueObject*> m_vStudyQueue;
	int GetCount();
	CStudyQueueObject* GetStudyObject(int nIndex);
	BOOL AddStudyObject(CStudy* pStudy, CString strAET, CString strIPAddr, CString strPort);
	int RemoveOverTry();
	BOOL RemoveStudyObject(CString strStudyInstanceUID);
	BOOL RemoveStudyObject(__int64 nStudyKey);
};

