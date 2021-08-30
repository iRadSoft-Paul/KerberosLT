// AdminSettingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AdminSettingDlg.h"
#include "afxdialogex.h"
#include "AdminLoginDlg.h"
#include "LoginLicenseDlg.h"
#include "ConfigDetectorDlg.h"
#include "UpdateHardwareKeyDlg.h"
// CAdminSettingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAdminSettingDlg, CDialogEx)

CAdminSettingDlg::CAdminSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADMIN_SETTING, pParent)
{

}

CAdminSettingDlg::~CAdminSettingDlg()
{
}

void CAdminSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}


BEGIN_MESSAGE_MAP(CAdminSettingDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_ADMIN_PWD_CHANGE, &CAdminSettingDlg::OnBtnAdminPwdChange)
	ON_BN_CLICKED(IDC_BTN_DEMO_LIC_INSERT, &CAdminSettingDlg::OnBtnDemoLicInsert)
	ON_BN_CLICKED(IDC_BTN_DETECTOR_SETTING, &CAdminSettingDlg::OnBtnDetectorSetting)
	ON_BN_CLICKED(IDC_BTN_HARDWARE_KEY_UPDATE, &CAdminSettingDlg::OnBtnHardwareKeyUpdate)
END_MESSAGE_MAP()


// CAdminSettingDlg 메시지 처리기입니다.


void CAdminSettingDlg::OnBtnAdminPwdChange()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CAdminLoginDlg dlg;
	dlg.DoModal();
}


void CAdminSettingDlg::OnBtnDemoLicInsert()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다
	CLoginLicenseDlg dlg;
	dlg.DoModal();
}


void CAdminSettingDlg::OnBtnDetectorSetting()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CConfigDetectorDlg dlg;
	dlg.DoModal();
}


void CAdminSettingDlg::OnBtnHardwareKeyUpdate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUpdateHardwareKeyDlg dlg;
	
	dlg.DoModal();

}
