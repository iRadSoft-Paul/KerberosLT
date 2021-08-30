#include "stdafx.h"
#include "SeriesContent.h"
#include "Definition.h"

CSeriesContent::CSeriesContent()
{
	m_nStudyKey = 0;
	m_nSeriesKey = 0;
	m_nSeriesNo = 0;
	m_nImageCount = 0;
	m_bImageTaken = FALSE;
	m_bLoadedFromDCM = FALSE;
}


CSeriesContent::~CSeriesContent()
{
}

CSeriesContent& CSeriesContent::operator = (const CSeriesContent& sc)
{
	if (this == &sc) return *this;

	m_nStudyKey = sc.m_nStudyKey;
	m_nSeriesKey = sc.m_nSeriesKey;
	m_nSeriesNo = sc.m_nSeriesNo;
	m_nImageCount = sc.m_nImageCount;
	m_strSeriesInstanceUID = sc.m_strSeriesInstanceUID;
	m_strSeriesDttm = sc.m_strSeriesDttm;
	m_strSeriesDesc = sc.m_strSeriesDesc;
	m_strModality = sc.m_strModality;
	m_bImageTaken = sc.m_bImageTaken;
	m_strFilePath = sc.m_strFilePath;
	m_bLoadedFromDCM = sc.m_bLoadedFromDCM;
	return *this;
}

CString CSeriesContent::GetSeriesContent(int nID)
{
	CString strReturn;
	switch (nID)
	{
	case SERIES_NO:
		TCHAR seriesNo[32];  ZeroMemory(seriesNo, 32);
		_itow(m_nSeriesNo, seriesNo, 10);
		strReturn = seriesNo;
		break;
	case SERIES_INSTANCE_UID:
		strReturn = m_strSeriesInstanceUID;
		break;
	case SERIES_DATE_TIME:
		strReturn = m_strSeriesDttm;
		break;
	case SERIES_DESCRIPTION:
		strReturn = m_strSeriesDesc;
		break;
	case SERIES_IMAGE_COUNT:
		TCHAR imageCount[32];  ZeroMemory(imageCount, 32);
		_itow(m_nImageCount, imageCount, 10);
		strReturn = imageCount;
		break;
	default:
		break;
	}
	return strReturn;
}