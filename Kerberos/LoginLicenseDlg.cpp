// LoginLicenseDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "LoginLicenseDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UniFBManager.h"
#include "UniCipherManager.h"

// CLoginLicenseDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CLoginLicenseDlg, CDialogEx)

CLoginLicenseDlg::CLoginLicenseDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_LOGIN_LICENSE, pParent)
{

}

CLoginLicenseDlg::~CLoginLicenseDlg()
{
}

void CLoginLicenseDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_SYSTEM_KEY, m_edSystemKey);
	DDX_Control(pDX, IDC_ED_LICENSE_KEY, m_edLicenseKey);
}


BEGIN_MESSAGE_MAP(CLoginLicenseDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_LIC_VERIFY, &CLoginLicenseDlg::OnBtnLicVerify)
	ON_BN_CLICKED(IDC_BTN_LIC_RESET, &CLoginLicenseDlg::OnBtnLicReset)
	ON_BN_CLICKED(IDOK, &CLoginLicenseDlg::OnOk)
END_MESSAGE_MAP()


// CLoginLicenseDlg 메시지 처리기입니다.


void CLoginLicenseDlg::OnBtnLicVerify()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	CString strLicense;
	m_edLicenseKey.GetWindowTextW(strLicense);

	//if (pCipher->LicenseVerify(strLicense) == TRUE)
	if (pCipher->LicenseVerifyDetector(strLicense) == TRUE)
	{
		int nExamNum = _tstoi(pCipher->m_strExamNum);
		if (nExamNum > 0)
		{
			CSystemInfo sys;
			sys.m_nSystemKey = -1;
			sys.m_strProfile = L"DEMO_LICENSE";
			sys.m_strSystemValue = strLicense;

			m_edLicenseKey.SetReadOnly();
			pFBM->DeleteSystemProfile(L"REGULAR_LICENSE");
			pFBM->DeleteSystemProfile(L"DEMO_LICENSE");
			if (pFBM->InsertNewSystemProfile(sys) == TRUE)
			{
				pBox->SetLicenseType(L"DEMO");
				AfxMessageBox(L"Demo License Verified");
			}
		}
		else
		{
			CSystemInfo sys;
			sys.m_nSystemKey = -1;
			sys.m_strProfile = L"REGULAR_LICENSE";
			sys.m_strSystemValue = strLicense;

			m_edLicenseKey.SetReadOnly();
			pFBM->DeleteSystemProfile(L"REGULAR_LICENSE");
			pFBM->DeleteSystemProfile(L"DEMO_LICENSE");
			if (pFBM->InsertNewSystemProfile(sys) == TRUE)
			{
				pBox->SetLicenseType(L"REGULAR");
				AfxMessageBox(L"Regular License Verified");
			}
		}
	}
	else
	{
		AfxMessageBox(L"Fail to verify License");
	}
}


void CLoginLicenseDlg::OnBtnLicReset()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();

	if (pFBM->DeleteSystemProfile(L"DEMO_LICENSE") == TRUE)
	{
		pBox->SetLicenseType(L"");
		m_edLicenseKey.SetReadOnly(FALSE);
		AfxMessageBox(L"Demo license is deleted");
	}
	if (pFBM->DeleteSystemProfile(L"REGULAR_LICENSE") == TRUE)
	{
		pBox->SetLicenseType(L"");
		m_edLicenseKey.SetReadOnly(FALSE);
		AfxMessageBox(L"Regular license is deleted");
	}
}


void CLoginLicenseDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnOK();
}


BOOL CLoginLicenseDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	CString strLicenseType = pBox->GetLicenseType();
	if (strLicenseType == L"DEMO")
	{
		CString strLicense;
		pFBM->GetSystemInfo(L"DEMO_LICENSE", &strLicense);
		if (strLicense.GetLength() > 0)
		{
			m_edLicenseKey.SetWindowTextW(strLicense);
			m_edLicenseKey.SetReadOnly();
		}
	}
	CString strSystemKey = pCipher->GetSystemKey();
	m_edSystemKey.SetWindowTextW(strSystemKey);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
