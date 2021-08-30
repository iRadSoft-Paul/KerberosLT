// ConfigNetworkDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigNetworkDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "ServerInfoDlg.h"


// CConfigNetworkDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigNetworkDlg, CDialogEx)

CConfigNetworkDlg::CConfigNetworkDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_NETWORK, pParent)
{
	m_nFontHeight = 18;
	m_strFontName = L"Tahoma";
	//m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CConfigNetworkDlg::~CConfigNetworkDlg()
{
}

void CConfigNetworkDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFG_IP_ADR, m_cfg_IP_Addr);
	DDX_Control(pDX, IDC_CFG_AET, m_cfg_AET_ed);
	DDX_Control(pDX, IDC_CFG_PORT_NO, m_cfg_PortNo_ed);
	DDX_Control(pDX, IDC_CFG_SERVER_INFO, m_cfgServerInfoList);
	DDX_Control(pDX, IDC_CK_MWL_SEARCH_TITLE_NET, m_ckMWLSearchTitleNet);
	DDX_Control(pDX, IDC_CK_MWL_AUTO_SEARCH, m_ckMWLAutoSearchNet);
	DDX_Control(pDX, IDC_CB_MWL_AUTO_SEARCH_SEC, m_cbMWLAutoSearchSecNet);
	DDX_Control(pDX, IDC_CK_AUTO_SEND_CLOSE_EXAM, m_ckAutoSendCloseExam);
	DDX_Control(pDX, IDC_CK_SEND_AS_A_SERIES, m_ckSendAsASeries);
	DDX_Control(pDX, IDC_CK_SEND_WHEN_SAVE, m_ckSendWhenSave);
	DDX_Control(pDX, IDC_ED_DCM_SEND_INTERVAL, m_edDcmSendInterval);
}


BEGIN_MESSAGE_MAP(CConfigNetworkDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_CFG_SVR_UP, &CConfigNetworkDlg::OnBtnCfgSvrUp)
	ON_BN_CLICKED(IDC_CFG_SVR_DOWN, &CConfigNetworkDlg::OnBtnCfgSvrDown)
	ON_BN_CLICKED(IDC_CFG_SVR_ADD, &CConfigNetworkDlg::OnBtnCfgSvrAdd)
	ON_BN_CLICKED(IDC_CFG_SVR_DEL, &CConfigNetworkDlg::OnBtnCfgSvrDel)
	ON_BN_CLICKED(IDC_CFG_SVR_EDIT, &CConfigNetworkDlg::OnBtnCfgSvrEdit)
END_MESSAGE_MAP()


// CConfigNetworkDlg 메시지 처리기입니다.
void CConfigNetworkDlg::Set()
{
	BYTE byteIPAddr[4];
	CString strIPAddr, strAET, strPortNo;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_cfg_IP_Addr.GetAddress(byteIPAddr[0], byteIPAddr[1], byteIPAddr[2], byteIPAddr[3]);
	strIPAddr.Format(L"%d.%d.%d.%d", byteIPAddr[0], byteIPAddr[1], byteIPAddr[2], byteIPAddr[3]);
	pBox->m_pUserProfile->m_ND.m_Net.m_strHostname = strIPAddr;

	m_cfg_AET_ed.GetWindowTextW(strAET);
	m_cfg_PortNo_ed.GetWindowTextW(strPortNo);
	pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle = strAET;
	pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo = strPortNo;

	if (m_ckMWLSearchTitleNet.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ND.m_bMWLSearchTitleClick = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ND.m_bMWLSearchTitleClick = FALSE;
	}
	if (m_ckMWLAutoSearchNet.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ND.m_bMWLAutoSearch = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ND.m_bMWLAutoSearch = FALSE;
	}
	pBox->m_pUserProfile->m_ND.m_nMWLSearchInterval = m_cbMWLAutoSearchSecNet.GetCurSel();


	if (m_ckAutoSendCloseExam.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ND.m_bAutoSendCloseExam = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ND.m_bAutoSendCloseExam = FALSE;
	}

	if (m_ckSendAsASeries.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ND.m_bSendAsASeries = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ND.m_bSendAsASeries = FALSE;
	}

	if (m_ckSendWhenSave.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ND.m_bSendWhenSave = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ND.m_bSendWhenSave = FALSE;
	}

	CString strTemp;
	m_edDcmSendInterval.GetWindowTextW(strTemp);
	pBox->m_pUserProfile->m_ND.m_nDcmSendInterval = _tstoi(strTemp);
	if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval < 0) pBox->m_pUserProfile->m_ND.m_nDcmSendInterval = 0;
	if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 10) pBox->m_pUserProfile->m_ND.m_nDcmSendInterval = 10;

}

void CConfigNetworkDlg::OnPaint()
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
	//pen.CreatePen(PS_SOLID, 2, DEFAULT_WHITE);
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


BOOL CConfigNetworkDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_cfg_AET_ed.SetWindowTextW(pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle);
	m_cfg_PortNo_ed.SetWindowTextW(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	
	CStringA strAddr;
	strAddr = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	m_cfg_IP_Addr.SetAddress(htonl(inet_addr(strAddr)));

	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();

	m_cfgServerInfoList.InsertColumn(0, _T("AE TITLE"), LVCFMT_LEFT, 100);
	m_cfgServerInfoList.InsertColumn(1, _T("HOSTNAME"), LVCFMT_LEFT, 100);
	m_cfgServerInfoList.InsertColumn(2, _T("PORT"), LVCFMT_LEFT, 70);
	m_cfgServerInfoList.InsertColumn(3, _T("ARCHIVE SVR"), LVCFMT_LEFT, 100);
	m_cfgServerInfoList.InsertColumn(4, _T("MWL SVR"), LVCFMT_LEFT, 100);
	m_cfgServerInfoList.SetExtendedStyle(m_cfgServerInfoList.GetExtendedStyle() | LVS_EX_SINGLEROW | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);

	m_cfgServerInfoList.DeleteAllItems();

	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

		m_cfgServerInfoList.InsertItem(i, netDest.m_strAETitle, 0);
		m_cfgServerInfoList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
		m_cfgServerInfoList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);
		
		netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
		m_cfgServerInfoList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
		netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
		m_cfgServerInfoList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
	}
	if (nSize > 0) 	m_cfgServerInfoList.SetSelectionMark(0);
	////////////////////////////////////////////////////////////////////////////////
	if (m_cfgServerInfoList.GetItemCount() > 0)
		m_cfgServerInfoList.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);

	if (pBox->m_pUserProfile->m_ND.m_bMWLSearchTitleClick == TRUE)
	{
		m_ckMWLSearchTitleNet.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckMWLSearchTitleNet.SetCheck(BST_UNCHECKED);
	}
	if (pBox->m_pUserProfile->m_ND.m_bMWLAutoSearch == TRUE)
	{
		m_ckMWLAutoSearchNet.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckMWLAutoSearchNet.SetCheck(BST_UNCHECKED);
	}
	if (pBox->m_pUserProfile->m_ND.m_bAutoSendCloseExam == TRUE)
	{
		m_ckAutoSendCloseExam.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckAutoSendCloseExam.SetCheck(BST_UNCHECKED);
	}

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		m_ckSendAsASeries.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckSendAsASeries.SetCheck(BST_UNCHECKED);
	}
	if (pBox->m_pUserProfile->m_ND.m_bSendWhenSave == TRUE)
	{
		m_ckSendWhenSave.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckSendWhenSave.SetCheck(BST_UNCHECKED);
	}

	m_cbMWLAutoSearchSecNet.AddString(L"30");
	m_cbMWLAutoSearchSecNet.AddString(L"60");
	m_cbMWLAutoSearchSecNet.AddString(L"90");
	m_cbMWLAutoSearchSecNet.AddString(L"120");
	m_cbMWLAutoSearchSecNet.AddString(L"150");
	m_cbMWLAutoSearchSecNet.SetCurSel(pBox->m_pUserProfile->m_ND.m_nMWLSearchInterval);

	CString strTemp;
	strTemp.Format(L"%d", pBox->m_pUserProfile->m_ND.m_nDcmSendInterval);
	m_edDcmSendInterval.SetWindowTextW(strTemp);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CConfigNetworkDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
	//	case CTLCOLOR_EDIT:
	//	case CTLCOLOR_BTN:
		case CTLCOLOR_STATIC:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CConfigNetworkDlg::OnBtnCfgSvrUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();

	POSITION pos = m_cfgServerInfoList.GetFirstSelectedItemPosition();
	if (pos)
	{
		int nItem = m_cfgServerInfoList.GetNextSelectedItem(pos);
		CString strAETitle = m_cfgServerInfoList.GetItemText(nItem, 0);
		for (int i = 0; i < nSize; i++)
		{

			CNetDestInfo netDest;
			netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
			if (strAETitle == netDest.m_strAETitle)
			{
				// Change Data
				if (nSize == 1) break;
				else if (i == 0) break;
				else if (i > 0 && i + 1 <= nSize)
				{
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i] = pBox->m_pUserProfile->m_ND.m_vServerInfo[i - 1];
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i - 1] = netDest;

					// Change Display
					m_cfgServerInfoList.DeleteAllItems();

					for (int i = 0; i < nSize; i++)
					{
						CString strDefault;
						CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

						m_cfgServerInfoList.InsertItem(i, netDest.m_strAETitle, 0);
						m_cfgServerInfoList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
						m_cfgServerInfoList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

						netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
						m_cfgServerInfoList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
						netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
						m_cfgServerInfoList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
					}
					if (nSize > 0) 	m_cfgServerInfoList.SetSelectionMark(0);
					////////////////////////////////////////////////////////////////////////////////
					if (m_cfgServerInfoList.GetItemCount() > 0)
						m_cfgServerInfoList.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);
					break;
				}
			}
		}
	}
}


void CConfigNetworkDlg::OnBtnCfgSvrDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();

	POSITION pos = m_cfgServerInfoList.GetFirstSelectedItemPosition();
	if (pos)
	{
		int nItem = m_cfgServerInfoList.GetNextSelectedItem(pos);
		CString strAETitle = m_cfgServerInfoList.GetItemText(nItem, 0);
		for (int i = 0; i < nSize; i++)
		{
			CNetDestInfo netDest;
			netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
			if (strAETitle == netDest.m_strAETitle)
			{
				// Change Data
				if (nSize == 1) break;
				else if (i + 1 < nSize)
				{
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i] = pBox->m_pUserProfile->m_ND.m_vServerInfo[i + 1];
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i + 1] = netDest;
				}
				// Change Display
				m_cfgServerInfoList.DeleteAllItems();

				for (int i = 0; i < nSize; i++)
				{
					CString strDefault;
					CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

					m_cfgServerInfoList.InsertItem(i, netDest.m_strAETitle, 0);
					m_cfgServerInfoList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
					m_cfgServerInfoList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

					netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
					m_cfgServerInfoList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
					netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
					m_cfgServerInfoList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
				}
				if (nSize > 0) 	m_cfgServerInfoList.SetSelectionMark(0);
				////////////////////////////////////////////////////////////////////////////////
				if (m_cfgServerInfoList.GetItemCount() > 0)
					m_cfgServerInfoList.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);
				break;
			}
		}
	}
}


void CConfigNetworkDlg::OnBtnCfgSvrAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CServerInfoDlg svrInfoDlg;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	if (svrInfoDlg.DoModal() == IDOK)
	{
		CNetDestInfo Net;
		Net.m_strHostname	=  svrInfoDlg.m_strIPAddr;
		Net.m_strAETitle		= svrInfoDlg.m_strAETitle;
		Net.m_strPortNo			= svrInfoDlg.m_strPortNo;
		Net.m_bDefaultSend = svrInfoDlg.m_bDefaultDICOMSend;
		Net.m_bDefaultWLS = svrInfoDlg.m_bDefaultWls;
		// Clear other send / wls set
		for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
		{
			if(Net.m_bDefaultSend == TRUE)
				pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultSend = FALSE;
			if(Net.m_bDefaultWLS == TRUE)
				pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS = FALSE;
		}

		pBox->m_pUserProfile->m_ND.m_vServerInfo.push_back(Net);

		////////////////////////////////////////////////////////////////////////////////
		// set to list and save as
		int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
		m_cfgServerInfoList.DeleteAllItems();

		for (int i = 0; i < nSize; i++)
		{
			CString strDefault;
			CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

			m_cfgServerInfoList.InsertItem(i, netDest.m_strAETitle, 0);
			m_cfgServerInfoList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
			m_cfgServerInfoList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

			netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_cfgServerInfoList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);

			netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_cfgServerInfoList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
		}
		if (nSize > 0) 	m_cfgServerInfoList.SetSelectionMark(0);
		////////////////////////////////////////////////////////////////////////////////
	}
}


void CConfigNetworkDlg::OnBtnCfgSvrDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_cfgServerInfoList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_cfgServerInfoList.GetNextSelectedItem(pos);
		CString strAETitle = m_cfgServerInfoList.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
		for (int i = 0; i < nSize; i++)
		{
			CNetDestInfo netDest;
			netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
			if (strAETitle == netDest.m_strAETitle)
			{

				break;
			}
		}
	}
}


void CConfigNetworkDlg::OnBtnCfgSvrEdit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CServerInfoDlg svrInfoDlg;
	CNetDestInfo netDestSelected;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nItem = -1, nSelectedIndex = -1;
	// Check which one is selected.
	POSITION pos = m_cfgServerInfoList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		nItem = m_cfgServerInfoList.GetNextSelectedItem(pos);
		CString strAETitle = m_cfgServerInfoList.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
		for (nSelectedIndex = 0; nSelectedIndex < nSize; nSelectedIndex++)
		{
	
			if (strAETitle == pBox->m_pUserProfile->m_ND.m_vServerInfo[nSelectedIndex].m_strAETitle)
			{
				netDestSelected = pBox->m_pUserProfile->m_ND.m_vServerInfo[nSelectedIndex];

				break;
			}
		}
	}
	// set svrInfoDlg Data.
	svrInfoDlg.m_bEditDlg = TRUE;
	svrInfoDlg.m_bDefaultDICOMSend = netDestSelected.m_bDefaultSend;
	svrInfoDlg.m_bDefaultWls = netDestSelected.m_bDefaultWLS;
	svrInfoDlg.m_strAETitle = netDestSelected.m_strAETitle;
	svrInfoDlg.m_strIPAddr = netDestSelected.m_strHostname;
	svrInfoDlg.m_strPortNo = netDestSelected.m_strPortNo;

	if (svrInfoDlg.DoModal() == IDOK)
	{
		CNetDestInfo Net;
		Net.m_strHostname = svrInfoDlg.m_strIPAddr;
		Net.m_strAETitle = svrInfoDlg.m_strAETitle;
		Net.m_strPortNo = svrInfoDlg.m_strPortNo;
		Net.m_bDefaultSend = svrInfoDlg.m_bDefaultDICOMSend;
		Net.m_bDefaultWLS = svrInfoDlg.m_bDefaultWls;

		pBox->m_pUserProfile->m_ND.m_vServerInfo[nSelectedIndex] = Net;

		// Clear other send / wls set
		for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
		{
			if (i != nSelectedIndex)
			{
				if (Net.m_bDefaultSend == TRUE)
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultSend = FALSE;
				if (Net.m_bDefaultWLS == TRUE)
					pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS = FALSE;
			}
		}

		////////////////////////////////////////////////////////////////////////////////
		// set to list and save as
		int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
		m_cfgServerInfoList.DeleteAllItems();

		for (int i = 0; i < nSize; i++)
		{
			CString strDefault;
			CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

			m_cfgServerInfoList.InsertItem(i, netDest.m_strAETitle, 0);
			m_cfgServerInfoList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
			m_cfgServerInfoList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

			netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_cfgServerInfoList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
			netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_cfgServerInfoList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
		}
		if (nSize > 0) 	m_cfgServerInfoList.SetSelectionMark(0);
		////////////////////////////////////////////////////////////////////////////////
	}
}
