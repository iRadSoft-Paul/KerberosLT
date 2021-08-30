#pragma once
#include "Detector.h"
class CDRYDXD :
	public CDetector
{
public:
	CDRYDXD();
	virtual ~CDRYDXD();

	virtual int GetCurStatus();

	virtual BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	//virtual BOOL RunAcquisition();

	virtual BOOL Initialize();
	virtual BOOL StopAcquisition();
	virtual BOOL Finalize();
	virtual BOOL GetDetectorInfo();
	virtual BOOL IsConnected();
	virtual BOOL IsDXDWaitingImage();
	virtual BOOL Reconnect();
	virtual BOOL ResetDXD();
	virtual BOOL GetSystemInfo();

	// Interface
	virtual int GetBatteryCharge();
	virtual int GetWifiSignal();
	virtual BOOL UseBattery();
	virtual BOOL UseWifi();
	virtual BOOL UseEthernet();

	virtual BOOL WakeUpDetector();

	virtual BOOL LoadSavedImageList();
	virtual BOOL GetSavedImage(CString strFileName);
	virtual BOOL DeleteAllSavedImage();

	virtual int GetSavedImageNum();
	virtual CString GetSavedFileName(int nIndex);

};

