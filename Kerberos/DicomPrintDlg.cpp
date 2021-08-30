// DicomPrintDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DicomPrintDlg.h"
#include "afxdialogex.h"
#include "DicomPrintDestDlg.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniDcmPsPrt.h"
#include "UniCfgWrite.h"
#include "MainFrm.h"
// CDicomPrintDlg dialog
HRESULT DeleteFileRecycleBin(CString strFilename, BOOL useRecycleBin);
IMPLEMENT_DYNAMIC(CDicomPrintDlg, CDialogEx)

UINT WINAPI DicomPrint(void* pArg);

BOOL bPrint = FALSE;

CDicomPrintDlg::CDicomPrintDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CDicomPrintDlg::IDD, pParent)
{
	m_nRow = 1;
	m_nCol = 1;
}

CDicomPrintDlg::~CDicomPrintDlg()
{
}

void CDicomPrintDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_PRINT, m_btnPrint);
	DDX_Control(pDX, IDC_BTN_PRT_SETTING, m_btnPrtSetting);
	DDX_Control(pDX, IDC_CB_BORDER_DENSITY, m_cbBorderDensity);
	DDX_Control(pDX, IDC_CB_DEST, m_cbDest);
	DDX_Control(pDX, IDC_CB_DISP_FORMAT, m_cbDispFormat);
	DDX_Control(pDX, IDC_CB_EMPTY_IMAGE_DENSITY, m_cbEmptyImageDensity);
	DDX_Control(pDX, IDC_CB_MAG, m_cbMag);
	DDX_Control(pDX, IDC_CB_MAX_DENSITY, m_cbMaxDensity);
	DDX_Control(pDX, IDC_CB_MEDIUM_TYPE, m_cbMediumType);
	DDX_Control(pDX, IDC_CB_MIN_DENSITY, m_cbMinDensity);
	DDX_Control(pDX, IDC_CB_NO_COPY, m_cbNoOfCopy);
	DDX_Control(pDX, IDC_CB_ORIENT, m_cbOrientation);
	DDX_Control(pDX, IDC_CB_PRIORITY, m_cbPriority);
	DDX_Control(pDX, IDC_CB_RESOL_ID, m_cbResolutionID);
	DDX_Control(pDX, IDC_CB_SIZE_MEDIA, m_cbSizeOfMedia);
	DDX_Control(pDX, IDC_CK_SMOOTH_IMAGE, m_ckSmoothImage);
	DDX_Control(pDX, IDC_CK_SUPPORT_12BIT, m_ckSupport12Bit);
	DDX_Control(pDX, IDC_CK_SUPPORT_CROP, m_ckSupportCrop);
	DDX_Control(pDX, IDC_CK_SUPPORT_IMAGE, m_ckSupportImage);
	DDX_Control(pDX, IDC_CK_SUPPORT_TRIM, m_ckSupportTrim);
	DDX_Control(pDX, IDC_DICOM_PRINT_LIST, m_lcDicomPrintList);
	DDX_Control(pDX, IDC_PRT_PROG, m_progDcmPrint);
	DDX_Control(pDX, IDC_ST_STATUS_DCM_PRINT, m_stStatusOfDcmPrint);
	DDX_Control(pDX, IDC_CB_DISP_FORMAT2, m_cbDispFormat2);
	DDX_Control(pDX, IDC_ST_STATUS_DCM_PRINT_NO, m_stDcmPrintNo);
}


BEGIN_MESSAGE_MAP(CDicomPrintDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_PRINT, &CDicomPrintDlg::OnBtnPrint)
	ON_BN_CLICKED(IDC_BTN_PRT_SETTING, &CDicomPrintDlg::OnBtnPrtSetting)
	ON_BN_CLICKED(IDOK, &CDicomPrintDlg::OnOk)
	ON_WM_CLOSE()
	ON_BN_CLICKED(IDC_BTN_PRT_DELETE, &CDicomPrintDlg::OnBtnPrtDelete)
	ON_CBN_EDITCHANGE(IDC_CB_BORDER_DENSITY, &CDicomPrintDlg::OnEditChangeBorderDensity)
	ON_CBN_EDITCHANGE(IDC_CB_EMPTY_IMAGE_DENSITY, &CDicomPrintDlg::OnEditChangeEmptyImageDensity)
	ON_CBN_EDITCHANGE(IDC_CB_MAX_DENSITY, &CDicomPrintDlg::OnEditChangeMaxDensity)
	ON_CBN_EDITCHANGE(IDC_CB_MIN_DENSITY, &CDicomPrintDlg::OnEditChangeMinDensity)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CDicomPrintDlg message handlers


void CDicomPrintDlg::OnBtnPrint()
{
	// TODO: Add your control notification handler code here
	int nIndex = -1;
	CString strNo;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDicomPrintList.GetFirstSelectedItemPosition();
	strNo.Format(L"( 0 / 0 )");
	m_stDcmPrintNo.SetWindowTextW(strNo);
	if (pos)
	{
		int nItem = m_lcDicomPrintList.GetNextSelectedItem(pos);
		CString strAETitle = m_lcDicomPrintList.GetItemText(nItem, 0);
		int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
		for (int i = 0; i < nSize; i++)
		{
			CDicomPrintSetting dps;
			dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
			if (strAETitle == dps.m_strAETitle)
			{
				//pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSmoothImage = m_ckSmoothImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportCrop = m_ckSupportCrop.GetCheck();
				//pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportImage = m_ckSupportImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportTrim = m_ckSupportTrim.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = m_cbBorderDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity < 0)
				{
					CString strText;
					m_cbBorderDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = _tstoi(strText);
				}
					
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDestination = m_cbDest.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat = m_cbDispFormat.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat2 = m_cbDispFormat2.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity < 0)
				{
					CString strText;
					m_cbEmptyImageDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMagnification = m_cbMag.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = m_cbMaxDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity < 0)
				{
					CString strText;
					m_cbMaxDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMediumType = m_cbMediumType.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = m_cbMinDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity < 0)
				{
					CString strText;
					m_cbMinDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nPriority = m_cbPriority.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nResolutionID = m_cbResolutionID.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nOrientation = m_cbOrientation.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strHostname = dps.m_strHostname;
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strPortNo = dps.m_strPortNo;
				nIndex = i;
				
				int nCount = pBox->m_DcmPrint->m_arrPrintFolderPath.GetCount();
				
				m_stStatusOfDcmPrint.SetWindowTextW(L"Preparing DICOM Print Images");
				m_progDcmPrint.SetRange(0, nCount);
				m_progDcmPrint.SetPos(0);

				for (int j = 0; j < nCount; j++)
				{
					int nCurSel = -1;
					CString strFolderPath, strCfgPath, strTemp, strTemp1, strTemp2;
					CStringA strFolderPathA, strCfgPathA;
					strFolderPath = pBox->m_DcmPrint->m_arrPrintFolderPath[j];
					
					// Create Cfg File
					
					strCfgPath = CreateCfgFile(nIndex, strFolderPath);
					if (strCfgPath.GetLength() == 0)
						return;
					// Print stored print.
					strCfgPathA = strCfgPath;
					// setup options
					pBox->m_DcmPrint->m_strPrinterID = dps.m_strAETitle;

					nCurSel = m_cbDispFormat.GetCurSel();
					if (nCurSel > -1)
					{
						m_cbDispFormat.GetLBText(nCurSel, strTemp);
						pBox->m_DcmPrint->m_nRow = _tstoi(strTemp.GetBuffer(0));
					}
					
					nCurSel = m_cbDispFormat2.GetCurSel();
					if (nCurSel > -1)
					{
						m_cbDispFormat2.GetLBText(nCurSel, strTemp);
						pBox->m_DcmPrint->m_nCol = _tstoi(strTemp.GetBuffer(0));
					}
					
					nCurSel = m_cbNoOfCopy.GetCurSel();
					if (nCurSel > -1)
					{
						m_cbNoOfCopy.GetLBText(nCurSel, strTemp);
						pBox->m_DcmPrint->m_nCopies = _tstoi(strTemp.GetBuffer(0));
					}
					
					nCurSel = m_cbOrientation.GetCurSel();
					pBox->m_DcmPrint->m_strFilmOrientation.Empty();
					if (nCurSel > -1)
					{
						m_cbOrientation.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strFilmOrientation = strTemp;
					}
					

					if (m_ckSupportTrim.GetCheck() > 0) pBox->m_DcmPrint->m_strTrimMode = L"T";
					else pBox->m_DcmPrint->m_strTrimMode = L"F";
					
					//pBox->m_DcmPrint->m_strDecimate;
					if (m_ckSupportCrop.GetCheck() > 0) pBox->m_DcmPrint->m_strCrop = L"T";
					else pBox->m_DcmPrint->m_strCrop = L"F";
					
					//pBox->m_DcmPrint->m_strResqFail;
					//pBox->m_DcmPrint->m_strDefaultRequest;
					if (nIndex >= 0)
					{
						nCurSel = m_cbSizeOfMedia.GetCurSel();
						pBox->m_DcmPrint->m_strFilmsize.Empty();
						if (nCurSel > -1)
						{
							m_cbSizeOfMedia.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strFilmsize = strTemp;
						}
						
						nCurSel = m_cbPriority.GetCurSel();
						pBox->m_DcmPrint->m_strPriority.Empty();
						if (nCurSel > -1)
						{
							m_cbPriority.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strPriority = strTemp;
						}
						
						nCurSel = m_cbMag.GetCurSel();
						pBox->m_DcmPrint->m_strMagnification.Empty();
						if (nCurSel > -1)
						{
							m_cbMag.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strMagnification = strTemp;
						}
						
						nCurSel = m_cbResolutionID.GetCurSel();
						pBox->m_DcmPrint->m_strResolution.Empty();
						if (nCurSel > -1)
						{
							m_cbResolutionID.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strResolution = strTemp;
						}
						
						nCurSel = m_cbMediumType.GetCurSel();
						pBox->m_DcmPrint->m_strMediumType.Empty();
						if (nCurSel > -1)
						{
							m_cbMediumType.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strMediumType = strTemp;
						}
						
						nCurSel = m_cbBorderDensity.GetCurSel();
						pBox->m_DcmPrint->m_strBorder.Empty();
						if (nCurSel < 0)
						{
							m_cbBorderDensity.GetWindowTextW(strTemp);
							if (CheckStringIsNum(strTemp) == TRUE)
								pBox->m_DcmPrint->m_strBorder = strTemp;
						}
						else
						{
							m_cbBorderDensity.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strBorder = strTemp;
						}

						nCurSel = m_cbEmptyImageDensity.GetCurSel();
						pBox->m_DcmPrint->m_strEmptyImage.Empty();
						if (nCurSel < 0)
						{
							if (CheckStringIsNum(strTemp) == TRUE)
								m_cbEmptyImageDensity.GetWindowTextW(strTemp);
							pBox->m_DcmPrint->m_strEmptyImage = strTemp;
						}
						else
						{
							m_cbEmptyImageDensity.GetLBText(nCurSel, strTemp);
							if (strTemp.CompareNoCase(L"DEFAULT") != 0)
								pBox->m_DcmPrint->m_strEmptyImage = strTemp;
						}
						
					}
					nCurSel = m_cbMaxDensity.GetCurSel();
					pBox->m_DcmPrint->m_strMaxDensity.Empty();
					if (nCurSel < 0)
					{
						m_cbMaxDensity.GetWindowTextW(strTemp);
						if (CheckStringIsNum(strTemp) == TRUE)
							pBox->m_DcmPrint->m_strMaxDensity = strTemp;
					}
					else
					{
						m_cbMaxDensity.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strMaxDensity = strTemp;
					}
					nCurSel = m_cbMinDensity.GetCurSel();
					pBox->m_DcmPrint->m_strMinDensity.Empty();
					if (nCurSel < 0)
					{
						m_cbMinDensity.GetWindowTextW(strTemp);
						if (CheckStringIsNum(strTemp) == TRUE)
							pBox->m_DcmPrint->m_strMinDensity = strTemp;
					}
					else
					{
						m_cbMinDensity.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strMinDensity = strTemp;
					}
					//pBox->m_DcmPrint->m_strSmoothing;
					//pBox->m_DcmPrint->m_strConfiguration;
					//pBox->m_DcmPrint->m_strcfgName;
					//pBox->m_DcmPrint->m_strImgPolarity;
					//pBox->m_DcmPrint->m_strImgRequestSize;
					//pBox->m_DcmPrint->m_strImgMagnification;
					//pBox->m_DcmPrint->m_strImgSmoothing;
					//pBox->m_DcmPrint->m_strImgConfiguration;
					//opt_illumination; // not set
					//opt_reflection; // not set
					//opt_destination; // not set
					strFolderPathA = strFolderPath;
					//pBox->m_DcmPrint->CreateStoredPrint(strFolderPathA, strCfgPathA, &m_progDcmPrint, &m_stStatusOfDcmPrint);
					//RemoveAllDirectory(strFolderPath + L"\\StoredPrint", strFolderPath + L"\\StoredPrint");
					/*DCM_PRINT_PATH* pPath = NULL;
					pPath = new DCM_PRINT_PATH;
					pPath->strFolderPathA = strFolderPathA;
					pPath->strCfgPathA = strCfgPathA;
					pPath->pProg = &m_progDcmPrint;
					pPath->pSt = &m_stStatusOfDcmPrint;
					UINT dwThreadID;
					HANDLE hThread = NULL;

					bPrint = TRUE;
					hThread = (HANDLE)_beginthreadex(NULL, 0, DicomPrint, (void*)pPath, 0, &dwThreadID);
					CloseHandle(hThread);

					int nPrintTime = 0;
					while (bPrint)
					{
						Sleep(500);
						nPrintTime += 1;
						if (nPrintTime > 60) // break after 30 sec. for 1 image print.
							break;
					}*/
					pBox->m_DcmPrint->CreateStoredPrint(strFolderPathA, strCfgPathA, &m_progDcmPrint, &m_stStatusOfDcmPrint);
					m_progDcmPrint.SetPos(j + 1);
					
					strNo.Format(L"( %d / %d )", j + 1, nCount);
					m_stDcmPrintNo.SetWindowTextW(strNo);

					RemoveAllDirectory(strFolderPath + L"\\StoredPrint",L"");
				}
				break;
			}
		}
	}
	else
	{
		CDicomPrintSetting dps;
		
		if (pBox->m_pUserProfile->m_BD.m_vDcmPrint.size() > 0)
		{
			dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[0];
			//pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSmoothImage = m_ckSmoothImage.GetCheck();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_bSupportCrop = m_ckSupportCrop.GetCheck();
			//pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportImage = m_ckSupportImage.GetCheck();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_bSupportTrim = m_ckSupportTrim.GetCheck();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nBorderDensity = m_cbBorderDensity.GetCurSel();
			if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nBorderDensity < 0)
			{
				CString strText;
				m_cbBorderDensity.GetWindowTextW(strText);
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nBorderDensity = _tstoi(strText);
			}

			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nDestination = m_cbDest.GetCurSel();

			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nDispFormat = m_cbDispFormat.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nDispFormat2 = m_cbDispFormat2.GetCurSel();

			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
			if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nEmptyImageDensity < 0)
			{
				CString strText;
				m_cbEmptyImageDensity.GetWindowTextW(strText);
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nEmptyImageDensity = _tstoi(strText);
			}
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMagnification = m_cbMag.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMaxDensity = m_cbMaxDensity.GetCurSel();
			if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMaxDensity < 0)
			{
				CString strText;
				m_cbMaxDensity.GetWindowTextW(strText);
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMaxDensity = _tstoi(strText);
			}
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMediumType = m_cbMediumType.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMinDensity = m_cbMinDensity.GetCurSel();
			if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMinDensity < 0)
			{
				CString strText;
				m_cbMinDensity.GetWindowTextW(strText);
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nMinDensity = _tstoi(strText);
			}
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nPriority = m_cbPriority.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nResolutionID = m_cbResolutionID.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_nOrientation = m_cbOrientation.GetCurSel();
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_strHostname = dps.m_strHostname;
			pBox->m_pUserProfile->m_BD.m_vDcmPrint[0].m_strPortNo = dps.m_strPortNo;
			nIndex = 0;

			int nCount = pBox->m_DcmPrint->m_arrPrintFolderPath.GetCount();

			m_stStatusOfDcmPrint.SetWindowTextW(L"Preparing DICOM Print Images");
			m_progDcmPrint.SetRange(0, nCount);
			m_progDcmPrint.SetPos(0);

			for (int j = 0; j < nCount; j++)
			{
				int nCurSel = -1;
				CString strFolderPath, strCfgPath, strTemp, strTemp1, strTemp2;
				CStringA strFolderPathA, strCfgPathA;
				strFolderPath = pBox->m_DcmPrint->m_arrPrintFolderPath[j];
				
				// Create Cfg File

				strCfgPath = CreateCfgFile(nIndex, strFolderPath);
				if (strCfgPath.GetLength() == 0)
					return;
				// Print stored print.
				strCfgPathA = strCfgPath;
				// setup options
				pBox->m_DcmPrint->m_strPrinterID = dps.m_strAETitle;

				nCurSel = m_cbDispFormat.GetCurSel();
				if (nCurSel > -1)
				{
					m_cbDispFormat.GetLBText(nCurSel, strTemp);
					pBox->m_DcmPrint->m_nRow = _tstoi(strTemp.GetBuffer(0));
				}

				nCurSel = m_cbDispFormat2.GetCurSel();
				if (nCurSel > -1)
				{
					m_cbDispFormat2.GetLBText(nCurSel, strTemp);
					pBox->m_DcmPrint->m_nCol = _tstoi(strTemp.GetBuffer(0));
				}

				nCurSel = m_cbNoOfCopy.GetCurSel();
				if (nCurSel > -1)
				{
					m_cbNoOfCopy.GetLBText(nCurSel, strTemp);
					pBox->m_DcmPrint->m_nCopies = _tstoi(strTemp.GetBuffer(0));
				}

				nCurSel = m_cbOrientation.GetCurSel();
				pBox->m_DcmPrint->m_strFilmOrientation.Empty();
				if (nCurSel > -1)
				{
					m_cbOrientation.GetLBText(nCurSel, strTemp);
					if (strTemp.CompareNoCase(L"DEFAULT") != 0)
						pBox->m_DcmPrint->m_strFilmOrientation = strTemp;
				}


				if (m_ckSupportTrim.GetCheck() > 0) pBox->m_DcmPrint->m_strTrimMode = L"T";
				else pBox->m_DcmPrint->m_strTrimMode = L"F";

				//pBox->m_DcmPrint->m_strDecimate;
				if (m_ckSupportCrop.GetCheck() > 0) pBox->m_DcmPrint->m_strCrop = L"T";
				else pBox->m_DcmPrint->m_strCrop = L"F";

				//pBox->m_DcmPrint->m_strResqFail;
				//pBox->m_DcmPrint->m_strDefaultRequest;
				if (nIndex >= 0)
				{
					nCurSel = m_cbSizeOfMedia.GetCurSel();
					pBox->m_DcmPrint->m_strFilmsize.Empty();
					if (nCurSel > -1)
					{
						m_cbSizeOfMedia.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strFilmsize = strTemp;
					}

					nCurSel = m_cbPriority.GetCurSel();
					pBox->m_DcmPrint->m_strPriority.Empty();
					if (nCurSel > -1)
					{
						m_cbPriority.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strPriority = strTemp;
					}

					nCurSel = m_cbMag.GetCurSel();
					pBox->m_DcmPrint->m_strMagnification.Empty();
					if (nCurSel > -1)
					{
						m_cbMag.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strMagnification = strTemp;
					}

					nCurSel = m_cbResolutionID.GetCurSel();
					pBox->m_DcmPrint->m_strResolution.Empty();
					if (nCurSel > -1)
					{
						m_cbResolutionID.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strResolution = strTemp;
					}

					nCurSel = m_cbMediumType.GetCurSel();
					pBox->m_DcmPrint->m_strMediumType.Empty();
					if (nCurSel > -1)
					{
						m_cbMediumType.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strMediumType = strTemp;
					}

					nCurSel = m_cbBorderDensity.GetCurSel();
					pBox->m_DcmPrint->m_strBorder.Empty();
					if (nCurSel < 0)
					{
						m_cbBorderDensity.GetWindowTextW(strTemp);
						if (CheckStringIsNum(strTemp) == TRUE)
							pBox->m_DcmPrint->m_strBorder = strTemp;
					}
					else
					{
						m_cbBorderDensity.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strBorder = strTemp;
					}

					nCurSel = m_cbEmptyImageDensity.GetCurSel();
					pBox->m_DcmPrint->m_strEmptyImage.Empty();
					if (nCurSel < 0)
					{
						if (CheckStringIsNum(strTemp) == TRUE)
							m_cbEmptyImageDensity.GetWindowTextW(strTemp);
						pBox->m_DcmPrint->m_strEmptyImage = strTemp;
					}
					else
					{
						m_cbEmptyImageDensity.GetLBText(nCurSel, strTemp);
						if (strTemp.CompareNoCase(L"DEFAULT") != 0)
							pBox->m_DcmPrint->m_strEmptyImage = strTemp;
					}

				}
				nCurSel = m_cbMaxDensity.GetCurSel();
				pBox->m_DcmPrint->m_strMaxDensity.Empty();
				if (nCurSel < 0)
				{
					m_cbMaxDensity.GetWindowTextW(strTemp);
					if (CheckStringIsNum(strTemp) == TRUE)
						pBox->m_DcmPrint->m_strMaxDensity = strTemp;
				}
				else
				{
					m_cbMaxDensity.GetLBText(nCurSel, strTemp);
					if (strTemp.CompareNoCase(L"DEFAULT") != 0)
						pBox->m_DcmPrint->m_strMaxDensity = strTemp;
				}
				nCurSel = m_cbMinDensity.GetCurSel();
				pBox->m_DcmPrint->m_strMinDensity.Empty();
				if (nCurSel < 0)
				{
					m_cbMinDensity.GetWindowTextW(strTemp);
					if (CheckStringIsNum(strTemp) == TRUE)
						pBox->m_DcmPrint->m_strMinDensity = strTemp;
				}
				else
				{
					m_cbMinDensity.GetLBText(nCurSel, strTemp);
					if (strTemp.CompareNoCase(L"DEFAULT") != 0)
						pBox->m_DcmPrint->m_strMinDensity = strTemp;
				}
				//pBox->m_DcmPrint->m_strSmoothing;
				//pBox->m_DcmPrint->m_strConfiguration;
				//pBox->m_DcmPrint->m_strcfgName;
				//pBox->m_DcmPrint->m_strImgPolarity;
				//pBox->m_DcmPrint->m_strImgRequestSize;
				//pBox->m_DcmPrint->m_strImgMagnification;
				//pBox->m_DcmPrint->m_strImgSmoothing;
				//pBox->m_DcmPrint->m_strImgConfiguration;
				//opt_illumination; // not set
				//opt_reflection; // not set
				//opt_destination; // not set
				strFolderPathA = strFolderPath;
				//pBox->m_DcmPrint->CreateStoredPrint(strFolderPathA, strCfgPathA);
				//RemoveAllDirectory(strFolderPath + L"\\StoredPrint", strFolderPath + L"\\StoredPrint");
				
				/*DCM_PRINT_PATH* pPath = NULL;
				pPath = new DCM_PRINT_PATH;
				pPath->strFolderPathA = strFolderPathA;
				pPath->strCfgPathA = strCfgPathA;
				pPath->pProg = &m_progDcmPrint;
				pPath->pSt = &m_stStatusOfDcmPrint;
				UINT dwThreadID;
				HANDLE hThread = NULL;

				bPrint = TRUE;
				hThread = (HANDLE)_beginthreadex(NULL, 0, DicomPrint, (void*)pPath, 0, &dwThreadID);
				CloseHandle(hThread);

				int nPrintTime=0;
				while (bPrint)
				{
					Sleep(500);
					nPrintTime += 1;
					if (nPrintTime > 60) // break after 30 sec. for 1 image print.
						break;
				}*/
				pBox->m_DcmPrint->CreateStoredPrint(strFolderPathA, strCfgPathA, &m_progDcmPrint, &m_stStatusOfDcmPrint);
				m_progDcmPrint.SetPos(j + 1);
				strNo.Format(L"( %d / %d )", j + 1, nCount);
				m_stDcmPrintNo.SetWindowTextW(strNo);
				RemoveAllDirectory(strFolderPath + L"\\StoredPrint", L"");
			}
		}
	}
	m_stStatusOfDcmPrint.SetWindowTextW(L"DICOM Print compleated");
}

UINT WINAPI DicomPrint(void* pArg)
{
	int nIndex = -1;
	
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	DCM_PRINT_PATH* pData = (DCM_PRINT_PATH*)pArg;
	pBox->m_DcmPrint->CreateStoredPrint(pData->strFolderPathA, pData->strCfgPathA, pData->pProg, pData->pSt);
	bPrint = FALSE;
	if (pArg != NULL) delete pArg;
	return 0;
}

CString CDicomPrintDlg::CreateCfgFile(int nIndex, CString strFolderPath)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CUniCfgWrite cfgWrite;
	CString strTemp, strTemp1, strTemp2;

	CDicomPrintSetting dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[nIndex];

	cfgWrite.AddTitle(L"[[GENERAL]]");
	cfgWrite.AddTitle(L"[PRINT]");
	cfgWrite.AddOption(L"HOSTNAME", dps.m_strHostname);
	cfgWrite.AddOption(L"AETITLE", dps.m_strAETitle);
	// It seems like that below 4 options do not affect to functionality
	//cfgWrite.AddOption(L"MinPrintResolution", L"1024\1024");
	//cfgWrite.AddOption(L"MaxPrintResolution", L"8192\8192");
	//cfgWrite.AddOption(L"DefaultIllumination", L"2000");
	//cfgWrite.AddOption(L"DefaultReflection", L"10");
	//cfgWrite.AddOption(L"", L"");
	//cfgWrite.AddOption(L"", L"");
	cfgWrite.AddTitle(L"[NETWORK]");
	cfgWrite.AddOption(L"AETITLE", L"UNIVIEW");
	cfgWrite.AddTitle(L"[DATABASE]");
	cfgWrite.AddOption(L"Directory", strFolderPath + L"\\StoredPrint");

	cfgWrite.AddTitle(L"[[COMMUNICATION]]");
	strTemp.Format(L"[%s]", dps.m_strAETitle);
	cfgWrite.AddTitle(strTemp);
	cfgWrite.AddOption(L"TYPE", L"PRINTER");
	cfgWrite.AddOption(L"HOSTNAME", dps.m_strHostname);
	cfgWrite.AddOption(L"PORT", dps.m_strPortNo);
	cfgWrite.AddOption(L"AETITLE", dps.m_strAETitle);
	cfgWrite.AddOption(L"TIMEOUT", L"30");

	if (dps.m_bSupport12Bit == TRUE)
	{
		cfgWrite.AddOption(L"Supports12Bit", L"true");
	}
	else
	{
		cfgWrite.AddOption(L"Supports12Bit", L"false");
	}
	/*
	if (dps.m_bSmoothImage == TRUE)
	{
		cfgWrite.AddOption(L"", L"");
	}
	else
	{
		cfgWrite.AddOption(L"", L"");
	}
	if (dps.m_bSupportImage == TRUE)
	{
		cfgWrite.AddOption(L"SupportsImageSize", L"true");
	}
	else
	{
		cfgWrite.AddOption(L"SupportsImageSize", L"false");
	}
	*/
	/*
	if (dps.m_bSupportCrop == TRUE)
	{
		cfgWrite.AddOption(L"SupportsDecimateCrop", L"true");
	}
	else
	{
		cfgWrite.AddOption(L"SupportsDecimateCrop", L"false");
	}

	if (dps.m_bSupportTrim == TRUE)
	{
		cfgWrite.AddOption(L"SupportsTrim", L"true");
	}
	else
	{
		cfgWrite.AddOption(L"SupportsTrim", L"false");
	}
	//cfgWrite.AddOption(L"SupportsPresentationLUT", L"");
	//cfgWrite.AddOption(L"PresentationLUTinFilmSession", L"");
	//cfgWrite.AddOption(L"PresentationLUTMatchRequired", L"");
	//cfgWrite.AddOption(L"PresentationLUTPreferSCPRendering", L"");
	//cfgWrite.AddOption(L"SupportsImageSize", L"");
	//cfgWrite.AddOption(L"SmoothingType", L"");

	m_cbDispFormat.GetLBText(dps.m_nDispFormat, strTemp1);
	m_cbDispFormat.GetLBText(dps.m_nDispFormat2, strTemp2);

	strTemp.Format(L"%s,%s", strTemp1, strTemp2);
	cfgWrite.AddOption(L"DisplayFormat", strTemp); 

	m_cbSizeOfMedia.GetLBText(dps.m_nSizeOfMedia, strTemp);
	if (strTemp.CompareNoCase(L"DEFAULT") != 0 )
		cfgWrite.AddOption(L"FilmSizeID", strTemp);
	
	m_cbMediumType.GetLBText(dps.m_nMediumType, strTemp);
	if (strTemp.CompareNoCase(L"DEFAULT") != 0)
		cfgWrite.AddOption(L"MediumType", strTemp);

	m_cbResolutionID.GetLBText(dps.m_nResolutionID, strTemp);
	if (strTemp.CompareNoCase(L"DEFAULT") != 0)
		cfgWrite.AddOption(L"ResolutionID", strTemp);
	
	m_cbMag.GetLBText(dps.m_nMagnification, strTemp);
	if (strTemp.CompareNoCase(L"DEFAULT") != 0)
		cfgWrite.AddOption(L"MagnificationType", strTemp);

	if (dps.m_nBorderDensity < 0)
	{
		m_cbBorderDensity.GetWindowTextW(strTemp);
		cfgWrite.AddOption(L"BorderDensity", strTemp);
	}
	else
	{
		m_cbBorderDensity.GetLBText(dps.m_nBorderDensity, strTemp);
		if (strTemp.CompareNoCase(L"DEFAULT") != 0)
			cfgWrite.AddOption(L"BorderDensity", strTemp);
	}
	
	if (dps.m_nEmptyImageDensity < 0)
	{
		m_cbEmptyImageDensity.GetWindowTextW(strTemp);
		cfgWrite.AddOption(L"EmptyImageDensity", strTemp);
	}
	else
	{
		m_cbEmptyImageDensity.GetLBText(dps.m_nEmptyImageDensity, strTemp);
		if (strTemp.CompareNoCase(L"DEFAULT") != 0)
			cfgWrite.AddOption(L"EmptyImageDensity", strTemp);
	}
	

	if (dps.m_nMaxDensity < 0)
	{
		m_cbMaxDensity.GetWindowTextW(strTemp);
		cfgWrite.AddOption(L"MaxDensity", strTemp);
	}
	else
	{
		m_cbMaxDensity.GetLBText(dps.m_nMaxDensity, strTemp);
		if (strTemp.CompareNoCase(L"DEFAULT") != 0)
			cfgWrite.AddOption(L"MaxDensity", strTemp);
	}
	

	
	if (dps.m_nMinDensity < 0)
	{
		m_cbMaxDensity.GetWindowTextW(strTemp);
		cfgWrite.AddOption(L"MinDensity", strTemp);
	}
	else
	{
		m_cbMinDensity.GetLBText(dps.m_nMinDensity, strTemp);
		if (strTemp.CompareNoCase(L"DEFAULT") != 0)
			cfgWrite.AddOption(L"MinDensity", strTemp);
	}
	

	m_cbDest.GetLBText(dps.m_nDestination, strTemp);
	if (strTemp.CompareNoCase(L"DEFAULT") != 0)
		cfgWrite.AddOption(L"FilmDestination", strTemp);
	*/
	//cfgWrite.AddOption(L"Annotation", L"");
	//cfgWrite.AddOption(L"SessionLabelAnnotation", L"");
	//	cfgWrite.AddOption(L"", L"");
	CString strCfgPath;
	strCfgPath.Format(L"%s\\StoredPrint\\DcmPrint%03d.cfg", strFolderPath, nIndex);

	_wmkdir(strFolderPath + L"\\StoredPrint");

	if (cfgWrite.Write(strCfgPath) == TRUE)
	{
		return strCfgPath;
	}
	else
		return L"";
}

void CDicomPrintDlg::OnBtnPrtSetting()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CDicomPrintDestDlg dlg(this);
	dlg.DoModal();

	BOOL bFind = FALSE;
	int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
	for (int i = 0; i < nSize; i++)
	{
		CDicomPrintSetting dps;
		dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
		if (dlg.m_strAETitle == dps.m_strAETitle)
		{
			bFind = TRUE;
			dps.m_strHostname = dlg.m_strHostname;
			dps.m_strPortNo = dlg.m_strPortNo;
		}
	}
	if (bFind == FALSE)
	{
		CDicomPrintSetting dps;

		dps.m_strAETitle = dlg.m_strAETitle;
		dps.m_strHostname = dlg.m_strHostname;
		dps.m_strPortNo = dlg.m_strPortNo;
		
		dps.m_bSmoothImage = m_ckSmoothImage.GetCheck();
		dps.m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
		dps.m_bSupportCrop = m_ckSupportCrop.GetCheck();
		dps.m_bSupportImage = m_ckSupportImage.GetCheck();
		dps.m_bSupportTrim = m_ckSupportTrim.GetCheck();
		dps.m_nBorderDensity = m_cbBorderDensity.GetCurSel();
		dps.m_nDestination = m_cbDest.GetCurSel();
		dps.m_nDispFormat = m_cbDispFormat.GetCurSel();
		dps.m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
		dps.m_nMagnification = m_cbMag.GetCurSel();
		dps.m_nMaxDensity = m_cbMaxDensity.GetCurSel();
		dps.m_nMediumType = m_cbMediumType.GetCurSel();
		dps.m_nMinDensity = m_cbMinDensity.GetCurSel();
		dps.m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
		dps.m_nPriority = m_cbPriority.GetCurSel();
		dps.m_nResolutionID = m_cbResolutionID.GetCurSel();
		dps.m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();

		pBox->m_pUserProfile->m_BD.m_vDcmPrint.push_back(dps);
	}

	nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
	m_lcDicomPrintList.DeleteAllItems();

	for (int i = 0; i < nSize; i++)
	{
		CDicomPrintSetting dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];

		m_lcDicomPrintList.InsertItem(i, dps.m_strAETitle, 0);
		m_lcDicomPrintList.SetItem(i, 1, LVIF_TEXT, dps.m_strHostname, 0, NULL, NULL, NULL);
		m_lcDicomPrintList.SetItem(i, 2, LVIF_TEXT, dps.m_strPortNo, 0, NULL, NULL, NULL);
	}
}

void CDicomPrintDlg::OnOk()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDicomPrintList.GetFirstSelectedItemPosition();
	if (pos)
	{
		int nItem = m_lcDicomPrintList.GetNextSelectedItem(pos);
		CString strAETitle = m_lcDicomPrintList.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
		for (int i = 0; i < nSize; i++)
		{
			CDicomPrintSetting dps;
			dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
			if (strAETitle == dps.m_strAETitle)
			{
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSmoothImage = m_ckSmoothImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportCrop = m_ckSupportCrop.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportImage = m_ckSupportImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportTrim = m_ckSupportTrim.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = m_cbBorderDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity < 0)
				{
					CString strText;
					m_cbBorderDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDestination = m_cbDest.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat = m_cbDispFormat.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat2 = m_cbDispFormat2.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity < 0)
				{
					CString strText;
					m_cbEmptyImageDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMagnification = m_cbMag.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = m_cbMaxDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity < 0)
				{
					CString strText;
					m_cbMaxDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMediumType = m_cbMediumType.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = m_cbMinDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity < 0)
				{
					CString strText;
					m_cbMinDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nPriority = m_cbPriority.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nResolutionID = m_cbResolutionID.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nOrientation = m_cbOrientation.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strHostname = dps.m_strHostname;
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strPortNo = dps.m_strPortNo;
				break;
			}
		}
	}
	CDialogEx::OnOK();
}


BOOL CDicomPrintDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	Initialize();
	if (m_lcDicomPrintList.GetItemCount() > 0)
		m_lcDicomPrintList.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);

	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}



void CDicomPrintDlg::OnCancel()
{
	// TODO: Add your specialized code here and/or call the base class

	CDialogEx::OnCancel();
}

void CDicomPrintDlg::Initialize()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CDicomPrintSetting dps;
	if (pBox->m_pUserProfile->m_BD.m_vDcmPrint.size() > 0)
		dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[0];

	//m_btnPrint.SetCheck;
	//m_btnPrtSetting;
	
	m_cbBorderDensity.AddString(L"DEFAULT");
	m_cbBorderDensity.AddString(L"BLACK");
	m_cbBorderDensity.AddString(L"WHITE");
	m_cbBorderDensity.SetCurSel(dps.m_nBorderDensity);
	//m_cbBorderDensity.AddString(L"150");
	//m_cbBorderDensity.AddString(L"20");

	m_cbDest.AddString(L"DEFUALT");
	m_cbDest.AddString(L"MAGAZINE");
	m_cbDest.AddString(L"PROCESSOR");
	m_cbDest.SetCurSel(dps.m_nDestination);
	

	//m_cbDispFormat.AddString(L"DEFUALT");
	m_cbDispFormat.AddString(L"1");
	m_cbDispFormat.AddString(L"2");
	m_cbDispFormat.AddString(L"3");
	m_cbDispFormat.AddString(L"4");
	m_cbDispFormat.AddString(L"5");
	m_cbDispFormat.AddString(L"6");
	m_cbDispFormat.AddString(L"7");
	m_cbDispFormat.AddString(L"8");
	m_cbDispFormat.AddString(L"9");
	if ((m_nRow - 1 >= 0) && (m_nRow < 10))
		m_cbDispFormat.SetCurSel(m_nRow -1);
	else
		m_cbDispFormat.SetCurSel(0);

	m_cbDispFormat2.AddString(L"1");
	m_cbDispFormat2.AddString(L"2");
	m_cbDispFormat2.AddString(L"3");
	m_cbDispFormat2.AddString(L"4");
	m_cbDispFormat2.AddString(L"5");
	m_cbDispFormat2.AddString(L"6");
	m_cbDispFormat2.AddString(L"7");
	m_cbDispFormat2.AddString(L"8");
	m_cbDispFormat2.AddString(L"9");
	if ((m_nCol - 1 >= 0) && (m_nCol < 10))
		m_cbDispFormat2.SetCurSel(m_nCol-1);
	else
		m_cbDispFormat2.SetCurSel(0);

	m_cbEmptyImageDensity.AddString(L"DEFAULT");
	m_cbEmptyImageDensity.AddString(L"BLACK");
	m_cbEmptyImageDensity.AddString(L"WHITE");
	m_cbEmptyImageDensity.SetCurSel(dps.m_nEmptyImageDensity);

	m_cbMag.AddString(L"DEFAULT");
	m_cbMag.AddString(L"REPLICATE");
	m_cbMag.AddString(L"BILINEAR");
	m_cbMag.AddString(L"CUBIC");
	m_cbMag.AddString(L"NONE");
	m_cbMag.SetCurSel(dps.m_nMagnification);
	
	m_cbMaxDensity.AddString(L"DEFAULT");
	m_cbMaxDensity.SetCurSel(dps.m_nMaxDensity);
	
	m_cbMediumType.AddString(L"DEFAULT");
	m_cbMediumType.AddString(L"CLEAR FILM");
	m_cbMediumType.AddString(L"BLUE FILM");
	m_cbMediumType.SetCurSel(dps.m_nMediumType);

	m_cbMinDensity.AddString(L"DEFAULT");
	m_cbMinDensity.SetCurSel(dps.m_nMinDensity);

//	m_cbNoOfCopy.AddString(L"DEFAULT");
	m_cbNoOfCopy.AddString(L"1");
	m_cbNoOfCopy.AddString(L"2");
	m_cbNoOfCopy.AddString(L"3");
	m_cbNoOfCopy.SetCurSel(dps.m_nNoOfCopy);

	m_cbOrientation.AddString(L"DEFAULT");
	m_cbOrientation.AddString(L"PORTRAIT");
	m_cbOrientation.AddString(L"LANDSCAPE");
	m_cbOrientation.SetCurSel(dps.m_nOrientation);
	
	m_cbPriority.AddString(L"DEFAULT");
	m_cbPriority.AddString(L"HIGH");
	m_cbPriority.AddString(L"MED");
	m_cbPriority.AddString(L"LOW");
	m_cbPriority.SetCurSel(dps.m_nPriority);

	m_cbResolutionID.AddString(L"DEFAULT");
	m_cbResolutionID.AddString(L"STANDARD");
	m_cbResolutionID.AddString(L"HIGH");
	m_cbResolutionID.SetCurSel(dps.m_nPriority);

	m_cbSizeOfMedia.AddString(L"DEFAULT");
	m_cbSizeOfMedia.AddString(L"8INX10IN");
	m_cbSizeOfMedia.AddString(L"10INX12IN");
	m_cbSizeOfMedia.AddString(L"10INX14IN");
	m_cbSizeOfMedia.AddString(L"11INX14IN");
	m_cbSizeOfMedia.AddString(L"14INX14IN");
	m_cbSizeOfMedia.AddString(L"14INX17IN");
	m_cbSizeOfMedia.SetCurSel(dps.m_nSizeOfMedia);

	m_ckSmoothImage.SetCheck(dps.m_bSmoothImage);
	m_ckSmoothImage.ShowWindow(SW_HIDE);
	m_ckSupport12Bit.SetCheck(dps.m_bSupport12Bit);
	m_ckSupportCrop.SetCheck(dps.m_bSupportCrop);
	m_ckSupportImage.SetCheck(dps.m_bSupportImage);
	m_ckSupportImage.ShowWindow(SW_HIDE);
	m_ckSupportTrim.SetCheck(dps.m_bSupportTrim);

	m_lcDicomPrintList.InsertColumn(0, _T("AE TITLE"), LVCFMT_LEFT, 200);
	m_lcDicomPrintList.InsertColumn(1, _T("HOSTNAME"), LVCFMT_LEFT, 200);
	m_lcDicomPrintList.InsertColumn(2, _T("PORT"), LVCFMT_LEFT, 100);
	m_lcDicomPrintList.SetExtendedStyle(m_lcDicomPrintList.GetExtendedStyle()| LVS_EX_SINGLEROW | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);


	int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
	m_lcDicomPrintList.DeleteAllItems();

	for (int i = 0; i < nSize; i++)
	{
		CDicomPrintSetting dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];

		m_lcDicomPrintList.InsertItem(i, dps.m_strAETitle, 0);
		m_lcDicomPrintList.SetItem(i, 1, LVIF_TEXT, dps.m_strHostname, 0, NULL, NULL, NULL);
		m_lcDicomPrintList.SetItem(i, 2, LVIF_TEXT, dps.m_strPortNo, 0, NULL, NULL, NULL);
	}
	if (nSize > 0) 	m_lcDicomPrintList.SetSelectionMark(0);

	SetCBRect();

	m_progDcmPrint;
	m_stStatusOfDcmPrint;
}

void CDicomPrintDlg::SetCBRect()
{
	CRect rtSize;

	m_cbBorderDensity.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbBorderDensity.MoveWindow(&rtSize);

	m_cbDest.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbDest.MoveWindow(&rtSize);

	m_cbDispFormat.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbDispFormat.MoveWindow(&rtSize);

	m_cbDispFormat2.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbDispFormat2.MoveWindow(&rtSize);

	m_cbEmptyImageDensity.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbEmptyImageDensity.MoveWindow(&rtSize);

	m_cbMag.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbMag.MoveWindow(&rtSize);

	m_cbMaxDensity.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbMaxDensity.MoveWindow(&rtSize);

	m_cbMediumType.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbMediumType.MoveWindow(&rtSize);

	m_cbMinDensity.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbMinDensity.MoveWindow(&rtSize);

	m_cbNoOfCopy.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbNoOfCopy.MoveWindow(&rtSize);

	m_cbOrientation.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbOrientation.MoveWindow(&rtSize);

	m_cbPriority.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbPriority.MoveWindow(&rtSize);

	m_cbResolutionID.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbResolutionID.MoveWindow(&rtSize);

	m_cbSizeOfMedia.GetWindowRect(&rtSize);
	ScreenToClient(&rtSize);
	rtSize.bottom += 150;
	m_cbSizeOfMedia.MoveWindow(&rtSize);
}
/*
m_btnPrint;
m_btnPrtSetting;
m_cbBorderDensity;
m_cbDest;
m_cbDispFormat;
m_cbEmptyImageDensity;
m_cbMag;
m_cbMaxDensity;
m_cbMediumType;
m_cbMinDensity;
m_cbNoOfCopy;
m_cbOrientation;
m_cbPriority;
m_cbResolutionID;
m_cbSizeOfMedia;
m_ckSmoothImage;
m_ckSupport12Bit;
m_ckSupportCrop;
m_ckSupportImage;
m_ckSupportTrim;
m_lcDicomPrintList;
m_progDcmPrint;
m_stStatusOfDcmPrint;
*/

BOOL CDicomPrintDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class
	NMHDR* pNMHDR = (NMHDR*)lParam;
	
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (wParam == IDC_DICOM_PRINT_LIST)
	{
		if (pNMHDR->code == NM_CLICK)
		{
			NMITEMACTIVATE* pNMItemActivate = (NMITEMACTIVATE*)lParam;
			if (pNMItemActivate->iItem >= 0)
			{
				//int nSelected = m_lcReportTempList.GetSelectedColumn();

				POSITION pos = m_lcDicomPrintList.GetFirstSelectedItemPosition();
				if (pos)
				{
					int nItem = m_lcDicomPrintList.GetNextSelectedItem(pos);
					CString strAETitle = m_lcDicomPrintList.GetItemText(nItem, 0);

					int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
					for (int i = 0; i < nSize; i++)
					{
						CDicomPrintSetting dps;
						dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
						if (strAETitle == dps.m_strAETitle)
						{
							if (dps.m_nBorderDensity > 4)
							{
								CString strText;
								strText.Format(L"%d", dps.m_nBorderDensity);
								m_cbBorderDensity.SetWindowTextW(strText);
							}
							else
								m_cbBorderDensity.SetCurSel(dps.m_nBorderDensity);

							m_cbDest.SetCurSel(dps.m_nDestination);
							//m_cbDispFormat.SetCurSel(dps.m_nDispFormat);
							//m_cbDispFormat2.SetCurSel(dps.m_nDispFormat2);
							if (dps.m_nEmptyImageDensity > 4)
							{
								CString strText;
								strText.Format(L"%d", dps.m_nEmptyImageDensity);
								m_cbEmptyImageDensity.SetWindowTextW(strText);
							}
							else
								m_cbEmptyImageDensity.SetCurSel(dps.m_nEmptyImageDensity);

							m_cbMag.SetCurSel(dps.m_nMagnification);
							if (dps.m_nMaxDensity > 4)
							{
								CString strText;
								strText.Format(L"%d", dps.m_nMaxDensity);
								m_cbMaxDensity.SetWindowTextW(strText);
							}
							else
								m_cbMaxDensity.SetCurSel(dps.m_nMaxDensity);

							m_cbMediumType.SetCurSel(dps.m_nMediumType);
							
							if (dps.m_nMinDensity > 4)
							{
								CString strText;
								strText.Format(L"%d", dps.m_nMinDensity);
								m_cbMinDensity.SetWindowTextW(strText);
							}
							else
								m_cbMinDensity.SetCurSel(dps.m_nMinDensity);
							//m_cbNoOfCopy.SetCurSel(dps.m_nNoOfCopy);
							m_cbOrientation.SetCurSel(dps.m_nOrientation);
							m_cbPriority.SetCurSel(dps.m_nPriority);
							m_cbResolutionID.SetCurSel(dps.m_nPriority);
							m_cbSizeOfMedia.SetCurSel(dps.m_nSizeOfMedia);

							m_ckSmoothImage.SetCheck(dps.m_bSmoothImage);
							m_ckSupport12Bit.SetCheck(dps.m_bSupport12Bit);
							m_ckSupportCrop.SetCheck(dps.m_bSupportCrop);
							m_ckSupportImage.SetCheck(dps.m_bSupportImage);
							m_ckSupportTrim.SetCheck(dps.m_bSupportTrim);

							/*
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSmoothImage = m_ckSmoothImage.GetCheck();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportCrop = m_ckSupportCrop.GetCheck();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportImage = m_ckSupportImage.GetCheck();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportTrim = m_ckSupportTrim.GetCheck();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = m_cbBorderDensity.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDestination = m_cbDest.GetCurSel();

							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat = m_cbDispFormat.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat2 = m_cbDispFormat2.GetCurSel();

							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMagnification = m_cbMag.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = m_cbMaxDensity.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMediumType = m_cbMediumType.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = m_cbMinDensity.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nPriority = m_cbPriority.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nResolutionID = m_cbResolutionID.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strHostname = dps.m_strHostname;
							pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strPortNo = dps.m_strPortNo;
							*/
							break;
						}
					}
				}
			}
		}
	}

	return CDialogEx::OnNotify(wParam, lParam, pResult);
}


void CDicomPrintDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDicomPrintList.GetFirstSelectedItemPosition();
	if (pos)
	{
		int nItem = m_lcDicomPrintList.GetNextSelectedItem(pos);
		CString strAETitle = m_lcDicomPrintList.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
		for (int i = 0; i < nSize; i++)
		{
			CDicomPrintSetting dps;
			dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
			if (strAETitle == dps.m_strAETitle)
			{
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSmoothImage = m_ckSmoothImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupport12Bit = m_ckSupport12Bit.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportCrop = m_ckSupportCrop.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportImage = m_ckSupportImage.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_bSupportTrim = m_ckSupportTrim.GetCheck();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = m_cbBorderDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity < 0)
				{
					CString strText;
					m_cbBorderDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nBorderDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDestination = m_cbDest.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat = m_cbDispFormat.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nDispFormat2 = m_cbDispFormat2.GetCurSel();

				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = m_cbEmptyImageDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity < 0)
				{
					CString strText;
					m_cbEmptyImageDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nEmptyImageDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMagnification = m_cbMag.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = m_cbMaxDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity < 0)
				{
					CString strText;
					m_cbMaxDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMaxDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMediumType = m_cbMediumType.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = m_cbMinDensity.GetCurSel();
				if (pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity < 0)
				{
					CString strText;
					m_cbMinDensity.GetWindowTextW(strText);
					pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nMinDensity = _tstoi(strText);
				}
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nNoOfCopy = m_cbNoOfCopy.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nPriority = m_cbPriority.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nResolutionID = m_cbResolutionID.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nSizeOfMedia = m_cbSizeOfMedia.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_nOrientation = m_cbOrientation.GetCurSel();
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strHostname = dps.m_strHostname;
				pBox->m_pUserProfile->m_BD.m_vDcmPrint[i].m_strPortNo = dps.m_strPortNo;
				break;
			}
		}
	}
	CDialogEx::OnClose();
}


void CDicomPrintDlg::OnBtnPrtDelete()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDicomPrintList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_lcDicomPrintList.GetNextSelectedItem(pos);
		CString strAETitle = m_lcDicomPrintList.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_BD.m_vDcmPrint.size();
		for (int i = 0; i < nSize; i++)
		{
			CDicomPrintSetting dps;
			dps = pBox->m_pUserProfile->m_BD.m_vDcmPrint[i];
			if (strAETitle == dps.m_strAETitle)
			{
				pBox->m_pUserProfile->m_BD.m_vDcmPrint.erase(pBox->m_pUserProfile->m_BD.m_vDcmPrint.begin()+i);
				m_lcDicomPrintList.DeleteItem(nItem);
				break;
			}
		}
	}
}

BOOL CDicomPrintDlg::CheckStringIsNum(CString str)
{
	int nCount = str.GetLength();
	for (int i = 0; i < nCount; i++)
	{
		wchar_t cNum = str[i];
		if ((cNum < L'0') || (cNum > L'9'))
		{
			return FALSE;
		}
	}
	return TRUE;
}

void CDicomPrintDlg::OnEditChangeBorderDensity()
{
	// TODO: Add your control notification handler code here
	CString strText;
	m_cbBorderDensity.GetWindowTextW(strText);
	if (CheckStringIsNum(strText) == FALSE)
	{
		int nCount = strText.GetLength();
		if (nCount > 0)
		{
			m_cbBorderDensity.SetWindowTextW(L"");
		}
	}
}


void CDicomPrintDlg::OnEditChangeEmptyImageDensity()
{
	// TODO: Add your control notification handler code here
	CString strText;
	m_cbEmptyImageDensity.GetWindowTextW(strText);
	if (CheckStringIsNum(strText) == FALSE)
	{
		int nCount = strText.GetLength();
		if (nCount > 0)
		{
			m_cbEmptyImageDensity.SetWindowTextW(L"");
		}
	}
}


void CDicomPrintDlg::OnEditChangeMaxDensity()
{
	// TODO: Add your control notification handler code here
	CString strText;
	m_cbMaxDensity.GetWindowTextW(strText);
	if (CheckStringIsNum(strText) == FALSE)
	{
		int nCount = strText.GetLength();
		if (nCount > 0)
		{
			m_cbMaxDensity.SetWindowTextW(L"");
		}
	}
}


void CDicomPrintDlg::OnEditChangeMinDensity()
{
	// TODO: Add your control notification handler code here
	CString strText;
	m_cbMinDensity.GetWindowTextW(strText);
	if (CheckStringIsNum(strText) == FALSE)
	{
		int nCount = strText.GetLength();
		if (nCount > 0)
		{
			m_cbMinDensity.SetWindowTextW(L"");
		}
	}
}

// Delete all file and directory; need to insert same path to 2 parameter.
BOOL CDicomPrintDlg::RemoveAllDirectory(CString strPath, CString strOriginPath)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");
	
	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do{
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					RemoveAllDirectory(strPath2, strOriginPath);
				}
				else
				{
					if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					{
						SetFileAttributes(strPath + _T("\\") + stFindFileBuf.cFileName, FILE_ATTRIBUTE_NORMAL);
					}
					DeleteFile((LPCTSTR)(strPath + _T("\\") + stFindFileBuf.cFileName));
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	if (strPath != strOriginPath)
	{
		DeleteFileRecycleBin(strPath, FALSE);
		CFileFind find;
		/*
		if (_waccess(strPath, 06) == 0)
		{
			RemoveDirectory(strPath);
		}
		else
		{
			int a = 1;
		}*/
	}
	return TRUE;
}

//HRESULT DeleteFileRecycleBin(LPCTSTR szFilename)
HRESULT DeleteFileRecycleBin(CString strFilename, BOOL useRecycleBin)
{
	//if (szFilename == NULL)
	if (strFilename.GetLength() > 0)
		return E_POINTER;
	// Unicode UTF-16 로 문자열 변경  
	//CT2W wszFileToDelete(szFilename);

	// Initialize COM engine  
	HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);
	if (SUCCEEDED(hr))
	{
		// Create COM instance of IFileOperation  
		IFileOperation *pfo = NULL;
		hr = CoCreateInstance(CLSID_FileOperation, NULL, CLSCTX_ALL, IID_PPV_ARGS(&pfo));

		if (SUCCEEDED(hr))
		{
			DWORD flags = FOF_SILENT |    // do not display progress dialog-box  
				FOF_NOCONFIRMATION | FOF_NOCONFIRMMKDIR |
				FOF_NOERRORUI;   // do not display error message to the user  

			if (useRecycleBin) flags |= FOF_ALLOWUNDO;

			// Set parameters for current operation  
			hr = pfo->SetOperationFlags( flags );

			if (SUCCEEDED(hr))
			{
				// Create IShellItem instance associated to file to delete  
				IShellItem *psiFileToDelete = NULL;
				//hr = SHCreateItemFromParsingName(wszFileToDelete, NULL, IID_PPV_ARGS(&psiFileToDelete));
				hr = SHCreateItemFromParsingName(strFilename, NULL, IID_PPV_ARGS(&psiFileToDelete));
				if (SUCCEEDED(hr))
				{
					// Declare this shell item (file) to be deleted  
					hr = pfo->DeleteItem(psiFileToDelete, NULL);
				}
				// Cleanup file-to-delete shell item  
				psiFileToDelete->Release();
			}
			if (SUCCEEDED(hr))
			{
				// Perform the deleting operation  
				hr = pfo->PerformOperations();
			}
		}
		// Cleanup file operation object  
		pfo->Release();
	}
	// Cleanup COM  
	CoUninitialize();
	return hr;
}

HBRUSH CDicomPrintDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
	case CTLCOLOR_STATIC:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	case CTLCOLOR_BTN:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
		//CRect rt;
		//GetClientRect(rt);

		//CBrush brush, *poldbrush = NULL, brushTitle;

		//brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
		//poldbrush = pDC->SelectObject(&brush);

		//pDC->Rectangle(&rt);
		//pDC->SelectObject(poldbrush);

		return  (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CDicomPrintDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	pen.CreatePen(PS_SOLID, 4, DEFAULT_BK_COL_LIGHT);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	dc.Rectangle(&rt);

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}
