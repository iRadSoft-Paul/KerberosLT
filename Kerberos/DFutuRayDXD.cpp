#include "stdafx.h"
#include "DFutuRayDXD.h"
#include "UniDataBox.h"
#include "MainFrm.h"
#include "UniCipherManager.h"
#define FRD_SUCCESS 0

extern CString g_strHAD;
extern CString g_strRawFileLoc;

extern CString g_strLGDXDMapFile;
extern CString g_strRawFileLoc;
//int g_nWriteFileNum = 0;

extern BOOL g_bStopAcq;
extern BOOL g_bEnterGetRawImage;

bool	g_bIsConnect = false;      //true: connect, false: disconnect
int		g_nConnectId = 0;           //the detector index
short g_nFpdNum = 0;            //number of discovered fpd
bool	g_bHasEvenCB = false;     //receive event callback  >> Check event is finished or not.
int		g_nEventCbResult = -1;     //event callback result   >> Event result is success or false.
bool	g_bHasNotifyCB = false;   //receive notify callback
int		g_nNotifyType = -1;        //notify callback type

InxImgKey    g_imgKey = { 0 };       //image key
InxImgList*  g_pImgList = 0;     //image list
InxCalibList* g_pCalibList = 0; //calibration list
InxScanList* g_pScanList = 0;   //scan list
InxFpdDev * g_pFpdDev = 0;       //fpd device information


UINT WINAPI AcqFRD(void* pArgument);
void WriteHADLog(int nErr);

typedef struct {
	CMainFrame* pMainFrm;
	CDetector* pDet;
	BYTE* pData;
} AcqArg;

void InxFpdStateDisplay(int nState)
{
	CString strTmp;
	switch (nState)
	{
	case InxFpdStateUnknown:			
		UniTrace(L"InxFpdStateDisplay::Default value \n");
		break;
	case	InxFpdStateIdle:			
		UniTrace(L"InxFpdStateDisplay::Fpd idle state \n");
		break;
	case	InxFpdStateBusy:			
		UniTrace(L"InxFpdStateDisplay::Fpd busy state \n"); /**< Fpd busy state */
		break;
	case	InxFpdStateWarning:				/**< Minor error */
		UniTrace(L"InxFpdStateDisplay::Minor error \n");
		break;
	case	InxFpdStateError:				/**< Fatal error */
		UniTrace(L"InxFpdStateDisplay::Fatal error \n");
		break;
	case	InxFpdStateReady:				/**< Ready for exposure */
		UniTrace(L"InxFpdStateDisplay::Ready for exposure \n");
		break;
	case	InxFpdStateRun:				/**< Operation running */
		UniTrace(L"InxFpdStateDisplay::Operation running \n");
		break;
	}
}

void InxModeDisplay(int nType)
{
	CString strTmp;
	switch (nType)
	{
	case InxFpdModeUnknown:
		UniTrace(L"InxFpdMode::Unknown operation state \n");
		break;
		break;
	case InxFpdModeNonOper:		
		UniTrace(L"InxFpdMode::Non operation state \n");
		break;
	InxFpdModeOperIdle:
		UniTrace(L"InxFpdMode::configuration is only allowed on this state \n");
		break;
	case InxFpdModeOperReset:
		UniTrace(L"InxFpdMode::Operation: reset mode \n");			/**<  */
		break;
	case InxFpdModeOperDiagnosis:		/**<  */
		UniTrace(L"InxFpdMode::Operaiton: Diagnosis mode \n");
		break;
	case InxFpdModeOperDischarge:		/**<  */
		UniTrace(L"InxFpdMode::Operation: Discharge mode \n");
		break;
	case InxFpdModeOperAedOneShot:		/**<  */
		UniTrace(L"InxFpdMode::Operation: AED mode \n");
		break;
	case InxFpdModeOperAedRepeat:		/**<  */
		UniTrace(L"InxFpdMode::Operation: Continuous AED mode \n");
		break;
	case InxFpdModeOperSwSync:			/**<  */
		UniTrace(L"InxFpdMode::Operation: Software sync mode \n");
		break;
	case InxFpdModeSystemUp:				/**<  */
		UniTrace(L"InxFpdMode::System up \n");
		break;
	case InxFpdModeSystemDown:			/**<  */
		UniTrace(L"InxFpdMode::System down \n");
		break;
	case InxFpdModeOperAcquire:			/**<  */
		UniTrace(L"InxFpdMode::Acquire image directly \n");
		break;
	default:
		break;
	}
}

void InxStateDisplay(int nState)
{
	CString strTmp;
	switch (nState)
	{
	case InxFpdStateUnknown:
		UniTrace(L"InxState::Default value \n");
		break;
	case InxFpdStateIdle:
		UniTrace(L"InxState::Fpd idle state \n");
		break;
	case InxFpdStateBusy:
		UniTrace(L"InxState::Fpd busy state \n");
		break;
	case InxFpdStateWarning:	
		UniTrace(L"InxState::Minor error \n");
		break;
	case InxFpdStateError:
		UniTrace(L"InxState::Fatal error \n");
		break;
	case InxFpdStateReady:
		UniTrace(L"InxState::Ready for exposure \n");
		break;
	case InxFpdStateRun:	
		UniTrace(L"InxState::Operation running \n");
		break;
	}
}

void InxResultDisplay(int nResult)
{
	CString strTmp;
	switch (nResult)
	{
	case 	InxResultBulkDeny:
		UniTrace(L"InxResult(InxResultBulkDeny): The bulk transmition denied \n");
		break;
	case InxResultNotSupport:	 
		UniTrace(L"InxResult(InxResultNotSupport): No support function \n");
		break;
	case InxResultSaveImage:
		UniTrace(L"InxResult(InxResultSaveImage): Save image error \n");
		break;
	case InxResultImage:
		UniTrace(L"InxResult(InxResultImage): Invalid Detector image (Calibration/gain/offset/image) \n");
		break;
	case InxResultFile:
		UniTrace(L"InxResult(InxResultFile): File transfer (bulk transfer) failed \n");
		break;
	case  InxResultCmd:   
		UniTrace(L"InxResult(InxResultCmd): Detector command (request) failed \n");
		break;
	case  InxResultCallback: 
		UniTrace(L"InxResult(InxResultCallback): Callback not registered \n");
		break;
	case  InxResultBusy:
		UniTrace(L"InxResult(InxResultBusy): runtime busy \n");
		break;
	case  InxResultRuntime:
		UniTrace(L"InxResult(InxResultRuntime): runtime issue \n");
		break;
	case  InxResultDisconnect:
		UniTrace(L"InxResult(InxResultDisconnect): link disconnected  \n");
		break;
	case  InxResultDuplicated:
		UniTrace(L"InxResult(InxResultDuplicated): data duplicated \n");
		break;
	case InxResultAuth: 
		UniTrace(L"InxResult(InxResultAuth): invalid authorization \n");
		break;
	case InxResultArg:
		UniTrace(L"InxResult(InxResultArg): invalid arguments \n");
		break;
	case InxResultResource:
		UniTrace(L"InxResult(InxResultResource): resource busy or not found \n");
		break;
	case InxResultFileExisted:
		UniTrace(L"InxResult(InxResultFileExisted): file already exists \n");
		break;
	case InxResultNoSpace:
		UniTrace(L"InxResult(InxResultNoSpace): not enough space \n");
		break;
	case InxResultTimedOut: 
		UniTrace(L"InxResult(InxResultTimedOut): operation timed out \n");
		break;
	case InxResultOperation:
		UniTrace(L"InxResult(InxResultOperation): can't perform operation \n");
		break;
	case InxResultReadOnly: 
		UniTrace(L"InxResult(InxResultReadOnly): read only \n");
		break;
	case InxResultAccess:
		UniTrace(L"InxResult(InxResultAccess): invalid access \n");
		break;
	case InxResultRange: 
		UniTrace(L"InxResult(InxResultRange): invalid value or over range \n");
		break;
	case InxResultFormat:
		UniTrace(L"InxResult(InxResultFormat): invalid format \n");
		break;
	case InxResultMemory: 
		UniTrace(L"InxResult(InxResultMemory): memory exhausted \n");
		break;
	case InxResultTryAgain:
		UniTrace(L"InxResult(InxResultTryAgain): Detector has no response \n");
		break;
	case InxResultError:
		UniTrace(L"InxResult(InxResultError): General error \n");
		break;
	case InxResultOk:
		UniTrace(L"InxResult(InxResultOk): Operation complete\n");
		break;
	case InxResultScheOk:
		UniTrace(L"InxResult(InxResultScheOk): Start an async operation successful\n");
		break;
	default:
		if (nResult > 1)
		{
			strTmp.Format(L"InxResult: (%d), Successful. \n", nResult);
			UniTrace(strTmp);
		}
		else
		{
			strTmp.Format(L"InxResult: (%d), Unknown Fail. \n", nResult);
			UniTrace(strTmp);
		}
		break;
	}
}


//Notification callback

/*
	* [InxNotifyCallback parameter]
	* dIdx      detector index
	* nType     InxNotifyImgReady
	* param     InxFmtImgNotify
	*
	* @param    dIdx            The detector index
	* @param    exposureInfo    Exposure setting
	* @return   if > 0, the id used to find corresponding callback, otherwise IdaResult
*/
void NotifyCB(int dIdx, int nType, InxFpdSysTime *time, void* param)
{
	int ret = -1;
	CString strLog;
	switch (nType)
	{
	case InxNotifyAEDReadyExposure: // ready to exposure.
		strLog.Format(L"InxNotify AED ReadyExposure...");
		UniTrace(strLog);
		break;
	case InxNotifyImgExposure: // under exposure.
		strLog.Format(L"InxNotify Img Exposure...");
		UniTrace(strLog);
		break;
	case InxNotifyImgReady: // get image.
		strLog.Format(L"InxNotify Img Ready to download...");
		UniTrace(strLog);
		/*
		g_nEventCbResult = -1;
		g_bHasEvenCB = false;
		ret = InxOpGetFpdImage(g_nConnectId, &g_imgKey, InxImgTypeRaw16); //(the detector index, key of image to retrieve, image type)
		ReceiveEvenCB();
		if (g_nEventCbResult < 0)
		{
			ret = -1;
		}
		break;
		*/
	default:
		break;
	}



	g_nNotifyType = nType;
	g_bHasNotifyCB = true;
	return;
}
//Operation callback
void EvenCB(int dIdx, int opType, int result, void* param1, void* param2)
{
	CString strLog;
	switch (opType) {
	case InxEventIdDiscover:
	{
		InxFpdDev* dev = (InxFpdDev *)param2; //List of fpd(InxFpdDev)
		g_nFpdNum = (short)param1; //Number of discovered Detector
		if ((result >= 0) && (g_nFpdNum >= 1))
		{
			if (g_pFpdDev != 0)
			{
				free(g_pFpdDev);
			}
			g_pFpdDev = (InxFpdDev *)malloc(sizeof(InxFpdDev) * (short)param1);
			memcpy(g_pFpdDev, dev, sizeof(InxFpdDev) * (short)param1);
			g_nEventCbResult = 0;

			strLog.Format(L"EvenCB::InxEventIdDiscover: Successful to discovered Fpd (%d).", g_nFpdNum);
			UniTrace(strLog);
		}
		else
		{
			g_nEventCbResult = -1;

			strLog.Format(L"EvenCB::InxEventIdDiscover: Fail to discovered Fpd.");
			UniTrace(strLog);
		}
		break;
	}
	case InxEventIdConnect:
	{
		if(result > 0)
			g_bIsConnect = true; //Connect
		else
			g_bIsConnect = false; //Connect
		/*
			* [InxEventCallback parameter]
			* dIdx      detector index
			* opType    IdaEventIdConnect
			* result    result of connect
			* param1    Index of FPD that is connected
			* param2    NULL
		*/
		strLog.Format(L"EvenCB::InxEventIdConnect: %d Detector connection result is %d \n", dIdx, result);
		UniTrace(strLog);
		break;
	}
	case InxEventIdDisconnect:
	{
		if(result > 0)
			g_bIsConnect = false; //Disconnect

		/*
			* [InxEventCallback parameter]
			* dIdx      0
			* opType    IdaEventIdDisconnect
			* result    result of disconnect
			* param1    Index of FPD that has been disconnected
			* param2    0
			*
			* @param    dIdx            The detector index
			* @return   The result of scheduling operation
		*/
		strLog.Format(L"EvenCB::InxEventIdDisconnect: %d Detector dis-connection result is %d \n", dIdx, result);
		UniTrace(strLog);
		break;
	}
	case InxEventIdEnterExpOper:
	{
		break;
	}
	/*
	*[InxEventCallback parameter]
		* dIdx      detector index
		* opType    InxEventIdStartExpAedOne
		* result    result of Start AED one mode
		* param1    InxExpCfg
		* param2    NULL
		*/
	case InxEventIdStartExpAedOneShot:
	{
		if (result == (int)InxResultOk)
		{
			InxExpCfg *cfg = (InxExpCfg *)param1; //Exposure configure
			memcpy(&g_imgKey, &cfg->key, sizeof(InxImgKey));
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdStartExpAedRepeat:
	{
		break;
	}
	case InxEventIdExpSwSyncStart:
	{
		break;
	}
	case InxEventIdExpSwSyncPrepare:
	{
		if (result == (int)InxResultOk)
		{
			InxExpCfg *cfg = (InxExpCfg *)param1; //Exposure configure
			memcpy(&g_imgKey, &cfg->key, sizeof(InxImgKey));
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdExpSwSyncExposure:
	{
		break;
	}
	case InxEventIdTakeExpManual:
	{
		if (result == (int)InxResultOk)
		{
			InxExpCfg *cfg = (InxExpCfg *)param1; //Exposure configure
			memcpy(&g_imgKey, &cfg->key, sizeof(InxImgKey));
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdTransferImage:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			//Save image as data1.raw
			FILE* fs = 0;
			fopen_s(&fs, "data1.raw", "wb");
			fwrite(param2, 1, reply->size, fs); //param2: pointer to the address of image data
			fclose(fs);
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdCancelOperMode:
	{
		break;
	}
	case InxEventIdGetImageList:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			InxImgList *list = (InxImgList *)param2; //Image list
			if (g_pImgList != 0)
			{
				free(g_pImgList);
			}
			g_pImgList = (InxImgList *)malloc(sizeof(InxImgInfo) * list->num + sizeof(unsigned short));
			memcpy(g_pImgList, list, sizeof(InxImgInfo) * list->num + sizeof(unsigned short));
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdCheckImageStore:
	{
		break;
	}
	case InxEventIdExitExpOper:
	{
		break;
	}
	case InxEventIdGetCalibList:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			InxCalibList *list = (InxCalibList *)param2; //Calibration list
			if (g_pCalibList != 0)
			{
				free(g_pCalibList);
			}
			g_pCalibList = (InxCalibList *)malloc(sizeof(IdaCalibInfo) * list->num + sizeof(unsigned char) * 4);
			memcpy(g_pCalibList, list, sizeof(IdaCalibInfo) * list->num + sizeof(unsigned char) * 4);
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdGetLog:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			//Save Gsenser log as GsensorLog1.LOG
			FILE* fs = 0;
			fopen_s(&fs, "GsensorLog1.LOG", "wb");
			fwrite(param2, 1, reply->size, fs); //param2: pointer to the address of log data
			fclose(fs);
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdScanWifi:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			InxScanList *list = (InxScanList *)param2; //Scan list
			if (g_pScanList != 0)
			{
				free(g_pScanList);
			}
			g_pScanList = (InxScanList *)malloc(sizeof(InxScanInfo) * list->num + sizeof(unsigned char));
			memcpy(g_pScanList, list, sizeof(InxScanInfo) * list->num + sizeof(unsigned char));
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdGetCalibData:
	{
		if (result == (int)InxResultOk)
		{
			InxTransferReply *reply = (InxTransferReply *)param1; //Transfer reply
			//Save calibration map as offset1.map
			FILE* fs = 0;
			fopen_s(&fs, "offset1.map", "wb");
			fwrite(param2, 1, reply->size, fs); //param2: pointer to the address of image data
			fclose(fs);
		}
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdSetCalibData:
	{
		break;
	}
	case InxEventIdSetEthCfg:
	{
		break;
	}
	case InxEventIdPosition:
	{
		break;
	}
	case InxEventIdDischarge:
	{
		break;
	}
	case InxEventIdReset:
	{
		break;
	}
	case InxEventIdSshInfo:
	{
		break;
	}
	case InxEventIdSetTpAlarm:
	{
		break;
	}
	case InxEventIdSetHotSwap:
	{
		break;
	}
	case InxEventIdSetFuncCtrl:
	{
		break;
	}
	case InxEventIdReboot:
	{
		g_nEventCbResult = result;
		break;
	}
	case InxEventIdClearSystemLog:
	{
		break;
	}
	case InxEventIdClearSImageData:
	{
		break;
	}
	case InxEventIdClearUserConfiguration:
	{
		break;
	}
	default:
	{
		g_nEventCbResult = result;
		break;
	}
	}
	g_bHasEvenCB = true;
	g_nEventCbResult = result;
}
static int ReceiveEvenCB()
{
	int loopCount = 0;
	while (g_bHasEvenCB == false)
	{
		if (++loopCount > 20) break;
		Sleep(300);
	}
	return 0;
}


CDFutuRayDXD::CDFutuRayDXD()
{
	m_pFpdDev = nullptr;
	m_nConnectID = 0;
	m_fpdStatus = { 0 };

	m_exposureInfo = { 0 }; //Exposure setting information
	m_exposureInfo.controlMode = InxExpCtrlNoSave; //Don't save image 
	m_exposureInfo.xrayWinMs = 500; // xray windows
	m_exposureInfo.offsetWinMs = 500; // offset windows

	m_bConnect = false;
}

CDFutuRayDXD::~CDFutuRayDXD()
{
	if (m_pFpdDev != nullptr)
	{
		free(m_pFpdDev);
		m_pFpdDev = nullptr;
	}

}

BOOL CDFutuRayDXD::SetDetector(InxFpdDev * pFpd)
{
	if (pFpd != nullptr)
	{
		m_pFpdDev = pFpd;
		return true;
	}
	return false;
}

InxFpdDev * CDFutuRayDXD::GetDetector()
{
	return m_pFpdDev;
}
BOOL CDFutuRayDXD::Reboot()
{
	int ret = 0;
	CString strLog;
	g_bHasEvenCB = false;
	g_nEventCbResult = -1;
	//int ret = 0;
	ret = InxSysReboot(m_nConnectID); //(the detector index)
	ReceiveEvenCB();
	if (g_nEventCbResult < 0)
	{
		InxResultDisplay(ret);
		ret = -1;
		return false;
	}
	return true;
}

BOOL CDFutuRayDXD::EnterOpMode()
{
	return true;
}
BOOL CDFutuRayDXD::ExitOpMode()
{
	return true;
}
BOOL CDFutuRayDXD::GetFpdStatus()
{
	int nRet = InxGetFpdStatus(m_nConnectID, &m_fpdStatus);

	if (nRet > 0)
	{
		InxModeDisplay(m_fpdStatus.mode);
		InxFpdStateDisplay(m_fpdStatus.state);
	}
	return nRet;
}
BOOL CDFutuRayDXD::IsConnected()
{
	return m_bConnect;
}

BOOL CDFutuRayDXD::AedOneShot()
{
	int ret = 0;
	int loopCount = 0;
	InxExposureInfo exposureInfo = { 0 }; //Exposure setting information
	InxFpdOperStatus status = { 0 };

	g_bHasEvenCB = false;
	g_bHasNotifyCB = false;
	g_nNotifyType = 0;
	loopCount = 0;



	// possible with "operation mode + operation idle status" only.
	ret = InxOpAedOneShot(m_nConnectID, &m_exposureInfo); //(the detector index, exposure setting information)
	InxResultDisplay(ret); // greater than 0 is success. return value is request id.
	//Sleep(3000);
	//Wait for the fpd state is fpd idle state
	//while ((g_bHasEvenCB == false) || (g_bHasNotifyCB == false) || (status.mode != InxFpdModeOperIdle))
	//{
	//	if (++loopCount > 20) {
	//		ret = -1;
	//		break;
	//	}
	//	Sleep(100);
	//	InxGetFpdStatus(m_nConnectID, &status);
	//}


	return true;
}


CDFutuRayManager::CDFutuRayManager()
{
	m_BasePath = g_strHAD;
	//m_AppIniPath = g_strHAD;
	//m_AppIniPath += _T("HAD.ini");
	//m_strCalPath = g_strHAD + L"Cal\\";

	m_Image_path = g_strRawFileLoc;;
	m_nCntDet = 1;

	m_nDetNo = 0;
	m_lastSelected = 0;

	m_pFrameBuffer = NULL;


	m_pCurDet = NULL;
	m_bInitialized = FALSE;

	m_pMainFrm = NULL;

	m_bIsConnect = false;      //true: connect, false: disconnect
	m_nConnectId = 0;           //the detector index
	m_imgKey = { 0 };       //image key
	m_pImgList = 0;     //image list
	m_pCalibList = 0; //calibration list
	m_pScanList = 0;   //scan list
	m_pFpdDev = 0;       //fpd device information
	m_nFpdNum = 0;            //number of discovered fpd
	m_bHasEvenCB = false;     //receive event callback
	m_nEventCbResult = -1;     //event callback result
	m_bHasNotifyCB = false;   //receive notify callback
	m_nNotifyType = -1;        //notify callback type
}
CDFutuRayManager::~CDFutuRayManager()
{

}


BOOL CDFutuRayManager::SetDetector(CDetector* pDet)
{
	if (pDet != NULL)
	{
		m_pCurDet = (CDFutuRayDXD*)pDet;

		int nIndex = pDet->m_nDetIndex;

		//if (ChangeDetector(m_Param, nIndex, m_DlibIniPath) == TRUE)
		//{
		//	return TRUE;
		//}
		//else
		//{
		//	return FALSE;
		//}
	}
	return FALSE;
}

CDFutuRayDXD* CDFutuRayManager::GetCurDetector()
{
	if (m_pCurDet != NULL)
	{
		return m_pCurDet;
	}
	else
	{
		return NULL;
	}
}


CDFutuRayDXD* CDFutuRayManager::GetDetector(int nIndex)
{
	int nCount = m_vFRD.size();
	if (nIndex < nCount && nIndex >= 0)
	{
		return m_vFRD[nIndex];
	}
	return NULL;
}

CDFutuRayDXD* CDFutuRayManager::GetDetector(CString strAlias)
{
	int nCount = m_vFRD.size();
	for (int i = 0; i < nCount; i++)
	{
		if (strAlias == m_vFRD[i]->m_strAlias)
		{
			return m_vFRD[i];
		}
	}
	return NULL;
}

BOOL CDFutuRayManager::AddFRD(CDFutuRayDXD* pFRD)
{
	if (pFRD != NULL)
	{
		m_vFRD.push_back(pFRD);
		return TRUE;
	}
	return FALSE;
}

BOOL CDFutuRayManager::Initialize()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLog;
	int nReturn = 0, nRet=0;
	if (m_bInitialized == FALSE)
	{
		nRet = InxInitializeRuntime(NotifyCB, EvenCB);
		InxResultDisplay(nRet);
		if (nRet < 0)
		{
			strLog.Format(L"[FRD Initialization] Fail to initialize.\n");
			UniTrace(strLog);
			return false;
		}
		m_Image_path = g_strRawFileLoc;;

		CreateDirectory(m_Image_path.GetBuffer(0), NULL);

		if (DiscoverFPDAll() == true)
		{
			int nSize = m_vFRD.size();
			for (int i = 0; i < nSize; i++)
			{
				CDFutuRayDXD* pFRD = m_vFRD[i];
				pFRD->m_bInitialized = TRUE;
				strLog.Format(L"[FRD Initialization] %s is Initialized(%d), Pointer[%lld].\n", pFRD->m_strAlias, pFRD->m_bInitialized, pFRD);
				UniTrace(strLog);
			}
			if (nSize > 0)
			{
				m_pCurDet = (CDFutuRayDXD*)m_vFRD[0];
				m_bInitialized = TRUE;
				strLog.Format(L"[FRD Initialization] Successful to initialize.\n");
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"[FRD Initialization] Fail to initialize.\n");
				UniTrace(strLog);
				return false;
			}
		}
	}
	return true;
}



BOOL CDFutuRayManager::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	AcqArg* pArg = new AcqArg;
	pArg->pMainFrm = pMainFrm;
	//pArg->pData = (BYTE*) FrameBuf;
	pArg->pDet = pDet;
	UINT dwThreadID = 0;

	g_bStopAcq = FALSE;
	m_pMainFrm = pMainFrm;
	CString strLog;
	strLog.Format(L"[RunAcquisition] Set MainFrame Pointer [%lld] \n", pMainFrm);
	UniTrace(strLog);

	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqFRD, (void*)pArg, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}
	return TRUE;
}

BOOL CDFutuRayManager::StopAcquisition()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	int nReturn = 0;

	g_bStopAcq = TRUE;

	//m_bInitialized = FALSE;

	nReturn = pBox->GetDlibInterface()->dAbort();
	if (nReturn == DLIB_OK)
	{
		strLog.Format(L"[StopAcquisition] Abort Successful \n");
		UniTrace(strLog);

		return TRUE;
	}
	else
	{
		strLog.Format(L"[StopAcquisition] Abort Fail \n");
		UniTrace(strLog);
		WriteHADLog(nReturn);
		Sleep(200);

		nReturn = pBox->GetDlibInterface()->dAbort();
		if (nReturn == DLIB_OK)
		{
			strLog.Format(L"[StopAcquisition] Abort Successful \n");
			UniTrace(strLog);

			return TRUE;
		}
		else
		{
			strLog.Format(L"[StopAcquisition] Abort Fail \n");
			UniTrace(strLog);

			WriteHADLog(nReturn);
			return FALSE;
		}
	}

	return TRUE;
}

BOOL CDFutuRayManager::IsConnected()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	int nReturn = 0;

	strLog.Format(L"[IsConnected] dGetPingStatus() will be tried \n");
	UniTrace(strLog);

	nReturn = pBox->GetDlibInterface()->dGetPingStatus();

	if (nReturn == DLIB_OK)
	{
		strLog.Format(L"[IsConnected] GetStatus() Successful \n");
		UniTrace(strLog);
		return TRUE;
	}
	else
	{
		strLog.Format(L"[IsConnected] GetStatus() Fail \n");
		UniTrace(strLog);
		WriteHADLog(nReturn);
		return FALSE;
	}
}

UINT WINAPI AcqFRD(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	AcqArg* pArg = (AcqArg*)pArgument;
	CMainFrame* pMainFrm = pArg->pMainFrm;

	CDFutuRayDXD* pFRD = (CDFutuRayDXD*)pArg->pDet;

	BYTE* pData = pArg->pData;
	int res = 0;

	if (pFRD->IsConnected() == false)
		return 0;




	//pBox->GetHADMan()->m_Image_path = pBox->GetHADMan()->m_CurrentParam->PathImg;

	strLog.Format(L"[AcqFRD] PathImg:%s\n", pBox->GetFRDMan()->m_Image_path);
	UniTrace(strLog);

	//if (GetFileAttributes(pBox->GetHADMan()->m_Image_path) == -1)
	//{
	//	pBox->GetHADMan()->MakeDir(pBox->GetHADMan()->m_Image_path);
	//}
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	////GetImage - 영상 조사 대기//////////////////////////////////////////////////////////////////////

	//g_bEnterGetRawImage = TRUE;

	//pHAD->m_nStatus = _DET_WAITING_IMAGE_;

	////res = pBox->GetDlibInterface()->dGetImage(aUserCBP_Acquisition, pBox->GetHADMan(), pAcqPar, true);
	//res = pBox->GetDlibInterface()->dGetImage(aUserCBP_Acquisition, pBox->GetHADMan(), pAcqPar, false);

	//strLog.Format(L"[AcqHAD]: dGetImage returned with ( %d ) ", res);
	//UniTrace(strLog);

	//g_bEnterGetRawImage = FALSE;
	//////////////////////////////////////////////////////////////////////////////////////////////////////
	//if (res == DLIB_Detector_Working)
	//{
	//	strLog.Format(L"[AcqHAD]: Detector working...");
	//	UniTrace(strLog);
	//	pHAD->m_nStatus = _DET_WAITING_IMAGE_;

	//	if (pArg != NULL)
	//	{
	//		delete pArg;
	//	}
	//	Sleep(500);
	//	return 0;
	//}
	//if (res == DLIB_CREATE_SOCKET_ERROR || res == DLIB_CONNECT_SOCKET_ERROR || res == DLIB_INVALID_SOCKET_ERROR)
	//{
	//	strLog.Format(L"[AcqHAD]: SOCKET ERROR");
	//	UniTrace(strLog);
	//	WriteHADLog(res);
	//	//pHAD->m_bEthernet = FALSE;
	//	pHAD->m_nStatus = _DET_CONNECTED_ONLY_;
	//	if (pArg != NULL)
	//	{
	//		delete pArg;
	//	}
	//	return 0;
	//}

	//if (g_bStopAcq == TRUE)
	//{
	//	strLog.Format(L"[AcqHAD]: STOP ACQUISITION CALLED");
	//	UniTrace(strLog);

	//	pHAD->m_nStatus = _DET_CONNECTED_ONLY_;


	if (pArg != NULL)
	{
		delete pArg;
	}
	return 1;
}

BOOL CDFutuRayManager::DiscoverFPDAll()
{
	int ret = 0;
	CString strLog;

	g_nEventCbResult = -1;
	g_bHasEvenCB = false;
	ret = InxDiscoverFpd(1, "255.255.255.0", 3); //(discoverAll, mask, replyTime)
	
	InxResultDisplay(ret);

	if (ret == FRD_SUCCESS)
		ReceiveEvenCB();
	else
		return false;

	int nSize = m_vFRD.size();
	bool bSet[10];
	ZeroMemory(bSet, sizeof(bool) * 10);
	for (int i = 0; i <g_nFpdNum; i++)
	{
		for (int j = 0; j < g_nFpdNum; j++)
		{
			CString strIpEth, strIPWifi;
			strIpEth.Format(L"%d.%d.%d.%d", (g_pFpdDev + j)->eth.ip4[0], (g_pFpdDev + j)->eth.ip4[1], (g_pFpdDev + j)->eth.ip4[2], (g_pFpdDev + j)->eth.ip4[3] );
			strIPWifi.Format(L"%d.%d.%d.%d", (g_pFpdDev + j)->wifi.ip4[0], (g_pFpdDev + j)->wifi.ip4[1], (g_pFpdDev + j)->wifi.ip4[2], (g_pFpdDev + j)->wifi.ip4[3]);
			if (strIpEth == m_vFRD[i]->m_strEthernetIPAddress || strIPWifi == m_vFRD[i]->m_strWifiIPAddress)
			{
				m_vFRD[i]->SetDetector((g_pFpdDev + j));
				bSet[i] = true;
				break;
			}
		}
	}

	for (int i = 0; i < g_nFpdNum; i++)
	{
		if (bSet[i] == false)
			return false;
	}

	return true;
}

BOOL CDFutuRayManager::ConnectCheck()
{
	for (int i = 0; i < g_nFpdNum; i++)
	{
		if (Connect(i) == false)
			return false;
	}
	return true;
}

BOOL CDFutuRayManager::Connect(int nDetector)
{
	int ret = 0;
	CString strLog;
	if (nDetector >= g_nFpdNum)
	{
		strLog.Format(L"CDFutuRayManager::Disconnect: Fail becasue of nDetector(%d) is over than number(%d)", nDetector, g_nFpdNum);
		UniTrace(strLog);
		return false;
	}
	//Transfer selected cbSrerial to char
	g_bHasEvenCB = false;

	if (m_vFRD[nDetector]->m_strWifiIPAddress.GetLength() > 0 && m_vFRD[nDetector]->m_strEthernetIPAddress.GetLength() == 0) // wifi
	{
		g_nConnectId = ret = InxConnectFpd(m_vFRD[nDetector]->m_pFpdDev->serial, 1); //(serial, prefer)

		InxResultDisplay(ret);

		m_vFRD[nDetector]->m_nConnectID = g_nConnectId;
	}
	else if(m_vFRD[nDetector]->m_strWifiIPAddress.GetLength() == 0 && m_vFRD[nDetector]->m_strEthernetIPAddress.GetLength() > 0) // ethernet
	{
		g_nConnectId = ret = InxConnectFpd(m_vFRD[nDetector]->m_pFpdDev->serial, 0); //(serial, prefer)

		InxResultDisplay(ret);

		m_vFRD[nDetector]->m_nConnectID = g_nConnectId;
	}
	else
	{
		UniTrace(L"CDFutuRayManager::Connect: No condition to be matched.");
		return false;
	}

	ReceiveEvenCB();
	if (g_bIsConnect == false)
	{
		return false;
	}

	for (int i = 0; i < g_nFpdNum; i++)
	{
		m_vFRD[i]->m_bConnect = false;
	}
	m_vFRD[nDetector]->m_bConnect = true;

	return true;
}

BOOL CDFutuRayManager::Disconnect(int nDetector)
{
	int ret = 0;
	CString strLog;
	if (nDetector >= g_nFpdNum)
	{
		strLog.Format(L"CDFutuRayManager::Disconnect: Fail becasue of nDetector(%d) is over than number(%d)", nDetector, g_nFpdNum);
		UniTrace(strLog);
		return false;
	}
	//Transfer selected cbSrerial to char

	g_bHasEvenCB = false;

	ret = InxDisconnectFpd(m_vFRD[nDetector]->m_nConnectID); //(the detector index)

	InxResultDisplay(ret);

	ReceiveEvenCB();
	if (g_bIsConnect  = false)
	{
		return true;
	}
	return false;
}