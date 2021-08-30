// UpdateHardwareKeyDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UpdateHardwareKeyDlg.h"
#include "afxdialogex.h"
#include "UniCipherManager.h"
#include "MainFrm.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniFBManager.h"

// CUpdateHardwareKeyDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CUpdateHardwareKeyDlg, CDialogEx)

CUpdateHardwareKeyDlg::CUpdateHardwareKeyDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_UPDATE_HD_KEY, pParent)
{

}

CUpdateHardwareKeyDlg::~CUpdateHardwareKeyDlg()
{
}

void CUpdateHardwareKeyDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_UPDATE_HD_KEY, m_edUpdateHDKey);
	DDX_Control(pDX, IDC_ED_HID, m_edHID);
}


BEGIN_MESSAGE_MAP(CUpdateHardwareKeyDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_UPDATE_HD_KEY, &CUpdateHardwareKeyDlg::OnBtnUpdateHdKey)
	ON_BN_CLICKED(IDOK, &CUpdateHardwareKeyDlg::OnBnClickedOk)
	ON_BN_CLICKED(IDC_BTN_GET_HID, &CUpdateHardwareKeyDlg::OnBnClickedBtnGetHid)
END_MESSAGE_MAP()


// CUpdateHardwareKeyDlg 메시지 처리기입니다.


void CUpdateHardwareKeyDlg::OnBtnUpdateHdKey()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniCipherManager * pCipher = CUniCipherManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLic;
	m_edUpdateHDKey.GetWindowTextW(strLic);
	if (strLic.GetLength() > 0)
	{
		if (pCipher->CheckRockey() == TRUE)
		{
			if (pCipher->ValidateRockeyUpdate(strLic) == TRUE)
			{
				if (pCipher->UpdateRockey(strLic) == TRUE)
				{
					AfxMessageBox(L"Successful to update license");
				}
				else
				{
					AfxMessageBox(L"Fail to update license");
				}
			}
			else
			{
				AfxMessageBox(L"Inserted License is invalid with current Hardware Key. Please check the Hardware Key or License");
			}
		}
		else
		{
			AfxMessageBox(L"Please check Hardware Key is inserted in USB Port.");
		}
		
	}
}

void CUpdateHardwareKeyDlg::OnBnClickedBtnGetHid()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniCipherManager * pCipher = CUniCipherManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CString strLic;
	
	//if (strLic.GetLength() > 0)
	{
		if (pCipher->CheckRockey() == TRUE)
		{
			strLic = pCipher->GenSystemKeyFromHID();
			if (strLic.GetLength() > 0)
			{
				m_edHID.SetWindowTextW(strLic);
			}
			else
			{
				AfxMessageBox(L"Fail to get HID");
			}
		}
	}
}


void CUpdateHardwareKeyDlg::OnBnClickedOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.


	CDialogEx::OnOK();
}

