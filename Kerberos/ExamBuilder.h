#pragma once

using namespace cv;
using namespace std;

class CPatient;
class CStudy;
class CSeries;
class CImageObject;
class CUniImage;
class CDetector;
class CStitchingObject;
class CExamBuilder
{
public:
	CExamBuilder();
	~CExamBuilder();

	static CExamBuilder *m_pInstance;
	static CExamBuilder *CreateInstance();
	static CExamBuilder *GetInstance();

	CUniImage* GetImageOnDcm(CStudy* pStudy, CSeries* pSeries, CString strFilePath);
	CUniImage* GetImageOnDisk(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector);
	CUniImage* GetImageOnMem(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector);
	CUniImage* ImportSavedImage(CStudy* pStudy, CSeries* pSeries, CDetector* pDetector);
	
	CUniImage* GetRawImage(CString strFilePath, CImageObject* pIO, int nSizeX, int nSizeY, int nDepth);
	CUniImage* GetRawImage(CString strFilePath, int nSizeX, int nSizeY, int nDepth);
	CUniImage* GetRawImage(BYTE* pData, CImageObject* pIO, int nSizeX, int nSizeY, int nDepth);

	BOOL ReadRawImg(CString strInFileName, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage);
	BOOL ReadDcmImg(CString strInFileName, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage);
	BOOL ReadRawImg(BYTE* pData, int nSizeX, int nSizeY, int nDepth, Mat *outImage, Mat *tempImage);

	CStudy*			BuildStudy(CPatient*  pPatient, CStudy* pStudyData);
	CSeries*			BuildSeries(CStudy* pStudy);
	CImageObject*	BuildImageObject(CSeries* pSeries, int nIndex = -1);
	CImageObject*	BuildImageAttribute(CImageObject* pIO, int nIndex = -1);

	CStudy*			CreateDummyStudy(CString strFilename);
	CSeries*		BuildDummySeries(CStudy* pStudy);

	BOOL ApplyImageProcessing(CSeries* pSeries);
	BOOL SaveStudy(CStudy* pStudy);

	BOOL BuildStitchingObject(vector<CStitchingObject*> &pvStObjects, CStitchingObject* pStObTarget);
	BOOL ExtractRawFromDcm(CImageObject* pIO);
	BOOL CalStitchingPosition(CStitchingObject* pStObTarget, vector<CStitchingObject*> &pvStObjects, int nTotal);
	BOOL UpdateStitchingObject(CStitchingObject* pStObTarget, vector<CStitchingObject*> &pvStObjects, int nTotal);
	CUniImage* CreateStitcihngDcm(CStudy* pStudy, CSeries* pSeries, CStitchingObject* pStObTarget);
};

