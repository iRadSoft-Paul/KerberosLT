#pragma once

#include "AnnotationManager.h"

#define		AXIAL		10000
#define		SAGITTAL	10001
#define		CORONAL		10002
#define     WARN		10003

#define		LEFT		20000
#define		RIGHT		20001
#define		POSTERIOR	20002
#define		ANTERIOR	20003
#define		HEAD		20004
#define		FOOT		20005

#define		MAX_HIST 100

using namespace cv;
using namespace std;
#define IP_RAW_ORIGINAL 0
#define IP_CLAHE				1
#define IP_BACKUP			2
#define IP_MAG					3
#define IP_TEMP				4
//enum {
//	IP_RAW_ORIGINAL = 0,
//	IP_CLAHE = 1
//}IMAGE_PROCESS;
// CUniImage command target
class CAngle
{
	int m_nAngle;
public:
	CAngle() {
		m_nAngle = 0;
	};
	virtual ~CAngle() {};
	int Rotate90();
	int Rotate90C();
	int Rotate180();
	int GetAngle() { return m_nAngle; };
	void SetAngle(int nAngle) { m_nAngle = nAngle; };
};

class CAction
{
public:
	CAction();
	~CAction() {};

	BOOL m_bZoom;
	BOOL m_bFit;
	BOOL m_bReverse;
	BOOL m_bFlip;
	BOOL m_bRotate;
	BOOL m_bRotateC;
	BOOL m_bInverse;
	BOOL m_bWindowWL;
	BOOL m_bPan;
	int m_nWWidth;
	int m_nWLevel;
	CPoint m_ptPanMove;
	float m_fPanMoveX;
	float m_fPanMoveY;
	CPoint m_ptZoomClickStart;
	float m_fZoomRate;
	CRect m_rtClient;
};
class CImgHist
{
public:
	CImgHist() { m_bRotate90or270 = FALSE; m_nType = 0; };
	~CImgHist() {};
	int m_nType;
	BOOL m_bRotate90or270;
	BOOL IsRotate() { return m_bRotate90or270; };
	void SetRotate(BOOL bRotate) { m_bRotate90or270 = bRotate; };
	void SetHist(int nType) { m_nType = nType; };
	int GetType() { return m_nType; };
};
//
//class imgdes{
//public:
//	imgdes() {
//		ibuff = NULL;             /* Image buffer address */
//		stx=0, sty=0, endx=0, endy=0; /* Image area to be processed (pixel coords) */
//		buffwidth=0;            /* Image buffer width in bytes */
//		palette = NULL; /* Address of palette associated with the image */
//		colors = 0;           /* Palette colors */
//		imgtype = 1;          /* Image type: bit 0 = 1 if image is grayscale */
//
//		memset(&bmh, 0, sizeof(bmh));
//		bmh.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//		bmh.bmiHeader.biPlanes = 1;
//		bmh.bmiHeader.biCompression = BI_RGB;
//		bmh.bmiHeader.biWidth = 0;
//		bmh.bmiHeader.biHeight = 0;
//		bmh.bmiHeader.biBitCount = 24;
//		bmh.bmiHeader.biSizeImage = 0;
//		bmh.bmiHeader.biXPelsPerMeter = 0;
//		bmh.bmiHeader.biYPelsPerMeter = 0;
//		bmh.bmiHeader.biClrUsed = 0;
//		bmh.bmiHeader.biClrImportant = 0;
//
//		ibuff = NULL;
//	};
//	~imgdes() {  };
//	void SetWidthHeight(int nWidth, int nHeight)
//	{
//		bmh.bmiHeader.biWidth = nWidth;
//		bmh.bmiHeader.biHeight = nHeight*-1;
//		endx = nWidth;
//		endy = nHeight;
//	}
//	UCHAR *ibuff;             /* Image buffer address */
//	unsigned stx, sty, endx, endy; /* Image area to be processed (pixel coords) */
//	unsigned buffwidth;            /* Image buffer width in bytes */
//	RGBQUAD far *palette; /* Address of palette associated with the image */
//	int colors;           /* Palette colors */
//	int imgtype;          /* Image type: bit 0 = 1 if image is grayscale */
//	BITMAPINFO bmh; /* BITMAPINFOHEADER header and DIB address */
//	HBITMAP hBitmap;      /* Device-independent bitmap handle */
//} ;
class CSeries;
class CImageInfo;
class CObjectContent;
class CStudy;
class CAMarking;
class CAArrow;
class CIHistogram;
class CUniImage : public CObject
{
public:
	CUniImage();
	virtual ~CUniImage();
	imgdes* m_pImageDes; // Victor Image Processing Library
	imgdes* m_pImageDesMag;
	imgdes* m_pImageDesTmp;

	int		m_nOriWidth, m_nOriHeight, m_nBytePerPixel;

	float m_fDisplayRate;
	float m_fOldDisplayRate;
	UINT m_nDisplayWidth;
	UINT m_nDisplayHeight;
	CRect m_rtDisplay;
	CRect m_rtOldDisplay;
	CRect m_rtZoomDisplay;
	CRect m_rtOldZoomDisplay;
	CRect m_rtClient;
	CRect m_rtOldClient;

	BOOL m_bSelected;
	BOOL m_bIPMode;
	DicomImage* m_pDcmImage;
	DicomImage* m_pDcmImageTmp; // for fast window leveling.
	DicomImage* m_pDcmImagePixel; // for get pixel data

	DcmDataset* m_pDSet;

	Mat m_matRaw; 
	Mat m_matRawOriginal;
	Mat m_matRawTemp;
	Mat m_matRawClahe;
	Mat m_matRawBackup;
	Mat m_matMag;

	// Zoom
	BOOL	m_bZoom;
	BOOL	m_bZoomWorking;
	int		m_nDiffX, m_nDiffY, m_nDiffSegmentX, m_nDiffSegmentY;
	int		m_nZDiffX, m_nZDiffY;
	float	m_fZoomRate;
	float	m_fOldZoomRate;

	float	m_fPosX, m_fPosY;

	CPoint m_ptClickZoomStart;
	CPoint m_ptOldClickZoomStart;
	//CPoint m_ptClickZoomStartOrigin;

	// PAN 
	BOOL m_bPan;
	CPoint m_ptClickPanStart;
	CPoint m_ptPanMove;
	CPoint m_ptOldPanMove;
	float m_fPanMoveX;
	float m_fPanMoveY;
	float m_fOldPanMoveX;
	float m_fOldPanMoveY;
	BOOL m_bPanDisplayRateCorrection;
	// Fit
	BOOL m_bFlip;
	BOOL m_bReverse;
	BOOL m_bNegative;
	CAngle m_RotateAngle;

	// Window Level
	CPoint m_ptWindowLevel;
	int		m_nWWidth, m_nWWidthOriginal;
	int		m_nWLevel, m_nWLevelOriginal;

	// Reset
	vector<CImgHist> m_vImgHist;
	// Rotate
	float m_fVariationX;
	float m_fVariationY;
	CPoint m_ptImageCenter;
	// Annotation
	CAnnotationManager m_AnnotManager;

	float	m_fPixelSpacingX;
	float	m_fPixelSpacingY;

	float	m_fImagePosition[3];
	float	m_fImageOrientation[6];

	int		m_nFrameCount;	// max
	int		m_nCurrentFrame;// current
	float	m_fFrameTime;

	int		m_nFramePerSec; // FPS
	int		m_nFrameRateOffset;
	vector<float> m_vMultiFrameVector; // For vector time for multiframe

	BOOL	m_bForward;
	BOOL	m_bBackward;

	CObjectContent* m_pObjectContent;

	BOOL m_bMonochrome;
	float m_fGamma;
	int	m_nBrightChange;

	CString m_strModality;
	int m_nUserControl;
	CStringArray m_arrAnnot;
	CString m_strRight;
	CString m_strBottom;

	int m_nFitOffsetX, m_nFitOffsetY;
	BOOL m_bFitRotate;

	BOOL m_bThumbnail;
	BOOL m_bCrop; // for recal display rect after crop.

	int m_nMaxValue, m_nMinValue;
	int m_nAveBright;
	CIHistogram* m_pHist;
	BOOL m_bLoadFromDCM;
	
	CString m_strMarkingText; // For pre marking because marking position cannot be set when image is retrieved at first.
	CRect m_rtMarkingPos;		// For pre marking.
	int     m_nAutoMarkingPos;
	BOOL m_bImageSent;
	BOOL m_bImageDeleted;

	BOOL m_bCropType;
	// Operation
	INT CreateImage(); // Create ImageDes;
	BOOL CreateImageMag();
	BOOL CreateImageTmp();
	INT CreateThumbImage(); // Create ImageDes;
	INT DeleteImage(); // Delete Image
	BOOL FreeImgDes();
	
	//BOOL freeimage(imgdes* ids);
	//BOOL allocimage(imgdes* ids, int nWidth, int nHeight, int biBitCount);
	//BOOL copyimgdes(imgdes* src, imgdes* dest);
	
	CUniImage* GetScaledCopy(float fScale);

	imgdes* GetImageDes();
	BOOL	SetImageDes(imgdes* pImgDes);
	BOOL	InitImageDes();
	DicomImage* GetDcmPtr() { return m_pDcmImage; };
	CRect	CalDisplayRect(CRect rtClient, BOOL bScout = FALSE);

	CRect	CalThumbDisplayRect(CRect rtClient);
	CRect	GetDisplayRect();

	CUniImage& operator = (CUniImage& image);

	void	SetZoom(BOOL bZoom) { m_bZoom = bZoom; };
	void	SetZoomRate(float fZoomRate);
	float	GetZoomRate() { return m_fZoomRate; };
	void	SetClickPos(CPoint ptClickStart, int nType);
	void	CalPanMove(CPoint ptMove, int nType);
	CRect	ApplyPan(CRect rtDisplay);
	CRect	CalZoomRect(CRect rtDisplay);


	void	Fit(CRect rtClient);
	CPoint	GetPositionOnImage(CPoint ptClick);

	BOOL	ReverseImage(BOOL bRecord = TRUE);
	BOOL	FlipImage(BOOL bRecord = TRUE);
	BOOL	InverseImage(BOOL bRecord = TRUE);

	CRect	ApplyRotate(CRect rtDisplay);

	CPoint Reverse(CPoint point, CPoint center);
	CPoint Flip(CPoint point, CPoint center);
	CPoint	RotatePoint(CPoint ptTarget, CPoint ptCenter, float fAngle);

	//CRect	RotateRect90(CRect rtSrc, float fAngle, BOOL bClockwise = TRUE);

	BOOL	Rotate90(BOOL bRecord = TRUE);
	BOOL	Rotate90C(BOOL bRecord = TRUE);
	BOOL	Rotate180(BOOL bRecord = TRUE);

	BOOL	WindowLevel(CPoint ptPoint);
	BOOL	WindowLevelSpeed(CPoint ptPoint, int nScale = 800);
	float	GetWindowLevelSpeedUpRate(int nTargetResolution, int nType = 0);
	DicomImage*	CreateDcmScaled(DicomImage* pDcmImage, int nTarget, int nType = 0); // 0 = fit to width, 1 = fit to height
	DicomImage*	CreateDcmScaled(DicomImage* pDcmImage, float fRate);
	BOOL	SetRecalZoomRect();
	BOOL	SetZoomWorking(BOOL bSet);

	void	Reset(BOOL bFit = FALSE);
	void	SetImgHist(int nType);

	BOOL	DeleteAnnotation();
	CCoordinateMsg PackCoordinateMsg();
	CPoint RewindCoordinate(CPoint ptPoint, BOOL bRotateReverseFilp = TRUE);
	CRoiInfoMsg CalRoiEllipse(CPoint ptStart, CPoint ptEnd, BOOL bReal = FALSE);
	CRoiInfoMsg CalRoiRectangle(CPoint ptStart, CPoint ptEnd, BOOL bReal = FALSE);
	CRoiInfoMsg CalRoiFree(LPPOINT ptPolygon, int nPolyIndex, BOOL bReal = FALSE);

	BOOL	SetObjectContent(CObjectContent* pObjectContent);
	BOOL	NormalizePointer(CPoint* pt1, CPoint* pt2);
	CRoiInfoMsg CalROI(DicomImage* pDicom, int nRoiType, CPoint* pt1, CPoint* pt2, int nPolyIndex, LPPOINT pt3 = NULL);
	CString GetPixelData(CPoint pt, BOOL nType = FALSE);

	CString ExtractPointData(DicomImage* pDicom, CPoint* pt1);
	CString ExtractPointDataColor(DicomImage* pDicom, CPoint* pt);
	BOOL	GetImagePositionNOrientation();

	//int		UpdateAsNextFrame();
	//int		UpdateAsBeforeFrame();
	//int		UpdateAsFrame(int nCurFrm);
	//int		GetFrameTime(int nCurFrame = 0);
	//void	SetFrameRateOffset(int nOffset);
	//int		ReSetFrameRateOffset();
	//BOOL	SetFrameDirection(BOOL bForward); // return reverse or not.
	BOOL	SetDemographicInfo();
	BOOL	SetDemographicInfo(CStudy* pStudy);
	BOOL	SetDemographicInfoPreview();
	BOOL	SetUserControl(int nControl);
	BOOL	SetCoordinateMsg(CCoordinateMsg msg);
	BOOL	BuildAnnotation(CString strAnnot);
	BOOL	SplitAnnotation(CString strAnnot);
	BOOL	LoadAnnot(CStringArray* pStrArr);
	BOOL	SetWindowLevel(int nWidth, int nLevel);
	int 	GetWinDIB(DicomImage* pDicom, imgdes* pImgDes, int nWidth, int nHeight, int nFrame = 0, int nBitPerPixel = 24);
	//BOOL	CalPosition();

	BOOL AllocRaw(int nResultType, int nWidth, int nHeight, int nType);
	BOOL CreateDcmData(CImageInfo* pInfo, int nWidth, int nHeight, int nBytePerPixel = 2);
	BOOL WriteDcmDataOriginal(CString strFileName, CImageInfo* pInfo, int nWidth, int nHeight, int nBytePerPixel = 2);
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue);
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue);

	int   GetWinDIBfromDSet(DcmDataset* dSet, int nWidth, int nHeight, int nFrame, int nBitPerPixel);
	BOOL CLAHE(int nWidth, int nHeight, int nType, int nClipLimit);

	BOOL CreateRawBackup();
	BOOL RecreateDcmData();
	BOOL RecreateDcmData(int nWidth, int nHeight, int nBytePerPixel);
	BOOL RecreateDcmData(int nWidth, int nHeight, int nBytePerPixel, int nWWidth, int nWLevel);
	BOOL	SetDemographicInfoCapture(CStudy* pStudy, CSeries* pSeries);
	BOOL ReplaceTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue);
	BOOL ReplaceTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue);
	BOOL ReplaceTagData(DcmDataset* dSet, DcmTag dTag, CString strValue);
	BOOL ReplaceTagData(DcmDataset* dSet, DcmTag dTag, int nValue);
	

	BOOL ReplaceDemographicEle(CString strTag, CString strValue);
	BOOL ReplaceDemographicEle(CString strTag, int nValue);
	BOOL LoadThumbnailJPG(CString strPath);

	BOOL ApplyImageManipulation(BOOL bWriteMarking = FALSE);
	BOOL RefreshDataset();

	BOOL FlipRaw(int nType);
	BOOL ReverseRaw(int nType);
	BOOL RotateRaw(int nType);
	BOOL RotateCRaw(int nType);

	void DrawMarking(CAMarking* pMarking);
	void DrawArrow(CAArrow* pArrow);
	CRect CalRealLoc(CPoint ptDispLt, CPoint ptDispRb);

	BOOL CreateRawFromDcm();
	BOOL CropImage(CRect rtCrop, BOOL bWriteMarking = FALSE);
	BOOL RefreshImage();
	void   SetCrop(BOOL bSet);
	BOOL IsCrop() { return m_bCrop; };
	void DeleteAnnotationType(int nObType);

	BOOL BuildHistogram(BOOL bSqueeze = FALSE, int nSqueezeX = 150, int nSqueezeY = 150);
	BOOL CropRaw(int nWidth, int nHeight, int nCropWidth, int nCropHeight);
	BOOL OutlineRaw(int nWidth, int nHeight, int nLineWidth);
	BOOL SetWindowWidthLevel(int nWidth, int nLevel);
	BOOL ApplyImagemanipulationToBackup();
	BOOL DecreaseImageSize(int nDevide = 2);

	BOOL CreateRawOriginal();
	BOOL ResetImageProcessing();
	BOOL AddMarking(CString strText, int nPos, BOOL bSet = FALSE);
	BOOL AddMarkingFixed(CString strText, int nPos = 0, BOOL bSet = FALSE);
	BOOL SetAutoWindowWidthLevel();
	BOOL SetAutoWindowWidthLevelAdaptive();
	BOOL GetMinMax(double &dMin, double &dMax);
	BOOL SaveRawFile(void* data, int byteSize, CString strPath);
	BOOL ApplyCurWindowWidthLevel();
	CPoint CalCropSize(int nType, double dZoom);
	CPoint CalCropSize(int nWidth, int nHeight, double dZoom);
	BOOL AutoCrop(BOOL bWriteMarking = FALSE);
	BOOL ApplyMarking();
	BOOL DeepCopyTo(CUniImage* pUniImageN);
	BOOL SetPermanentRotateOnAnnotation(); 
	BOOL SetCropSizeCompensation(int nCompensationX, int nCompensationY);
	BOOL RemoveAnnotationExceptMarking();
	BOOL ResetLight(BOOL bFit = FALSE);
	//BOOL SelectMarkingAtTheSameTime();
	BOOL MoveMarkingToInsideCrop();
	float GetLength(CPoint ptStart, CPoint ptEnd);
	BOOL ReplaceSeriesObjectUIDAndNo(CString strSeriesUID, CString strSOPUID, CString strSeriesNo, CString strImageNo);
	BOOL ReplaceTagValueInDSet(DcmTagKey tagKey, int dcmEVR, CString strValue);
	BOOL ReplaceTagValueInFile(CString strFilepath, DcmTagKey tagKey, int dcmEVR, CString strValue);
	BOOL RefreshDataset(CSeries* pSeries);
	CRect GetMarkingPos(int nPos);
	BOOL ClearAnnotation();
	BOOL CreateAnnotationOnly();
	BOOL RecreateDemographic();
	BOOL CreateRawTemp();

	BOOL ChangeRawAs8Bit();
	BOOL GetRawAs8Bit(Mat& matDest);
	Mat GetMatFromBitmap();
	CRect CalRealLocNotNormalize(CPoint ptDispLt, CPoint ptDispRb);
};

