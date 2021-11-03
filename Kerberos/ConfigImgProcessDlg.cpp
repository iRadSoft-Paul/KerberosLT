// ConfigImgProcessDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigImgProcessDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "AddEnhancementDlg.h"
#include "MsgBox.h"
#include "AddGridFilter.h"
#include "IGridFilter.h"
#include "SelectIPOptionDlg.h"
extern CString g_strIPMapFolder;
// CConfigImgProcessDlg 대화 상자입니다.

BOOL CompareDescED(CEnhanceDataSet* prev, CEnhanceDataSet* next);
BOOL CompareAscED(CEnhanceDataSet* prev, CEnhanceDataSet* next);

IMPLEMENT_DYNAMIC(CConfigImgProcessDlg, CDialogEx)

CConfigImgProcessDlg::CConfigImgProcessDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_IMG_PROCESS, pParent)
	, m_nRadioCropSel(0)
{
	m_nFontHeight = 14;
	m_strFontName = L"Tahoma";
	m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	int j = 0;
	for (int i = 50; i < 101; i++)
	{
		m_fGammaIndex[i] = 1.0 + (0.015* (i - 50));
		m_fGammaIndex[50 - j] = 1.0 / m_fGammaIndex[i];
		m_fContrastIndex[i] = 1.0 + (0.01* (i - 50));
		m_fContrastIndex[50 - j] = 1.0 - (0.01* (i - 50));;
		j++;
	}
	int nValue = -50;
	for (int i = 0; i < 101; i++)
	{
		m_nLatitudeIndex[i] = nValue;
		m_nShiftLKIndex[i] = nValue++;
	}
	j = 0;
	for (int i = 50; i < 101; i++)
	{
		m_fRescaleIndex[i] = 1.0 + (0.5* (i - 50));
		m_fRescaleIndex[50 - j++] = 1.0 / m_fRescaleIndex[i];
	}
	j = 0;
	for (int i = 50; i < 101; i++)
	{
		m_nBrightnessIndex[i] = ((i - 50) * 100);
		m_nBrightnessIndex[50 - j++] = (m_nBrightnessIndex[i] * -1);
	}
	for (int i = 0; i < 50; i++)
	{
		m_fMultiscaleIndex[i] = 1.0 + (0.01* i);
	}
}

CConfigImgProcessDlg::~CConfigImgProcessDlg()
{
}

void CConfigImgProcessDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_IP_ENHANCEMENT, m_listEnhancement);
	//  DDX_Control(pDX, IDC_BTN_CREATE, m_btnRadioCropNone);
	DDX_Radio(pDX, IDC_RADIO_IC_NONE, m_nRadioCropSel);
	DDX_Control(pDX, IDC_CB_CROP_LINE_WIDTH, m_cbCropLineWidth);
	DDX_Control(pDX, IDC_CB_GRID_FILTER_LIST, m_cbGridFilterList);
	DDX_Control(pDX, IDC_CB_BIT_DEPTH_RESCALE, m_cbBitDepthRescale);
	DDX_Control(pDX, IDC_CK_USE_ROUGH_85LINE_GRID_FILTER, m_ckUseRough85LineGridFilter);
	DDX_Control(pDX, IDC_CB_BOOST_FILTER_CREATION, m_cbBoostFilterCreation);
}


BEGIN_MESSAGE_MAP(CConfigImgProcessDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
	ON_BN_CLICKED(IDC_BTN_CREATE, &CConfigImgProcessDlg::OnBtnCreate)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CConfigImgProcessDlg::OnBtnDelete)
	ON_BN_CLICKED(IDC_BTN_EDIT_EN, &CConfigImgProcessDlg::OnBtnEditEn)
	ON_BN_CLICKED(IDC_BTN_GRID_FILTER_DEL, &CConfigImgProcessDlg::OnBtnGridFilterDel)
	ON_BN_CLICKED(IDC_BTN_GRID_FILTER_ADD, &CConfigImgProcessDlg::OnBtnGridFilterAdd)
	ON_BN_CLICKED(IDC_BTN_GRID_FILTER_EDIT, &CConfigImgProcessDlg::OnBtnGridFilterEdit)
END_MESSAGE_MAP()


// CConfigImgProcessDlg 메시지 처리기입니다.
void CConfigImgProcessDlg::Set()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLineWidth;
	UpdateData(TRUE);
	pBox->m_pUserProfile->m_ID.m_nCrop = m_nRadioCropSel;
	int nIndex = m_cbCropLineWidth.GetCurSel();
	m_cbCropLineWidth.GetLBText(nIndex, strLineWidth);
	pBox->m_pUserProfile->m_ID.m_nCropWidth = pBox->m_pUserProfile->m_ID.m_nCropHeight = _tstoi(strLineWidth);

	pBox->m_pUserProfile->m_ID.m_nBitDepthRescale = m_cbBitDepthRescale.GetCurSel(); // 0 is Low, 1 is Middle, 2 is High

	if (m_ckUseRough85LineGridFilter.GetCheck() == BST_CHECKED)
	{
		pBox->m_pUserProfile->m_ID.m_bUseRough85LineGridFilter = TRUE;
	}
	else
	{
		pBox->m_pUserProfile->m_ID.m_bUseRough85LineGridFilter = FALSE;
	}

	pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation = m_cbBoostFilterCreation.GetCurSel(); // 0 is Low, 1 is Middle, 2 is High

}

void CConfigImgProcessDlg::OnPaint()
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


BOOL CConfigImgProcessDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nRadioCropSel = pBox->m_pUserProfile->m_ID.m_nCrop;
	UpdateData(FALSE);
	m_cbCropLineWidth.AddString(L"8");
	m_cbCropLineWidth.AddString(L"16");
	//m_cbCropLineWidth.AddString(L"32");
	//m_cbCropLineWidth.AddString(L"48");
	
	

	switch (pBox->m_pUserProfile->m_ID.m_nCropWidth)
	{
	case 8:
		m_cbCropLineWidth.SetCurSel(0);
		break;
	case 16:
		m_cbCropLineWidth.SetCurSel(1);
		break;
	case 32:
		m_cbCropLineWidth.SetCurSel(2);
		break;
	case 48:
		break;
		m_cbCropLineWidth.SetCurSel(3);
	default:
		m_cbCropLineWidth.SetCurSel(0);
		break;
	}

	m_listEnhancement.SetFont(&m_Font);

	m_listEnhancement.InsertColumn(0, _T("ALIAS"), LVCFMT_LEFT, 100);
	m_listEnhancement.InsertColumn(1, _T("PROC"), LVCFMT_LEFT, 100);
	m_listEnhancement.InsertColumn(2, _T("T-Scale"), LVCFMT_LEFT, 40);
	m_listEnhancement.InsertColumn(3, _T("T-Scale Strength"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(4, _T("Rescale"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(5, _T("Soft"), LVCFMT_LEFT, 65);
	m_listEnhancement.InsertColumn(6, _T("CLAHE"), LVCFMT_LEFT, 55);
	m_listEnhancement.InsertColumn(7, _T("Latitude"), LVCFMT_LEFT, 65);
	m_listEnhancement.InsertColumn(8, _T("Shift Lookup"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(9, _T("MSE"), LVCFMT_LEFT, 40);
	m_listEnhancement.InsertColumn(10, _T("MSE Strength"), LVCFMT_LEFT, 60);

	m_listEnhancement.InsertColumn(11, _T("WIDTH"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(12, _T("HEIGHT"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(13, _T("F-Start"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(14, _T("F-Strength"), LVCFMT_LEFT, 50);
	m_listEnhancement.InsertColumn(15, _T("Gradient"), LVCFMT_LEFT, 65);
	m_listEnhancement.InsertColumn(16, _T("Brightness"), LVCFMT_LEFT, 70);
	m_listEnhancement.InsertColumn(17, _T("Contrast"), LVCFMT_LEFT, 70);
	m_listEnhancement.InsertColumn(18, _T("Gamma"), LVCFMT_LEFT, 60);
	m_listEnhancement.InsertColumn(19, _T("Sharpening"), LVCFMT_LEFT, 65);

	m_listEnhancement.SetExtendedStyle(m_listEnhancement.GetExtendedStyle() |  LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);
	//m_listEnhancement.SetExtendedStyle(m_listEnhancement.GetExtendedStyle() | LVS_EX_SINGLEROW | LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES | LVS_EX_ONECLICKACTIVATE);

	m_arrListRaw.RemoveAll();
//	ScanDirectory(g_strIPMapFolder, &m_arrListRaw, L"raw", TRUE);
	

	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;
	CString strTemp;
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en;
		en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		//if (CheckExist(en.strEnhanceAlias) == TRUE)
		{
			m_listEnhancement.InsertItem(i, en->strAlias, 0);
			m_listEnhancement.SetItem(i, 1, LVIF_TEXT, en->strProc, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 2, LVIF_TEXT, en->strDRC, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 3, LVIF_TEXT, en->strDRCStrength, 0, NULL, NULL, NULL);
			nTemp = _tstoi(en->strRescale);
			strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fRescaleIndex[nTemp] : m_fRescaleIndex[50]);
			m_listEnhancement.SetItem(i, 4, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 5, LVIF_TEXT, en->strAverage, 0, NULL, NULL, NULL);

			m_listEnhancement.SetItem(i, 6, LVIF_TEXT, en->strCLAHE, 0, NULL, NULL, NULL);
			nTemp = _tstoi(en->strLatitude);
			strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nLatitudeIndex[nTemp] : m_nLatitudeIndex[50]);
			m_listEnhancement.SetItem(i, 7, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			nTemp = _tstoi(en->strShiftLookup);
			strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nShiftLKIndex[nTemp] : m_nShiftLKIndex[50]);
			m_listEnhancement.SetItem(i, 8, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			nTemp = _tstoi(en->strMSE);
			strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fMultiscaleIndex[nTemp] : m_fMultiscaleIndex[50]);
			m_listEnhancement.SetItem(i, 9, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 10, LVIF_TEXT, en->strMSEDepth, 0, NULL, NULL, NULL);


			m_listEnhancement.SetItem(i, 11, LVIF_TEXT, en->strWidth, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 12, LVIF_TEXT, en->strHeight, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 13, LVIF_TEXT, en->strFreqStart, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 14, LVIF_TEXT, en->strFreqEnd, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 15, LVIF_TEXT, en->strGradient, 0, NULL, NULL, NULL);
			
			nTemp = _tstoi(en->strBrightness);
			strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nBrightnessIndex[nTemp] : m_nBrightnessIndex[50]);
			m_listEnhancement.SetItem(i, 16, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);

			nTemp = _tstoi(en->strContrast);
			strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fContrastIndex[nTemp] : m_fContrastIndex[50]);
			m_listEnhancement.SetItem(i, 17, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			nTemp = _tstoi(en->strGamma);
			strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fGammaIndex[nTemp] : m_fGammaIndex[50]);
			m_listEnhancement.SetItem(i, 18, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
			m_listEnhancement.SetItem(i, 19, LVIF_TEXT, en->strSharpening, 0, NULL, NULL, NULL);
		}
	}
	if (nSize > 0) 	m_listEnhancement.SetSelectionMark(0);
	if (m_listEnhancement.GetItemCount() > 0)
		m_listEnhancement.SetItemState(0, LVIS_FOCUSED, LVIS_SELECTED);
	
	m_listEnhancement.Invalidate();

	int nGridNum = pBox->m_pGridFilter->GetSize();
	m_cbGridFilterList.AddString(L"Nothing Added");
	for (int i = 0; i < nGridNum; i++)
	{
		CIGridFilter gf;
		gf = pBox->m_pGridFilter->GetGridFilter(i);
		m_cbGridFilterList.AddString(gf.strAlias);
	}
	//if (nGridNum == 0)
	m_cbGridFilterList.SetCurSel(0);

	m_cbBitDepthRescale.AddString(L"LOW");
	m_cbBitDepthRescale.AddString(L"MIDDLE");
	m_cbBitDepthRescale.AddString(L"HIGH");
	m_cbBitDepthRescale.SetCurSel(pBox->m_pUserProfile->m_ID.m_nBitDepthRescale);

	if (pBox->m_pUserProfile->m_ID.m_bUseRough85LineGridFilter == TRUE)
	{
		m_ckUseRough85LineGridFilter.SetCheck(BST_CHECKED);
	}
	else
	{
		m_ckUseRough85LineGridFilter.SetCheck(BST_UNCHECKED);
	}
	m_cbBoostFilterCreation.AddString(L"Disable");
	m_cbBoostFilterCreation.AddString(L"Enable : Keep Shortly");
	m_cbBoostFilterCreation.AddString(L"Enable : Keep Normal");
	m_cbBoostFilterCreation.AddString(L"Enable : Keep Long");
	m_cbBoostFilterCreation.SetCurSel(pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CConfigImgProcessDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CConfigImgProcessDlg::OnBtnCreate()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CAddEnhancementDlg dlg;
	wchar_t wTemp[32];
	if (dlg.DoModal() == IDOK)
	{
		CEnhanceDataSet* en = new CEnhanceDataSet;
		
		en->strAlias = dlg.m_strAlias;
		en->strGridAlias = dlg.m_strGridAlias;
		en->strProc = dlg.m_strProc;
		en->strMedian = dlg.m_strMedian;
		en->strAverage = dlg.m_strAverage;
		
		ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		_itow(dlg.m_nLatitudeCurIndex, wTemp, 10);
		en->strLatitude = wTemp;
		
		ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		_itow(dlg.m_nShiftLKCurIndex, wTemp, 10);
		en->strShiftLookup = wTemp;

		en->strDRC = dlg.m_strDRC;
		en->strDRCStrength = dlg.m_strDRCStr;

		en->strWidth = dlg.m_strWidth;
		en->strHeight = dlg.m_strHeight;
		en->strFreqStart = dlg.m_strFreqStart;
		en->strFreqEnd = dlg.m_strFreqEnd;
		en->strGradient = dlg.m_strGradient;
		en->nBandPassReject = dlg.m_nBandPassReject;

		ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		_itow( dlg.m_nContrastCurIndex, wTemp,10);
		en->strContrast = wTemp;
		ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		_itow(dlg.m_nGammaCurIndex, wTemp, 10);
		en->strGamma = wTemp;

		en->strCLAHE = dlg.m_strClahe;
		en->strCLAHEBox = dlg.m_strClaheBox;
		en->strSharpening = dlg.m_strSharpening;
		en->strSharpenStrength = dlg.m_strSharpenStrength;
		//ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		//_itow(dlg.m_nRescaleCurIndex, wTemp, 10);
		en->strRescale = dlg.m_strRescale;
		en->strMask = dlg.m_strMask;

		//ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		//_itow(dlg.m_nMSECurIndex, wTemp, 10);
		en->strMSE = dlg.m_strMSE;
		en->strMSEDepth = dlg.m_strMSEDepth;

		//ZeroMemory(wTemp, sizeof(wchar_t) * 32);
		//_itow(dlg.m_nBrightnessCurIndex, wTemp, 10);
		en->strBrightness = dlg.m_strBrightness;



		//en->bUseMedian = dlg.m_bUseMedian;
		//en->bUseAverage = dlg.m_bUseAverage;
		//en->bUseLookup = dlg.m_bUseLookup;
		//en->bUseDRC = dlg.m_bUseDRC;
		//en->bUseFFT = dlg.m_bUseFFT;
		//en->bUseContrast = dlg.m_bUseContrast;
		//en->bUseGamma = dlg.m_bUseGamma;
		//en->bUseClahe = dlg.m_bUseClahe;
		//en->bUseSharpening = dlg.m_bUseSharpening;
		//en->bUseRescale = dlg.m_bUseRescale;
		//en->bUseMSE = dlg.m_bUseMSE;
		//en->bUseBrightness = dlg.m_bUseBrightness;
		//en->bUseGrid = dlg.m_bUseGrid;

		en->bUse[CEnhanceDataSet::USE::AVE] = dlg.m_bUseAverage;
		en->bUse[CEnhanceDataSet::USE::LK] = dlg.m_bUseLookup;
		en->bUse[CEnhanceDataSet::USE::DRC] = dlg.m_bUseDRC;
		en->bUse[CEnhanceDataSet::USE::FFT] = dlg.m_bUseFFT;
		en->bUse[CEnhanceDataSet::USE::CONTRAST] = dlg.m_bUseContrast;
		en->bUse[CEnhanceDataSet::USE::GAMMA] = dlg.m_bUseGamma;
		en->bUse[CEnhanceDataSet::USE::CLAHE] = dlg.m_bUseClahe;
		en->bUse[CEnhanceDataSet::USE::SHARPENING] = dlg.m_bUseSharpening;
		en->bUse[CEnhanceDataSet::USE::RESCALE] = dlg.m_bUseRescale;
		en->bUse[CEnhanceDataSet::USE::MSE] = dlg.m_bUseMSE;
		en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = dlg.m_bUseBrightness;
		en->bUse[CEnhanceDataSet::USE::GRID] = dlg.m_bUseGrid;
		en->bUse[CEnhanceDataSet::USE::MASK] = dlg.m_bUseMaskAdd;

		en->bAutoFlip = dlg.m_bFlip;
		en->bAutoReverse = dlg.m_bReverse;
		en->bAutoRotate = dlg.m_bRotate;
		en->bAutoRotateC = dlg.m_bRotateC;
		en->nMarkingIndex = dlg.m_nAutoMarkingIndex;
		en->rtMarkingPos = dlg.m_rtMarkingPos;
		en->nDetIndex = dlg.m_nDetIndex;
		en->nAutoMarkingPos = dlg.m_nAutoMarkingPos;
		en->nAutoPositioningIndex = dlg.m_nAutoPositioningIndex;
		en->strAutoCropSize = dlg.m_strAutoCropSize;
		//en->nMarkingIndex = dlg.m_nMarkingIndex;

		if (en->strAlias.IsEmpty()	||
			en->strWidth.IsEmpty()			||
			en->strHeight.IsEmpty()			||
			en->strFreqStart.IsEmpty()		||
			en->strGradient.IsEmpty()		||
			en->strFreqEnd.IsEmpty()
			)
		{
			//CMsgBox msg;
			//CString strMsg, strCap;
			//strMsg = pBox->LS(MSG_FAIL_INSERT);
			//strCap = pBox->LS(MSG_CAP_WARNING);
			//msg.MessageBoxW(strMsg, strCap, 700, MB_OK, TRUE);

			return;
		}

		pBox->m_pUserProfile->m_ID.m_vIEnhance.push_back(en);
		///////////////////////////////////////////////////////////////////////////////////////////
		// Create map file from equation.
		int nWidth				= _tstoi(en->strWidth);
		int nHeight				= _tstoi(en->strHeight);
		double dFreqStart	= _tstof(en->strFreqStart);
		double dGradient	= _tstof(en->strGradient);
		double dFreqEnd	= _tstof(en->strFreqEnd);
		
		//Mat filter = CreateEnhanceFilter(cv::Size(nWidth, nHeight), dDiameter, dGradient, dStrength);

		//if (WriteEnhanceFilter(filter, en.strEnhanceAlias) == TRUE)
		{
			std::string a;
			
			std::sort(pBox->m_pUserProfile->m_ID.m_vIEnhance.begin(), pBox->m_pUserProfile->m_ID.m_vIEnhance.end(), CompareAscED);

			int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
			RefreshEnList(nSize-1);

			//CMsgBox msg;
			//CString strMsg, strCap;
			//strMsg = pBox->LS(MSG_JOB_SUCCESS);
			//strCap = pBox->LS(MSG_CAP_SUCCESS);
			//msg.MessageBoxW(strMsg, strCap,500, MB_OK, TRUE );
		}
		///////////////////////////////////////////////////////////////////////////////////////////
	}
}
BOOL CompareDescED(CEnhanceDataSet* prev, CEnhanceDataSet* next)
{
	BOOL bResult = FALSE;
	CString a;
	if (prev->strAlias.CompareNoCase(next->strAlias) < 0)
	{
		bResult = FALSE;
	}
	else if (prev->strAlias.CompareNoCase(next->strAlias) > 0)
	{
		bResult = TRUE;
	}
	else // same
	{
		bResult = FALSE;
		/*
		if (nPrev < nNext)
		{
		bResult = FALSE;
		}
		else if (nPrev > nNext)
		{
		bResult = TRUE;
		}
		else // predict no case
		{
		bResult = FALSE;
		}
		*/
	}
	return bResult;

}

BOOL CompareAscED(CEnhanceDataSet* prev, CEnhanceDataSet* next)
{
	BOOL bResult = FALSE;


	if (prev->strAlias.CompareNoCase(next->strAlias) > 0)
	{
		bResult = FALSE;
	}
	else if (prev->strAlias.CompareNoCase(next->strAlias) < 0)
	{
		bResult = TRUE;
	}
	else // same
	{
		bResult = FALSE;
		/*
		int nPrev = prev.GetRow(), nNext = next.GetRow();
		if (nPrev > nNext)
		{
		bResult = FALSE;
		}
		else if (nPrev < nNext)
		{
		bResult = TRUE;
		}

		else // predict no case
		{
		bResult = FALSE;
		}
		*/
	}
	return bResult;
}

void CConfigImgProcessDlg::OnBtnDelete()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString str;
	str.Format(L"Do you want to delete selected image processing parameter?");
	if (AfxMessageBox(str, MB_OKCANCEL) == IDOK)
	{
		POSITION pos = m_listEnhancement.GetFirstSelectedItemPosition();
		if (pos)
		{
			//POSITION oldpos = pos;
			int nItem = m_listEnhancement.GetNextSelectedItem(pos);
			CString strAlias = m_listEnhancement.GetItemText(nItem, 0);
			CEnhanceDataSet* en = NULL;
			int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
			for (int i = 0; i < nSize; i++)
			{
				en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
				if (strAlias == en->strAlias)
				{
					pBox->m_pUserProfile->m_ID.m_vIEnhance.erase(pBox->m_pUserProfile->m_ID.m_vIEnhance.begin() + i);
					if (en != NULL)
					{
						delete en;		en = NULL;
					}
					break;
				}
			}
			RefreshEnList();
		}
	}
}

BOOL CConfigImgProcessDlg::CheckExist(CString strAlias)
{
	g_strIPMapFolder;
	CString strPath, strTemp1, strTemp2;
	int nSize = m_arrListRaw.GetSize();
	for (int i = 0; i < nSize; i++)
	{
		strPath = m_arrListRaw[0];
		strTemp1 = strPath.Left(strPath.GetLength() - 4);
		strTemp2 = strPath.Right(strPath.ReverseFind(L'\\'));
		if (strAlias == strTemp2)
		{
			return TRUE;
		}
	}
	return FALSE;
}


BOOL CConfigImgProcessDlg::ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	strExtension = strExtension.MakeLower();

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do {
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString str = strPath + _T("\\") + stFindFileBuf.cFileName;
					if (strExtension == _T("*"))
					{
						strPathArray->Add(str);
					}
					else
					{
						if (AccessFile(str)) // available to read.
						{
							CString strFileExtension = str.Right(4);
							if (strFileExtension.Left(1) == _T("."))
							{
								strFileExtension = strFileExtension.Right(3);
								strFileExtension = strFileExtension.MakeLower();
								if (strFileExtension == strExtension)
								{
									strPathArray->Add(str);
								}
							}
							else
							{
								continue;
							}
						}
					}
				}
			}
			//if (strPathArray->GetCount() > 2000)
			//{
			//	break;
			//}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

BOOL CConfigImgProcessDlg::AccessFile(CString strPath) // full path
{
	if (strPath.GetLength())
	{
		HANDLE hFile = NULL;
		hFile = CreateFile(strPath.GetBuffer(0), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return FALSE;
		}
		CloseHandle(hFile);
	}
	return TRUE;
}

BOOL CConfigImgProcessDlg::RefreshEnList(int nRowSelected)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	//m_arrListRaw.RemoveAll();
	m_listEnhancement.DeleteAllItems();

	//ScanDirectory(g_strIPMapFolder, &m_arrListRaw, L"raw", TRUE);

	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;
	CString strTemp;
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en;
		en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		//if (CheckExist(en->strEnhanceAlias) == TRUE)
		//{
		m_listEnhancement.InsertItem(i, en->strAlias, 0);

		m_listEnhancement.SetItem(i, 1, LVIF_TEXT, en->strProc, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 2, LVIF_TEXT, en->strDRC, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 3, LVIF_TEXT, en->strDRCStrength, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strRescale);
		strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fRescaleIndex[nTemp] : m_fRescaleIndex[50]);
		m_listEnhancement.SetItem(i, 4, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 5, LVIF_TEXT, en->strAverage, 0, NULL, NULL, NULL);

		m_listEnhancement.SetItem(i, 6, LVIF_TEXT, en->strCLAHE, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strLatitude);
		strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nLatitudeIndex[nTemp] : m_nLatitudeIndex[50]);
		m_listEnhancement.SetItem(i, 7, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strShiftLookup);
		strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nShiftLKIndex[nTemp] : m_nShiftLKIndex[50]);
		m_listEnhancement.SetItem(i, 8, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strMSE);
		strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fMultiscaleIndex[nTemp] : m_fMultiscaleIndex[50]);

		m_listEnhancement.SetItem(i, 9, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 10, LVIF_TEXT, en->strMSEDepth, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 11, LVIF_TEXT, en->strWidth, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 12, LVIF_TEXT, en->strHeight, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 13, LVIF_TEXT, en->strFreqStart, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 14, LVIF_TEXT, en->strFreqEnd, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 15, LVIF_TEXT, en->strGradient, 0, NULL, NULL, NULL);

		nTemp = _tstoi(en->strBrightness);
		strTemp.Format(L"%d", (nTemp>-1 && nTemp<101) ? m_nBrightnessIndex[nTemp] : m_nBrightnessIndex[50]);
		m_listEnhancement.SetItem(i, 16, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strContrast);
		strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fContrastIndex[nTemp] : m_fContrastIndex[50]);
		m_listEnhancement.SetItem(i, 17, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		nTemp = _tstoi(en->strGamma);
		strTemp.Format(L"%.02f", (nTemp>-1 && nTemp<101) ? m_fGammaIndex[nTemp] : m_fGammaIndex[50]);
		m_listEnhancement.SetItem(i, 18, LVIF_TEXT, strTemp, 0, NULL, NULL, NULL);
		m_listEnhancement.SetItem(i, 19, LVIF_TEXT, en->strSharpening, 0, NULL, NULL, NULL);
		//}
	}
	if (nSize > 0 && nSize > nRowSelected)
	{
		m_listEnhancement.SetSelectionMark(nRowSelected);
	}
	else
	{
		m_listEnhancement.SetSelectionMark(0);
	}
	if (m_listEnhancement.GetItemCount() > 0)
	{
		CRect rt;
		m_listEnhancement.GetItemRect(0, rt, LVIR_BOUNDS);
		CSize sz(0, rt.Height()*nRowSelected);
		m_listEnhancement.Scroll(sz);

		m_listEnhancement.SetItemState(nRowSelected, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
	}
		

	//m_listEnhancement.Invalidate();
	return TRUE;
}

BOOL CConfigImgProcessDlg::RefreshGFList()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_cbGridFilterList.ResetContent();
	m_cbGridFilterList.AddString(L"Nothing selected");

	int nSize = pBox->m_pGridFilter->GetSize();
	for (int i = 0; i < nSize; i++)
	{
		CIGridFilter gf = pBox->m_pGridFilter->GetGridFilter(i);
		if (!gf.IsEmpty())
		{
			m_cbGridFilterList.AddString(gf.strAlias);
		}
	}
	m_cbGridFilterList.SetCurSel(0);

	return TRUE;
}

Mat CConfigImgProcessDlg::CreateEnhanceFilter(cv::Size size, double dDiameter, double dGradient, double dStrength)
{
	Mat tmp = Mat(size, CV_32F), filter;
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = 60; // Pass Freq.
	double n = 2; // Gradiant.
	if ((dDiameter > 0 && dDiameter < 1000) && (dGradient >= 2.0 && dGradient <= 8.0) && (dStrength >= 1.0 && dStrength <= 3.0))
	{
		D = dDiameter; // Pass Freq.
		n = dGradient; // Gradiant.
	   // Reverse butterworth. (1 - butterworth)
		for (int i = 0; i < tmp.rows; i++)
		{
			for (int j = 0; j < tmp.cols; j++)
			{
				radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
				tmp.at<float>(i, j) = 2 * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
			}
		}
		Mat toMerge[] = { tmp, tmp };

		merge(toMerge, 2, filter);
	}
	return filter;
}

BOOL CConfigImgProcessDlg::WriteEnhanceFilter(Mat& matFilter, CString strAlias)
{
	unsigned char* pData = matFilter.data;
	int nRow = 0, nCol = 0;
	nRow = matFilter.rows;
	nCol = matFilter.cols;
	int nSize = (nRow) * (nCol) * 2; // Because dataset is unsigned short. (2Byte)

	CFile file;
	CString strFilename;
	strFilename.Format(L"%s%s.raw", g_strIPMapFolder, strAlias);
	if (file.Open(strFilename, CFile::modeCreate | CFile::modeWrite | CFile::typeBinary, 0) == TRUE)
	{
		file.Write(pData, nSize);
		file.Close();
		return TRUE;
	}
	else
		return FALSE;
}



void CConfigImgProcessDlg::OnBtnEditEn()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CEnhanceDataSet* en = NULL;
	int nItem = -1, nSelectedIndex = -1, nSelected = -1;
	// Check which one is selected.
	vector<CString> strAliasList;
	POSITION pos = m_listEnhancement.GetFirstSelectedItemPosition();
	while (pos)
	{
		nItem = m_listEnhancement.GetNextSelectedItem(pos);
		CString strAlias = m_listEnhancement.GetItemText(nItem, 0);
		strAliasList.push_back(strAlias);
	}

	pos = m_listEnhancement.GetFirstSelectedItemPosition();
	if (pos)
	{
		//POSITION oldpos = pos;
		nItem = m_listEnhancement.GetNextSelectedItem(pos);
		CString strAlias = m_listEnhancement.GetItemText(nItem, 0);

		int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
		for (nSelectedIndex = 0; nSelectedIndex < nSize; nSelectedIndex++)
		{
			if (strAlias == pBox->m_pUserProfile->m_ID.m_vIEnhance[nSelectedIndex]->strAlias)
			{
				en = pBox->m_pUserProfile->m_ID.m_vIEnhance[nSelectedIndex];
				nSelected = nSelectedIndex;
				break;
			}
		}
		if (en == NULL)
		{
			AfxMessageBox(L"There is no selected item to edit!");
			return;
		}

		CAddEnhancementDlg dlg;

 		dlg.m_strAlias = en->strAlias;
		dlg.m_strGridAlias = en->strGridAlias;
		dlg.m_strProc = en->strProc;
		dlg.m_strMedian = en->strMedian;
		dlg.m_strAverage = en->strAverage;
		dlg.m_nLKType = en->nLKType;
		dlg.m_strLatitude =(en->strLatitude);
		dlg.m_strShiftLK = (en->strShiftLookup);

		dlg.m_strDRC = en->strDRC;
		dlg.m_strDRCStr = en->strDRCStrength;

		dlg.m_strWidth = en->strWidth;
		dlg.m_strHeight = en->strHeight;
		dlg.m_strFreqStart = en->strFreqStart;
		dlg.m_strFreqEnd = en->strFreqEnd;
		dlg.m_strGradient = en->strGradient;
		dlg.m_nBandPassReject = en->nBandPassReject;

		dlg.m_strContrast = (en->strContrast);
		dlg.m_strGamma = (en->strGamma);

		dlg.m_strClahe = en->strCLAHE;
		dlg.m_strClaheBox = en->strCLAHEBox;
		dlg.m_strSharpening = en->strSharpening;
		dlg.m_strSharpenStrength = en->strSharpenStrength;

		dlg.m_strRescale = en->strRescale;
		if (en->strMask.IsEmpty())
			en->strMask = L"40";
		dlg.m_strMask = en->strMask;

		
		dlg.m_strMSE = en->strMSE;
		dlg.m_strMSEDepth = en->strMSEDepth;
		dlg.m_strBrightness = en->strBrightness;

		//dlg.m_bUseMedian = en->bUseMedian;
		//dlg.m_bUseAverage = en->bUseAverage;
		//dlg.m_bUseLookup = en->bUseLookup;
		//dlg.m_bUseDRC = en->bUseDRC;
		//dlg.m_bUseFFT = en->bUseFFT;
		//dlg.m_bUseContrast = en->bUseContrast;
		//dlg.m_bUseGamma = en->bUseGamma;
		//dlg.m_bUseClahe = en->bUseClahe;
		//dlg.m_bUseSharpening = en->bUseSharpening;
		//dlg.m_bUseRescale = en->bUseRescale;
		//dlg.m_bUseMSE = en->bUseMSE;
		//dlg.m_bUseBrightness = en->bUseBrightness;
		//dlg.m_bUseGrid = en->bUseGrid;

		dlg.m_bUseAverage = en->bUse[CEnhanceDataSet::USE::AVE];
		dlg.m_bUseLookup = en->bUse[CEnhanceDataSet::USE::LK];
		dlg.m_bUseDRC = en->bUse[CEnhanceDataSet::USE::DRC];
		dlg.m_bUseFFT = en->bUse[CEnhanceDataSet::USE::FFT];
		dlg.m_bUseContrast = en->bUse[CEnhanceDataSet::USE::CONTRAST];
		dlg.m_bUseGamma = en->bUse[CEnhanceDataSet::USE::GAMMA];
		dlg.m_bUseClahe = en->bUse[CEnhanceDataSet::USE::CLAHE];
		dlg.m_bUseSharpening = en->bUse[CEnhanceDataSet::USE::SHARPENING];
		dlg.m_bUseRescale = en->bUse[CEnhanceDataSet::USE::RESCALE];
		dlg.m_bUseMSE = en->bUse[CEnhanceDataSet::USE::MSE];
		dlg.m_bUseBrightness = en->bUse[CEnhanceDataSet::USE::BRIGHTNESS];
		dlg.m_bUseGrid = en->bUse[CEnhanceDataSet::USE::GRID];
		dlg.m_bUseMaskAdd = en->bUse[CEnhanceDataSet::USE::MASK];

		dlg.m_bFlip = en->bAutoFlip;
		dlg.m_bReverse = en->bAutoReverse;
		dlg.m_bRotate = en->bAutoRotate;
		dlg.m_bRotateC = en->bAutoRotateC;
		dlg.m_nAutoMarkingIndex = en->nMarkingIndex;
		dlg.m_rtMarkingPos = en->rtMarkingPos;
		//dlg.m_nMarkingIndex = en->nMarkingIndex;
		dlg.m_nDetIndex = en->nDetIndex;
		dlg.m_nAutoMarkingPos = en->nAutoMarkingPos;
		dlg.m_nAutoPositioningIndex = en->nAutoPositioningIndex;
		dlg.m_strAutoCropSize = en->strAutoCropSize;

		if (dlg.DoModal() == IDOK)
		{
			wchar_t wTemp[32];
			en->strAlias = dlg.m_strAlias;
			en->strGridAlias = dlg.m_strGridAlias;
			en->strProc = dlg.m_strProc;
			en->strMedian = dlg.m_strMedian;
			en->strAverage = dlg.m_strAverage;

			en->nLKType = dlg.m_nLKType;

			ZeroMemory(wTemp, sizeof(wchar_t) * 32);
			_itow(dlg.m_nLatitudeCurIndex, wTemp, 10);
			en->strLatitude = wTemp;

			ZeroMemory(wTemp, sizeof(wchar_t) * 32);
			_itow(dlg.m_nShiftLKCurIndex, wTemp, 10);
			en->strShiftLookup = wTemp;

			en->strDRC = dlg.m_strDRC;
			en->strDRCStrength = dlg.m_strDRCStr;

			en->strWidth = dlg.m_strWidth;
			en->strHeight = dlg.m_strHeight;
			en->strFreqStart = dlg.m_strFreqStart;
			en->strFreqEnd = dlg.m_strFreqEnd;
			en->strGradient = dlg.m_strGradient;
			en->nBandPassReject = dlg.m_nBandPassReject;

			ZeroMemory(wTemp, sizeof(wchar_t) * 32);
			_itow(dlg.m_nContrastCurIndex, wTemp, 10);
			en->strContrast = wTemp;
			ZeroMemory(wTemp, sizeof(wchar_t) * 32);
			_itow(dlg.m_nGammaCurIndex, wTemp, 10);
			en->strGamma = wTemp;

			en->strCLAHE = dlg.m_strClahe;
			en->strCLAHEBox = dlg.m_strClaheBox;
			en->strSharpening = dlg.m_strSharpening;
			en->strSharpenStrength = dlg.m_strSharpenStrength;

			en->strRescale = dlg.m_strRescale;
			en->strMask = dlg.m_strMask;

			en->strMSE = dlg.m_strMSE;
			en->strMSEDepth = dlg.m_strMSEDepth;
			en->strBrightness = dlg.m_strBrightness;

			//en->bUseMedian = dlg.m_bUseMedian;
			//en->bUseAverage = dlg.m_bUseAverage;
			//en->bUseLookup = dlg.m_bUseLookup;
			//en->bUseDRC = dlg.m_bUseDRC;
			//en->bUseFFT = dlg.m_bUseFFT;
			//en->bUseContrast = dlg.m_bUseContrast;
			//en->bUseGamma = dlg.m_bUseGamma;
			//en->bUseClahe = dlg.m_bUseClahe;
			//en->bUseSharpening = dlg.m_bUseSharpening;
			//en->bUseGrid = dlg.m_bUseGrid;
			//en->bUseRescale = dlg.m_bUseRescale;
			//en->bUseMSE = dlg.m_bUseMSE;
			//en->bUseBrightness = dlg.m_bUseBrightness;

			en->bUse[CEnhanceDataSet::USE::AVE] = dlg.m_bUseAverage;
			en->bUse[CEnhanceDataSet::USE::LK] = dlg.m_bUseLookup;
			en->bUse[CEnhanceDataSet::USE::DRC] = dlg.m_bUseDRC;
			en->bUse[CEnhanceDataSet::USE::FFT] = dlg.m_bUseFFT;
			en->bUse[CEnhanceDataSet::USE::CONTRAST] = dlg.m_bUseContrast;
			en->bUse[CEnhanceDataSet::USE::GAMMA] = dlg.m_bUseGamma;
			en->bUse[CEnhanceDataSet::USE::CLAHE] = dlg.m_bUseClahe;
			en->bUse[CEnhanceDataSet::USE::SHARPENING] = dlg.m_bUseSharpening;
			en->bUse[CEnhanceDataSet::USE::RESCALE] = dlg.m_bUseRescale;
			en->bUse[CEnhanceDataSet::USE::MSE] = dlg.m_bUseMSE;
			en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = dlg.m_bUseBrightness;
			en->bUse[CEnhanceDataSet::USE::GRID] = dlg.m_bUseGrid;
			en->bUse[CEnhanceDataSet::USE::MASK] = dlg.m_bUseMaskAdd;

			en->bAutoFlip = dlg.m_bFlip;
			en->bAutoReverse = dlg.m_bReverse;
			en->bAutoRotate = dlg.m_bRotate;
			en->bAutoRotateC = dlg.m_bRotateC;
			en->nMarkingIndex = dlg.m_nAutoMarkingIndex;
			en->rtMarkingPos = dlg.m_rtMarkingPos;

			//en->nMarkingIndex = dlg.m_nMarkingIndex;
			en->nDetIndex = dlg.m_nDetIndex;
			en->nAutoMarkingPos = dlg.m_nAutoMarkingPos;
			en->nAutoPositioningIndex = dlg.m_nAutoPositioningIndex;

			en->strAutoCropSize = dlg.m_strAutoCropSize;
		//	pBox->m_pUserProfile->m_ID.m_vIEnhance[nSelectedIndex] = en;
			if (strAliasList.size() > 1)
			{
				CSelectIPOptionDlg dlgSelect;
				if (dlgSelect.DoModal() == IDOK)
				{
					int nOption = dlgSelect.m_Radio;

					for (int i = 1; i < strAliasList.size(); i++)
					{
						CString strAlias;
						strAlias = strAliasList[i];
						int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
						for (nSelectedIndex = 0; nSelectedIndex < nSize; nSelectedIndex++)
						{
							if (strAlias == pBox->m_pUserProfile->m_ID.m_vIEnhance[nSelectedIndex]->strAlias)
							{
								en = NULL;
								en = pBox->m_pUserProfile->m_ID.m_vIEnhance[nSelectedIndex];
								nSelected = nSelectedIndex;
								if (en != NULL)
								{
									switch (nOption)
									{
									case 0:
										//en->strAlias = dlg.m_strAlias;
										en->strGridAlias = dlg.m_strGridAlias;
										//en->strProc = dlg.m_strProc;
										en->strMedian = dlg.m_strMedian;
										en->strAverage = dlg.m_strAverage;

										en->nLKType = dlg.m_nLKType;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nLatitudeCurIndex, wTemp, 10);
										en->strLatitude = wTemp;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nShiftLKCurIndex, wTemp, 10);
										en->strShiftLookup = wTemp;

										en->strDRC = dlg.m_strDRC;
										en->strDRCStrength = dlg.m_strDRCStr;

										en->strWidth = dlg.m_strWidth;
										en->strHeight = dlg.m_strHeight;
										en->strFreqStart = dlg.m_strFreqStart;
										en->strFreqEnd = dlg.m_strFreqEnd;
										en->strGradient = dlg.m_strGradient;
										en->nBandPassReject = dlg.m_nBandPassReject;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nContrastCurIndex, wTemp, 10);
										en->strContrast = wTemp;
										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nGammaCurIndex, wTemp, 10);
										en->strGamma = wTemp;

										en->strCLAHE = dlg.m_strClahe;
										en->strCLAHEBox = dlg.m_strClaheBox;
										en->strSharpening = dlg.m_strSharpening;
										en->strSharpenStrength = dlg.m_strSharpenStrength;

										en->strRescale = dlg.m_strRescale;
										en->strMask = dlg.m_strMask;

										en->strMSE = dlg.m_strMSE;
										en->strMSEDepth = dlg.m_strMSEDepth;
										en->strBrightness = dlg.m_strBrightness;

										en->bUse[CEnhanceDataSet::USE::AVE] = dlg.m_bUseAverage;
										en->bUse[CEnhanceDataSet::USE::LK] = dlg.m_bUseLookup;
										en->bUse[CEnhanceDataSet::USE::DRC] = dlg.m_bUseDRC;
										en->bUse[CEnhanceDataSet::USE::FFT] = dlg.m_bUseFFT;
										en->bUse[CEnhanceDataSet::USE::CONTRAST] = dlg.m_bUseContrast;
										en->bUse[CEnhanceDataSet::USE::GAMMA] = dlg.m_bUseGamma;
										en->bUse[CEnhanceDataSet::USE::CLAHE] = dlg.m_bUseClahe;
										en->bUse[CEnhanceDataSet::USE::SHARPENING] = dlg.m_bUseSharpening;
										en->bUse[CEnhanceDataSet::USE::RESCALE] = dlg.m_bUseRescale;
										en->bUse[CEnhanceDataSet::USE::MSE] = dlg.m_bUseMSE;
										en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = dlg.m_bUseBrightness;
										en->bUse[CEnhanceDataSet::USE::GRID] = dlg.m_bUseGrid;
										en->bUse[CEnhanceDataSet::USE::MASK] = dlg.m_bUseMaskAdd;

										en->bAutoFlip = dlg.m_bFlip;
										en->bAutoReverse = dlg.m_bReverse;
										en->bAutoRotate = dlg.m_bRotate;
										en->bAutoRotateC = dlg.m_bRotateC;
										en->nMarkingIndex = dlg.m_nAutoMarkingIndex;
										en->rtMarkingPos = dlg.m_rtMarkingPos;

										//en->nMarkingIndex = dlg.m_nMarkingIndex;
										en->nDetIndex = dlg.m_nDetIndex;
										en->nAutoMarkingPos = dlg.m_nAutoMarkingPos;
										en->nAutoPositioningIndex = dlg.m_nAutoPositioningIndex;

										en->strAutoCropSize = dlg.m_strAutoCropSize;
										break;
									case 1:
										//en->strAlias = dlg.m_strAlias;
										en->strGridAlias = dlg.m_strGridAlias;
										//en->strProc = dlg.m_strProc;
										en->strMedian = dlg.m_strMedian;
										en->strAverage = dlg.m_strAverage;

										en->nLKType = dlg.m_nLKType;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nLatitudeCurIndex, wTemp, 10);
										en->strLatitude = wTemp;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nShiftLKCurIndex, wTemp, 10);
										en->strShiftLookup = wTemp;

										en->strDRC = dlg.m_strDRC;
										en->strDRCStrength = dlg.m_strDRCStr;

										en->strWidth = dlg.m_strWidth;
										en->strHeight = dlg.m_strHeight;
										en->strFreqStart = dlg.m_strFreqStart;
										en->strFreqEnd = dlg.m_strFreqEnd;
										en->strGradient = dlg.m_strGradient;
										en->nBandPassReject = dlg.m_nBandPassReject;

										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nContrastCurIndex, wTemp, 10);
										en->strContrast = wTemp;
										ZeroMemory(wTemp, sizeof(wchar_t) * 32);
										_itow(dlg.m_nGammaCurIndex, wTemp, 10);
										en->strGamma = wTemp;

										en->strCLAHE = dlg.m_strClahe;
										en->strCLAHEBox = dlg.m_strClaheBox;
										en->strSharpening = dlg.m_strSharpening;
										en->strSharpenStrength = dlg.m_strSharpenStrength;

										en->strRescale = dlg.m_strRescale;
										en->strMask = dlg.m_strMask;

										en->strMSE = dlg.m_strMSE;
										en->strMSEDepth = dlg.m_strMSEDepth;
										en->strBrightness = dlg.m_strBrightness;

										en->bUse[CEnhanceDataSet::USE::AVE] = dlg.m_bUseAverage;
										en->bUse[CEnhanceDataSet::USE::LK] = dlg.m_bUseLookup;
										en->bUse[CEnhanceDataSet::USE::DRC] = dlg.m_bUseDRC;
										en->bUse[CEnhanceDataSet::USE::FFT] = dlg.m_bUseFFT;
										en->bUse[CEnhanceDataSet::USE::CONTRAST] = dlg.m_bUseContrast;
										en->bUse[CEnhanceDataSet::USE::GAMMA] = dlg.m_bUseGamma;
										en->bUse[CEnhanceDataSet::USE::CLAHE] = dlg.m_bUseClahe;
										en->bUse[CEnhanceDataSet::USE::SHARPENING] = dlg.m_bUseSharpening;
										en->bUse[CEnhanceDataSet::USE::RESCALE] = dlg.m_bUseRescale;
										en->bUse[CEnhanceDataSet::USE::MSE] = dlg.m_bUseMSE;
										en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = dlg.m_bUseBrightness;
										en->bUse[CEnhanceDataSet::USE::GRID] = dlg.m_bUseGrid;
										en->bUse[CEnhanceDataSet::USE::MASK] = dlg.m_bUseMaskAdd;

										break;
									case 2:
										en->bAutoFlip = dlg.m_bFlip;
										en->bAutoReverse = dlg.m_bReverse;
										en->bAutoRotate = dlg.m_bRotate;
										en->bAutoRotateC = dlg.m_bRotateC;
										en->nMarkingIndex = dlg.m_nAutoMarkingIndex;
										en->rtMarkingPos = dlg.m_rtMarkingPos;
										en->nDetIndex = dlg.m_nDetIndex;
										en->nAutoMarkingPos = dlg.m_nAutoMarkingPos;
										en->nAutoPositioningIndex = dlg.m_nAutoPositioningIndex;

										en->strAutoCropSize = dlg.m_strAutoCropSize;
										break;
									case 3: // det
										en->nDetIndex = dlg.m_nDetIndex;
										break;
									case 4: // rot
										en->nAutoPositioningIndex = dlg.m_nAutoPositioningIndex;
										break;
									case 5: // marker
										en->nMarkingIndex = dlg.m_nAutoMarkingIndex;
										en->rtMarkingPos = dlg.m_rtMarkingPos;
										en->nAutoMarkingPos = dlg.m_nAutoMarkingPos;
										
										break;
									case 6: // cropbox
										en->strAutoCropSize = dlg.m_strAutoCropSize;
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
	sort(pBox->m_pUserProfile->m_ID.m_vIEnhance.begin(), pBox->m_pUserProfile->m_ID.m_vIEnhance.end(), CompareAscED);

	nItem = m_listEnhancement.GetItemCount();
	if (nSelected > -1 && nSelected < nItem)
		RefreshEnList(nSelected);
	else
		RefreshEnList();

	strAliasList.clear();
}


void CConfigImgProcessDlg::OnBtnGridFilterDel()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nIndex = m_cbGridFilterList.GetCurSel();
	CString strAlias;
	m_cbGridFilterList.GetLBText(nIndex, strAlias);

	if (strAlias.GetLength() > 0 && strAlias != L"Nothing Selected")
	{
		pBox->m_pGridFilter->DeleteFilter(strAlias);
		RefreshGFList();
	}		
	else
		AfxMessageBox(L"Nothing Selected");
}


void CConfigImgProcessDlg::OnBtnGridFilterAdd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CAddGridFilter dlg;
	if (dlg.DoModal() == IDOK)
	{
		CIGridFilter gf;
		gf.strAlias = dlg.m_strAlias;
		gf.strPosX = dlg.m_strPosX;
		gf.strPosY = dlg.m_strPosY;
		gf.strRadius = dlg.m_strRadius;
		pBox->m_pGridFilter->AddFilter(gf);
		RefreshGFList();
		int nLastAdded = pBox->m_pGridFilter->GetSize();
		m_cbGridFilterList.SetCurSel(nLastAdded);
	}
	else
	{
		AfxMessageBox(L"Canceled");
	}
}


void CConfigImgProcessDlg::OnBtnGridFilterEdit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	CString strAlias;
	int nIndex = m_cbGridFilterList.GetCurSel();
	if (nIndex < 0)
	{
		AfxMessageBox(L"Nothing selected");
		return;
	}
	m_cbGridFilterList.GetLBText(nIndex, strAlias);
	
	CIGridFilter gf_sel;
	gf_sel = pBox->m_pGridFilter->GetGridFilter(strAlias);
	if (gf_sel.IsEmpty() == FALSE)
	{
		CAddGridFilter dlg;
		dlg.m_strAlias = gf_sel.strAlias;
		dlg.m_strPosX = gf_sel.strPosX;
		dlg.m_strPosY = gf_sel.strPosY;
		dlg.m_strRadius = gf_sel.strRadius;
		if (dlg.DoModal() == IDOK)
		{
			CIGridFilter gf;
			gf.strAlias = dlg.m_strAlias;
			gf.strPosX = dlg.m_strPosX;
			gf.strPosY = dlg.m_strPosY;
			gf.strRadius = dlg.m_strRadius;
			RefreshGFList();
		}
		else
		{
			AfxMessageBox(L"Canceled");
		}
	}
	m_cbGridFilterList.SetCurSel(nIndex);
}
