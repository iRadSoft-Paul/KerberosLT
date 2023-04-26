#pragma once
#include "Detector.h"
#include "innocare_fpd_api.h"
#include "innocare_fpd_api_ext.h"

class CDFutuRayDXD :
	public CDetector
{
public:
	CDFutuRayDXD();
	~CDFutuRayDXD();
	InxFpdDev * m_pFpdDev;       //fpd device information
	InxFpdOperStatus m_fpdStatus;
	InxExposureInfo m_exposureInfo;
	int m_nConnectID;
	BOOL m_bConnect;
	BOOL SetDetector(InxFpdDev * pFpd);
	InxFpdDev * GetDetector();
	BOOL Reboot();
	BOOL EnterOpMode();
	BOOL ExitOpMode();
	BOOL AedOneShot();
	BOOL GetFpdStatus();
	BOOL IsConnected();
};
class CMainFrame;
class CDFutuRayManager
{
public:
	CDFutuRayManager();
	~CDFutuRayManager();
	vector <CDFutuRayDXD*> m_vFRD;
	CMainFrame* m_pMainFrm;
	CDFutuRayDXD* m_pCurDet;
	BOOL m_bInitialized;
	int m_nCntDet;//등록된 detector 개수
	int m_nDetNo;
	int m_lastSelected;

	CString	m_Image_path;			//Acquisition Image Path
	CString m_BasePath;

	UINT16 *m_pFrameBuffer;      // user supplied frame buffer "AFrameBuffer"

	bool m_bIsConnect;      //true: connect, false: disconnect
	int m_nConnectId;           //the detector index
	InxImgKey m_imgKey;       //image key
	InxImgList *m_pImgList;     //image list
	InxCalibList *m_pCalibList; //calibration list
	InxScanList *m_pScanList;   //scan list
	InxFpdDev *m_pFpdDev;       //fpd device information
	short m_nFpdNum;            //number of discovered fpd
	bool m_bHasEvenCB;     //receive event callback
	int m_nEventCbResult;     //event callback result
	bool m_bHasNotifyCB;   //receive notify callback
	int m_nNotifyType;        //notify callback type


	///////////////////////////////////////////////////////////////////////////////////
	BOOL SetDetector(CDetector* pDet);
	CDFutuRayDXD* GetDetector(int nIndex);
	CDFutuRayDXD* GetDetector(CString strAlias);
	CDFutuRayDXD* GetCurDetector();
	///////////////////////////////////////////////////////////////////////////////////
	BOOL Initialize();
	BOOL StopAcquisition();
	BOOL IsConnected();
	BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	BOOL AddFRD(CDFutuRayDXD* pHAD);

	///////////////////////////////////////////////////////////////////////////////////
	BOOL DiscoverFPDAll();
	BOOL ConnectCheck();
	BOOL Connect(int nDetector);
	BOOL Disconnect(int nDetector);


	
};