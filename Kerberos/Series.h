#pragma once
#include "ImageProcessing.h"
#include "SeriesContent.h"
// CSeries command target
class CUniImage;
class CProcedure;
class CImageObject;
class CEnhanceDataSet;
class CSeries : public CObject
{
public:
	CSeries();
	virtual ~CSeries();
	CSeriesContent m_SeriesContent;
	CObList* m_pImageObjectList;
	CProcedure* m_pProc;
	CString m_strQueryResult;

	__int64 GetSeriesKey() { return m_SeriesContent.m_nSeriesKey; }
	CString GetSeriesInstanceUID() { return m_SeriesContent.m_strSeriesInstanceUID; }

	BOOL m_bLoadComplete;// to block quit loading when click close exam during loading. It will be deleted after 3 sec by timer. To block crashing.
	BOOL m_bOnExamList;  // to block step in to delete routine of imageobject when refresh/research worklist: happened some crashing can not know reason.
	BOOL m_bNetwork;
	int  m_nLoadCount;

	BOOL m_bImageTaken;
	BOOL m_bCurImageReceive;
	BOOL m_bInitialImageProcessing;
	BOOL m_bDeleted;
	BOOL m_bCopied;
	BOOL m_bStitching;
	void Initialize();
	void Clean();
	CSeries& operator=(CSeries& se);

	int		GetImageNum();
	CString m_strEnAlias;

	CImageObject* GetImageObject(int nIndex);
	CImageObject* GetImageObject(__int64 nImageObjectKey);
	CImageObject* GetImageObject(CString strSOPInstanceUID);

	BOOL AddImageObject(CImageObject* pImageObject);

	BOOL DeleteImageObject(int nIndex);
	BOOL DeleteImageObject(__int64 nImageObjectKey);
	BOOL DeleteImageObject(CString strSOPInstanceUID);
	BOOL DeleteAllImageObject();

	BOOL Reset();
	BOOL SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY);
	BOOL SetLoadComplete(BOOL bLoad = TRUE) { m_bLoadComplete = TRUE; return TRUE; };
	BOOL CheckLoadComplete() { return m_bLoadComplete; };
	BOOL SetLoadCount(int nLoad) { m_nLoadCount = nLoad; return TRUE; };
	int  GetLoadCount() { return m_nLoadCount; };
	BOOL SortImageObjectAsc();
	void SetUseNetwork(BOOL bNetwork) { m_bNetwork = bNetwork; };
	BOOL GetUseNetwork() { return m_bNetwork; };
	CString GetSeriesContent(int nID);

	BOOL SetImageTaken(BOOL bSet) { m_bImageTaken = bSet; };
	BOOL GetImageTaken() { return m_bImageTaken; };
	BOOL SetCurImageReceive(BOOL bSet) { m_bCurImageReceive = bSet; return TRUE; };
	BOOL GetCurImageReceive() { return m_bCurImageReceive; };

	BOOL RunImageProcessing(CUniImage* pImage);
	BOOL RunFirstImageProcessing(CUniImage* pImage);
	void SetIPMsg(int nType, CIPMsg msg);
	CImageProcessing* GetIP(int nType);
	BOOL SetImageProcessingParameters(BOOL bBuildFilter = FALSE);
	CEnhanceDataSet* GetEnhanceDataSet();
	CIPMsg BuildMsg(int nType, CEnhanceDataSet* en);
	BOOL CleanEnhanceDataSet(CString strEnAlias);

	BOOL  CopySeriesTo(CSeries* pSeriesN);
	BOOL ResetLight();
	BOOL SaveSeries();
	BOOL FromTempToSpool();
	BOOL MoveToDest(CString strSrc, CString strDest);
};


