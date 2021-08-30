#include "stdafx.h"
#include "Detector.h"
#include "MainFrm.h"


CDetector::CDetector()
{
	m_strSamplesPerPixel = L"";
	m_strRow = L"2664";
	m_strCol = L"2156";
	m_strBitsAllocated = L"16";
	m_strBitsStored = L"16";
	m_strHighBit = L"15";
	m_strWindowCenter = L"2048";
	m_strWindowWidth = L"4096";
	m_strPixelSpacingX = L"0.14", m_strPixelSpacingY = L"0.14";
	m_pBufAcquired = NULL;
	m_pBufAcquiring = NULL;
	m_bUse = FALSE;
	m_nStatus = 0;
	m_bRestart = FALSE;

	m_nBatteryCharge = 100;
	m_bBatteryUse = FALSE;

	m_nWifiSignal = 100;
	m_bUseWifi = FALSE;

	m_bEthernet = TRUE;
	m_bInitialized = FALSE;
	m_nBatteryPercent = 0;
	m_nDetType = -1;
	m_nDetIndex = 0;
}


CDetector::~CDetector()
{
	Clear();
}

BOOL CDetector::Clear()
{
	m_strCompany.Empty(); 
	m_strDetectorType.Empty();   // FIXED, MOBILE
	m_strDetectorID.Empty();		//	ID
	m_strDetectorMode.Empty();				// ?
	m_strDateOfLastCalibration.Empty();	// Date
	m_strTimeOfLastCalibration.Empty();	// Time
	m_strExposuresOnDetectorSinceLastCalibration.Empty();  // Num
	m_strExposuresOnDetectorSinceManufactured.Empty();	// Num
	m_strDetectorManufacturerName.Empty();
	m_strDetectorManufacturerModelName.Empty();

	m_strSamplesPerPixel.Empty();;
	m_strRow.Empty(); // Height
	m_strCol.Empty();  //  Width
	m_strBitsAllocated.Empty();
	m_strBitsStored.Empty();
	m_strHighBit.Empty();
	m_strWindowCenter.Empty();
	m_strWindowWidth.Empty();
	m_strPixelSpacingX.Empty();
	m_strPixelSpacingY.Empty();

	m_strFilePath.Empty();

	if (m_pBufAcquired != NULL)
	{
		delete [] m_pBufAcquired;
		m_pBufAcquired = NULL;
	}

	if (m_pBufAcquiring != NULL)
	{
		delete[] m_pBufAcquiring;
		m_pBufAcquiring = NULL;
	}

	return TRUE;
}

void CDetector::SetGeneralInfo(
	CString strCompany,
	CString strDetectorType,   // FIXED, MOBILE
	CString strDetectorID,		//	ID
	CString strDetectorMode,				// ?
	CString strDateOfLastCalibration,	// Date
	CString strTimeOfLastCalibration,	// Time
	CString strExposuresOnDetectorSinceLastCalibration,  // Num
	CString strExposuresOnDetectorSinceManufactured,	// Num
	CString strDetectorManufacturerName,
	CString strDetectorManufacturerModelName)
{
	m_strCompany = strCompany;
	m_strDetectorType = strDetectorType;   // FIXED, MOBILE
	m_strDetectorID = strDetectorID;		//	ID
	m_strDetectorMode = strDetectorMode;				// ?
	m_strDateOfLastCalibration = strDateOfLastCalibration;	// Date
	m_strTimeOfLastCalibration = strTimeOfLastCalibration;	// Time
	m_strExposuresOnDetectorSinceLastCalibration = strExposuresOnDetectorSinceLastCalibration;  // Num
	m_strExposuresOnDetectorSinceManufactured = strExposuresOnDetectorSinceManufactured;	// Num
	m_strDetectorManufacturerName = strDetectorManufacturerName;
	m_strDetectorManufacturerModelName = strDetectorManufacturerModelName;
}

void CDetector::SetImageInfo(
	CString strSamplesPerPixel,
	CString strRow, // Height
	CString strCol,  //  Width
	CString strBitsAllocated,
	CString strBitsStored,
	CString strHighBit,
	CString strWindowCenter,
	CString strWindowWidth,
	CString strPixelSpacingX,
	CString strPixelSpacingY)
{
	m_strSamplesPerPixel = strSamplesPerPixel;
	m_strRow = strRow; // Height
	m_strCol = strCol;  //  Width
	m_strBitsAllocated = strBitsAllocated;
	m_strBitsStored = strBitsStored;
	m_strHighBit = strHighBit;
	m_strWindowCenter = strWindowCenter;
	m_strWindowWidth = strWindowWidth;
	m_strPixelSpacingX = strPixelSpacingX;
	m_strPixelSpacingY = strPixelSpacingY;
}

BOOL CDetector::SwapBuf()
{
	BYTE* byteSwap = NULL;
	if (m_pBufAcquired != NULL && m_pBufAcquiring != NULL)
	{
		byteSwap = m_pBufAcquired;
		m_pBufAcquired = m_pBufAcquiring;
		m_pBufAcquiring = byteSwap;
		return TRUE;
	}
	return FALSE;
}

BOOL CDetector::CreateBuf()
{
	int nWidth = 0, nHeight = 0, nBitsAllocated = 0;
	nWidth = _tstoi(m_strCol);
	nHeight = _tstoi(m_strRow);
	nBitsAllocated = _tstoi(m_strBitsAllocated) / 8; // 8 bits same as 1 BYTE;
	try
	{
		if (m_pBufAcquired == NULL && m_pBufAcquiring == NULL)
		{
			int nLength = nWidth * nHeight * nBitsAllocated;
			if (nLength > 0 && nLength < 200000000)
			{
				m_pBufAcquired = new BYTE[nLength];
				m_pBufAcquiring = new BYTE[nLength];
				return TRUE;
			}
		}
	}
	catch (...)
	{
		return FALSE;
	}
	return FALSE;
}

BOOL CDetector::RunAcquisition(CMainFrame* pMainFrm, CDetector* pDet)
{
	return TRUE;
}

BOOL CDetector::StopAcquisition()
{
	return TRUE;
}

BOOL CDetector::Initialize()
{
	return TRUE;
}

BOOL CDetector::Finalize()
{
	return TRUE;
}

BOOL CDetector::GetDetectorInfo()
{
	return TRUE;
}

BOOL CDetector::GetSystemInfo()
{
	return TRUE;
}

int CDetector::GetCurStatus()
{
	int nStatus = -1;

	return nStatus;
}
BOOL CDetector::IsConnected()
{
	return TRUE;
}
int CDetector::GetManufacturerIndex()
{
	if (!m_strDetectorManufacturerName.IsEmpty())
	{
		if (m_strDetectorManufacturerName == L"LGE")
		{
			return 0;
		}

	}
	return -1;
}

BOOL CDetector::IsDXDWaitingImage()
{
	return TRUE;
}

BOOL CDetector::Reconnect()
{
	return TRUE;
}
BOOL CDetector::ResetDXD()
{
	return TRUE;
}

int CDetector::GetBatteryCharge()
{
	return 0;
}
int CDetector::GetWifiSignal()
{
	return 0;
}
BOOL CDetector::UseBattery()
{
	return TRUE;
}
BOOL CDetector::UseWifi()
{
	return TRUE;
}
BOOL CDetector::UseEthernet()
{
	return TRUE;
}
BOOL CDetector::WakeUpDetector()
{
	return FALSE;
}

BOOL CDetector::LoadSavedImageList()
{
	return TRUE;
}
BOOL CDetector::GetSavedImage(CString strFileName)
{
	return TRUE;
}
BOOL CDetector::DeleteAllSavedImage()
{
	return TRUE;
}
int CDetector::GetSavedImageNum()
{
	int nNum = 0;
	nNum = m_vSavedImageList.size();

	return nNum;
}
CString CDetector::GetSavedFileName(int nIndex)
{
	CString strReturn;
	if (nIndex >= 0 && m_vSavedImageList.size() > nIndex)
	{
		strReturn = m_vSavedImageList[nIndex];
	}
	return strReturn;
}
