#pragma once
#include "tinyxml2.h"
#include "LangCode.h"
#include "DicomPrintDlg.h"
#include "Detector.h"
#include <vector>
#include <utility>

using namespace std;
const int WorklistDefaultFontSize = 27.0;
const int NumOfUseIP = 13;
class CNetDestInfo
{
public:
	CNetDestInfo() {
		m_bDefaultWLS = FALSE; m_bDefaultSend	= FALSE;
	};
	~CNetDestInfo() {};

	CString m_strAETitle;
	CString m_strHostname;
	CString m_strPortNo;
	BOOL    m_bDefaultWLS;
	BOOL	m_bDefaultSend;

	CNetDestInfo& operator=(const CNetDestInfo& net)
	{
		this->m_strAETitle = net.m_strAETitle;
		this->m_strHostname = net.m_strHostname;
		this->m_strPortNo = net.m_strPortNo;
		this->m_bDefaultSend = net.m_bDefaultSend;
		this->m_bDefaultWLS = net.m_bDefaultWLS;

		return *this;
	}
};

class CMonitorData
{
public:
	CMonitorData() {
//		m_bUse = FALSE;
		m_bPrimary = FALSE;
		m_rtMonitorPosition = CRect(0, 0, 0, 0);
//		m_bWorklist = FALSE;
//		m_bWorklistView = FALSE;
		//m_nMaxMonitor = 5;
	};
	~CMonitorData() {};
	CString m_strDevice;
	CRect m_rtMonitorPosition;
	BOOL m_bPrimary;
// BOOL m_bUse;
//	BOOL m_bWorklist;
//	BOOL m_bWorklistView;
};
class CConfigAnnotItem
{
public:
	CConfigAnnotItem() {
		m_crPen = RGB(255, 255, 255);
		m_crFont = RGB(255, 255, 255);
		m_nPenWidth = 1;
		m_nFontSizeFactor = 20;
	};
	~CConfigAnnotItem() {};
	COLORREF m_crPen;
	COLORREF m_crFont;
	int m_nPenWidth;
	int m_nFontSizeFactor;
};
class CConfigAnnotData
{
public:
	CConfigAnnotData() {};
	~CConfigAnnotData() {};
	//Attribute
	CConfigAnnotItem m_configMeasure;
	CConfigAnnotItem m_configArrow;
	CConfigAnnotItem m_configAngle;
	CConfigAnnotItem m_configLine;
	CConfigAnnotItem m_configRect;
	CConfigAnnotItem m_configEllipse;
	CConfigAnnotItem m_configPolygon;
	//Operation
};
class CConfigBasicData
{
public:
	CConfigBasicData() {
		m_nViewerMonitorLoc = 0;
		m_nWorklistMonitorLoc = 0;
		m_bUseSeparateWorklist = FALSE;
		m_nNoExamDisplay = 100;
		m_nDefaultRow = 1;
		m_nDefaultCol = 1;
		m_n2MonWls = 0;
		m_n2MonView = 0;
		m_nMWLLanDecode = m_LangCode.GetSize() - 1;
		m_nDICOMLanEncode = m_LangCode.GetSize() - 1;
		m_bProcMapByStudyDesc = FALSE;
	};
	~CConfigBasicData() {
		m_vDisplayingColumn.clear();
		m_vSelectedFilter.clear();
		m_vDcmPrint.clear();
	};
	//Attribute
	int m_nViewerMonitorLoc;
	int m_nWorklistMonitorLoc;
	BOOL m_bUseSeparateWorklist;

	vector<int> m_vDisplayingColumn;
	vector<int> m_vSelectedFilter;
	vector<CDicomPrintSetting> m_vDcmPrint;

	int m_nNoExamDisplay;
	int m_nDefaultRow;
	int m_nDefaultCol;
	int m_n2MonWls;
	int m_n2MonView;

	int m_nMWLLanDecode;
	int m_nDICOMLanEncode;

	BOOL m_bProcMapByStudyDesc;
	CLangCode m_LangCode;
	CString m_strModalityCode;
	CString m_strInstitutionName;
	CString m_strImageFolder;
	CString m_strRawFolder;
	//Operation
	void SaveDP(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleBasicData); // DICOM Print
	void LoadDP(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleBasicData);

};

class CConfigToolsData
{
public:
	CConfigToolsData() {

	};
	~CConfigToolsData() {

	};
	//Attribute
	//Operation
};

class CConfigProceduresData
{
public:
	CConfigProceduresData() {

	};
	~CConfigProceduresData() {

	};
	//Attribute
	//Operation
};
class CIEnhanceFilter;
class CEnhanceDataSet
{
public:
	CEnhanceDataSet();
	~CEnhanceDataSet();
	enum USE {
		AVE = 0,
		LK = 1,
		DRC = 2,
		FFT = 3,
		CONTRAST = 4,
		GAMMA = 5,
		CLAHE = 6,
		SHARPENING = 7,
		RESCALE = 8,
		GRID = 9,
		MSE = 10,
		BRIGHTNESS = 11,
		MASK = 12
	} ;

	CString strAlias;

	CString strMedian;
	CString strAverage;
	CString strLatitude;
	CString strShiftLookup;
	CString strDRC;
	CString strDRCStrength;
	
	CString strWidth;
	CString strHeight;
	CString strFreqStart; // Freq
	CString strFreqEnd;  // 
	CString strGradient;  // N : Gradiant 2, 4, 6, 8 .. (2 is the most inclined value)

	int nBandPassReject;
	int nLKType;
	
	CString strContrast;
	CString strGamma;
	CString strCLAHE;
	CString strCLAHEBox;
	CString strSharpening;
	CString strSharpenStrength;

	CString strProc;

	CString strUseList;
	CString strGridAlias;
	CString strRescale;
	CString strMSE;
	CString strMSEDepth;
	CString strBrightness;

	CString strMask;

	BOOL bUse[13];
	//BOOL bUseMedian;
	//BOOL bUseAverage;
	//BOOL bUseLookup;
	//BOOL bUseDRC;
	//BOOL bUseFFT;
	//BOOL bUseContrast;
	//BOOL bUseGamma;
	//BOOL bUseClahe;
	//BOOL bUseSharpening;

	//BOOL bUseRescale;
	BOOL bUseGrid;
	//BOOL bUseMSE;
	//BOOL bUseBrightness;

	CIEnhanceFilter* ef;
	
	BOOL bAutoFlip, bAutoReverse, bAutoRotate, bAutoRotateC;
	int nMarkingIndex;
	CRect rtMarkingPos;

	int nAutoPositioningIndex;
	int nDetIndex;
	int nAutoMarkingPos;

	CString strAutoCropSize;

	void Clear();
	CEnhanceDataSet& operator=(const CEnhanceDataSet& en);
	CString BuildUseList();
	void ApplyUseList(CString strUse);
	CString BuildPositioning();
	void ApplyPositioning(CString strPositioning);
	CString BuildRect(CRect rtPos);
	void ApplyMarkingPos(CString strMarkingPos);
	BOOL IsProcExist(CString strProcExist);
	BOOL IsAliasExist(CString strAliasExist);
	BOOL IsSameOption(CEnhanceDataSet& en);
	void SetEnhanceFilterOption();
	void GetAssignedProcList(CStringArray& arrProc);
};

class CConfigImageProcessData
{
public:
	CConfigImageProcessData() {
		m_nCrop = 2;
		m_nCropWidth = 16, m_nCropHeight = 16;
		m_nBitDepthRescale = 1;
		m_bUseRough85LineGridFilter = TRUE;
		m_nBoostFilterCreation = 0;
	};
	~CConfigImageProcessData() {
		int nSize = m_vIEnhance.size();
		for (int i = 0; i < nSize; i++)
		{
			CEnhanceDataSet* pEn = m_vIEnhance[i];
			delete pEn;
			m_vIEnhance[i] = NULL;
		}
		m_vIEnhance.clear();
	};
	//Attribute
	int m_nCrop;
	int m_nCropWidth, m_nCropHeight;
	int m_nBitDepthRescale;
	int m_nBoostFilterCreation;
	vector <CEnhanceDataSet*> m_vIEnhance;
	CEnhanceDataSet* GetEnhanceDataSet(CString strAlias);
	CEnhanceDataSet* GetEnhanceDataSet(int nIndex);
	int GetEnhanceDataSetIndex(CString strAlias);
	int GetSize() { return m_vIEnhance.size(); };
	BOOL m_bUseRough85LineGridFilter;
	//Operation
};

class CConfigViewerData
{
public:
	CConfigViewerData() {
		m_bLoopImageScroll = FALSE;
		m_bToolLayoutImageWithText = TRUE;
		m_bToolbarPro = FALSE;
		m_bToolbarGenLeft = TRUE;
		m_bToolbarGenRight = FALSE;
		m_nToolbarGenWidth = 150;
		m_bDeleteTempWhenClose = FALSE;
		m_nDeleteOverSize = 2;
		m_nDeleteUnderSize = 1;
		m_nThumbnailHeight = 150;
		m_bDcmKeepInMemory = FALSE;
		m_nMarkingGrayLevel = 32765;
		m_nMarkingSizeX = 100;
		m_nMarkingSizeY = 100;
		m_bCropAll = FALSE;
		m_nDefaultMarkingPos = 0;
		m_nDefaultMarkingPos2 = 1;
		m_bSetDetWhenStudyTabClick = FALSE;
		m_bWriteCalRawOnly = FALSE;
		m_nKeepRawNum = 1000;
		m_bDelRawWhenProClose = TRUE;
	};
	~CConfigViewerData() {};
	BOOL m_bLoopImageScroll;
	BOOL m_bToolLayoutImageWithText;
	BOOL m_bToolbarPro;
	BOOL m_bToolbarGenLeft;
	BOOL m_bToolbarGenRight;
	int  m_nToolbarGenWidth;

	BOOL m_bDeleteTempWhenClose;
	int  m_nDeleteOverSize;
	int  m_nDeleteUnderSize;
	int  m_nThumbnailHeight;
	int m_nMarkingGrayLevel;
	int m_nMarkingSizeX, m_nMarkingSizeY;
	BOOL m_bDcmKeepInMemory;
	BOOL m_bCropAll;
	CString m_strCropSize;
	int m_nDefaultMarkingPos; // left
	int m_nDefaultMarkingPos2; // right

	BOOL m_bSetDetWhenStudyTabClick;
	BOOL m_bWriteCalRawOnly;
	BOOL m_bDelRawWhenProClose;
	int m_nKeepRawNum;
	//Attribute
	//Operation
};

class CConfigWorklistData
{
public:
	CConfigWorklistData() {
		m_nWorklistFontSize = 18;
		m_nMWLFontSize = 18;
		m_nEditFontSize = 18;
		m_bCloseWlsWhenOpen = TRUE;
		m_nSearchLimit = 0;
		m_nSearchLevel = 0;
		m_nSearchDuration = 0;
		m_nUniWlsAutoRefresh = 0;
		m_nMWLAutoRefresh = 0;

		m_nDefaultRawHeight = 35;
		m_nGridStyleV = 1;
		m_nGridStyleH = 4;

		m_nDefaultRawHeightMWL = 35;
		m_nGridStyleVMWL = 1;
		m_nGridStyleHMWL = 4;

		m_nDefaultRawHeightEdit = 35;
		m_nGridStyleVEdit = 1;
		m_nGridStyleHEdit = 4;
		m_nDefaultWorklist = 0;

		m_bBlockRegisterMWL = FALSE;
	};
	~CConfigWorklistData() {

	};
	//Attribute
	CString m_strWorklistFont;
	CString m_strMWLFont;
	CString m_strEditFont;

	int m_nWorklistFontSize;
	int m_nMWLFontSize;
	int m_nEditFontSize;

	BOOL m_bCloseWlsWhenOpen;

	int m_nSearchLimit; //0 (fullsearch(10000 exams)/default) 100, 200, 300, 400, 500
	int m_nSearchLevel; //0 (fullsearch/default) STS_MWL(100) / STS_EXAM(200) / STS_SENT(300) / STS_SENT_FAIL(400)
	int m_nSearchDuration; // 0(fullsearch/default), 1(1day), 2(3days), 3(1week)

	int m_nUniWlsAutoRefresh;
	int m_nMWLAutoRefresh;

	int m_nDefaultRawHeight; // 20 - 100
	int m_nGridStyleV;
	int m_nGridStyleH;

	int m_nDefaultRawHeightMWL; // 20 - 100
	int m_nGridStyleVMWL;
	int m_nGridStyleHMWL;

	int m_nDefaultRawHeightEdit; // 20 - 100
	int m_nGridStyleVEdit;
	int m_nGridStyleHEdit;

	int m_nDefaultWorklist;
	
	BOOL m_bBlockRegisterMWL;
	//Operation
};

class CConfigNetworkData
{
public:
	CConfigNetworkData() {
		m_bMWLSearchTitleClick = FALSE;
		m_bMWLAutoSearch = FALSE;
		m_nMWLSearchInterval = 30;
		m_bAutoSendCloseExam = FALSE;
		m_bSendAsASeries = FALSE;
		m_bSendWhenSave = TRUE;
		m_nDcmSendInterval = 0;
	};
	~CConfigNetworkData() {
		m_vServerInfo.clear();
	};
	//Attribute
	CNetDestInfo m_Net;
	vector<CNetDestInfo> m_vServerInfo;
	BOOL m_bMWLSearchTitleClick;
	BOOL m_bMWLAutoSearch;
	BOOL m_bAutoSendCloseExam;
	BOOL m_bSendAsASeries;
	BOOL m_bSendWhenSave;
	int m_nMWLSearchInterval;
	int m_nDcmSendInterval;
	//Operation
	void SaveSD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleNetworkData);
	void LoadSD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleNetworkData);
};

class CSpc
{
public:
	CSpc() { m_nKey = -1; };
	~CSpc() {};
public:
	__int64 m_nKey;
	CString m_strSPC;
	CString m_strDesc;
	CString m_strBodyPart;
};

class CUserProfile
{
public:
	CUserProfile();
	virtual ~CUserProfile();

	CConfigBasicData				m_BD;
	CConfigToolsData				m_TD;
	CConfigProceduresData		m_PD;
	CConfigImageProcessData	m_ID;
	CConfigAnnotData				m_AD;
	CConfigViewerData				m_VD;
	CConfigWorklistData			m_WD;
	CConfigNetworkData			m_ND;

	vector<CSpc>					        m_vPairSPC;
	vector<pair<__int64, CString>> m_vPairPC;
	vector<pair<__int64, CString>> m_vPairBP;
	vector<pair<__int64, CString>> m_vPairSBP;
	vector<pair<__int64, CString>> m_vPairPS;

	vector<pair<__int64, CString>> m_vPairPCAdd;
	vector<pair<__int64, CString>> m_vPairBPAdd;
	vector<pair<__int64, CString>> m_vPairSBPAdd;
	vector<pair<__int64, CString>> m_vPairPSAdd;

	//BOOL m_bInclImageInfo;
	//BOOL m_bInclAnnot;
	// marking
	CStringArray m_arrMarking;
	BOOL m_bDirectInsert;
	BOOL m_bDirectPrint;

	// print
	CString m_strPrintTemplateLoc;
	CString m_strPrintDefaultNo;
	CString m_strPrintImageTemplateLoc;
	CString m_strPrintImagetDefaultNo;
	//CString m_strPrintImageLayout;

	//BOOL m_bPrintAfterReport;
	int m_nDefaultImagePrint;
	BOOL m_bInclImageInfo;
	//BOOL m_bInclAnnot;
	BOOL m_bInExam;
	CString m_strPrintImageLayout;

	CRect m_rtWorklist;
	CRect m_rtViewer;

	CConfigBasicData& GetBasic()							{ return m_BD; };
	CConfigToolsData& GetTools()							{ return m_TD; };
	CConfigProceduresData& GetProcedures()			{ return m_PD; };
	CConfigImageProcessData& GetImageProcess()	{ return m_ID; };

	void Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	void SaveBD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void SaveWD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void SaveVD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void SaveID(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	void SaveND(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	
	void SaveTD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void SaveAD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void SavePD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	

	void LoadBD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void LoadWD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void LoadVD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void LoadID(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	void LoadND(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	void LoadTD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void LoadAD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void LoadPD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	

	void Clean();

	CStringA GetMarkStringList();
	void SetMarkArray(CStringA strMarkingList);
	void SetPrintImageLayout(int nRow, int nCol);
	void GetPrintImageLayout(int* nRow, int* nCol);
	CEnhanceDataSet* GetEnhanceDataSet(CString strAlias);
	BOOL BuildEnhanceFilter();
};

class CSystemProfile
{
public:
	CSystemProfile();
	virtual ~CSystemProfile();

	CString m_strLastLoginID;

	void Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	void Clean();
};
class CDetectorManager;
class CDetectorProfile
{
public:
	CDetectorProfile();
	virtual ~CDetectorProfile();

	void Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	CDetectorManager* LoadAll(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	BOOL LoadDetector(CDetector* pDet, tinyxml2::XMLElement * pElementModel);
	BOOL LoadDetectorRay(CDetector* pDet, tinyxml2::XMLElement * pElementModel);
	BOOL LoadDetectorAll(CDetector* pDet, tinyxml2::XMLElement * pElementModel);
	BOOL LoadDetectorAllRay(CDetector* pDet, tinyxml2::XMLElement * pElementModel);
	BOOL SaveDetectorAll(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot, CDetectorManager* pDetectorManager);
	void Clean();
};
