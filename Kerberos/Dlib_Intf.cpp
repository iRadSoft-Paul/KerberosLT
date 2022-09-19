#include "stdafx.h"
#include "Dlib_Intf.h"
#if !defined(DLIB_IMPLICIT_LINKING) && !defined(DLIB_EXPORT)
static void iErrorMsg(const TCHAR *AMsg, int AErrCode)
{
	TCHAR qMsg[256], qErrDescr[180];
	_tcscpy_s(qMsg, AMsg);
	if (AErrCode) {
		_tcscat_s(qMsg, _T("\n"));
		if (FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, NULL, AErrCode, 0,
			qErrDescr, sizeof(qErrDescr) - 1, NULL) <= 0)
			_stprintf_s(qErrDescr, _T("#%d"), AErrCode);
		_tcscat_s(qMsg, qErrDescr);
	}; // if AErrCode
	MessageBox(NULL, qMsg, _T("DLib(Detector Library) load error"), MB_OK | MB_ICONSTOP);
}

static BOOL iGetPA(HINSTANCE AHDll, const TCHAR *AFuncName, FARPROC *AFuncRef)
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
	_tcscpy_s(qErrMsg, _T("Can't find exported function \""));
	_tcscat_s(qErrMsg, AFuncName); _tcscat_s(qErrMsg, _T("\""));
	iErrorMsg(qErrMsg, 0);
	return FALSE;
}

BOOL DLib_MapDLL(const TCHAR *ADllFName, tDlib_InterfaceRec *AIntfRec)
{
	memset(AIntfRec, 0, sizeof(tDlib_InterfaceRec));
	TCHAR  qDllFName[256];
	_tcscpy_s(qDllFName, ADllFName);
	AIntfRec->rHDLL = LoadLibrary(qDllFName);
	if (!AIntfRec->rHDLL) {
		iErrorMsg(qDllFName, GetLastError());
		return FALSE;
	};
	BOOL   qOk = FALSE;
	// map imported functions
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetIPAddr"), (FARPROC*)&AIntfRec->dGetIPAddr))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dSetIPAddr"), (FARPROC*)&AIntfRec->dSetIPAddr))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dSetCalibDir"), (FARPROC*)&AIntfRec->dSetCalibDir))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetCalibDir"), (FARPROC*)&AIntfRec->dGetCalibDir))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetDetType"), (FARPROC*)&AIntfRec->dGetDetType))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dSetDetType"), (FARPROC*)&AIntfRec->dSetDetType))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetModelList"), (FARPROC*)&AIntfRec->dGetModelList))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dWriteDateTime"), (FARPROC*)&AIntfRec->dWriteDateTime))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dCropFrame"), (FARPROC*)&AIntfRec->dCropFrame))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dSetMsgCallBackFunc"), (FARPROC*)&AIntfRec->dSetMsgCallBackFunc))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dCheckCalibrationSet"), (FARPROC*)&AIntfRec->dCheckCalibrationSet))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dAppInitialize"), (FARPROC*)&AIntfRec->dAppInitialize))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dAppIniSvLd"), (FARPROC*)&AIntfRec->dAppIniSvLd))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dDetInitialize"), (FARPROC*)&AIntfRec->dDetInitialize))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dDetIniSvLd"), (FARPROC*)&AIntfRec->dDetIniSvLd))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dClose"), (FARPROC*)&AIntfRec->dClose))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dAbort"), (FARPROC*)&AIntfRec->dAbort))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dSendReadyIn"), (FARPROC*)&AIntfRec->dSendReadyIn))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dPreprocessing"), (FARPROC*)&AIntfRec->dPreprocessing))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dModeChange"), (FARPROC*)&AIntfRec->dModeChange))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetPingStatus"), (FARPROC*)&AIntfRec->dGetPingStatus))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetDark"), (FARPROC*)&AIntfRec->dGetDark))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetImage"), (FARPROC*)&AIntfRec->dGetImage))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dEditIniFile"), (FARPROC*)&AIntfRec->dEditIniFile))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dChangeDetector"), (FARPROC*)&AIntfRec->dChangeDetector))
		goto labLeave;
	if (!iGetPA(AIntfRec->rHDLL, _T("dGetInfo"), (FARPROC*)&AIntfRec->dGetInfo))
		goto labLeave;
	// success
	qOk = TRUE;
	// leave
labLeave:
	if (!qOk)
		DLib_ReleaseDLL(AIntfRec);
	return qOk;
}

void DLib_ReleaseDLL(tDlib_InterfaceRec *AIntfRec)
{
	if (AIntfRec->rHDLL) {
		FreeLibrary(AIntfRec->rHDLL);
		AIntfRec->rHDLL = NULL;
	};
}
#endif