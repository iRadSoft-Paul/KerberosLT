#pragma once

#include "Detector.h"
#include "api.h"

class CMainFrame;
class CDLGDXD : public CDetector
{
public:
	CDLGDXD();
	virtual ~CDLGDXD();

	LGDXD_PARAM			 imgAcqParam;
	LGDXD_SYSTEM_INFO	systemInfo;
	LGDXD_CAL_MAP		 calMap;
	LGDXD_IMAGE			 inputImage;
	LGDXD_IMAGE			 frame;
	LGDXD_IMAGE			 outputImage;
	LGDXD_MONITORING	 dxdMonitoring;
	CRITICAL_SECTION m_Crit;


	BOOL m_bUseSetPreReady; // Use set pre ready in AcqLGDXD.

	void TraceSystemInfo();
	virtual int GetCurStatus();

	virtual BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	BOOL RunAcquisition2(CMainFrame* pMainFrm, CDetector* pDet);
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

