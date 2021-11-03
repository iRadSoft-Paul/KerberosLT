#include "stdafx.h"
#include "DRYDXD.h"
#include "UniDataBox.h"
#include "MainFrm.h"
#include "UniCipherManager.h"

extern CString g_strRAY;
extern CString g_strLGDXDMapFile;
extern CString g_strRawFileLoc;
//int g_nWriteFileNum = 0;

extern BOOL g_bStopAcq;
extern BOOL g_bEnterGetRawImage;

UINT WINAPI AcqRAY(void* pArgument);
void WriteHADLog(int nErr);

typedef struct {
	CMainFrame* pMainFrm;
	CDetector* pDet;
	BYTE* pData;
} AcqArg;

typedef struct {
	ULONG rStatus;
	BYTE  rData[128];
} tRecvAuxPacket;

#define ON_MESSAGE(message, memberFxn) \
{ message, 0, 0, 0, AfxSig_lwl, \
	(AFX_PMSG)(AFX_PMSGW) \
	(static_cast< void (AFX_MSG_CALL CWnd::*)(WPARAM, LPARAM) > \
	(memberFxn)) },

static void _stdcall iCallBackProc_Acquisition(tVDACQ_CallBackRec* AR)
{
	tRecvAuxPacket *qPacket = NULL;
	TCHAR           qBuf[256];
	CString strDebug = _T("");
	tCallBackRec *qCB = (tCallBackRec*)AR->rUserParam;
	CDRYManager* pRYM = (CDRYManager*)qCB->rhWnd;
	CDRYDXD* pRay = NULL;
	CString strTemp;
	//qPacket = (tRecvAuxPacket*)AR->rPacketData;
	switch (AR->rType) {
		// Error message.
		// Do not care about particular error's event; just go stop.
	case cVDACQ_ETErr:      // -- error in the caller's program code
	case cVDACQ_ETLastErr:  // -- error from Windows API
	case cVDACQ_ETWSAErr:   // -- error peculiarly from Windows Sockets
							// remove : for socket connection info
							// AR->rUserCallBackProc = NULL;         // prevent future calls to this procedure
		qCB->rComplete = -1;
		// going to stop because of error
		/*
		strDebug.Format("\n%s%s", "--> iCallBackProc_Acq Error : ", AR->rMsg);
		OutputDebugString(strDebug);
		*/
		//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_ERROR, qCB->rCalMode, AR->rType);
		pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_ERROR, qCB->rCalMode, AR->rType);
		//OutputDebugString(AR->rMsg );                  // print out message text 
		break;
		// General message.
	case cVDACQ_ETTrace:    // -- information message
	case cVDACQ_ETTraceT:   // -- information message with time-stamp in the text
		switch (AR->rEvent) {
		case 3:
			_tcscpy(qBuf, AR->rMsg);
			UniTrace(qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			break;
		case 4:
			_tcscpy(qBuf, AR->rMsg);
			UniTrace(qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			break;
			// WLAN
		case 5:
			_tcscpy(qBuf, AR->rMsg);
			pRay = pRYM->GetCurDetector();
			if (pRay != NULL)
			{
				int nSignal = _tstoi(qBuf);
				if (nSignal == 0)
				{
					pRay->m_bEthernet = true;
					pRay->m_bUseWifi = false;
					pRay->m_bWifiAvailable = false;
				}
				else
				{
					pRay->m_bEthernet = false;
					pRay->m_bUseWifi = true;
					pRay->m_bWifiAvailable = true;
					if(nSignal > 0 && nSignal < 30)
						pRay->m_nWifiSignal = 1;
					else if (nSignal >= 30 && nSignal < 70)
						pRay->m_nWifiSignal = 2;
					else if(nSignal >= 70 && nSignal <= 100)
						pRay->m_nWifiSignal = 3;
				}
			}
			//UniTrace(qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			UniTrace(strTemp);
			//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			//pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			break;
			// Battery
		case 6:
			_tcscpy(qBuf, AR->rMsg);
			pRay = pRYM->GetCurDetector();
			if (pRay != NULL)
			{
				 int nBatteryPercent = _tstoi(qBuf);
				if (nBatteryPercent == 0)
				{
					pRay->m_nBatteryCharge = 0;
					pRay->m_bBatteryUse = FALSE;
				}
				else
				{
					pRay->m_bBatteryUse = TRUE;
					if (nBatteryPercent > 80)
					{
						pRay->m_nBatteryCharge = 3;
					}
					else if (nBatteryPercent > 40 && nBatteryPercent <= 80)
					{
						pRay->m_nBatteryCharge = 2;
					}
					else if (nBatteryPercent > 0 && nBatteryPercent <= 40)
					{
						pRay->m_nBatteryCharge = 1;
					}
				}
			}
			//UniTrace(qBuf);
			qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			UniTrace(strTemp);
			//pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			break;
			// Detector Status		
		case 7:
			_tcscpy(qBuf, AR->rMsg);
			UniTrace(qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			UniTrace(strTemp);
			//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			//pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			break;
			// Thermal	
		case 8:
			_tcscpy(qBuf, AR->rMsg);
			//UniTrace(qBuf);
			//strTemp.Format(L"OnDavinciAcqModel::Set strData wParam is [%ld], lParam is [%s]", (long)AR->rEvent, qBuf);
			//UniTrace(strTemp);
			//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			//pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			break;
			// Connection	
		case 9:
			_tcscpy(qBuf, AR->rMsg);
			//UniTrace(qBuf);
			strTemp.Format(L"[iCallBackProc_Acquisition] Waiting Image Acquisition...", (long)AR->rEvent, qBuf);
			UniTrace(strTemp);
			//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			//pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)AR->rEvent, (long)qBuf);
			break;
			// Remain Frame Number
		case 19:
		{
			qPacket = (tRecvAuxPacket*)AR->rPacketData;
			AfxMessageBox((TCHAR *)qPacket->rData);
			break;
		}

		case 25:
		{
			AfxMessageBox(_T("There are no remaining frames"));

			AR->rUserCallBackProc = NULL;         // prevent future calls to this procedure
			qCB->rComplete = -1;                  // going to stop because of error
			//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_ERROR, qCB->rCalMode, AR->rType);
			pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_ERROR, qCB->rCalMode, AR->rType);
			break;
		}
		case cVDACQ_ECaptureRecv:           // - receive event
			if (qCB->rNumReceivedRows != AR->rCaptureRows) {
				qCB->rNumReceivedRows = AR->rCaptureRows;
				if (!(qCB->rNumReceivedRows % 100)) {
					//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_PROGRESS, qCB->rNumReceivedRows, 0);
					pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_PROGRESS, qCB->rNumReceivedRows, 0);
				}
			}
			break;
			// Acquisition 'percentage event' does not mean real 'completeness'. It is message
			// from detector (socket #2). Theoretically it may be never sent though acquisition
			// is quite success. I suggest ignore acquisition 'percentage event'. But there is
			// important exception: event with 'RecvPercent=1000' is from the library and 
			// indicates that acquisition is successful and complete 
		case cVDACQ_ECapturePerc:           // - percentage event
			if (AR->rCapturePercent>100) {    // normal complete 
				// remove : for socket connection info
				// AR->rUserCallBackProc = NULL;   // prevent future calls to this procedure
				OutputDebugString(AR->rMsg);
				qCB->rComplete = 1;             // going to stop because of normal complete
				pRYM->OnDavinciAcqComplete( qCB->rCalMode, 0);
				//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_COMPLETE, qCB->rCalMode, 0);
			}
			break;
		case cVDC_EPreviewDone:
			//AfxMessageBox(_T("Preview Done"));
			//DlgHandle->m_strState = _T("Preview frame received");
			break;
		case cVDC_EPreviewDownSamplingDone:
			//AfxMessageBox(_T("Preview received"));
			//DlgHandle->m_strState = _T("Downsampled preview frame received");
			break;
			// Any other event
		default:
			if (AR->rMsg[0])  // print out message text 
			{
				/*
				strDebug.Format("\n%s%s", "--> iCallBackProc_Acq : ", AR->rMsg);
				OutputDebugString(strDebug);
				*/
			}
			//OutputDebugString(AR->rMsg );            
		} // switch rEvent
		break;
	} // switch rType

	if (AR) {
		qPacket = (tRecvAuxPacket*)AR->rPacketData;
		if (!qPacket) // ifnore all error and information messages here
			return;
	}; // if AR
	if (qPacket->rStatus >= 0x00011010 && qPacket->rStatus <= 0x00011017)
		pRYM->WriteLogEngry(WM_USER_DAVINCI_ACQ_MODEL, (long)qPacket->rStatus, (long)qPacket->rData);
		//qCB->rhWnd->PostMessage(WM_USER_DAVINCI_ACQ_MODEL, (long)qPacket->rStatus, (long)qPacket->rData);
}

static void _stdcall iCallBackProc_Calibration(tVDC_CallBackRec* AR)
{
	tCallBackRec *qCB = (tCallBackRec*)AR->rUserParam;
	CDRYManager* pRYM = (CDRYManager*)qCB->rhWnd;
	switch (AR->rType) {
		// Error message.
		// Do not care about particular error's event; just go stop.
	case cVDC_ETErr:      // -- error in the caller's program code
						  // remove : for socket connection info
						  //      AR->rUserCallBackProc = NULL;       // prevent future calls to this procedure
		qCB->rComplete = -1;                // going to stop because of error
		pRYM->WriteLogEngry(WM_USER_DAVINCI_CAL_ERROR, qCB->rCalMode, AR->rType);
		UniTrace(AR->rMsg);

		break;
		// General message.
	case cVDC_ETTrace:    // -- information message
	case cVDC_ETTraceT:   // -- information message with time-stamp in the text
		switch (AR->rEvent) {
		case cVDC_ECalibPerc:             // - percentage event
			if (AR->rCalibPercent>100) { // normal complete 
				//m_PostProcessingProgress.SetPos(100);
				// remove : for socket connection info
				//            AR->rUserCallBackProc = NULL; // prevent future calls to this procedure
				//OutputDebugString(AR->rMsg);
				qCB->rComplete = 1;           // going to stop because of normal complete
				pRYM->OnDavinciCalComplete(qCB->rCalMode, 0);
			}
			else {
				CString str;
				str.Format(_T("Calibration %d percent complete"), AR->rCalibPercent);
				UniTrace(str);
			};
			break;
		case cVDC_EPreviewDone:
			//AfxMessageBox(_T("Preview Done"));
			//DlgHandle->m_strState = _T("Preview calibration done");
			break;
		case cVDC_EPreviewDownSamplingDone:
			//AfxMessageBox(_T("Preview(DownSampling) Done"));
			//DlgHandle->m_strState = _T("Downsampled preview calibration done");
			break;
			// Any other event
		default:
			if (AR->rMsg[0])   // print out message text 
			{
				// OutputDebugString(AR->rMsg );          
			}
		}; // switch rEvent
		break;
	}; // switch rType
}


static void _stdcall iCallBackProc_ACQCAL(tVDACQ_CallBackRec* AR)
{
	CString strDebug = _T("");
	tCallBackRec *qCB = (tCallBackRec*)AR->rUserParam;
	switch (AR->rType) {
		// Error message.
		// Do not care about particular error's event; just go stop.
	case cVDACQ_ETErr:      // -- error in the caller's program code
	case cVDACQ_ETLastErr:  // -- error from Windows API
	case cVDACQ_ETWSAErr:   // -- error peculiarly from Windows Sockets
							// remove : for socket connection info
							//      AR->rUserCallBackProc = NULL;         // prevent future calls to this procedure
		qCB->rComplete = -1;                  // going to stop because of error
											  /*
											  strDebug.Format("\n%s%s", "--> iCallBackProc_Acq Error : ", AR->rMsg);
											  OutputDebugString(strDebug);
											  */
											  //OutputDebugString(AR->rMsg );                  // print out message text 
		break;
		// General message.
	case cVDACQ_ETTrace:    // -- information message
	case cVDACQ_ETTraceT:   // -- information message with time-stamp in the text
		switch (AR->rEvent) {
		case cVDACQ_ECaptureRecv:           // - receive event
			if (qCB->rNumReceivedRows != AR->rCaptureRows) {
				qCB->rNumReceivedRows = AR->rCaptureRows;
				if (!(qCB->rNumReceivedRows % 100)) {
					//m_AcquisitionProgress.SetPos(AR->rCapturePercent);
					TCHAR qMsg[256];
					_stprintf(qMsg, _T("Received data (%d rows complete)"), qCB->rNumReceivedRows);
					OutputDebugString(qMsg);           // print out progress
				}
			}
			break;
			// Acquisition 'percentage event' does not mean real 'completeness'. It is message
			// from detector (socket #2). Theoretically it may be never sent though acquisition
			// is quite success. I suggest ignore acquisition 'percentage event'. But there is
			// important exception: event with 'RecvPercent=1000' is from the library and 
			// indicates that acquisition is successful and complete 
		case cVDACQ_ECapturePerc:           // - percentage event
			if (AR->rCapturePercent>100) {    // normal complete 
				//m_AcquisitionProgress.SetPos(100);
				// remove : for socket connection info
				//            AR->rUserCallBackProc = NULL;   // prevent future calls to this procedure
				OutputDebugString(AR->rMsg);
				qCB->rComplete = 1;             // going to stop because of normal complete
			}
			break;
			// Any other event
		default:
			if (AR->rMsg[0])  // print out message text 
			{
				/*
				strDebug.Format("\n%s%s", "--> iCallBackProc_Acq : ", AR->rMsg);
				OutputDebugString(strDebug);
				*/
			}
			//OutputDebugString(AR->rMsg );            
		} // switch rEvent
		break;
	} // switch rType
}


CDRYDXD::CDRYDXD()
{
	m_nDetType = RAY_DXD;

	m_nAcqPercent = 0;
	m_nCalPercent = 0;
	m_bInitialized = FALSE;

	m_bBatteryUse = FALSE;
	m_nBatteryCharge = 5; // AC Power
	m_bUseWifi = FALSE;
	m_bEthernet = TRUE;
	m_nBatteryPercent = 100;
	m_bWifiAvailable = FALSE;
	m_nWifiSignal = 0;
	m_pMainFrm = NULL;
}


CDRYDXD::~CDRYDXD()
{
}
int CDRYDXD::GetCurStatus()
{
	return m_nStatus;
	//return TRUE;
}

BOOL CDRYDXD::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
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

	int nRet = AcqRAY((void*)pArg);
	if (nRet == 0)
	{
		;//AcqRAY((void*)pArg);
	}

	return TRUE;
}

//virtual BOOL RunAcquisition();
UINT WINAPI AcqRAY(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog, strTemp;
	AcqArg* pArg = (AcqArg*)pArgument;
	CMainFrame* pMainFrm = pArg->pMainFrm;
	CDRYDXD* pRAY = (CDRYDXD*)pArg->pDet;

	BYTE* pData = pArg->pData;
	int res = 0;
	/************************************************************************/
	/* Capture Sequence                                                     */
	/************************************************************************/
	//wchar_t cIpAddr[100]; ZeroMemory(cIpAddr, sizeof(wchar_t)*100);
	//pBox->GetDavInterface()->rVDACQ_GetDetectorIPAddr(cIpAddr);
	//strTemp = cIpAddr;
	//if (strTemp.GetLength() < 1)
	//{
	//	UniTrace(L"[AcqRAY] Fail to get IP Addr");
	//	if (pArg != NULL)
	//	{
	//		delete pArg;
	//	}
	//	return FALSE;
	//}

	// get frame dimension
	UniTrace(_T("[AcqRAY] Call rVDACQ_GetFrameDim()"));
	pBox->GetDavInterface()->rVDACQ_GetFrameDim(&pBox->GetRyMan()->mi_DavinciFrameWidth, &pBox->GetRyMan()->mi_DavinciFrameHeight);
	UniTrace(_T("[AcqRAY] Call rVDC_GetImageDim()"));
	pBox->GetDavInterface()->rVDC_GetImageDim(&pBox->GetRyMan()->mi_DavinciImgWidth, &pBox->GetRyMan()->mi_DavinciImgHeight);

	if (pBox->GetRyMan()->msh_FrameBuffer) delete[] pBox->GetRyMan()->msh_FrameBuffer;
	if (pBox->GetRyMan()->msh_ImgBuffer) delete[] pBox->GetRyMan()->msh_ImgBuffer;
	if (pBox->GetRyMan()->msh_PreviewBuffer) delete[] pBox->GetRyMan()->msh_PreviewBuffer;

	pBox->GetRyMan()->msh_FrameBuffer = pBox->GetRyMan()->msh_ImgBuffer = pBox->GetRyMan()->msh_PreviewBuffer = NULL;

	pBox->GetRyMan()->msh_FrameBuffer = new short[pBox->GetRyMan()->mi_DavinciFrameWidth*pBox->GetRyMan()->mi_DavinciFrameHeight];
	pBox->GetRyMan()->msh_ImgBuffer = new short[pBox->GetRyMan()->mi_DavinciFrameWidth*pBox->GetRyMan()->mi_DavinciFrameHeight];
	pBox->GetRyMan()->msh_PreviewBuffer = new short[pBox->GetRyMan()->mi_DavinciFrameWidth*pBox->GetRyMan()->mi_DavinciFrameHeight];

	pBox->GetRyMan()->m_CBUParam.rNumReceivedRows = -1;
	pBox->GetRyMan()->m_CBUParam.rComplete = 0;
	pBox->GetRyMan()->m_CBUParam.rhWnd = (CWnd*)pBox->GetRyMan();
	pBox->GetRyMan()->m_CBUParam.rCalMode = cVDACQ_FBright;

	//Select AcquisitionMode ( 1 : Default Standard Mode )
	int iAcquisitionMode = 1;

	CString temp;
	temp.Format(_T("[AcqRAY] AcquisitionMode : %d"), iAcquisitionMode);
	UniTrace(temp);

	UniTrace(_T("[AcqRAY] Call rVDACQ_Connect()"));

	pBox->GetDavInterface()->rVD_Set_Preview(pBox->GetRyMan()->msh_PreviewBuffer);

	// connect to the detector
	pBox->GetRyMan()->m_CBRAcq = pBox->GetDavInterface()->rVDACQ_Connect(
		cVDACQ_FBright,             // wait for bbright frame
		iCallBackProc_Acquisition,  // supplied callback procedure
		&pBox->GetRyMan()->m_CBUParam,                       // custom information record
		pBox->GetRyMan()->msh_FrameBuffer,                 // allocated buffer
		iAcquisitionMode);                        // use default initializatin mode

	if (!pBox->GetRyMan()->m_CBRAcq)  // error message already printed by iCallBackProc_Acquisition
	{

		OutputDebugString(_T("[AcqRAY] FAIL : Call rVDACQ_Connect()"));

		if (pBox->GetRyMan()->msh_FrameBuffer)
		{
			delete[] pBox->GetRyMan()->msh_FrameBuffer;
			pBox->GetRyMan()->msh_FrameBuffer = NULL;
		}

		if (pBox->GetRyMan()->msh_ImgBuffer)
		{
			delete[] pBox->GetRyMan()->msh_ImgBuffer;
			pBox->GetRyMan()->msh_ImgBuffer = NULL;
		}

		if (pBox->GetRyMan()->msh_PreviewBuffer)
		{
			delete[] pBox->GetRyMan()->msh_PreviewBuffer;
			pBox->GetRyMan()->msh_PreviewBuffer = NULL;
		}
		return FALSE;
	}
	UniTrace(_T("[AcqRAY] rVDACQ_Connect() Done"));
	Sleep(10);
	UniTrace(_T("[AcqRAY] Call rVDACQ_StartFrame()"));

	pRAY->m_nStatus = _DET_WAITING_IMAGE_;

	int result = 0;

	if (pBox->GetRyMan()->m_bLoadFrame)
		result = pBox->GetDavInterface()->rVDACQ_LoadFrame(pBox->GetRyMan()->m_CBRAcq, -1);
	else
		result = pBox->GetDavInterface()->rVDACQ_StartFrame(pBox->GetRyMan()->m_CBRAcq);

	if (!result)
	{
		pRAY->m_nStatus = _DET_CONNECTED_ONLY_;

		UniTrace(_T("[AcqRAY] Fail rVDACQ_Connect()"));
		if (pBox->GetRyMan()->msh_FrameBuffer)
		{
			delete[] pBox->GetRyMan()->msh_FrameBuffer;
			pBox->GetRyMan()->msh_FrameBuffer = NULL;
		}
		if (pBox->GetRyMan()->msh_ImgBuffer)
		{
			delete[] pBox->GetRyMan()->msh_ImgBuffer;
			pBox->GetRyMan()->msh_ImgBuffer = NULL;
		}
		if (pBox->GetRyMan()->msh_PreviewBuffer)
		{
			delete[] pBox->GetRyMan()->msh_PreviewBuffer;
			pBox->GetRyMan()->msh_PreviewBuffer = NULL;
		}
		if (pBox->GetRyMan()->m_CBRAcq)
		{
			UniTrace(_T("[AcqRAY] Call rVDACQ_Close()"));
			pBox->GetDavInterface()->rVDACQ_Close(pBox->GetRyMan()->m_CBRAcq); // it does nothing when qACQ_CBR=nil 
			pBox->GetRyMan()->m_CBRAcq = NULL;
		}
		if (pArg != NULL)
		{
			delete pArg;
		}
		return FALSE;
	}
	UniTrace(_T("[AcqRAY] Call rVDACQ_StartFrame() Done"));

	if (g_bStopAcq == TRUE)
	{
		strLog.Format(L"[AcqRay]: STOP ACQUISITION CALLED");
		UniTrace(strLog);

		pRAY->m_nStatus = _DET_CONNECTED_ONLY_;

		if (pBox->GetRyMan()->m_CBRAcq)
		{
			UniTrace(_T("[AcqRAY] Call rVDACQ_Close()"));
			pBox->GetDavInterface()->rVDACQ_Close(pBox->GetRyMan()->m_CBRAcq); // it does nothing when qACQ_CBR=nil 
			pBox->GetRyMan()->m_CBRAcq = NULL;
		}

		if (pArg != NULL)
		{
			delete pArg;
		}
		return 1;
	}
	if (pArg != NULL)
	{
		delete pArg;
	}
	return 1;
}

BOOL CDRYDXD::Initialize()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetRyMan()->m_bInitialized == FALSE)
	{
		pBox->GetRyMan()->Initialize(this);
	}
	else
	{
		pBox->GetRyMan()->SetDetector(this);
	}
	m_bInitialized = TRUE;
	return TRUE;
}

BOOL CDRYDXD::StopAcquisition()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetRyMan()->StopAcquisition() == TRUE)
	{
		m_nStatus = _DET_CONNECTED_ONLY_;
		return TRUE;
	}
	else
	{
		//m_nStatus = _DET_CONNECTED_ONLY_;
		return FALSE;
	}
	return TRUE;
}

BOOL CDRYDXD::Finalize()
{
	return TRUE;
}

BOOL CDRYDXD::GetDetectorInfo()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	strLog.Format(L"[GetDetectorInfo] Enter Get Detector Info.\n");
	UniTrace(strLog);
	try
	{
		if (m_bInitialized == FALSE)
		{
			strLog.Format(L"[GetDetectorInfo] Not Initialized.\n");
			UniTrace(strLog);
			return FALSE;
		}

		CDRYDXD* pRay = pBox->GetRyMan()->GetCurDetector();
		if (pRay != NULL)
		{
			strLog.Format(L"[GetDetectorInfo] Alias : %s, CurDetector : %s.\n", m_strAlias, pRay->m_strAlias);
			UniTrace(strLog);

			tVDACQ_CallBackRec *pCBRAcq = nullptr;		// callback for acquisition (dark and bright)
			tCallBackRec CBUParam;

			CBUParam.rNumReceivedRows = -1;
			CBUParam.rComplete = 0;
			CBUParam.rhWnd = (CWnd*)pBox->GetRyMan();
			CBUParam.rCalMode = cVDACQ_FBright;

			pCBRAcq = pBox->GetDavInterface()->rVDACQ_Connect(0, iCallBackProc_Acquisition, &CBUParam, NULL, -1);
	
			if (pCBRAcq != NULL)
			{
				pBox->GetDavInterface()->rVDACQ_Close(pCBRAcq);
				strLog.Format(L"[GetDetectorInfo] Successful to Connect (rVDACQ_Connect())\n");
				UniTrace(strLog);
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(3); // wifi
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(4); // wifi
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(5); // wifi
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(6); // battery
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(7); // det status
				//pBox->GetDavInterface()->rVDACQ_GetDetectorInfo(8); // thermal

				return TRUE;
			}
			else
			{
				strLog.Format(L"[IsConnected] Fail to Connect (rVDACQ_Connect())\n");
				UniTrace(strLog);
				return FALSE;
			}
		}

	}
	catch (...)
	{
		//LeaveCriticalSection(&m_Crit);
		return FALSE;
	}

	return TRUE;
}
BOOL CDRYDXD::IsConnected()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetRyMan()->IsConnected() == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}

	return TRUE;
}
BOOL CDRYDXD::IsDXDWaitingImage()
{
	return TRUE;
}
BOOL CDRYDXD::Reconnect()
{
	return TRUE;
}
BOOL CDRYDXD::ResetDXD()
{
	return TRUE;
}


BOOL CDRYDXD::GetSystemInfo()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	pCipher->m_strSerial1 = L"NOTHING";
	pCipher->m_strSerial2 = L"NOTHING";
	pCipher->m_strSerial3 = L"NOTHING";
	strLog.Format(L"[GetSystemInfo] enter Get SystemInfo\n");
	UniTrace(strLog);

	CString sTemp;
	int temp = -1;
	temp = pBox->GetDavInterface()->rVDACQ_GetBatteryRemaining();
	
	sTemp.Format(_T("[GetSystemInfo] Battery Remaining is %d"), temp);
	UniTrace(sTemp);

	temp = -1;
	temp = pBox->GetDavInterface()->rVDACQ_GetQualityWireless();
	
	sTemp.Format(_T("[GetSystemInfo] Quality of Wireless is %d"), temp);
	UniTrace(sTemp);

	return TRUE;
}

// Interface
int CDRYDXD::GetBatteryCharge()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nReturn = 0;
	return nReturn;
}
int CDRYDXD::GetWifiSignal()
{
	int nReturn = 0;
	return nReturn;
}
BOOL CDRYDXD::UseBattery()
{
	return TRUE;
}
BOOL CDRYDXD::UseWifi()
{
	return TRUE;
}
BOOL CDRYDXD::UseEthernet()
{
	return TRUE;
}

BOOL CDRYDXD::WakeUpDetector()
{
	return TRUE;
}


BOOL CDRYDXD::LoadSavedImageList()
{
	return TRUE;
}
BOOL CDRYDXD::GetSavedImage(CString strFileName)
{
	return TRUE;
}
BOOL CDRYDXD::DeleteAllSavedImage()
{
	return TRUE;
}

int CDRYDXD::GetSavedImageNum()
{
	int nNum = 0;
	nNum = m_vSavedImageList.size();

	return nNum;
}

CString CDRYDXD::GetSavedFileName(int nIndex)
{
	CString strReturn;
	if (nIndex >= 0 && m_vSavedImageList.size() > nIndex)
	{
		strReturn = m_vSavedImageList[nIndex];
	}
	return strReturn;
}
BOOL CDRYDXD::GetCalibratedImage()
{
	return TRUE;
}
BOOL CDRYDXD::AcqCompleted()
{
	m_nAcqPercent = 100;
	return TRUE;
}
BOOL CDRYDXD::AcqProgressSet(int nPercent)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nAcqPercent = nPercent;
	return TRUE;
}

BOOL CDRYDXD::CalProgressSet(int nPercent)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nCalPercent = nPercent;
	return TRUE;
}

CDRYManager::CDRYManager()
{
	msh_FrameBuffer = NULL;
	msh_ImgBuffer = NULL;
	msh_PreviewBuffer = NULL;

	m_CBRAcq = NULL;
	m_CBRCal = NULL;

	m_bFindModel = 0;
	m_bLoadFrame = 0;

	m_bPostProcessing = FALSE;
	m_bInitialized = FALSE;

	mi_DavinciFrameWidth = 0;
	mi_DavinciFrameHeight = 0;
	mi_DavinciImgWidth = 0;
	mi_DavinciImgHeight = 0;
}

CDRYManager::~CDRYManager()
{

}



BOOL CDRYManager::SetDetector(CDetector* pDet)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLog;

	if (pDet != NULL)
	{
		m_pCurDet = (CDRYDXD*)pDet;

		int nIndex = pDet->m_nDetIndex;

		pBox->GetDavInterface()->rVDACQ_SetDetectorIPAddr(pDet->m_strEthernetIPAddress);

		return TRUE;
	}
	return FALSE;
}

CDRYDXD* CDRYManager::GetCurDetector()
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

BOOL CDRYManager::WriteLogEngry(UINT Message, UINT wParam, UINT lParam)
{
	CString strLog;
	switch (Message)
	{
	case WM_USER_DAVINCI_ACQ_ERROR:
		if (lParam == cVDC_ETErr)
		{
			UniTrace(_T("cVDC_ETErr : error in the caller's program code"));
			//AfxMessageBox(_T("cVDC_ETErr : error in the caller's program code"));
		}
		else if (lParam == cVDACQ_ETLastErr)
		{
			UniTrace(_T("cVDC_ETLastErr : error from Windows API"));
			//AfxMessageBox(_T("cVDC_ETLastErr : error from Windows API"));
		}
		else if (lParam == cVDACQ_ETWSAErr)
		{
			UniTrace(_T("cVDC_ETWSAErr : error peculiarly from Windows Sockets"));
			//AfxMessageBox(_T("cVDC_ETWSAErr : error peculiarly from Windows Sockets"));
		}
		else
		{
			UniTrace(_T("cVDC_ETErr : error default"));
			//AfxMessageBox(_T("cVDC_ETErr : error default"));
		}
		
		break;
	case WM_USER_DAVINCI_ACQ_MODEL:
		OnDavinciAcqModel(wParam, lParam);
		break;
	case WM_USER_DAVINCI_ACQ_PROGRESS:
		strLog.Format(_T("Received data (%d rows complete)"), wParam);
		UniTrace(strLog);
		break;
	case WM_USER_DAVINCI_CAL_ERROR:
		if (lParam == cVDC_ETErr)
		{
			UniTrace(_T("cVDC_ETErr : error in the caller's program code"));
			//AfxMessageBox(_T("cVDC_ETErr : error in the caller's program code"));
		}
		else if (lParam == cVDACQ_ETLastErr)
		{
			UniTrace(_T("cVDC_ETLastErr : error from Windows API"));
			//AfxMessageBox(_T("cVDC_ETLastErr : error from Windows API"));
		}
		else if (lParam == cVDACQ_ETWSAErr)
		{
			UniTrace(_T("cVDC_ETWSAErr : error peculiarly from Windows Sockets"));
			//AfxMessageBox(_T("cVDC_ETWSAErr : error peculiarly from Windows Sockets"));
		}
		else 
		{
			UniTrace(_T("cVDC_ETErr : error default"));
			//AfxMessageBox(_T("cVDC_ETErr : error default"));
		}
		break;
	default:
		UniTrace(_T("WriteLogEngry : Nothing selected."));
		break;
	}
	return TRUE;
}
void CDRYManager::OnDavinciAcqModel(WPARAM wParam, LPARAM lParam)
{
	wchar_t cData[512];
	ZeroMemory(cData, sizeof(wchar_t) * 512);
	CString strData, temp;
	CString strTemp;
	if (wParam != 9)
	{
	
		strTemp.Format(L"OnDavinciAcqModel::Set strData wParam is [%ld]", wParam);
		UniTrace(strTemp);

		wcscpy(cData, (wchar_t*)lParam);
		strTemp.Format(L"OnDavinciAcqModel::Set strData set OK.");
		UniTrace(strTemp);
		//strData.Format(_T("%s"), (wchar_t *)lParam);
		CStringA strDataA;
		strDataA = cData;
		strData = strDataA;


	}

	switch ((int)wParam) {
	case 3:
		m_strPanelNo = strData;
		strTemp.Format(L"OnDavinciAcqModel::Panel no. is %s.", m_strPanelNo);
		UniTrace(strTemp);
		break;
	case 4:
		m_strScintillatorNo = strData;
		strTemp.Format(L"OnDavinciAcqModel::Scintillator no. is %s.", m_strScintillatorNo);
		UniTrace(strTemp);
		break;
	case 5:
		m_strWIFI = strData;
		strTemp.Format(L"OnDavinciAcqModel::WIFI Power is %s.", m_strWIFI);
		UniTrace(strTemp);
		break;
	case 6:
		m_strBattery = strData;
		strTemp.Format(L"OnDavinciAcqModel::Battery Power is %s.", m_strBattery);
		UniTrace(strTemp);
		break;
	case 7:
		m_strDetectorState = strData;
		strTemp.Format(L"OnDavinciAcqModel::Detector Status is %s.", m_strDetectorState);
		UniTrace(strTemp);
		break;
	case 8:
		m_strThermal = strData;
		strTemp.Format(L"OnDavinciAcqModel::Detector Thermal is %s.", m_strThermal);
		break;
	case 9:
		//m_strConnection = strData;
		break;
	case 0x00011010:
		temp.Format(_T("OnDavinciAcqModel::0x00011010 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011011:
		temp.Format(_T("OnDavinciAcqModel::0x00011011 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011012:
		if (m_bFindModel)
		{
			if ((strData.Mid(0, 2)).Find(_T("DA")) == 0)
				UniTrace(_T("OnDavinciAcqModel::LTX240AA01-A"));
			else if ((strData.Mid(0, 2)).Find(_T("DB")) == 0)
				UniTrace(_T("OnDavinciAcqModel::LLX240AB01"));
			else if ((strData.Mid(0, 2)).Find(_T("DC")) == 0)
				UniTrace(_T("OnDavinciAcqModel::SDX-4343CS"));
			else if ((strData.Mid(0, 2)).Find(_T("PA")) == 0)
				UniTrace(_T("OnDavinciAcqModel::SDX-4336CP"));
			else if ((strData.Mid(0, 2)).Find(_T("EA")) == 0)
				UniTrace(_T("OnDavinciAcqModel::Xmaru1210P"));
			else if ((strData.Mid(0, 2)).Find(_T("EB")) == 0)
				UniTrace(_T("OnDavinciAcqModel::Xmaru1210PCB"));
			else if ((strData.Mid(0, 2)).Find(_T("TR")) == 0)
				UniTrace(_T("OnDavinciAcqModel::Xmaru1210SCA/SCB"));
			else UniTrace(_T("OnDavinciAcqModel::Unidentified model"));
			m_bFindModel = 0;
		}
		else
		{
			temp.Format(_T("OnDavinciAcqModel::0x00011012 : %s"), strData);
			UniTrace(temp);
		}
		break;
	case 0x00011013:
		temp.Format(_T("OnDavinciAcqModel::0x00011013 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011014:
		temp.Format(_T("OnDavinciAcqModel::0x00011014 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011015:
		temp.Format(_T("OnDavinciAcqModel::0x00011015 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011016:
		temp.Format(_T("OnDavinciAcqModel::0x00011016 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00011017:
		temp.Format(_T("OnDavinciAcqModel::0x00011017 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x00000019:
		temp.Format(_T("OnDavinciAcqModel::0x00000019 : %s"), strData);
		UniTrace(temp);
		break;
	case 0x0000001A:
		temp.Format(_T("OnDavinciAcqModel::0x0000001A : %s"), strData);
		UniTrace(temp);
		break;
	};

}

BOOL CDRYManager::AddRAY(CDRYDXD* pRAY)
{
	if (pRAY != NULL)
	{
		m_vRAY.push_back(pRAY);
		return TRUE;
	}
	return FALSE;
}

CDRYDXD* CDRYManager::GetDetector(int nIndex)
{
	int nCount = m_vRAY.size();
	if (nIndex < nCount && nIndex >= 0)
	{
		return m_vRAY[nIndex];
	}
	return NULL;
}

CDRYDXD* CDRYManager::GetDetector(CString strAlias)
{
	int nCount = m_vRAY.size();
	for (int i = 0; i < nCount; i++)
	{
		if (strAlias == m_vRAY[i]->m_strAlias)
		{
			return m_vRAY[i];
		}
	}
	return NULL;
}

BOOL CDRYManager::Initialize(CDRYDXD* pDet)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLog;
	int nReturn = 0;
	if (m_bInitialized == FALSE)
	{
		//App Ini File Creation based on
		m_strImagePath = g_strRawFileLoc;;
		CreateDirectory(g_strRAY.GetBuffer(0), NULL);
		CreateDirectory(m_strImagePath.GetBuffer(0), NULL);

		pBox->GetDavInterface()->rVDACQ_SetDetectorIPAddr(pDet->m_strEthernetIPAddress);

		m_bInitialized = TRUE;
	}
	return TRUE;
}


BOOL CDRYManager::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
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


	AcqRAY((void*)pArg);
	/*HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqRAY, (void*)pArg, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}*/
	return TRUE;
}

BOOL CDRYManager::StopAcquisition()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	g_bStopAcq = TRUE;

	if (m_CBRAcq)
	{
		strLog.Format(L"[StopAcquisition] Trying Abort .... \n");
		UniTrace(strLog);
		bool bSuccess = pBox->GetDavInterface()->rVDACQ_Abort(m_CBRAcq);
		if (bSuccess == true)
		{
			strLog.Format(L"[StopAcquisition] Abort Successful \n");
			UniTrace(strLog);
			if (m_CBRAcq)
			{
				pBox->GetDavInterface()->rVDACQ_Close(m_CBRAcq);
				m_CBRAcq = NULL;
				strLog.Format(L"[StopAcquisition] Close Successful \n");
				UniTrace(strLog);
				return TRUE;
			}
		}
	}
	return FALSE;
}

BOOL CDRYManager::IsConnected()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	int nReturn = 0;
	
	tVDACQ_CallBackRec *pCBRAcq = nullptr;		// callback for acquisition (dark and bright)
	tCallBackRec CBUParam;

	CBUParam.rNumReceivedRows = -1;
	CBUParam.rComplete = 0;
	CBUParam.rhWnd = (CWnd*)pBox->GetRyMan();
	CBUParam.rCalMode = cVDACQ_FBright;

	pCBRAcq = pBox->GetDavInterface()->rVDACQ_Connect(0, iCallBackProc_Acquisition, &CBUParam, NULL, -1);

	if (pCBRAcq != NULL)
	{
		pBox->GetDavInterface()->rVDACQ_Close(pCBRAcq);
		strLog.Format(L"[IsConnected] Successful to Connect (rVDACQ_Connect())\n");
		UniTrace(strLog);
		return TRUE;
	}
	else
	{
		strLog.Format(L"[IsConnected] Fail to Connect (rVDACQ_Connect())\n");
		UniTrace(strLog);
		return FALSE;
	}
}

BOOL CDRYManager::VADAV_MapDLL(const TCHAR *ADllFName, tVADAV_InterfaceRec *AIntfRec)
{
	memset(AIntfRec, 0, sizeof(tVADAV_InterfaceRec));
	// define library file name
	TCHAR  qDllFName[256];
	if (ADllFName && ADllFName != (const TCHAR*)-1)
		_tcscpy(qDllFName, ADllFName);
	else {
		// replace module name with 'VADAV.dll'
		GetModuleFileName(NULL, qDllFName, sizeof(qDllFName) / sizeof(TCHAR));
		if (!ADllFName) _tcscpy(_tcsrchr(qDllFName, _T('\\')) + 1, _T("VADAV.dll"));
		else _tcscpy(_tcsrchr(qDllFName, _T('.')) + 1, _T("dll"));
		if (GetFileAttributes(qDllFName) == -1) // search the DLL in ./
			_tcscpy(qDllFName, _tcsrchr(qDllFName, _T('\\')) + 1);
	}; // if ADllName
	   // load library
	AIntfRec->rHDLL = LoadLibrary(qDllFName);
	if (!AIntfRec->rHDLL) {
		iErrorMsg(qDllFName, GetLastError());
		return FALSE;
	};
	BOOL   qOk = FALSE;
	// map imported functions
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_DialogH"), (FARPROC*)&AIntfRec->rVD_Dialog))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_LogOpen"), (FARPROC*)&AIntfRec->rVD_LogOpen))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_LogMsg"), (FARPROC*)&AIntfRec->rVD_LogMsg))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_LogClose"), (FARPROC*)&AIntfRec->rVD_LogClose))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_LogFlush"), (FARPROC*)&AIntfRec->rVD_LogFlush))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_GetHomeDirectory"), (FARPROC*)&AIntfRec->rVD_GetHomeDirectory))
		goto labLeave;
	/*
	if (!iGetPA( AIntfRec->rHDLL, _T("VD_IniProfSetSection"), (FARPROC*)&AIntfRec->rVD_IniProfSetSection ))
	goto labLeave;
	if (!iGetPA( AIntfRec->rHDLL, _T("VD_IniProfGetStr"), (FARPROC*)&AIntfRec->rVD_IniProfGetStr ))
	goto labLeave;
	if (!iGetPA( AIntfRec->rHDLL, _T("VDACQ_VendorCommand"), (FARPROC*)&AIntfRec->rVDACQ_VendorCommand ))
	goto labLeave;
	*/
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetDetectorIPAddr"), (FARPROC*)&AIntfRec->rVDACQ_GetDetectorIPAddr))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_SetDetectorIPAddr"), (FARPROC*)&AIntfRec->rVDACQ_SetDetectorIPAddr))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_SetFrameDim"), (FARPROC*)&AIntfRec->rVDACQ_SetFrameDim))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetFrameDim"), (FARPROC*)&AIntfRec->rVDACQ_GetFrameDim))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_Connect"), (FARPROC*)&AIntfRec->rVDACQ_Connect))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_SendCommand"), (FARPROC*)&AIntfRec->rVDACQ_SendCommand))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_SendCommandParam"), (FARPROC*)&AIntfRec->rVDACQ_SendCommandParam))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_StartFrame"), (FARPROC*)&AIntfRec->rVDACQ_StartFrame))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_LoadFrame"), (FARPROC*)&AIntfRec->rVDACQ_LoadFrame))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetFrameNum"), (FARPROC*)&AIntfRec->rVDACQ_GetFrameNum))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetFrame"), (FARPROC*)&AIntfRec->rVDACQ_GetFrame))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetDetectorInfo"), (FARPROC*)&AIntfRec->rVDACQ_GetDetectorInfo))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetQualityWireless"), (FARPROC*)&AIntfRec->rVDACQ_GetQualityWireless))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_GetBatteryRemaining"), (FARPROC*)&AIntfRec->rVDACQ_GetBatteryRemaining))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDDBG_SendCommand"), (FARPROC*)&AIntfRec->rVDDBG_SendCommand))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_Abort"), (FARPROC*)&AIntfRec->rVDACQ_Abort))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_Close"), (FARPROC*)&AIntfRec->rVDACQ_Close))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_Shutdown"), (FARPROC*)&AIntfRec->rVDACQ_Shutdown))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_CheckConnection"), (FARPROC*)&AIntfRec->rVDACQ_CheckConnection))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDACQ_ReDark"), (FARPROC*)&AIntfRec->rVDACQ_ReDark))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetImageDim"), (FARPROC*)&AIntfRec->rVDC_GetImageDim))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_CutImage"), (FARPROC*)&AIntfRec->rVDC_CutImage))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_Process"), (FARPROC*)&AIntfRec->rVDC_Process))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_ProcessEx"), (FARPROC*)&AIntfRec->rVDC_ProcessEx))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_Abort"), (FARPROC*)&AIntfRec->rVDC_Abort))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_Close"), (FARPROC*)&AIntfRec->rVDC_Close))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetCalibrationDirectory"), (FARPROC*)&AIntfRec->rVDC_GetCalibrationDirectory))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_SetCalibrationDirectory"), (FARPROC*)&AIntfRec->rVDC_SetCalibrationDirectory))
		goto labLeave;

	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetCalibrationInit"), (FARPROC*)&AIntfRec->rVDC_GetCalibrationInit))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_SetCalibrationInit"), (FARPROC*)&AIntfRec->rVDC_SetCalibrationInit))
		goto labLeave;

	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetImgCutParams"), (FARPROC*)&AIntfRec->rVDC_GetImgCutParams))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_SetImgCutParams"), (FARPROC*)&AIntfRec->rVDC_SetImgCutParams))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GenerateAuto"), (FARPROC*)&AIntfRec->rVDC_GenerateAuto))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetDark"), (FARPROC*)&AIntfRec->rVDC_GetDark))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetDarkAllInitModes"), (FARPROC*)&AIntfRec->rVDC_GetDarkAllInitModes))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GetBright"), (FARPROC*)&AIntfRec->rVDC_GetBright))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDC_GenerateBright"), (FARPROC*)&AIntfRec->rVDC_GenerateBright))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDIP_Process"), (FARPROC*)&AIntfRec->rVDIP_Process))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDIP_Abort"), (FARPROC*)&AIntfRec->rVDIP_Abort))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VDIP_Close"), (FARPROC*)&AIntfRec->rVDIP_Close))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_Set_Preview"), (FARPROC*)&AIntfRec->rVD_Set_Preview))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_Set_Acquisition"), (FARPROC*)&AIntfRec->rVD_Set_Acquisition))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_Set_Calibration"), (FARPROC*)&AIntfRec->rVD_Set_Calibration))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_Set_ImgProcess"), (FARPROC*)&AIntfRec->rVD_Set_ImgProcess))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_GetImage"), (FARPROC*)&AIntfRec->rVD_GetImage))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_GetImageSP"), (FARPROC*)&AIntfRec->rVD_GetImageSP))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_GetImageCancel"), (FARPROC*)&AIntfRec->rVD_GetImageCancel))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_Get_Calibration"), (FARPROC*)&AIntfRec->rVD_Get_Calibration))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("VD_ConnectRestore"), (FARPROC*)&AIntfRec->rVD_ConnectRestore))
		goto labLeave;



	// success
	qOk = TRUE;
	// leave
labLeave:
	if (!qOk)
		VADAV_ReleaseDLL(AIntfRec);
	return qOk;
}

void CDRYManager::VADAV_ReleaseDLL(tVADAV_InterfaceRec *AIntfRec)
{
	if (AIntfRec->rHDLL) {
		FreeLibrary(AIntfRec->rHDLL);
		AIntfRec->rHDLL = NULL;
	};
}


void CDRYManager::iErrorMsg(const TCHAR *AMsg, int AErrCode)
{
	TCHAR qMsg[256], qErrDescr[180];
	_tcscpy(qMsg, AMsg);
	if (AErrCode) {
		_tcscat(qMsg, _T("\n"));
		if (FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, AErrCode, 0,
			qErrDescr, sizeof(qErrDescr) - 1, NULL) <= 0)
			_stprintf(qErrDescr, _T("#%d"), AErrCode);
		_tcscat(qMsg, qErrDescr);
	}; // if AErrCode
	MessageBox(NULL, qMsg, _T("X-ray detector library's load error"), MB_OK | MB_ICONSTOP);
}

BOOL CDRYManager::iGetPA(HINSTANCE AHDll, const TCHAR *AFuncName, FARPROC *AFuncRef)
{
#ifdef UNICODE
	char qFuncName[80];
	WideCharToMultiByte(CP_ACP, 0, AFuncName, -1, qFuncName, 79, NULL, NULL);
	*AFuncRef = GetProcAddress(AHDll, qFuncName);
#else
	*AFuncRef = GetProcAddress(AHDll, AFuncName);
#endif
	if (*AFuncRef)
		return TRUE;
	TCHAR qErrMsg[256];
	_tcscpy(qErrMsg, _T("Can't find exported function \""));
	_tcscat(qErrMsg, AFuncName); _tcscat(qErrMsg, _T("\""));
	iErrorMsg(qErrMsg, 0);
	return FALSE;
}

void CDRYManager::OnDavinciAcqComplete(WPARAM wParam, LPARAM lParam)
{
	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	{
		CFile fp;
		CString strHead, date, str, SavePath;
		date = oleDateTime.Format(_T("%y%m%d_%H%M%S")) + L".raw";
		SavePath.Format(_T("%s\\%s"), m_strImagePath, date);

		strLog.Format(L"[OnDavinciAcqComplete] Path to Write is [%s]", SavePath);
		UniTrace(strLog);

		fp.Open(SavePath, CFile::modeCreate | CFile::modeWrite);
		fp.Write(msh_FrameBuffer, mi_DavinciFrameWidth*mi_DavinciFrameHeight * sizeof(short));
		fp.Close();
		UniTrace(_T("[OnDavinciAcqComplete] Acqusition Complete"));
		
		if (m_CBRAcq)
		{

			OnCompleteDavinci((WPARAM)mi_DavinciImgWidth, (LPARAM)mi_DavinciImgHeight);

			UniTrace(_T("[OnDavinciAcqComplete] Call rVDACQ_Close()"));
			pBox->GetDavInterface()->rVDACQ_Close(m_CBRAcq); // it does nothing when qACQ_CBR=nil 
			UniTrace(_T("[OnDavinciAcqComplete] rVDACQ_Close() Done"));
			m_CBRAcq = NULL;
		}
		//OnCompleteDavinci((WPARAM)mi_DavinciImgWidth, (LPARAM)mi_DavinciImgHeight);
	}
}

void CDRYManager::OnCompleteDavinci(WPARAM wParam, LPARAM lParam)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	UniTrace(_T("[OnCompleteDavinci] Call rVDC_Process()"));
	CString strLog;
	BOOL AOfsCal, AGainCal, ABadPixMap, AHWOfsCal;
	int ACalOpt = 0;

	pBox->GetDavInterface()->rVD_Get_Calibration(AOfsCal, AGainCal, ABadPixMap, AHWOfsCal);

	if (AOfsCal)
		ACalOpt |= cVDC_FCalOffs;
	if (AGainCal)
		ACalOpt |= cVDC_FCalGain;
	if (ABadPixMap)
		ACalOpt |= cVDC_FBadPixMap;
	if (AHWOfsCal)
		ACalOpt |= cVDC_FChkHWDark;

	// Pre-Processing
	m_CBRCal = pBox->GetDavInterface()->rVDC_Process(
		ACalOpt,			                                       	 // apply calibration options
		iCallBackProc_Calibration,                            // supplied callback procedure
		&m_CBUParam,                                           // custom information record
		msh_FrameBuffer);                                      // allocated buffer
}

void CDRYManager::OnDavinciCalComplete(WPARAM wParam, LPARAM lParam)
{
	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();
	
	CString strLog;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	UniTrace(_T("VDC_Process() Done"));

	//OutputDebugString(_T("\nCall rVDC_CutImage()"));
	//pBox->GetDavInterface()->rVDC_CutImage(msh_FrameBuffer, msh_ImgBuffer);
	//OutputDebugString(_T("\nrVDC_CutImage() Done"));

	/************************************************************************/
	//--  Save Raw File
	CFile fp;
	CString strHead, date, str, SavePath;
	date = oleDateTime.Format(_T("%y%m%d_%H%M%S_cal")) + L".raw";
	SavePath.Format(_T("%s\\%s"), m_strImagePath, date);

	strLog.Format(L"[OnDavinciCalComplete] Path to Write Cal is [%s], %d, %d", SavePath, mi_DavinciImgWidth, mi_DavinciImgHeight);
	UniTrace(strLog);

	fp.Open(SavePath, CFile::modeCreate | CFile::modeWrite);
	fp.Write(msh_FrameBuffer, mi_DavinciFrameWidth*mi_DavinciFrameHeight * sizeof(short));
	fp.Close();
	
	//--  Copy Image & Call Post Processing.
	CDRYDXD* pRAY = NULL;
	pRAY = GetCurDetector();
	if (pRAY != NULL)
	{
		CString strLog;
		strLog.Format(L"[OnDavinciCalComplete] Copy Image & Call Post Processing. 1 \n");
		UniTrace(strLog);

		//pRAY->m_pBufAcquired = new BYTE[mi_DavinciImgWidth *mi_DavinciImgHeight * sizeof(short)];
		//memcpy(pRAY->m_pBufAcquired, msh_ImgBuffer, sizeof(BYTE) * mi_DavinciImgWidth*mi_DavinciImgHeight * sizeof(short));
		pRAY->m_pBufAcquired = (BYTE*)msh_FrameBuffer;

		strLog.Format(L"[OnDavinciCalComplete] Copy Image & Call Post Processing. 2 \n");
		UniTrace(strLog);

		pBox->SetCurrentDetector(pRAY); // Set Current Detector received Image.

		strLog.Format(L"[OnDavinciCalComplete] Copy Image & Call Post Processing. 3 \n");
		UniTrace(strLog);

		if (pRAY->m_pMainFrm != NULL)
		{
			strLog.Format(L"[OnDavinciCalComplete] Copy Image & Call Post Processing. 4::Call Timer\n");
			UniTrace(strLog);
			pRAY->m_pMainFrm->SetTimer(1001, 100, NULL); // Load raw file by
		}
		pRAY->m_nStatus = _DET_CONNECTED_ONLY_;
	}

	if (msh_ImgBuffer)
	{
		delete[] msh_ImgBuffer;
		msh_ImgBuffer = NULL;
	}
	if (msh_FrameBuffer)
	{
		//delete[] msh_FrameBuffer;
		msh_FrameBuffer = NULL;
	}
	if (msh_PreviewBuffer)
	{
		delete[] msh_PreviewBuffer;
		msh_PreviewBuffer = NULL;
	}
	if (m_CBRCal)
	{
		UniTrace(_T("Call rVDC_Close()"));
		pBox->GetDavInterface()->rVDC_Close(m_CBRCal); // it does nothing when qACQ_CBR=nil 
		m_CBRCal = NULL;
		UniTrace(_T("VDC_Close() Done"));
	}
}