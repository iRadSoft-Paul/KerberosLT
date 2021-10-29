#pragma once

#include <vector>
using namespace std;
#define _DET_INITIAL_						0
#define _DET_CONNECTED_ONLY_		100
#define _DET_WAITING_IMAGE_			101
#define _DET_BUSY_							102
#define _DET_DISCONNECTED_			103

class CMainFrame;
class CDetector
{
public:
	CDetector();
	~CDetector();

	int m_nStatus;
	int m_nDetType;
	int m_nDetIndex;
	BYTE* m_pBufAcquired;
	BYTE* m_pBufAcquiring;

	BOOL Clear();

	BOOL m_bUse;
	BOOL m_bRestart;
	CString m_strAlias;

	CString m_strCompany;
	CString m_strDetectorType;   // FIXED, MOBILE
	CString m_strDetectorID;		//	ID
	CString m_strDetectorMode;				// ?
	CString m_strDateOfLastCalibration;	// Date
	CString m_strTimeOfLastCalibration;	// Time
	CString m_strExposuresOnDetectorSinceLastCalibration;  // Num
	CString m_strExposuresOnDetectorSinceManufactured;	// Num
	CString m_strDetectorManufacturerName;
	CString m_strDetectorManufacturerModelName;

	CString m_strSerialNo;
	CString m_strWifiEnable;
	CString m_strEthernetIPAddress;
	CString m_strWifiIPAddress;
	CString m_strWifiSSID;
	CString m_strWifiPassword;
	CString m_strNetworkConnection; // 0 Ethernet, 1 Wireless

	CString m_strSamplesPerPixel;
	CString m_strRow; // Height
	CString m_strCol;  //  Width
	CString m_strBitsAllocated;
	CString m_strBitsStored;
	CString m_strHighBit;
	CString m_strWindowCenter;
	CString m_strWindowWidth;
	CString m_strPixelSpacingX, m_strPixelSpacingY;

	CString m_strFilePath;
	CString m_strSDKLoc;
	int m_nBatteryCharge;
	int m_nBatteryPercent;
	BOOL m_bBatteryUse;

	int m_nWifiSignal;
	BOOL  m_bUseWifi;

	BOOL m_bEthernet;
	BOOL m_bWifiAvailable;
	BOOL m_bInitialized;

	vector<CString> m_vSavedImageList;

	virtual int GetBatteryCharge();
	virtual int GetWifiSignal();
	virtual BOOL UseBattery();
	virtual BOOL UseWifi();
	virtual BOOL UseEthernet();

	virtual BOOL WakeUpDetector();

	void SetGeneralInfo(
		CString strCompany,
		CString strDetectorType,   // FIXED, MOBILE
		CString strDetectorID,		//	ID
		CString strDetectorMode,				// ?
		CString strDateOfLastCalibration,	// Date
		CString strTimeOfLastCalibration,	// Time
		CString strExposuresOnDetectorSinceLastCalibration,  // Num
		CString strExposuresOnDetectorSinceManufactured,	// Num
		CString strDetectorManufacturerName,
		CString strDetectorManufacturerModelName
	);

	void SetImageInfo(
		CString strSamplesPerPixel,
		CString strRow, // Height
		CString strCol,  //  Width
		CString strBitsAllocated,
		CString strBitsStored,
		CString strHighBit,
		CString strWindowCenter,
		CString strWindowWidth,
		CString strPixelSpacingX, 
		CString strPixelSpacingY
	);

	BOOL SwapBuf();
	BOOL CreateBuf();
	void SetRestart(BOOL bSet) { m_bRestart = bSet; };
	BOOL IsRestart() { return m_bRestart; };
	int GetDetType() { return m_nDetType; };
	virtual int GetCurStatus();
	virtual BOOL Initialize();
	//virtual BOOL RunAcquisition();
	virtual BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	virtual BOOL StopAcquisition();
	virtual BOOL Finalize();
	
	virtual BOOL GetDetectorInfo();
	virtual BOOL GetSystemInfo();
	virtual BOOL IsConnected();
	virtual BOOL IsDXDWaitingImage();
	virtual BOOL Reconnect();
	virtual BOOL ResetDXD();

	int GetManufacturerIndex();

	virtual BOOL LoadSavedImageList();
	virtual BOOL GetSavedImage(CString strFileName);
	virtual BOOL DeleteAllSavedImage();

	virtual int GetSavedImageNum();
	virtual CString GetSavedFileName(int nIndex);
};

