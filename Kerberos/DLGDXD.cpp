#include "stdafx.h"
#include "DLGDXD.h"
#include "UniDataBox.h"
#include "MainFrm.h"

#define _GET_RAW_IMAGE			1
#define _GET_DXD_STATUS		2
#define _GET_PARAMETERS		3
#define _GET_DARK					4
#define _GET_BRIGHT				5
#define _GET_MONITORING		6
#define _GET_SYSTEMINFO		7
#define _GET_SET_PRE_READY	8
#define _GET_JOB_CANCEL		9

// For Local Update
void NotifyLGDXD(int msg, void *data);
void WriteLGDXDLog(lgdxd_error_t Err, int nFunc);
UINT WINAPI AcqLGDXD(void* pArgument);
UINT WINAPI AcqLGDXD2(void* pArgument);
typedef struct {
	CMainFrame* pMainFrm;
	CDetector* pDet;
	BYTE* pData;
} AcqArg;

extern CString g_strLGDXDMapFile;
extern CString g_strRawFileLoc;
int g_nWriteFileNum = 0;

extern BOOL g_bStopAcq;
extern BOOL g_bEnterGetRawImage;
extern CRITICAL_SECTION g_CritGetRawImage;

void SaveToFileOrder(void* data, int byteSize)
{
	FILE *fp = nullptr;
	CStringA strPathA;
	COleDateTime Datetime;
	CString strDateTime, strPath;
	Datetime = COleDateTime::GetCurrentTime();
	strDateTime.Format(_T("%04d%02d%02d_%02d%02d%02d.raw"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());
	strPath = g_strRawFileLoc + strDateTime;
	strPathA = strPath;
	//strPath.Format("D:\\LGEDXD_TEST%10ld%02d.raw",GetTickCount(), 	g_nWriteFileNum++);
	//const char* path = "D:\\LGEDXD_TEST.raw";

	const char* path = strPathA;
	fopen_s(&fp, path, "w+b");

	if (fp == nullptr)
		return;

	fwrite(data, 1, byteSize, fp);
	fclose(fp);
}

void SaveToFileCal(void* data, int byteSize)
{
	FILE *fp = nullptr;
	CStringA strPathA;
	COleDateTime Datetime;
	CString strDateTime, strPath;

	Datetime = COleDateTime::GetCurrentTime();
	strDateTime.Format(_T("%04d%02d%02d_%02d%02d%02d_cal.raw"), Datetime.GetYear(), Datetime.GetMonth(), Datetime.GetDay(), Datetime.GetHour(), Datetime.GetMinute(), Datetime.GetSecond());

	strPath = g_strRawFileLoc + strDateTime;
	strPathA = strPath;
	//fopen_s(&fp, strPath, "wb");
	//strPath.Format("D:\\LGEDXD_TEST%10ld%02d_cal.raw", GetTickCount(), g_nWriteFileNum++);
	//const char* path = "D:\\LGEDXD_TEST.raw";

	const char* path = strPathA;

	fopen_s(&fp, path, "w+b");

	if (fp == nullptr)
		return;

	fwrite(data, 1, byteSize, fp);

	fclose(fp);
}
CDLGDXD::CDLGDXD()
{
	InitializeCriticalSection(&m_Crit);

	calMap.badPixelMap	= NULL;
	calMap.gainMap			= NULL;
	calMap.meanDarkMap = NULL;
	calMap.offsetMap		= NULL;
	m_nStatus = 0;
	m_bRestart = FALSE;
	m_nDetType = LGDXD;
	m_bUseSetPreReady = FALSE;
}


CDLGDXD::~CDLGDXD()
{
	DeleteCriticalSection(&m_Crit);
}

BOOL CDLGDXD::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
//BOOL CDLGDXD::RunAcquisition()
{
	// Run Thread to connect & wait Acquisition
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	AcqArg* pArg = new AcqArg;
	pArg->pMainFrm = pMainFrm;
	pArg->pData  = m_pBufAcquiring;
	pArg->pDet = pDet;
	UINT dwThreadID = 0;

	g_bStopAcq = FALSE;
	
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqLGDXD, (void*)pArg, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}
	return TRUE;
}

BOOL CDLGDXD::RunAcquisition2(CMainFrame* pMainFrm, CDetector* pDet)
//BOOL CDLGDXD::RunAcquisition()
{
	// Run Thread to connect & wait Acquisition
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	AcqArg* pArg = new AcqArg;
	pArg->pMainFrm = pMainFrm;
	pArg->pData = m_pBufAcquiring;
	pArg->pDet = pDet;
	UINT dwThreadID = 0;

	g_bStopAcq = FALSE;
	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqLGDXD2, (void*)pArg, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}
	return TRUE;
}

BOOL CDLGDXD::Initialize()
{
	CStringA strLogA;
	CString strLog;
	strLog.Format(L">>>>> >>>>> Start Initializing LGDXD <<<<< <<<<<");
	UniTrace(strLog);
	try
	{
		lgdxd_error_t ERR_CODE;
		CUniDataBox* pBox = CUniDataBox::GetInstance();
		EnterCriticalSection(&m_Crit);
		if (pBox->m_bLGDXDStart == FALSE)
		{
			ERR_CODE = LGDXD_Start();
			if (ERR_CODE == LDRET_NET_INIT_ERROR)
			{
				UniTrace(L"[Initialize] Winsock Dll initialize error");
				LeaveCriticalSection(&m_Crit);
				m_bInitialized = FALSE;
				return FALSE;
			}
			else
			{
				pBox->m_bLGDXDStart = TRUE;

				strLog.Format(L"[Initialize] LGDXD START OK..");
				UniTrace(strLog);
			}
		}

		CStringA strIPAddressA;
		strIPAddressA = m_strEthernetIPAddress;
		ERR_CODE = LGDXD_SetCurrentIP(strIPAddressA);
		if (ERR_CODE == LDRET_INVALID_IPADDRESS)
		{
			UniTrace(L"[Initialize] IP Address is invalid.");
		}
		else
		{

			strLogA.Format("[Initialize] SET CURRENT IP (%s) OK..", strIPAddressA);
			UniTraceA(strLogA);
		}
#ifdef _DEBUG
		LGDXD_SetTimeout(1000);
#else
		LGDXD_SetTimeout(3000);
#endif

		m_nStatus = _DET_CONNECTED_ONLY_;

		ERR_CODE = LGDXD_GetDXDStatus();

		if (ERR_CODE != LDRET_STATUS_READY && ERR_CODE != 4130) // #519
		{
			strLog.Format(L"[Initialize] FAIL TO GET DXD STATUS OK..");
			UniTrace(strLog);
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
			LeaveCriticalSection(&m_Crit);
			m_bInitialized = FALSE;
			return FALSE;
		}
		else
		{
			strLog.Format(L"[Initialize] GET DXD STATUS OK..(%d)\n", ERR_CODE);
			UniTrace(strLog);
		}

		ERR_CODE = LGDXD_SetPreReady();

		if (ERR_CODE != LDRET_SUCCESS)
		{
			strLog.Format(L"SET PRE READY FAIL");
			UniTrace(strLog);
			WriteLGDXDLog(ERR_CODE, _GET_PARAMETERS);
			//m_bInitialized = FALSE;
			//return FALSE;
		}
		else
		{
			strLog.Format(L"SET PRE READY OK..");
			UniTrace(strLog);
		}

		//GetSystemInfo();

		//GetDetectorInfo();

		if (LGDXD_FAILED(LGDXD_GetParameters(&imgAcqParam))) {
			UniTrace(L"[Initialize] LGDXD_GetParameters Failed....");
			LeaveCriticalSection(&m_Crit);
			m_bInitialized = FALSE;
			return FALSE;
		}
		else
		{
			strLog.Format(L"[Initialize] LGDXD_GetParameters::Get Paremeters OK..");
			UniTrace(strLog);

			CStringA strLogA;
			strLogA.Format("[Initialize] Image Width: %d / Height: %d, Pixel Bit: %d, ExposureMode: %d, RefSaturation: %d", imgAcqParam.column, imgAcqParam.row, imgAcqParam.bpp, imgAcqParam.refSaturation);
			UniTraceA(strLogA);
		}

		calMap.size.row = imgAcqParam.row;
		calMap.size.column = imgAcqParam.column;

		if(calMap.meanDarkMap == NULL)
			calMap.meanDarkMap = new lgdxd_meandark_map_pixel_t[calMap.size.row*calMap.size.column];

		if(calMap.offsetMap == NULL)
			calMap.offsetMap = new lgdxd_offset_map_pixel_t[calMap.size.row*calMap.size.column];

		if(calMap.gainMap == NULL)
			calMap.gainMap = new lgdxd_gain_map_pixel_t[calMap.size.row*calMap.size.column];

		if(calMap.badPixelMap  == NULL)
			calMap.badPixelMap = new lgdxd_bad_pixel_map_pixel_t[calMap.size.row*calMap.size.column];

		
		CStringA strMapFileA;
		strMapFileA = g_strLGDXDMapFile + m_strAlias;

		strLog.Format(L"[Initialize] LGDXD MAP FILE: %s", g_strLGDXDMapFile + m_strAlias);
		UniTrace(strLog);

		ERR_CODE = LGDXD_GetCalibrationMapsFromFolder(&calMap, strMapFileA);
		if (ERR_CODE != LDRET_SUCCESS)
		{
			if (ERR_CODE == LDRET_INVALID_FILE_DATA)
			{
				UniTrace(L"[Initialize] Fail to get calibration maps from folder : file open fail");
			}
			else if (ERR_CODE == LDRET_INVALID_FILE_SIZE)
			{
				UniTrace(L"[Initialize] Fail to get calibration maps from folder : file read fail");
			}
			LeaveCriticalSection(&m_Crit);
			m_bInitialized = FALSE;
			return FALSE;
		}
		else
		{
			strLog.Format(L"[Initialize] Get Calibration Maps From Folder OK..");
			UniTrace(strLog);
		}
		strLog.Format(L">>>>> >>>>> End Initializing LGDXD <<<<< <<<<<");
		UniTrace(strLog);
	}
	catch(...)
	{
		LeaveCriticalSection(&m_Crit);
		m_bInitialized = FALSE;
		return FALSE;
	}
	LeaveCriticalSection(&m_Crit);
	m_bInitialized = TRUE;
	return TRUE;
}

BOOL CDLGDXD::StopAcquisition()
{
	CString strLog;
	lgdxd_error_t ERR_CODE;
	int nWaiting = 0;

	g_bStopAcq = TRUE;

	m_bInitialized = FALSE;

	ERR_CODE = LGDXD_CancelJob();
	strLog.Format(L"StopAcquisition(): LGDXD_CancelJob");
	UniTrace(strLog);

	if (ERR_CODE != LDRET_SUCCESS)
	{
		WriteLGDXDLog(ERR_CODE, _GET_JOB_CANCEL);

		while (nWaiting < 1) // Wait 10 sec.
		{
			Sleep(200);
			ERR_CODE = LGDXD_CancelJob();
			if (ERR_CODE == LDRET_SUCCESS)
			{
				m_nStatus = _DET_WAITING_IMAGE_;
				strLog.Format(L"StopAcquisition: Successful of Job Cancel (Retry)");
				UniTrace(strLog);
				return TRUE;
			}
			else
			{
				strLog.Format(L"StopAcquisition: Waiting Job Cancel");
				UniTrace(strLog);
				WriteLGDXDLog(ERR_CODE, _GET_JOB_CANCEL);
				nWaiting++;
			}
		}
	}
	else
	{
		m_nStatus = _DET_CONNECTED_ONLY_;
		strLog.Format(L"StopAcquisition: Successful of Job Cancel");
		UniTrace(strLog);
		Sleep(300);
		return TRUE;
	}
	return FALSE;
}

BOOL CDLGDXD::Finalize()
{
	lgdxd_error_t ERR_CODE;

	if (calMap.meanDarkMap != NULL)
	{
		delete[] calMap.meanDarkMap;
		calMap.meanDarkMap = NULL;
	}
	if (calMap.offsetMap != NULL)
	{
		delete[] calMap.offsetMap;
		calMap.offsetMap = NULL;
	}
	if (calMap.gainMap != NULL)
	{
		delete[] calMap.gainMap;
		calMap.gainMap = NULL;
	}
	if (calMap.badPixelMap != NULL)
	{
		delete[] calMap.badPixelMap;
		calMap.badPixelMap = NULL;
	}

	ERR_CODE = LGDXD_End();
	if (ERR_CODE != LDRET_SUCCESS)
	{
		if (ERR_CODE == WSANOTINITIALISED)
		{
			UniTrace(L"WSA Startup90 is called with fail s tatus");
		}
		else if (ERR_CODE == WSAENETDOWN)
		{
			UniTrace(L"Abnormal network system status");
		}
		else if (ERR_CODE == WSAEINPROGRESS)
		{
			Sleep(500);
			UniTrace(L"The service provider is still processing a callback function.");
			//ERR_CODE = LGDXD_End();
		}
		return FALSE;
	}
	return TRUE;
}

BOOL CDLGDXD::IsConnected()
{
	lgdxd_error_t ERR_CODE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	try
	{
		ERR_CODE = LGDXD_GetDXDStatus();
		UniTrace(L"IsConnected() Requested.");
		if (ERR_CODE != LDRET_STATUS_READY)
		{
			m_bInitialized = FALSE;
			g_bStopAcq = TRUE;
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);

			return FALSE;
		}
		else
		{
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);

			return TRUE;
		}
	}
	catch(...)
	{
		return FALSE;
	}
}

BOOL CDLGDXD::IsDXDWaitingImage()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	lgdxd_error_t ERR_CODE;
	//EnterCriticalSection(&m_Crit);
	try
	{
		ERR_CODE = LGDXD_GetDXDStatus();

		UniTrace(L"IsDXDWaitingImage() Requested.");

		if (ERR_CODE == LDRET_STATUS_WINDOW_OPEN)
		{
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
			//LeaveCriticalSection(&m_Crit);
			return TRUE;
		}
		else
		{
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
			//LeaveCriticalSection(&m_Crit);
			return FALSE;
		}
		return TRUE;
	}
	catch(...)
	{
		//LeaveCriticalSection(&m_Crit);
		return FALSE;
	}
}

BOOL CDLGDXD::Reconnect()
{
	// Cancel Waiting
	try
	{
//		EnterCriticalSection(&m_Crit);

		LGDXD_CLOSE_SOCKET();

		//lgdxd_error_t ERR_CODE = LGDXD_CancelJob();

		//if (ERR_CODE != LDRET_SUCCESS)
		//{
		//	if (ERR_CODE == LDRET_SEND_PACKET_ERROR)
		//	{
		//		UniTrace(L"Reconnect: Cancel Job FAil : LDRET_SEND_PACKET_ERROR");
		//	}
		//	else if (ERR_CODE == LDRET_INVALID_PACKET_HEADER)
		//	{
		//		UniTrace(L"Reconnect: Cancel Job FAil : LDRET_INVALID_PACKET_HEADER");
		//	}
		//	else if (ERR_CODE == LDRET_RECEIVE_PACKET_ERROR)
		//	{
		//		UniTrace(L"Reconnect: Cancel Job FAil : LDRET_RECEIVE_PACKET_ERROR");
		//	}
		//	else if (ERR_CODE == LDRET_SOCKET_DISCONNECTION_ERROR) // added by 1.9 SDK
		//	{
		//		UniTrace(L"Reconnect: Cancel Job FAil : Disconnection fail");
		//	}
		//	else
		//	{
		//		UniTrace(L"Reconnect: Cancel Job FAil : Error");
		//		return FALSE;
		//	}
		//}
		//else
		//{
		//	UniTrace(L"Reconnect: LGDXD_CancelJob: Successful");
		//}
		//// Reconnect
		//CStringA strIPAddressA, strLogA;

		//strIPAddressA = m_strEthernetIPAddress;

		//ERR_CODE == LGDXD_SetCurrentIP(strIPAddressA);

		//if (ERR_CODE == LDRET_INVALID_IPADDRESS)
		//{
		//	strLogA.Format("Reconnect: IP Address (%s) is invalid.", strIPAddressA);
		//	UniTraceA(strLogA);
		//}
		//else
		//{
		//	strLogA.Format("Reconnect: Successful to set IP (%s)", strIPAddressA);
		//	UniTraceA(strLogA);
		//}

		//LGDXD_SetTimeout(5000);

		//ERR_CODE = LGDXD_GetDXDStatus();
		//if (ERR_CODE == LDRET_SUCCESS)
		//{
		//	UniTrace(L"Reconnect: ERR_CODE !=LDRET_STATUS_FAIL || ERR_CODE != LDRET_STATUS_BUSY");
		//	m_nStatus = _DET_CONNECTED_ONLY_;
		//	UniTrace(L"Reconnect: Set Status as _DET_CONNECTED_ONLY_");
		////	LeaveCriticalSection(&m_Crit);
		//	return TRUE;
		//}
		//else
		//{
		//	m_nStatus = _DET_DISCONNECTED_;
		//	UniTrace(L"Reconnect: Set Status as _DET_DISCONNECTED_");
		//	//LeaveCriticalSection(&m_Crit);
		//	return FALSE;
		//}
	}
	catch (...)
	{
	//	LeaveCriticalSection(&m_Crit);
		return FALSE;
	}

}

BOOL CDLGDXD::ResetDXD()
{
	lgdxd_error_t ERR_CODE;
	CString strLog;
	try
	{
	//	EnterCriticalSection(&m_Crit);

		ERR_CODE = LGDXD_GetDXDStatus();
		if (ERR_CODE != LDRET_STATUS_READY)
		{
			WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
			return FALSE;
		}
		strLog.Format(L"ResetDXD: LGDXD_ResetProcess()");
		UniTrace(strLog);

		LGDXD_ResetProcess();
		int t = 0;
		while (1) // waiting 10 seconds
		{
			Sleep(100);
			ERR_CODE = LGDXD_GetDXDStatus();
			if (ERR_CODE != LDRET_STATUS_FAIL)
			{
				strLog.Format(L"ResetDXD: Break by Get DXD Status Not Fail");
				UniTrace(strLog);
				break;
			}

			strLog.Format(L"ResetDXD: Wainting Reset on 100ms");
			UniTrace(strLog);
			t++;
			if (t == 100)
			{
				strLog.Format(L"ResetDXD: Break by time over");
				UniTrace(strLog);
				break;
			}
				
		}
	}
	catch (...)
	{
	//	LeaveCriticalSection(&m_Crit);
		return FALSE;
	}
//	LeaveCriticalSection(&m_Crit);
	return TRUE;
}

BOOL CDLGDXD::GetSystemInfo()
{
	//LGDXD_SYSTEM_INFO sysInfo;
	lgdxd_error_t ERR_CODE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	try
	{

		m_bUseSetPreReady = TRUE;

		if (m_bInitialized == FALSE)
		{
			return FALSE;
		}
		//EnterCriticalSection(&m_Crit);
		//ERR_CODE = LGDXD_GetDXDStatus();
		//if (ERR_CODE != LDRET_STATUS_READY)
		//{
		//	strLog.Format(L"[GetDetectorInfo] FAIL TO GET DXD STATUS...");
		//	UniTrace(strLog);
		//	WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
		//	//LeaveCriticalSection(&m_Crit);
		//	return FALSE;
		//}
		//else
		//{
		//	strLog.Format(L"[GetDetectorInfo] GET DXD STATUS OK..");
		//}

		ERR_CODE = LGDXD_GetSystemInfo(&systemInfo);
		if (ERR_CODE != LDRET_SUCCESS)
		{
			//LeaveCriticalSection(&m_Crit);
			WriteLGDXDLog(ERR_CODE, _GET_PARAMETERS);
			return FALSE;
		}
		else
		{
			m_strSerialNo = systemInfo.serialNo;
			strLog.Format(L"[GetSystemInfo] GET SYSTEM INFO OK..\n");
			UniTrace(strLog);

			TraceSystemInfo();
		}
		m_bWifiAvailable = systemInfo.wifiEnable;
	}
	catch (...)
	{
		LeaveCriticalSection(&m_Crit);
		return FALSE;
	}
	//LeaveCriticalSection(&m_Crit);
	return TRUE;
}

BOOL CDLGDXD::GetDetectorInfo()
{
	lgdxd_error_t ERR_CODE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	CStringA strLogA;
	try
	{
		if (m_bInitialized == FALSE)
		{
			return FALSE;
		}

		//ERR_CODE = LGDXD_GetDXDStatus();

		//if (ERR_CODE != LDRET_STATUS_READY)
		//{
		//	strLog.Format(L"[GetDetectorInfo] FAIL TO GET DXD STATUS OK..");
		//	UniTrace(strLog);
		//	WriteLGDXDLog(ERR_CODE, _GET_DXD_STATUS);
		//	//LeaveCriticalSection(&m_Crit);

		//	return FALSE;
		//}
		//else
		//{
		//	strLog.Format(L"[GetDetectorInfo] GET DXD STATUS OK..");
		//}


		ERR_CODE = LGDXD_GetDXDMonitoring(&dxdMonitoring);
		WriteLGDXDLog(ERR_CODE, _GET_MONITORING);
		if (ERR_CODE == LDRET_SUCCESS)
		{
			if (dxdMonitoring.batteryPower == 0)
			{
				m_nBatteryCharge = 5; // AC Power
				m_bBatteryUse = FALSE;
			}				
			else if (dxdMonitoring.batteryPower > 80)
			{
				m_nBatteryCharge = 3;
				m_bBatteryUse = TRUE;
			}
				
			else if (dxdMonitoring.batteryPower > 40 && dxdMonitoring.batteryPower <= 80)
			{
				m_nBatteryCharge = 2;
				m_bBatteryUse = TRUE;
			}
				
			else if (dxdMonitoring.batteryPower > 1 && dxdMonitoring.batteryPower <= 40)
			{
				m_nBatteryCharge = 1;
				m_bBatteryUse = TRUE;
			}

			if (dxdMonitoring.batteryPower > 15)
			{
				pBox->m_bBatteryAlarm = TRUE;
			}
			else
			{
				if (dxdMonitoring.batteryPower > -1)
				{
					if (pBox->m_bBatteryAlarm == TRUE  && m_bBatteryUse == TRUE)
					{
						CString str;
						str.Format(L"[%s] Low Battery (%d %%). Please Check The Battery Power.\n", m_strAlias, dxdMonitoring.batteryPower);
						AfxMessageBox(str);
						pBox->m_bBatteryAlarm = FALSE;
					}
				}
			}

			if (dxdMonitoring.wifiSignalLevel > 3)
				m_nWifiSignal = 3;
			else if(dxdMonitoring.wifiSignalLevel > 1 && dxdMonitoring.wifiSignalLevel <= 3 )
				m_nWifiSignal = 2;
			else
				m_nWifiSignal = 1;

			m_bUseWifi = dxdMonitoring.wifiStatus; // connected or disconnected.

			m_bEthernet = dxdMonitoring.ethernetStatus;
			
			strLogA.Format("[GetDetectorInfo] - Battery Charte (%d), BatteryUse(%s), Wifi Signal (%d), Use Wifi(%s), Use Ethernet(%s)\n", 
				dxdMonitoring.batteryPower, m_bBatteryUse ? "T":"F", dxdMonitoring.wifiSignalLevel, dxdMonitoring.wifiStatus ? "T":"F", dxdMonitoring.ethernetStatus ? "T" : "F");
			
			m_nBatteryPercent = dxdMonitoring.batteryPower;
			
			UniTraceA(strLogA);
		}
		else
		{
			m_nBatteryCharge = 0;
			m_bBatteryUse = FALSE;
			m_nWifiSignal = 0;
			m_bUseWifi = FALSE; // connected or disconnected.
			m_bEthernet = FALSE;
			m_nBatteryPercent = 0;
			strLogA.Format("[GetDetectorInfo] - Battery Charte (%d), BatteryUse(%s), Wifi Signal (%d), Use Wifi(%s), Use Ethernet(%s)\n",
				dxdMonitoring.batteryPower, m_bBatteryUse ? "T" : "F", dxdMonitoring.wifiSignalLevel, dxdMonitoring.wifiStatus ? "T" : "F", dxdMonitoring.ethernetStatus ? "T" : "F");
			UniTraceA(strLogA);
		}
	}
	catch (...)
	{
		//LeaveCriticalSection(&m_Crit);
		return FALSE;
	}
	//LeaveCriticalSection(&m_Crit);
	return TRUE;
}

int CDLGDXD::GetCurStatus()
{
	int nStatus = -1;
	nStatus = m_nStatus;
	return nStatus;
}

void CDLGDXD::TraceSystemInfo()
{
	CStringA strLogA;
	strLogA.Format("[GetSystemInfo] DXD Production Date: %s, Model Type: %s, Serial No: %s, Install Date: %s\n", systemInfo.productData, systemInfo.model, systemInfo.serialNo, systemInfo.installDate);
	UniTraceA(strLogA);

	strLogA.Format("[GetSystemInfo] Wifi Enable: %d, Time Format: %d, Auto Sleep: %d, Auto Power off: %d\n", systemInfo.wifiEnable, systemInfo.timeFormat, systemInfo.autoSleep, systemInfo.autoPowerOff);
	UniTraceA(strLogA);
	
	strLogA.Format("[GetSystemInfo] Firmware major version (%d) / minor version (%d) / release version (%d)\n", systemInfo.fwMajorVersion, systemInfo.fwMinorVersion, systemInfo.fwReleaseVersion);
	UniTraceA(strLogA);
}

UINT WINAPI AcqLGDXD(void* pArgument)
{
	AcqArg* pArg = (AcqArg*)pArgument;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CMainFrame* pMainFrm = pArg->pMainFrm;
	CDLGDXD* pLGDXD = (CDLGDXD*)pArg->pDet;
	BYTE* pData = pArg->pData;
	lgdxd_error_t ERR_CODE;
	LGDXD_GetParameters(&pLGDXD->imgAcqParam);
	int nTick = GetTickCount();
	CString strLog;
	CString strLogA;
	
	while (TRUE)
	{
		image_acq_mode_t mode = pLGDXD->imgAcqParam.exposureMode == 0 ? AUTO : MANUAL;
		//				LGDXD_IMAGE output;
		pLGDXD->inputImage.row = pLGDXD->imgAcqParam.row;
		pLGDXD->inputImage.column = pLGDXD->imgAcqParam.column;
		//pLGDXD->inputImage.data = new lgdxd_image_pixel_t[inputImage.row*inputImage.column];
		pLGDXD->inputImage.data = new lgdxd_image_pixel_t[pLGDXD->inputImage.row*pLGDXD->inputImage.column];

		pLGDXD->frame.row = pLGDXD->imgAcqParam.row;
		pLGDXD->frame.column = pLGDXD->imgAcqParam.column;
		pLGDXD->frame.data = new lgdxd_image_pixel_t[pLGDXD->imgAcqParam.row*pLGDXD->imgAcqParam.column];

		if (mode == AUTO)
		{
			UniTrace(L"[AcqLGDXD] - mode = auto, row=%d, column=%d \n", pLGDXD->inputImage.row, pLGDXD->inputImage.column);
		}
		else
		{
			UniTrace(L"[AcqLGDXD] - mode = manual, row=%d, column=%d \n", pLGDXD->inputImage.row, pLGDXD->inputImage.column);
		}
		int nWaiting = 0;
		ERR_CODE = LGDXD_GetDXDStatus();
		if (ERR_CODE != LDRET_STATUS_READY)
		{
			while (nWaiting < 2) // Wait 10 sec.
			{
				Sleep(100);
				ERR_CODE = LGDXD_GetDXDStatus();
				if (ERR_CODE == LDRET_STATUS_READY)
				{
					pLGDXD->m_nStatus = _DET_WAITING_IMAGE_;
					strLog.Format(L"[AcqLGDXD]: Ready LDRET_STATUS_READY");
					UniTrace(strLog);
					break;
				}
				else
				{
					strLog.Format(L"[AcqLGDXD]: Waiting LDRET_STATUS_READY");
					UniTrace(strLog);
					nWaiting++;
				}
			}
		}
		else
		{
			pLGDXD->m_nStatus = _DET_WAITING_IMAGE_;
			strLog.Format(L"[AcqLGDXD]: Ready LDRET_STATUS_READY");
			UniTrace(strLog);
		}
		Sleep(100);

		//if (pLGDXD->m_bUseSetPreReady == TRUE)
		//{
		//	ERR_CODE = LGDXD_SetPreReady();

		//	if (ERR_CODE != LDRET_SUCCESS)
		//	{
		//		strLog.Format(L"[AcqLGDXD] : SET PRE READY FAIL");
		//		UniTrace(strLog);
		//		WriteLGDXDLog(ERR_CODE, _GET_PARAMETERS);

		//	}
		//	else
		//	{
		//		strLog.Format(L"[AcqLGDXD] : SET PRE READY OK..");
		//		UniTrace(strLog);
		//	}
		//	pLGDXD->m_bUseSetPreReady = FALSE;
		//}

		LGDXD_CancelJob();
		strLog.Format(L"[AcqLGDXD]: Prepare GetRawImage - LGDXD_CancelJob");
		UniTrace(strLog);

		//Sleep(500);

		strLog.Format(L"[AcqLGDXD]: Enter LGDXD_GetRawImage");
		UniTrace(strLog);
		pLGDXD->m_nStatus = _DET_WAITING_IMAGE_;
		
		g_bEnterGetRawImage = TRUE;
		
		ERR_CODE = LGDXD_GetRawImage(pLGDXD->inputImage.data, pLGDXD->inputImage.row, pLGDXD->inputImage.column, mode, NotifyLGDXD);
		
		g_bEnterGetRawImage = FALSE;

		strLog.Format(L"[AcqLGDXD]: LGDXD_GetRawImage returned, g_bStopped %d.", g_bStopAcq);
		UniTrace(strLog);

		if (g_bStopAcq == TRUE)
		{
			strLog.Format(L"[AcqLGDXD]: STOP ACQUISITION CALLED");
			UniTrace(strLog);
			
			if (pLGDXD->inputImage.data != NULL)
			{
				delete[] pLGDXD->inputImage.data;
				pLGDXD->inputImage.data = NULL;
			}
			
			if (pLGDXD->frame.data != NULL)
			{
				delete[] pLGDXD->frame.data;
				pLGDXD->frame.data = NULL;
			}

			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			if (pArg != NULL)
			{
				delete pArg;
			}
			return 0;
		}

		if (ERR_CODE != LDRET_SUCCESS)
		{
			strLog.Format(L"[AcqLGDXD]: Error LGDXD_GetRawImage. Break the while loop");
			UniTrace(strLog);
			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			WriteLGDXDLog(ERR_CODE, _GET_RAW_IMAGE);

			if (pLGDXD->inputImage.data != NULL)
			{
				delete[] pLGDXD->inputImage.data;
				pLGDXD->inputImage.data = NULL;
			}
			if (pLGDXD->frame.data != NULL)
			{
				delete[] pLGDXD->frame.data;
				pLGDXD->frame.data = NULL;
			}
			break;
		}

		SaveToFileOrder(pLGDXD->inputImage.data, sizeof(lgdxd_image_pixel_t)*pLGDXD->inputImage.row*pLGDXD->inputImage.column);
		/*delete[] pLGDXD->inputImage.data;
		pLGDXD->inputImage.data = NULL;*/

		strLog.Format(L"[AcqLGDXD]: Enter LGDXD_CalibrateImage");
		UniTrace(strLog);

		ERR_CODE = LGDXD_CalibrateImage(pLGDXD->frame.data, pLGDXD->inputImage.data, &pLGDXD->calMap, pLGDXD->imgAcqParam, 0);

		if (ERR_CODE != LDRET_SUCCESS)
		{
			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			strLog.Format(L"[AcqLGDXD]: ERROR LGDXD_CalibrateImage (LDRET_INVALID_ARGUMENT)");
			UniTrace(strLog);

			delete[] pLGDXD->inputImage.data;

			pBox->SetCurrentDetector(pLGDXD); // Set Current Detector received Image.
			
			pLGDXD->inputImage.row = 0;
			pLGDXD->inputImage.column = 0;
			pLGDXD->inputImage.data = NULL;
			continue;
		}
		strLog.Format(L"[AcqLGDXD]: Return LGDXD_CalibrateImage");
		UniTrace(strLog);

		SaveToFileCal(pLGDXD->frame.data, sizeof(lgdxd_image_pixel_t)*pLGDXD->inputImage.row*pLGDXD->inputImage.column);

		strLog.Format(L"[AcqLGDXD]: Return SaveToFileCal()");
		UniTrace(strLog);

		delete[] pLGDXD->inputImage.data;

		strLog.Format(L"[AcqLGDXD]: Delete input image");
		UniTrace(strLog);

		pLGDXD->m_pBufAcquired = (BYTE*)pLGDXD->frame.data;
		
		strLog.Format(L"[AcqLGDXD]: Set Cur Det : [%s]", pLGDXD->m_strAlias);
		UniTrace(strLog);
		
		pBox->SetCurrentDetector(pLGDXD); // Set Current Detector received Image.

		strLog.Format(L"[AcqLGDXD] - Call CMainFrame::OnTimer call SetAcqRawImage() to load image");
		UniTrace(strLog);

		pMainFrm->SetTimer(1001, 100, NULL); // Load raw file by

		pLGDXD->inputImage.row = 0;
		pLGDXD->inputImage.column = 0;
		pLGDXD->inputImage.data = NULL;
	}

	if (pLGDXD->IsRestart() == FALSE)
	{
		strLog.Format(L"[AcqLGDXD]  will be closed and CMainFrame::OnTimer call RunAcquisition() to load image");
		UniTrace(strLog);

		if (ERR_CODE == LDRET_STATUS_BUSY)
			pLGDXD->m_nStatus = _DET_BUSY_;
		else
			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;

		pMainFrm->SetTimer(1002, 500, NULL);
	}
	else
		pLGDXD->SetRestart(FALSE);
	
	if (pArg != NULL)
	{
		delete pArg;
	}
	return 0;
}

UINT WINAPI AcqLGDXD2(void* pArgument)
{
	AcqArg* pArg = (AcqArg*)pArgument;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CMainFrame* pMainFrm = pArg->pMainFrm;
	CDLGDXD* pLGDXD = (CDLGDXD*)pArg->pDet;
	BYTE* pData = pArg->pData;
	lgdxd_error_t ERR_CODE;
	LGDXD_GetParameters(&pLGDXD->imgAcqParam);
	int nTick = GetTickCount();
	CString strLog;
	CString strLogA;

	//while (TRUE)
	{
		EnterCriticalSection(&g_CritGetRawImage);

		image_acq_mode_t mode = pLGDXD->imgAcqParam.exposureMode == 0 ? AUTO : MANUAL;
		//				LGDXD_IMAGE output;
		pLGDXD->inputImage.row = pLGDXD->imgAcqParam.row;
		pLGDXD->inputImage.column = pLGDXD->imgAcqParam.column;
		//pLGDXD->inputImage.data = new lgdxd_image_pixel_t[inputImage.row*inputImage.column];
		pLGDXD->inputImage.data = new lgdxd_image_pixel_t[pLGDXD->inputImage.row*pLGDXD->inputImage.column];

		pLGDXD->frame.row = pLGDXD->imgAcqParam.row;
		pLGDXD->frame.column = pLGDXD->imgAcqParam.column;
		pLGDXD->frame.data = new lgdxd_image_pixel_t[pLGDXD->imgAcqParam.row*pLGDXD->imgAcqParam.column];

		if (mode == AUTO)
		{
			UniTrace(L"[AcqLGDXD] - mode = auto, row=%d, column=%d \n", pLGDXD->inputImage.row, pLGDXD->inputImage.column);
		}
		else
		{
			UniTrace(L"[AcqLGDXD] - mode = manual, row=%d, column=%d \n", pLGDXD->inputImage.row, pLGDXD->inputImage.column);
		}

		strLog.Format(L"[AcqLGDXD]: Enter LGDXD_GetRawImage");
		UniTrace(strLog);
		pLGDXD->m_nStatus = _DET_WAITING_IMAGE_;

		g_bEnterGetRawImage = TRUE;

		ERR_CODE = LGDXD_GetRawImage(pLGDXD->inputImage.data, pLGDXD->inputImage.row, pLGDXD->inputImage.column, mode, NotifyLGDXD);

		g_bEnterGetRawImage = FALSE;

		strLog.Format(L"[AcqLGDXD]: LGDXD_GetRawImage returned, g_bStopped %d.", g_bStopAcq);
		UniTrace(strLog);

		if (g_bStopAcq == TRUE)
		{
			strLog.Format(L"[AcqLGDXD]: STOP ACQUISITION CALLED");
			UniTrace(strLog);

			if (pLGDXD->inputImage.data != NULL)
			{
				delete[] pLGDXD->inputImage.data;
				pLGDXD->inputImage.data = NULL;
			}

			if (pLGDXD->frame.data != NULL)
			{
				delete[] pLGDXD->frame.data;
				pLGDXD->frame.data = NULL;
			}

			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			if (pArg != NULL)
			{
				delete pArg;
			}
			LeaveCriticalSection(&g_CritGetRawImage);

			return 0;
		}

		if (ERR_CODE != LDRET_SUCCESS)
		{
			strLog.Format(L"[AcqLGDXD]: Error LGDXD_GetRawImage. Break the while loop");
			UniTrace(strLog);
			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			WriteLGDXDLog(ERR_CODE, _GET_RAW_IMAGE);

			if (pLGDXD->inputImage.data != NULL)
			{
				delete[] pLGDXD->inputImage.data;
				pLGDXD->inputImage.data = NULL;
			}
			if (pLGDXD->frame.data != NULL)
			{
				delete[] pLGDXD->frame.data;
				pLGDXD->frame.data = NULL;
			}
			if (pArg != NULL)
			{
				delete pArg;
			}

			if (ERR_CODE == LDRET_INVALID_SOCKET)
			{
				LGDXD_CLOSE_SOCKET();

				strLog.Format(L"[AcqLGDXD]  INVALID SOCKET ERROR. Please reconnect detector manually");

				AfxMessageBox(strLog);

				LeaveCriticalSection(&g_CritGetRawImage);

				return 0;
			}
			if (ERR_CODE != LDRET_PREHANDSHAKE_WINDOW_OPEN_ERROR)
			{
				strLog.Format(L"[AcqLGDXD]  will be closed and CMainFrame::OnTimer call RunAcquisition() to load image");
				UniTrace(strLog);

				if (ERR_CODE == LDRET_STATUS_BUSY)
					pLGDXD->m_nStatus = _DET_BUSY_;
				else
					pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;

				pMainFrm->SetTimer(1002, 300, NULL); // Run Acquisition when error GetRawImage except by GetStatus().
			}

			LeaveCriticalSection(&g_CritGetRawImage);

			return 0;
		}

		SaveToFileOrder(pLGDXD->inputImage.data, sizeof(lgdxd_image_pixel_t)*pLGDXD->inputImage.row*pLGDXD->inputImage.column);
		/*delete[] pLGDXD->inputImage.data;
		pLGDXD->inputImage.data = NULL;*/

		strLog.Format(L"[AcqLGDXD]: Enter LGDXD_CalibrateImage");
		UniTrace(strLog);

		ERR_CODE = LGDXD_CalibrateImage(pLGDXD->frame.data, pLGDXD->inputImage.data, &pLGDXD->calMap, pLGDXD->imgAcqParam, 0);

		if (ERR_CODE != LDRET_SUCCESS)
		{
			pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;
			strLog.Format(L"[AcqLGDXD]: ERROR LGDXD_CalibrateImage (LDRET_INVALID_ARGUMENT)");
			UniTrace(strLog);

			if (pLGDXD->inputImage.data != NULL)
			{
				delete[] pLGDXD->inputImage.data;
				pLGDXD->inputImage.row = 0;
				pLGDXD->inputImage.column = 0;
				pLGDXD->inputImage.data = NULL;
			}
			if (pLGDXD->frame.data != NULL)
			{
				delete[] pLGDXD->frame.data;
				pLGDXD->frame.data = NULL;
			}
			pBox->SetCurrentDetector(pLGDXD); // Set Current Detector received Image.
			if (pArg != NULL)
			{
				delete pArg;
			}
			LeaveCriticalSection(&g_CritGetRawImage);
			return 0;
		}
		strLog.Format(L"[AcqLGDXD]: Return LGDXD_CalibrateImage");
		UniTrace(strLog);

		SaveToFileCal(pLGDXD->frame.data, sizeof(lgdxd_image_pixel_t)*pLGDXD->inputImage.row*pLGDXD->inputImage.column);

		strLog.Format(L"[AcqLGDXD]: Return SaveToFileCal()");
		UniTrace(strLog);

		delete[] pLGDXD->inputImage.data;

		strLog.Format(L"[AcqLGDXD]: Delete input image");
		UniTrace(strLog);

		pLGDXD->m_pBufAcquired = (BYTE*)pLGDXD->frame.data;

		strLog.Format(L"[AcqLGDXD]: Set Cur Det : [%s]", pLGDXD->m_strAlias);
		UniTrace(strLog);

		pBox->SetCurrentDetector(pLGDXD); // Set Current Detector received Image.

		strLog.Format(L"[AcqLGDXD] - Call CMainFrame::OnTimer call SetAcqRawImage() to load image");
		UniTrace(strLog);

		LeaveCriticalSection(&g_CritGetRawImage);

		pMainFrm->SetTimer(1001, 100, NULL); // Load raw file by

		pLGDXD->inputImage.row = 0;
		pLGDXD->inputImage.column = 0;
		pLGDXD->inputImage.data = NULL;
	}

	//if (pLGDXD->IsRestart() == FALSE)
	//{
	//	strLog.Format(L"[AcqLGDXD]  will be closed and CMainFrame::OnTimer call RunAcquisition() to load image");
	//	UniTrace(strLog);

	//	if (ERR_CODE == LDRET_STATUS_BUSY)
	//		pLGDXD->m_nStatus = _DET_BUSY_;
	//	else
	//		pLGDXD->m_nStatus = _DET_CONNECTED_ONLY_;

	//	pMainFrm->SetTimer(1002, 500, NULL);
	//}
	//else
	//	pLGDXD->SetRestart(FALSE);

	if (pArg != NULL)
	{
		delete pArg;
	}
	return 0;
}

void NotifyLGDXD(int msg, void *data)
{
	switch (msg)
	{
	case NOTIFY_CHECK_TRIGGER:		// AED signal trigger in AED mode
									//			WriteMessageOnConsole("Check trigger");
									//printf("Notify, NOTIFY_CHECK_TRIGGER \n");
		break;
	case NOTIFY_PREPARE_SIGNAL:		// prepare signal detect in Manual mode
									//			WriteMessageOnConsole("Prepare signal");
									//printf("Notify, NOTIFY_PREPARE_SIGNAL \n");
		break;
	case NOTIFY_EXPOSURE_SIGNAL:	// exposure signal detect in Manual mode
									//			WriteMessageOnConsole("Exposure signal");
									//printf("Notify, NOTIFY_EXPOSURE_SIGNAL \n");
		break;
	case NOTIFY_IMAGE_ACQUIRED:		// image acquired from DXD
									//			WriteMessageOnConsole("image acquired signal");
									//printf("Notify, NOTIFY_IMAGE_ACQUIRED \n");
		break;
	default:
		break;
	}
}

void WriteLGDXDLog(lgdxd_error_t Err, int nFunc)
{
	switch (nFunc)
	{
	case _GET_RAW_IMAGE:
	case _GET_DARK:
	case _GET_BRIGHT:
		if (Err == LDRET_SEND_PACKET_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Sending packet fail");
		else if (Err == LDRET_INVALID_PACKET_HEADER)
			UniTrace(L"Get Raw/Dark/Bright Image : Invalid header received");
		else if (Err == LDRET_RECEIVE_PACKET_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Invalid data received");
		else if (Err == LDRET_INVALID_ARGUMENT)
			UniTrace(L"Get Raw/Dark/Bright Image : Invalid parameter");
		else if (Err == LDRET_INVALID_DATA_SIZE)
			UniTrace(L"Get Raw/Dark/Bright Image : Received data size discordance");
		else if (Err == LDRET_PREHANDSHAKE_READY_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Prehandshake not ready");
		else if (Err == LDRET_PREHANDSHAKE_PREPARE_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Prehandshake operation error");
		else if (Err == LDRET_PREHANDSHAKE_WINDOW_OPEN_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Window open error");
		else if (Err == LDRET_PREHANDSHAKE_WINDOW_CLOSED_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Window close fail");
		else if (Err == LDRET_PREHANDSHAKE_IMAGE_READY_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Image not ready");
		else if (Err == LDRET_POSTHANDSHAKE_CLEARING_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Clearing error");
		else if (Err == LDRET_POSTHANDSHAKE_POWER_SAVING_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Power save mode change error");
		else if (Err == LDRET_POSTHANDSHAKE_READY_ERROR)
			UniTrace(L"Get Raw/Dark/Bright Image : Posthandshake not ready");
		else
			UniTrace(L"Get Raw/Dark/Bright Image : Error (%d)", Err);
		break;
	case _GET_DXD_STATUS:
		if (Err == LDRET_STATUS_READY)
			UniTrace(L"Get Status : Status ready");
		else if (Err == LDRET_STATUS_BUSY)
			UniTrace(L"Get Status : Status busy");
		else if (Err == LDRET_STATUS_PREPARE_SIGNAL)
			UniTrace(L"Get Status : Status prepare signal");
		else if (Err == LDRET_STATUS_EXPOSURE_SIGNAL)
			UniTrace(L"Get Status : Status exposure signal");
		else if (Err == LDRET_STATUS_WINDOW_OPEN)
			UniTrace(L"Get Status : Status window open");
		else if (Err == LDRET_STATUS_WINDOW_CLOSED)
			UniTrace(L"Get Status : Status window close");
		else if (Err == LDRET_STATUS_IMAGE_READY)
			UniTrace(L"Get Status : Status image ready");
		else if (Err == LDRET_STATUS_POWER_SAVING)
			UniTrace(L"Get Status : Status power saving");
		else if (Err == LDRET_STATUS_CLEARING)
			UniTrace(L"Get Status : Status clearing");
		else if (Err == LDRET_STATUS_SLEEP)
			UniTrace(L"Get Status : Sleep state for battery saving");
		else if (Err == LDRET_STATUS_FPGA_ERROR)
			UniTrace(L"FPGA error state");
		else if (Err == LDRET_STATUS_FAIL)
			UniTrace(L"Get Status : Fail state");
		else
			UniTrace(L"Get Status : Error (%d)", Err);
		break;
	case _GET_SYSTEMINFO:
		if (Err == LDRET_SEND_PACKET_ERROR)
			UniTrace(L"Get System Info : Sending packet fail");
		else if (Err == LDRET_INVALID_PACKET_HEADER)
			UniTrace(L"Get System Info : Invalid header received");
		else if (Err == LDRET_RECEIVE_PACKET_ERROR)
			UniTrace(L"Get System Info : Invalid data received");
		else if (Err == LDRET_INVALID_ARGUMENT)
			UniTrace(L"Get System Info : Invalid parameter");
		else
			UniTrace(L"Get System Info : Error (%d)", Err);
		break;

	case _GET_MONITORING:
		if (Err == LDRET_SEND_PACKET_ERROR)
			UniTrace(L"Get Monitoring : Sending packet fail");
		else if (Err == LDRET_INVALID_PACKET_HEADER)
			UniTrace(L"Get Monitoring : Invalid header received");
		else if (Err == LDRET_RECEIVE_PACKET_ERROR)
			UniTrace(L"Get Monitoring : Invalid data received");
		else if (Err == LDRET_INVALID_ARGUMENT)
			UniTrace(L"Get Monitoring : Invalid parameter");
		else
			UniTrace(L"Get Monitoring : Error (%d)", Err);
		break;
	case _GET_PARAMETERS:
		if (Err == LDRET_SEND_PACKET_ERROR)
			UniTrace(L"Get Parameter : Sending packet fail");
		else if (Err == LDRET_INVALID_PACKET_HEADER)
			UniTrace(L"Get Parameter : Invalid header received");
		else if (Err == LDRET_RECEIVE_PACKET_ERROR)
			UniTrace(L"Get Parameter : Invalid data received");
		else if (Err == LDRET_INVALID_ARGUMENT)
			UniTrace(L"Get Parameter : Invalid parameter");
		else if (Err == LDRET_SOCKET_DISCONNECTION_ERROR)
			UniTrace(L"Get Parameter : Disconnection fail");
		else
			UniTrace(L"Get Parameter : Error (%d)", Err);
		break;
	case _GET_JOB_CANCEL:
		if (Err == LDRET_SEND_PACKET_ERROR)
			UniTrace(L"Job Cancel : Sending packet fail");
		else if (Err == LDRET_INVALID_PACKET_HEADER)
			UniTrace(L"Job Cancel : Invalid header received");
		else if (Err == LDRET_RECEIVE_PACKET_ERROR)
			UniTrace(L"Job Cancel : Invalid data received");
		else if (Err == LDRET_INVALID_ARGUMENT)
			UniTrace(L"Job Cancel : Invalid parameter");
		else if (Err == LDRET_SOCKET_DISCONNECTION_ERROR)
			UniTrace(L"Job Cancel : Disconnection fail");
		else
			UniTrace(L"Job Cancel : Error (%d)", Err);
		break;
	default:
			UniTrace(L"Default Log : Unexpected Error");
		break;
	}
}

int CDLGDXD::GetBatteryCharge()
{
	return m_nBatteryCharge;
}
int CDLGDXD::GetWifiSignal()
{
	return m_nWifiSignal;
}
BOOL CDLGDXD::UseBattery()
{
	return m_bBatteryUse;
}
BOOL CDLGDXD::UseWifi()
{
	return m_bUseWifi;
}
BOOL CDLGDXD::UseEthernet()
{
	return m_bEthernet;
}
BOOL CDLGDXD::WakeUpDetector()
{
	lgdxd_error_t ERR_CODE;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	try
	{
		EnterCriticalSection(&m_Crit);

		ERR_CODE = LGDXD_SetWakeup();
		if (ERR_CODE == LDRET_SUCCESS)
		{
			strLog.Format(L"WakeUpDetector - Successful to wake up detector. Please wait about 30 sec.");
			UniTrace(strLog);
			LeaveCriticalSection(&m_Crit);
			return TRUE;
		}
		else
		{
			strLog.Format(L"WakeUpDetector - Fail to wake up detector.");
			UniTrace(strLog);
			LeaveCriticalSection(&m_Crit);
			return FALSE;
		}
	}
	catch (...)
	{
		LeaveCriticalSection(&m_Crit);
		return FALSE;
	}
}

BOOL CDLGDXD::LoadSavedImageList()
{
	return TRUE;
}
BOOL CDLGDXD::GetSavedImage(CString strFileName)
{
	return TRUE;
}
BOOL CDLGDXD::DeleteAllSavedImage()
{
	return TRUE;
}

int CDLGDXD::GetSavedImageNum()
{
	int nNum = 0;
	nNum = m_vSavedImageList.size();

	return nNum;
}
CString CDLGDXD::GetSavedFileName(int nIndex)
{
	CString strReturn;
	if (nIndex >= 0 && m_vSavedImageList.size() > nIndex)
	{
		strReturn = m_vSavedImageList[nIndex];
	}
	return strReturn;
}
