// ImportDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ImportDlg.h"
#include "afxdialogex.h"

#include "UniDataBox.h"
#include "Detector.h"

#include "definition.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "UniImage.h"
#include "Patient.h"
#include "ExamBuilder.h"
#include "ImageObject.h"

extern CRITICAL_SECTION g_CritSend;
extern CRITICAL_SECTION g_CritMWL;

extern CString g_strSpoolDirectory;
extern CString g_strErrorDirectory;
extern CString g_strLogDirectory;
extern CString g_strTempDirectory;
extern CString g_strTempImage;
extern CString g_strImageSpool;

extern BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL AccessFile(CString strPath);
extern UINT WINAPI ProcessImageSpool(void* pArgument);
extern CString GetFileName(CString strFullPath);

// CImportDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CImportDlg, CDialogEx)
extern BOOL MakeAllDirectory(CString strFullPath, BOOL bNetwork);
extern BOOL RemoveAllDirectoryWrap(CString strPath);
extern BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
extern BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL ScanDirectoryN(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL AccessFile(CString strPath);

CImportDlg::CImportDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_IMPORT_IMAGE, pParent)
{

}

CImportDlg::~CImportDlg()
{
}

void CImportDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	//  DDX_Control(pDX, IDC_COMBO1, m_cbSelDetector);
	DDX_Control(pDX, IDC_CB_SEL_DETECTOR_IMPORT, m_cbSelDetector);
	DDX_Control(pDX, IDC_BTN_IMPORT_IMAGE, m_btnImportImage);
	DDX_Control(pDX, IDC_ST_SCAN_INFO, m_stScanInfo);
}


BEGIN_MESSAGE_MAP(CImportDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CImportDlg::OnOk)
	ON_BN_CLICKED(IDC_BTN_IMPORT_IMAGE, &CImportDlg::OnBtnImportImage)
	ON_BN_CLICKED(IDC_BTN_DELETE_IMAGE, &CImportDlg::OnBtnDeleteImage)
	ON_BN_CLICKED(IDC_BTN_SCAN_IMAGE, &CImportDlg::OnBtnScanImage)
END_MESSAGE_MAP()


// CImportDlg 메시지 처리기입니다.


void CImportDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnOK();
}


void CImportDlg::OnBtnImportImage()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CDetector* pDet = NULL;
	CString strText;

	int nCurSel = m_cbSelDetector.GetCurSel();

	m_cbSelDetector.GetLBText(nCurSel, strText);

	int nDetNum = pBox->GetUseDetectorNum();
	
	for (int i = 0; i < nDetNum; i++)
	{
		pDet = pBox->GetDetectorInstance(i);
		if (strText == pDet->m_strAlias)
		{
			break;
		}
		pDet = NULL;
	}
	if (pDet != NULL)
	{
		if (pBox->m_bStandAlone == FALSE)
		{
			pDet->LoadSavedImageList();
			int nCount = pDet->GetSavedImageNum();
			for (int i = 0; i < nCount; i++)
			{
				CString strFile;
				strFile = pDet->GetSavedFileName(i);
				//pDet->GetSavedImage(strFile);
			}
		}
		else
		{
			int nCount = m_csaList.GetCount();
			for (int i = 0; i < nCount; i++)
			{
				CString strFile;
				strFile = m_csaList.GetAt(i);
				Import (strFile);
			}
		}
	}
}


BOOL CImportDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	int nDetNum = pBox->GetUseDetectorNum();
	for (int i = 0; i < nDetNum; i++)
	{
		CDetector* pDet = pBox->GetDetectorInstance(i);

		if (pBox->m_bStandAlone == FALSE)
		{
			if (pDet->m_bInitialized == TRUE)
			{
				m_cbSelDetector.AddString(pDet->m_strAlias);
			}
		}
		else
		{
			m_cbSelDetector.AddString(pDet->m_strAlias);
		}
	}
	m_cbSelDetector.SetCurSel(0);



	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CImportDlg::OnBtnDeleteImage()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDet = NULL;
	CString strText;
	int nCurSel = m_cbSelDetector.GetCurSel();

	m_cbSelDetector.GetLBText(nCurSel, strText);

	int nDetNum = pBox->GetUseDetectorNum();
	for (int i = 0; i < nDetNum; i++)
	{
		pDet = pBox->GetDetectorInstance(i);
		if (strText == pDet->m_strAlias)
		{
			break;
		}
		pDet = NULL;
	}
	if (pDet != NULL)
	{
		if (pBox->m_bStandAlone == FALSE)
		{
			pDet->DeleteAllSavedImage();
		}
		else
		{

		}
	}
}


void CImportDlg::OnBtnScanImage()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDet = NULL;
	CString strText;

	int nCurSel = m_cbSelDetector.GetCurSel();

	m_cbSelDetector.GetLBText(nCurSel, strText);

	int nDetNum = pBox->GetUseDetectorNum();

	for (int i = 0; i < nDetNum; i++)
	{
		pDet = pBox->GetDetectorInstance(i);
		if (strText == pDet->m_strAlias)
		{
			break;
		}
		pDet = NULL;
	}

	if (pDet != NULL)
	{
		if (pBox->m_bStandAlone == FALSE)
		{
			if (pDet->LoadSavedImageList() == TRUE)
			{
				int nSaved = pDet->GetSavedImageNum();
				CString strTemp;
				strTemp.Format(L"%d Saved Image are in Detector.", nSaved);
				m_stScanInfo.SetWindowTextW(strTemp);
			}
		}
		else
		{
			CString strDirectory;
			CXTPBrowseDialog dlg;
			dlg.SetTitle(_T("Select Scan Directory"));
			if (dlg.DoModal() == IDOK)
			{
				strDirectory = dlg.GetSelPath();
				// Scan Directory
				m_csaList.RemoveAll();
				ScanDirectoryN(strDirectory, &m_csaList, _T("raw"), TRUE);

				CString strTemp;
				strTemp.Format(L"%d Saved Image are in Detector.", m_csaList.GetCount());
				m_stScanInfo.SetWindowTextW(strTemp);
			}
		}
	}
}

BOOL CImportDlg::Import(CString strFilename)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CExamBuilder* pEB = CExamBuilder::GetInstance();

	CDetector *pDec = pBox->GetCurrentDetector();
	pDec->m_strFilePath = strFilename;

	CStudy* pStudy = pEB->CreateDummyStudy(strFilename);
	CSeries* pSeries = NULL;
	if (pStudy != NULL)
	{
		pSeries = pEB->BuildDummySeries(pStudy);
	}

	CUniImage* pUniImage = NULL;
	if (pSeries != NULL && pStudy != NULL)
	{
		CImageObject* pIO = pSeries->GetImageObject(0);

		if (pIO != NULL)
		{
			if (pIO->m_pUniImage != NULL)
			{
				if (pIO->m_pUniImage->m_pImageDes == NULL)
				{
					pUniImage = pEB->ImportSavedImage(pStudy, pSeries, pDec);
					if (pUniImage != NULL)
					{
						if (pEB->SaveStudy(pStudy) == TRUE)
						{
							FromTempToSpool();
							ProcessImageSpool(NULL);

							pStudy->Clean();

							delete pStudy;

							return TRUE;
						}
					}
				}
			}
		}
	}
	return FALSE;
}

BOOL CImportDlg::FromTempToSpool()
{
	BOOL bFail = FALSE;
	CString strSrc, strDest;
	CStringArray csaList, csaListDestToMove, csaListDestDirectory;

	ScanDirectory(g_strTempImage, &csaList, _T("dcm"), TRUE);

	int nCount = csaList.GetCount();
	if (nCount > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			strSrc = csaList.GetAt(i);
			strDest = g_strImageSpool + GetFileName(strSrc);
			if (MoveToDest(strSrc, strDest) == FALSE)
			{
				bFail = TRUE;
				break;
			}
		}
	}
	return !bFail;
}

BOOL CImportDlg::MoveToDest(CString strSrc, CString strDest)
{
	CString strLog;
	if (MoveFileEx(strSrc, strDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
	{
		DWORD dwError = GetLastError();
		strLog.Format(L"Generated image moving fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, strDest);
		UniTrace(strLog);
		if (!g_strErrorDirectory.IsEmpty())
		{
			CString strFilename = strSrc.Right(strSrc.GetLength() - (strSrc.ReverseFind('\\') + 1));
			if (MoveFileEx(strSrc, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
			{
				DWORD dwError = GetLastError();
				strLog.Format(L"Uncompressed image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"Uncompressed image moved to Error Folder: src-'%s' dest-'%s' \n", strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
		}
		return FALSE;
	}
	else
	{
		strLog.Format(L"Moving generated image is successful from %s to %s \n", strSrc, strDest);
		UniTrace(strLog);
		return TRUE;
	}
}