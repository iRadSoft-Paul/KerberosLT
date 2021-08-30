#include "stdafx.h"
#include "DRYDXD.h"


CDRYDXD::CDRYDXD()
{
}


CDRYDXD::~CDRYDXD()
{
}
int CDRYDXD::GetCurStatus()
{
	return TRUE;
}

BOOL CDRYDXD::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
{
	return TRUE;
}
//virtual BOOL RunAcquisition();

BOOL CDRYDXD::Initialize()
{
	return FALSE;
	return TRUE;
}
BOOL CDRYDXD::StopAcquisition()
{
	return TRUE;
}
BOOL CDRYDXD::Finalize()
{
	return TRUE;
}
BOOL CDRYDXD::GetDetectorInfo()
{
	return TRUE;
}
BOOL CDRYDXD::IsConnected()
{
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
	return TRUE;
}

// Interface
int CDRYDXD::GetBatteryCharge()
{
	return 3;
}
int CDRYDXD::GetWifiSignal()
{
	return 3;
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