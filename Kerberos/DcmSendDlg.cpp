// DcmSendDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DcmSendDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "definition.h"
#include "StudyManager.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "ServerInfoDlg.h"

extern CRITICAL_SECTION g_CritSend;
extern CString g_strTempImage;
extern BOOL AccessFile(CString strPath);
// CDcmSendDlg dialog
static OFLogger dcmsendLogger = OFLog::getLogger("dcmtk.apps." "UniView");
// general
#define EXITCODE_NO_ERROR                         0
#define EXITCODE_COMMANDLINE_SYNTAX_ERROR         1      // this code is the default for printError()

// input file errors
#define EXITCODE_CANNOT_READ_INPUT_FILE          20      // placeholder, currently not used
#define EXITCODE_NO_INPUT_FILES                  21
#define EXITCODE_INVALID_INPUT_FILE              22
#define EXITCODE_NO_VALID_INPUT_FILES            23

// output file errors
#define EXITCODE_CANNOT_WRITE_OUTPUT_FILE        40      // placeholder, currently not used
#define EXITCODE_CANNOT_WRITE_REPORT_FILE        43

// network errors
#define EXITCODE_CANNOT_INITIALIZE_NETWORK       60
#define EXITCODE_CANNOT_NEGOTIATE_ASSOCIATION    61
#define EXITCODE_CANNOT_SEND_REQUEST             62
#define EXITCODE_CANNOT_ADD_PRESENTATION_CONTEXT 65


/* helper macro for converting stream output to a string */
#define CONVERT_TO_STRING(output, string) \
    optStream.str(""); \
    optStream.clear(); \
    optStream << output << OFStringStream_ends; \
    OFSTRINGSTREAM_GETOFSTRING(optStream, string)

// CDcmSendDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CDcmSendDlg, CDialogEx)

CDcmSendDlg::CDcmSendDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_DCM_SEND, pParent)
{
	m_pSendStudyM = NULL;
#ifdef VISION_MAKER
	m_strMyAETitle = _T("VISIONMAKER");
#else
	m_strMyAETitle = _T("UNIWORKS");
#endif
	m_strMyHostAddress = _T("127.0.0.1");
	m_uMyPortNo = 104;

	m_strPeerAETitle = _T("DCMRECV");
	m_strPeerHostAddress = _T("127.0.0.1");
	m_uPeerPortNo = 105;

	m_uTimeout = 0;
	m_uDimseTimeout = 0;
	m_uAcseTimeout = 30;
	m_uMaxReceivePDULength = ASC_DEFAULTMAXPDU;
	m_uMaxSendPDULength = ASC_DEFAULTMAXPDU;
	m_BlockMode = DIMSE_BLOCKING;
	m_DecompressionMode = CUniDcmStorageSCU::DM_never;
	m_nTotalCountToSendSelected = 0;
}

CDcmSendDlg::~CDcmSendDlg()
{
}

void CDcmSendDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_DCM_SEND_PROG, m_progDcmSend);
	DDX_Control(pDX, IDC_ST_STATUS_DCM_SEND_NO, m_stDcmPrintStatus);
	DDX_Control(pDX, IDC_DICOM_SEND_LIST, m_lcDcmSendList);
	DDX_Control(pDX, IDC_DICOM_SEND_FILE_LIST, m_lcDCMFile);
	DDX_Control(pDX, IDC_ST_SEL_FILE, m_stSelFile);
	DDX_Control(pDX, IDC_BTN_DCM_SEND, m_btnDcmSend);
	DDX_Control(pDX, IDC_BTN_SEND_DEST_ADD, m_btnSendDestAdd);
	DDX_Control(pDX, IDC_BTN_SEND_DEST_DEL, m_btnSendDestDel);
	DDX_Control(pDX, IDC_BTN_DCM_SELECTED_FILE_SEND, m_btnSelectedDCMSend);
	DDX_Control(pDX, IDCANCEL, m_btnClose);
}


BEGIN_MESSAGE_MAP(CDcmSendDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_DCM_SEND, &CDcmSendDlg::OnBtnDcmSend)
	ON_BN_CLICKED(IDC_BTN_SEND_DEST_ADD, &CDcmSendDlg::OnBtnSendDestAdd)
	ON_BN_CLICKED(IDC_BTN_SEND_DEST_DEL, &CDcmSendDlg::OnBtnSendDestDel)
	ON_BN_CLICKED(IDCANCEL, &CDcmSendDlg::OnCancel)
	ON_NOTIFY(LVN_ITEMCHANGED, IDC_DICOM_SEND_LIST, &CDcmSendDlg::OnItemchangedDicomSendList)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_DCM_SELECTED_FILE_SEND, &CDcmSendDlg::OnBtnSelectedFileSend)
END_MESSAGE_MAP()


// CDcmSendDlg 메시지 처리기입니다.

BOOL CDcmSendDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	//m_cfg_AET_ed.SetWindowTextW(pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle);
	//m_cfg_PortNo_ed.SetWindowTextW(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);

	CStringA strAddr;
	strAddr = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;
	//m_cfg_IP_Addr.SetAddress(htonl(inet_addr(strAddr)));

	m_btnDcmSend.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnSendDestAdd.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnSendDestDel.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnSelectedDCMSend.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnClose.SetTheme(xtpControlThemeVisualStudio2012Dark);;


	int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();

	m_lcDcmSendList.InsertColumn(0, _T("AE TITLE"), LVCFMT_LEFT, 100);
	m_lcDcmSendList.InsertColumn(1, _T("HOSTNAME"), LVCFMT_LEFT, 100);
	m_lcDcmSendList.InsertColumn(2, _T("PORT"), LVCFMT_LEFT, 70);
	m_lcDcmSendList.InsertColumn(3, _T("ARCHIVE SVR"), LVCFMT_LEFT, 100);
	m_lcDcmSendList.InsertColumn(4, _T("MWL SVR"), LVCFMT_LEFT, 100);
	m_lcDcmSendList.SetExtendedStyle(m_lcDcmSendList.GetExtendedStyle() | LVS_EX_SINGLEROW | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);

	m_lcDcmSendList.DeleteAllItems();

	for (int i = 0; i < nSize; i++)
	{
		CString strDefault;
		CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

		m_lcDcmSendList.InsertItem(i, netDest.m_strAETitle, 0);
		m_lcDcmSendList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
		m_lcDcmSendList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

		netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
		m_lcDcmSendList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
		netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
		m_lcDcmSendList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
	}
	if (nSize > 0) 	m_lcDcmSendList.SetSelectionMark(0);
	////////////////////////////////////////////////////////////////////////////////
	if (m_lcDcmSendList.GetItemCount() > 0)
		m_lcDcmSendList.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);
	////////////////////////////////////////////////////////////////////////////////
	m_lcDCMFile.InsertColumn(0, _T("PROCEDURE LIST"), LVCFMT_LEFT, 150);
	m_lcDCMFile.InsertColumn(1, _T("SERIES INSTANCE UID"), LVCFMT_LEFT, 350);

	m_lcDCMFile.SetExtendedStyle(m_lcDCMFile.GetExtendedStyle() | LVS_EX_SINGLEROW | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);

	if (m_pSendStudyM->GetSize() == 1)
	{
		CStudy* pStudy = m_pSendStudyM->GetStudy(0);
		if (pStudy != NULL)
		{
			int nSeriesNum = pStudy->GetSeriesNum();
			for (int i = 0; i < nSeriesNum; i++)
			{
				CSeries* pSeries = pStudy->GetSeries(i);
				if (pSeries != NULL)
				{
					CString strSeriesDesc, SeriesInstanceUID;
					strSeriesDesc = pSeries->m_SeriesContent.m_strSeriesDesc;
					SeriesInstanceUID = pSeries->m_SeriesContent.m_strSeriesInstanceUID;
					m_lcDCMFile.InsertItem(i, strSeriesDesc, 0);
					m_lcDCMFile.SetItem(i, 1, LVIF_TEXT, SeriesInstanceUID, 0, NULL, NULL, NULL);
					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO != NULL)
					{
						pIO->m_bSelectedToSend = FALSE;
					}
				}
			}
		}
		CString strSelFile;
		strSelFile.Format(L"%s/%s (%s)", pStudy->m_StudyContent.m_strPatientName, pStudy->m_StudyContent.m_strPatientID, pStudy->m_StudyContent.m_strStudyDesc);
		m_stSelFile.SetWindowTextW(strSelFile);
	}
	//m_lcDCMFile.DeleteAllItems();
	////////////////////////////////////////////////////////////////////////////////
	m_progDcmSend.SetRange(0, 100);
	m_progDcmSend.SetPos(0);

	//m_stDcmPrintStatus
	m_strMyAETitle = pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle;
	m_strMyHostAddress = pBox->m_pUserProfile->m_ND.m_Net.m_strHostname;;
	m_uMyPortNo = _tstoi(pBox->m_pUserProfile->m_ND.m_Net.m_strPortNo);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}

void CDcmSendDlg::OnBtnDcmSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDcmSendList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_lcDcmSendList.GetNextSelectedItem(pos);
		m_strPeerAETitle = m_lcDcmSendList.GetItemText(nItem, 0);
		m_strPeerHostAddress = m_lcDcmSendList.GetItemText(nItem, 1);
		m_uPeerPortNo = _tstoi(m_lcDcmSendList.GetItemText(nItem, 2));
	}
	else
	{
		AfxMessageBox(L"Please select destination to send");
	}

	
	//EnterCriticalSection(&g_CritSend);
	if (m_pSendStudyM != NULL)
	{
		if (m_pSendStudyM->GetSize() > 0)
		{
			int nSize = m_pSendStudyM->GetSize();
			for (int i = 0; i < nSize; i++)
			{
				CStudy* pStudy = m_pSendStudyM->GetStudy(i);

				if (CheckSaved(pStudy) == FALSE)
				{
					CString strExamInfo;
					
					strExamInfo.Format(L"Please save the exam (%s  /%s / %s before DICOM send"
						, pStudy->m_StudyContent.m_strPatientName
						, pStudy->m_StudyContent.m_strPatientID
						, pStudy->m_StudyContent.m_strStudyDesc);

					AfxMessageBox(strExamInfo);
				}
				else
				{
					Sleep(500);

					Send(pStudy);
				}
			}
		}
	}
	//LeaveCriticalSection(&g_CritSend);
}


void CDcmSendDlg::OnBtnSendDestAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CServerInfoDlg svrInfoDlg;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (svrInfoDlg.DoModal() == IDOK)
	{
		CNetDestInfo Net;
		Net.m_strHostname = svrInfoDlg.m_strIPAddr;
		Net.m_strAETitle = svrInfoDlg.m_strAETitle;
		Net.m_strPortNo = svrInfoDlg.m_strPortNo;
		Net.m_bDefaultSend = svrInfoDlg.m_bDefaultDICOMSend;
		Net.m_bDefaultWLS = svrInfoDlg.m_bDefaultWls;
		// Clear other send / wls set
		for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
		{
			if (Net.m_bDefaultSend == TRUE)
				pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultSend = FALSE;
			if (Net.m_bDefaultWLS == TRUE)
				pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS = FALSE;
		}

		pBox->m_pUserProfile->m_ND.m_vServerInfo.push_back(Net);

		////////////////////////////////////////////////////////////////////////////////
		// set to list and save as
		int nSize = pBox->m_pUserProfile->m_ND.m_vServerInfo.size();
		m_lcDcmSendList.DeleteAllItems();

		for (int i = 0; i < nSize; i++)
		{
			CString strDefault;
			CNetDestInfo netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];

			m_lcDcmSendList.InsertItem(i, netDest.m_strAETitle, 0);
			m_lcDcmSendList.SetItem(i, 1, LVIF_TEXT, netDest.m_strHostname, 0, NULL, NULL, NULL);
			m_lcDcmSendList.SetItem(i, 2, LVIF_TEXT, netDest.m_strPortNo, 0, NULL, NULL, NULL);

			netDest.m_bDefaultSend == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_lcDcmSendList.SetItem(i, 3, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);

			netDest.m_bDefaultWLS == TRUE ? strDefault = L"SET" : strDefault = L"";
			m_lcDcmSendList.SetItem(i, 4, LVIF_TEXT, strDefault, 0, NULL, NULL, NULL);
		}
		if (nSize > 0) 	m_lcDcmSendList.SetSelectionMark(0);
		////////////////////////////////////////////////////////////////////////////////
	}
}


void CDcmSendDlg::OnBtnSendDestDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	POSITION pos = m_lcDcmSendList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_lcDcmSendList.GetNextSelectedItem(pos);
		CString strAETitle = m_lcDcmSendList.GetItemText(nItem, 0);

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


void CDcmSendDlg::OnCancel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnCancel();
}


void CDcmSendDlg::OnItemchangedDicomSendList(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMLISTVIEW pNMLV = reinterpret_cast<LPNMLISTVIEW>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	*pResult = 0;
}




void CDcmSendDlg::OnPaint()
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


HBRUSH CDcmSendDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}

void CDcmSendDlg::SetStudyM(CStudyManager* pStudyM)
{
	if (pStudyM != NULL)
	{
		if (pStudyM->GetSize() > 0)
		{
			m_pSendStudyM = pStudyM;
		}
	}
}


BOOL CDcmSendDlg::Send(CStudy* pStudy)
{

	CStudy* pStudyReg = NULL;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	pStudyReg = pFBM->SearchStudy(pStudy->m_StudyContent.m_strStudyInstanceUID);
	if (pStudyReg != NULL)
	{
		if (pFBM->BuildStudy(pStudyReg) == FALSE)
			return 0;
	}

	pStudy = pStudyReg;

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		pStudy->CreateBackup();
		pStudy->MergeSeriesInstanceUID();
	}
	else
	{
		pStudy->CreateBackup();
		pStudy->ReArrangeSeriesNo();
	}

	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	optPeer = m_strPeerHostAddress;
	const char *opt_peer = optPeer;

	optPeerTitle = m_strPeerAETitle;
	const char *opt_peerTitle = optPeerTitle;

	optOurTitle = m_strMyAETitle;
	const char *opt_ourTitle = optOurTitle;

	E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

	OFCmdUnsignedInt opt_port = m_uPeerPortNo;
	OFCmdUnsignedInt opt_timeout = m_uTimeout;
	OFCmdUnsignedInt opt_dimseTimeout = m_uDimseTimeout;
	OFCmdUnsignedInt opt_acseTimeout = m_uAcseTimeout;
	OFCmdUnsignedInt opt_maxReceivePDULength = m_uMaxReceivePDULength;
	OFCmdUnsignedInt opt_maxSendPDULength = m_uMaxSendPDULength;
	T_DIMSE_BlockingMode opt_blockMode = m_BlockMode;

	OFBool opt_showPresentationContexts = OFFalse;
	OFBool opt_haltOnInvalidFile = OFFalse;
	OFBool opt_haltOnUnsuccessfulStore = OFTrue;
	OFBool opt_allowIllegalProposal = OFTrue;
	OFBool opt_checkUIDValues = OFFalse;
	OFBool opt_multipleAssociations = OFTrue;
	CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = m_DecompressionMode;
	//if (m_ckDecomp.GetCheck() == BST_CHECKED)
	//{
	//	opt_decompressionMode = CUniDcmStorageSCU::DM_lossyAndLossless;
	//}

	OFBool opt_dicomDir = OFFalse;
	OFBool opt_scanDir = OFFalse;
	OFBool opt_recurse = OFFalse;
	const char *opt_scanPattern = "";
	const char *opt_reportFilename = "";

	CUniDcmStorageSCU storageSCU;
	OFCondition status;
	unsigned long numInvalidFiles = 0;

	/* set parameters used for processing the input files */
	storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
	storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

	/* set network parameters */
	storageSCU.setPeerHostName(opt_peer);
	storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
	storageSCU.setPeerAETitle(opt_peerTitle);
	storageSCU.setAETitle(opt_ourTitle);
	storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
	storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
	storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
	storageSCU.setDIMSEBlockingMode(opt_blockMode);
	storageSCU.setVerbosePCMode(opt_showPresentationContexts);
	storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
	storageSCU.setDecompressionMode(opt_decompressionMode);
	storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
	storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
	//storageSCU.setAETitle(opt_ourTitle);
	////////////////////////////////////////////////////////////
	storageSCU.removeAllSOPInstances();
	int nSeriesNo = pStudy->GetSeriesNum();
	//pStudy->SortSeriesAsc();
	for (int i = 0; i < nSeriesNo; i++)
	{
		CSeries* pSeries = pStudy->GetSeries(i);
		int nImageNo = pSeries->GetImageNum();

		for (int j = 0; j < nImageNo; j++)
		{
			CImageObject* pIO = pSeries->GetImageObject(j);
			CStringA m_strFullPathA;
			m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

			if (m_strFullPathA.GetLength() < 1)
			{
				CString strFullPath;
				strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
				if (AccessFile(strFullPath) == TRUE)
				{
					m_strFullPathA = strFullPath;
				}
				else
				{
					CUniFBManager* pFBM = CUniFBManager::GetInstance();
					strFullPath = pFBM->GetObjectLocation(pIO->m_ObjectContent.m_strSOPInstanceUID);
					if (AccessFile(strFullPath) == TRUE)
					{
						m_strFullPathA = strFullPath;
					}
				}
			}
			
			const char* currentFilename = m_strFullPathA;
			status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
		}
	}


	/* add presentation contexts to be negotiated (if there are still any) */
	while ((status = storageSCU.addPresentationContexts()).good())
	{
		if (opt_multipleAssociations)
		{
			/* output information on the start of the new association */
			if (dcmsendLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
			{
				OFLOG_DEBUG(dcmsendLogger, OFString(65, '-') << OFendl
					<< "starting association #" << (storageSCU.getAssociationCounter() + 1));
			}
			else {
				OFLOG_INFO(dcmsendLogger, "starting association #" << (storageSCU.getAssociationCounter() + 1));
			}
		}
		OFLOG_INFO(dcmsendLogger, "initializing network ...");
		/* initialize network */
		status = storageSCU.initNetwork();
		if (status.bad())
		{
			if (pStudy != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
					pStudy->Recover();
				else
					pStudy->Recover();
				//	pStudy->RollbackSeriesInstanceUID();

				delete pStudy;
				pStudy = NULL;
			}
			OFLOG_FATAL(dcmsendLogger, "cannot initialize network: " << status.text());
			//cleanup();
			return EXITCODE_CANNOT_INITIALIZE_NETWORK;

		}
		OFLOG_INFO(dcmsendLogger, "negotiating network association ...");
		/* negotiate network association with peer */
		status = storageSCU.negotiateAssociation();
		if (status.bad())
		{

			if (pStudy != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
					pStudy->Recover();
				else
					pStudy->Recover();
				//	pStudy->RollbackSeriesInstanceUID();

				delete pStudy;
				pStudy = NULL;
			}

			// check whether we can continue with a new association
			if (status == NET_EC_NoAcceptablePresentationContexts)
			{
				OFLOG_ERROR(dcmsendLogger, "cannot negotiate network association: " << status.text());
				// check whether there are any SOP instances to be sent
				const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
				if (numToBeSent > 0)
				{
					OFLOG_WARN(dcmsendLogger, "trying to continue with a new association "
						<< "in order to send the remaining " << numToBeSent << " SOP instances");
				}
			}
			else {
				OFLOG_FATAL(dcmsendLogger, "cannot negotiate network association: " << status.text());
				//cleanup();
				return EXITCODE_CANNOT_NEGOTIATE_ASSOCIATION;

			}
		}
		if (status.good())
		{
			CString strNo;
			int nIndex = 0;
			int nSeriesNo = pStudy->GetSeriesNum();
			pStudy->m_StudyContent.m_nImageCount;

			m_progDcmSend.SetRange(0, pStudy->m_StudyContent.m_nImageCount);
			m_progDcmSend.SetPos(0);

			strNo.Format(L"( %d / %d )", nIndex, pStudy->m_StudyContent.m_nImageCount);
			m_stDcmPrintStatus.SetWindowTextW(strNo);
			CUniFBManager* pFBM = CUniFBManager::GetInstance();
			for (int i = 0; i < nSeriesNo; i++)
			{
				CSeries* pSeries = pStudy->GetSeries(i);

				int nImageNo = pSeries->GetImageNum();


				for (int j = 0; j < nImageNo; j++)
				{
					CImageObject* pIO = pSeries->GetImageObject(j);
					CStringA m_strFullPathA;
					m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

					if (m_strFullPathA.GetLength() < 1)
					{
						CString strFullPath;
						strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
						if (AccessFile(strFullPath) == TRUE)
						{
							m_strFullPathA = strFullPath;
						}
						else
						{
							CUniFBManager* pFBM = CUniFBManager::GetInstance();
							strFullPath = pFBM->GetObjectLocation(pIO->m_ObjectContent.m_strSOPInstanceUID);
							if (AccessFile(strFullPath) == TRUE)
							{
								m_strFullPathA = strFullPath;
							}
						}
					}

					const char* currentFilename = m_strFullPathA;
					storageSCU.removeAllSOPInstances();
					storageSCU.resetSentStatus(TRUE);
					storageSCU.SetPresentationContextCounter(0);
					status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
					if (status.good())
					{

						status = storageSCU.addPresentationContexts();
						if (status.good())
						{
							OFLOG_INFO(dcmsendLogger, "sending SOP instances ...");
							/* send SOP instances to be transferred */
							status = storageSCU.sendSOPInstances();
							if (status.bad())
							{
								OFLOG_FATAL(dcmsendLogger, "cannot send SOP instance: " << status.text());
								// handle certain error conditions (initiated by the communication peer)
								if (status == DUL_PEERREQUESTEDRELEASE)
								{
									// peer requested release (aborting)
									storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
								}
								else if (status == DUL_PEERABORTEDASSOCIATION)
								{
									// peer aborted the association
									storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
								}
								//cleanup();
								return EXITCODE_CANNOT_SEND_REQUEST;

							}
							else
							{
								m_progDcmSend.SetPos(nIndex + 1);
								strNo.Format(L"( %d / %d )", nIndex + 1, pStudy->m_StudyContent.m_nImageCount);
								m_stDcmPrintStatus.SetWindowTextW(strNo);

								pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
								strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
								UniTraceA(strLogA);

								nIndex++;
							}
							CUniDataBox* pBox = CUniDataBox::GetInstance();
							if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
							{
								int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval *1000;
								Sleep(nInterval);
							}

						}
					}
				}
			}
			//CUniFBManager* pFBM = CUniFBManager::GetInstance();
			if (nIndex == nSeriesNo) // Sent All successfully
			{
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 300); // Sent Successful

																				 //CString strDestPrev = pFBM->GetSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID);

																				 //if (strDestPrev.GetLength() > 0)
																				 //	strDestPrev += (L"/" + strPeerAETitle);
																				 //else
																				 //	strDestPrev = strPeerAETitle;
				CString strDestPrev = m_strPeerAETitle;
				pFBM->UpdateSentDest(pStudy->m_StudyContent.m_strStudyInstanceUID, strDestPrev);
			}
			else
			{
				pFBM->UpdateStudyLevel(pStudy->m_StudyContent.m_nStudyKey, 400); // Sent Fail.
			}
		}
		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();
			//	pStudy->RollbackSeriesInstanceUID();

			delete pStudy;
			pStudy = NULL;
		}

		//		AfxMessageBox(L"Send Completed!");
		/* close current network association */
		storageSCU.releaseAssociation();
		/* check whether multiple associations are permitted */
		if (!opt_multipleAssociations)
			break;
	}
	storageSCU.resetSentStatus();
	//storageSCU.clear();
	//storageSCU.freeNetwork();
	//storageSCU.closeAssociation();
	//storageSCU.releaseAssociation();

	/* make sure that everything is cleaned up properly */
	//cleanup();
	return TRUE;
}

BOOL CDcmSendDlg::SendSelected(CStudy* pStudy)
{
	CStudy* pStudyReg = NULL, *pStudyOri = NULL;
	CUniFBManager * pFBM = CUniFBManager::GetInstance();
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	pStudyReg = pFBM->SearchStudy(pStudy->m_StudyContent.m_strStudyInstanceUID);
	if (pStudyReg != NULL)
	{
		if (pFBM->BuildStudy(pStudyReg) == FALSE)
			return 0;
	}
	pStudyOri = pStudy;
	pStudy = pStudyReg;

	if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
	{
		pStudy->CreateBackup();
		pStudy->MergeSeriesInstanceUID();
	}
	else
	{
		pStudy->CreateBackup();
		pStudy->ReArrangeSeriesNo();
	}
	//////////////////////////////////////////////////////////////////
	// Start DICOM Send
	OFOStringStream optStream;
	CStringA str, optPeer, optPeerTitle, optOurTitle, optPath, strLogA;

	optPeer = m_strPeerHostAddress;
	const char *opt_peer = optPeer;

	optPeerTitle = m_strPeerAETitle;
	const char *opt_peerTitle = optPeerTitle;

	optOurTitle = m_strMyAETitle;
	const char *opt_ourTitle = optOurTitle;

	E_FileReadMode opt_readMode = ERM_fileOnly; //ERM_autoDetect, ERM_dataset

	OFCmdUnsignedInt opt_port = m_uPeerPortNo;
	OFCmdUnsignedInt opt_timeout = m_uTimeout;
	OFCmdUnsignedInt opt_dimseTimeout = m_uDimseTimeout;
	OFCmdUnsignedInt opt_acseTimeout = m_uAcseTimeout;
	OFCmdUnsignedInt opt_maxReceivePDULength = m_uMaxReceivePDULength;
	OFCmdUnsignedInt opt_maxSendPDULength = m_uMaxSendPDULength;
	T_DIMSE_BlockingMode opt_blockMode = m_BlockMode;

	OFBool opt_showPresentationContexts = OFFalse;
	OFBool opt_haltOnInvalidFile = OFFalse;
	OFBool opt_haltOnUnsuccessfulStore = OFTrue;
	OFBool opt_allowIllegalProposal = OFTrue;
	OFBool opt_checkUIDValues = OFFalse;
	OFBool opt_multipleAssociations = OFTrue;
	CUniDcmStorageSCU::E_DecompressionMode opt_decompressionMode = m_DecompressionMode;
	//if (m_ckDecomp.GetCheck() == BST_CHECKED)
	//{
	//	opt_decompressionMode = CUniDcmStorageSCU::DM_lossyAndLossless;
	//}

	OFBool opt_dicomDir = OFFalse;
	OFBool opt_scanDir = OFFalse;
	OFBool opt_recurse = OFFalse;
	const char *opt_scanPattern = "";
	const char *opt_reportFilename = "";

	CUniDcmStorageSCU storageSCU;
	OFCondition status;
	unsigned long numInvalidFiles = 0;

	/* set parameters used for processing the input files */
	storageSCU.setReadFromDICOMDIRMode(opt_dicomDir);
	storageSCU.setHaltOnInvalidFileMode(opt_haltOnInvalidFile);

	/* set network parameters */
	storageSCU.setPeerHostName(opt_peer);
	storageSCU.setPeerPort(OFstatic_cast(Uint16, opt_port));
	storageSCU.setPeerAETitle(opt_peerTitle);
	storageSCU.setAETitle(opt_ourTitle);
	storageSCU.setMaxReceivePDULength(OFstatic_cast(Uint32, opt_maxReceivePDULength));
	storageSCU.setACSETimeout(OFstatic_cast(Uint32, opt_acseTimeout));
	storageSCU.setDIMSETimeout(OFstatic_cast(Uint32, opt_dimseTimeout));
	storageSCU.setDIMSEBlockingMode(opt_blockMode);
	storageSCU.setVerbosePCMode(opt_showPresentationContexts);
	storageSCU.setDatasetConversionMode(opt_decompressionMode != DcmStorageSCU::DM_never);
	storageSCU.setDecompressionMode(opt_decompressionMode);
	storageSCU.setHaltOnUnsuccessfulStoreMode(opt_haltOnUnsuccessfulStore);
	storageSCU.setAllowIllegalProposalMode(opt_allowIllegalProposal);
	//storageSCU.setAETitle(opt_ourTitle);
	////////////////////////////////////////////////////////////
	storageSCU.removeAllSOPInstances();
	int nSeriesNo = pStudyOri->GetSeriesNum();
	for (int i = 0; i < nSeriesNo; i++)
	{
		CSeries* pSeries = pStudyOri->GetSeries(i);
		int nImageNo = pSeries->GetImageNum();

		for (int j = 0; j < nImageNo; j++)
		{
			CImageObject* pIO = pSeries->GetImageObject(j);
			CStringA m_strFullPathA;
			if (pIO != NULL && pIO->m_bSelectedToSend == TRUE)
			{
				m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				if (m_strFullPathA.GetLength() < 1)
				{
					CString strFullPath;
					strFullPath = g_strTempImage + L"\\"+pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
					if (AccessFile(strFullPath) == TRUE)
					{
						m_strFullPathA = strFullPath;
					}
					else
					{
						CUniFBManager* pFBM = CUniFBManager::GetInstance();
						strFullPath = pFBM->GetObjectLocation(pIO->m_ObjectContent.m_strSOPInstanceUID);
						if (AccessFile(strFullPath) == TRUE)
						{
							m_strFullPathA = strFullPath;
						}
					}
				}
				const char* currentFilename = m_strFullPathA;
				status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
			}
		}
	}


	/* add presentation contexts to be negotiated (if there are still any) */
	while ((status = storageSCU.addPresentationContexts()).good())
	{
		if (opt_multipleAssociations)
		{
			/* output information on the start of the new association */
			if (dcmsendLogger.isEnabledFor(OFLogger::DEBUG_LOG_LEVEL))
			{
				OFLOG_DEBUG(dcmsendLogger, OFString(65, '-') << OFendl
					<< "starting association #" << (storageSCU.getAssociationCounter() + 1));
			}
			else {
				OFLOG_INFO(dcmsendLogger, "starting association #" << (storageSCU.getAssociationCounter() + 1));
			}
		}
		OFLOG_INFO(dcmsendLogger, "initializing network ...");
		/* initialize network */
		status = storageSCU.initNetwork();
		if (status.bad())
		{
			if (pStudy != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
					pStudy->Recover();
				else
					pStudy->Recover();
				//	pStudy->RollbackSeriesInstanceUID();

				delete pStudy;
				pStudy = NULL;
			}
			OFLOG_FATAL(dcmsendLogger, "cannot initialize network: " << status.text());
			//cleanup();
			return EXITCODE_CANNOT_INITIALIZE_NETWORK;

		}
		OFLOG_INFO(dcmsendLogger, "negotiating network association ...");
		/* negotiate network association with peer */
		status = storageSCU.negotiateAssociation();
		if (status.bad())
		{
			if (pStudy != NULL)
			{
				if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
					pStudy->Recover();
				else
					pStudy->Recover();
				//	pStudy->RollbackSeriesInstanceUID();

				delete pStudy;
				pStudy = NULL;
			}
			// check whether we can continue with a new association
			if (status == NET_EC_NoAcceptablePresentationContexts)
			{
				OFLOG_ERROR(dcmsendLogger, "cannot negotiate network association: " << status.text());
				// check whether there are any SOP instances to be sent
				const size_t numToBeSent = storageSCU.getNumberOfSOPInstancesToBeSent();
				if (numToBeSent > 0)
				{
					OFLOG_WARN(dcmsendLogger, "trying to continue with a new association "
						<< "in order to send the remaining " << numToBeSent << " SOP instances");
				}
			}
			else {
				OFLOG_FATAL(dcmsendLogger, "cannot negotiate network association: " << status.text());
				//cleanup();
				return EXITCODE_CANNOT_NEGOTIATE_ASSOCIATION;

			}
		}
		if (status.good())
		{
			CString strNo;
			int nIndex = 0;
			int nSeriesNo = pStudyOri->GetSeriesNum();
			pStudyOri->m_StudyContent.m_nImageCount;

			m_progDcmSend.SetRange(0, m_nTotalCountToSendSelected);
			m_progDcmSend.SetPos(0);

			strNo.Format(L"( %d / %d )", nIndex, m_nTotalCountToSendSelected);
			m_stDcmPrintStatus.SetWindowTextW(strNo);

			for (int i = 0; i < nSeriesNo; i++)
			{
				CSeries* pSeries = pStudyOri->GetSeries(i);

				int nImageNo = pSeries->GetImageNum();


				for (int j = 0; j < nImageNo; j++)
				{
					CImageObject* pIO = pSeries->GetImageObject(j);
					if (pIO != NULL && pIO->m_bSelectedToSend == TRUE)
					{
						CStringA m_strFullPathA;
						m_strFullPathA = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

						//////////////////////////////////////////////////////////////////////////////////////////
						if (m_strFullPathA.GetLength() < 1)
						{
							CString strFullPath;
							strFullPath = g_strTempImage + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
							if (AccessFile(strFullPath) == TRUE)
							{
								m_strFullPathA = strFullPath;
							}
							else
							{
								CUniFBManager* pFBM = CUniFBManager::GetInstance();
								strFullPath = pFBM->GetObjectLocation(pIO->m_ObjectContent.m_strSOPInstanceUID);
								if (AccessFile(strFullPath) == TRUE)
								{
									m_strFullPathA = strFullPath;
								}
							}
						}
						//////////////////////////////////////////////////////////////////////////////////////////
						const char* currentFilename = m_strFullPathA;
						storageSCU.removeAllSOPInstances();
						storageSCU.resetSentStatus(TRUE);
						storageSCU.SetPresentationContextCounter(0);
						status = storageSCU.addDicomFile(currentFilename, opt_readMode, opt_checkUIDValues);
						if (status.good())
						{

							status = storageSCU.addPresentationContexts();
							if (status.good())
							{
								OFLOG_INFO(dcmsendLogger, "sending SOP instances ...");
								/* send SOP instances to be transferred */
								status = storageSCU.sendSOPInstances();
								if (status.bad())
								{
									OFLOG_FATAL(dcmsendLogger, "cannot send SOP instance: " << status.text());
									// handle certain error conditions (initiated by the communication peer)
									if (status == DUL_PEERREQUESTEDRELEASE)
									{
										// peer requested release (aborting)
										storageSCU.closeAssociation(DCMSCU_PEER_REQUESTED_RELEASE);
									}
									else if (status == DUL_PEERABORTEDASSOCIATION)
									{
										// peer aborted the association
										storageSCU.closeAssociation(DCMSCU_PEER_ABORTED_ASSOCIATION);
									}
									//cleanup();
									return EXITCODE_CANNOT_SEND_REQUEST;

								}
								else
								{
									m_progDcmSend.SetPos(nIndex + 1);
									strNo.Format(L"( %d / %d )", nIndex + 1, m_nTotalCountToSendSelected);
									m_stDcmPrintStatus.SetWindowTextW(strNo);

									pFBM->UpdateSentObject(pIO->m_ObjectContent.m_strSOPInstanceUID, TRUE);
									strLogA.Format("successful to sending object (%s) to AET(%s) / IP (%s) / Port (%d) ", pIO->m_ObjectContent.m_strSOPInstanceUID, opt_peerTitle, opt_peer, opt_port);
									UniTraceA(strLogA);

									nIndex++;
								}
								CUniDataBox* pBox = CUniDataBox::GetInstance();
								if (pBox->m_pUserProfile->m_ND.m_nDcmSendInterval > 0)
								{
									int nInterval = pBox->m_pUserProfile->m_ND.m_nDcmSendInterval * 1000;
									Sleep(nInterval);
								}
							}
						}
					}
				}
			}
		}
		if (pStudy != NULL)
		{
			if (pBox->m_pUserProfile->m_ND.m_bSendAsASeries == TRUE)
				pStudy->Recover();
			else
				pStudy->Recover();
			//	pStudy->RollbackSeriesInstanceUID();

			delete pStudy;
			pStudy = NULL;
		}
		//		AfxMessageBox(L"Send Completed!");
		/* close current network association */
		storageSCU.releaseAssociation();
		/* check whether multiple associations are permitted */
		if (!opt_multipleAssociations)
			break;
	}
	storageSCU.resetSentStatus();
	//storageSCU.clear();
	//storageSCU.freeNetwork();
	//storageSCU.closeAssociation();
	//storageSCU.releaseAssociation();

	/* make sure that everything is cleaned up properly */
	//cleanup();
	return TRUE;
}


void CDcmSendDlg::OnBtnSelectedFileSend()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	CStudy* pStudy = NULL;
	if (m_pSendStudyM->GetSize() == 1)
	{
		pStudy = m_pSendStudyM->GetStudy(0);
	}
	else
		return;

	POSITION pos = m_lcDcmSendList.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_lcDcmSendList.GetNextSelectedItem(pos);
		m_strPeerAETitle = m_lcDcmSendList.GetItemText(nItem, 0);
		m_strPeerHostAddress = m_lcDcmSendList.GetItemText(nItem, 1);
		m_uPeerPortNo = _tstoi(m_lcDcmSendList.GetItemText(nItem, 2));
	}
	else
	{
		AfxMessageBox(L"Please select destination to send");
	}

	int nCount = 0;
	pos = m_lcDCMFile.GetFirstSelectedItemPosition();
	m_nTotalCountToSendSelected = 0;
	while (pos)
	{
		//POSITION oldpos = pos;
		int nItem = m_lcDCMFile.GetNextSelectedItem(pos);
		CString strSeriesDesc, strSeriesInstanceUID;
		strSeriesDesc = m_lcDCMFile.GetItemText(nItem, 0);
		strSeriesInstanceUID = m_lcDCMFile.GetItemText(nItem, 1);
		CheckSelected(pStudy, strSeriesInstanceUID);
		
		nCount += 1;
	}
	m_nTotalCountToSendSelected = nCount;

	//EnterCriticalSection(&g_CritSend);
	if (pStudy != NULL)
	{
		if (CheckSaved(pStudy) == FALSE)
		{
			CString strExamInfo;

			strExamInfo.Format(L"Please save the exam (%s / %s / %s before DICOM send"
				, pStudy->m_StudyContent.m_strPatientName
				, pStudy->m_StudyContent.m_strPatientID
				, pStudy->m_StudyContent.m_strStudyDesc);

			AfxMessageBox(strExamInfo);

		}
		else
		{
			SendSelected(pStudy);
		}
	}
	//LeaveCriticalSection(&g_CritSend);

	m_lcDCMFile.DeleteAllItems();

	if (m_pSendStudyM->GetSize() == 1)
	{
		CStudy* pStudy = m_pSendStudyM->GetStudy(0);
		if (pStudy != NULL)
		{
			int nSeriesNum = pStudy->GetSeriesNum();
			for (int i = 0; i < nSeriesNum; i++)
			{
				CSeries* pSeries = pStudy->GetSeries(i);
				if (pSeries != NULL)
				{
					CString strSeriesDesc, SeriesInstanceUID;
					strSeriesDesc = pSeries->m_SeriesContent.m_strSeriesDesc;
					SeriesInstanceUID = pSeries->m_SeriesContent.m_strSeriesInstanceUID;
					m_lcDCMFile.InsertItem(i, strSeriesDesc, 0);
					m_lcDCMFile.SetItem(i, 1, LVIF_TEXT, SeriesInstanceUID, 0, NULL, NULL, NULL);
					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO != NULL)
					{
						pIO->m_bSelectedToSend = FALSE;
					}
				}
			}
		}
		CString strSelFile;
		strSelFile.Format(L"%s/%s (%s)", pStudy->m_StudyContent.m_strPatientName, pStudy->m_StudyContent.m_strPatientID, pStudy->m_StudyContent.m_strStudyDesc);
		m_stSelFile.SetWindowTextW(strSelFile);
	}
}

void CDcmSendDlg::CheckSelected(CStudy* pStudy, CString strSeriesInstanceUID)
{
	if (pStudy != NULL && strSeriesInstanceUID.GetLength() > 0)
	{
		CSeries* pSeries = pStudy->GetSeries(strSeriesInstanceUID);
		if (pSeries != NULL)
		{
			CImageObject* pIO = pSeries->GetImageObject(0);
			if (pIO != NULL)
			{
				pIO->m_bSelectedToSend = TRUE;
			}
		}
	}
}

BOOL CDcmSendDlg::CheckSaved(CStudy* pStudy)
{
	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	if (pStudy != NULL)
	{
		int nSeriesNum = pStudy->GetSeriesNum();
		for (int i = 0; i < nSeriesNum; i++)
		{
			CSeries* pSeries = pStudy->GetSeries(i);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);
				if (pIO != NULL)
				{
					if (pIO->m_ObjectContent.m_strFullPath.GetLength() < 1 ||
						pIO->m_ObjectContent.m_strFilename.GetLength() < 1)
					{
						CString strFullPath = pFBM->GetObjectLocation(pIO->m_ObjectContent.m_strSOPInstanceUID);
						if (AccessFile(strFullPath) == TRUE)
						{
							return TRUE;
						}
						return FALSE;
					}
				}
				else
					return FALSE;
			}
		}
		return TRUE;
	}
}
