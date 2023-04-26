// ConfigDetectorDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigDetectorDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "DLGDXD.h"
#include "DHAD.h"
#include "DRYDXD.h"
#include "DFutuRayDXD.h"

// CConfigDetectorDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigDetectorDlg, CDialogEx)

CConfigDetectorDlg::CConfigDetectorDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_DETECTOR, pParent)
{
	m_pDetectorManager = NULL;
}

CConfigDetectorDlg::~CConfigDetectorDlg()
{
}

void CConfigDetectorDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CConfigDetectorDlg, CDialogEx)
	//{{AFX_MSG_MAP(CConfigDetectorDlg)
	ON_NOTIFY(TVN_GETDISPINFO, IDC_LIST_OPTIONS, OnGetdispinfoListOptions)
	ON_NOTIFY(TVN_SELCHANGED, IDC_LIST_OPTIONS, OnSelchangedListOptions)
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()


// CConfigDetectorDlg 메시지 처리기입니다.


BOOL CConfigDetectorDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	if (LoadDetectorProfile() == FALSE)
	{
		AfxMessageBox(L"Loading Detector Profile Fail.  Please check the DetectorProfile.xml");
		return FALSE;
	}

	m_wndProperties.SubclassDlgItem(IDC_LIST_OPTIONS, this);
	GetDlgItem(IDC_WORKSPACE)->GetWindowRect(m_rcWorkspace);
	//m_rcWorkspace.bottom += 80;
	ScreenToClient(m_rcWorkspace);

	HTREEITEM hItemLGDXD = m_wndProperties.InsertItem(_T("LGDXD"), I_IMAGECALLBACK, I_IMAGECALLBACK);

	CreateGridLGDXD1(hItemLGDXD);
	CreateGridLGDXD2(hItemLGDXD);
	CreateGridLGDXD3(hItemLGDXD);

	HTREEITEM hItemHAD = m_wndProperties.InsertItem(_T("HAD"), I_IMAGECALLBACK, I_IMAGECALLBACK);

	CreateGridHAD1(hItemHAD);
	CreateGridHAD2(hItemHAD);
	CreateGridHAD3(hItemHAD);

	HTREEITEM hItemRAY = m_wndProperties.InsertItem(_T("RAYENCE"), I_IMAGECALLBACK, I_IMAGECALLBACK);

	CreateGridRAY1(hItemRAY);
	CreateGridRAY2(hItemRAY);
	CreateGridRAY3(hItemRAY);

	HTREEITEM hItemFutuRayDXD = m_wndProperties.InsertItem(_T("FUTURAYTEC"), I_IMAGECALLBACK, I_IMAGECALLBACK);

	CreateGridFutuRay1(hItemFutuRayDXD);
	CreateGridFutuRay2(hItemFutuRayDXD);
	CreateGridFutuRay3(hItemFutuRayDXD);


	m_pSelected = &m_wndGridLGDXD1;

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CConfigDetectorDlg::CreateGridLGDXD1(HTREEITEM hItemCategory)
{
	CDLGDXD* pLGDXD = NULL;
	pLGDXD = (CDLGDXD*)m_pDetectorManager->GetDetector(0);

	m_wndGridLGDXD1.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridLGDXD1.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pLGDXD->m_bUse, &pLGDXD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pLGDXD->m_strAlias, &pLGDXD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pLGDXD->m_strDetectorManufacturerModelName, &pLGDXD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pLGDXD->m_strDetectorType, &pLGDXD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pLGDXD->m_strDetectorMode, &pLGDXD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pLGDXD->m_strWifiEnable, &pLGDXD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pLGDXD->m_strEthernetIPAddress, &pLGDXD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pLGDXD->m_strWifiIPAddress, &pLGDXD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pLGDXD->m_strWifiSSID, &pLGDXD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pLGDXD->m_strWifiPassword, &pLGDXD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pLGDXD->m_strSamplesPerPixel, &pLGDXD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pLGDXD->m_strRow, &pLGDXD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pLGDXD->m_strCol, &pLGDXD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pLGDXD->m_strBitsAllocated, &pLGDXD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pLGDXD->m_strBitsStored, &pLGDXD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pLGDXD->m_strWindowCenter, &pLGDXD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pLGDXD->m_strWindowWidth, &pLGDXD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pLGDXD->m_strPixelSpacingX, &pLGDXD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pLGDXD->m_strPixelSpacingY, &pLGDXD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("LGDXD 1"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridLGDXD1);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridLGDXD1);
	m_wndGridLGDXD1.m_hItem = hItem;

	m_wndGridLGDXD1.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}

void CConfigDetectorDlg::CreateGridLGDXD2(HTREEITEM hItemCategory)
{
	CDLGDXD* pLGDXD = NULL;
	pLGDXD = (CDLGDXD*)m_pDetectorManager->GetDetector(1);

	m_wndGridLGDXD2.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridLGDXD2.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pLGDXD->m_bUse, &pLGDXD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pLGDXD->m_strAlias, &pLGDXD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pLGDXD->m_strDetectorManufacturerModelName, &pLGDXD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pLGDXD->m_strDetectorType, &pLGDXD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pLGDXD->m_strDetectorMode, &pLGDXD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pLGDXD->m_strWifiEnable, &pLGDXD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pLGDXD->m_strEthernetIPAddress, &pLGDXD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pLGDXD->m_strWifiIPAddress, &pLGDXD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pLGDXD->m_strWifiSSID, &pLGDXD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pLGDXD->m_strWifiPassword, &pLGDXD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pLGDXD->m_strSamplesPerPixel, &pLGDXD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pLGDXD->m_strRow, &pLGDXD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pLGDXD->m_strCol, &pLGDXD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pLGDXD->m_strBitsAllocated, &pLGDXD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pLGDXD->m_strBitsStored, &pLGDXD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pLGDXD->m_strWindowCenter, &pLGDXD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pLGDXD->m_strWindowWidth, &pLGDXD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pLGDXD->m_strPixelSpacingX, &pLGDXD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pLGDXD->m_strPixelSpacingY, &pLGDXD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("LGDXD 2"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridLGDXD2);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridLGDXD2);
	m_wndGridLGDXD2.m_hItem = hItem;

	m_wndGridLGDXD2.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridLGDXD3(HTREEITEM hItemCategory)
{
	CDLGDXD* pLGDXD = NULL;
	pLGDXD = (CDLGDXD*)m_pDetectorManager->GetDetector(2);

	m_wndGridLGDXD3.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridLGDXD3.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pLGDXD->m_bUse, &pLGDXD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pLGDXD->m_strAlias, &pLGDXD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pLGDXD->m_strDetectorManufacturerModelName, &pLGDXD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pLGDXD->m_strDetectorType, &pLGDXD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pLGDXD->m_strDetectorMode, &pLGDXD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pLGDXD->m_strWifiEnable, &pLGDXD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pLGDXD->m_strEthernetIPAddress, &pLGDXD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pLGDXD->m_strWifiIPAddress, &pLGDXD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pLGDXD->m_strWifiSSID, &pLGDXD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pLGDXD->m_strWifiPassword, &pLGDXD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pLGDXD->m_strSamplesPerPixel, &pLGDXD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pLGDXD->m_strRow, &pLGDXD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pLGDXD->m_strCol, &pLGDXD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pLGDXD->m_strBitsAllocated, &pLGDXD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pLGDXD->m_strBitsStored, &pLGDXD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pLGDXD->m_strWindowCenter, &pLGDXD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pLGDXD->m_strWindowWidth, &pLGDXD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pLGDXD->m_strPixelSpacingX, &pLGDXD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pLGDXD->m_strPixelSpacingY, &pLGDXD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("LGDXD 3"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridLGDXD3);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridLGDXD3);
	m_wndGridLGDXD3.m_hItem = hItem;

	m_wndGridLGDXD3.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);

}
void CConfigDetectorDlg::CreateGridHAD1(HTREEITEM hItemCategory)
{
	CDHAD* pHAD = NULL;
	pHAD = (CDHAD*)m_pDetectorManager->GetDetector(3);

	m_wndGridHAD1.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridHAD1.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pHAD->m_bUse, &pHAD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pHAD->m_strAlias, &pHAD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pHAD->m_strDetectorManufacturerModelName, &pHAD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pHAD->m_strDetectorType, &pHAD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pHAD->m_strDetectorMode, &pHAD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pHAD->m_strWifiEnable, &pHAD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pHAD->m_strEthernetIPAddress, &pHAD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pHAD->m_strWifiIPAddress, &pHAD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pHAD->m_strWifiSSID, &pHAD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pHAD->m_strWifiPassword, &pHAD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pHAD->m_strSamplesPerPixel, &pHAD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pHAD->m_strRow, &pHAD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pHAD->m_strCol, &pHAD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pHAD->m_strBitsAllocated, &pHAD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pHAD->m_strBitsStored, &pHAD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pHAD->m_strWindowCenter, &pHAD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pHAD->m_strWindowWidth, &pHAD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pHAD->m_strPixelSpacingX, &pHAD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pHAD->m_strPixelSpacingY, &pHAD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("HAD 1"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridHAD1);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridHAD1);
	m_wndGridHAD1.m_hItem = hItem;

	m_wndGridHAD1.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridHAD2(HTREEITEM hItemCategory)
{
	CDHAD* pHAD = NULL;
	pHAD = (CDHAD*)m_pDetectorManager->GetDetector(4);

	m_wndGridHAD2.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridHAD2.AddCategory(_T("General"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pHAD->m_bUse, &pHAD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pHAD->m_strAlias, &pHAD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pHAD->m_strDetectorManufacturerModelName, &pHAD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pHAD->m_strDetectorType, &pHAD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pHAD->m_strDetectorMode, &pHAD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pHAD->m_strWifiEnable, &pHAD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pHAD->m_strEthernetIPAddress, &pHAD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pHAD->m_strWifiIPAddress, &pHAD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pHAD->m_strWifiSSID, &pHAD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pHAD->m_strWifiPassword, &pHAD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pHAD->m_strSamplesPerPixel, &pHAD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pHAD->m_strRow, &pHAD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pHAD->m_strCol, &pHAD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pHAD->m_strBitsAllocated, &pHAD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pHAD->m_strBitsStored, &pHAD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pHAD->m_strWindowCenter, &pHAD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pHAD->m_strWindowWidth, &pHAD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pHAD->m_strPixelSpacingX, &pHAD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pHAD->m_strPixelSpacingY, &pHAD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("HAD 2"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridHAD2);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridHAD2);
	m_wndGridHAD2.m_hItem = hItem;

	m_wndGridHAD2.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridHAD3(HTREEITEM hItemCategory)
{
	CDHAD* pHAD = NULL;
	pHAD = (CDHAD*)m_pDetectorManager->GetDetector(5);

	m_wndGridHAD3.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridHAD3.AddCategory(_T("General"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pHAD->m_bUse, &pHAD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pHAD->m_strAlias, &pHAD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pHAD->m_strDetectorManufacturerModelName, &pHAD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pHAD->m_strDetectorType, &pHAD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pHAD->m_strDetectorMode, &pHAD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pHAD->m_strWifiEnable, &pHAD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pHAD->m_strEthernetIPAddress, &pHAD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pHAD->m_strWifiIPAddress, &pHAD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pHAD->m_strWifiSSID, &pHAD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pHAD->m_strWifiPassword, &pHAD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pHAD->m_strSamplesPerPixel, &pHAD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pHAD->m_strRow, &pHAD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pHAD->m_strCol, &pHAD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pHAD->m_strBitsAllocated, &pHAD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pHAD->m_strBitsStored, &pHAD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pHAD->m_strWindowCenter, &pHAD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pHAD->m_strWindowWidth, &pHAD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pHAD->m_strPixelSpacingX, &pHAD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pHAD->m_strPixelSpacingY, &pHAD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("HAD 3"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridHAD3);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridHAD3);
	m_wndGridHAD3.m_hItem = hItem;

	m_wndGridHAD3.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE| SWP_HIDEWINDOW);
}

void CConfigDetectorDlg::CreateGridRAY1(HTREEITEM hItemCategory)
{
	CDRYDXD* pRAY = NULL;
	pRAY = (CDRYDXD*)m_pDetectorManager->GetDetector(6);

	m_wndGridRAY1.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridRAY1.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pRAY->m_bUse, &pRAY->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pRAY->m_strAlias, &pRAY->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pRAY->m_strDetectorManufacturerModelName, &pRAY->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("DAVINCI_LOC"), pRAY->m_strSDKLoc, &pRAY->m_strSDKLoc));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pRAY->m_strDetectorType, &pRAY->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pRAY->m_strDetectorMode, &pRAY->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pRAY->m_strWifiEnable, &pRAY->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pRAY->m_strEthernetIPAddress, &pRAY->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pRAY->m_strWifiIPAddress, &pRAY->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pRAY->m_strWifiSSID, &pRAY->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pRAY->m_strWifiPassword, &pRAY->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pRAY->m_strSamplesPerPixel, &pRAY->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pRAY->m_strRow, &pRAY->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pRAY->m_strCol, &pRAY->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pRAY->m_strBitsAllocated, &pRAY->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pRAY->m_strBitsStored, &pRAY->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pRAY->m_strWindowCenter, &pRAY->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pRAY->m_strWindowWidth, &pRAY->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pRAY->m_strPixelSpacingX, &pRAY->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pRAY->m_strPixelSpacingY, &pRAY->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("RAY 1"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridRAY1);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridRAY1);
	m_wndGridRAY1.m_hItem = hItem;

	m_wndGridRAY1.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridRAY2(HTREEITEM hItemCategory)
{
	CDRYDXD* pRAY = NULL;
	pRAY = (CDRYDXD*)m_pDetectorManager->GetDetector(7);

	m_wndGridRAY2.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridRAY2.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pRAY->m_bUse, &pRAY->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pRAY->m_strAlias, &pRAY->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pRAY->m_strDetectorManufacturerModelName, &pRAY->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("DAVINCI_LOC"), pRAY->m_strSDKLoc, &pRAY->m_strSDKLoc));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pRAY->m_strDetectorType, &pRAY->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pRAY->m_strDetectorMode, &pRAY->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pRAY->m_strWifiEnable, &pRAY->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pRAY->m_strEthernetIPAddress, &pRAY->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pRAY->m_strWifiIPAddress, &pRAY->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pRAY->m_strWifiSSID, &pRAY->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pRAY->m_strWifiPassword, &pRAY->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pRAY->m_strSamplesPerPixel, &pRAY->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pRAY->m_strRow, &pRAY->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pRAY->m_strCol, &pRAY->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pRAY->m_strBitsAllocated, &pRAY->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pRAY->m_strBitsStored, &pRAY->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pRAY->m_strWindowCenter, &pRAY->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pRAY->m_strWindowWidth, &pRAY->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pRAY->m_strPixelSpacingX, &pRAY->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pRAY->m_strPixelSpacingY, &pRAY->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("RAY 2"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridRAY2);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridRAY2);
	m_wndGridRAY2.m_hItem = hItem;

	m_wndGridRAY2.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridRAY3(HTREEITEM hItemCategory)
{
	CDRYDXD* pRAY = NULL;
	pRAY = (CDRYDXD*)m_pDetectorManager->GetDetector(8);

	m_wndGridRAY3.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridRAY3.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pRAY->m_bUse, &pRAY->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pRAY->m_strAlias, &pRAY->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pRAY->m_strDetectorManufacturerModelName, &pRAY->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("DAVINCI_LOC"), pRAY->m_strSDKLoc, &pRAY->m_strSDKLoc));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pRAY->m_strDetectorType, &pRAY->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pRAY->m_strDetectorMode, &pRAY->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pRAY->m_strWifiEnable, &pRAY->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pRAY->m_strEthernetIPAddress, &pRAY->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pRAY->m_strWifiIPAddress, &pRAY->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pRAY->m_strWifiSSID, &pRAY->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pRAY->m_strWifiPassword, &pRAY->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pRAY->m_strSamplesPerPixel, &pRAY->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pRAY->m_strRow, &pRAY->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pRAY->m_strCol, &pRAY->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pRAY->m_strBitsAllocated, &pRAY->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pRAY->m_strBitsStored, &pRAY->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pRAY->m_strWindowCenter, &pRAY->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pRAY->m_strWindowWidth, &pRAY->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pRAY->m_strPixelSpacingX, &pRAY->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pRAY->m_strPixelSpacingY, &pRAY->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("RAY 3"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridRAY3);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridRAY3);
	m_wndGridRAY3.m_hItem = hItem;

	m_wndGridRAY3.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}

void CConfigDetectorDlg::CreateGridFutuRay1(HTREEITEM hItemCategory)
{
	CDFutuRayDXD* pFRD = NULL;
	pFRD = (CDFutuRayDXD*)m_pDetectorManager->GetDetector(0);

	m_wndGridFutuRay1.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridFutuRay1.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pFRD->m_bUse, &pFRD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pFRD->m_strAlias, &pFRD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pFRD->m_strDetectorManufacturerModelName, &pFRD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pFRD->m_strDetectorType, &pFRD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pFRD->m_strDetectorMode, &pFRD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pFRD->m_strWifiEnable, &pFRD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pFRD->m_strEthernetIPAddress, &pFRD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pFRD->m_strWifiIPAddress, &pFRD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pFRD->m_strWifiSSID, &pFRD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pFRD->m_strWifiPassword, &pFRD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pFRD->m_strSamplesPerPixel, &pFRD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pFRD->m_strRow, &pFRD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pFRD->m_strCol, &pFRD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pFRD->m_strBitsAllocated, &pFRD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pFRD->m_strBitsStored, &pFRD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pFRD->m_strWindowCenter, &pFRD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pFRD->m_strWindowWidth, &pFRD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pFRD->m_strPixelSpacingX, &pFRD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pFRD->m_strPixelSpacingY, &pFRD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("FUTURAY DXD 1"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridFutuRay1);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridFutuRay1);
	m_wndGridFutuRay1.m_hItem = hItem;

	m_wndGridFutuRay1.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
}

void CConfigDetectorDlg::CreateGridFutuRay2(HTREEITEM hItemCategory)
{
	CDFutuRayDXD* pFRD = NULL;
	pFRD = (CDFutuRayDXD*)m_pDetectorManager->GetDetector(1);
	m_wndGridFutuRay2.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridFutuRay2.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pFRD->m_bUse, &pFRD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pFRD->m_strAlias, &pFRD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pFRD->m_strDetectorManufacturerModelName, &pFRD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pFRD->m_strDetectorType, &pFRD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pFRD->m_strDetectorMode, &pFRD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pFRD->m_strWifiEnable, &pFRD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pFRD->m_strEthernetIPAddress, &pFRD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pFRD->m_strWifiIPAddress, &pFRD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pFRD->m_strWifiSSID, &pFRD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pFRD->m_strWifiPassword, &pFRD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pFRD->m_strSamplesPerPixel, &pFRD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pFRD->m_strRow, &pFRD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pFRD->m_strCol, &pFRD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pFRD->m_strBitsAllocated, &pFRD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pFRD->m_strBitsStored, &pFRD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pFRD->m_strWindowCenter, &pFRD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pFRD->m_strWindowWidth, &pFRD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pFRD->m_strPixelSpacingX, &pFRD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pFRD->m_strPixelSpacingY, &pFRD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("FUTURAY DXD 2"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridFutuRay2);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridFutuRay2);
	m_wndGridFutuRay2.m_hItem = hItem;

	m_wndGridFutuRay2.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);
}
void CConfigDetectorDlg::CreateGridFutuRay3(HTREEITEM hItemCategory)
{
	CDFutuRayDXD* pFRD = NULL;
	pFRD = (CDFutuRayDXD*)m_pDetectorManager->GetDetector(2);

	m_wndGridFutuRay3.Create(m_rcWorkspace, this, 0);

	CXTPPropertyGridItem* pCategoryGeneral = m_wndGridFutuRay3.AddCategory(_T("GENERAL"));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItemBool(_T("USE DETECTOR"), pFRD->m_bUse, &pFRD->m_bUse));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ALIAS"), pFRD->m_strAlias, &pFRD->m_strAlias));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODEL_NEME"), pFRD->m_strDetectorManufacturerModelName, &pFRD->m_strDetectorManufacturerModelName));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("TYPE"), pFRD->m_strDetectorType, &pFRD->m_strDetectorType));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("MODE"), pFRD->m_strDetectorMode, &pFRD->m_strDetectorMode));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_ENABLE"), pFRD->m_strWifiEnable, &pFRD->m_strWifiEnable));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ETHERNET_IP"), pFRD->m_strEthernetIPAddress, &pFRD->m_strEthernetIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_IP"), pFRD->m_strWifiIPAddress, &pFRD->m_strWifiIPAddress));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_SSID"), pFRD->m_strWifiSSID, &pFRD->m_strWifiSSID));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WIFI_PWD"), pFRD->m_strWifiPassword, &pFRD->m_strWifiPassword));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("SAMPLE_PER_PIXEL"), pFRD->m_strSamplesPerPixel, &pFRD->m_strSamplesPerPixel));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("ROW"), pFRD->m_strRow, &pFRD->m_strRow));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("COL"), pFRD->m_strCol, &pFRD->m_strCol));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_ALLOCATED"), pFRD->m_strBitsAllocated, &pFRD->m_strBitsAllocated));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("BITS_STORED"), pFRD->m_strBitsStored, &pFRD->m_strBitsStored));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_CENTER"), pFRD->m_strWindowCenter, &pFRD->m_strWindowCenter));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("WINDOW_WIDTH"), pFRD->m_strWindowWidth, &pFRD->m_strWindowWidth));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_X"), pFRD->m_strPixelSpacingX, &pFRD->m_strPixelSpacingX));
	pCategoryGeneral->AddChildItem(new CXTPPropertyGridItem(_T("PIXEL_SPACING_Y"), pFRD->m_strPixelSpacingY, &pFRD->m_strPixelSpacingY));

	pCategoryGeneral->Expand();

	HTREEITEM hItem = m_wndProperties.InsertItem(_T("FUTURAY DXD 3"), I_IMAGECALLBACK, I_IMAGECALLBACK, hItemCategory);

	m_wndProperties.SetItemData(hItem, (DWORD_PTR)&m_wndGridFutuRay3);
	m_wndProperties.SetItemData(hItemCategory, (DWORD_PTR)&m_wndGridFutuRay3);
	m_wndGridFutuRay3.m_hItem = hItem;

	m_wndGridFutuRay3.SetWindowPos(&m_wndProperties, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_HIDEWINDOW);

}
BOOL CConfigDetectorDlg::LoadDetectorProfile()
{
	tinyxml2::XMLDocument docSystem;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CStringA strXMLPath;
	CStringW strCurrentPathW, strXMLPathW;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	strCurrentPathW = pApp->GetCurrentDirectoryW();

	// Load Detector Profile
	strCurrentPathW = pApp->GetCurrentDirectoryW();
	strXMLPath = strCurrentPathW + _T("DetectorProfile.xml");
	if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("DetectorProfile.bak");
		if (tinyxml2::XML_SUCCESS != docSystem.LoadFile(strXMLPath))
		{
			return FALSE;
		}
	}
	tinyxml2::XMLNode * pRoot = NULL;

	pRoot = docSystem.FirstChildElement("root");

	if (pRoot == nullptr) return FALSE;// tinyxml2::XML_ERROR_FILE_READ_ERROR;

	m_pDetectorManager = m_DetectorProfile.LoadAll(&docSystem, pRoot);

	docSystem.Clear();
	if (m_pDetectorManager != NULL)
		return TRUE;
	else
		return FALSE;
}


void CConfigDetectorDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CStringA strXMLPath;
	CStringW strCurrentPathW, strXMLPathW;

	CKerberosApp* pApp = NULL;
	pApp = ((CKerberosApp*)AfxGetApp());
	strCurrentPathW = pApp->GetCurrentDirectoryW();

	strXMLPath = strCurrentPathW + _T("DetectorProfile.xml");

	tinyxml2::XMLDocument docDetector;
	tinyxml2::XMLNode* pRoot;
	pRoot = docDetector.NewElement("root");
	tinyxml2::XMLDeclaration* decl = docDetector.NewDeclaration();

	docDetector.InsertFirstChild(decl);
	//doc.InsertFirstChild(pRoot);
	docDetector.InsertAfterChild(decl, pRoot);

	m_DetectorProfile.SaveDetectorAll(&docDetector, pRoot, m_pDetectorManager);

	docDetector.SaveFile(strXMLPath);

	docDetector.Clear();

	m_pDetectorManager->Clean();

	/////////////////////////////////////////////////////////////////////////
	pBox->m_pDetectorManager->Clean();
	////////////////////////////////////////////////////////////////////////
	// Load Detector Profile

	if (tinyxml2::XML_SUCCESS != docDetector.LoadFile(strXMLPath))
	{
		strXMLPath = strCurrentPathW + _T("DetectorProfile.bak");
		if (tinyxml2::XML_SUCCESS != docDetector.LoadFile(strXMLPath))
		{
			AfxMessageBox(L"Detector Profile Load Fail");
			return ;
		}
	}
	pRoot = docDetector.FirstChildElement("root");

	if (pRoot == nullptr)
	{
		AfxMessageBox(L"Detector Profile Load Fail");
		return;// tinyxml2::XML_ERROR_FILE_READ_ERROR;
	}

	pBox->GetDetProfile()->Load(&docDetector, pRoot);

	docDetector.Clear();

	CDialogEx::OnOK();
}

void CConfigDetectorDlg::OnGetdispinfoListOptions(NMHDR* pNMHDR, LRESULT* pResult)
{
	TV_DISPINFO* pTVDispInfo = (TV_DISPINFO*)pNMHDR;

	if (pTVDispInfo->item.mask & (TVIF_SELECTEDIMAGE | TVIF_IMAGE))
	{
		if (m_wndProperties.GetChildItem(pTVDispInfo->item.hItem) != NULL)
		{
			UINT nState = m_wndProperties.GetItemState(pTVDispInfo->item.hItem, TVIF_STATE);
			pTVDispInfo->item.iSelectedImage = pTVDispInfo->item.iImage = nState & TVIS_EXPANDED ? 3 : 2;
		}
		else
		{
			ASSERT(m_pSelected);
			pTVDispInfo->item.iSelectedImage = pTVDispInfo->item.iImage =
				(m_pSelected->m_hItem == pTVDispInfo->item.hItem ? 0 : 1);
		}
	}

	*pResult = 0;
}

void CConfigDetectorDlg::OnSelchangedListOptions(NMHDR* pNMHDR, LRESULT* pResult)
{
	NM_TREEVIEW* pNMTreeView = (NM_TREEVIEW*)pNMHDR;

	if (pNMTreeView->itemNew.lParam == 0)
		return;

	if (pNMTreeView->itemNew.hItem)
	{

		CWnd* pPage = (CWnd*)pNMTreeView->itemNew.lParam;

		if (pPage != m_pSelected)
		{
			ASSERT(pPage);
			ASSERT(pPage->IsKindOf(RUNTIME_CLASS(CXTPPropertyGrid)));

			pPage->ShowWindow(SW_SHOW);
			pPage->EnableWindow();
			pPage->ModifyStyle(0, WS_TABSTOP);

			if (m_pSelected)
			{
				m_pSelected->ShowWindow(SW_HIDE);
			}
			m_pSelected = (CPropertyGridEx*)pPage;

			m_wndProperties.Invalidate(TRUE);
		}

		HTREEITEM hItemParent = m_wndProperties.GetParentItem(pNMTreeView->itemNew.hItem);
		if (m_pSelected != NULL && hItemParent)
		{

			m_wndProperties.SetItemData(hItemParent, (DWORD_PTR)m_pSelected);
		}

	}

	*pResult = 0;
}
