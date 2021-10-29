#pragma once
#include "Detector.h"
#include "VADAVIntf.h"
class CMainFrame;
class CDRYDXD :
	public CDetector
{
public:
	CDRYDXD();
	virtual ~CDRYDXD();

	BOOL m_bInitialized;
	CMainFrame* m_pMainFrm;
	int				m_nAcqPercent;
	int				m_nCalPercent;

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

	BOOL GetCalibratedImage();
	BOOL AcqCompleted();
	BOOL AcqProgressSet(int nPercent);
	BOOL CalProgressSet(int nPercent);
};

class CMainFrame;
class CDRYManager {
public:
	CDRYManager();
	~CDRYManager();

	vector <CDRYDXD*> m_vRAY;
	
	CDRYDXD* m_pCurDet;
	BOOL m_bInitialized;

	short *msh_FrameBuffer;
	short *msh_ImgBuffer;
	short *msh_PreviewBuffer;

	TCHAR mcs_DavinciCalDir[256];
	int mi_DavinciFrameWidth;
	int mi_DavinciFrameHeight;
	int mi_DavinciImgWidth;
	int mi_DavinciImgHeight;
	tCallBackRec m_CBUParam;
	tVDC_CallBackRec *m_CBRCal;			// callback for calibration	
	tVDACQ_CallBackRec *m_CBRAcq;		// callback for acquisition (dark and bright)

	BOOL m_bFindModel;
	BOOL m_bLoadFrame;
	CString	m_strImagePath;
	BOOL	m_bPostProcessing;

	int m_nCntDet;//등록된 detector 개수
	int m_nDetNo;
	int m_lastSelected;

	///////////////////////////////////////////////////////////////////////////////////
	CMainFrame* m_pMainFrm;
	CString m_strThermal;
	CString m_strBattery;
	CString m_strWIFI;
	CString m_strDetectorState;
	CString m_strConnection;
	CString m_strSharing;

	CString m_strPanelNo, m_strScintillatorNo;
	///////////////////////////////////////////////////////////////////////////////////
	BOOL SetDetector(CDetector* pDet);
	CDRYDXD* GetDetector(int nIndex);
	CDRYDXD* GetDetector(CString strAlias);
	CDRYDXD* GetCurDetector();
	///////////////////////////////////////////////////////////////////////////////////
	BOOL Initialize(CDRYDXD* pDet);
	BOOL StopAcquisition();
	BOOL IsConnected();
	BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	BOOL AddRAY(CDRYDXD* pRAY);
	BOOL VADAV_MapDLL(const TCHAR *ADllFName, tVADAV_InterfaceRec *AIntfRec);
	void VADAV_ReleaseDLL(tVADAV_InterfaceRec *AIntfRec);
	void iErrorMsg(const TCHAR *AMsg, int AErrCode);
	BOOL iGetPA(HINSTANCE AHDll, const TCHAR *AFuncName, FARPROC *AFuncRef);
	BOOL WriteLogEngry(UINT Message, UINT wParam, UINT lParam);
	void OnDavinciAcqComplete(WPARAM wParam, LPARAM lParam);
	void OnCompleteDavinci(WPARAM wParam, LPARAM lParam);
	void OnDavinciCalComplete(WPARAM wParam, LPARAM lParam);
	void OnDavinciAcqModel(WPARAM wParam, LPARAM lParam);
};
