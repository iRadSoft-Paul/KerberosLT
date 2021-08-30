#pragma once
#include "Detector.h"
#include "Dlib_Intf.h"

#define FLAG_GENE			0x01
#define FLAG_FPGA			0x02
#define FLAG_ROIC			0x04
#define FLAG_DETTYPE		0x08
#define FLAG_FPGA_ROIC		FLAG_FPGA|FLAG_ROIC
#define FLAG_ALL			FLAG_DETTYPE|FLAG_GENE | FLAG_FPGA | FLAG_ROIC

// Acquisition
#define UM_PROCESSING		WM_USER + 0x0007

#define WCHAR_MAX_LENGTH 2048
#define cMaxStrLength 512
#define LINE 0
#define AUTO 1
#define WR	0x5
#define RD	0xA
#define AED		0x01
#define LineTrg	0x00

#define MAX_HAD_NO 3

class CMainFrame;
class CDHAD :
	public CDetector
{
public:
	CDHAD();
	~CDHAD();
	unsigned short* FrameBuf;

	CString m_AppIniPath;
	CString m_BasePath;
	CString m_DlibIniPath;

	int m_nCntDet;//등록된 detector 개수
	int m_nDetNo;
	int m_lastSelected;

	CString m_strCalPath;
	//CString m_strINIPath;
	//CString m_strImagePath;


	CString			m_Image_path;			//Acquisition Image Path
	
	int				CalibFlag = 0x15;			//Calibration Flag 0x15로 고정
	int				m_OriginCntDet;			//수정 전 detector 개수
	int				m_version;				//Getinfo version read type

	tAcqPar			m_AcqPar;				//Acquisition 관련 Parameter
	tXasParam*		m_Param;				//등록된 모든 detector parameter
	tXasParam*		m_CurrentParam;			//선택된 모든 detector parameter
	int				m_nAcqPercent;
	int				m_nCalPercent;


	BOOL m_bInitialized;
	CMainFrame* m_pMainFrm;
	///////////////////////////////////////////////////////////////////////////////////
	int MakeDir(CString DirPath);
	int MakeFile(CString FilePath);
	
	int Check_Extention(CString & cstr_temp);
	DWORD StrIP_to_DWORD(TCHAR * StrIP);
	
	int DwordIP_to_TCHAR(DWORD dwordIP, TCHAR * StrIP, int ArrSize);
	void ChangeDetector(tXasParam *& pParam, int pIndex, CString pDlibIniPath);
	
	BOOL GetCalibratedImage();
	BOOL AcqCompleted();
	BOOL AcqProgressSet(int nPercent);
	BOOL CalProgressSet(int nPercent);
	
	
	void TraceSystemInfo();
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
class CMainFrame;
class CDHADManager {
public:
	CDHADManager();
	~CDHADManager();
	
	vector <CDHAD*> m_vHAD;

	CDHAD* m_pCurDet;
	BOOL m_bInitialized;

	unsigned short* FrameBuf;
	UINT16 *m_pFrameBuffer;      // user supplied frame buffer "AFrameBuffer"
	CString m_AppIniPath;
	CString m_BasePath;
	CString m_DlibIniPath;
	CString	m_strCalPath;
	CString	m_Image_path;			//Acquisition Image Path

	int m_nCntDet;//등록된 detector 개수
	int m_nDetNo;
	int m_lastSelected;
	int m_nParam;

	//CString m_strINIPath;
	//CString m_strImagePath;

	int	 CalibFlag = 0x15;			//Calibration Flag 0x15로 고정
	int	 m_OriginCntDet;			//수정 전 detector 개수
	int	 m_version;				//Getinfo version read type
	int	 m_nAcqPercent;
	int	 m_nCalPercent;

	tAcqPar			m_AcqPar;				//Acquisition 관련 Parameter
	tXasParam*		m_Param;				//등록된 모든 detector parameter
	tXasParam*		m_ParamTemp[3];
	tXasParam*		m_CurrentParam;			//선택된 모든 detector parameter

	CMainFrame* m_pMainFrm;
	///////////////////////////////////////////////////////////////////////////////////
	BOOL GetCalibratedImage();
	BOOL AcqCompleted();
	BOOL AcqProgressSet(int nPercent);
	BOOL CalProgressSet(int nPercent);

	int MakeDir(CString DirPath);
	int MakeFile(CString FilePath);

	int Check_Extention(CString & cstr_temp);
	DWORD StrIP_to_DWORD(TCHAR * StrIP);

	int DwordIP_to_TCHAR(DWORD dwordIP, TCHAR * StrIP, int ArrSize);
	BOOL ChangeDetector(tXasParam *& pParam, int pIndex, CString pDlibIniPath);
	CString GetCalibPathByMode();
	///////////////////////////////////////////////////////////////////////////////////


	BOOL CreateParam();
	int BuildParam(tXasParam * dlgparam, CDHAD* pHAD, int Count);
	BOOL SetDetector(CDetector* pDet);
	CDHAD* GetDetector(int nIndex);
	CDHAD* GetDetector(CString strAlias);
	CDHAD* GetCurDetector();
	///////////////////////////////////////////////////////////////////////////////////
	BOOL Initialize(CDHAD* pDet);
	BOOL StopAcquisition();
	BOOL IsConnected();
	BOOL RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet);
	BOOL AddHAD(CDHAD* pHAD);
};
