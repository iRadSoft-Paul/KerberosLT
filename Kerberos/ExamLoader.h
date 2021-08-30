#pragma once
extern BOOL g_bPreviewLoadingStop;
extern volatile LONGLONG  g_nPreviewLoading;
extern BOOL g_bPreviewThumbLoadingStop;
extern volatile LONGLONG  g_nPreviewThumbLoading;

using namespace std;

class CStudy;
class CSeries;
class CVolume;
class CImageObject;
class CStudyManager;
class CGeneralDcmInfo;
class CMainFrame;
class CExamLoader
{
public:
	CExamLoader();
	~CExamLoader();
	static CExamLoader *m_pInstance;
	static CExamLoader *CreateInstance();
	static CExamLoader *GetInstance();

	BOOL OpenExam(__int64 nStudyKey, int nFrom);
	//BOOL OpenExamVsInteg(__int64 nStudyKey, int nFrom, CMainFrame* pMainFrm);
	BOOL OpenExam(CStudy* pStudy, int nLoadType = 0 /*0 - normal, 1 - local*/);
	BOOL CompareExam(vector<__int64>& vStudyKey, vector<__int64>& vHistoryStudyKey);
	BOOL LoadExamImages(CStudy* pStudy, int nLoadType = 0);
	BOOL LoadImageObject(CImageObject* pImageObject, CString strFullPath);
	BOOL ReLoadImageObject(CImageObject* pImageObject, CString strFullPath, BOOL bKeepInfo = FALSE);
	//BOOL LoadImageObjectMatch(CImageObject* pImageObject, CString strFullPath);
	BOOL LoadImageObject(CStudy* pStudy, CImageObject* pImageObject, CString strFullPath, BOOL bKeepInfo = FALSE);
	BOOL ViewExam(CStudy* pStudy);
	BOOL ViewExamVsInteg(CStudy* pStudy, CMainFrame* pMainFrm);
	BOOL CompareExam(vector<CStudy*>& vStudyP);
	BOOL LoadThumbImages(CStudy* pStudy, BOOL bOnlyFirst = FALSE);
	BOOL LoadThumbImageObject(CImageObject* pImageObject, CString strFullPath);
	BOOL LoadPreviewSeries(CStudy* pStudy, int nSeriesNo, BOOL bOnlyFirst = FALSE);
	BOOL LoadPreviewSeries(CStudy* pStudy, __int64 nSeriesKey, BOOL bOnlyFirst = FALSE);
	void Initialize();
	void Clean();

	BOOL WebDownload(CStudy* pStudy);
	BOOL MakeAllDirectory(CString strFullPath);
	void PathChange(CStudy* pStudy);

	BOOL BuildStudy(CStudyManager* pStudyM, CString strFilePath);
	BOOL BuildSeries(CStudy* pStudy, CString strFilePath, CGeneralDcmInfo* pGeneralDcmInfo);
	BOOL BuildImages(CSeries* pSeries, CString strFilePath, CGeneralDcmInfo* pGeneralDcmInfo);
	void CreateThumbnail(CString strDest);
	void ResizeImageByInterp(imgdes *image);
	
	BOOL MoveOriginaltoTemp(CString strFilePath);
public:
	//CBindTransferStatus bindtransferstatus;
	vector<CVolume*> m_vVolPointer;

};

class CSeries;
//class CDownloadProgDlg;
class CArgPack
{
public:
	CArgPack() { m_pExamLoader = NULL; m_pStudy = NULL; /*m_pProgressDlg = NULL;*/ m_pSeries = NULL; m_pIO = NULL; m_bThumb = FALSE; m_bOnlyFirst = FALSE; m_nLoadType = 0; m_bStop = FALSE; };
	~CArgPack() {};
	CExamLoader* m_pExamLoader;
	CStudy* m_pStudy;
	CSeries* m_pSeries;
	CImageObject* m_pIO;
	//CDownloadProgDlg* m_pProgressDlg;
	BOOL m_bThumb;
	BOOL m_bOnlyFirst;
	BOOL m_nLoadType;
	BOOL m_bStop;
	CFont* m_pFontDemographic;
	CFont* m_pFontRuler;
	CFont* m_pFontImagePos;
};
