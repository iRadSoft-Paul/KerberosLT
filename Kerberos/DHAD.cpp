#include "stdafx.h"
#include "DHAD.h"
#include "UniDataBox.h"
#include "MainFrm.h"
#include "UniCipherManager.h"

extern CString g_strHAD;
extern CString g_strRawFileLoc;

extern CString g_strLGDXDMapFile;
extern CString g_strRawFileLoc;
//int g_nWriteFileNum = 0;

extern BOOL g_bStopAcq;
extern BOOL g_bEnterGetRawImage;

UINT WINAPI AcqHAD(void* pArgument);
void WriteHADLog(int nErr);

typedef struct {
	CMainFrame* pMainFrm;
	CDetector* pDet;
	BYTE* pData;
} AcqArg;


static void _stdcall aUserCBP_DlibMessage(tMsg_CBRec * LCallBackRec)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDHADManager *pParent = (CDHADManager*)LCallBackRec->aUserParam;
	CString cstr_temp;
	cstr_temp.Format(_T("[Dlib Msg] %s\n"), LCallBackRec->logMsg);
	UniTrace(cstr_temp);

}

static void _stdcall aUserCBP_Acquisition(tDLIB_CBRec *ACallBackRec)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();

	CDHADManager *pParent = (CDHADManager*)ACallBackRec->rUserParam;
	int CapturePercent = ACallBackRec->rCapturePercent;
	switch (ACallBackRec->rType) {
		// errors
	case ESockErr:
	{
		switch (ACallBackRec->rEvent)
		{
		case DLIB_CREATE_SOCKET_ERROR:
		{
			strLog.Format(L"[CBP_Acquisition]  DLIB_CREATE_SOCKET_ERROR \n");
			UniTrace(strLog);
			break;
		}
		case DLIB_CONNECT_SOCKET_ERROR:
		{
			strLog.Format(L"[CBP_Acquisition]  DLIB_CONNECT_SOCKET_ERROR \n");
			UniTrace(strLog);
			break;
		}
		case DLIB_INVALID_SOCKET_ERROR:
		{
			strLog.Format(L"[CBP_Acquisition]  DLIB_INVALID_SOCKET_ERROR \n");
			UniTrace(strLog);
			break;
		}
		}
		break;
	}
	case ETAck:
	{
		switch (ACallBackRec->rEvent)
		{
		case EAck_TimeOut:
		{
			strLog.Format(L"[CBP_Acquisition]  Ack_TimeOut \n");
			UniTrace(strLog);
			break;
		}
		case EAbort:
		{
			strLog.Format(L"[CBP_Acquisition]  Abort \n");
			UniTrace(strLog);
			break;
		}
		}
		break;
	}
	case ETTrace: {
		switch (ACallBackRec->rEvent) {
		case EClose:
		{
			CDHAD* pHAD = pParent->GetCurDetector();
			if (pHAD != NULL)
			{
				pHAD->m_nStatus = _DET_CONNECTED_ONLY_;
			}
			strLog.Format(L"[CBP_Acquisition]  Close \n");
			UniTrace(strLog);
			break;
		}
		case ECapturePerc:
		{
			if (ACallBackRec->rCapturePercent == 0)
			{
				pParent->AcqProgressSet(0);
				strLog.Format(L"[CBP_Acquisition]  Capture Percent : 0%%\n");
				UniTrace(strLog);
			}
			if (ACallBackRec->rCapturePercent == 30)
			{
				pParent->AcqProgressSet(30);
				strLog.Format(L"[CBP_Acquisition]  Capture Percent : 30%%\n");
				UniTrace(strLog);
			}
			if (ACallBackRec->rCapturePercent == 60)
			{
				pParent->AcqProgressSet(60);
				strLog.Format(L"[CBP_Acquisition]  Capture Percent : 60%%\n");
				UniTrace(strLog);
			}
			if (ACallBackRec->rCapturePercent >= 100) {
				strLog.Format(L"[CBP_Acquisition]  Capture Percent : 100%%\n");
				UniTrace(strLog);
				pParent->AcqProgressSet(100);

				CFile fp;

				CString strHead, date, str;

				date = oleDateTime.Format(_T("%y%m%d_%H%M%S")) + L".raw";

				CString SavePath;
				SavePath.Format(_T("%s\\%s"), pParent->m_Image_path, date);
				
				fp.Open(SavePath, CFile::modeCreate | CFile::modeWrite);
				
				if (ACallBackRec->rFrameBuffer != NULL) {
					pBox->GetDlibInterface()->dWriteDateTime(ACallBackRec->rFrameBuffer[0], ACallBackRec->rFrameBuffer[1], ACallBackRec->rFrameBuffer[2]
						, ACallBackRec->rFrameBuffer[3], ACallBackRec->rFrameBuffer[4], ACallBackRec->rFrameBuffer[5]);
					fp.Write(ACallBackRec->rFrameBuffer, ACallBackRec->rFrameHeight * ACallBackRec->rFrameWidth * sizeof(UINT16));
					pParent->FrameBuf = ACallBackRec->rFrameBuffer;

					strLog.Format(L"[CBP_Acquisition] Successful to Save Image : %s\n", SavePath);
					UniTrace(strLog);

				}
				else
				{
					strLog.Format(L"[CBP_Acquisition] Failt to Save Image : %s\n", SavePath);
					UniTrace(strLog);
				}
				fp.Close();
				
				strLog.Format(L"[CBP_Acquisition] 1 \n");
				UniTrace(strLog);

				pBox->GetDlibInterface()->dClose();

				strLog.Format(L"[CBP_Acquisition] 2 \n");
				UniTrace(strLog);

				pParent->GetCalibratedImage();

				strLog.Format(L"[CBP_Acquisition] 4 \n");
				UniTrace(strLog);

				pParent->AcqCompleted();

				strLog.Format(L"[CBP_Acquisition] 5 \n");
				UniTrace(strLog);

				//pParent->FrameBuf = NULL;

				///////////////////////////////////////////////////////////////////////////////////////



				///////////////////////////////////////////////////////////////////////////////////////
			}
			break;
		}
		}; // switch rEvent
		break;
	}
	}; // switch rType
}

static void _stdcall aUserCBP_Preprocessing(tDLIB_CBRec *ACallBackRec)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();

	CDHADManager *pParent = (CDHADManager*)ACallBackRec->rUserParam;

	switch (ACallBackRec->rType) {
	case ETTrace: {
		switch (ACallBackRec->rEvent) {
		case EClose:
		{
			strLog.Format(L"[CBP_Preprocessing]  nProcess EClose\n");
			UniTrace(strLog);
			break;
		}
		case ECapturePerc:
		{
			if (ACallBackRec->rCapturePercent == 0)
			{
				strLog.Format(L"[CBP_Preprocessing]  Preprocessing Percent : 0%%\n");
				UniTrace(strLog);

				pParent->CalProgressSet(0);
			}
			if (ACallBackRec->rCapturePercent == 45)
			{
				strLog.Format(L"[CBP_Preprocessing] Preprocessing Percent : 45%%\n");
				UniTrace(strLog);

				pParent->CalProgressSet(45);
			}
			if (ACallBackRec->rCapturePercent == 70)
			{
				strLog.Format(L"[CBP_Preprocessing] Preprocessing Percent : 70%%\n");
				UniTrace(strLog);

				pParent->CalProgressSet(70);
			}
			if (ACallBackRec->rCapturePercent >= 100) {
				strLog.Format(L"[CBP_Preprocessing] Preprocessing Percent : 100%%\n");
				UniTrace(strLog);

				pParent->CalProgressSet(100);
				CFile fp;

				CString strHead, date, str;

				date = oleDateTime.Format(_T("%y%m%d_%H%M%S")) + L"_cal.raw";

				CString SavePath;
				SavePath.Format(_T("%s\\%s"), pParent->m_Image_path, date);

				fp.Open(SavePath, CFile::modeCreate | CFile::modeWrite);
				tVaU_ImgDim* IDim = &(pParent->m_CurrentParam)->ImgDim;
				
				if ((pParent->m_CurrentParam)->Crop) {
					UINT16* ImgBuf = nullptr;
					int Ch = IDim->rFrameHeight - IDim->rImgCutTop - IDim->rImgCutBottom;
					int Cw = IDim->rFrameWidth - IDim->rImgCutLeft - IDim->rImgCutRight;
					ImgBuf = new UINT16[Ch * Cw];
					pBox->GetDlibInterface()->dCropFrame(ACallBackRec->rFrameBuffer, ImgBuf, IDim);
					fp.Write(ImgBuf, Ch * Cw * sizeof(UINT16));
					delete[] ImgBuf;
				}
				else {
					if (ACallBackRec->rFrameBuffer != NULL) {
						pBox->GetDlibInterface()->dWriteDateTime(ACallBackRec->rFrameBuffer[0], ACallBackRec->rFrameBuffer[1], ACallBackRec->rFrameBuffer[2]
							, ACallBackRec->rFrameBuffer[3], ACallBackRec->rFrameBuffer[4], ACallBackRec->rFrameBuffer[5]);

						fp.Write(ACallBackRec->rFrameBuffer, ACallBackRec->rFrameHeight * ACallBackRec->rFrameWidth * sizeof(UINT16));

						//pBox->GetHADMan()->m_pFrameBuffer = ACallBackRec->rFrameBuffer;
						
						strLog.Format(L"[CBP_Preprocessing] Successful to Save Image : %s\n", SavePath);
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"[CBP_Preprocessing] Fail to Save Image : %s\n", SavePath);
						UniTrace(strLog);
					}
				}

				fp.Close();

				CDHAD* pHAD = NULL;
				pHAD = pParent->GetCurDetector();
				if (pHAD != NULL)
				{
					strLog.Format(L"[CBP_Preprocessing] 1 \n");
					UniTrace(strLog);
					
					pHAD->m_pBufAcquired = new BYTE[ACallBackRec->rFrameHeight * ACallBackRec->rFrameWidth * 2];
					memcpy(pHAD->m_pBufAcquired, ACallBackRec->rFrameBuffer, sizeof(BYTE) * ACallBackRec->rFrameHeight * ACallBackRec->rFrameWidth * 2);

					strLog.Format(L"[CBP_Preprocessing] 2 \n");
					UniTrace(strLog);

					pBox->SetCurrentDetector(pHAD); // Set Current Detector received Image.

					strLog.Format(L"[CBP_Preprocessing] 3\n");
					UniTrace(strLog);
					
					if (pHAD->m_pMainFrm != NULL)
					{
						strLog.Format(L"[CBP_Preprocessing] Call Timer\n");
						UniTrace(strLog);
						pHAD->m_pMainFrm->SetTimer(1001, 100, NULL); // Load raw file by
					}

					pHAD->m_nStatus = _DET_CONNECTED_ONLY_;
				}

			}
			break;
		}
		}; // switch rEvent
		break;
	}
	}; // switch rType
}

static void _stdcall aUserCBP_GetInfo(tDLIB_CBRec *ACallBackRec)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDHADManager *pParent = (CDHADManager*)ACallBackRec->rUserParam;

	tPacket* Pkt = (tPacket*)(ACallBackRec->rPacketData);
	
	TCHAR Buf[WCHAR_MAX_LENGTH] = { 0 };
	switch (ACallBackRec->rType) {
	
	case ESockErr:
	{
		switch (ACallBackRec->rEvent)
		{
		case DLIB_CREATE_SOCKET_ERROR:
		{
			break;
		}
		case DLIB_CONNECT_SOCKET_ERROR:
		{
			break;
		}
		case DLIB_INVALID_SOCKET_ERROR:
		{
			break;
		}
		}
		break;
	}
	case ETTrace:
	{
		switch (ACallBackRec->rEvent) {
		case EClose:
		{
			TRACE(_T("\nGet info EClose\n"));
			break;
		}
		}
		break;
	}
	case ETAck:
	{
		switch (ACallBackRec->rEvent) {
		case EAck_Ver_Firmware:
		{
			char* str = (char*)Pkt->rData;
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, str, strlen(str), Buf, WCHAR_MAX_LENGTH);
			//pParent->SetDlgItemText(IDC_EDIT_READ_VERSION, Buf);
			break;
		}
		case EAck_Ver_FPGA:
		{
			char* str = (char*)Pkt->rData;
			MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED, str, strlen(str), Buf, WCHAR_MAX_LENGTH);
			//pParent->SetDlgItemText(IDC_EDIT_READ_VERSION, Buf);
			break;
		}
		case EAck_TimeOut:
		{
			break;
		}
		default:
		{
		}
		}
		break;
	}
	}; // switch rEvent
}

static void _stdcall aUserCBP_ModeChange(tDLIB_CBRec *ACallBackRec)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDHADManager *pParent = (CDHADManager*) ACallBackRec->rUserParam;

	tPacket* Pkt = (tPacket*)(ACallBackRec->rPacketData);
	switch (ACallBackRec->rType)
	{
	case ESockErr:
	{
		switch (ACallBackRec->rEvent)
		{
		case DLIB_CREATE_SOCKET_ERROR:
		{
			break;
		}
		case DLIB_CONNECT_SOCKET_ERROR:
		{
			break;
		}
		case DLIB_INVALID_SOCKET_ERROR:
		{
			break;
		}
		}
		break;
	}
	case ETAck:
	{
		switch (ACallBackRec->rEvent) {
		case EAck_TimeOut:
		{
			break;
		}
		}
		break;
	}
	case ETTrace:
	{
		switch (ACallBackRec->rEvent) {
		case EAck_EParam_FPGA:
		{
			TRACE(_T("\nEAck_EParam_FPGA \n"));
			break;
		}
		case EAck_EParam_ROIC:
		{
			TRACE(_T("\nEAck_EParam_ROIC\n"));
			break;
		}
		case EClose:
		{
			TRACE(_T("\nMode Change EClose\n"));
			break;
		}
		}
		break;
	}
	}; // switch rEvent
}


CDHAD::CDHAD()
{
	m_nDetType = HAD;
	m_BasePath = g_strHAD;
	m_AppIniPath = g_strHAD;
	m_AppIniPath += _T("HAD.ini");
	m_strCalPath = g_strHAD + L"Cal\\";
	//m_strINIPath = g_strHAD + L"INI\\";
	//m_strImagePath = g_strRawFileLoc;
	m_Image_path = g_strRawFileLoc;;
	m_nCntDet = 1;

	m_nDetNo = 0;
	m_lastSelected = 0;
	FrameBuf = NULL;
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


CDHAD::~CDHAD()
{
}

void CDHAD::TraceSystemInfo()
{

}
int CDHAD::GetCurStatus()
{
	int nReturn = 0;
	
	nReturn = m_nStatus;
	
	return nReturn;
}

BOOL CDHAD::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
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

	int nRet = AcqHAD((void*)pArg);
	if (nRet == 0)
	{
		AcqHAD((void*)pArg);
	}

	//HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqHAD, (void*)pArg, 0, &dwThreadID);
	//if (hThread != NULL) {
	//	CloseHandle(hThread);
	//}

	return TRUE;
}

//virtual BOOL RunAcquisition();
UINT WINAPI AcqHAD(void* pArgument)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	AcqArg* pArg = (AcqArg*)pArgument;
	CMainFrame* pMainFrm = pArg->pMainFrm;
	CDHAD* pHAD = (CDHAD*)pArg->pDet;

	BYTE* pData = pArg->pData;
	int res = 0;
	//Dark reference image Check
	if (pBox->GetDlibInterface()->dCheckCalibrationSet((TCHAR*)(LPCTSTR)pBox->GetHADMan()->GetCalibPathByMode(), AF_OfsCorrection) == 0) {
		strLog.Format(L"[AcqHAD]cDark.raw file does not exist");
		UniTrace(strLog);
		return 0;
	}
	//Gain reference image Check
	if (pBox->GetDlibInterface()->dCheckCalibrationSet((TCHAR*)(LPCTSTR)pBox->GetHADMan()->GetCalibPathByMode(), AF_GainCorrection) == 0) {
		strLog.Format(L"[AcqHAD]CalSet??_?????.raw file(s) does not exist");
		UniTrace(strLog);
		return 0;
	}
	//BPM reference image Check
	if (pBox->GetDlibInterface()->dCheckCalibrationSet((TCHAR*)(LPCTSTR)pBox->GetHADMan()->GetCalibPathByMode(), AF_BPCorrection) == 0) {
		strLog.Format(L"[AcqHAD]BPM.raw file does not exist\n");
		UniTrace(strLog);
		return 0;
	}

	//Cal 디렉토리 set
	res = pBox->GetDlibInterface()->dSetCalibDir((TCHAR*)(LPCTSTR)pBox->GetHADMan()->GetCalibPathByMode());
	if ( res == DLIB_OK)
	{
		strLog.Format(L"[AcqHAD]GetCalibPathByMode Successful\n");
		UniTrace(strLog);
	}
	else
	{
		strLog.Format(L"[AcqHAD]GetCalibPathByMode Fail\n");
		UniTrace(strLog);
		WriteHADLog(res);
		return 0;
	}

	//IP set
	res = pBox->GetDlibInterface()->dSetIPAddr(pBox->GetHADMan()->m_CurrentParam->IP_Addr, _countof(pBox->GetHADMan()->m_CurrentParam->IP_Addr));
	if ( res == DLIB_OK)
	{
		strLog.Format(L"[AcqHAD]dSetIPAddr Successful [%s]\n", pBox->GetHADMan()->m_CurrentParam->IP_Addr);
		UniTrace(strLog);
	}
	else
	{
		strLog.Format(L"[AcqHAD]dSetIPAddr Fail [%s]\n", pBox->GetHADMan()->m_CurrentParam->IP_Addr);
		UniTrace(strLog);
		WriteHADLog(res);
		return 0;
	}

	//Acquisition Parameter set
	tAcqPar*			pAcqPar = &pBox->GetHADMan()->m_AcqPar;
	memset(pAcqPar, 0, sizeof(tAcqPar));

	pAcqPar->ExpTime = pBox->GetHADMan()->m_CurrentParam->WndTime;
	pAcqPar->ExpDelay = pBox->GetHADMan()->m_CurrentParam->ExpDelay;
	pAcqPar->PostDelay = pBox->GetHADMan()->m_CurrentParam->PostDelay;
	pAcqPar->PreDelay = pBox->GetHADMan()->m_CurrentParam->PreDelay;
	pAcqPar->RdyDelay = pBox->GetHADMan()->m_CurrentParam->RdyDelay;
	pBox->GetHADMan()->m_Image_path = pBox->GetHADMan()->m_CurrentParam->PathImg;

	strLog.Format(L"[AcqHAD]ExpTime:%d, ExpDelay:%d, PostDelay:%d, PreDelay:%d, RdyDelay:%d\n", pAcqPar->ExpTime, pAcqPar->ExpDelay, pAcqPar->PostDelay, pAcqPar->PreDelay, pAcqPar->RdyDelay);
	UniTrace(strLog);

	strLog.Format(L"[AcqHAD]PathImg:%s\n", pBox->GetHADMan()->m_Image_path);
	UniTrace(strLog);

	if (GetFileAttributes(pBox->GetHADMan()->m_Image_path) == -1)
	{
		pBox->GetHADMan()->MakeDir(pBox->GetHADMan()->m_Image_path);
	}
	////////////////////////////////////////////////////////////////////////////////////////////////////
	//GetImage - 영상 조사 대기//////////////////////////////////////////////////////////////////////

	g_bEnterGetRawImage = TRUE;

	pHAD->m_nStatus = _DET_WAITING_IMAGE_;

	//res = pBox->GetDlibInterface()->dGetImage(aUserCBP_Acquisition, pBox->GetHADMan(), pAcqPar, true);
	res = pBox->GetDlibInterface()->dGetImage(aUserCBP_Acquisition, pBox->GetHADMan(), pAcqPar, false);

	strLog.Format(L"[AcqHAD]: dGetImage returned with ( %d ) ", res);
	UniTrace(strLog);

	g_bEnterGetRawImage = FALSE;
	////////////////////////////////////////////////////////////////////////////////////////////////////
	if (res == DLIB_Detector_Working)
	{
		strLog.Format(L"[AcqHAD]: Detector working...");
		UniTrace(strLog);
		pHAD->m_nStatus = _DET_WAITING_IMAGE_;
		
		if (pArg != NULL)
		{
			delete pArg;
		}
		Sleep(500);
		return 0;
	}
	if (res == DLIB_CREATE_SOCKET_ERROR || res == DLIB_CONNECT_SOCKET_ERROR || res == DLIB_INVALID_SOCKET_ERROR)
	{
		strLog.Format(L"[AcqHAD]: SOCKET ERROR");
		UniTrace(strLog);
		WriteHADLog(res);
		//pHAD->m_bEthernet = FALSE;
		pHAD->m_nStatus = _DET_CONNECTED_ONLY_;
		if (pArg != NULL)
		{
			delete pArg;
		}
		return 0;
	}

	if (g_bStopAcq == TRUE)
	{
		strLog.Format(L"[AcqHAD]: STOP ACQUISITION CALLED");
		UniTrace(strLog);

		pHAD->m_nStatus = _DET_CONNECTED_ONLY_;

		if (pArg != NULL)
		{
			delete pArg;
		}
		return 1;
	}
	if (res != DLIB_OK)
	{
		WriteHADLog(res);
	}
	if (pArg != NULL)
	{
		delete pArg;
	}
	return 1;
}

BOOL CDHAD::Initialize()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetHADMan()->m_bInitialized == FALSE)
	{
		pBox->GetHADMan()->Initialize(this);
	}
	else
	{
		pBox->GetHADMan()->SetDetector(this);
	}
	return TRUE;
}

BOOL CDHAD::StopAcquisition()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetHADMan()->StopAcquisition() == TRUE)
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
BOOL CDHAD::Finalize()
{
	return TRUE;
}
BOOL CDHAD::GetDetectorInfo()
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
		


		CDHAD* pHAD = pBox->GetHADMan()->GetCurDetector();
		if (pHAD != NULL)
		{
			strLog.Format(L"[GetDetectorInfo] Alias : %s, CurDetector : %s.\n", m_strAlias, pHAD->m_strAlias);
			UniTrace(strLog);
			//if (pHAD->m_strAlias == m_strAlias)
			//{
			//	if (IsConnected() == TRUE)
			//	{
			//		strLog.Format(L"[GetDetectorInfo] Alias : %s is Connected.\n", m_strAlias);
			//		UniTrace(strLog);
			//		m_bEthernet = TRUE;
			//	}
			//	else
			//	{
			//		strLog.Format(L"[GetDetectorInfo] Alias : %s is Disconnected.\n", m_strAlias);
			//		UniTrace(strLog);
			//		m_bEthernet = FALSE;
			//	}
			//}
		}
		
	}
	catch (...)
	{
		//LeaveCriticalSection(&m_Crit);
		return FALSE;
	}

	return TRUE;
}
BOOL CDHAD::IsConnected()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (pBox->GetHADMan()->IsConnected() == TRUE)
	{
		return TRUE;
	}
	else
	{
		return FALSE;
	}

	return TRUE;
}
BOOL CDHAD::IsDXDWaitingImage()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	return TRUE;
}
BOOL CDHAD::Reconnect()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	return TRUE;
}
BOOL CDHAD::ResetDXD()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	return TRUE;
}
BOOL CDHAD::GetSystemInfo()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();
	
	pCipher->m_strSerial1 = L"NOTHING";
	pCipher->m_strSerial2 = L"NOTHING";
	pCipher->m_strSerial3 = L"NOTHING";
	strLog.Format(L"[GetSystemInfo] enter Get SystemInfo\n");
	UniTrace(strLog);

	return TRUE;
}

// Interface
int CDHAD::GetBatteryCharge()
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nReturn = 0;
	return nReturn;
}
int CDHAD::GetWifiSignal()
{
	int nReturn = 0;
	return nReturn;
}
BOOL CDHAD::UseBattery()
{
	return TRUE;
}
BOOL CDHAD::UseWifi()
{
	return TRUE;
}
BOOL CDHAD::UseEthernet()
{
	return TRUE;
}

BOOL CDHAD::WakeUpDetector()
{
	return TRUE;
}

BOOL CDHAD::LoadSavedImageList()
{
	return TRUE;
}
BOOL CDHAD::GetSavedImage(CString strFileName)
{
	return TRUE;
}
BOOL CDHAD::DeleteAllSavedImage()
{
	return TRUE;
}
int CDHAD::GetSavedImageNum()
{
	int nReturn;


	return nReturn;
}
CString CDHAD::GetSavedFileName(int nIndex)
{
	CString strReturn;

	return strReturn;
}

BOOL CDHAD::AcqProgressSet(int nPercent)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nAcqPercent = nPercent;
	return TRUE;
}

BOOL CDHAD::CalProgressSet(int nPercent)
{
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nCalPercent = nPercent;
	return TRUE;
}

BOOL CDHAD::AcqCompleted()
{
	m_nAcqPercent = 100;
	return TRUE;
}

BOOL CDHAD::GetCalibratedImage()
{
	CalibFlag |= AF_OfsCorrection;
	CalibFlag |= AF_GainCorrection;
	CalibFlag |= AF_BPCorrection;
	CalibFlag |= AF_SaturationMap;
	//Calibration
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	pBox->GetDlibInterface()->dPreprocessing(CalibFlag, aUserCBP_Preprocessing, this, &(m_CurrentParam->CalPar), FrameBuf);
	return TRUE;
}

void CDHAD::ChangeDetector(tXasParam *& pParam, int pIndex, CString pDlibIniPath)
{
	//현재 Detector 연결 종료
	int nReturn = 0;
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	pBox->GetDlibInterface()->dClose();

	//Detector List Change
	m_CurrentParam = (tXasParam *)pParam + pIndex;

	//현재 Detector List Change
	nReturn = pBox->GetDlibInterface()->dChangeDetector(pParam, pIndex, pDlibIniPath);
	if (nReturn == DLIB_OK)
	{
		strLog.Format(L"[ChangeDetector] Change to [%d] Detector OK\n", m_CurrentParam);
		UniTrace(strLog);
	}
	else
	{
		strLog.Format(L"[ChangeDetector] Change to [%d] Detector Fail\n", m_CurrentParam);
		UniTrace(strLog);
		WriteHADLog(nReturn);
	}
}


int CDHAD::Check_Extention(CString & cstr_temp)
{
	int Idx, Len;
	Idx = Len = 0;
	Len = cstr_temp.GetLength();
	if (Len == 0) {
		AfxMessageBox(_T("Please specify output filename"));
		return 0;
	}

	Idx = cstr_temp.Find(_T(".raw"));
	if (Idx == -1) {
		Idx = cstr_temp.ReverseFind(_T('.'));
		if (Idx == -1)
			cstr_temp += _T(".raw");
		else if (Idx == (Len - 1)) {
			cstr_temp += _T("raw");
		}
		else {
			cstr_temp += _T(".raw");
		}
	}
	else if (Idx != (Len - 4)) {
		Idx = cstr_temp.ReverseFind(_T('.'));
		if (Idx == (Len - 1)) {
			cstr_temp += _T("raw");
		}
		else
			cstr_temp += _T(".raw");
	}
	return 1;
}

DWORD CDHAD::StrIP_to_DWORD(TCHAR * StrIP)
{
	CString lStrIP, StrPart;
	DWORD dIP = 0;
	lStrIP.Format(_T("%s"), StrIP);

	for (int i = 0; i < 4; i++) {
		AfxExtractSubString(StrPart, lStrIP, i, _T('.'));
		dIP += _ttoi(StrPart) << (8 * (3 - i));
	}
	return dIP;
}

int CDHAD::DwordIP_to_TCHAR(DWORD dwordIP, TCHAR * StrIP, int ArrSize)
{
	CString Buf;
	BYTE IPfirst, IPsecond, IPthird, IPfourth;

	IPfirst = (BYTE)((dwordIP >> 24) & 0xff);
	IPsecond = (BYTE)((dwordIP >> 16) & 0xff);
	IPthird = (BYTE)((dwordIP >> 8) & 0xff);
	IPfourth = (BYTE)((dwordIP >> 0) & 0xff);

	return _stprintf_s(StrIP, ArrSize, _T("%d.%d.%d.%d"),
		IPfirst, IPsecond, IPthird, IPfourth);
}

int CDHAD::MakeDir(CString DirPath)
{
	CString csPrefix(_T("")), csToken(_T(""));
	int nStart = 0, nEnd;
	while ((nEnd = DirPath.Find(_T("\\"), nStart)) >= 0)
	{
		CString csToken = DirPath.Mid(nStart, nEnd - nStart);
		CreateDirectory(csPrefix + csToken, NULL);

		csPrefix += csToken;
		csPrefix += _T("\\");
		nStart = nEnd + 1;
	}
	csToken = DirPath.Mid(nStart);
	CreateDirectory(csPrefix + csToken, NULL);
	return 0;
}

int CDHAD::MakeFile(CString FilePath)
{
	CFileStatus fstat;
	CFile fp_ini;
	if (CFile::GetStatus(FilePath, fstat)) {
		return 0;
	}
	else {
		fp_ini.Open(FilePath, CFile::modeCreate | CFile::modeReadWrite);
		fp_ini.Close();
		return 1;
	}
}


void WriteHADLog(int nErr)
{
	if (nErr == DLIB_GetFromDll_Error)
	{
		UniTrace(L"[WriteHADLog]Date Read Error\n");
	}
	else if (nErr == DLIB_SetToDll_Error)
	{
		UniTrace(L"[WriteHADLog]Data Registration Error\n");
	}
	else if (nErr == DLIB_GetTime_Error)
	{
		UniTrace(L"[WriteHADLog]Get Time Error\n");
	}
	else if (nErr == DLIB_InvalidRange_Error)
	{
		UniTrace(L"[WriteHADLog]Invalid Range Error when crop\n");
	}
	else if (nErr == DLIB_Initialize_Error)
	{
		UniTrace(L"[WriteHADLog]Initializing Error\n");
	}
	else if (nErr == DLIB_NullPtr_Error)
	{
		UniTrace(L"[WriteHADLog]Acquired Image is Empty(NULL) \n");
	}
	else if (nErr == DLIB_CREATE_SOCKET_ERROR)
	{
		UniTrace(L"[WriteHADLog]Socket Creation Error\n");
	}
	else if (nErr == DLIB_CONNECT_SOCKET_ERROR)
	{
		UniTrace(L"[WriteHADLog]Socket Connection Error\n");
	}
	else if (nErr == DLIB_INVALID_SOCKET_ERROR)
	{
		UniTrace(L"[WriteHADLog]Invalid Socket Error\n");
	}
	else if (nErr == DLIB_RECV_TIMEOUT)
	{
		UniTrace(L"[WriteHADLog]Ack Transmission Error (5000ms) \n");
	}
	else if (nErr == DLIB_CANCEL)
	{
		UniTrace(L"[WriteHADLog]Image Acquisition is Canceled\n");
	}
	else
	{
		CString strLog;
		strLog.Format(L"[WriteHADLog] Error (%d)\n", nErr);
		UniTrace(strLog);
	}
}



CDHADManager::CDHADManager()
{
	m_BasePath = g_strHAD;
	m_AppIniPath = g_strHAD;
	m_AppIniPath += _T("HAD.ini");
	m_strCalPath = g_strHAD + L"Cal\\";
	//m_strINIPath = g_strHAD + L"INI\\";
	//m_strImagePath = g_strRawFileLoc;
	m_Image_path = g_strRawFileLoc;;
	m_nCntDet = 1;

	m_nDetNo = 0;
	m_lastSelected = 0;
	FrameBuf = NULL;
	m_pFrameBuffer = NULL;
	m_nAcqPercent = 0;
	m_nCalPercent = 0;

	m_pCurDet = NULL;
	m_bInitialized = FALSE;
	m_nParam = 0;
	m_Param = NULL;
	m_pMainFrm = NULL;
	//for (int i = 0; i < MAX_HAD_NO; i++) 
	//	m_Param[i] = NULL;
}
CDHADManager::~CDHADManager()
{

}

BOOL CDHADManager::SetDetector(CDetector* pDet)
{
	if (pDet != NULL)
	{
		m_pCurDet = (CDHAD*)pDet;

		int nIndex = pDet->m_nDetIndex;

		if (ChangeDetector(m_Param, nIndex, m_DlibIniPath) == TRUE)
		{
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}
	return FALSE;
}

CDHAD* CDHADManager::GetCurDetector()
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

BOOL CDHADManager::CreateParam()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLog;
	int nCount = m_vHAD.size();

	if (nCount > 0 && nCount <= MAX_HAD_NO)
	{

		m_Param = new tXasParam[nCount];
		memset(m_Param, 0, sizeof(tXasParam)*nCount);

		for (int i = 0; i < nCount; i++)
		{
			tXasParam* newitem = (m_Param + i);

			BuildParam(newitem, m_vHAD[i], i);

			newitem->FrameSource = 0;
			newitem->IsNewAdd = 1;

			strLog.Format(L"HAD Parameter [%s][Index:%d] created.\n", m_vHAD[i]->m_strAlias, i);
			UniTrace(strLog);
			
		}
		m_nCntDet = nCount;
		

		//int nReturn = pBox->GetDlibInterface()->dAppInitialize(m_Param, RD, m_nCntDet, m_lastSelected, m_AppIniPath);
		//if (nReturn == DLIB_OK)
		//{
		//	strLog.Format(L"[HAD Initialization] dAppInitialize OK\n");
		//	UniTrace(strLog);
		//}
		//else
		//{
		//	strLog.Format(L"[HAD Initialization] dAppInitialize FAIL\n");
		//	UniTrace(strLog);
		//	WriteHADLog(nReturn);
		//	return FALSE;
		//}

		//nReturn = pBox->GetDlibInterface()->dAppIniSvLd(m_Param, 0x10, m_nCntDet, m_BasePath);
		//if (nReturn == DLIB_OK)
		//{
		//	strLog.Format(L"[HAD Initialization] dAppIniSvLd OK\n");
		//	UniTrace(strLog);
		//}
		//else
		//{
		//	strLog.Format(L"[HAD Initialization] dAppIniSvLd FAIL\n");
		//	UniTrace(strLog);
		//	WriteHADLog(nReturn);
		//	return FALSE;
		//}


		//pBox->GetDlibInterface()->dEditIniFile(m_Param, 1, nCount, m_lastSelected, m_AppIniPath, m_DlibIniPath, g_strHAD);
		return TRUE;
	}
	return FALSE;
}

//void CEditDetList::OnBnClickedBtnAddnew()
//{
//	//TempBuf에 공간 할당,복사
//	tXasParam* TempBuf = new tXasParam[m_nParam];
//	memcpy_s(TempBuf, sizeof(tXasParam)*m_nParam, m_ldParam, sizeof(tXasParam)*m_nParam);
//
//	//m_ldParam 공간에 +1 해서 새로 공간 할당
//	if (m_ldParam)
//		DELETE_ARR_S(m_ldParam);
//	m_ldParam = new tXasParam[++m_nParam];
//	memset(m_ldParam, 0, sizeof(tXasParam)*m_nParam);
//
//	//m_ldParam에 기존 Param 옮기기
//	memcpy_s(m_ldParam, sizeof(tXasParam)*(m_nParam - 1),
//		TempBuf, sizeof(tXasParam)*(m_nParam - 1));
//	//TempBuf 삭제
//	delete[] TempBuf;
//
//	//새로 할당된 공간 = newitem
//	tXasParam* newitem = (m_ldParam + m_nParam - 1);
//	//새로운 Param Init
//	GetRefDlgParam(newitem, 0, m_nParam - 1);
//
//
//}




int CDHADManager::BuildParam(tXasParam * param, CDHAD* pHAD, int Count)
{
	swprintf_s(param->Alias, L"Alias");

	CString path, cwd, seed;
	wchar_t l_strBuf[WCHAR_MAX_LENGTH];
	GetModuleFileName(AfxGetInstanceHandle(), l_strBuf, WCHAR_MAX_LENGTH);
	//cwd = l_strBuf;
	//int t = cwd.ReverseFind(_T('\\'));
	//cwd.Delete(t, cwd.GetLength() - t);

	path.Format(L".\\Dlib_%d.ini", Count);
	swprintf_s(param->DLibINI, L"%s", (LPCTSTR)path);

	path.Format(L"%sCal_%d\\", g_strRawFileLoc, Count);
	swprintf_s(param->PathCal, L"%s", (LPCTSTR)path);

	CreateDirectory(path, NULL);

	path.Format(L"%sImg_%d\\", g_strRawFileLoc, Count);
	swprintf_s(param->PathImg, L"%s", (LPCTSTR)path);

	CreateDirectory(path, NULL);

	swprintf_s(param->IP_Addr,
		WCHAR_MAX_LENGTH,
		pHAD->m_strEthernetIPAddress);

	param->TrgMode = 0;
	param->CalAlgorithm = 0;
	param->WndTime = 500;
	param->ExpDelay = 100;
	param->PreDelay = 0;
	param->PostDelay = 0;
	param->RdyDelay = 100;

	param->CalPar.Tolerence = 350;
	param->CalPar.DarkMaxLSB = 200;
	param->CalPar.OfsSatuationTH = 13000;
	param->CalPar.bNegPxCompensation = 1;

	param->CalPar.rUseDark = 1;
	param->CalPar.rUseBright = 1;
	param->CalPar.rBrightHiPerc = 0.15;
	param->CalPar.rBrightLoPerc = 0.15;
	param->CalPar.rDarkHiPerc = 0.3;
	param->CalPar.rDarkLoPerc = 0.3;
	param->CalPar.rNumADC = 12;
	param->CalPar.rRadius = 30;

	param->OfsCorection = 1;
	param->GainCorrection = 1;
	param->BPCorrection = 1;
	param->SaturationMap = 0;
	param->Crop = 0;

	swprintf_s(param->Acq_ExPath_FrameSrc, L"%s", (LPCTSTR)path);
	swprintf_s(param->Alias, pHAD->m_strAlias);

	param->AverageDark = 0;
	param->TotalDark = 10;
	param->SkipDark = 3;

	param->ImgDim.rFrameWidth = 3072;
	param->ImgDim.rFrameHeight = 3072;
	param->ImgDim.rImgCutLeft = 0;
	param->ImgDim.rImgCutRight = 0;
	param->ImgDim.rImgCutTop = 0;
	param->ImgDim.rImgCutBottom = 0;

	return 0;
}

BOOL CDHADManager::Initialize(CDHAD* pDet)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLog;
	int nReturn = 0;
	if (m_bInitialized == FALSE)
	{
		//App Ini File Creation based on
		m_BasePath = g_strHAD;
		m_AppIniPath = g_strHAD;
		m_AppIniPath += _T("HAD.ini");
		m_strCalPath = g_strHAD + L"Cal\\";
		m_Image_path = g_strRawFileLoc;;
		m_DlibIniPath = g_strHAD + L"Ini";

		CreateDirectory(g_strHAD.GetBuffer(0), NULL);
		CreateDirectory(m_DlibIniPath.GetBuffer(0), NULL);

		//if (CreateParam() == TRUE)
		{
			//App Ini 파일 로드 및 초기화

			nReturn = pBox->GetDlibInterface()->dAppInitialize(m_Param, RD, m_nCntDet, m_lastSelected, m_AppIniPath);
			if (nReturn == DLIB_OK)
			{
				strLog.Format(L"[HAD Initialization] dAppInitialize OK\n");
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"[HAD Initialization] dAppInitialize FAIL\n");
				UniTrace(strLog);
				WriteHADLog(nReturn);
				return FALSE;
			}
			nReturn = pBox->GetDlibInterface()->dAppIniSvLd(m_Param, RD, m_nCntDet, m_BasePath);
			if (nReturn == DLIB_OK)
			{
				strLog.Format(L"[HAD Initialization] dAppIniSvLd OK\n");
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"[HAD Initialization] dAppIniSvLd FAIL\n");
				UniTrace(strLog);
				WriteHADLog(nReturn);
				return FALSE;
			}

			m_DlibIniPath.Format(_T("%sIni"), m_BasePath);
			MakeDir(m_DlibIniPath);

			for (int i = 0; i < m_nCntDet; i++)
			{
				tXasParam* pXas = (m_Param + i);

				MakeDir(pXas->PathCal);
				MakeDir(pXas->PathImg);
				MakeDir(pXas->Acq_ExPath_FrameSrc);
			}

			//Dlib Ini 파일 로드 및 초기화
			nReturn = pBox->GetDlibInterface()->dDetInitialize(m_DlibIniPath, m_Param, m_nCntDet);// Dlib ini Path, Xas Param Structure, Number of registered Detector
			if (nReturn == DLIB_OK)
			{
				strLog.Format(L"[HAD Initialization] dDetInitialize OK (Ini Path: %s, Registered Det Count : %d)\n", m_DlibIniPath, m_nCntDet);
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"[HAD Initialization] dDetInitialize FAIL\n");
				UniTrace(strLog);
				WriteHADLog(nReturn);
				return FALSE;
			}
			//마지막으로 선택된 디텍터 설정 로드, Set Current Param
			ChangeDetector(m_Param, m_lastSelected, m_DlibIniPath);

			//DLL 메시지 콜백 함수 등록
			pBox->GetDlibInterface()->dSetMsgCallBackFunc(aUserCBP_DlibMessage, this);

			int nSize = m_vHAD.size();
			for (int i = 0; i < nSize; i++)
			{
				CDHAD* pHAD = m_vHAD[i];
				pHAD->m_bInitialized = TRUE;
				strLog.Format(L"[HAD Initialization] %s is Initialized(%d), Pointer[%lld].\n", pHAD->m_strAlias, pHAD->m_bInitialized, pHAD);
				UniTrace(strLog);
			}

			m_pCurDet = (CDHAD*)pDet;

			m_bInitialized = TRUE;

			strLog.Format(L"[HAD Initialization] Successful to initialize.\n");
			UniTrace(strLog);
		}
		//else
		//{
		//	strLog.Format(L"[HAD Initialization] Fail to initialize.\n");
		//	UniTrace(strLog);
		//	return FALSE;
		//}
	}

}


BOOL CDHADManager::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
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

	HANDLE hThread = (HANDLE)_beginthreadex(NULL, 0, AcqHAD, (void*)pArg, 0, &dwThreadID);
	if (hThread != NULL) {
		CloseHandle(hThread);
	}
	return TRUE;
}

BOOL CDHADManager::StopAcquisition()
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

BOOL CDHADManager::IsConnected()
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


BOOL CDHADManager::AcqProgressSet(int nPercent)
{
	m_nAcqPercent = nPercent;
	return TRUE;
}

BOOL CDHADManager::CalProgressSet(int nPercent)
{
	m_nCalPercent = nPercent;
	return TRUE;
}

BOOL CDHADManager::AcqCompleted()
{
	m_nAcqPercent = 100;
	return TRUE;
}

BOOL CDHADManager::GetCalibratedImage()
{
	CalibFlag |= AF_OfsCorrection;
	CalibFlag |= AF_GainCorrection;
	CalibFlag |= AF_BPCorrection;
	CalibFlag |= AF_SaturationMap;
	//Calibration
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	CString strLog;
	
	strLog.Format(L"[CBP_Acquisition] GetCalibratedImage 3 \n");
	UniTrace(strLog);

	if(FrameBuf == NULL)
	{
		strLog.Format(L"[CBP_Acquisition] GetCalibratedImage 3-1, FrameBuf is null \n");
		UniTrace(strLog);
	}

	pBox->GetDlibInterface()->dPreprocessing(CalibFlag, aUserCBP_Preprocessing, this, &(m_CurrentParam->CalPar), FrameBuf);

	return TRUE;
}

BOOL CDHADManager::ChangeDetector(tXasParam *& pParam, int pIndex, CString pDlibIniPath)
{
	//현재 Detector 연결 종료
	int nReturn = 0;
	CString strLog;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	//pBox->GetDlibInterface()->dClose();

	//Detector List Change
	m_CurrentParam = (tXasParam *)pParam + pIndex;

	//현재 Detector List Change
	nReturn = pBox->GetDlibInterface()->dChangeDetector(pParam, pIndex, pDlibIniPath);
	if (nReturn == DLIB_OK)
	{
		strLog.Format(L"[ChangeDetector] Change to %s (Index:%d) Detector OK\n", m_CurrentParam->Alias, pIndex);
		UniTrace(strLog);
		return TRUE;
	}
	else
	{
		strLog.Format(L"[ChangeDetector] Change to %s (Index:%d) Detector Fail\n", m_CurrentParam->Alias);
		UniTrace(strLog);
		WriteHADLog(nReturn);
		return FALSE;
	}
}


int CDHADManager::Check_Extention(CString & cstr_temp)
{
	int Idx, Len;
	Idx = Len = 0;
	Len = cstr_temp.GetLength();
	if (Len == 0) {
		AfxMessageBox(_T("Please specify output filename"));
		return 0;
	}

	Idx = cstr_temp.Find(_T(".raw"));
	if (Idx == -1) {
		Idx = cstr_temp.ReverseFind(_T('.'));
		if (Idx == -1)
			cstr_temp += _T(".raw");
		else if (Idx == (Len - 1)) {
			cstr_temp += _T("raw");
		}
		else {
			cstr_temp += _T(".raw");
		}
	}
	else if (Idx != (Len - 4)) {
		Idx = cstr_temp.ReverseFind(_T('.'));
		if (Idx == (Len - 1)) {
			cstr_temp += _T("raw");
		}
		else
			cstr_temp += _T(".raw");
	}
	return 1;
}
CString CDHADManager::GetCalibPathByMode()
{
	CString Res, strLog;
	Res = m_CurrentParam->PathCal;
	if (Res.Right(2) != _T("\\"))
	{
		Res += _T("\\");
	}
	//if (m_CurrentParam->TrgMode == LineTrg)
	//	Res.Format(_T("%sCalType-LineTrg\\"), Res);
	//else if (m_CurrentParam->TrgMode == AED)
		Res.Format(_T("%sCalType-AED\\"), Res);

	strLog.Format(L"[GetCalibPathByMode] %s\n", Res);

	UniTrace(strLog);

	if (GetFileAttributes(Res) == -1)
	{
		MakeDir(Res);
	}

	return CString(Res);
}
DWORD CDHADManager::StrIP_to_DWORD(TCHAR * StrIP)
{
	CString lStrIP, StrPart;
	DWORD dIP = 0;
	lStrIP.Format(_T("%s"), StrIP);

	for (int i = 0; i < 4; i++) {
		AfxExtractSubString(StrPart, lStrIP, i, _T('.'));
		dIP += _ttoi(StrPart) << (8 * (3 - i));
	}
	return dIP;
}

int CDHADManager::DwordIP_to_TCHAR(DWORD dwordIP, TCHAR * StrIP, int ArrSize)
{
	CString Buf;
	BYTE IPfirst, IPsecond, IPthird, IPfourth;

	IPfirst = (BYTE)((dwordIP >> 24) & 0xff);
	IPsecond = (BYTE)((dwordIP >> 16) & 0xff);
	IPthird = (BYTE)((dwordIP >> 8) & 0xff);
	IPfourth = (BYTE)((dwordIP >> 0) & 0xff);

	return _stprintf_s(StrIP, ArrSize, _T("%d.%d.%d.%d"),
		IPfirst, IPsecond, IPthird, IPfourth);
}

int CDHADManager::MakeDir(CString DirPath)
{
	CString csPrefix(_T("")), csToken(_T(""));
	int nStart = 0, nEnd;
	while ((nEnd = DirPath.Find(_T("\\"), nStart)) >= 0)
	{
		CString csToken = DirPath.Mid(nStart, nEnd - nStart);
		CreateDirectory(csPrefix + csToken, NULL);

		csPrefix += csToken;
		csPrefix += _T("\\");
		nStart = nEnd + 1;
	}
	csToken = DirPath.Mid(nStart);
	CreateDirectory(csPrefix + csToken, NULL);
	return 0;
}

int CDHADManager::MakeFile(CString FilePath)
{
	CFileStatus fstat;
	CFile fp_ini;
	if (CFile::GetStatus(FilePath, fstat)) {
		return 0;
	}
	else {
		fp_ini.Open(FilePath, CFile::modeCreate | CFile::modeReadWrite);
		fp_ini.Close();
		return 1;
	}
}

BOOL CDHADManager::AddHAD(CDHAD* pHAD)
{
	if (pHAD != NULL)
	{
		m_vHAD.push_back(pHAD);
		return TRUE;
	}
	return FALSE;
}

CDHAD* CDHADManager::GetDetector(int nIndex)
{
	int nCount = m_vHAD.size();
	if (nIndex < nCount && nIndex >= 0)
	{
		return m_vHAD[nIndex];
	}
	return NULL;
}

CDHAD* CDHADManager::GetDetector(CString strAlias)
{
	int nCount = m_vHAD.size();
	for(int i=0; i < nCount; i++)
	{
		if (strAlias == m_vHAD[i]->m_strAlias)
		{
			return m_vHAD[i];
		}
	}
	return NULL;
}