// ConfigViewerDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigViewerDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "CropSizeSettingDlg.h"

// CConfigViewerDlg 대화 상자입니다.
extern CString g_strRawFileLoc;
extern BOOL RemoveAllDirectoryWrap(CString strPath);
extern BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
extern BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL ScanDirectoryN(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL ScanDirectoryToDelete(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
IMPLEMENT_DYNAMIC(CConfigViewerDlg, CDialogEx)

CConfigViewerDlg::CConfigViewerDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_VIEWER, pParent)
{
	m_nFontHeight = 18;
	m_strFontName = L"Tahoma";
	//m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CConfigViewerDlg::~CConfigViewerDlg()
{
}

void CConfigViewerDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_MARKING_GRAY_LEVEL, m_edMarkingGrayLevel);
	DDX_Control(pDX, IDC_ED_MARKING_DEFAULT_SIZE_X, m_edMarkingDefaultSizeX);
	DDX_Control(pDX, IDC_ED_MARKING_DEFAULT_SIZE_Y, m_edMarkingDefaultSizeY);
	DDX_Control(pDX, IDC_CK_CROP_ALL, m_ckCropAll);
	DDX_Control(pDX, IDC_CB_DEFAULT_MARKING_POSITION, m_cbDefaultMarkingPos);
	DDX_Control(pDX, IDC_CB_DEFAULT_MARKING_POSITION2, m_cbDefaultMarkingPos2);
	DDX_Control(pDX, IDC_CK_SET_DET__STUDY_TAB_CLICK, m_ckSetDetWhenStudyTabClick);
	DDX_Control(pDX, IDC_CK_WRITE_CAL_RAW_ONLY, m_ckWriteCalRawOnly);
	DDX_Control(pDX, IDC_ED_KEEP_RAW_NUM, m_edKeepRawNum);
	DDX_Control(pDX, IDC_CK_DEL_RAW_WHEN_PRO_CLOSE, m_ckDelRawWhenProClose);
}


BEGIN_MESSAGE_MAP(CConfigViewerDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CROP_SIZE, &CConfigViewerDlg::OnBtnCropSize)
	ON_BN_CLICKED(IDC_BTN_REMOVE_RAWFILE, &CConfigViewerDlg::OnBtnRemoveRawfile)
END_MESSAGE_MAP()


// CConfigViewerDlg 메시지 처리기입니다.
void CConfigViewerDlg::Set()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	CString strTemp;

	m_edMarkingGrayLevel.GetWindowTextW(strTemp);
	
	pBox->m_pUserProfile->m_VD.m_nMarkingGrayLevel = _tstoi(strTemp);

	m_edMarkingDefaultSizeX.GetWindowTextW(strTemp);
	pBox->m_pUserProfile->m_VD.m_nMarkingSizeX = _tstoi(strTemp);

	m_edMarkingDefaultSizeY.GetWindowTextW(strTemp);
	pBox->m_pUserProfile->m_VD.m_nMarkingSizeY = _tstoi(strTemp);

	if (m_ckCropAll.GetCheck() == BST_CHECKED)
		pBox->m_pUserProfile->m_VD.m_bCropAll = TRUE;
	else
		pBox->m_pUserProfile->m_VD.m_bCropAll = FALSE;

	int nCurSel = m_cbDefaultMarkingPos.GetCurSel();
	pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos = nCurSel;

	nCurSel = m_cbDefaultMarkingPos2.GetCurSel();
	pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos2 = nCurSel;

	if (m_ckSetDetWhenStudyTabClick.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_VD.m_bSetDetWhenStudyTabClick = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_VD.m_bSetDetWhenStudyTabClick = FALSE;
	}

	if (m_ckWriteCalRawOnly.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_VD.m_bWriteCalRawOnly = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_VD.m_bWriteCalRawOnly = FALSE;
	}
	if (m_ckDelRawWhenProClose.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_VD.m_bDelRawWhenProClose = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_VD.m_bDelRawWhenProClose = FALSE;
	}

	m_edKeepRawNum.GetWindowTextW(strTemp);
	pBox->m_pUserProfile->m_VD.m_nKeepRawNum = _tstoi(strTemp);
}

void CConfigViewerDlg::OnPaint()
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


BOOL CConfigViewerDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strTemp;
	
	strTemp.Format(L"%d", pBox->m_pUserProfile->m_VD.m_nMarkingGrayLevel);
	m_edMarkingGrayLevel.SetWindowTextW(strTemp);
	m_edMarkingGrayLevel.ShowWindow(SW_HIDE);

	strTemp.Format(L"%d", pBox->m_pUserProfile->m_VD.m_nMarkingSizeX);
	m_edMarkingDefaultSizeX.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pBox->m_pUserProfile->m_VD.m_nMarkingSizeY);
	m_edMarkingDefaultSizeY.SetWindowTextW(strTemp);
		
	if (pBox->m_pUserProfile->m_VD.m_bCropAll == TRUE)
		m_ckCropAll.SetCheck(BST_CHECKED);
	else
		m_ckCropAll.SetCheck(BST_UNCHECKED);


	m_cbDefaultMarkingPos.AddString(L"Left/Top");
	m_cbDefaultMarkingPos.AddString(L"Right/Top");
	m_cbDefaultMarkingPos.AddString(L"Left/Bottom");
	m_cbDefaultMarkingPos.AddString(L"Right/Bottom");
	m_cbDefaultMarkingPos.SetCurSel(pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos);

	m_cbDefaultMarkingPos2.AddString(L"Left/Top");
	m_cbDefaultMarkingPos2.AddString(L"Right/Top");
	m_cbDefaultMarkingPos2.AddString(L"Left/Bottom");
	m_cbDefaultMarkingPos2.AddString(L"Right/Bottom");
	m_cbDefaultMarkingPos2.SetCurSel(pBox->m_pUserProfile->m_VD.m_nDefaultMarkingPos2);

	if (pBox->m_pUserProfile->m_VD.m_bSetDetWhenStudyTabClick == TRUE)
	{
		m_ckSetDetWhenStudyTabClick.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckSetDetWhenStudyTabClick.SetCheck(BST_UNCHECKED);
	}

	if (pBox->m_pUserProfile->m_VD.m_bWriteCalRawOnly == TRUE)
	{
		m_ckWriteCalRawOnly.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckWriteCalRawOnly.SetCheck(BST_UNCHECKED);
	}
	strTemp.Format(L"%d", pBox->m_pUserProfile->m_VD.m_nKeepRawNum);
	m_edKeepRawNum.SetWindowTextW(strTemp);		

	if (pBox->m_pUserProfile->m_VD.m_bDelRawWhenProClose == TRUE)
	{
		m_ckDelRawWhenProClose.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckDelRawWhenProClose.SetCheck(BST_UNCHECKED);
	}


	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CConfigViewerDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CConfigViewerDlg::OnBtnCropSize()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CCropSizeSettingDlg dlg;
	dlg.DoModal();
}


void CConfigViewerDlg::OnBtnRemoveRawfile()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strRawFolder;
	CStringArray arrRawFile;
	//strRawFolder = L"D:\\TestImage\\DetleteTest";
	strRawFolder = g_strRawFileLoc;
	ScanDirectoryToDelete(strRawFolder, &arrRawFile, L"raw", TRUE);
	int nCount = arrRawFile.GetCount(), nDelete=0;
	nDelete = nCount - pBox->m_pUserProfile->m_VD.m_nKeepRawNum;
	if (nDelete < 0) nDelete = 0;
	for (int i = 0; i < nDelete; i++)
	{
		CString strPath;
		strPath = arrRawFile.GetAt(i);
		DeleteFile(strPath);
	}
}
