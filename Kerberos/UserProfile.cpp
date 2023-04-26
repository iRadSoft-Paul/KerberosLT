#include "stdafx.h"
#include "UserProfile.h"
#include "UTF8Conv.h"
#include "Kerberos.h"
#include "UniDataBox.h"
#include "DetectorManager.h"
#include "DLGDXD.h"
#include "IEnhanceFilter.h"
#include "IGridFilter.h"
#include "DRYDXD.h"
#include "DHAD.h"
#include "DRYDXD.h"
#include "DFutuRayDXD.h"

CUserProfile::CUserProfile()
{
	m_bInclImageInfo = TRUE;
	m_rtWorklist = CRect(0, 0, 0, 0);
	m_rtViewer = CRect(0, 0, 0, 0);
	m_nDefaultImagePrint = 0; // 0 all, 1 slected
	m_bInExam = FALSE;
}


CUserProfile::~CUserProfile()
{
}

void CUserProfile::Clean()
{
	m_vPairSPC.clear();
	m_vPairPC.clear();
	m_vPairBP.clear();
	m_vPairSBP.clear();
	m_vPairPS.clear();

	m_vPairPCAdd.clear();
	m_vPairBPAdd.clear();
	m_vPairSBPAdd.clear();
	m_vPairPSAdd.clear();
}
CSystemProfile::CSystemProfile()
{

}
CSystemProfile::~CSystemProfile()
{

}
void CSystemProfile::Clean()
{

}
void CSystemProfile::Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLElement* eleSystemProfile = pDoc->NewElement("SYSTEM_PROFILE");
	pRoot->InsertFirstChild(eleSystemProfile);

	tinyxml2::XMLElement* element = pDoc->NewElement("LAST_LOGIN"); // 0 means left, 1 means right, only 2 monitor support.

	element->SetAttribute("LOGIN_ID", T2UTF8_EX(m_strLastLoginID));
	eleSystemProfile->InsertEndChild(element);

}

void CSystemProfile::Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * eleSystemProfile = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	eleSystemProfile = pRoot->FirstChildElement("SYSTEM_PROFILE");
	CString strTemp; 

	if (eleSystemProfile == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = eleSystemProfile->FirstChildElement("LAST_LOGIN");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("LOGIN_ID"));
		m_strLastLoginID = UTF82W_EX(strValue);
	}
}
CDetectorProfile::CDetectorProfile()
{

}
CDetectorProfile::~CDetectorProfile()
{

}
void CDetectorProfile::Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	

}
BOOL CDetectorProfile::LoadDetector(CDetector* pDet, tinyxml2::XMLElement * pElementModel)
{
	UTF8_CONVERSION_EX;

	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("USE"));
	strTemp = UTF82W_EX(strValue);
	pDet->m_bUse = _tstoi(strTemp);

	if (pDet->m_bUse == FALSE) return FALSE;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ALIAS"));
	pDet->m_strAlias = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODEL_NEME"));
	pDet->m_strDetectorManufacturerModelName = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("TYPE"));
	pDet->m_strDetectorType = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODE"));
	pDet->m_strDetectorMode = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_ENABLE"));
	pDet->m_strWifiEnable = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ETHERNET_IP"));
	pDet->m_strEthernetIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_IP"));
	pDet->m_strWifiIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_SSID"));
	pDet->m_strWifiSSID = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_PWD"));
	pDet->m_strWifiPassword = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("SAMPLE_PER_PIXEL"));
	pDet->m_strSamplesPerPixel = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ROW"));
	pDet->m_strRow = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("COL"));
	pDet->m_strCol = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_ALLOCATED"));
	pDet->m_strBitsAllocated = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_STORED"));
	pDet->m_strBitsStored = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_CENTER"));
	pDet->m_strWindowCenter = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_WIDTH"));
	pDet->m_strWindowWidth = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_X"));
	pDet->m_strPixelSpacingX = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_Y"));
	pDet->m_strPixelSpacingY = UTF82W_EX(strValue);

	return TRUE;
}
BOOL CDetectorProfile::LoadDetectorRay(CDetector* pDet, tinyxml2::XMLElement * pElementModel)
{
	UTF8_CONVERSION_EX;

	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("USE"));
	strTemp = UTF82W_EX(strValue);
	pDet->m_bUse = _tstoi(strTemp);

	if (pDet->m_bUse == FALSE) return FALSE;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ALIAS"));
	pDet->m_strAlias = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODEL_NEME"));
	pDet->m_strDetectorManufacturerModelName = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("DAVINCI_LOC"));
	pDet->m_strSDKLoc = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("TYPE"));
	pDet->m_strDetectorType = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODE"));
	pDet->m_strDetectorMode = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_ENABLE"));
	pDet->m_strWifiEnable = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ETHERNET_IP"));
	pDet->m_strEthernetIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_IP"));
	pDet->m_strWifiIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_SSID"));
	pDet->m_strWifiSSID = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_PWD"));
	pDet->m_strWifiPassword = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("SAMPLE_PER_PIXEL"));
	pDet->m_strSamplesPerPixel = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ROW"));
	pDet->m_strRow = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("COL"));
	pDet->m_strCol = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_ALLOCATED"));
	pDet->m_strBitsAllocated = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_STORED"));
	pDet->m_strBitsStored = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_CENTER"));
	pDet->m_strWindowCenter = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_WIDTH"));
	pDet->m_strWindowWidth = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_X"));
	pDet->m_strPixelSpacingX = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_Y"));
	pDet->m_strPixelSpacingY = UTF82W_EX(strValue);

	return TRUE;
}
BOOL CDetectorProfile::LoadDetectorAll(CDetector* pDet, tinyxml2::XMLElement * pElementModel)
{
	UTF8_CONVERSION_EX;

	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("USE"));
	strTemp = UTF82W_EX(strValue);
	pDet->m_bUse = _tstoi(strTemp);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ALIAS"));
	pDet->m_strAlias = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODEL_NEME"));
	pDet->m_strDetectorManufacturerModelName = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("TYPE"));
	pDet->m_strDetectorType = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODE"));
	pDet->m_strDetectorMode = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_ENABLE"));
	pDet->m_strWifiEnable = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ETHERNET_IP"));
	pDet->m_strEthernetIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_IP"));
	pDet->m_strWifiIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_SSID"));
	pDet->m_strWifiSSID = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_PWD"));
	pDet->m_strWifiPassword = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("SAMPLE_PER_PIXEL"));
	pDet->m_strSamplesPerPixel = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ROW"));
	pDet->m_strRow = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("COL"));
	pDet->m_strCol = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_ALLOCATED"));
	pDet->m_strBitsAllocated = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_STORED"));
	pDet->m_strBitsStored = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_CENTER"));
	pDet->m_strWindowCenter = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_WIDTH"));
	pDet->m_strWindowWidth = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_X"));
	pDet->m_strPixelSpacingX = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_Y"));
	pDet->m_strPixelSpacingY = UTF82W_EX(strValue);

	return TRUE;
}
BOOL CDetectorProfile::LoadDetectorAllRay(CDetector* pDet, tinyxml2::XMLElement * pElementModel)
{
	UTF8_CONVERSION_EX;

	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp;

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("USE"));
	strTemp = UTF82W_EX(strValue);
	pDet->m_bUse = _tstoi(strTemp);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ALIAS"));
	pDet->m_strAlias = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODEL_NEME"));
	pDet->m_strDetectorManufacturerModelName = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("DAVINCI_LOC"));
	pDet->m_strSDKLoc = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("TYPE"));
	pDet->m_strDetectorType = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("MODE"));
	pDet->m_strDetectorMode = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_ENABLE"));
	pDet->m_strWifiEnable = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ETHERNET_IP"));
	pDet->m_strEthernetIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_IP"));
	pDet->m_strWifiIPAddress = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_SSID"));
	pDet->m_strWifiSSID = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WIFI_PWD"));
	pDet->m_strWifiPassword = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("SAMPLE_PER_PIXEL"));
	pDet->m_strSamplesPerPixel = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("ROW"));
	pDet->m_strRow = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("COL"));
	pDet->m_strCol = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_ALLOCATED"));
	pDet->m_strBitsAllocated = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("BITS_STORED"));
	pDet->m_strBitsStored = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_CENTER"));
	pDet->m_strWindowCenter = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("WINDOW_WIDTH"));
	pDet->m_strWindowWidth = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_X"));
	pDet->m_strPixelSpacingX = UTF82W_EX(strValue);

	ZeroMemory(strValue, sizeof(strValue));
	strcpy(strValue, pElementModel->Attribute("PIXEL_SPACING_Y"));
	pDet->m_strPixelSpacingY = UTF82W_EX(strValue);

	return TRUE;
}
//BOOL CDetectorProfile::SaveDetectorAll(CDetector* pDet, tinyxml2::XMLElement * pElementModel)
BOOL CDetectorProfile::SaveDetectorAll(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot, CDetectorManager* pDetectorManager)
{

	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLElement* eleDetectorProfile = pDoc->NewElement("DETECTOR_PROFILE");
	pRoot->InsertFirstChild(eleDetectorProfile);

	CString strModelName, strTemp;
	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * eleDetProfile = NULL;
	tinyxml2::XMLElement * pElementCompany = NULL;
	tinyxml2::XMLElement * pElementModel = NULL;

	pElementCompany = pDoc->NewElement("LGE_DXD"); // 0 means left, 1 means right, only 2 monitor support.
	eleDetectorProfile->InsertEndChild(pElementCompany);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_1");
	CDLGDXD* pLGDXD = (CDLGDXD*)pDetectorManager->GetDetector(0);
	strTemp.Format(L"%d", pLGDXD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pLGDXD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pLGDXD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pLGDXD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pLGDXD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pLGDXD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pLGDXD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pLGDXD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pLGDXD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pLGDXD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pLGDXD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pLGDXD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pLGDXD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pLGDXD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pLGDXD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pLGDXD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pLGDXD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pLGDXD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pLGDXD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_2");
	pLGDXD = (CDLGDXD*)pDetectorManager->GetDetector(1);
	strTemp.Format(L"%d", pLGDXD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pLGDXD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pLGDXD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pLGDXD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pLGDXD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pLGDXD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pLGDXD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pLGDXD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pLGDXD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pLGDXD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pLGDXD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pLGDXD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pLGDXD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pLGDXD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pLGDXD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pLGDXD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pLGDXD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pLGDXD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pLGDXD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_3");
	pLGDXD = (CDLGDXD*)pDetectorManager->GetDetector(2);
	strTemp.Format(L"%d", pLGDXD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pLGDXD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pLGDXD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pLGDXD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pLGDXD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pLGDXD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pLGDXD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pLGDXD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pLGDXD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pLGDXD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pLGDXD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pLGDXD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pLGDXD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pLGDXD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pLGDXD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pLGDXD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pLGDXD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pLGDXD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pLGDXD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);


	pElementCompany = pDoc->NewElement("HAD");
	eleDetectorProfile->InsertEndChild(pElementCompany);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_1");
	CDHAD* pHAD = (CDHAD* )pDetectorManager->GetDetector(3);
	strTemp.Format(L"%d", pHAD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pHAD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pHAD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pHAD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pHAD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pHAD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pHAD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pHAD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pHAD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pHAD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pHAD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pHAD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pHAD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pHAD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pHAD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pHAD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pHAD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pHAD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pHAD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_2");
	pHAD = (CDHAD*)pDetectorManager->GetDetector(4);
	strTemp.Format(L"%d", pHAD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pHAD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pHAD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pHAD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pHAD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pHAD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pHAD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pHAD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pHAD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pHAD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pHAD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pHAD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pHAD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pHAD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pHAD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pHAD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pHAD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pHAD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pHAD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_3");
	pHAD = (CDHAD*)pDetectorManager->GetDetector(5);
	strTemp.Format(L"%d", pHAD->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pHAD->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pHAD->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pHAD->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pHAD->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pHAD->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pHAD->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pHAD->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pHAD->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pHAD->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pHAD->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pHAD->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pHAD->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pHAD->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pHAD->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pHAD->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pHAD->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pHAD->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pHAD->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	pElementCompany = pDoc->NewElement("RAY_DXD");
	eleDetectorProfile->InsertEndChild(pElementCompany);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_1");
	CDRYDXD* pRay = (CDRYDXD*)pDetectorManager->GetDetector(6);
	strTemp.Format(L"%d", pRay->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pRay->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pRay->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("DAVINCI_LOC", T2UTF8_EX(pRay->m_strSDKLoc));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pRay->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pRay->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pRay->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pRay->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pRay->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pRay->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pRay->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pRay->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pRay->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pRay->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pRay->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pRay->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pRay->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pRay->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pRay->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pRay->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_2");
	pRay = (CDRYDXD*)pDetectorManager->GetDetector(7);
	strTemp.Format(L"%d", pRay->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pRay->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pRay->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("DAVINCI_LOC", T2UTF8_EX(pRay->m_strSDKLoc));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pRay->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pRay->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pRay->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pRay->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pRay->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pRay->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pRay->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pRay->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pRay->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pRay->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pRay->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pRay->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pRay->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pRay->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pRay->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pRay->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);
	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	pElementModel = pDoc->NewElement("DXD_3");
	pRay = (CDRYDXD*)pDetectorManager->GetDetector(8);
	strTemp.Format(L"%d", pRay->m_bUse);
	pElementModel->SetAttribute("USE", T2UTF8_EX(strTemp.GetBuffer()));
	pElementModel->SetAttribute("ALIAS", T2UTF8_EX(pRay->m_strAlias));
	pElementModel->SetAttribute("MODEL_NEME", T2UTF8_EX(pRay->m_strDetectorManufacturerModelName));
	pElementModel->SetAttribute("DAVINCI_LOC", T2UTF8_EX(pRay->m_strSDKLoc));
	pElementModel->SetAttribute("TYPE", T2UTF8_EX(pRay->m_strDetectorType));
	pElementModel->SetAttribute("MODE", T2UTF8_EX(pRay->m_strDetectorMode));
	pElementModel->SetAttribute("WIFI_ENABLE", T2UTF8_EX(pRay->m_strWifiEnable));
	pElementModel->SetAttribute("ETHERNET_IP", T2UTF8_EX(pRay->m_strEthernetIPAddress));
	pElementModel->SetAttribute("WIFI_IP", T2UTF8_EX(pRay->m_strWifiIPAddress));
	pElementModel->SetAttribute("WIFI_SSID", T2UTF8_EX(pRay->m_strWifiSSID));
	pElementModel->SetAttribute("WIFI_PWD", T2UTF8_EX(pRay->m_strWifiPassword));
	pElementModel->SetAttribute("SAMPLE_PER_PIXEL", T2UTF8_EX(pRay->m_strSamplesPerPixel));
	pElementModel->SetAttribute("ROW", T2UTF8_EX(pRay->m_strRow));
	pElementModel->SetAttribute("COL", T2UTF8_EX(pRay->m_strCol));
	pElementModel->SetAttribute("BITS_ALLOCATED", T2UTF8_EX(pRay->m_strBitsAllocated));
	pElementModel->SetAttribute("BITS_STORED", T2UTF8_EX(pRay->m_strBitsStored));
	pElementModel->SetAttribute("WINDOW_CENTER", T2UTF8_EX(pRay->m_strWindowCenter));
	pElementModel->SetAttribute("WINDOW_WIDTH", T2UTF8_EX(pRay->m_strWindowWidth));
	pElementModel->SetAttribute("PIXEL_SPACING_X", T2UTF8_EX(pRay->m_strPixelSpacingX));
	pElementModel->SetAttribute("PIXEL_SPACING_Y", T2UTF8_EX(pRay->m_strPixelSpacingY));
	pElementCompany->InsertEndChild(pElementModel);

	return TRUE;
}



void CDetectorProfile::Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	//int nRegDetSize = pBox->GetRegDetectorSize();
	//
	vector<CDetector*> vDetector;

	//for (int i = 0; i < nRegDetSize; i++)
	//{
	//	CDetector* pDet = pBox->GetDetectorInstance(i);
	//	vDetector.push_back(pDet);
	//}
	CString strModelName;
	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * eleDetProfile = NULL;
	tinyxml2::XMLElement * pElementCompany = NULL;
	tinyxml2::XMLElement * pElementModel = NULL;

	eleDetProfile = pRoot->FirstChildElement("DETECTOR_PROFILE");
	CString strTemp;

	if (eleDetProfile == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementCompany = eleDetProfile->FirstChildElement("LGE_DXD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 0;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				delete pDet;
			}
			else
				pBox->m_pDetectorManager->AddDetector(pDet);
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 1;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDLGDXD* pTemp = (CDLGDXD*)pDet;
				delete pTemp;
			}
			else
				pBox->m_pDetectorManager->AddDetector(pDet);
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 2;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDLGDXD* pTemp = (CDLGDXD*)pDet;
				delete pTemp;
			}
			else
				pBox->m_pDetectorManager->AddDetector(pDet);
		}
	}
	/////////////////////////////////////////////////////////////////////////////////
	pElementCompany = eleDetProfile->FirstChildElement("HAD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 0;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
				pBox->m_pHADManager->AddHAD((CDHAD*)pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 1;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
				pBox->m_pHADManager->AddHAD((CDHAD*)pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 2;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
				pBox->m_pHADManager->AddHAD((CDHAD*)pDet);
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////


	pElementCompany = eleDetProfile->FirstChildElement("RAY_DXD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDRYDXD;

			pDet->m_strDetectorManufacturerName = L"RAYENCE";

			pDet->m_nDetIndex = 0;

			if (LoadDetectorRay(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDRYDXD* pTemp = (CDRYDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
				pBox->m_pRyManager->AddRAY((CDRYDXD*)pDet);
			}
		}
	}
	pElementModel = pElementCompany->FirstChildElement("DXD_2");
	if (pElementModel != NULL)
	{
		CDetector* pDet = new CDRYDXD;

		pDet->m_strDetectorManufacturerName = L"RAYENCE";

		pDet->m_nDetIndex = 1;

		if (LoadDetectorRay(pDet, pElementModel) == FALSE)
		{
			pDet->Clear();
			CDRYDXD* pTemp = (CDRYDXD*)pDet;
			delete pTemp;
		}
		else
		{
			pBox->m_pDetectorManager->AddDetector(pDet);
			pBox->m_pRyManager->AddRAY((CDRYDXD*)pDet);
		}
	}
	pElementModel = pElementCompany->FirstChildElement("DXD_3");
	if (pElementModel != NULL)
	{
		CDetector* pDet = new CDRYDXD;

		pDet->m_strDetectorManufacturerName = L"RAYENCE";

		pDet->m_nDetIndex = 2;

		if (LoadDetectorRay(pDet, pElementModel) == FALSE)
		{
			pDet->Clear();
			CDRYDXD* pTemp = (CDRYDXD*)pDet;
			delete pTemp;
		}
		else
		{
			pBox->m_pDetectorManager->AddDetector(pDet);
			pBox->m_pRyManager->AddRAY((CDRYDXD*)pDet);
		}
	}

	////////////////////////////////////////////////////////////////////////////////
	pElementCompany = eleDetProfile->FirstChildElement("FUTURAY");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 0;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
				pBox->m_pRyManager->AddRAY((CDRYDXD*)pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 1;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 2;

			if (LoadDetector(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pBox->m_pDetectorManager->AddDetector(pDet);
			}
		}
	}

	pBox->m_pDetectorManager->m_bLoadSetting = TRUE;
}

CDetectorManager* CDetectorProfile::LoadAll(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CDetectorManager* pDetectorManager;
	pDetectorManager = new CDetectorManager;
	
	vector<CDetector*> vDetector;

	CString strModelName;
	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * eleDetProfile = NULL;
	tinyxml2::XMLElement * pElementCompany = NULL;
	tinyxml2::XMLElement * pElementModel = NULL;

	eleDetProfile = pRoot->FirstChildElement("DETECTOR_PROFILE");
	CString strTemp;

	if (eleDetProfile == nullptr) return NULL;//XML_ERROR_PARSING_ELEMENT;

	pElementCompany = eleDetProfile->FirstChildElement("LGE_DXD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 0;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				delete pDet;
			}
			else
				pDetectorManager->AddDetector(pDet);
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 1;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDLGDXD* pTemp = (CDLGDXD*)pDet;
				delete pTemp;
			}
			else
				pDetectorManager->AddDetector(pDet);
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDLGDXD;

			pDet->m_strDetectorManufacturerName = L"LGE";

			pDet->m_nDetIndex = 2;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDLGDXD* pTemp = (CDLGDXD*)pDet;
				delete pTemp;
			}
			else
				pDetectorManager->AddDetector(pDet);
		}
	}
	/////////////////////////////////////////////////////////////////////////////////
	pElementCompany = eleDetProfile->FirstChildElement("HAD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 0;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 1;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDHAD;

			pDet->m_strDetectorManufacturerName = L"HABYZ";

			pDet->m_nDetIndex = 2;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDHAD* pTemp = (CDHAD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////
	pElementCompany = eleDetProfile->FirstChildElement("RAY_DXD");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDRYDXD;

			pDet->m_strDetectorManufacturerName = L"RAYENCE";

			pDet->m_nDetIndex = 0;

			if (LoadDetectorAllRay(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDRYDXD* pTemp = (CDRYDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDRYDXD;

			pDet->m_strDetectorManufacturerName = L"RAYENCE";

			pDet->m_nDetIndex = 1;

			if (LoadDetectorAllRay(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDRYDXD* pTemp = (CDRYDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDRYDXD;

			pDet->m_strDetectorManufacturerName = L"RAYENCE";

			pDet->m_nDetIndex = 2;

			if (LoadDetectorAllRay(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDRYDXD* pTemp = (CDRYDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
	}
	////////////////////////////////////////////////////////////////////////////////
	pElementCompany = eleDetProfile->FirstChildElement("FUTURAY");

	if (pElementCompany != NULL)
	{
		pElementModel = pElementCompany->FirstChildElement("DXD_1");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 0;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_2");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 1;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
		pElementModel = pElementCompany->FirstChildElement("DXD_3");
		if (pElementModel != NULL)
		{
			CDetector* pDet = new CDFutuRayDXD;

			pDet->m_strDetectorManufacturerName = L"FUTURAY";

			pDet->m_nDetIndex = 2;

			if (LoadDetectorAll(pDet, pElementModel) == FALSE)
			{
				pDet->Clear();
				CDFutuRayDXD* pTemp = (CDFutuRayDXD*)pDet;
				delete pTemp;
			}
			else
			{
				pDetectorManager->AddDetector(pDet);
			}
		}
	}

	return pDetectorManager;
}
void CDetectorProfile::Clean()
{

}
void CUserProfile::Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLElement* eleUserProfile = pDoc->NewElement("USER_PROFILE");
	pRoot->InsertFirstChild(eleUserProfile);
	///////////////////////////////////////////////////////////////
	tinyxml2::XMLElement* eleMarkingType = pDoc->NewElement("Marking-Type");
	eleMarkingType->SetText(GetMarkStringList().GetBuffer());
	eleUserProfile->InsertEndChild(eleMarkingType);

	tinyxml2::XMLElement* eleDirectInsert = pDoc->NewElement("Marking-DirectInsert");
	CStringA str; str = (m_bDirectInsert == TRUE ? _T("T") : _T("F"));
	eleDirectInsert->SetText(str.GetBuffer());
	eleUserProfile->InsertEndChild(eleDirectInsert);

	tinyxml2::XMLElement* eleDirectPrint = pDoc->NewElement("Print-DirectPrint");
	str.Empty(); str = (m_bDirectPrint == TRUE ? _T("T") : _T("F"));
	eleDirectPrint->SetText(str.GetBuffer());
	eleUserProfile->InsertEndChild(eleDirectPrint);

	tinyxml2::XMLElement* elePrintTemplateLoc = pDoc->NewElement("Print-TemplateLoc");
	strcpy(strValue, T2UTF8_EX(m_strPrintTemplateLoc.GetBufferSetLength(sizeof(strValue))));
	elePrintTemplateLoc->SetText(strValue);
	eleUserProfile->InsertEndChild(elePrintTemplateLoc);
	ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLElement* elePrintImageTemplateLoc = pDoc->NewElement("Print-ImageTemplateLoc");
	strcpy(strValue, T2UTF8_EX(m_strPrintImageTemplateLoc.GetBufferSetLength(sizeof(strValue))));
	elePrintImageTemplateLoc->SetText(strValue);
	eleUserProfile->InsertEndChild(elePrintImageTemplateLoc);
	ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLElement* eleDefaultImagePrint = pDoc->NewElement("Print-DefaultImagePrint");
	str.Empty(); str.Format("%d", m_nDefaultImagePrint);
	eleDefaultImagePrint->SetText(str);
	eleUserProfile->InsertEndChild(eleDefaultImagePrint);

	tinyxml2::XMLElement* eleInclImageInfo = pDoc->NewElement("Print-InclImageInfo");
	str.Empty(); str = (m_bInclImageInfo == TRUE ? _T("T") : _T("F"));
	eleInclImageInfo->SetText(str.GetBuffer());
	eleUserProfile->InsertEndChild(eleInclImageInfo);

	tinyxml2::XMLElement* eleInExam = pDoc->NewElement("Print-InExam");
	str.Empty(); str = (m_bInExam == TRUE ? _T("T") : _T("F"));
	eleInExam->SetText(str.GetBuffer());
	eleUserProfile->InsertEndChild(eleInExam);

	tinyxml2::XMLElement* eleTemp = pDoc->NewElement("Print-ImageLayout");
	str.Empty(); str = m_strPrintImageLayout;
	eleTemp->SetText(str);
	eleUserProfile->InsertEndChild(eleTemp);
	///////////////////////////////////////////////////////////////
	SaveBD(pDoc, pRoot);
	SaveTD(pDoc, pRoot);
	SaveWD(pDoc, pRoot);
	SaveID(pDoc, pRoot);
	SaveAD(pDoc, pRoot);
	SaveND(pDoc, pRoot);
	SaveVD(pDoc, pRoot);
	SavePD(pDoc, pRoot);
}

void CUserProfile::SaveBD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp, strTemp1, strTemp2, strNum;
	CStringA strTempA, strTemp1A;

	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleBasicData = pDoc->NewElement("BASIC_DATA");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleBasicData);

	tinyxml2::XMLElement* element = pDoc->NewElement("VIEWER_MONITOR"); // 0 means left, 1 means right, only 2 monitor support.
	m_BD.m_nViewerMonitorLoc == 0 ? strTemp = L"L" : strTemp = L"R";
	element->SetAttribute("MONITOR_LOC", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);


	element = pDoc->NewElement("WORKLIST_COLUMN"); // 0 means left, 1 means right, only 2 monitor support.
	int nCount = m_BD.m_vDisplayingColumn.size();
	strTemp.Empty(); strTemp2.Empty();
	for (int i = 0; i < nCount; i++)
	{
		strTemp2.Empty();
		strTemp2.Format(L"%d|", m_BD.m_vDisplayingColumn[i]);
		strTemp += strTemp2;
	}
	element->SetAttribute("COLUMN_LIST", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("SEARCH_FILTER"); // 0 means left, 1 means right, only 2 monitor support.
	nCount = m_BD.m_vSelectedFilter.size();
	strTemp.Empty(); strTemp2.Empty();
	for (int i = 0; i < nCount; i++)
	{
		strTemp2.Empty();
		strTemp2.Format(L"%d|", m_BD.m_vSelectedFilter[i]);
		strTemp += strTemp2;
	}
	element->SetAttribute("FILTER_LIST", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("WORKLIST"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_BD.m_nNoExamDisplay);
	element->SetAttribute("EXAM_DISP", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("DEFAULT_LAYOUT");
	strTemp.Format(L"%d", m_BD.m_nDefaultRow); strTempA = strTemp;
	strTemp1.Format(L"%d", m_BD.m_nDefaultCol); strTemp1A = strTemp1;
	element->SetAttribute("ROW", strTempA);
	element->SetAttribute("COL", strTemp1A);
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("TWO_MONITOR_WLS_POS"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_BD.m_n2MonWls);
	element->SetAttribute("POS", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("TWO_MONITOR_VIEW_POS"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_BD.m_n2MonView);
	element->SetAttribute("POS", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("LANGUAGE"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_BD.m_nDICOMLanEncode);
	element->SetAttribute("ENCODE", T2UTF8_EX(strTemp));
	strTemp.Format(L"%d", m_BD.m_nMWLLanDecode);
	element->SetAttribute("DECODE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("MODALITY"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%s", m_BD.m_strModalityCode);
	element->SetAttribute("CODE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("INSTITUTION"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%s", m_BD.m_strInstitutionName);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("PROC_MAP_BY_STUDY_DESC"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%s", m_BD.m_bProcMapByStudyDesc ? L"T" : L"F");
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("IMAGE_FOLDER"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%s", m_BD.m_strImageFolder);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	element = pDoc->NewElement("RAW_FOLDER"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%s", m_BD.m_strRawFolder);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp));
	eleBasicData->InsertEndChild(element);

	m_BD.SaveDP(pDoc, eleBasicData);
}

void CUserProfile::SaveWD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strTemp, strTemp1, strTemp2, strNum;
	CStringA strTempA, strTemp1A;

	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleWorklistData = pDoc->NewElement("WORKLIST_DATA");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleWorklistData);

	tinyxml2::XMLElement* element = pDoc->NewElement("WORKLIST_FONT"); // 0 means left, 1 means right, only 2 monitor support.
	m_WD.m_strWorklistFont.IsEmpty() ? strTemp = L"Tahoma" : strTemp = m_WD.m_strWorklistFont;
	element->SetAttribute("NAME", T2UTF8_EX(strTemp)); strTemp.Empty();
	m_WD.m_nWorklistFontSize == 0 ? strTemp.Format(L"%d", WorklistDefaultFontSize): strTemp.Format(L"%d", m_WD.m_nWorklistFontSize);
	element->SetAttribute("SIZE", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nDefaultRawHeight);
	element->SetAttribute("ROW_HEIGHT", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nGridStyleV);
	element->SetAttribute("GRID_TYPE_VERTICAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nGridStyleH);
	element->SetAttribute("GRID_TYPE_HORIZONTAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);


	element = pDoc->NewElement("MWL_FONT"); // 0 means left, 1 means right, only 2 monitor support.
	m_WD.m_strMWLFont.IsEmpty() ? strTemp = L"Tahoma" : strTemp = m_WD.m_strMWLFont;
	element->SetAttribute("NAME", T2UTF8_EX(strTemp)); strTemp.Empty();
	m_WD.m_nMWLFontSize == 0 ? strTemp.Format(L"%d", WorklistDefaultFontSize) : strTemp.Format(L"%d", m_WD.m_nMWLFontSize);
	element->SetAttribute("SIZE", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nDefaultRawHeightMWL);
	element->SetAttribute("ROW_HEIGHT", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nGridStyleVMWL);
	element->SetAttribute("GRID_TYPE_VERTICAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nGridStyleHMWL);
	element->SetAttribute("GRID_TYPE_HORIZONTAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);




	element = pDoc->NewElement("EDIT_FONT"); // 0 means left, 1 means right, only 2 monitor support.
	m_WD.m_strEditFont.IsEmpty() ? strTemp = L"Tahoma" : strTemp = m_WD.m_strEditFont;
	element->SetAttribute("NAME", T2UTF8_EX(strTemp)); strTemp.Empty();
	m_WD.m_nEditFontSize == 0 ? strTemp.Format(L"%d", WorklistDefaultFontSize) : strTemp.Format(L"%d", m_WD.m_nEditFontSize);
	element->SetAttribute("SIZE", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);

	strTemp.Format(L"%d", m_WD.m_nDefaultRawHeightEdit);
	element->SetAttribute("ROW_HEIGHT", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);
	strTemp.Format(L"%d", m_WD.m_nGridStyleVEdit);
	element->SetAttribute("GRID_TYPE_VERTICAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);
	strTemp.Format(L"%d", m_WD.m_nGridStyleHEdit);
	element->SetAttribute("GRID_TYPE_HORIZONTAL", T2UTF8_EX(strTemp));
	eleWorklistData->InsertEndChild(element);


	element = pDoc->NewElement("CLOSE_WORKLIST"); // 0 means left, 1 means right, only 2 monitor support.
	m_WD.m_bCloseWlsWhenOpen == TRUE ? strTemp = L"T" : strTemp = L"F" ;
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp)); strTemp.Empty();
	eleWorklistData->InsertEndChild(element);

	element = pDoc->NewElement("SEARCH"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_WD.m_nSearchLimit);;
	element->SetAttribute("LIMIT", T2UTF8_EX(strTemp)); strTemp.Empty();
	strTemp.Format(L"%d", m_WD.m_nSearchLevel);;
	element->SetAttribute("LEVEL", T2UTF8_EX(strTemp)); strTemp.Empty();
	strTemp.Format(L"%d", m_WD.m_nSearchDuration);;
	element->SetAttribute("DURATIION", T2UTF8_EX(strTemp)); strTemp.Empty();
	eleWorklistData->InsertEndChild(element);

	element = pDoc->NewElement("AUTO_REFRESH"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_WD.m_nUniWlsAutoRefresh);;
	element->SetAttribute("UNIWORKLIST", T2UTF8_EX(strTemp)); strTemp.Empty();
	strTemp.Format(L"%d", m_WD.m_nMWLAutoRefresh);;
	element->SetAttribute("MWL", T2UTF8_EX(strTemp)); strTemp.Empty();
	eleWorklistData->InsertEndChild(element);

	element = pDoc->NewElement("DEFAULT_WORKLIST"); // 0 means left, 1 means right, only 2 monitor support.
	strTemp.Format(L"%d", m_WD.m_nDefaultWorklist);;
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp)); strTemp.Empty();
	eleWorklistData->InsertEndChild(element);

	element = pDoc->NewElement("BLOCK_REGISTER_MWL"); // 0 means left, 1 means right, only 2 monitor support.
	m_WD.m_bBlockRegisterMWL == TRUE ? strTemp = L"T" : strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp)); strTemp.Empty();
	eleWorklistData->InsertEndChild(element);
}

void CUserProfile::SaveAD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strNum, strTemp;
	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleAnnot = pDoc->NewElement("ANNOTATION");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleAnnot);

	tinyxml2::XMLElement* element = pDoc->NewElement("ANNOT_MEASURE");
	strTemp.Format(L"%d", m_AD.m_configMeasure.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configMeasure.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configMeasure.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configMeasure.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_ARROW");
	strTemp.Format(L"%d", m_AD.m_configArrow.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configArrow.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configArrow.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configArrow.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_ANGLE");
	strTemp.Format(L"%d", m_AD.m_configAngle.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configAngle.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configAngle.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configAngle.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_LINE");
	strTemp.Format(L"%d", m_AD.m_configLine.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configLine.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configLine.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configLine.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_RECT");
	strTemp.Format(L"%d", m_AD.m_configRect.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configRect.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configRect.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configRect.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_ELLIPSE");
	strTemp.Format(L"%d", m_AD.m_configEllipse.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configEllipse.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configEllipse.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configEllipse.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);

	element = pDoc->NewElement("ANNOT_POLYGON");
	strTemp.Format(L"%d", m_AD.m_configPolygon.m_crPen);
	element->SetAttribute("PEN_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configPolygon.m_crFont);
	element->SetAttribute("FONT_COLOR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configPolygon.m_nPenWidth);
	element->SetAttribute("PEN_WIDTH", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_AD.m_configPolygon.m_nFontSizeFactor);
	element->SetAttribute("FONT_SIZE_FACTOR", T2UTF8_EX(strTemp.GetBuffer()));
	eleAnnot->InsertEndChild(element);
}

void CUserProfile::SaveID(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strNum, strTemp;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleImageProcessing = pDoc->NewElement("IMAGE_PROCESSING_DATA");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleImageProcessing);

	tinyxml2::XMLElement* element = pDoc->NewElement("ENHANCEMENT_CONF_NO");
	int nSize = m_ID.m_vIEnhance.size();
	strNum.Format(L"%d", nSize);
	element->SetAttribute("VALUE", T2UTF8_EX(strNum.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);

	tinyxml2::XMLElement* elementEnhance = pDoc->NewElement("ENHANCEMENT_CONF");
	eleImageProcessing->InsertEndChild(elementEnhance);
	CStringA str;
	CString strAlias, strFreqStart, strFreqEnd, strGradient, strWidth, strHeight;
	CString strMedian, strAverage, strLatitude, strShiftLK, strDRC, strDRCStr, strContrast, strGamma, strCLAHE, strSharpening, strBandPassReject, strProc, strMask;
	CString strUse, strLKType, strGridAlias;
	CString strRescale, strMSE, strMSEDepth, strBrightness, strSharpenStrength, strPositioning, strMarkingIndex, strMarkingPos, strDetIndex, strAutoMarkingPos, strAutoPositioningIndex;
	CString strAutoCropSize;
	for (int i = 0; i < nSize; i++)
	{
		str.Format("ENHANCEMENT_INFO_%d", i);
		element = pDoc->NewElement(str);

		strAlias = m_ID.m_vIEnhance[i]->strAlias;
		
		strMedian = m_ID.m_vIEnhance[i]->strMedian;
		strAverage = m_ID.m_vIEnhance[i]->strAverage;
		strLKType.Format(L"%d", m_ID.m_vIEnhance[i]->nLKType);
		strLatitude = m_ID.m_vIEnhance[i]->strLatitude;
		strShiftLK = m_ID.m_vIEnhance[i]->strShiftLookup;
		strDRC = m_ID.m_vIEnhance[i]->strDRC;
		strDRCStr = m_ID.m_vIEnhance[i]->strDRCStrength;

		strWidth = m_ID.m_vIEnhance[i]->strWidth;
		strHeight = m_ID.m_vIEnhance[i]->strHeight;
		strFreqStart = m_ID.m_vIEnhance[i]->strFreqStart;
		strFreqEnd = m_ID.m_vIEnhance[i]->strFreqEnd;
		strGradient = m_ID.m_vIEnhance[i]->strGradient;
		strBandPassReject.Format(L"%d", m_ID.m_vIEnhance[i]->nBandPassReject);

		strContrast = m_ID.m_vIEnhance[i]->strContrast;
		strGamma = m_ID.m_vIEnhance[i]->strGamma;
		strCLAHE = m_ID.m_vIEnhance[i]->strCLAHE;
		strSharpening = m_ID.m_vIEnhance[i]->strSharpening;
		strProc = m_ID.m_vIEnhance[i]->strProc;
		strUse = m_ID.m_vIEnhance[i]->BuildUseList();
		strGridAlias = m_ID.m_vIEnhance[i]->strGridAlias;

		strRescale = m_ID.m_vIEnhance[i]->strRescale;
		strMask = m_ID.m_vIEnhance[i]->strMask;

		strMSE = m_ID.m_vIEnhance[i]->strMSE;
		strMSEDepth = m_ID.m_vIEnhance[i]->strMSEDepth;
		strBrightness = m_ID.m_vIEnhance[i]->strBrightness;
		strSharpenStrength = m_ID.m_vIEnhance[i]->strSharpenStrength;
		strPositioning = m_ID.m_vIEnhance[i]->BuildPositioning();
		strMarkingIndex.Format(L"%d",m_ID.m_vIEnhance[i]->nMarkingIndex);
		strMarkingPos = m_ID.m_vIEnhance[i]->BuildRect(m_ID.m_vIEnhance[i]->rtMarkingPos);
		strDetIndex.Format(L"%d", m_ID.m_vIEnhance[i]->nDetIndex);
		strAutoMarkingPos.Format(L"%d", m_ID.m_vIEnhance[i]->nAutoMarkingPos);
		strAutoPositioningIndex.Format(L"%d", m_ID.m_vIEnhance[i]->nAutoPositioningIndex);
		strAutoCropSize = m_ID.m_vIEnhance[i]->strAutoCropSize;

		element->SetAttribute("ALIAS", T2UTF8_EX(strAlias.GetBuffer()));
		element->SetAttribute("MEDIAN", T2UTF8_EX(strMedian.GetBuffer()));
		element->SetAttribute("AVERAGE", T2UTF8_EX(strAverage.GetBuffer()));
		element->SetAttribute("LK_TYPE", T2UTF8_EX(strLKType.GetBuffer()));
		element->SetAttribute("LATITUDE", T2UTF8_EX(strLatitude.GetBuffer()));
		element->SetAttribute("SHIFTLK", T2UTF8_EX(strShiftLK.GetBuffer()));
		element->SetAttribute("DRC", T2UTF8_EX(strDRC.GetBuffer()));
		element->SetAttribute("DRC_STR", T2UTF8_EX(strDRCStr.GetBuffer()));

		element->SetAttribute("WIDTH", T2UTF8_EX(strWidth.GetBuffer()));
		element->SetAttribute("HEIGHT", T2UTF8_EX(strHeight.GetBuffer()));
		element->SetAttribute("FREQ_START", T2UTF8_EX(strFreqStart.GetBuffer()));
		element->SetAttribute("FREQ_STRENGTH", T2UTF8_EX(strFreqEnd.GetBuffer()));
		element->SetAttribute("GRADIENT", T2UTF8_EX(strGradient.GetBuffer()));
		element->SetAttribute("BAND_PASS_REJECT", T2UTF8_EX(strBandPassReject.GetBuffer()));

		element->SetAttribute("CONTRAST", T2UTF8_EX(strContrast.GetBuffer()));
		element->SetAttribute("GAMMA", T2UTF8_EX(strGamma.GetBuffer()));
		element->SetAttribute("CLAHE", T2UTF8_EX(strCLAHE.GetBuffer()));
		element->SetAttribute("SHARPENING", T2UTF8_EX(strSharpening.GetBuffer()));
		element->SetAttribute("PROC", T2UTF8_EX(strProc.GetBuffer()));

		element->SetAttribute("USE_LIST", T2UTF8_EX(strUse.GetBuffer(0)));
		element->SetAttribute("GRID_ALIAS", T2UTF8_EX(strGridAlias.GetBuffer(0)));

		element->SetAttribute("RESCALE", T2UTF8_EX(strRescale.GetBuffer(0)));
		element->SetAttribute("MASK", T2UTF8_EX(strMask.GetBuffer(0)));
		element->SetAttribute("MSE", T2UTF8_EX(strMSE.GetBuffer(0)));
		element->SetAttribute("MSE_DEPTH", T2UTF8_EX(strMSEDepth.GetBuffer(0)));
		element->SetAttribute("BRIGHTNESS", T2UTF8_EX(strBrightness.GetBuffer(0)));
		element->SetAttribute("SHARPEN_STRENGTH", T2UTF8_EX(strSharpenStrength.GetBuffer(0)));
		element->SetAttribute("POSITIONING", T2UTF8_EX(strPositioning.GetBuffer(0)));
		element->SetAttribute("MARKING_INDEX", T2UTF8_EX(strMarkingIndex.GetBuffer(0)));
		element->SetAttribute("MARKING_POS", T2UTF8_EX(strMarkingPos.GetBuffer(0)));
		element->SetAttribute("DET_INDEX", T2UTF8_EX(strDetIndex.GetBuffer(0)));
		element->SetAttribute("AUTO_MARKING_POS", T2UTF8_EX(strAutoMarkingPos.GetBuffer(0)));
		element->SetAttribute("AUTO_POSITIONING_INDEX", T2UTF8_EX(strAutoPositioningIndex.GetBuffer(0)));
		element->SetAttribute("AUTO_CROP_SIZE", T2UTF8_EX(strAutoCropSize.GetBuffer(0)));
		
		elementEnhance->InsertEndChild(element);
	}
	//element = pDoc->NewElement("SELECTED_ENHANCE_FILTER");
	//element->SetAttribute("DEFAULT", T2UTF8_EX(m_ID.m_strSelAliasDefault.GetBuffer()));
	//element->SetAttribute("1ST", T2UTF8_EX(m_ID.m_strSelAlias1st.GetBuffer()));
	//element->SetAttribute("2ND", T2UTF8_EX(m_ID.m_strSelAlias2nd.GetBuffer()));
	//element->SetAttribute("3RD", T2UTF8_EX(m_ID.m_strSelAlias3rd.GetBuffer()));
	//eleImageProcessing->InsertEndChild(element);

	element = pDoc->NewElement("IMAGE_CROP");
	strNum.Format(L"%d", m_ID.m_nCrop);
	element->SetAttribute("CROP_TYPE", T2UTF8_EX(strNum.GetBuffer()));
	strNum.Format(L"%d", m_ID.m_nCropWidth);
	element->SetAttribute("CROP_LINE_WIDTH", T2UTF8_EX(strNum.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);

	element = pDoc->NewElement("GRID_FILTER_CONF_NO");
	nSize = pBox->m_pGridFilter->GetSize();
	strNum.Format(L"%d", nSize);
	element->SetAttribute("VALUE", T2UTF8_EX(strNum.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);

	tinyxml2::XMLElement* elementGird = pDoc->NewElement("GRID_FILTER_CONF");
	eleImageProcessing->InsertEndChild(elementGird);

	for (int i = 0; i < nSize; i++)
	{

		CIGridFilter gf = pBox->m_pGridFilter->GetGridFilter(i);
		str.Format("GRID_INFO_%d", i);
		element = pDoc->NewElement(str);
		elementGird->InsertEndChild(element);

		element->SetAttribute("ALIAS", T2UTF8_EX(gf.strAlias.GetBuffer()));
		element->SetAttribute("POS_X", T2UTF8_EX(gf.strPosX.GetBuffer()));
		element->SetAttribute("POS_Y", T2UTF8_EX(gf.strPosY.GetBuffer()));
		element->SetAttribute("RADIUS", T2UTF8_EX(gf.strRadius.GetBuffer()));
	}
	element = pDoc->NewElement("BIT_DEPTH_RESCALE");
	strNum.Format(L"%d", m_ID.m_nBitDepthRescale);
	element->SetAttribute("VALUE", T2UTF8_EX(strNum.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);

	element = pDoc->NewElement("USE_ROUGH_85LINE_GRID_FILTER");
	if (m_ID.m_bUseRough85LineGridFilter == TRUE) strTemp = L"T"; else strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);

	element = pDoc->NewElement("BOOST_FILTER_CREATION");
	strNum.Format(L"%d", m_ID.m_nBoostFilterCreation);
	element->SetAttribute("VALUE", T2UTF8_EX(strNum.GetBuffer()));
	eleImageProcessing->InsertEndChild(element);
}

void CUserProfile::SaveND(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strNum, strTemp;
	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleNetwork = pDoc->NewElement("NETWORK_DATA");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleNetwork);

	tinyxml2::XMLElement* element = pDoc->NewElement("NETWORK_INFO");
	strTemp.Format(L"%s", m_ND.m_Net.m_strHostname);
	element->SetAttribute("IP_ADDR", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%s", m_ND.m_Net.m_strAETitle);
	element->SetAttribute("AET", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%s", m_ND.m_Net.m_strPortNo);
	element->SetAttribute("PORTNO", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	element = pDoc->NewElement("MWL_SEARCH");
	m_ND.m_bMWLSearchTitleClick ? strTemp = L"T" : strTemp = "F";
	element->SetAttribute("SEARCH_MWL_TITLE_CLICK", T2UTF8_EX(strTemp.GetBuffer()));
	m_ND.m_bMWLAutoSearch ? strTemp = L"T" : strTemp = "F";
	element->SetAttribute("SEARCH_MWL_AUTO", T2UTF8_EX(strTemp.GetBuffer()));
	strTemp.Format(L"%d", m_ND.m_nMWLSearchInterval);
	element->SetAttribute("SEARCH_MWL_AUTO_INTERVAL", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	element = pDoc->NewElement("AUTO_SEND_CLOSE_EXAM");
	m_ND.m_bAutoSendCloseExam ? strTemp = L"T" : strTemp = "F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	element = pDoc->NewElement("SEND_AS_A_SERIES");
	m_ND.m_bSendAsASeries ? strTemp = L"T" : strTemp = "F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	element = pDoc->NewElement("SEND_WHEN_SAVE");
	m_ND.m_bSendWhenSave ? strTemp = L"T" : strTemp = "F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	element = pDoc->NewElement("DICOM_SEND_INTERVAL");
	strTemp.Format(L"%d", m_ND.m_nDcmSendInterval);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleNetwork->InsertEndChild(element);

	m_ND.SaveSD(pDoc, eleNetwork);

}
void CUserProfile::SavePD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strNum, strTemp;
	// find user profile
	//tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	//// create new element
	//tinyxml2::XMLElement* eleProc = pDoc->NewElement("PROCEDURE_DATA");
	//// insert element under user profile
	//eleUserProfile->InsertFirstChild(eleProc);

	//tinyxml2::XMLElement* element = pDoc->NewElement("NETWORK_INFO");
	//strTemp.Format(L"%s", m_ND.m_Net.m_strHostname);
	//element->SetAttribute("IP_ADDR", T2UTF8_EX(strTemp.GetBuffer()));
	//strTemp.Format(L"%s", m_ND.m_Net.m_strAETitle);
	//element->SetAttribute("AET", T2UTF8_EX(strTemp.GetBuffer()));
	//strTemp.Format(L"%s", m_ND.m_Net.m_strPortNo);
	//element->SetAttribute("PORTNO", T2UTF8_EX(strTemp.GetBuffer()));

	//eleProc->InsertEndChild(element);
}

void CUserProfile::SaveTD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{

}

void CUserProfile::SaveVD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CString strNum, strTemp;
	// find user profile
	tinyxml2::XMLElement* eleUserProfile = pRoot->FirstChildElement("USER_PROFILE");
	// create new element
	tinyxml2::XMLElement* eleViewer = pDoc->NewElement("VIEWER");
	// insert element under user profile
	eleUserProfile->InsertFirstChild(eleViewer);

	tinyxml2::XMLElement* element = pDoc->NewElement("MARKING_GRAY_LEVEL");
	strTemp.Format(L"%d", m_VD.m_nMarkingGrayLevel);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("MARKING_SIZE_X");
	strTemp.Format(L"%d", m_VD.m_nMarkingSizeX);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("MARKING_SIZE_Y");
	strTemp.Format(L"%d", m_VD.m_nMarkingSizeY);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);


	element = pDoc->NewElement("CROP_ALL");
	if (m_VD.m_bCropAll == TRUE) strTemp = L"T"; else strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);


	element = pDoc->NewElement("CROP_SIZE");
	strTemp = m_VD.m_strCropSize;
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("MARKING_POSITION");
	strTemp.Format(L"%d", m_VD.m_nDefaultMarkingPos);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("MARKING_POSITION2");
	strTemp.Format(L"%d", m_VD.m_nDefaultMarkingPos2);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("SET_DETECTOR_WHEN_STUDY_TAB_CLICK");
	if (m_VD.m_bSetDetWhenStudyTabClick == TRUE) strTemp = L"T"; else strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("WRITE_CAL_RAW_ONLY");
	if (m_VD.m_bWriteCalRawOnly == TRUE) strTemp = L"T"; else strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("DEL_RAW_WHEN_PRO_CLOSE");
	if (m_VD.m_bDelRawWhenProClose == TRUE) strTemp = L"T"; else strTemp = L"F";
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

	element = pDoc->NewElement("KEEP_RAW_NUM");
	strTemp.Format(L"%d", m_VD.m_nKeepRawNum);
	element->SetAttribute("VALUE", T2UTF8_EX(strTemp.GetBuffer()));
	eleViewer->InsertEndChild(element);

}

void CUserProfile::Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	CStringA strTempA;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;
	////////////////////////////////////////////////////////////
	pElementSub = pElement->FirstChildElement("Marking-Type");
	if (pElementSub != nullptr)
	{
		strTempA = pElementSub->GetText();
		SetMarkArray(strTempA);
		strTempA.Empty();
	}

	pElementSub = pElement->FirstChildElement("Marking-DirectInsert");
	if (pElementSub != nullptr)
	{
		strTempA = pElementSub->GetText();
		strTempA == _T("T") ? m_bDirectInsert = TRUE : m_bDirectInsert = FALSE;
	}

	pElementSub = pElement->FirstChildElement("Print-DirectPrint");
	if (pElementSub != nullptr)
	{
		strTempA = pElementSub->GetText();
		strTempA == _T("T") ? m_bDirectPrint = TRUE : m_bDirectPrint = FALSE;
	}

	pElementSub = pElement->FirstChildElement("Print-TemplateLoc");
	if (pElementSub != nullptr)
	{
		strcpy(strValue, pElementSub->GetText());
		m_strPrintTemplateLoc = UTF82A_EX(strValue);
	}
	m_strPrintTemplateLoc = pApp->GetCurrentDirectory() + _T("ReportTemplate\\");

	pElementSub = pElement->FirstChildElement("Print-ImageTemplateLoc");
	if (pElementSub != nullptr)
	{
		strcpy(strValue, pElementSub->GetText());
		m_strPrintImageTemplateLoc = UTF82A_EX(strValue);
		ZeroMemory(strValue, sizeof(strValue));
	}
	m_strPrintImageTemplateLoc = pApp->GetCurrentDirectory() + _T("ImageTemplate\\");

	pElementSub = pElement->FirstChildElement("Print-DefaultImagePrint");
	if (pElementSub != nullptr)
	{
		strTempA.Empty();
		strTempA = pElementSub->GetText();
		m_nDefaultImagePrint = atoi(strTempA); // because CStringA
	}
	pElementSub = pElement->FirstChildElement("Print-InclImageInfo");
	if (pElementSub != nullptr)
	{
		strTempA.Empty();
		strTempA = pElementSub->GetText();
		strTempA == _T("T") ? m_bInclImageInfo = TRUE : m_bInclImageInfo = FALSE;
	}
	pElementSub = pElement->FirstChildElement("Print-InExam");
	if (pElementSub != nullptr)
	{
		strTempA.Empty();
		strTempA = pElementSub->GetText();
		strTempA == _T("T") ? m_bInExam = TRUE : m_bInExam = FALSE;
	}
	pElementSub = pElement->FirstChildElement("Print-ImageLayout");
	if (pElementSub != nullptr)
	{
		strTempA.Empty();
		strTempA = pElementSub->GetText();
		if (strTempA.IsEmpty() || strTempA.GetLength() <3)
		{
			strTempA = "1x1";
		}
		m_strPrintImageLayout = strTempA;
	}
	////////////////////////////////////////////////////////////

	LoadBD(pDoc, pRoot);
	LoadWD(pDoc, pRoot);
	LoadVD(pDoc, pRoot);
	LoadID(pDoc, pRoot);
	LoadND(pDoc, pRoot);
	LoadTD(pDoc, pRoot);
	LoadAD(pDoc, pRoot);
	LoadPD(pDoc, pRoot);
}

void CUserProfile::LoadBD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));
	CLangCode langCode;
	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("BASIC_DATA");
	CString  strPos, strTemp, strTemp1, strTemp2;
	CStringA strTempA, strTemp1A;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("VIEWER_MONITOR");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("MONITOR_LOC"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"L" ? m_BD.m_nViewerMonitorLoc = 0 : m_BD.m_nViewerMonitorLoc = 1;
	}
	pElementSub = pElement->FirstChildElement("WORKLIST_MONITOR");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("MONITOR_LOC"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"L" ? m_BD.m_nWorklistMonitorLoc = 0 : m_BD.m_nWorklistMonitorLoc = 1;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SEPARATE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_BD.m_bUseSeparateWorklist = TRUE : m_BD.m_bUseSeparateWorklist = FALSE;
	}

	pElementSub = pElement->FirstChildElement("WORKLIST_COLUMN");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("COLUMN_LIST"));
		strTemp = UTF82W_EX(strValue);		strTemp1.Empty();		strTemp2.Empty();

		strPos = strTemp;
		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				m_BD.m_vDisplayingColumn.push_back(_tstoi(strTemp1));
				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
	}
	pElementSub = pElement->FirstChildElement("SEARCH_FILTER");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("FILTER_LIST"));
		strTemp = UTF82W_EX(strValue);		strTemp1.Empty();		strTemp2.Empty();

		strPos = strTemp;
		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				m_BD.m_vSelectedFilter.push_back(_tstoi(strTemp1));
				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
	}
	pElementSub = pElement->FirstChildElement("WORKLIST");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("EXAM_DISP"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_nNoExamDisplay = 100 : m_BD.m_nNoExamDisplay = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("DEFAULT_LAYOUT");
	if (pElementSub != NULL)
	{
		strTempA = pElementSub->Attribute("ROW");
		m_BD.m_nDefaultRow = atoi(strTempA.GetBuffer(0));
		strTemp1A = pElementSub->Attribute("COL");
		m_BD.m_nDefaultCol = atoi(strTemp1A.GetBuffer(0));
	}
	pElementSub = pElement->FirstChildElement("TWO_MONITOR_WLS_POS");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("POS"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_n2MonWls = 0 : m_BD.m_n2MonWls = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("TWO_MONITOR_VIEW_POS");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("POS"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_n2MonView = 0 : m_BD.m_n2MonView = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("LANGUAGE");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("ENCODE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_nDICOMLanEncode = langCode.GetSize() - 1 : m_BD.m_nDICOMLanEncode = _tstoi(strTemp);
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("DECODE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_nMWLLanDecode = langCode.GetSize() - 1 : m_BD.m_nMWLLanDecode = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("MODALITY");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("CODE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_strModalityCode = L"DR" : m_BD.m_strModalityCode = strTemp;
	}
	pElementSub = pElement->FirstChildElement("INSTITUTION");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_strInstitutionName = L"W HOSPITAL" : m_BD.m_strInstitutionName = strTemp;
	}
	pElementSub = pElement->FirstChildElement("PROC_MAP_BY_STUDY_DESC");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_BD.m_bProcMapByStudyDesc = TRUE : m_BD.m_bProcMapByStudyDesc = FALSE;
	}

	pElementSub = pElement->FirstChildElement("IMAGE_FOLDER");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_strImageFolder = L"" : m_BD.m_strImageFolder = strTemp;
	}
	pElementSub = pElement->FirstChildElement("RAW_FOLDER");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_BD.m_strRawFolder = L"" : m_BD.m_strRawFolder = strTemp;
	}

	m_BD.LoadDP(pDoc, pElement);
}

void CUserProfile::LoadAD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("ANNOTATION");
	CStringA strTempA;	CString  strTemp;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("ANNOT_MEASURE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configMeasure.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configMeasure.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configMeasure.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configMeasure.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_ARROW");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configArrow.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configArrow.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configArrow.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configArrow.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_ANGLE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configAngle.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configAngle.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configAngle.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configAngle.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_LINE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configLine.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configLine.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configLine.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configLine.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_RECT");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configRect.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configRect.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configRect.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configRect.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_ELLIPSE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configEllipse.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configEllipse.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configEllipse.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configEllipse.m_nFontSizeFactor = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("ANNOT_POLYGON");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configPolygon.m_crPen = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_COLOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configPolygon.m_crFont = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("PEN_WIDTH"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configPolygon.m_nPenWidth = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));     strcpy(strValue, pElementSub->Attribute("FONT_SIZE_FACTOR"));
		strTemp = UTF82W_EX(strValue);          	m_AD.m_configPolygon.m_nFontSizeFactor = _tstoi(strTemp);
	}
}

void CUserProfile::LoadWD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("WORKLIST_DATA");
	CStringA strTempA;	CString  strTemp;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("WORKLIST_FONT");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("NAME"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_strWorklistFont = L"Tahoma" : m_WD.m_strWorklistFont = strTemp;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SIZE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nWorklistFontSize = WorklistDefaultFontSize : m_WD.m_nWorklistFontSize = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("ROW_HEIGHT"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nDefaultRawHeight = m_WD.m_nDefaultRawHeight : m_WD.m_nDefaultRawHeight = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_VERTICAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleV = m_WD.m_nGridStyleV : m_WD.m_nGridStyleV = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_HORIZONTAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleH = m_WD.m_nGridStyleH : m_WD.m_nGridStyleH = _tstoi(strTemp);


	}

	pElementSub = pElement->FirstChildElement("MWL_FONT");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("NAME"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_strMWLFont = L"Tahoma" : m_WD.m_strMWLFont = strTemp;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SIZE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nMWLFontSize = WorklistDefaultFontSize : m_WD.m_nMWLFontSize = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("ROW_HEIGHT"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nDefaultRawHeightMWL = m_WD.m_nDefaultRawHeightMWL : m_WD.m_nDefaultRawHeightMWL = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_VERTICAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleVMWL = m_WD.m_nGridStyleVMWL : m_WD.m_nGridStyleVMWL = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_HORIZONTAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleHMWL = m_WD.m_nGridStyleHMWL : m_WD.m_nGridStyleHMWL = _tstoi(strTemp);
	}

	pElementSub = pElement->FirstChildElement("EDIT_FONT");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("NAME"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_strEditFont = L"Tahoma" : m_WD.m_strEditFont = strTemp;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SIZE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nEditFontSize = WorklistDefaultFontSize : m_WD.m_nEditFontSize = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("ROW_HEIGHT"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nDefaultRawHeightEdit = m_WD.m_nDefaultRawHeightEdit : m_WD.m_nDefaultRawHeightEdit = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_VERTICAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleVEdit = m_WD.m_nGridStyleVEdit : m_WD.m_nGridStyleVEdit = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("GRID_TYPE_HORIZONTAL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nGridStyleHEdit = m_WD.m_nGridStyleHEdit : m_WD.m_nGridStyleHEdit = _tstoi(strTemp);
	}	
	pElementSub = pElement->FirstChildElement("CLOSE_WORKLIST");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_bCloseWlsWhenOpen = TRUE : (strTemp == L"T"? m_WD.m_bCloseWlsWhenOpen = TRUE : m_WD.m_bCloseWlsWhenOpen = FALSE) ;
	}
	pElementSub = pElement->FirstChildElement("SEARCH");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("LIMIT"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nSearchLimit = 0 : m_WD.m_nSearchLimit = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("LEVEL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nSearchLevel = 0 : m_WD.m_nSearchLevel = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("DURATIION"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nSearchDuration = 0 : m_WD.m_nSearchDuration = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("AUTO_REFRESH");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("UNIWORKLIST"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nUniWlsAutoRefresh = 0 : m_WD.m_nUniWlsAutoRefresh = _tstoi(strTemp);

		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("MWL"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_nMWLAutoRefresh = 0 : m_WD.m_nMWLAutoRefresh = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("DEFAULT_WORKLIST");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		m_WD.m_nDefaultWorklist = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("BLOCK_REGISTER_MWL");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_WD.m_bBlockRegisterMWL = TRUE : (strTemp == L"T" ? m_WD.m_bBlockRegisterMWL = TRUE : m_WD.m_bBlockRegisterMWL = FALSE);
	}
}

void CUserProfile::LoadVD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("VIEWER");
	CStringA strTempA;
	CString  strTemp;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("MARKING_GRAY_LEVEL");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() > 0)
		{
			m_VD.m_nMarkingGrayLevel = _tstoi(strTemp);
		}
		else
			m_VD.m_nMarkingGrayLevel = 32765;
	}
	pElementSub = pElement->FirstChildElement("MARKING_SIZE_X");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() > 0)
		{
			m_VD.m_nMarkingSizeX = _tstoi(strTemp);
		}
		else
			m_VD.m_nMarkingSizeX = 100;
	}
	pElementSub = pElement->FirstChildElement("MARKING_SIZE_Y");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() > 0)
		{
			m_VD.m_nMarkingSizeY = _tstoi(strTemp);
		}
		else
			m_VD.m_nMarkingSizeY = 100;
	}
	pElementSub = pElement->FirstChildElement("CROP_ALL");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp == L"T") m_VD.m_bCropAll = TRUE;
		else m_VD.m_bCropAll = FALSE;
	}
	pElementSub = pElement->FirstChildElement("CROP_SIZE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		m_VD.m_strCropSize = strTemp;
	}
	pElementSub = pElement->FirstChildElement("MARKING_POSITION");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() >= 0)
		{
			m_VD.m_nDefaultMarkingPos = _tstoi(strTemp);
		}
	}
	pElementSub = pElement->FirstChildElement("MARKING_POSITION2");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() >= 0)
		{
			m_VD.m_nDefaultMarkingPos2 = _tstoi(strTemp);
		}
	}

	pElementSub = pElement->FirstChildElement("SET_DETECTOR_WHEN_STUDY_TAB_CLICK");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp == L"T") m_VD.m_bSetDetWhenStudyTabClick = TRUE;
		else m_VD.m_bSetDetWhenStudyTabClick = FALSE;
	}

	pElementSub = pElement->FirstChildElement("WRITE_CAL_RAW_ONLY");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp == L"T") m_VD.m_bWriteCalRawOnly = TRUE;
		else m_VD.m_bWriteCalRawOnly = FALSE;
	}

	pElementSub = pElement->FirstChildElement("DEL_RAW_WHEN_PRO_CLOSE");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp == L"T") m_VD.m_bDelRawWhenProClose = TRUE;
		else m_VD.m_bDelRawWhenProClose = FALSE;
	}

	pElementSub = pElement->FirstChildElement("KEEP_RAW_NUM");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp.GetLength() > 0)
		{
			m_VD.m_nKeepRawNum = _tstoi(strTemp);
		}
		else
			m_VD.m_nKeepRawNum = 1000;
	}

}

void CUserProfile::LoadID(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	tinyxml2::XMLElement * pElementSubSub = NULL;
	const tinyxml2::XMLAttribute* pAtt = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("IMAGE_PROCESSING_DATA");
	CStringA strTempA;	CString  strTemp;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("ENHANCEMENT_CONF_NO");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
	}

	pElementSub = pElement->FirstChildElement("ENHANCEMENT_CONF");
	int nSize = _tstoi(strTemp);
	CStringA str;
	CString strAlias, strFreqStart, strFreqEnd, strGradient, strWidth, strHeight;
	CString strMedian, strAverage, strLatitude, strShiftLK, strDRC, strDRCStr, strContrast, strGamma, strCLAHE, strSharpening, strBandPassReject, strProc, strMask;
	CString strUse, strLKType, strGridAlias;
	CString strRescale, strMSE, strMSEDepth, strBrightness, strSharpenStrength, strPositioning, strMarkingIndex, strMarkingPos, strDetIndex, strAutoMakingPos, strAutoPositioningIndex;
	CString strAutoCropSize;

	for (int i = 0; i < nSize; i++)
	{
		str.Format("ENHANCEMENT_INFO_%d", i);
		pElementSubSub = pElementSub->FirstChildElement(str);
		if (pElementSubSub != NULL)
		{
			CEnhanceDataSet* EDataset = new CEnhanceDataSet;
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("ALIAS");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strAlias = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue));	pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("PROC");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strProc = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MEDIAN");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMedian = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("AVERAGE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strAverage = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue));  pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("LK_TYPE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strLKType = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue));  pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("LATITUDE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strLatitude = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("SHIFTLK");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strShiftLK = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("DRC");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strDRC = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("DRC_STR");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strDRCStr = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("WIDTH");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strWidth = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("HEIGHT");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strHeight = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("FREQ_START");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strFreqStart = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("FREQ_STRENGTH");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strFreqEnd = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("GRADIENT");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strGradient = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("BAND_PASS_REJECT");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strBandPassReject = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("CONTRAST");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strContrast = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("GAMMA");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strGamma = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("CLAHE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strCLAHE = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("SHARPENING");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strSharpening = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("USE_LIST");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strUse = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("GRID_ALIAS");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strGridAlias = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("RESCALE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strRescale = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MASK");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMask = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MSE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMSE = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MSE_DEPTH");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMSEDepth = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("BRIGHTNESS");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strBrightness = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("SHARPEN_STRENGTH");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strSharpenStrength = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("POSITIONING");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strPositioning = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MARKING_INDEX");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMarkingIndex = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("MARKING_POS");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strMarkingPos = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("DET_INDEX");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strDetIndex = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("AUTO_MARKING_POS");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strAutoMakingPos = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("AUTO_POSITIONING_INDEX");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strAutoPositioningIndex = UTF82W_EX(strValue);
			}
			ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
			pAtt = pElementSubSub->FindAttribute("AUTO_CROP_SIZE");
			if (pAtt != NULL) {
				strcpy(strValue, pAtt->Value());
				strAutoCropSize = UTF82W_EX(strValue);
			}

			EDataset->strAlias = strAlias;
			EDataset->strGridAlias = strGridAlias;
			EDataset->strProc = strProc;
			EDataset->strMedian = strMedian;
			EDataset->strAverage = strAverage;
			EDataset->nLKType = _tstoi(strLKType);
			EDataset->strLatitude = strLatitude;
			EDataset->strShiftLookup = strShiftLK;
			EDataset->strDRC = strDRC;
			EDataset->strDRCStrength = strDRCStr;

			EDataset->strWidth = strWidth;
			EDataset->strHeight = strHeight;
			EDataset->strFreqStart = strFreqStart;
			EDataset->strFreqEnd = strFreqEnd;
			EDataset->strGradient = strGradient;
			EDataset->nBandPassReject = _tstoi(strBandPassReject);

			EDataset->strContrast = strContrast;
			EDataset->strGamma = strGamma;
			EDataset->strCLAHE = strCLAHE;
			EDataset->strSharpening = strSharpening;
			EDataset->ApplyUseList(strUse);

			EDataset->strRescale = strRescale;
			EDataset->strMask = strMask;

			EDataset->strMSE = strMSE;
			EDataset->strMSEDepth = strMSEDepth;
			EDataset->strBrightness = strBrightness;
			EDataset->strSharpenStrength = strSharpenStrength;
			EDataset->ApplyPositioning(strPositioning);
			EDataset->SetEnhanceFilterOption();
			EDataset->nMarkingIndex = _tstoi(strMarkingIndex);
			EDataset->ApplyMarkingPos(strMarkingPos);
			EDataset->nDetIndex = _tstoi(strDetIndex);
			EDataset->nAutoMarkingPos = _tstoi(strAutoMakingPos);
			EDataset->nAutoPositioningIndex = _tstoi(strAutoPositioningIndex);
			EDataset->strAutoCropSize = strAutoCropSize;
			m_ID.m_vIEnhance.push_back(EDataset);
		}
	}

	pElementSub = pElement->FirstChildElement("IMAGE_CROP");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("CROP_TYPE"));
		strTemp = UTF82W_EX(strValue);
		m_ID.m_nCrop = _tstoi(strTemp);
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("CROP_LINE_WIDTH"));
		strTemp = UTF82W_EX(strValue);
		m_ID.m_nCropHeight = m_ID.m_nCropWidth = _tstoi(strTemp);
	}
	strTemp.Empty();
	pElementSub = pElement->FirstChildElement("GRID_FILTER_CONF_NO");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
	}

	pElementSub = pElement->FirstChildElement("GRID_FILTER_CONF");
	if (pElementSub != NULL)
	{
		nSize = _tstoi(strTemp);

		for (int i = 0; i < nSize; i++)
		{
			str.Format("GRID_INFO_%d", i);
			pElementSubSub = pElementSub->FirstChildElement(str);
			if (pElementSubSub != NULL)
			{
				CIGridFilter gf;
				ZeroMemory(strValue, sizeof(strValue)); pAtt = NULL;
				pAtt = pElementSubSub->FindAttribute("ALIAS");
				if (pAtt != NULL) {
					strcpy(strValue, pAtt->Value());
					gf.strAlias = UTF82W_EX(strValue);
				}
				ZeroMemory(strValue, sizeof(strValue));	pAtt = NULL;
				pAtt = pElementSubSub->FindAttribute("POS_X");
				if (pAtt != NULL) {
					strcpy(strValue, pAtt->Value());
					gf.strPosX = UTF82W_EX(strValue);
				}
				ZeroMemory(strValue, sizeof(strValue));	pAtt = NULL;
				pAtt = pElementSubSub->FindAttribute("POS_Y");
				if (pAtt != NULL) {
					strcpy(strValue, pAtt->Value());
					gf.strPosY = UTF82W_EX(strValue);
				}
				ZeroMemory(strValue, sizeof(strValue));	pAtt = NULL;
				pAtt = pElementSubSub->FindAttribute("RADIUS");
				if (pAtt != NULL) {
					strcpy(strValue, pAtt->Value());
					gf.strRadius = UTF82W_EX(strValue);
				}
				CString strTrace;
				//strTrace.Format(L"GridFilter Index: %s - Alias:%s, PosX:%s, PosY:%s, Radius:%s\n", str, gf.strAlias, gf.strPosX, gf.strPosY, gf.strRadius);
				//UniTrace(strTrace);
				pBox->m_pGridFilter->AddFilter(gf);
			}
		}
	}
	pElementSub = pElement->FirstChildElement("BIT_DEPTH_RESCALE");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		
		m_ID.m_nBitDepthRescale = _tstoi(strTemp);
	}

	pElementSub = pElement->FirstChildElement("USE_ROUGH_85LINE_GRID_FILTER");
	if (pElementSub != nullptr)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		if (strTemp == L"T") m_ID.m_bUseRough85LineGridFilter = TRUE;
		else m_ID.m_bUseRough85LineGridFilter = FALSE;
	}
	pElementSub = pElement->FirstChildElement("BOOST_FILTER_CREATION");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);

		m_ID.m_nBoostFilterCreation = _tstoi(strTemp);
	}
}

void CUserProfile::LoadND(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	pElement = pRoot->FirstChildElement("USER_PROFILE");
	pElement = pElement->FirstChildElement("NETWORK_DATA");
	CStringA strTempA;	CString  strTemp;
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	pElementSub = pElement->FirstChildElement("NETWORK_INFO");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("IP_ADDR"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_ND.m_Net.m_strHostname = L"127.0.0.1" : m_ND.m_Net.m_strHostname = strTemp;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("AET"));
		strTemp = UTF82W_EX(strValue);
#ifdef VISION_MAKER
		strTemp == L"" ? m_ND.m_Net.m_strAETitle = L"VISIONMAKER" : m_ND.m_Net.m_strAETitle = strTemp;
#else
		strTemp == L"" ? m_ND.m_Net.m_strAETitle = L"UNIWORKS" : m_ND.m_Net.m_strAETitle = strTemp;
#endif
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("PORTNO"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"" ? m_ND.m_Net.m_strPortNo = L"1004" : m_ND.m_Net.m_strPortNo = strTemp;
	}
	pElementSub = pElement->FirstChildElement("MWL_SEARCH");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SEARCH_MWL_TITLE_CLICK"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_ND.m_bMWLSearchTitleClick = TRUE : m_ND.m_bMWLSearchTitleClick = FALSE;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SEARCH_MWL_AUTO"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_ND.m_bMWLAutoSearch = TRUE : m_ND.m_bMWLAutoSearch = FALSE;
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("SEARCH_MWL_AUTO_INTERVAL"));
		strTemp = UTF82W_EX(strValue);
		m_ND.m_nMWLSearchInterval = _tstoi(strTemp);
	}
	pElementSub = pElement->FirstChildElement("AUTO_SEND_CLOSE_EXAM");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_ND.m_bAutoSendCloseExam = TRUE : m_ND.m_bAutoSendCloseExam = FALSE;
	}
	pElementSub = pElement->FirstChildElement("SEND_AS_A_SERIES");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_ND.m_bSendAsASeries = TRUE : m_ND.m_bSendAsASeries = FALSE;
	}

	pElementSub = pElement->FirstChildElement("SEND_WHEN_SAVE");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		strTemp == L"T" ? m_ND.m_bSendWhenSave = TRUE : m_ND.m_bSendWhenSave = FALSE;
	}

	pElementSub = pElement->FirstChildElement("DICOM_SEND_INTERVAL");
	if (pElementSub != NULL)
	{
		ZeroMemory(strValue, sizeof(strValue));
		strcpy(strValue, pElementSub->Attribute("VALUE"));
		strTemp = UTF82W_EX(strValue);
		m_ND.m_nDcmSendInterval = _tstoi(strTemp);
	}

	m_ND.LoadSD(pDoc, pElement);
}


void CUserProfile::LoadPD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	UTF8_CONVERSION_EX;
	char strValue[4095];		ZeroMemory(strValue, sizeof(strValue));

	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	tinyxml2::XMLElement * pElementSub = NULL;
	//pElement = pRoot->FirstChildElement("USER_PROFILE");
	//pElement = pElement->FirstChildElement("PROCEDURE_DATA");
	//CStringA strTempA;	CString  strTemp;
	//if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	//pElementSub = pElement->FirstChildElement("PROCDURE_INFO");
	//if (pElementSub != NULL)
	//{
	//	//ZeroMemory(strValue, sizeof(strValue));
	//	//strcpy(strValue, pElementSub->Attribute("IP_ADDR"));
	//	//strTemp = UTF82W_EX(strValue);
	//	//strTemp == L"" ? m_ND.m_Net.m_strHostname = L"127.0.0.1" : m_ND.m_Net.m_strHostname = strTemp;
	//	//ZeroMemory(strValue, sizeof(strValue));
	//	//strcpy(strValue, pElementSub->Attribute("AET"));
	//	//strTemp = UTF82W_EX(strValue);
	//	//strTemp == L"" ? m_ND.m_Net.m_strAETitle = L"UNIWORKS" : m_ND.m_Net.m_strAETitle = strTemp;
	//	//ZeroMemory(strValue, sizeof(strValue));
	//	//strcpy(strValue, pElementSub->Attribute("PORTNO"));
	//	//strTemp = UTF82W_EX(strValue);
	//	//strTemp == L"" ? m_ND.m_Net.m_strPortNo = L"1004" : m_ND.m_Net.m_strPortNo = strTemp;
	//}
}

void CUserProfile::LoadTD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{

}
CStringA CUserProfile::GetMarkStringList()
{
	CString strList, strTemp;
	CStringA strListA;
	for (int i = 0; i < m_arrMarking.GetSize(); i++)
	{
		strTemp = m_arrMarking.GetAt(i);
		strList += strTemp + _T('|');
	}
	strListA = strList;
	return strListA;
}

void CUserProfile::SetMarkArray(CStringA strMarkingList)
{
	CString strList, strTemp1, strTemp2;
	strList = strMarkingList;
	//strList.TrimRight(_T('|'));
	int nOrder = 0, nCount = 0;

	do {
		nOrder = strList.Find('|', 0);
		if (nOrder != -1)
		{
			strTemp1 = strList.Left(nOrder);
			m_arrMarking.Add(strTemp1);
			strTemp2 = strList.Right(strList.GetLength() - nOrder - 1);
			strList = strTemp2;
		}
	} while (nOrder != -1);
}

void CUserProfile::SetPrintImageLayout(int nRow, int nCol)
{
	m_strPrintImageLayout.Format(L"%dX%d", nRow, nCol);
}

void CUserProfile::GetPrintImageLayout(int* nRow, int* nCol)
{
	(*nRow) = 0;	(*nCol) = 0;
	(*nRow) = _tstoi(m_strPrintImageLayout.Left(1));
	(*nCol) = _tstoi(m_strPrintImageLayout.Right(1));
}

BOOL CUserProfile::BuildEnhanceFilter()
{
	int nSize = m_ID.GetSize();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = m_ID.GetEnhanceDataSet(i);
		en->ef->BuildRegisteredFilter();
		Sleep(50);
	}
	return TRUE;
}

CEnhanceDataSet* CUserProfile::GetEnhanceDataSet(CString strAlias)
{
	int nSize = m_ID.m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = m_ID.m_vIEnhance[i];
		if (strAlias == en->strAlias)
		{
			return m_ID.m_vIEnhance[i];
		}
	}
	return NULL;
}

void CConfigNetworkData::SaveSD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleNetworkData)
{
	CString strTemp, strTemp1;
	CStringA strTempA, strTemp1A;

	tinyxml2::XMLElement* elementServerInfo = pDoc->NewElement("SERVER_INFO");
	if (elementServerInfo == NULL) return;
	eleNetworkData->InsertFirstChild(elementServerInfo);

	int nSize = m_vServerInfo.size();
	tinyxml2::XMLElement* elementNo = pDoc->NewElement("SERVER_INFO_COUNT");
	elementNo->SetAttribute("NO", nSize);
	elementServerInfo->InsertEndChild(elementNo);

	CStringA strName, strNo;

	for (int i = 0; i < nSize; i++)
	{
		CNetDestInfo netDest;
		netDest = m_vServerInfo[i];

		strName.Format("SERVER_%d", i);
		tinyxml2::XMLElement* element = pDoc->NewElement(strName.GetBuffer(0));

		strTempA = netDest.m_strAETitle;
		element->SetAttribute("AE_TITLE", strTempA);
		strTempA = netDest.m_strHostname;
		element->SetAttribute("HOSTNAME", strTempA);
		strTempA = netDest.m_strPortNo;
		element->SetAttribute("PORT_NO", strTempA);
		strTempA = netDest.m_bDefaultSend ? "TRUE" : "FALSE";
		element->SetAttribute("DEFAULT_SEND", strTempA);
		strTempA = netDest.m_bDefaultWLS ? "TRUE" : "FALSE";
		element->SetAttribute("DEFAULT_WLS", strTempA);
		elementServerInfo->InsertEndChild(element);
	}
}

void CConfigNetworkData::LoadSD(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleNetworkData)
{
	CString strTemp, strTemp1j, strRow, strCol, strRowCol, strModality;
	CStringA strTempA, strTemp1A;

	if (eleNetworkData == NULL) return;

	tinyxml2::XMLElement* elementServerInfo = eleNetworkData->FirstChildElement("SERVER_INFO");
	if (elementServerInfo == NULL) return;

	tinyxml2::XMLElement* elementNo = elementServerInfo->FirstChildElement("SERVER_INFO_COUNT");
	strTemp = strTempA = elementNo->Attribute("NO");

	int nSize = _tstoi(strTemp);
	CStringA strName, strNo;

	for (int i = 0; i < nSize; i++)
	{
		CNetDestInfo netDest;
		//netDest = m_vDcmSendDest[i];

		strName.Format("SERVER_%d", i);
		tinyxml2::XMLElement* element = elementServerInfo->FirstChildElement(strName);

		if (element == NULL) return;
		strTemp = strTempA = element->Attribute("AE_TITLE");
		netDest.m_strAETitle = strTemp;
		strTemp = strTempA = element->Attribute("HOSTNAME");
		netDest.m_strHostname = strTemp;
		strTemp = strTempA = element->Attribute("PORT_NO");
		netDest.m_strPortNo = strTemp;
		strTemp = strTempA = element->Attribute("DEFAULT_SEND");
		strTemp == "TRUE" ? netDest.m_bDefaultSend = TRUE : netDest.m_bDefaultSend = FALSE;
		strTemp = strTempA = element->Attribute("DEFAULT_WLS");
		strTemp == "TRUE" ? netDest.m_bDefaultWLS = TRUE : netDest.m_bDefaultWLS = FALSE;
		m_vServerInfo.push_back(netDest);
	}
}


void CConfigBasicData::SaveDP(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleBasicData)
{
	CString strTemp, strTemp1;
	CStringA strTempA, strTemp1A;

	tinyxml2::XMLElement* elementDicomPrint = pDoc->NewElement("DICOM_PRINT");
	if (elementDicomPrint == NULL) return;
	eleBasicData->InsertFirstChild(elementDicomPrint);

	int nSize = m_vDcmPrint.size();
	tinyxml2::XMLElement* elementNo = pDoc->NewElement("DICOM_PRINT_SETTING_COUNT");
	elementNo->SetAttribute("NO", nSize);
	elementDicomPrint->InsertEndChild(elementNo);

	CStringA strName, strNo;

	for (int i = 0; i < nSize; i++)
	{
		CDicomPrintSetting dps;
		dps = m_vDcmPrint[i];

		strName.Format("PRINT_%d", i);
		tinyxml2::XMLElement* element = pDoc->NewElement(strName.GetBuffer(0));

		strTempA = dps.m_strAETitle;
		element->SetAttribute("AE_TITLE", strTempA);
		strTempA = dps.m_strHostname;
		element->SetAttribute("HOSTNAME", strTempA);
		strTempA = dps.m_strPortNo;
		element->SetAttribute("PORT_NO", strTempA);

		strNo.Format("%d", dps.m_bSmoothImage);
		element->SetAttribute("SMOOTH", strNo);
		strNo.Format("%d", dps.m_bSupport12Bit);
		element->SetAttribute("USE_12BIT", strNo);
		strNo.Format("%d", dps.m_bSupportCrop);
		element->SetAttribute("CROP", strNo);
		strNo.Format("%d", dps.m_bSupportImage);
		element->SetAttribute("IMAGE", strNo); // support image
		strNo.Format("%d", dps.m_bSupportTrim);
		element->SetAttribute("TRIM", strNo);
		strNo.Format("%d", dps.m_nBorderDensity);
		element->SetAttribute("BORDER_DENSITY", strNo);
		strNo.Format("%d", dps.m_nDestination);
		element->SetAttribute("DESTINATION", strNo);
		strNo.Format("%d", dps.m_nDispFormat);
		element->SetAttribute("DISP_FORMAT", strNo);
		strNo.Format("%d", dps.m_nDispFormat2);
		element->SetAttribute("DISP_FORMAT2", strNo);
		strNo.Format("%d", dps.m_nEmptyImageDensity);
		element->SetAttribute("EMPTY_IMAGE_DENSITY", strNo);
		strNo.Format("%d", dps.m_nMagnification);
		element->SetAttribute("MAGNIFICATION", strNo);
		strNo.Format("%d", dps.m_nMediumType);
		element->SetAttribute("MEDIUM_TYPE", strNo);
		strNo.Format("%d", dps.m_nMinDensity);
		element->SetAttribute("MIN_DENSITY", strNo);
		strNo.Format("%d", dps.m_nMaxDensity);
		element->SetAttribute("MAX_DENSITY", strNo);
		strNo.Format("%d", dps.m_nNoOfCopy);
		element->SetAttribute("NO_OF_COPY", strNo);
		strNo.Format("%d", dps.m_nPriority);
		element->SetAttribute("PRIORITY", strNo);
		strNo.Format("%d", dps.m_nResolutionID);
		element->SetAttribute("RESOLUTION_ID", strNo);
		strNo.Format("%d", dps.m_nSizeOfMedia);
		element->SetAttribute("SIZE_OF_MEDIA", strNo);
		strNo.Format("%d", dps.m_nOrientation);
		element->SetAttribute("ORIENTATION", strNo);

		elementDicomPrint->InsertEndChild(element);
	}
}

void CConfigBasicData::LoadDP(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLElement* eleBasicData)
{
	CString strTemp, strTemp1j, strRow, strCol, strRowCol, strModality;
	CStringA strTempA, strTemp1A;

	if (eleBasicData == NULL) return;

	tinyxml2::XMLElement* elementDcmPrint = eleBasicData->FirstChildElement("DICOM_PRINT");

	if (elementDcmPrint == NULL) return;
	tinyxml2::XMLElement* elementDcmPrintSetting = elementDcmPrint->FirstChildElement("DICOM_PRINT_SETTING_COUNT");
	strTemp = strTempA = elementDcmPrintSetting->Attribute("NO");

	int nSize = _tstoi(strTemp);
	CStringA strName, strNo;

	for (int i = 0; i < nSize; i++)
	{
		CDicomPrintSetting dps;
		//dps = m_vDcmPrint[i];

		strName.Format("PRINT_%d", i);
		tinyxml2::XMLElement* element = elementDcmPrint->FirstChildElement(strName);

		if (element == NULL) return;
		strTemp = strTempA = element->Attribute("AE_TITLE");
		dps.m_strAETitle = strTemp;
		strTemp = strTempA = element->Attribute("HOSTNAME");
		dps.m_strHostname = strTemp;
		strTemp = strTempA = element->Attribute("PORT_NO");
		dps.m_strPortNo = strTemp;

		strTemp = strTempA = element->Attribute("SMOOTH");
		if (strTemp == L"1") dps.m_bSmoothImage = TRUE; else dps.m_bSmoothImage = FALSE;
		strTemp = strTempA = element->Attribute("USE_12BIT");
		if (strTemp == L"1") dps.m_bSupport12Bit = TRUE; else dps.m_bSupport12Bit = FALSE;
		strTemp = strTempA = element->Attribute("CROP");
		if (strTemp == L"1") dps.m_bSupportCrop = TRUE; else dps.m_bSupportCrop = FALSE;
		strTemp = strTempA = element->Attribute("IMAGE");
		if (strTemp == L"1") dps.m_bSupportImage = TRUE; else dps.m_bSupportImage = FALSE;
		strTemp = strTempA = element->Attribute("TRIM");
		if (strTemp == L"1") dps.m_bSupportTrim = TRUE; else dps.m_bSupportTrim = FALSE;

		strTemp = strTempA = element->Attribute("BORDER_DENSITY");
		dps.m_nBorderDensity = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("DESTINATION");
		dps.m_nDestination = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("DISP_FORMAT");
		dps.m_nDispFormat = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("DISP_FORMAT2");
		dps.m_nDispFormat2 = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("EMPTY_IMAGE_DENSITY");
		dps.m_nEmptyImageDensity = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("MAGNIFICATION");
		dps.m_nMagnification = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("MEDIUM_TYPE");
		dps.m_nMediumType = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("MIN_DENSITY");
		dps.m_nMinDensity = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("MAX_DENSITY");
		dps.m_nMaxDensity = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("NO_OF_COPY");
		dps.m_nNoOfCopy = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("PRIORITY");
		dps.m_nPriority = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("RESOLUTION_ID");
		dps.m_nResolutionID = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("SIZE_OF_MEDIA");
		dps.m_nSizeOfMedia = _tstoi(strTemp);
		strTemp = strTempA = element->Attribute("ORIENTATION");
		dps.m_nOrientation = _tstoi(strTemp);

		m_vDcmPrint.push_back(dps);
	}
}

CEnhanceDataSet* CConfigImageProcessData::GetEnhanceDataSet(CString strAlias)
{
	int nSize = m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = m_vIEnhance[i];
		if (strAlias == en->strAlias)
		{
			return m_vIEnhance[i];
		}
	}
	return NULL;
}
CEnhanceDataSet* CConfigImageProcessData::GetEnhanceDataSet(int nIndex)
{
	CEnhanceDataSet* pEn = NULL;
	int nSize = m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		if (nIndex == i)
		{
			pEn = m_vIEnhance[i];
			break;
		}
	}
	return pEn;
}

int CConfigImageProcessData::GetEnhanceDataSetIndex(CString strAlias)
{
	int nSize = m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = m_vIEnhance[i];
		if (strAlias == en->strAlias)
		{
			return i;
		}
	}
	return -1;
}

CEnhanceDataSet::CEnhanceDataSet() {
	strAlias = L"Default";

	strMedian = L"1";
	strAverage = L"1";
	strLatitude = L"0";
	strShiftLookup = L"0";
	strDRC = L"10";
	strDRCStrength = L"2";

	strFreqStart = L"60";
	strFreqEnd = L"1";
	strGradient = L"2";
	strWidth = L"3072";
	strHeight = L"3072";
	nBandPassReject = 0;
	nLKType = 0;
	strContrast = L"1";
	strGamma = L"1";
	strCLAHE = L"5";
	strCLAHEBox = L"3";
	strSharpening = L"1";
	strSharpenStrength = L"1";

	strMSE = L"3";
	strMSEDepth = L"2";
	strProc = L"";
	strBrightness = L"0";
	strRescale = L"50";
	strMask = L"40";
	//bUseMedian = FALSE;
	//bUseAverage = FALSE;
	//bUseLookup = FALSE;
	//bUseDRC = FALSE;
	//bUseFFT = FALSE;
	//bUseContrast = FALSE;
	//bUseGamma = FALSE;
	//bUseClahe = FALSE;
	//bUseSharpening = FALSE;
	//bUseRescale = FALSE;
	//bUseGrid = FALSE;
	//bUseMSE = FALSE;
	//bUseBrightness = FALSE;
	ef = NULL;

	ef = new CIEnhanceFilter(this);

	bAutoFlip = FALSE, bAutoReverse = FALSE, bAutoRotate = FALSE, bAutoRotateC = FALSE;
	nMarkingIndex = 0;
	nDetIndex = 0;
	nAutoMarkingPos = 0;
	nAutoPositioningIndex = 0;

	for (int i = 0; i < NumOfUseIP; i++)
	{
		bUse[i] = FALSE;
	}
};
CEnhanceDataSet::~CEnhanceDataSet() 
{
	if (ef != NULL)
	{
		ef->Clean();
		delete ef;
	}
}
CString CEnhanceDataSet::BuildUseList()
{
	CString strReturn;
	//bUseMedian ?		strReturn += L"T|" : strReturn += L"F|";
	//bUseAverage ?	strReturn += L"T|" : strReturn += L"F|";
	//bUseLookup ?		strReturn += L"T|" : strReturn += L"F|";
	//bUseDRC ?			strReturn += L"T|" : strReturn += L"F|";
	//bUseFFT ?			strReturn += L"T|" : strReturn += L"F|";
	//bUseContrast ?	strReturn += L"T|" : strReturn += L"F|";
	//bUseGamma ?	strReturn += L"T|" : strReturn += L"F|";
	//bUseClahe ?		strReturn += L"T|" : strReturn += L"F|";
	//bUseSharpening ? strReturn += L"T|" : strReturn += L"F|";
	//bUseRescale ? strReturn += L"T|" : strReturn += L"F|";
	//bUseGrid ? strReturn += L"T|" : strReturn += L"F|";
	//bUseMSE ? strReturn += L"T|" : strReturn += L"F|";
	//bUseBrightness ? strReturn += L"T|" : strReturn += L"F|";

	for (int i = 0; i < NumOfUseIP; i++)
	{
		bUse[i] ? strReturn += L"T|" : strReturn += L"F|";
	}
	return  strReturn;
}
void CEnhanceDataSet::ApplyUseList(CString strUse)
{
	CStringArray arrTemp;
	if (strUse.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		strPos = strUse;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);

		int nNum = arrTemp.GetCount();
		for (int i = 0; i < nNum; i++)
		{
			bUse[i] = (arrTemp[i] == L"T") ? TRUE : FALSE;
		}
		//bUseMedian = (arrTemp[0] == L"T") ? TRUE : FALSE;
		//bUseAverage = (arrTemp[1] == L"T") ? TRUE : FALSE;
		//bUseLookup = (arrTemp[2] == L"T") ? TRUE : FALSE;
		//bUseDRC = (arrTemp[3] == L"T") ? TRUE : FALSE;
		//bUseFFT = (arrTemp[4] == L"T") ? TRUE : FALSE;
		//bUseContrast = (arrTemp[5] == L"T") ? TRUE : FALSE;
		//bUseGamma = (arrTemp[6] == L"T") ? TRUE : FALSE;
		//bUseClahe = (arrTemp[7] == L"T") ? TRUE : FALSE;
		//bUseSharpening = (arrTemp[8] == L"T") ? TRUE : FALSE;
		//bUseRescale = (arrTemp[9] == L"T") ? TRUE : FALSE;
		//bUseGrid = (arrTemp[10] == L"T") ? TRUE : FALSE;
		//bUseMSE = (arrTemp[11] == L"T") ? TRUE : FALSE;
		//bUseBrightness = (arrTemp[12] == L"T") ? TRUE : FALSE;
		arrTemp.RemoveAll();
	}
}
BOOL CEnhanceDataSet::IsProcExist(CString strProcExist)
{
	CString strTemp;
	CStringArray arrTemp;
	if (strProcExist.Find('|', 0) < 0)
	{
		strProcExist += L"|";
	}if (strProc.GetLength() < 1)
	{
		strProc = L"DEFAULT";
	}
	if (strProc.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		if (strProc.Find('|', 0) < 0)
		{
			strProc += L"|";
		}
		strPos = strProc;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);

		strProcExist = strProcExist.Left(strProcExist.GetLength() - 1);
		
		int nSize = arrTemp.GetSize();
		for (int i = 0; i < nSize; i++)
		{
			strTemp = arrTemp[i];
			if (strTemp.MakeUpper() == strProcExist.MakeUpper())
			{
				
				return TRUE;
			}
		}
	}
	return FALSE;
}

void CEnhanceDataSet::GetAssignedProcList(CStringArray& arrProc)
{
	if (strProc.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		if (strProc.Find('|', 0) < 0)
		{
			strProc += L"|";
		}
		strPos = strProc;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrProc.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
	}
}

BOOL CEnhanceDataSet::IsAliasExist(CString strAliasExist)
{
	if (strAlias.MakeUpper() == strAliasExist.MakeUpper())
	{
		return TRUE;
	}
	return FALSE;
}

CEnhanceDataSet& CEnhanceDataSet::operator=(const CEnhanceDataSet& en)
{
	if (this == &en) return *this;
	this->strAlias = en.strAlias;
	this->strGridAlias = en.strGridAlias;

	this->strMedian = en.strMedian;
	this->strAverage = en.strAverage;
	this->nLKType = en.nLKType;
	this->strLatitude.Format(L"%s", en.strLatitude);
	this->strShiftLookup.Format(L"%s", en.strShiftLookup);
	this->strDRC.Format(L"%s", en.strDRC);
	this->strDRCStrength.Format(L"%s", en.strDRCStrength);

	this->strWidth = en.strWidth;
	this->strHeight = en.strHeight;
	this->strFreqStart = en.strFreqStart;
	this->strFreqEnd = en.strFreqEnd;
	this->strGradient = en.strGradient;
	this->nBandPassReject = en.nBandPassReject;

	this->strContrast.Format(L"%s", en.strContrast);
	this->strGamma.Format(L"%s", en.strGamma);
	this->strCLAHE.Format(L"%s", en.strCLAHE);
	this->strCLAHEBox.Format(L"%s", en.strCLAHEBox);
	this->strSharpening.Format(L"%s", en.strSharpening);
	this->strSharpenStrength = en.strSharpenStrength;

	this->strProc.Format(L"%s", en.strProc);
	this->strMSE = en.strMSE;
	this->strMSEDepth = en.strMSEDepth;
	this->strBrightness = en.strBrightness;
	this->strMask = en.strMask;

	this->bAutoFlip = en.bAutoFlip;
	this->bAutoReverse = en.bAutoReverse;
	this->bAutoRotate = en.bAutoRotate;
	this->bAutoRotateC = en.bAutoRotateC;
	this->nMarkingIndex = en.nMarkingIndex;
	this->nDetIndex = en.nDetIndex;
	this->nAutoMarkingPos = en.nAutoMarkingPos;
	this->nAutoPositioningIndex = en.nAutoPositioningIndex;
	this->strAutoCropSize = en.strAutoCropSize;

	for (int i = 0; i < NumOfUseIP; i++)
	{
		bUse[i] = en.bUse[i];
	}

	//bUseMedian = en.bUseMedian;
	//bUseAverage = en.bUseAverage;
	//bUseLookup = en.bUseLookup;
	//bUseDRC = en.bUseDRC;
	//bUseFFT = en.bUseFFT;
	//bUseContrast = en.bUseContrast;
	//bUseGamma = en.bUseGamma;
	//bUseClahe = en.bUseClahe;
	//bUseSharpening = en.bUseSharpening;
	//bUseRescale = en.bUseRescale;
	//bUseGrid = en.bUseGrid;
	//bUseMSE = en.bUseMSE;
	//bUseBrightness = en.bUseBrightness;
	return *this;
}

void CEnhanceDataSet::Clear() {
	strAlias = L"DEFAULT";
	strFreqStart = L"60";
	strFreqEnd = L"1";
	strGradient = L"2";
	strWidth = L"3072";
	strHeight = L"3072";
	nBandPassReject = 0;
	nLKType = 0;
	strMedian = L"1";
	strAverage = L"1";
	strLatitude = L"0";
	strShiftLookup = L"0";
	strDRC = L"10";
	strDRCStrength = L"2";
	strContrast = L"1";
	strGamma = L"1";
	strCLAHE = L"5";
	strCLAHEBox = L"3";
	strSharpening = L"1";
	strSharpenStrength = L"1";
	strProc = L"";
	strGridAlias = L"";
	strRescale = L"";
	strMSE = L"3";
	strMSEDepth = L"2";
	strBrightness = L"50";
	//bUseMedian = FALSE;
	//bUseAverage = FALSE;
	//bUseLookup = FALSE;
	//bUseDRC = FALSE;
	//bUseFFT = FALSE;
	//bUseContrast = FALSE;
	//bUseGamma = FALSE;
	//bUseClahe = FALSE;
	//bUseSharpening = FALSE;
	//bUseRescale = FALSE;
	//bUseGrid = FALSE;
	//bUseMSE = FALSE;
	//bUseBrightness = FALSE;
	for (int i = 0; i < NumOfUseIP; i++)
	{
		bUse[i] = FALSE;
	}
};

BOOL CEnhanceDataSet::IsSameOption(CEnhanceDataSet& en)
{
		if (strFreqStart == en.strFreqStart		&&
			strGradient == en.strGradient		&&
			strHeight == en.strHeight				&&
			strWidth == en.strWidth	&&
			strFreqEnd == en.strFreqEnd
			)
		{
			return TRUE;
		}
		else
			return FALSE;
}

void CEnhanceDataSet::SetEnhanceFilterOption()
{
	if (ef != NULL)
	{
		ef->SetParameters(_tstoi(strWidth), 
			_tstoi(strHeight), 
			_tstoi(strFreqStart), 
			_tstoi(strFreqEnd), 
			_tstoi(strGradient)
		);
	}
}

CString CEnhanceDataSet::BuildPositioning()
{
	CString strReturn;

	bAutoFlip ? strReturn += L"T" : strReturn += L"F";
	bAutoReverse ? strReturn += L"T" : strReturn += L"F";
	bAutoRotate ? strReturn += L"T" : strReturn += L"F";
	bAutoRotateC ? strReturn += L"T" : strReturn += L"F";

	return strReturn;
}

void CEnhanceDataSet::ApplyPositioning(CString strPositioning)
{
	CString strTemp;

	strTemp = strPositioning.Mid(0, 1);
	strTemp == L"T" ? bAutoFlip = TRUE : bAutoFlip = FALSE;

	strTemp = strPositioning.Mid(1, 1);
	strTemp == L"T" ? bAutoReverse = TRUE : bAutoReverse = FALSE;

	strTemp = strPositioning.Mid(2, 1);
	strTemp == L"T" ? bAutoRotate = TRUE : bAutoRotate = FALSE;

	strTemp = strPositioning.Mid(3, 1);
	strTemp == L"T" ? bAutoRotateC = TRUE : bAutoRotateC = FALSE;
}

CString CEnhanceDataSet::BuildRect(CRect rtPos)
{
	CString strRect;

	strRect.Format(L"%d|%d|%d|%d|", rtPos.left, rtPos.top, rtPos.right, rtPos.bottom);
	
	return strRect;
}

void CEnhanceDataSet::ApplyMarkingPos(CString strMarkingPos)
{
	if (strMarkingPos.GetLength() > 0)
	{
		CStringArray arrMarkingPos;
		CString strPos, strTemp1, strTemp2;
		if (strMarkingPos.Find('|', 0) < 0)
		{
			strMarkingPos += L"|";
		}
		if (strMarkingPos.Right(1) != L'|')
		{
			strMarkingPos += L"|";
		}
		strPos = strMarkingPos;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrMarkingPos.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
		if (arrMarkingPos.GetCount() == 4)
		{
			rtMarkingPos.SetRect(_tstoi(arrMarkingPos[0]), _tstoi(arrMarkingPos[1]), _tstoi(arrMarkingPos[2]), _tstoi(arrMarkingPos[3]));
		}
		arrMarkingPos.RemoveAll();
	}
}