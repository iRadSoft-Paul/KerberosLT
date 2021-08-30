#pragma once
#include "StudyContent.h"
using namespace std;

// CStudy command target
class CSeries;
class CSeriesContent;
class CStudyManager;
class CStudy : public CObject
{


public:
	CStudy();
	CStudy(int nStudyType);
	virtual ~CStudy();
	CStudyContent m_StudyContent;
	//CStudyManager* m_pExamHistory;
	CObList* m_pSeriesList;
	int m_nCurSeriesNo;
	vector<CStudy*> m_vStudyP;
	CFont m_FontDemographic;
	CFont m_FontRuler;
	CFont m_FontImagePos;
	__int64 GetStudyKey() { return m_StudyContent.m_nStudyKey; };
	CString GetStudyInstanceUID() { return m_StudyContent.m_strStudyInstanceUID; };
	CString m_strQueryResult;
	int		m_nStudyType;

	BOOL m_bDummyStudy;
	int m_nCopySeriesIndex;
	int m_nCopyObjectIndex;
	void Initialize();
	void Clean();

	int		GetSeriesNum();
	BOOL m_bDidStitching;

	CSeries* GetSeries(int nIndex);
	CSeries* GetSeries(__int64 nSeriesKey);
	CSeries* GetSeries(CString strSeriesInstanceUID);

	BOOL AddSeries(CSeries* pSeries);

	BOOL DeleteSeries(int nIndex);
	BOOL DeleteSeries(__int64 nSeriesKey);
	BOOL DeleteSeries(CString strSeriesInstanceUID);
	BOOL DeleteAllSeries();

	CString GetStudyContent(int nID);

	BOOL CreateSeries(CSeriesContent* pSeriesContent);
	CStudy& operator=(CStudy& st);

	BOOL SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY);
	BOOL CheckLoadComplete();
	BOOL ResetToLoad();
	BOOL ResetToLoadPrepare();
	int  GetStudyLevel();
	BOOL SortSeriesAsc();
	BOOL AddStudies(CStudy* pStudy);

	void SetDummyStudy(BOOL bDummy) { m_bDummyStudy = bDummy; };
	BOOL IsDummyStudy() { return m_bDummyStudy; };

	BOOL SeriesUp(int nIndex);
	BOOL SeriesDown(int nIndex);
	BOOL SeriesUpView(int nIndex);
	BOOL SeriesDownView(int nIndex);
	int GetSeriesIndex(CSeries* pSeries);
	int GetLastSeriesNo();
	BOOL MergeSeriesInstanceUID();
	BOOL RollbackSeriesInstanceUID();

	BOOL CreateBackup();
	BOOL Recover();
	BOOL ReArrangeSeriesNo();
};


