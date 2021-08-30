// ExportDlg.cpp : implementation file
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ExportDlg.h"
#include "afxdialogex.h"
#include "Study.h"
#include "Series.h"
#include "ImageObject.h"
#include "UniImage.h"
#include "resource.h"

// CExportDlg dialog

IMPLEMENT_DYNAMIC(CExportDlg, CDialogEx)

CExportDlg::CExportDlg(CWnd* pParent /*=NULL*/, CStudy* pStudy)
	: CDialogEx(CExportDlg::IDD, pParent)
	, m_nExportType(0)
	, m_nExportImageType(0)
{
	m_pStudy = NULL;
	m_pStudy = pStudy;
}

CExportDlg::~CExportDlg()
{
}

void CExportDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_EDIT_EXPORT_FOLDER, m_edExportFolder);
	DDX_Radio(pDX, IDC_RADIO_EXPORT_ALL_IMAGE, m_nExportType);
	DDX_Radio(pDX, IDC_RADIO_EXPORT_BMP, m_nExportImageType);
}


BEGIN_MESSAGE_MAP(CExportDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_EXPORT_FOLDER, &CExportDlg::OnBtnExportFolder)
	ON_BN_CLICKED(IDOK, &CExportDlg::OnBtnExport)
END_MESSAGE_MAP()


// CExportDlg message handlers
void CExportDlg::OnBtnExportFolder()
{
	// TODO: Add your control notification handler code here
	CXTPBrowseDialog dlg;
	dlg.SetTitle(_T("Select Export Directory"));

	if (dlg.DoModal() == IDOK)
	{
		m_strDirectory = dlg.GetSelPath();
		m_edExportFolder.SetWindowTextW(m_strDirectory);
		//UpdateData(FALSE);
	}
}

BOOL CExportDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	m_nExportType = 0;
	m_nExportImageType = 0;

	UpdateData(FALSE);
	return TRUE;  // return TRUE unless you set the focus to a control
	// EXCEPTION: OCX Property Pages should return FALSE
}

#define NONE 0
#define LZW  1
#define PB   2
#define G3   3
#define G4   4
void CExportDlg::OnBtnExport()
{
	// TODO: Add your control notification handler code here
	UpdateData(TRUE);
	int comp = 0, quality = 0;
	CString strDirectory;
	if (m_pStudy != NULL)
	{
		int nSeriesNo = m_pStudy->GetSeriesNum();
		for (int i = 0; i < nSeriesNo; i++)
		{
			CSeries* pSeries = m_pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				int nImageNo = pSeries->GetImageNum();
				for (int j = 0; j < nImageNo; j++)
				{
					CImageObject* pIO = pSeries->GetImageObject(j);
					if (m_nExportType == 0) // export all
					{
						if (pIO != NULL)
						{
							if (pIO->m_pUniImage != NULL)
							{
								if (pIO->m_pUniImage->m_pImageDes != NULL)
								{
									strDirectory = m_strDirectory;
									strDirectory += (L"\\" + pIO->m_ObjectContent.m_strFilename);
									strDirectory = strDirectory.Left(strDirectory.GetLength() - 3);
									switch (m_nExportImageType)
									{
									case 0:
										strDirectory += L"bmp";
										savebmp(strDirectory, pIO->m_pUniImage->m_pImageDes, 0);
										break;
									case 1:
										strDirectory += L"jpg";
										quality = 100;
										savejpg(strDirectory, pIO->m_pUniImage->m_pImageDes, quality);
										break;
									case 2:
										strDirectory += L"png";
										comp = PNGALLFILTERS | PNGINTERLACE;
										savepng(strDirectory, pIO->m_pUniImage->m_pImageDes, comp);
										break;
									case 3:
										strDirectory += L"tif";
										comp = NONE;
										savetif(strDirectory, pIO->m_pUniImage->m_pImageDes, comp);
										break;
									default:
										break;
									}
								}
							}
						}
					}
					else if (m_nExportType == 1) // selected image
					{
						if (pIO != NULL)
						{
							if (pIO->m_pUniImage != NULL)
							{
								if (pIO->m_pUniImage->m_bSelected == TRUE)
								{
									if (pIO->m_pUniImage->m_pImageDes != NULL)
									{
										strDirectory = m_strDirectory;
										strDirectory += (L"\\" + pIO->m_ObjectContent.m_strFilename);
										strDirectory = strDirectory.Left(strDirectory.GetLength() - 3);
										switch (m_nExportImageType)
										{
										case 0:
											strDirectory += L"bmp";
											savebmp(strDirectory, pIO->m_pUniImage->m_pImageDes, 0);
											break;
										case 1:
											strDirectory += L"jpg";
											quality = 100;
											savejpg(strDirectory, pIO->m_pUniImage->m_pImageDes, quality);
											break;
										case 2:
											strDirectory += L"png";
											comp = PNGALLFILTERS | PNGINTERLACE;
											savepng(strDirectory, pIO->m_pUniImage->m_pImageDes, comp);
											break;
										case 3:
											strDirectory += L"tif";
											comp = NONE;
											savetif(strDirectory, pIO->m_pUniImage->m_pImageDes, comp);
											break;
										default:
											break;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	CDialogEx::OnOK();
}