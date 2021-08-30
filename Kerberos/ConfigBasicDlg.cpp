// ConfigBasicDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigBasicDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "Resource.h"
#include "AddUserDlg.h"
#include "UniFBManager.h"
// CConfigBasicDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigBasicDlg, CDialogEx)

CConfigBasicDlg::CConfigBasicDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_BASIC, pParent)
{
	m_nFontHeight = 16;
	m_strFontName = L"Tahoma";
	//m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_LIGHT, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CConfigBasicDlg::~CConfigBasicDlg()
{
}

void CConfigBasicDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFG_2MON_WLS, m_cb2MonWls);
	DDX_Control(pDX, IDC_CFG_2MON_VIEW, m_cb2MonView);
	DDX_Control(pDX, IDC_CFG_MWL_LAN_DECODE, m_cbMWLLanguageDecode);
	DDX_Control(pDX, IDC_CFG_DICOM_LAN_ENCODE, m_cbDICOMLanEncode);
	DDX_Control(pDX, IDC_CFG_MD_CODE, m_edModalityCode);
	DDX_Control(pDX, IDC_CFG_INSTITUTION_NAME, m_edInstitutionName);
	DDX_Control(pDX, IDC_LIST_USER, m_listUser);
	DDX_Control(pDX, IDC_CK_PROC_MAP_BY_STUDY_DESC, m_ckProcMapByStudyDesc);
	DDX_Control(pDX, IDC_CFG_IMAGE_FOLDER, m_cfgImageFolder);
	DDX_Control(pDX, IDC_CFG_RAW_FILE_FOLDER, m_cfgRawFileFolder);
}


BEGIN_MESSAGE_MAP(CConfigBasicDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_NEW_USER, &CConfigBasicDlg::OnBtnNewUser)
	ON_BN_CLICKED(IDC_BTN_EDIT_USER, &CConfigBasicDlg::OnBtnEditUser)
	ON_BN_CLICKED(IDC_BTN_DEL_USER, &CConfigBasicDlg::OnBtnDelUser)
	ON_BN_CLICKED(IDC_BTN_SEL_IMG_FOLDER, &CConfigBasicDlg::OnBtnSelImgFolder)
	ON_BN_CLICKED(IDC_BTN_SEL_RAW_FILE_FOLDER, &CConfigBasicDlg::OnBtnSelRawFileFolder)
END_MESSAGE_MAP()


// CConfigBasicDlg 메시지 처리기입니다.
void CConfigBasicDlg::Set()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strTemp;
	if (pBox != NULL)
	{
		pBox->m_pUserProfile->m_BD.m_n2MonWls = m_cb2MonWls.GetCurSel();
		pBox->m_pUserProfile->m_BD.m_n2MonView = m_cb2MonView.GetCurSel();
		m_edModalityCode.GetWindowTextW(strTemp);
		pBox->m_pUserProfile->m_BD.m_strModalityCode = strTemp;
		pBox->m_pUserProfile->m_BD.m_nMWLLanDecode = m_cbMWLLanguageDecode.GetCurSel();
		pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode = m_cbDICOMLanEncode.GetCurSel();
		m_edInstitutionName.GetWindowTextW(strTemp);
		pBox->m_pUserProfile->m_BD.m_strInstitutionName = strTemp;

		if (m_ckProcMapByStudyDesc.GetCheck() == BST_CHECKED)
			pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc = TRUE;
		else
			pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc = FALSE;

		strTemp.Empty();
		m_cfgImageFolder.GetWindowTextW(strTemp);
		if (strTemp.GetLength() > 0)
		{
			pBox->m_pUserProfile->m_BD.m_strImageFolder = strTemp;
		}
		else
			pBox->m_pUserProfile->m_BD.m_strImageFolder.Empty();

		strTemp.Empty();
		m_cfgRawFileFolder.GetWindowTextW(strTemp);
		if (strTemp.GetLength() > 0)
		{
			pBox->m_pUserProfile->m_BD.m_strRawFolder = strTemp;
		}
		else
			pBox->m_pUserProfile->m_BD.m_strRawFolder.Empty();
	}
}



void CConfigBasicDlg::OnPaint()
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

	pen.DeleteObject();

	pen.CreatePen(PS_SOLID, 4, DEFAULT_WHITE);
	poldpen = dc.SelectObject(&pen);
	dc.MoveTo(rt.left, rt.top);
	dc.LineTo(rt.right, rt.top);
	dc.SelectObject(poldpen);
}


BOOL CConfigBasicDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	//SetWindowTheme(GetDlgItem(IDC_CFG_ST_003)->m_hWnd, _T(""), _T(""));

	m_cb2MonWls.AddString(L"Left (1)");
	m_cb2MonWls.AddString(L"Right (2)");
	m_cb2MonWls.SetCurSel(pBox->m_pUserProfile->m_BD.m_n2MonWls);

	m_cb2MonView.AddString(L"Left (1)");
	m_cb2MonView.AddString(L"Right (2)");
	m_cb2MonView.SetCurSel(pBox->m_pUserProfile->m_BD.m_n2MonView);
	m_edModalityCode.SetWindowTextW(pBox->m_pUserProfile->m_BD.m_strModalityCode);

	CLangCode lang;
	for (int i = 0; i < lang.GetSize(); i++)
	{
		m_cbMWLLanguageDecode.AddString(lang.GetLang(i));
	}
	//m_cbLangEncoding.AddString(L"No Encoding");
	m_cbMWLLanguageDecode.SetCurSel(pBox->m_pUserProfile->m_BD.m_nMWLLanDecode);

	for (int i = 0; i < lang.GetSize(); i++)
	{
		m_cbDICOMLanEncode.AddString(lang.GetLang(i));
	}
	//m_cbLangEncoding.AddString(L"No Encoding");
	m_cbDICOMLanEncode.SetCurSel(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode);
	m_edInstitutionName.SetWindowTextW(pBox->m_pUserProfile->m_BD.m_strInstitutionName);

	m_listUser.SetFont(&m_Font);
	m_listUser.InsertColumn(0, _T("USER ID"), LVCFMT_LEFT, 200);
	//m_listCtrl.InsertColumn(1, _T("USER PASSWORD"), LVCFMT_LEFT, 100);
	m_listUser.InsertColumn(1, _T("USER NAME"), LVCFMT_LEFT, 200);

	HWND hWndHeader = m_listUser.GetDlgItem(0)->GetSafeHwnd();
	m_header.SubclassWindow(hWndHeader);
	m_header.EnableAutoSize(TRUE);
	m_header.ResizeColumnsToFit();
	m_listUser.EnableUserSortColor(TRUE);
	m_listUser.EnableUserListColor(TRUE);
	m_listUser.ModifyExtendedStyle(0, LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES);
	
	if(pBox->m_pUserProfile->m_BD.m_bProcMapByStudyDesc == TRUE)
		m_ckProcMapByStudyDesc.SetCheck(BST_CHECKED);
	else
		m_ckProcMapByStudyDesc.SetCheck(BST_UNCHECKED);

	if (pBox->m_pUserProfile->m_BD.m_strImageFolder.GetLength() > 0)
	{
		m_cfgImageFolder.SetWindowTextW(pBox->m_pUserProfile->m_BD.m_strImageFolder);
	}
	if (pBox->m_pUserProfile->m_BD.m_strRawFolder.GetLength() > 0)
	{
		m_cfgRawFileFolder.SetWindowTextW(pBox->m_pUserProfile->m_BD.m_strRawFolder);
	}

	UpdateUserList();

	return TRUE;  // return TRUE unless you set the focus to a control
}


HBRUSH CConfigBasicDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	//pDC->SetTextColor(DEFAULT_WHITE);
	//pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
	
	// TODO:  여기서 DC의 특성을 변경합니다.

	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			//pWnd->SetFont(&m_Font);
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}

	//if (pWnd->GetDlgCtrlID() == IDC_CFG_ST_001)
	//{
	//	pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
	//	pDC->SetTextColor(DEFAULT_WHITE);
	//}
	//if (pWnd->GetDlgCtrlID() == IDC_CFG_ST_002)
	//{
	//	pDC->SetTextColor(DEFAULT_WHITE);
	//	pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
	//}
	//if (pWnd->GetDlgCtrlID() == IDC_CFG_ST_003)
	//{
	//	pDC->SetTextColor(DEFAULT_WHITE);
	//	pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
	//	return (HBRUSH)GetStockObject(NULL_BRUSH);
	//}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CConfigBasicDlg::OnBtnNewUser()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CAddUserDlg dlg;
	if (dlg.DoModal() == IDOK)
	{
		CUserInfo user;
		user.m_strUserID = dlg.m_strUserID;
		user.m_strFullName = dlg.m_strUserName;
		user.m_strFirstName = L"";
		user.m_strMiddleName = L"";
		user.m_strLastName = L"";
		user.m_strPassword = dlg.m_strUserPwd;
		user.m_nGroupKey = -1;
		user.m_strDesc = L"";
		user.m_strMedicalID = L"";
		__int64 nUserKey = -1;
		if (pFBM->CheckUserIDExist(dlg.m_strUserID, nUserKey) == FALSE)
		{
			user.m_nUserKey = nUserKey;
			if (pFBM->InsertNewUser(&user) == TRUE)
			{
				AfxMessageBox(L"Successful insert user");
				UpdateUserList();
			}
			else
			{
				AfxMessageBox(L"Fail to insert user");
			}
		}
	}
}


void CConfigBasicDlg::OnBtnEditUser()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CAddUserDlg dlg;
	CString strUserID, strUserName;

	POSITION pos = NULL;

	if (m_listUser.GetSelectedCount() == 1)
	{
		pos = m_listUser.GetFirstSelectedItemPosition();

		int nItem = m_listUser.GetNextSelectedItem(pos);

		strUserID = m_listUser.GetItemText(nItem, 0);
		strUserName = m_listUser.GetItemText(nItem, 1);

		dlg.m_strUserID = strUserID;
		dlg.m_strUserName = strUserName;
		dlg.m_strUserPwd = pFBM->GetUserPassword(strUserID);

		if (dlg.DoModal() == IDOK)
		{
			CUserInfo user;
			user.m_strUserID = dlg.m_strUserID;
			user.m_strFullName = dlg.m_strUserName;
			user.m_strFirstName = L"";
			user.m_strMiddleName = L"";
			user.m_strLastName = L"";
			user.m_strPassword = dlg.m_strUserPwd;
			user.m_nGroupKey = -1;
			user.m_strDesc = L"";
			user.m_strMedicalID = L"";
			__int64 nUserKey = -1;
			if (pFBM->CheckUserIDExist(dlg.m_strUserID, nUserKey) == TRUE)
			{
				user.m_nUserKey = nUserKey;
				if (pFBM->UpdateNewUser(user) == TRUE)
				{
					AfxMessageBox(L"Successful update user");
					UpdateUserList();
				}
				else
				{
					AfxMessageBox(L"Fail to insert user");
				}
			}
		}
	}
	else if (m_listUser.GetSelectedCount() == 0)
	{
		AfxMessageBox(L"Please select user id to change information");
	}
	else
	{
		AfxMessageBox(L"Only 1 user id can be selected to change information");
	}
}


void CConfigBasicDlg::OnBtnDelUser()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	CAddUserDlg dlg;
	CString strUserID, strUserName;

	POSITION pos = NULL;
	if (m_listUser.GetSelectedCount() == 1)
	{
		pos = m_listUser.GetFirstSelectedItemPosition();

		int nItem = m_listUser.GetNextSelectedItem(pos);

		strUserID = m_listUser.GetItemText(nItem, 0);
		strUserName = m_listUser.GetItemText(nItem, 1);
		if (strUserID != "admin")
		{
			if (pFBM->DeleteUser(strUserID) == TRUE)
			{
				AfxMessageBox(L"Successful delete user id");
				UpdateUserList();
			}
			else
			{
				AfxMessageBox(L"Fail to delete user id");
			}
		}
		else
			AfxMessageBox(L"admin ID cannot be deleted");

	}
}

void CConfigBasicDlg::UpdateUserList()
{
	CUniFBManager* pFBM = NULL;
	pFBM = CUniFBManager::GetInstance();
	
	CString strPatientName;
	if (pFBM->GetUsers(strPatientName) == TRUE)
	{
		m_listUser.DeleteAllItems();

		int iItem, nCount = pFBM->m_vUser.size();
		for (iItem = 0; iItem < nCount; iItem++)
		{
			CUserInfo user;
			user = pFBM->m_vUser.at(iItem);

			CString strUserKey;
			CString strUserID;
			CString strFullName;
			CString strFirstName;
			CString strMiddleName;
			CString strLastName;
			CString strPassword;
			CString strGroup;
			CString strDesc;
			CString strMedicalID;
			CString strUserLicense;

			strUserKey.Format(L"%ld", user.m_nUserKey);
			strUserID = user.m_strUserID;
			strFullName = user.m_strFullName;
			strFirstName = user.m_strFirstName;
			strMiddleName = user.m_strMiddleName;
			strLastName = user.m_strLastName;
			strPassword = user.m_strPassword;
			strGroup = user.m_strGroup;
			strDesc = user.m_strDesc;
			strMedicalID = user.m_strMedicalID;
			strUserLicense = user.m_strUserLicense;

			m_listUser.InsertItem(iItem, strUserID, 0);
			m_listUser.SetItem(iItem, 1, LVIF_TEXT, strFullName, 0, NULL, NULL, NULL);
			//m_listCtrl.SetItem(iItem, 6, LVIF_TEXT, strPassword, 0, NULL, NULL, NULL);
		}
	}
}

void CConfigBasicDlg::OnBtnSelImgFolder()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ITEMIDLIST *pidlBrowse;
	TCHAR pszPathname[512];
	CString strTempPath;
	//LPITEMIDLIST pidl = NULL;
	//	SHPathToPidl(m_strAppPath, &pidl);
	BROWSEINFO BrInfo;
	memset(&BrInfo, 0, sizeof(BrInfo));
	//BrInfo.pidlRoot = pidl;
	BrInfo.pidlRoot = NULL;
	BrInfo.pszDisplayName = NULL;;
	BrInfo.lpszTitle = L"Select Directory for Image Files";
	BrInfo.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_SHAREABLE;
	pidlBrowse = ::SHBrowseForFolder(&BrInfo);
	if (pidlBrowse != NULL)
	{
		::SHGetPathFromIDList(pidlBrowse, pszPathname);
		strTempPath = pszPathname;

		m_cfgImageFolder.SetWindowTextW(strTempPath);
	}
}


void CConfigBasicDlg::OnBtnSelRawFileFolder()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	ITEMIDLIST *pidlBrowse;
	TCHAR pszPathname[512];
	CString strTempPath;
	//LPITEMIDLIST pidl = NULL;
	//	SHPathToPidl(m_strAppPath, &pidl);
	BROWSEINFO BrInfo;
	memset(&BrInfo, 0, sizeof(BrInfo));
	//BrInfo.pidlRoot = pidl;
	BrInfo.pidlRoot = NULL;
	BrInfo.pszDisplayName = NULL;;
	BrInfo.lpszTitle = L"Select Directory for Raw files";
	BrInfo.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_SHAREABLE;
	pidlBrowse = ::SHBrowseForFolder(&BrInfo);
	if (pidlBrowse != NULL)
	{
		::SHGetPathFromIDList(pidlBrowse, pszPathname);
		strTempPath = pszPathname;

		m_cfgRawFileFolder.SetWindowTextW(strTempPath);
	}
}
