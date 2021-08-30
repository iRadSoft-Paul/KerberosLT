#pragma once
class CSeriesContent
{
public:
	CSeriesContent();
	~CSeriesContent();
public:
	__int64 m_nStudyKey;
	__int64 m_nSeriesKey;
	int m_nSeriesNo;
	int m_nImageCount;
	BOOL m_bImageTaken;
	BOOL m_bLoadedFromDCM;
	CString m_strModality;
	CString m_strSeriesInstanceUID;
	CString m_strSeriesDttm;
	CString m_strSeriesDesc;
	CString m_strFilePath;
	CSeriesContent& operator=(const CSeriesContent& sc);
	CString GetSeriesContent(int nID);
};

