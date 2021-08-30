#pragma once
#include "stdafx.h"
#ifdef DLIB_EXPORT
#define DLIB_API __declspec(dllexport)
#else
#define DLIB_API __declspec(dllimport)
#endif 

#define WCHAR_MAX_LENGTH 2048
typedef struct _tPacket {
	INT32 rStatus;
	UINT16 rData[1024];
} tPacket;

typedef struct _tDM_List {
	wchar_t rName[1024];
	UINT16  rValue;
} DM_List;

typedef struct _tMsg_CBRec {
	int aDRStatus;
	TCHAR  logMsg[WCHAR_MAX_LENGTH];
	void *aUserParam;
	void  *aUserCallBackProc;
} tMsg_CBRec;

// ----- Calibration Flag -----
#define AF_OfsCorrection	0x0001
#define AF_GainCorrection	0x0002
#define AF_BPCorrection		0x0004
#define AF_SatuationMap		0x0008

// ----- Version Info Flag -----
#define FW_Version 0
#define FPGA_Version 1

// ----- Callback Events -----
// Event Types
#define ETTrace		1
#define ETErr		2
#define ETAck		3
#define ESockErr	4

// Events
#define EAbort						0x00010001
#define EClose						0x00010002
#define ECapture					0x00010003
#define ECapturePerc				0x00010004
#define ECaptureRecv				0x00010005
#define EAck_Start					0x00010006
#define EAck_EParam_FPGA			0x00020001
#define EAck_EParam_ROIC			0x00020002
#define EAck_Ver_Firmware			0x00020003
#define EAck_Ver_FPGA				0x00020004
#define EAck_TimeOut				0x00020005


// ----- Eorrocode -----
#define DLIB_OK							000
#define DLIB_GetFromDll_Error			101
#define DLIB_SetToDll_Error				102
#define DLIB_GetTime_Error				103
#define DLIB_InvalidRange_Error			104
#define DLIB_Initialize_Error			105
#define DLIB_NullPtr_Error				106
#define DLIB_CREATE_SOCKET_ERROR		107
#define DLIB_CONNECT_SOCKET_ERROR		108
#define DLIB_INVALID_SOCKET_ERROR		109
#define DLIB_RECV_TIMEOUT				110
#define DLIB_CANCEL						111
#define DLIB_Detector_Working			112

// ----- Log Message -----
#define LProgram_Starting		_T(" --- Program_Starting")
#define LProgram_End			_T(" --- Program_End")
#define LGet_Dark_Start			_T(" --- Get_Dark_Start")
#define LGet_Bright_Start		_T(" --- Get_Bright_Start")
#define LGet_Image_Start		_T(" --- Get_Image_Start")
#define LGet_Dark_End			_T(" --- Get_Dark_End")
#define LGet_Bright_End			_T(" --- Get_Bright_End")
#define LGet_Image_End			_T(" --- Get_Image_End")
#define LGet_Dark_Cancel		_T(" --- Get_Dark_Cancel")
#define LGet_Bright_Cancel		_T(" --- Get_Bright_Cancel")
#define LGet_Image_Cancel		_T(" --- Get_Image_Cancel")
#define LSet_FPGA_Param			_T(" --- Set_FPGA_Param")
#define LSet_ROIC_PARAM			_T(" --- Set_ROIC_PARAM")
#define LACK_START				_T(" --- ACK_START")
#define LGet_FPGA_Param			_T(" --- Get_FPGA_Param")
#define LGet_ROIC_Param			_T(" --- Get_ROIC_Param")
#define LGet_Ver_Firm			_T(" --- Get_Ver_Firm")
#define LGet_Ver_FPGA			_T(" --- Get_Ver_FPGA")
#define LOffSet					_T(" --- OffSet_Done")
#define LGain_Calibration		_T(" --- Gain_Calibration_Done")
#define LBP_Correnction			_T(" --- BP_Correnction_Done")
#define LLine_Trigger_Selet		_T(" --- Line_Trigger_Selet")
#define LAuto_Trigger_Selet		_T(" --- Auto_Trigger_Selet")
#define LTimeout				_T(" --- Timeout")
#define CTRL_Invalid_Socket		_T(" --- CTRL_Invalid_Socket")
#define TCP_Invalid_Socket		_T(" --- TCP_Invalid_Socket")
#define Connect_Socket_Error	_T(" --- Socket_Connect_Error")
#define LAutoTriggerInit		_T(" --- AED_INITIALINZE")
#define LAutoTriggerReady		_T(" --- AED_READY")

#ifdef __cplusplus
extern "C" {
#endif

	// acquisition feedback record   
	typedef struct _tDLIB_CBR {
		int    rFlags,            // combination of cVDACQ_Fxxxx
			rType,             // cVDACQ_ETxxx
			rEvent,            // cVDACQ_Exxx
			rSocket;           // 0:no socket relation; otherwise socket's ID >0 
		TCHAR  rMsg[512];         // message (trace, wrn, err)
		int    rFrameWidth,       // full frame width
			rFrameHeight;      // full frame height
		UINT16 *rFrameBuffer;      // user supplied frame buffer "AFrameBuffer"
		int    rCaptureRows,      // # of received rows
			rCapturePercent;   // received data in percents
		int RouteFunc;
		void  *rUserCallBackProc, // user supplied "ACallBackProc"
			*rUserParam;        // user supplied "AUserParam"
		int    rAborted;          // 1: VDACQ_Abort -1:internally
		void  *rPacketData;       // pointer to received packet; usually it is nil  
		int rThread_Flag;
		HANDLE rThread;
	} tDLIB_CBRec;

	typedef struct _tVaU_ImgDim {
		int  // 32bit signed integer
			rFrameWidth,    // full frame width
			rFrameHeight,   // full frame height
			rImgCutLeft,    // cut left after rotation & flip 
			rImgCutTop,     // cut top after rotation & flip
			rImgCutRight,   // cut right after rotation & flip
			rImgCutBottom,  // cut bottom after rotation & flip
			rRotation,      // 0:none 1:CCW 2:CW
			rFlip;          // bit #0: horz, bit #1:vert 

							// calculated fields (filled by CalcStoredDim)
		int rStoredWidth,   // image width
			rStoredHeight; // image height
	} tVaU_ImgDim;

	typedef struct _tCalPar {
		int		rUseDark, rUseBright;
		int   rRadius;       // BP Å½»ö ¹üÀ§
		double   rDarkLoPerc, // Dark / Bright¿¡¼­ Á¤»ó ÇÈ¼¿¿¡ ÇØ´çÇÏ´Â ¹üÀ§ (%)
			rDarkHiPerc;
		double  rBrightLoPerc,
			rBrightHiPerc;
		int   rNumADC;      // ADC ¹× ROIC °³¼ö¿¡ µû¸¥ °¡·Î ¹æÇâ ºí·° °¹¼ö

							// Offset & Gain Calibration
		int bNegPxCompensation;
		int Tolerence;
		int DarkMaxLSB; // ÀÏ¹ÝÀûÀÎ Á¶°Ç¿¡¼­ Dark¿µ»óÀÇ ÃÖ°í LSB°ª (Á¤»óÇÈ¼¿)
		int OfsSatuationTH;
		int GainStatingPoint_X;
		int GainStatingPoint_Y;
	} tCalPar;

	typedef struct _tAcqPar {
		UINT32 ExpTime;
		int PreDelay, PostDelay;
		int RdyDelay, ExpDelay;
		int bAverageDark, nAverageSkip, nAverageTotal;
		int CalibFlag;
		int bNoSave;
	} tAcqPar;

	typedef struct _tXasParam {
		TCHAR IP_Addr[WCHAR_MAX_LENGTH];
		UINT DetModel = 0;
		tVaU_ImgDim ImgDim;
		//ÀÌÇÏ´Â XAS INI ³»¿ëÀÌ´Ù
		TCHAR Alias[WCHAR_MAX_LENGTH];
		//XAS¿¡ ÀúÀåµÇÁö¸¸ Detector Change, Parameter ¼³Á¤ º¯°æ ½Ã Set ÇÊ¿äÇÔ
		TCHAR DLibINI[WCHAR_MAX_LENGTH];
		TCHAR PathCal[WCHAR_MAX_LENGTH];
		TCHAR PathImg[WCHAR_MAX_LENGTH];
		int TrgMode = 0;
		int CalAlgorithm = 0;
		UINT32 WndTime = 0;
		UINT ExpDelay = 0;
		UINT RdyDelay = 0;
		UINT PreDelay = 0;
		UINT PostDelay = 0;
		tCalPar CalPar;
		// Flags
		int OfsCorection = 0;
		int GainCorrection = 0;
		int BPCorrection = 0;
		int Crop = 0;
		int SatuationMap = 0;
		// Last known
		TCHAR Acq_ExPath_FrameSrc[WCHAR_MAX_LENGTH];
		TCHAR Acq_ExPath_FileName[WCHAR_MAX_LENGTH];
		int AverageDark = 0;
		int TotalDark = 0;
		int SkipDark = 0;
		// Temporary (Only available in runtime)
		BOOL IsNewAdd = 0;
		int FrameSource = 0;
	} tXasParam;
	// callback procedure  
	typedef void(_stdcall *tDLIB_CBProc)(tDLIB_CBRec*);
	typedef void(_stdcall *tMsg_CBProc)(tMsg_CBRec*);
	// Function List
#if defined(DLIB_IMPLICIT_LINKING) || defined(DLIB_EXPORT)
	// #### Exclude from ExportList later
	DLIB_API int			_stdcall dGetIPAddr(TCHAR *pHostIP, int nArrSize);
	DLIB_API int			_stdcall dSetIPAddr(TCHAR *pHostIP, int nArrSize);
	DLIB_API int			_stdcall dGetCalibDir(TCHAR* pCalibPath, int nArrSize);
	DLIB_API int			_stdcall dSetCalibDir(TCHAR* pCalibPath);
	DLIB_API int			_stdcall dGetImgDim(tVaU_ImgDim* pImgDim);
	DLIB_API int			_stdcall dSetImgDim(tVaU_ImgDim* pImgDim);
	DLIB_API int			_stdcall dGetDetType(UINT &nDettype);
	DLIB_API int			_stdcall dSetDetType(UINT nDettype);
	DLIB_API int			_stdcall dSetDlibIniName(TCHAR* pFileName);
	DLIB_API int			_stdcall dSetTriggerMode(int nTrigger_Mode);
	DLIB_API int			_stdcall dGetModelList(int& nDM_Cnt, DM_List*&  pDM_List);
	DLIB_API int			_stdcall dSetCalParam(tCalPar* pCalPar);
	DLIB_API int			_stdcall dCropFrame(UINT16* pSrc, UINT16* pDst, tVaU_ImgDim* pImgDim);
	DLIB_API int			_stdcall dWriteDateTime(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
	DLIB_API int			_stdcall dSetMsgCallBackFunc(tMsg_CBProc nMsgCallbackProc, void *pParent);
	DLIB_API int			_stdcall dLastSelectedSvLd(int &lastSelected, int Method);
	DLIB_API int			_stdcall dGetDetCount(CString AppIniPath);
	DLIB_API int			_stdcall dAppInitialize(tXasParam*& pItem, int Method, int &DetCnt, int &LastSelected, CString AppIniPath);
	DLIB_API int			_stdcall dAppIniSvLd(tXasParam*& pItem, int Method, int DetCount, CString BasePath);
	DLIB_API int			_stdcall dDetInitialize(CString DetIniPath, tXasParam*& p_DlgParam, int DetCount);
	DLIB_API int			_stdcall dClose();
	DLIB_API int			_stdcall dAbort();
	DLIB_API int			_stdcall dSendReadyIn();
	DLIB_API int			_stdcall dCheckCalibrationSet(TCHAR* pCalibPath, int nCalFlag);
	DLIB_API int			_stdcall dGetImage(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar = nullptr, int bPreview = 0);
	DLIB_API int			_stdcall dSendPacket(void* Pkt);
	DLIB_API int			_stdcall dSendCommand(tDLIB_CBRec *ACallBackRec, DWORD ACommand, void* Pkt = nullptr, int Size = 0);
	DLIB_API tDLIB_CBRec*	_stdcall dConnect(int AFlags, tDLIB_CBProc AUserCallBackProc, void *AUserParam, UINT16* AFrameBuffer, int AModeNumber);
	DLIB_API int			_stdcall dGetPingStatus();
	DLIB_API int			_stdcall dModeChange(tDLIB_CBProc AUserCallBackProc, void *AUserParam, int nTrgMode);
	DLIB_API int			_stdcall dGetInfo(tDLIB_CBProc AUserCallBackProc, void *AUserParam, int inf);
	DLIB_API int			_stdcall dEditIniFile(tXasParam*& p_DlgParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
	DLIB_API int			_stdcall dChangeDetector(tXasParam*& p_DlgParam, int p_Index, CString p_DlibIniPath);
	DLIB_API int			_stdcall dGetDlibParamInfo(tXasParam*& p_DlgParam, int p_Index);
	DLIB_API int			_stdcall dDetIniSvLd(CString DetIniPath, int flagSect, unsigned int Method, int TrigMode);
	DLIB_API tDLIB_CBRec*	_stdcall dPreprocessing(int AFlags, tDLIB_CBProc AUserCallBackProc, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);

#else
	typedef struct {
		HINSTANCE rHDLL; // the library's handle
						 // general UI and logs //
		int(_stdcall *dGetIPAddr)				(TCHAR *pHostIP, int nArrSize);
		int(_stdcall *dSetIPAddr)				(TCHAR *pHostIP, int nArrSize);
		int(_stdcall *dGetCalibDir)			(TCHAR *pCalibPath, int nArrSize);
		int(_stdcall *dSetCalibDir)			(TCHAR *pCalibPath);
		int(_stdcall *dGetDetType)				(UINT &nDettype);
		int(_stdcall *dSetDetType)				(UINT nDettype);
		int(_stdcall *dGetModelList)			(int& nDM_Cnt, DM_List*&  pDM_List);
		int(_stdcall *dWriteDateTime)			(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
		int(_stdcall *dCropFrame)				(UINT16* pSrc, UINT16* pDst, tVaU_ImgDim* pImgDim);
		int(_stdcall *dSetMsgCallBackFunc)		(tMsg_CBProc pUserCBP_DlibMessage, void *pParent);
		int(_stdcall *dCheckCalibrationSet)	(TCHAR* pCalibPath, int nFlags);
		int(_stdcall *dAppInitialize)			(tXasParam*& pXasParam, int ModeFlag, int &DetCnt, int &LastSelected, CString AppIniPath);
		int(_stdcall *dAppIniSvLd)				(tXasParam*& pXasParam, int ModeFlag, int DetCnt, CString BasePath);
		int(_stdcall *dDetInitialize)			(CString DetIniPath, tXasParam*& pXasParam, int DetCount);
		int(_stdcall *dDetIniSvLd)				(CString DetIniPath, int flagSect, unsigned int Method, int TrigMode);
		int(_stdcall *dEditIniFile)			(tXasParam*& pXasParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
		int(_stdcall *dChangeDetector)			(tXasParam*& pXasParam, int p_Index, CString p_DlibIniPath);
		int(_stdcall *dAbort)					();
		int(_stdcall *dGetPingStatus)			();
		int(_stdcall *dSendReadyIn)			();
		int(_stdcall *dGetImage)				(tDLIB_CBProc pUserCBP_Acquisition, void *pAUserParam, tAcqPar* pAcqPar, int nPreview);
		int(_stdcall *dClose)					();
		int(_stdcall *dModeChange)				(tDLIB_CBProc pUserCBP_ModeChange, void *AUserParam, int nTrgMode);
		tDLIB_CBRec*(_stdcall *dPreprocessing)			(int AFlags, tDLIB_CBProc pUserCBP_Preprocessing, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);

	} tDlib_InterfaceRec;

	BOOL DLib_MapDLL(const TCHAR *ADllFName, tDlib_InterfaceRec *AIntfRec);
	void DLib_ReleaseDLL(tDlib_InterfaceRec *AIntfRec);
#endif

#ifdef __cplusplus
};
#endif



//#pragma once
//#include "stdafx.h"
//#ifdef DLIB_EXPORT
//#define DLIB_API __declspec(dllexport)
//#else
//#define DLIB_API __declspec(dllimport)
//#endif 
//
//#define WCHAR_MAX_LENGTH 2048
//#define DLIB_PATH _T("C:\\XAS\\Dlib.dll")
//
//typedef enum _e_Tilt_Info {
//
//	TILT_Z_ODER = 0,     // ¼öÆòÀ¸·Î ³õÀÎ °æ¿ì
//
//	TILT_TOP = 1,    // ¼öÁ÷ »óÅÂ Top
//
//	TILT_BOTTOM = 2,    // ¼öÁ÷ »óÅÂ Bottom
//
//	TILT_LEFT = 3,    // ¼öÁ÷ »óÅÂ Left
//
//	TILT_RIGHT = 4,    // ¼öÁ÷ »óÅÂ Right
//
//} TILT_INFO;
//
//typedef struct _tPacket {
//	INT32 rStatus;
//	UINT16 rData[512];
//} tPacket;
//
//typedef struct _tDM_List {
//	wchar_t rName[1024];
//	UINT16 rValue;
//} DM_List;
//
//typedef struct _tMsg_CBRec {
//	int aDRStatus;
//	TCHAR  logMsg[WCHAR_MAX_LENGTH];
//	void *aUserParam;
//	void  *aUserCallBackProc;
//} tMsg_CBRec;
//
//#define WCHAR_MAX_LENGTH 2048
//
//#define FLAG_GENE	0x01
//#define FLAG_FPGA	0x02
//#define FLAG_ROIC	0x04
//#define FLAG_DETTYPE 0x08
//#define FLAG_FPGA_ROIC FLAG_FPGA|FLAG_ROIC
//#define FLAG_ALL	FLAG_GENE | FLAG_FPGA | FLAG_ROIC
//
//// ----- Acquisition Flag -----
//#define AF_OfsCorrection	0x0001
//#define AF_GainCorrection	0x0002
//#define AF_BPCorrection		0x0004
//#define AF_SaturationMap	0x0008
//
//// ----- New Call Back Event
//#define NETWSAErr				1	
//#define NErr_Abort				2	
//#define NErr_Capture			3		
//#define NTrace_Start			4
//#define NTrace_Close			5		
//#define NTrace_CapturePerc		6
//#define NTrace_AvrtDark			7
//// ----- Callback Events -----
//#define DS_DisConnect	0
//#define DS_Connect		1
//#define DS_Busy			2
//#define DS_Ready		3
//#define DS_GSensor		4
//#define DS_LogMsg		5
//// Event Types
//#define ETTrace			1
//#define ETErr			2
//#define ETAck			3
//#define ESockErr		4
//// ----- Version Info Flag -----
//#define FW_Version		0
//#define FPGA_Version	1
//#define DET_Temperature	2
//// Events
//#define EAbort						0x00010001
//#define EClose						0x00010002
//#define ECapture					0x00010003
//#define ECapturePerc				0x00010004
//#define ECaptureRecv				0x00010005
//#define EAck_Start					0x00010006
//#define EAck_EParam_FPGA			0x00020001
//#define EAck_EParam_ROIC			0x00020002
//#define EAck_Ver_Firmware			0x00020003
//#define EAck_Ver_FPGA				0x00020004
//#define EAck_TimeOut				0x00020005
//#define EAck_Det_Tempreature		0x00020006
//
//
//// ----- Eorrocode -----
//#define DLIB_OK							000
//#define DLIB_GetFromDll_Error			101
//#define DLIB_SetToDll_Error				102
//#define DLIB_GetTime_Error				103
//#define DLIB_InvalidRange_Error			104
//#define DLIB_Initialize_Error			105
//#define DLIB_NullPtr_Error				106
//#define DLIB_CREATE_SOCKET_ERROR		107
//#define DLIB_CONNECT_SOCKET_ERROR		108
//#define DLIB_INVALID_SOCKET_ERROR		109
//#define DLIB_RECV_TIMEOUT				110
//#define DLIB_CANCEL						111
//#define DLIB_Detector_Working			112
//
//#define LProgram_Starting		_T(" --- Program_Starting")
//#define LProgram_End			_T(" --- Program_End")
//#define LGet_Dark_Start			_T(" --- Get_Dark_Start")
//#define LGet_Bright_Start		_T(" --- Get_Bright_Start")
//#define LGet_Image_Start		_T(" --- Get_Image_Start")
//#define LGet_Dark_End			_T(" --- Get_Dark_End")
//#define LGet_Bright_End			_T(" --- Get_Bright_End")
//#define LGet_Image_End			_T(" --- Get_Image_End")
//#define LGet_Dark_Cancel		_T(" --- Get_Dark_Cancel")
//#define LGet_Bright_Cancel		_T(" --- Get_Bright_Cancel")
//#define LGet_Image_Cancel		_T(" --- Get_Image_Cancel")
//#define LSet_FPGA_Param			_T(" --- Set_FPGA_Param")
//#define LSet_ROIC_PARAM			_T(" --- Set_ROIC_PARAM")
//#define LGet_FPGA_Param			_T(" --- Get_FPGA_Param")
//#define LGet_ROIC_Param			_T(" --- Get_ROIC_Param")
//#define LGet_Ver_Firm			_T(" --- Get_Ver_Firm")
//#define LGet_Ver_FPGA			_T(" --- Get_Ver_FPGA")
//#define LOffSet					_T(" --- OffSet_Done")
//#define LGain_Calibration		_T(" --- Gain_Calibration_Done")
//#define LBP_Correnction			_T(" --- BP_Correnction_Done")
//#define LLine_Trigger_Selet		_T(" --- Line_Trigger_Selet")
//#define LAuto_Trigger_Selet		_T(" --- Auto_Trigger_Selet")
//#define LTimeout				_T(" --- Timeout")
//#define CTRL_Invalid_Socket		_T(" --- CTRL_Invalid_Socket")
//#define TCP_Invalid_Socket		_T(" --- Data_Invalid_Socket")
//#define Connect_Socket_Error	_T(" --- Socket_Connect_Error")
//#define LAutoTriggerInit		_T(" --- AED_INITIALINZE")
//#define LAutoTriggerReady		_T(" --- AED_READY")
//#define LGet_Det_Temperature	_T(" --- Get_Det_Temperature")
//
//
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//	// acquisition feedback record   
//	typedef struct _tDLIB_CBR {
//		int    rFlags,            // combination of cVDACQ_Fxxxx
//			rType,             // cVDACQ_ETxxx
//			rEvent,            // cVDACQ_Exxx
//			rSocket;           // 0:no socket relation; otherwise socket's ID >0 
//		TCHAR  rMsg[512];         // message (trace, wrn, err)
//		int    rFrameWidth,       // full frame width
//			rFrameHeight;      // full frame height
//		UINT16 *rFrameBuffer;      // user supplied frame buffer "AFrameBuffer"
//		int    rCaptureRows,      // # of received rows
//			rCapturePercent;   // received data in percents
//		int RouteFunc;
//		void  *rUserCallBackProc, // user supplied "ACallBackProc"
//			*rUserParam;        // user supplied "AUserParam"
//		int    rAborted;          // 1: VDACQ_Abort -1:internally
//		void  *rPacketData;       // pointer to received packet; usually it is nil  
//		int rThread_Flag;
//		HANDLE rThread;
//	} tDLIB_CBRec;
//
//	typedef struct _tVaU_ImgDim {
//		int  // 32bit signed integer
//			rFrameWidth,    // full frame width
//			rFrameHeight,   // full frame height
//			rImgCutLeft,    // cut left after rotation & flip 
//			rImgCutTop,     // cut top after rotation & flip
//			rImgCutRight,   // cut right after rotation & flip
//			rImgCutBottom,  // cut bottom after rotation & flip
//			rRotation,      // 1:Top 2:Bottom 3:Left 4:Right
//			rFlip;          // bit #0: horz, bit #1:vert 
//
//							// calculated fields (filled by CalcStoredDim)
//		int rStoredWidth,   // image width
//			rStoredHeight; // image height
//	} tVaU_ImgDim;
//
//	typedef struct _tCalPar {
//		int rUseDark, rUseBright;
//		int   rRadius;       // BP Å½»ö ¹üÀ§
//		double   rDarkLoPerc, // Dark / Bright¿¡¼­ Á¤»ó ÇÈ¼¿¿¡ ÇØ´çÇÏ´Â ¹üÀ§ (%)
//			rDarkHiPerc;
//		double rBrightLoPerc,
//			rBrightHiPerc;
//		int   rNumADC;      // ADC ¹× ROIC °³¼ö¿¡ µû¸¥ °¡·Î ¹æÇâ ºí·° °¹¼ö
//
//							// Offset & Gain Calibration
//		int bNegPxCompensation;
//		int Tolerence;
//		int DarkMaxLSB; // ÀÏ¹ÝÀûÀÎ Á¶°Ç¿¡¼­ Dark¿µ»óÀÇ ÃÖ°í LSB°ª (Á¤»óÇÈ¼¿)
//		int OfsSatuationTH;
//		int GainStatingPoint_X;
//		int GainStatingPoint_Y;
//		int OfsSatuationTH_16;
//		int GridFilter_On;
//	} tCalPar;
//
//	typedef struct _tAcqPar {
//		UINT32 ExpTime;
//		int PreDelay, PostDelay;
//		int RdyDelay, ExpDelay;
//		int bAverageDark, nAverageSkip, nAverageTotal;
//		int CalibFlag;
//		int bNoSave;
//	} tAcqPar;
//
//	typedef struct _tXasParam {
//		//IP,DetModel,ImgDimÀº ½ÇÁ¦ Dlib Ini¿¡ ÀúÀåµÊ
//		//RD¸¦ ÇÏ·Á¸é Dlib Ini¸¦ ÀÐ¾î¾ßÇÔ
//		TCHAR IP_Addr[WCHAR_MAX_LENGTH] = { 0 };
//		UINT DetModel = 0;
//		tVaU_ImgDim ImgDim = { 0 };
//
//		//ÀÌÇÏ´Â XAS INI ³»¿ëÀÌ´Ù
//		TCHAR Alias[WCHAR_MAX_LENGTH] = { 0 };
//		//XAS¿¡ ÀúÀåµÇÁö¸¸ Detector Change, Parameter ¼³Á¤ º¯°æ ½Ã Set ÇÊ¿äÇÔ
//		TCHAR DLibINI[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR PathCal[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR PathImg[WCHAR_MAX_LENGTH] = { 0 };
//		int TrgMode = 0;
//		int CalAlgorithm = 0;
//		UINT32 WndTime = 0;
//		UINT ExpDelay = 0;
//		UINT RdyDelay = 0;
//		UINT PreDelay = 0;
//		UINT PostDelay = 0;
//		tCalPar CalPar = { 0 };
//		// Flags
//		int OfsCorection = 0;
//		int GainCorrection = 0;
//		int BPCorrection = 0;
//		int Crop = 0;
//		int SaturationMap = 0;
//		// Last known
//		TCHAR Acq_ExPath_FrameSrc[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR Acq_ExPath_FileName[WCHAR_MAX_LENGTH] = { 0 };
//		int AverageDark = 0;
//		int TotalDark = 0;
//		int SkipDark = 0;
//		// Temporary (Only available in runtime)
//		BOOL IsNewAdd = 0;
//		int FrameSource = 0;
//	} tXasParam;
//	// callback procedure  
//	typedef void(_stdcall *tDLIB_CBProc)(tDLIB_CBRec*);
//	typedef void(_stdcall *tMsg_CBProc)(tMsg_CBRec*);
//	// Function List
//#if defined(DLIB_IMPLICIT_LINKING) || defined(DLIB_EXPORT)
//	// #### Exclude from ExportList later
//	DLIB_API int _stdcall dGetIPAddr(TCHAR *pHostIP, int nArrSize);
//	DLIB_API int _stdcall dSetIPAddr(TCHAR *pHostIP, int nArrSize);
//	DLIB_API int _stdcall dGetCalibDir(TCHAR* pCalibPath, int nArrSize);
//	DLIB_API int _stdcall dSetCalibDir(TCHAR* pCalibPath);
//	DLIB_API int _stdcall dGetDetType(UINT &nDettype);
//	DLIB_API int _stdcall dSetDetType(UINT nDettype);
//	DLIB_API int _stdcall dGetModelList(int& nDM_Cnt, DM_List*&  pDM_List);
//	DLIB_API int _stdcall dWriteDateTime(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
//	DLIB_API int _stdcall dCropFrame(UINT16* Src, UINT16* Dst, tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetMsgCallBackFunc(tMsg_CBProc nMsgCallbackProc, void *pParent);
//	DLIB_API int _stdcall dCheckCalibrationSet(TCHAR* calPath, int argFlag);
//	DLIB_API int _stdcall dAppInitialize(tXasParam*& pItem, int Method, int &DetCnt, int &LastSelected, CString AppIniPath);
//	DLIB_API int _stdcall dAppIniSvLd(tXasParam*& pItem, int Method, int DetCount, CString BasePath);
//	DLIB_API int _stdcall dDetInitialize(CString DetIniPath, tXasParam*& p_DlgParam, int DetCount);
//	DLIB_API int _stdcall dEditIniFile(tXasParam*& p_DlgParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
//	DLIB_API int _stdcall dChangeDetector(tXasParam*& p_DlgParam, int p_Index, CString p_DlibIniPath);
//	DLIB_API int _stdcall dAbort(void);
//	DLIB_API int _stdcall dGetPingStatus();
//	DLIB_API int _stdcall dSendReadyIn(void);
//	DLIB_API int _stdcall dGetInfo(tDLIB_CBProc pUserCBP_GetInfo, void *AUserParam, int inf);
//	DLIB_API int _stdcall dGetImage(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar = nullptr, int bPreview = 0);
//	DLIB_API int _stdcall dClose();
//	DLIB_API int _stdcall dModeChange(tDLIB_CBProc AUserCallBackProc, void *AUserParam, int nTrgMode);
//	DLIB_API tDLIB_CBRec* _stdcall  dPreprocessing(int AFlags, tDLIB_CBProc AUserCallBackProc, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);
//
//	DLIB_API int _stdcall dGetImgDim(tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetImgDim(tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetDlibIniName(TCHAR* fname);
//	DLIB_API int _stdcall dSetTriggerMode(int TrigMode);
//	DLIB_API int _stdcall dSetCalParam(tCalPar* pCalPar);
//	DLIB_API int _stdcall dLastSelectedSvLd(int &lastSelected, int Method);
//	DLIB_API int _stdcall dGetDetCount(CString XasIniPath);
//	DLIB_API int _stdcall dDetIniSvLd(CString DetIniPath, int flagSect, unsigned int Method, int Tmode_num);
//	DLIB_API int _stdcall dSendPacket(void* Pkt);
//	DLIB_API int _stdcall dSendCommand(tDLIB_CBRec *ACallBackRec, DWORD ACommand, void* Pkt = nullptr, int Size = 0);
//	DLIB_API int _stdcall dOpen_ROICSetting(void);
//	DLIB_API int _stdcall dOpen_FPGASetting(void);
//	DLIB_API tDLIB_CBRec* _stdcall	dConnect(int AFlags, tDLIB_CBProc AUserCallBackProc, void *AUserParam, UINT16* AFrameBuffer, int AModeNumber);
//	DLIB_API int _stdcall dGenerateCalSet(void);
//	DLIB_API int _stdcall dGenerateBPM(void);
//	DLIB_API int _stdcall dGetDark(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//	DLIB_API int _stdcall dGetBright(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//	DLIB_API int _stdcall dGetMedian(int NumPixel, unsigned short* Buf, int Except = 15);
//	DLIB_API int _stdcall dLoadFPGASettingValue(UINT &AED_TH, UINT &Pos_TH, UINT &Nega_TH, BOOL &En_16Bit);
//	DLIB_API int _stdcall dSetFPGASettingValue(UINT AED_TH, UINT Pos_TH, UINT Nega_TH, BOOL &En_16Bit, tDLIB_CBProc AUserCallBackProc, void *AUserParam);
//	DLIB_API int _stdcall dGetDlibParamInfo(tXasParam *& p_DlgParam, int p_Index);
//	DLIB_API int _stdcall dGetAverage(int NumPixel, unsigned short* Buf);
//	DLIB_API int _stdcall dRotateFrame(int nRotate, int& Height, int &Width, UINT16* Frame);
//
//#else
//	typedef struct {
//		HINSTANCE rHDLL; // the library's handle
//						 // general UI and logs //
//		int(_stdcall *dGetIPAddr)					(TCHAR *pHostIP, int nArrSize);
//		int(_stdcall *dSetIPAddr)					(TCHAR *pHostIP, int nArrSize);
//		int(_stdcall *dGetCalibDir)					(TCHAR* pCalibPath, int nArrSize);
//		int(_stdcall *dSetCalibDir)					(TCHAR* pCalibPath);
//		int(_stdcall *dGetDetType)					(UINT &nDettype);
//		int(_stdcall *dSetDetType)					(UINT nDettype);
//		int(_stdcall *dGetModelList)				(int& nDM_Cnt, DM_List*&  pDM_List);
//		int(_stdcall *dWriteDateTime)				(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
//		int(_stdcall *dCropFrame)					(UINT16* pSrc, UINT16* pDst, tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetMsgCallBackFunc)			(tMsg_CBProc pUserCBP_DlibMessage, void *pParent);
//		int(_stdcall *dCheckCalibrationSet)			(TCHAR* pCalibPath, int nFlags);
//		int(_stdcall *dAppInitialize)				(tXasParam*& pXasParam, int ModeFlag, int &DetCnt, int &LastSelected, CString AppIniPath);
//		int(_stdcall *dAppIniSvLd)					(tXasParam*& pXasParam, int ModeFlag, int DetCnt, CString BasePath);
//		int(_stdcall *dDetInitialize)				(CString DetIniPath, tXasParam*& pXasParam, int DetCount);
//		int(_stdcall *dEditIniFile)					(tXasParam*& pXasParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
//		int(_stdcall *dChangeDetector)				(tXasParam*& pXasParam, int p_Index, CString p_DlibIniPath);
//		int(_stdcall *dAbort)						();
//		int(_stdcall *dGetPingStatus)				();
//		int(_stdcall *dSendReadyIn)					();
//		int(_stdcall *dGetInfo)						(tDLIB_CBProc pUserCBP_GetInfo, void *AUserParam, int inf);
//		int(_stdcall *dGetImage)					(tDLIB_CBProc pUserCBP_Acquisition, void *pAUserParam, tAcqPar* pAcqPar, int nPreview);
//		int(_stdcall *dClose)						();
//		int(_stdcall *dModeChange)					(tDLIB_CBProc pUserCBP_ModeChange, void *AUserParam, int nTrgMode);
//		tDLIB_CBRec*(_stdcall *dPreprocessing)		(int AFlags, tDLIB_CBProc pUserCBP_Preprocessing, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);
//		//XAS
//		int(_stdcall *dGetImgDim)					(tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetImgDim)					(tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetDlibIniName)				(TCHAR* fname);
//		int(_stdcall *dSetTriggerMode)				(int TrigMode);
//		int(_stdcall *dSetCalParam)					(tCalPar* pCalPar);
//		int(_stdcall *dLastSelectedSvLd)			(int &lastSelected, int Method);
//		int(_stdcall *dGetDetCount)					(CString XasIniPath);
//		int(_stdcall *dDetIniSvLd)					(CString DetIniPath, int flagSect, unsigned int Method, int Tmode_num);
//		int(_stdcall *dSendPacket)					(void* Pkt);
//		int(_stdcall *dSendCommand)					(tDLIB_CBRec *ACallBackRec, DWORD ACommand, void* Pkt, int Size);
//		int(_stdcall *dOpen_ROICSetting)			(void);
//		int(_stdcall *dOpen_FPGASetting)			(void);
//		tDLIB_CBRec*(_stdcall *dConnect)			(int AFlags, tDLIB_CBProc AUserCallBackProc, void *AUserParam, UINT16* AFrameBuffer, int AModeNumber);
//		int(_stdcall *dGenerateCalSet)				(void);
//		int(_stdcall *dGenerateBPM)					(void);
//		int(_stdcall *dGetDark)						(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//		int(_stdcall *dGetBright)					(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//		int(_stdcall *dGetMedian)					(int NumPixel, unsigned short* Buf, int Except);
//		int(_stdcall *dGetAverage)					(int NumPixel, unsigned short* Buf);
//		int(_stdcall *dLoadFPGASettingValue)		(UINT &AED_TH, UINT &Pos_TH, UINT &Nega_TH, BOOL &En_16Bit);
//		int(_stdcall *dSetFPGASettingValue)			(UINT AED_TH, UINT Pos_TH, UINT Nega_TH, BOOL &En_16Bit, tDLIB_CBProc AUserCallBackProc, void *AUserParam);
//		int(_stdcall *dGetDlibParamInfo)			(tXasParam *& p_DlgParam, int p_Index);
//		int(_stdcall *dRotateFrame)					(int nRotate, int& Height, int& Width, UINT16* Frame);
//	} tDlib_InterfaceRec;
//
//	BOOL DLib_MapDLL(const TCHAR *ADllFName, tDlib_InterfaceRec *AIntfRec);
//	void DLib_ReleaseDLL(tDlib_InterfaceRec *AIntfRec);
//#endif
//
//#ifdef __cplusplus
//};
//#endif



//#pragma once
//#include "stdafx.h"
//#ifdef DLIB_EXPORT
//#define DLIB_API __declspec(dllexport)
//#else
//#define DLIB_API __declspec(dllimport)
//#endif 
//
//#define WCHAR_MAX_LENGTH 2048
//#define DLIB_PATH _T("C:\\XAS\\Dlib.dll")
//
//typedef enum _e_Tilt_Info {
//
//	TILT_Z_ODER = 0,     // ¼öÆòÀ¸·Î ³õÀÎ °æ¿ì
//
//	TILT_TOP = 1,    // ¼öÁ÷ »óÅÂ Top
//
//	TILT_BOTTOM = 2,    // ¼öÁ÷ »óÅÂ Bottom
//
//	TILT_LEFT = 3,    // ¼öÁ÷ »óÅÂ Left
//
//	TILT_RIGHT = 4,    // ¼öÁ÷ »óÅÂ Right
//
//} TILT_INFO;
//
//typedef struct _tPacket {
//	INT32 rStatus;
//	UINT16 rData[512];
//} tPacket;
//
//typedef struct _tDM_List {
//	wchar_t rName[1024];
//	UINT16 rValue;
//} DM_List;
//
//typedef struct _tMsg_CBRec {
//	int aDRStatus;
//	TCHAR  logMsg[WCHAR_MAX_LENGTH];
//	void *aUserParam;
//	void  *aUserCallBackProc;
//} tMsg_CBRec;
//
//#define WCHAR_MAX_LENGTH 2048
//
//#define FLAG_GENE	0x01
//#define FLAG_FPGA	0x02
//#define FLAG_ROIC	0x04
//#define FLAG_DETTYPE 0x08
//#define FLAG_FPGA_ROIC FLAG_FPGA|FLAG_ROIC
//#define FLAG_ALL	FLAG_GENE | FLAG_FPGA | FLAG_ROIC
//
//// ----- Acquisition Flag -----
//#define AF_OfsCorrection	0x0001
//#define AF_GainCorrection	0x0002
//#define AF_BPCorrection		0x0004
//#define AF_SaturationMap	0x0008
//
//// ----- New Call Back Event
//#define NETWSAErr				1	
//#define NErr_Abort				2	
//#define NErr_Capture			3		
//#define NTrace_Start			4
//#define NTrace_Close			5		
//#define NTrace_CapturePerc		6
//#define NTrace_AvrtDark			7
//// ----- Callback Events -----
//#define DS_DisConnect	0
//#define DS_Connect		1
//#define DS_Busy			2
//#define DS_Ready		3
//#define DS_GSensor		4
//#define DS_LogMsg		5
//// Event Types
//#define ETTrace			1
//#define ETErr			2
//#define ETAck			3
//#define ESockErr		4
//// ----- Version Info Flag -----
//#define FW_Version		0
//#define FPGA_Version	1
//#define DET_Temperature	2
//// Events
//#define EAbort						0x00010001
//#define EClose						0x00010002
//#define ECapture					0x00010003
//#define ECapturePerc				0x00010004
//#define ECaptureRecv				0x00010005
//#define EAck_Start					0x00010006
//#define EAck_EParam_FPGA			0x00020001
//#define EAck_EParam_ROIC			0x00020002
//#define EAck_Ver_Firmware			0x00020003
//#define EAck_Ver_FPGA				0x00020004
//#define EAck_TimeOut				0x00020005
//#define EAck_Det_Tempreature		0x00020006
//
//
//// ----- Eorrocode -----
//#define DLIB_OK							000
//#define DLIB_GetFromDll_Error			101
//#define DLIB_SetToDll_Error				102
//#define DLIB_GetTime_Error				103
//#define DLIB_InvalidRange_Error			104
//#define DLIB_Initialize_Error			105
//#define DLIB_NullPtr_Error				106
//#define DLIB_CREATE_SOCKET_ERROR		107
//#define DLIB_CONNECT_SOCKET_ERROR		108
//#define DLIB_INVALID_SOCKET_ERROR		109
//#define DLIB_RECV_TIMEOUT				110
//#define DLIB_CANCEL						111
//#define DLIB_Detector_Working			112
//
//#define LProgram_Starting		_T(" --- Program_Starting")
//#define LProgram_End			_T(" --- Program_End")
//#define LGet_Dark_Start			_T(" --- Get_Dark_Start")
//#define LGet_Bright_Start		_T(" --- Get_Bright_Start")
//#define LGet_Image_Start		_T(" --- Get_Image_Start")
//#define LGet_Dark_End			_T(" --- Get_Dark_End")
//#define LGet_Bright_End			_T(" --- Get_Bright_End")
//#define LGet_Image_End			_T(" --- Get_Image_End")
//#define LGet_Dark_Cancel		_T(" --- Get_Dark_Cancel")
//#define LGet_Bright_Cancel		_T(" --- Get_Bright_Cancel")
//#define LGet_Image_Cancel		_T(" --- Get_Image_Cancel")
//#define LSet_FPGA_Param			_T(" --- Set_FPGA_Param")
//#define LSet_ROIC_PARAM			_T(" --- Set_ROIC_PARAM")
//#define LGet_FPGA_Param			_T(" --- Get_FPGA_Param")
//#define LGet_ROIC_Param			_T(" --- Get_ROIC_Param")
//#define LGet_Ver_Firm			_T(" --- Get_Ver_Firm")
//#define LGet_Ver_FPGA			_T(" --- Get_Ver_FPGA")
//#define LOffSet					_T(" --- OffSet_Done")
//#define LGain_Calibration		_T(" --- Gain_Calibration_Done")
//#define LBP_Correnction			_T(" --- BP_Correnction_Done")
//#define LLine_Trigger_Selet		_T(" --- Line_Trigger_Selet")
//#define LAuto_Trigger_Selet		_T(" --- Auto_Trigger_Selet")
//#define LTimeout				_T(" --- Timeout")
//#define CTRL_Invalid_Socket		_T(" --- CTRL_Invalid_Socket")
//#define TCP_Invalid_Socket		_T(" --- Data_Invalid_Socket")
//#define Connect_Socket_Error	_T(" --- Socket_Connect_Error")
//#define LAutoTriggerInit		_T(" --- AED_INITIALINZE")
//#define LAutoTriggerReady		_T(" --- AED_READY")
//#define LGet_Det_Temperature	_T(" --- Get_Det_Temperature")
//
//
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//	// acquisition feedback record   
//	typedef struct _tDLIB_CBR {
//		int    rFlags,            // combination of cVDACQ_Fxxxx
//			rType,             // cVDACQ_ETxxx
//			rEvent,            // cVDACQ_Exxx
//			rSocket;           // 0:no socket relation; otherwise socket's ID >0 
//		TCHAR  rMsg[512];         // message (trace, wrn, err)
//		int    rFrameWidth,       // full frame width
//			rFrameHeight;      // full frame height
//		UINT16 *rFrameBuffer;      // user supplied frame buffer "AFrameBuffer"
//		int    rCaptureRows,      // # of received rows
//			rCapturePercent;   // received data in percents
//		int RouteFunc;
//		void  *rUserCallBackProc, // user supplied "ACallBackProc"
//			*rUserParam;        // user supplied "AUserParam"
//		int    rAborted;          // 1: VDACQ_Abort -1:internally
//		void  *rPacketData;       // pointer to received packet; usually it is nil  
//		int rThread_Flag;
//		HANDLE rThread;
//	} tDLIB_CBRec;
//
//	typedef struct _tVaU_ImgDim {
//		int  // 32bit signed integer
//			rFrameWidth,    // full frame width
//			rFrameHeight,   // full frame height
//			rImgCutLeft,    // cut left after rotation & flip 
//			rImgCutTop,     // cut top after rotation & flip
//			rImgCutRight,   // cut right after rotation & flip
//			rImgCutBottom,  // cut bottom after rotation & flip
//			rRotation,      // 1:Top 2:Bottom 3:Left 4:Right
//			rFlip;          // bit #0: horz, bit #1:vert 
//
//		// calculated fields (filled by CalcStoredDim)
//		int rStoredWidth,   // image width
//			rStoredHeight; // image height
//	} tVaU_ImgDim;
//
//	typedef struct _tCalPar {
//		int rUseDark, rUseBright;
//		int   rRadius;       // BP Å½»ö ¹üÀ§
//		double   rDarkLoPerc, // Dark / Bright¿¡¼­ Á¤»ó ÇÈ¼¿¿¡ ÇØ´çÇÏ´Â ¹üÀ§ (%)
//			rDarkHiPerc;
//		double rBrightLoPerc,
//			rBrightHiPerc;
//		int   rNumADC;      // ADC ¹× ROIC °³¼ö¿¡ µû¸¥ °¡·Î ¹æÇâ ºí·° °¹¼ö
//
//		// Offset & Gain Calibration
//		int bNegPxCompensation;
//		int Tolerence;
//		int DarkMaxLSB; // ÀÏ¹ÝÀûÀÎ Á¶°Ç¿¡¼­ Dark¿µ»óÀÇ ÃÖ°í LSB°ª (Á¤»óÇÈ¼¿)
//		int OfsSatuationTH;
//		int GainStatingPoint_X;
//		int GainStatingPoint_Y;
//		int OfsSatuationTH_16;
//		int GridFilter_On;
//	} tCalPar;
//
//	typedef struct _tAcqPar {
//		UINT32 ExpTime;
//		int PreDelay, PostDelay;
//		int RdyDelay, ExpDelay;
//		int bAverageDark, nAverageSkip, nAverageTotal;
//		int CalibFlag;
//		int bNoSave;
//	} tAcqPar;
//
//	typedef struct _tXasParam {
//		//IP,DetModel,ImgDimÀº ½ÇÁ¦ Dlib Ini¿¡ ÀúÀåµÊ
//		//RD¸¦ ÇÏ·Á¸é Dlib Ini¸¦ ÀÐ¾î¾ßÇÔ
//		TCHAR IP_Addr[WCHAR_MAX_LENGTH] = { 0 };
//		UINT DetModel = 0;
//		tVaU_ImgDim ImgDim = { 0 };
//
//		//ÀÌÇÏ´Â XAS INI ³»¿ëÀÌ´Ù
//		TCHAR Alias[WCHAR_MAX_LENGTH] = { 0 };
//		//XAS¿¡ ÀúÀåµÇÁö¸¸ Detector Change, Parameter ¼³Á¤ º¯°æ ½Ã Set ÇÊ¿äÇÔ
//		TCHAR DLibINI[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR PathCal[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR PathImg[WCHAR_MAX_LENGTH] = { 0 };
//		int TrgMode = 0;
//		int CalAlgorithm = 0;
//		UINT32 WndTime = 0;
//		UINT ExpDelay = 0;
//		UINT RdyDelay = 0;
//		UINT PreDelay = 0;
//		UINT PostDelay = 0;
//		tCalPar CalPar = { 0 };
//		// Flags
//		int OfsCorection = 0;
//		int GainCorrection = 0;
//		int BPCorrection = 0;
//		int Crop = 0;
//		int SaturationMap = 0;
//		// Last known
//		TCHAR Acq_ExPath_FrameSrc[WCHAR_MAX_LENGTH] = { 0 };
//		TCHAR Acq_ExPath_FileName[WCHAR_MAX_LENGTH] = { 0 };
//		int AverageDark = 0;
//		int TotalDark = 0;
//		int SkipDark = 0;
//		// Temporary (Only available in runtime)
//		BOOL IsNewAdd = 0;
//		int FrameSource = 0;
//	} tXasParam;
//	// callback procedure  
//	typedef void(_stdcall *tDLIB_CBProc)(tDLIB_CBRec*);
//	typedef void(_stdcall *tMsg_CBProc)(tMsg_CBRec*);
//	// Function List
//#if defined(DLIB_IMPLICIT_LINKING) || defined(DLIB_EXPORT)
//	// #### Exclude from ExportList later
//	DLIB_API int _stdcall dGetIPAddr(TCHAR *pHostIP, int nArrSize);
//	DLIB_API int _stdcall dSetIPAddr(TCHAR *pHostIP, int nArrSize);
//	DLIB_API int _stdcall dGetCalibDir(TCHAR* pCalibPath, int nArrSize);
//	DLIB_API int _stdcall dSetCalibDir(TCHAR* pCalibPath);
//	DLIB_API int _stdcall dGetDetType(UINT &nDettype);
//	DLIB_API int _stdcall dSetDetType(UINT nDettype);
//	DLIB_API int _stdcall dGetModelList(int& nDM_Cnt, DM_List*&  pDM_List);
//	DLIB_API int _stdcall dWriteDateTime(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
//	DLIB_API int _stdcall dCropFrame(UINT16* Src, UINT16* Dst, tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetMsgCallBackFunc(tMsg_CBProc nMsgCallbackProc, void *pParent);
//	DLIB_API int _stdcall dCheckCalibrationSet(TCHAR* calPath, int argFlag);
//	DLIB_API int _stdcall dAppInitialize(tXasParam*& pItem, int Method, int &DetCnt, int &LastSelected, CString AppIniPath);
//	DLIB_API int _stdcall dAppIniSvLd(tXasParam*& pItem, int Method, int DetCount, CString BasePath);
//	DLIB_API int _stdcall dDetInitialize(CString DetIniPath, tXasParam*& p_DlgParam, int DetCount);
//	DLIB_API int _stdcall dEditIniFile(tXasParam*& p_DlgParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
//	DLIB_API int _stdcall dChangeDetector(tXasParam*& p_DlgParam, int p_Index, CString p_DlibIniPath);
//	DLIB_API int _stdcall dAbort(void);
//	DLIB_API int _stdcall dGetPingStatus();
//	DLIB_API int _stdcall dSendReadyIn(void);
//	DLIB_API int _stdcall dGetInfo(tDLIB_CBProc pUserCBP_GetInfo, void *AUserParam, int inf);
//	DLIB_API int _stdcall dGetImage(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar = nullptr, int bPreview = 0);
//	DLIB_API int _stdcall dClose();
//	DLIB_API int _stdcall dModeChange(tDLIB_CBProc AUserCallBackProc, void *AUserParam, int nTrgMode);
//	DLIB_API tDLIB_CBRec* _stdcall  dPreprocessing(int AFlags, tDLIB_CBProc AUserCallBackProc, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);
//
//	DLIB_API int _stdcall dGetImgDim(tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetImgDim(tVaU_ImgDim* pImgDim);
//	DLIB_API int _stdcall dSetDlibIniName(TCHAR* fname);
//	DLIB_API int _stdcall dSetTriggerMode(int TrigMode);
//	DLIB_API int _stdcall dSetCalParam(tCalPar* pCalPar);
//	DLIB_API int _stdcall dLastSelectedSvLd(int &lastSelected, int Method);
//	DLIB_API int _stdcall dGetDetCount(CString XasIniPath);
//	DLIB_API int _stdcall dDetIniSvLd(CString DetIniPath, int flagSect, unsigned int Method, int Tmode_num);
//	DLIB_API int _stdcall dSendPacket(void* Pkt);
//	DLIB_API int _stdcall dSendCommand(tDLIB_CBRec *ACallBackRec, DWORD ACommand, void* Pkt = nullptr, int Size = 0);
//	DLIB_API int _stdcall dOpen_ROICSetting(void);
//	DLIB_API int _stdcall dOpen_FPGASetting(void);
//	DLIB_API tDLIB_CBRec* _stdcall	dConnect(int AFlags, tDLIB_CBProc AUserCallBackProc, void *AUserParam, UINT16* AFrameBuffer, int AModeNumber);
//	DLIB_API int _stdcall dGenerateCalSet(void);
//	DLIB_API int _stdcall dGenerateBPM(void);
//	DLIB_API int _stdcall dGetDark(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//	DLIB_API int _stdcall dGetBright(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//	DLIB_API int _stdcall dGetMedian(int NumPixel, unsigned short* Buf, int Except = 15);
//	DLIB_API int _stdcall dLoadFPGASettingValue(UINT &AED_TH, UINT &Pos_TH, UINT &Nega_TH, BOOL &En_16Bit);
//	DLIB_API int _stdcall dSetFPGASettingValue(UINT AED_TH, UINT Pos_TH, UINT Nega_TH, BOOL &En_16Bit, tDLIB_CBProc AUserCallBackProc, void *AUserParam);
//	DLIB_API int _stdcall dGetDlibParamInfo(tXasParam *& p_DlgParam, int p_Index);
//	DLIB_API int _stdcall dGetAverage(int NumPixel, unsigned short* Buf);
//	DLIB_API int _stdcall dRotateFrame(int nRotate, int& Height, int &Width, UINT16* Frame);
//
//#else
//	typedef struct {
//		HINSTANCE rHDLL; // the library's handle
//		// general UI and logs //
//		int(_stdcall *dGetIPAddr)					(TCHAR *pHostIP, int nArrSize);
//		int(_stdcall *dSetIPAddr)					(TCHAR *pHostIP, int nArrSize);
//		int(_stdcall *dGetCalibDir)					(TCHAR* pCalibPath, int nArrSize);
//		int(_stdcall *dSetCalibDir)					(TCHAR* pCalibPath);
//		int(_stdcall *dGetDetType)					(UINT &nDettype);
//		int(_stdcall *dSetDetType)					(UINT nDettype);
//		int(_stdcall *dGetModelList)				(int& nDM_Cnt, DM_List*&  pDM_List);
//		int(_stdcall *dWriteDateTime)				(UINT16& nYear, UINT16& nMonth, UINT16& nDate, UINT16& nHour, UINT16& nMinite, UINT16& nSecond);
//		int(_stdcall *dCropFrame)					(UINT16* pSrc, UINT16* pDst, tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetMsgCallBackFunc)			(tMsg_CBProc pUserCBP_DlibMessage, void *pParent);
//		int(_stdcall *dCheckCalibrationSet)			(TCHAR* pCalibPath, int nFlags);
//		int(_stdcall *dAppInitialize)				(tXasParam*& pXasParam, int ModeFlag, int &DetCnt, int &LastSelected, CString AppIniPath);
//		int(_stdcall *dAppIniSvLd)					(tXasParam*& pXasParam, int ModeFlag, int DetCnt, CString BasePath);
//		int(_stdcall *dDetInitialize)				(CString DetIniPath, tXasParam*& pXasParam, int DetCount);
//		int(_stdcall *dEditIniFile)					(tXasParam*& pXasParam, int OriginCnt, int CurrentCnt, int LastSeleted, CString p_AppIniPath, CString p_DlibIniPath, CString BasePath);
//		int(_stdcall *dChangeDetector)				(tXasParam*& pXasParam, int p_Index, CString p_DlibIniPath);
//		int(_stdcall *dAbort)						();
//		int(_stdcall *dGetPingStatus)				();
//		int(_stdcall *dSendReadyIn)					();
//		int(_stdcall *dGetInfo)						(tDLIB_CBProc pUserCBP_GetInfo, void *AUserParam, int inf);
//		int(_stdcall *dGetImage)					(tDLIB_CBProc pUserCBP_Acquisition, void *pAUserParam, tAcqPar* pAcqPar, int nPreview);
//		int(_stdcall *dClose)						();
//		int(_stdcall *dModeChange)					(tDLIB_CBProc pUserCBP_ModeChange, void *AUserParam, int nTrgMode);
//		tDLIB_CBRec*(_stdcall *dPreprocessing)		(int AFlags, tDLIB_CBProc pUserCBP_Preprocessing, void* AUserParam, tCalPar* pCalPar, UINT16 *AFrameBuffer);
//		//XAS
//		int(_stdcall *dGetImgDim)					(tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetImgDim)					(tVaU_ImgDim* pImgDim);
//		int(_stdcall *dSetDlibIniName)				(TCHAR* fname);
//		int(_stdcall *dSetTriggerMode)				(int TrigMode);
//		int(_stdcall *dSetCalParam)					(tCalPar* pCalPar);
//		int(_stdcall *dLastSelectedSvLd)			(int &lastSelected, int Method);
//		int(_stdcall *dGetDetCount)					(CString XasIniPath);
//		int(_stdcall *dDetIniSvLd)					(CString DetIniPath, int flagSect, unsigned int Method, int Tmode_num);
//		int(_stdcall *dSendPacket)					(void* Pkt);
//		int(_stdcall *dSendCommand)					(tDLIB_CBRec *ACallBackRec, DWORD ACommand, void* Pkt, int Size);
//		int(_stdcall *dOpen_ROICSetting)			(void);
//		int(_stdcall *dOpen_FPGASetting)			(void);
//		tDLIB_CBRec*(_stdcall *dConnect)			(int AFlags, tDLIB_CBProc AUserCallBackProc, void *AUserParam, UINT16* AFrameBuffer, int AModeNumber);
//		int(_stdcall *dGenerateCalSet)				(void);
//		int(_stdcall *dGenerateBPM)					(void);
//		int(_stdcall *dGetDark)						(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//		int(_stdcall *dGetBright)					(tDLIB_CBProc AUserCallBackProc, void *AUserParam, tAcqPar* argAcqPar, int bPreview);
//		int(_stdcall *dGetMedian)					(int NumPixel, unsigned short* Buf, int Except);
//		int(_stdcall *dGetAverage)					(int NumPixel, unsigned short* Buf);
//		int(_stdcall *dLoadFPGASettingValue)		(UINT &AED_TH, UINT &Pos_TH, UINT &Nega_TH, BOOL &En_16Bit);
//		int(_stdcall *dSetFPGASettingValue)			(UINT AED_TH, UINT Pos_TH, UINT Nega_TH, BOOL &En_16Bit, tDLIB_CBProc AUserCallBackProc, void *AUserParam);
//		int(_stdcall *dGetDlibParamInfo)			(tXasParam *& p_DlgParam, int p_Index);
//		int(_stdcall *dRotateFrame)					(int nRotate, int& Height, int& Width, UINT16* Frame);
//	} tDlib_InterfaceRec;
//
//	BOOL DLib_MapDLL(const TCHAR *ADllFName, tDlib_InterfaceRec *AIntfRec);
//	void DLib_ReleaseDLL(tDlib_InterfaceRec *AIntfRec);
//#endif
//
//#ifdef __cplusplus
//};
//#endif