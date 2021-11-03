// AddEnhancementDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AddEnhancementDlg.h"
#include "afxdialogex.h"
#include "ConfigImgProcessDlg.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UniFBManager.h"
#include "IGridFilter.h"
// CAddEnhancementDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddEnhancementDlg, CDialogEx)

CAddEnhancementDlg::CAddEnhancementDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADD_ENHANCEMENT, pParent)
{
	m_bInitialize = FALSE;
	m_strAlias = L"";
	m_strFreqStart = L"60";
	m_strGradient = L"2";
	m_strFreqEnd = L"3";
	m_strWidth = L"3072";
	m_strHeight = L"3072";
	m_strMedian = L"1";
	m_strAverage = L"1";
	m_strLatitude = L"50";
	m_strShiftLK = L"50";
	m_strDRC = L"10";
	m_strDRCStr = L"2";
	m_strContrast = L"50";
	m_strGamma = L"50";
	m_strClahe = L"5";
	m_strClaheBox = L"3";
	m_strSharpening = L"1";
	m_nBandPassReject = 0;
	m_nLKType = 0;
	m_strRescale = L"50";
	m_strMSE = L"3";
	m_strMSEDepth = L"2";
	m_strBrightness = L"50";
	m_strSharpenStrength = L"1";
	m_strMask = L"40";

	m_bFlip = FALSE, m_bReverse = FALSE, m_bRotate = FALSE, m_bRotateC = FALSE;
	m_nAutoMarkingIndex = 0;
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
	m_nLatitudeCurIndex=50, m_nShiftLKCurIndex=50 , m_nContrastCurIndex = 50, m_nGammaCurIndex = 50;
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
		m_fMultiscaleIndex[i] = 1.0 + (0.1* i);
	}
	m_nRescaleCurIndex = 50, m_nBrightnessCurIndex = 50, m_nMSECurIndex = 3;
	m_bUseMedian = FALSE;
	m_bUseAverage = FALSE;
	m_bUseLookup = FALSE;
	m_bUseDRC = FALSE;
	m_bUseFFT = FALSE;
	m_bUseContrast = FALSE;
	m_bUseGamma = FALSE;
	m_bUseClahe = FALSE;
	m_bUseSharpening = FALSE;
	m_bUseGrid = FALSE;
	m_bUseRescale = FALSE;
	m_bUseMSE = FALSE;
	m_bUseBrightness = FALSE;
	m_bUseMaskAdd = FALSE;

	m_nMarkingIndex = 0;
	m_rtMarkingPos.SetRect(100, 100, 200, 200);
	m_nDetIndex = 0;
	m_nAutoMarkingPos = 0;
	m_nAutoPositioningIndex = 0;
}

CAddEnhancementDlg::~CAddEnhancementDlg()
{
}

void CAddEnhancementDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_ALIAS, m_edAlias);
	DDX_Control(pDX, IDC_ED_DIAMETER, m_edFreqStart);
	DDX_Control(pDX, IDC_ED_GRADIENT, m_edGradient);
	DDX_Control(pDX, IDC_ED_STRENGTH, m_edFreqEnd);
	DDX_Control(pDX, IDC_ED_WIDTH, m_edWidth);
	DDX_Control(pDX, IDC_ED_HEIGHT, m_edHeight);
	DDX_Control(pDX, IDC_CK_BAND_PASS, m_ckBandPass);
	DDX_Control(pDX, IDC_CK_BAND_REJECT, m_ckBandReject);
	DDX_Control(pDX, IDC_ED_MEDIAN, m_edMedian);
	DDX_Control(pDX, IDC_ED_AVERAGE, m_edAverage);
	DDX_Control(pDX, IDC_ED_LATITUDE, m_edLatitude);
	DDX_Control(pDX, IDC_ED_SHIFT_LOOKUP, m_edShiftLK);
	DDX_Control(pDX, IDC_ED_DRC, m_edDRC);
	DDX_Control(pDX, IDC_ED_DRC_SET_STR, m_edDRCStr);
	DDX_Control(pDX, IDC_ED_CONTRAST, m_edContrast);
	DDX_Control(pDX, IDC_ED_GAMMA, m_edGamma);
	DDX_Control(pDX, IDC_ED_CLAHE, m_edClahe);
	DDX_Control(pDX, IDC_ED_SHARPENING, m_edSharpening);
	DDX_Control(pDX, IDC_SP_SET_MEDIAN, m_scMedian);
	DDX_Control(pDX, IDC_SP_SET_AVERAGE, m_scAverage);
	DDX_Control(pDX, IDC_SP_SET_LATITUDE, m_scLatitude);
	DDX_Control(pDX, IDC_SP_SET_SHIFT_LK, m_scShiftLK);
	DDX_Control(pDX, IDC_SP_SET_DRC, m_scDRC);
	DDX_Control(pDX, IDC_SP_SET_STR, m_scDRCStr);
	DDX_Control(pDX, IDC_SP_SET_CONTRAST, m_scContrast);
	DDX_Control(pDX, IDC_SP_SET_GAMMA, m_scGamma);
	DDX_Control(pDX, IDC_SP_SET_CLAHE, m_scClahe);
	DDX_Control(pDX, IDC_SP_SET_SHARPENING, m_scSharpening);
	DDX_Control(pDX, IDC_CB_PROC, m_cbProcedure);
	DDX_Control(pDX, IDC_CK_USE_MEDIAN, m_ckUseMedian);
	DDX_Control(pDX, IDC_CK_USE_AVE, m_ckUseAve);
	DDX_Control(pDX, IDC_CK_USE_LK, m_ckUseLK);
	DDX_Control(pDX, IDC_CK_USE_DRC, m_ckUseDRC);
	DDX_Control(pDX, IDC_CK_USE_FFT, m_ckUseFFT);
	DDX_Control(pDX, IDC_CK_USE_CONTRAST, m_ckUseContrast);
	DDX_Control(pDX, IDC_CK_USE_GAMMA, m_ckUseGamma);
	DDX_Control(pDX, IDC_CK_USE_CLAHE, m_ckUseClahe);
	DDX_Control(pDX, IDC_CK_USE_SHARPENING, m_ckUseSharpening);
	DDX_Control(pDX, IDC_CB_PROC_SEL, m_cbProcSel);
	DDX_Control(pDX, IDC_CB_LK_TYPE, m_cbLKType);
	DDX_Control(pDX, IDC_CB_GRID_ALIAS_ADD, m_cbGridAliasAdd);
	DDX_Control(pDX, IDC_ED_RESCALE, m_edRescale);
	DDX_Control(pDX, IDC_SP_SET_RESCALE, m_scRescale);
	DDX_Control(pDX, IDC_CK_USE_RESCALE_ADD, m_ckUseRescale);
	DDX_Control(pDX, IDC_CK_USE_MSE_ADD, m_ckUseMSE);
	DDX_Control(pDX, IDC_ED_BRIGHTNESS, m_edBrightness);
	DDX_Control(pDX, IDC_SP_SET_BRIGHTNESS, m_scBrightness);
	DDX_Control(pDX, IDC_CK_USE_BRIGHTNESS, m_ckUseBrightness);
	DDX_Control(pDX, IDC_ED_MSE, m_edMSE);
	DDX_Control(pDX, IDC_SP_SET_MSE, m_scMSE);
	DDX_Control(pDX, IDC_ED_MSE_SET_DEPTH, m_edMSEDepth);
	DDX_Control(pDX, IDC_SP_MSE_SET_DEPTH, m_scMSEDepth);
	DDX_Control(pDX, IDC_CK_USE_GRID_ADD, m_ckUseGridAdd);
	DDX_Control(pDX, IDC_ED_SHARPEN_STRENGTH_ADD, m_edSharpenStrengthAdd);
	DDX_Control(pDX, IDC_SP_SET_SHARPEN_STRENGTH_ADD, m_spSharpenStrengthAdd);
	DDX_Control(pDX, IDC_CK_USE_AUTO_FLIP, m_ckUseAutoFlip);
	DDX_Control(pDX, IDC_CK_USE_AUTO_REVERSE, m_ckUseAutoReverse);
	DDX_Control(pDX, IDC_CK_USE_AUTO_ROTATE, m_ckUseAutoRotate);
	DDX_Control(pDX, IDC_CK_USE_AUTO_ROTATEC, m_ckUseAutoRotateC);
	DDX_Control(pDX, IDC_CB_AUTO_MARKING, m_cbAutoMarking);
	DDX_Control(pDX, IDC_ED_AUTO_MARKING_LEFT, m_edAutoMarkingLeft);
	DDX_Control(pDX, IDC_ED_AUTO_MARKING_TOP, m_edAutoMarkingTop);
	DDX_Control(pDX, IDC_ED_AUTO_MARKING_RIGHT, m_edAutoMarkingRight);
	DDX_Control(pDX, IDC_ED_AUTO_MARKING_BOTTOM, m_edAutoMarkingBottom);
	DDX_Control(pDX, IDC_ED_CLAHE_SET_BOX, m_edClaheSetBox);
	DDX_Control(pDX, IDC_SP_SET_CLAHE_BOX, m_spinClaheSetBox);
	DDX_Control(pDX, IDC_CB_DETECTOR_IP, m_cbDetectorIP);
	DDX_Control(pDX, IDC_CB_AUTO_MARKING_POS, m_cbAutoMarkingPos);
	DDX_Control(pDX, IDC_CB_AUTO_POSITIONING, m_cbAutoPositioningIndex);
	DDX_Control(pDX, IDC_ED_MASK, m_edMask);
	DDX_Control(pDX, IDC_SP_SET_MASK, m_spSetMask);
	DDX_Control(pDX, IDC_CK_USE_MASK_ADD, m_ckUseMaskAdd);
	DDX_Control(pDX, IDC_CB_AUTO_CROP_SIZE, m_cbAutoCropSize);
}


BEGIN_MESSAGE_MAP(CAddEnhancementDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CAddEnhancementDlg::OnOk)
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_CK_BAND_PASS, &CAddEnhancementDlg::OnCkBandPass)
	ON_BN_CLICKED(IDC_CK_BAND_REJECT, &CAddEnhancementDlg::OnCkBandReject)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_AVERAGE, &CAddEnhancementDlg::OnSpSetAverage)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_CLAHE, &CAddEnhancementDlg::OnSpSetClahe)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_CONTRAST, &CAddEnhancementDlg::OnSpSetContrast)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_DRC, &CAddEnhancementDlg::OnSpSetDrc)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_FREQ_END, &CAddEnhancementDlg::OnSpSetFreqEnd)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_FREQ_START, &CAddEnhancementDlg::OnSpSetFreqStart)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_GAMMA, &CAddEnhancementDlg::OnSpSetGamma)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_GRADIENT, &CAddEnhancementDlg::OnSpSetGradient)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_HEIGHT, &CAddEnhancementDlg::OnSpSetHeight)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_LATITUDE, &CAddEnhancementDlg::OnSpSetLatitude)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_MEDIAN, &CAddEnhancementDlg::OnSpSetMedian)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_SHARPENING, &CAddEnhancementDlg::OnSpSetSharpening)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_SHIFT_LK, &CAddEnhancementDlg::OnSpSetShiftLk)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_STR, &CAddEnhancementDlg::OnSpSetStr)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_WIDTH, &CAddEnhancementDlg::OnSpSetWidth)
	ON_WM_CTLCOLOR()
	ON_EN_CHANGE(IDC_ED_FREQ_START, &CAddEnhancementDlg::OnChangeEdFreqStart)
	ON_EN_CHANGE(IDC_ED_FREQ_END, &CAddEnhancementDlg::OnChangeEdFreqEnd)
	ON_EN_CHANGE(IDC_ED_WIDTH, &CAddEnhancementDlg::OnChangeEdWidth)
	ON_EN_CHANGE(IDC_ED_HEIGHT, &CAddEnhancementDlg::OnChangeEdHeight)
	ON_BN_CLICKED(IDC_BTN_ADD_PROC, &CAddEnhancementDlg::OnBtnAddProc)
	ON_BN_CLICKED(IDC_BTN_DEL_PROC, &CAddEnhancementDlg::OnBtnDelProc)
	ON_BN_CLICKED(IDC_CK_USE_LK, &CAddEnhancementDlg::OnBnClickedCkUseLk)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_MSE, &CAddEnhancementDlg::OnSpSetMse)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_MSE_SET_DEPTH, &CAddEnhancementDlg::OnDeltaposSpMseSetDepth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_RESCALE, &CAddEnhancementDlg::OnSpSetRescale)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_BRIGHTNESS, &CAddEnhancementDlg::OnSpSetBrightness)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_SHARPEN_STRENGTH_ADD, &CAddEnhancementDlg::OnSpSetSharpenStrengthAdd)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_CLAHE_BOX, &CAddEnhancementDlg::OnSpSetClaheBox)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SP_SET_MASK, &CAddEnhancementDlg::OnSpSetMask)
	ON_CBN_SELCHANGE(IDC_CB_AUTO_CROP_SIZE, &CAddEnhancementDlg::OnCbnSelchangeCbAutoCropSize)
	ON_CBN_SELCHANGE(IDC_CB_DETECTOR_IP, &CAddEnhancementDlg::OnSelchangeCbDetectorIp)
END_MESSAGE_MAP()


// CAddEnhancementDlg 메시지 처리기입니다.


void CAddEnhancementDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_edAlias.GetWindowTextW(m_strAlias);

	m_edFreqStart.GetWindowTextW(m_strFreqStart);
	m_edGradient.GetWindowTextW(m_strGradient);
	m_edFreqEnd.GetWindowTextW(m_strFreqEnd);
	m_edWidth.GetWindowTextW(m_strWidth);
	m_edHeight.GetWindowTextW(m_strHeight);


	m_edMedian.GetWindowTextW(m_strMedian);
	m_edAverage.GetWindowTextW(m_strAverage);
	//m_edLatitude.SetWindowTextW(m_strLatitude);
	//m_edShiftLK.SetWindowTextW(m_strShiftLK);
	m_strLatitude.Format(L"%d", m_nLatitudeCurIndex);
	m_strShiftLK.Format(L"%d", m_nShiftLKCurIndex);
	m_edDRC.GetWindowTextW(m_strDRC);
	m_edDRCStr.GetWindowTextW(m_strDRCStr);
	/*m_edContrast.SetWindowTextW(m_strContrast);
	m_edGamma.SetWindowTextW(m_strGamma);*/
	m_strContrast.Format(L"%d", m_nContrastCurIndex);
	m_strGamma.Format(L"%d", m_nGammaCurIndex);
	m_edClahe.GetWindowTextW(m_strClahe);
	m_edClaheSetBox.GetWindowTextW(m_strClaheBox);
	m_edSharpening.GetWindowTextW(m_strSharpening);

	m_strRescale.Format(L"%d", m_nRescaleCurIndex);
	m_strBrightness.Format(L"%d", m_nBrightnessCurIndex);
	m_strMSE.Format(L"%d", m_nMSECurIndex);
	m_edMSEDepth.GetWindowTextW(m_strMSEDepth);
	m_edMask.GetWindowTextW(m_strMask);

	int nSize = m_cbProcSel.GetCount();
	m_strProc.Empty();
	for (int i = 0; i < nSize; i++)
	{
		CString strTemp;
		m_cbProcSel.GetLBText(i, strTemp);
		m_strProc += (strTemp + L"|");
	}
	//int nIndex = m_cbProcedure.GetCurSel();
	//m_cbProcedure.GetLBText(nIndex, m_strProc);

	m_ckUseMedian.GetCheck() == BST_CHECKED ? m_bUseMedian = TRUE : m_bUseMedian = FALSE;
	m_ckUseAve.GetCheck() == BST_CHECKED ? m_bUseAverage = TRUE : m_bUseAverage = FALSE;
	m_ckUseLK.GetCheck() == BST_CHECKED ? m_bUseLookup = TRUE : m_bUseLookup = FALSE;
	m_ckUseDRC.GetCheck() == BST_CHECKED ? m_bUseDRC = TRUE : m_bUseDRC = FALSE;
	m_ckUseFFT.GetCheck() == BST_CHECKED ? m_bUseFFT = TRUE : m_bUseFFT = FALSE;
	m_ckUseContrast.GetCheck() == BST_CHECKED ? m_bUseContrast = TRUE : m_bUseContrast = FALSE;
	m_ckUseGamma.GetCheck() == BST_CHECKED ? m_bUseGamma = TRUE : m_bUseGamma = FALSE;
	m_ckUseClahe.GetCheck() == BST_CHECKED ? m_bUseClahe = TRUE : m_bUseClahe = FALSE;
	m_ckUseSharpening.GetCheck() == BST_CHECKED ? m_bUseSharpening = TRUE : m_bUseSharpening = FALSE;
	
	m_ckUseRescale.GetCheck() == BST_CHECKED ? m_bUseRescale = TRUE : m_bUseRescale = FALSE;
	m_ckUseMSE.GetCheck() == BST_CHECKED ? m_bUseMSE = TRUE : m_bUseMSE = FALSE;
	m_ckUseBrightness.GetCheck() == BST_CHECKED ? m_bUseBrightness = TRUE : m_bUseBrightness = FALSE;
	m_ckUseGridAdd.GetCheck() == BST_CHECKED ? m_bUseGrid = TRUE : m_bUseGrid = FALSE;
	m_ckUseMaskAdd.GetCheck() == BST_CHECKED ? m_bUseMaskAdd = TRUE : m_bUseMaskAdd = FALSE;
	
	m_nLKType = m_cbLKType.GetCurSel();
	
	CString strAlias;
	int nIndex = m_cbGridAliasAdd.GetCurSel();
	if (nIndex > 0)
	{
		m_cbGridAliasAdd.GetLBText(nIndex, strAlias);
		m_strGridAlias = strAlias;
	}
	else
	{
		m_strGridAlias = L"";
	}

	m_ckUseAutoFlip.GetCheck() == BST_CHECKED ? m_bFlip = TRUE : m_bFlip = FALSE;
	m_ckUseAutoReverse.GetCheck() == BST_CHECKED ? m_bReverse = TRUE : m_bReverse = FALSE;
	m_ckUseAutoRotate.GetCheck() == BST_CHECKED ? m_bRotate = TRUE : m_bRotate = FALSE;
	m_ckUseAutoRotateC.GetCheck() == BST_CHECKED ? m_bRotateC = TRUE : m_bRotateC = FALSE;
	
	m_nAutoMarkingIndex = m_cbAutoMarking.GetCurSel();

	CString strLeft, strTop, strRight, strBottom;
	m_edAutoMarkingLeft.GetWindowTextW(strLeft);
	m_edAutoMarkingTop.GetWindowTextW(strTop);
	m_edAutoMarkingRight.GetWindowTextW(strRight);
	m_edAutoMarkingBottom.GetWindowTextW(strBottom);
	m_edAutoMarkingLeft.ShowWindow(SW_HIDE);
	m_edAutoMarkingTop.ShowWindow(SW_HIDE);
	m_edAutoMarkingRight.ShowWindow(SW_HIDE);
	m_edAutoMarkingBottom.ShowWindow(SW_HIDE);

	m_rtMarkingPos.SetRect(_tstoi(strLeft), _tstoi(strTop), _tstoi(strRight), _tstoi(strBottom));

	m_nDetIndex = m_cbDetectorIP.GetCurSel();

	m_nAutoMarkingPos = m_cbAutoMarkingPos.GetCurSel();

	m_nAutoPositioningIndex = m_cbAutoPositioningIndex.GetCurSel();
	
	CString strTemp;
	int nSel = m_cbAutoCropSize.GetCurSel();
	if (nSel > 0)
	{
		m_cbAutoCropSize.GetLBText(nSel, strTemp);
		m_strAutoCropSize = strTemp;
	}
	else
		m_strAutoCropSize = L"";

	CDialogEx::OnOK();
}


void CAddEnhancementDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, 1, DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	dc.SetBkColor(DEFAULT_BK_COL_LIGHT);

	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


BOOL CAddEnhancementDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strTemp;

	m_edAlias.SetWindowTextW(m_strAlias);
	m_edWidth.SetWindowTextW(m_strWidth);
	m_edHeight.SetWindowTextW(m_strHeight);
	m_edFreqStart.SetWindowTextW(m_strFreqStart);
	m_edGradient.SetWindowTextW(m_strGradient);
	m_edFreqEnd.SetWindowTextW(m_strFreqEnd);
	m_edMedian.SetWindowTextW(m_strMedian);
	m_edAverage.SetWindowTextW(m_strAverage);


	m_edBrightness.SetWindowTextW(m_strBrightness);
	m_edMSE.SetWindowTextW(m_strMSE);
	m_edMSEDepth.SetWindowTextW(m_strMSEDepth);

	m_nLatitudeCurIndex = _tstoi(m_strLatitude);
	strTemp.Format(L"%d", (m_nLatitudeCurIndex>-1 && m_nLatitudeCurIndex<101)?m_nLatitudeIndex[m_nLatitudeCurIndex]: m_nLatitudeIndex[50]);
	m_edLatitude.SetWindowTextW(strTemp);

	m_nShiftLKCurIndex = _tstoi(m_strShiftLK);
	strTemp.Format(L"%d", (m_nShiftLKCurIndex>-1 && m_nShiftLKCurIndex < 101)? m_nShiftLKIndex[m_nShiftLKCurIndex]: m_nShiftLKIndex[50]);
	m_edShiftLK.SetWindowTextW(strTemp);
	
	m_edDRC.SetWindowTextW(m_strDRC);
	m_edDRCStr.SetWindowTextW(m_strDRCStr);
	
	m_nContrastCurIndex = _tstoi(m_strContrast);
	strTemp.Format(L"%.02f", (m_nContrastCurIndex>-1 && m_nContrastCurIndex < 101) ? m_fContrastIndex[m_nContrastCurIndex] : m_fContrastIndex[50]);
	m_edContrast.SetWindowTextW(strTemp);
	
	m_nGammaCurIndex = _tstoi(m_strGamma);
	strTemp.Format(L"%.02f", (m_nGammaCurIndex>-1 && m_nGammaCurIndex < 101) ? m_fGammaIndex[m_nGammaCurIndex] : m_fGammaIndex[50]);
	m_edGamma.SetWindowTextW(strTemp);
	
	m_nRescaleCurIndex = _tstoi(m_strRescale);
	strTemp.Format(L"%.02f", (m_nRescaleCurIndex>-1 && m_nRescaleCurIndex < 101) ? m_fRescaleIndex[m_nRescaleCurIndex] : m_fRescaleIndex[50]);
	m_edRescale.SetWindowTextW(strTemp);

	m_nMSECurIndex = _tstoi(m_strMSE);
	strTemp.Format(L"%.02f", (m_nMSECurIndex>-1 && m_nMSECurIndex < 101) ? m_fMultiscaleIndex[m_nMSECurIndex] : m_fMultiscaleIndex[50]);
	m_edMSE.SetWindowTextW(strTemp);
	m_edMSEDepth.SetWindowTextW(m_strMSEDepth);

	m_nBrightnessCurIndex = _tstoi(m_strBrightness);
	strTemp.Format(L"%d", (m_nBrightnessCurIndex>-1 && m_nBrightnessCurIndex < 101) ? m_nBrightnessIndex[m_nBrightnessCurIndex] : m_nBrightnessIndex[50]);
	m_edBrightness.SetWindowTextW(strTemp);

	m_edClahe.SetWindowTextW(m_strClahe);
	m_edClaheSetBox.SetWindowTextW(m_strClaheBox);
	m_edSharpening.SetWindowTextW(m_strSharpening);
	m_edSharpenStrengthAdd.SetWindowTextW(m_strSharpenStrength);
	m_edMask.SetWindowTextW(m_strMask);

	CUniFBManager* pFBM = CUniFBManager::GetInstance();
	vector<CString> vProc;
	if (pFBM->GetProcList(vProc) == TRUE)
	{
		int nSize = vProc.size(), nIndex = 0;
		for (int i = 0; i < nSize; i++)
		{
			m_cbProcedure.AddString(vProc[i]);
		}
		for (int i = 0; i < nSize; i++)
		{
			m_cbProcedure.GetLBText(i, strTemp);
			if (m_strProc == strTemp)
			{
				nIndex = i;
				break;
			}
		}
		m_cbProcedure.SetCurSel(nIndex);
	}
	CStringArray arrTemp;
	SplitProcList(m_strProc, arrTemp);
	int nSize = arrTemp.GetSize();
	for (int i = 0; i < nSize; i++)
	{
		m_cbProcSel.AddString(arrTemp[i]);
	}
	m_cbProcSel.SetCurSel(0);

	m_bUseMedian? m_ckUseMedian.SetCheck(BST_CHECKED) : m_ckUseMedian.SetCheck(BST_UNCHECKED);
	m_bUseAverage ? m_ckUseAve.SetCheck(BST_CHECKED) : m_ckUseAve.SetCheck(BST_UNCHECKED);
	m_bUseLookup ? m_ckUseLK.SetCheck(BST_CHECKED) : m_ckUseLK.SetCheck(BST_UNCHECKED);
	m_bUseDRC ? m_ckUseDRC.SetCheck(BST_CHECKED) : m_ckUseDRC.SetCheck(BST_UNCHECKED);
	m_bUseFFT ? m_ckUseFFT.SetCheck(BST_CHECKED) : m_ckUseFFT.SetCheck(BST_UNCHECKED);
	m_bUseContrast ? m_ckUseContrast.SetCheck(BST_CHECKED) : m_ckUseContrast.SetCheck(BST_UNCHECKED);
	m_bUseGamma ? m_ckUseGamma.SetCheck(BST_CHECKED) : m_ckUseGamma.SetCheck(BST_UNCHECKED);
	m_bUseClahe ? m_ckUseClahe.SetCheck(BST_CHECKED) : m_ckUseClahe.SetCheck(BST_UNCHECKED);
	m_bUseSharpening ? m_ckUseSharpening.SetCheck(BST_CHECKED) : m_ckUseSharpening.SetCheck(BST_UNCHECKED);
	m_bUseGrid ? m_ckUseGridAdd.SetCheck(BST_CHECKED) : m_ckUseGridAdd.SetCheck(BST_UNCHECKED);
	m_bUseRescale ? m_ckUseRescale.SetCheck(BST_CHECKED) : m_ckUseRescale.SetCheck(BST_UNCHECKED);
	m_bUseMSE ? m_ckUseMSE.SetCheck(BST_CHECKED) : m_ckUseMSE.SetCheck(BST_UNCHECKED);
	m_bUseBrightness ? m_ckUseBrightness.SetCheck(BST_CHECKED) : m_ckUseBrightness.SetCheck(BST_UNCHECKED);
	m_bUseMaskAdd ? m_ckUseMaskAdd.SetCheck(BST_CHECKED) : m_ckUseMaskAdd.SetCheck(BST_UNCHECKED);

	m_bInitialize = TRUE;

	m_cbLKType.AddString(L"Linear");
	m_cbLKType.AddString(L"Sigmoid");
	m_cbLKType.SetCurSel(m_nLKType);

	m_cbGridAliasAdd.AddString(L"Nothing selected");
	nSize = pBox->m_pGridFilter->GetSize();
	for (int i = 0; i < nSize; i++)
	{
		CIGridFilter gf = pBox->m_pGridFilter->GetGridFilter(i);
		m_cbGridAliasAdd.AddString(gf.strAlias);
	}
	if (m_strGridAlias.GetLength() > 0)
	{
		int nIndex = pBox->m_pGridFilter->GetGridFilterIndex(m_strGridAlias);
		m_cbGridAliasAdd.SetCurSel(nIndex + 1);
	}
	else
		m_cbGridAliasAdd.SetCurSel(0);
	
	m_bFlip ? m_ckUseAutoFlip.SetCheck(BST_CHECKED) : m_ckUseAutoFlip.SetCheck(BST_UNCHECKED);
	m_bReverse ? m_ckUseAutoReverse.SetCheck(BST_CHECKED) : m_ckUseAutoReverse.SetCheck(BST_UNCHECKED);
	m_bRotate ? m_ckUseAutoRotate.SetCheck(BST_CHECKED) : m_ckUseAutoRotate.SetCheck(BST_UNCHECKED);
	m_bRotateC ? m_ckUseAutoRotateC.SetCheck(BST_CHECKED) : m_ckUseAutoRotateC.SetCheck(BST_UNCHECKED);

	CString strMarkingPos;
//	m_cbAutoMarking.SetCurSel(m_nMarkingIndex);
	//strMarkingPos.Format(L"%d",m_rtMarkingPos.left);
	//m_edAutoMarkingLeft.SetWindowTextW(strMarkingPos);
	//strMarkingPos.Format(L"%d", m_rtMarkingPos.top);
	//m_edAutoMarkingTop.SetWindowTextW(strMarkingPos);
	//strMarkingPos.Format(L"%d", m_rtMarkingPos.right);
	//m_edAutoMarkingRight.SetWindowTextW(strMarkingPos);
	//strMarkingPos.Format(L"%d", m_rtMarkingPos.bottom);
	//m_edAutoMarkingBottom.SetWindowTextW(strMarkingPos);

	nSize = pBox->m_pUserProfile->m_arrMarking.GetSize();
	m_cbAutoMarking.AddString(L"No auto marking");
	for (int i = 0; i < nSize; i++)
	{
		CString strMarking;
		strMarking = pBox->m_pUserProfile->m_arrMarking[i];
		m_cbAutoMarking.AddString(strMarking);
	}
	m_cbAutoMarking.SetCurSel(m_nAutoMarkingIndex);

	m_cbAutoMarkingPos.AddString(L"Left/Top");
	m_cbAutoMarkingPos.AddString(L"Right/Top");
	m_cbAutoMarkingPos.AddString(L"Left/Bottom");
	m_cbAutoMarkingPos.AddString(L"Right/Bottom");
	m_cbAutoMarkingPos.SetCurSel(m_nAutoMarkingPos);

	m_cbAutoPositioningIndex.AddString(L"Nothing to use");
	m_cbAutoPositioningIndex.AddString(L"90");
	m_cbAutoPositioningIndex.AddString(L"180");
	m_cbAutoPositioningIndex.AddString(L"270");
	m_cbAutoPositioningIndex.AddString(L"Reverse 270");
	m_cbAutoPositioningIndex.AddString(L"Reverse 180");
	m_cbAutoPositioningIndex.AddString(L"Reverse 90");
	m_cbAutoPositioningIndex.SetCurSel(m_nAutoPositioningIndex);

	m_edAutoMarkingLeft.ShowWindow(SW_HIDE);
	m_edAutoMarkingTop.ShowWindow(SW_HIDE);
	m_edAutoMarkingRight.ShowWindow(SW_HIDE);
	m_edAutoMarkingBottom.ShowWindow(SW_HIDE);

	int nDetNum = pBox->GetDetectorNum();
	for (int i = 0; i < nDetNum; i++)
	{
		CDetector* pDec = pBox->GetDetectorInstance(i);
		m_cbDetectorIP.AddString(pDec->m_strAlias);
	}
	m_cbDetectorIP.SetCurSel(m_nDetIndex);	

	CStringArray arrCropSize;
	SplitCropSize(arrCropSize);
	m_cbAutoCropSize.AddString(L"No Auto Crop");
	for (int i = 0; i < arrCropSize.GetSize(); i++)
	{
		CString strTemp;
		strTemp = arrCropSize.GetAt(i);
		m_cbAutoCropSize.AddString(strTemp);
	}
	if (m_strAutoCropSize.GetLength() > 0)
	{
		int nSize = m_cbAutoCropSize.GetCount();
		for (int i = 0; i < nSize; i++)
		{
			CString strTemp;m_cbAutoCropSize.GetLBText(i, strTemp);
			if (strTemp == m_strAutoCropSize)
			{
				m_cbAutoCropSize.SetCurSel(i);
				break;
			}
		}
	}
	else
		m_cbAutoCropSize.SetCurSel(0);
	
	
	
	m_edMedian.ShowWindow(SW_HIDE);
	m_scMedian.ShowWindow(SW_HIDE);
	m_ckUseMedian.ShowWindow(SW_HIDE);
	m_ckBandPass.ShowWindow(SW_HIDE);
	m_ckBandReject.ShowWindow(SW_HIDE);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
//m_strAlias;
//m_strFreqStart;
//m_strGradient;
//m_strFreqEnd;
//m_strWidth;
//m_strHeight;
//m_strMedian;
//m_strAverage;
//m_strLatitude;
//m_strShiftLK;
//m_strDRC;
//m_strDRCStr;
//m_strContrast;
//m_strGamma;
//m_strClahe;
//m_strSharpening;

void CAddEnhancementDlg::OnCkBandPass()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_ckBandPass.GetCheck() == BST_CHECKED)
	{
		m_nBandPassReject = 1;
	}
	else
	{
		m_nBandPassReject = 0;
	}
	m_ckBandReject.SetCheck(BST_UNCHECKED);
}


void CAddEnhancementDlg::OnCkBandReject()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_ckBandReject.GetCheck() == BST_CHECKED)
	{
		m_nBandPassReject = 2;
	}
	else
	{
		m_nBandPassReject = 0;
	}
	m_ckBandPass.SetCheck(BST_UNCHECKED);
}


void CAddEnhancementDlg::OnSpSetAverage(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nAve = _tstoi(m_strAverage);
	if (pNMUpDown->iDelta < 0)
	{
		if (nAve < 24)
		{
			nAve++;
		}
	}
	else
	{
		if (nAve > 1)
		{
			nAve--;
		}
	}
	_itow(nAve, m_strAverage.GetBuffer(0), 10);
	m_edAverage.SetWindowTextW(m_strAverage);
	
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetClahe(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strClahe);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 5)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strClahe.GetBuffer(0), 10);
	m_edClahe.SetWindowTextW(m_strClahe);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetContrast(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nContrastCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nContrastCurIndex = nTemp;
	m_strContrast.Format(L"%.02f", m_fContrastIndex[m_nContrastCurIndex]);
	m_edContrast.SetWindowTextW(m_strContrast);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetDrc(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strDRC);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 32)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 3)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strDRC.GetBuffer(0), 10);
	m_edDRC.SetWindowTextW(m_strDRC);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetFreqEnd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strFreqEnd), nFreqStart = _tstoi(m_strFreqStart);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 20) // Increase
		{
			nTemp++;
		}
	}
	else // Decrease
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strFreqEnd.GetBuffer(0), 10);
	m_edFreqEnd.SetWindowTextW(m_strFreqEnd);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetFreqStart(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strFreqStart), nFreqEnd = _tstoi(m_strFreqEnd);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 190) // Increase
		{
			nTemp++;
		}
	}
	else // Decrease
	{
		if (nTemp > 0)
		{
			if (nTemp > nFreqEnd + 2)
				nTemp--;
		}
	}
	_itow(nTemp, m_strFreqStart.GetBuffer(0), 10);
	m_edFreqStart.SetWindowTextW(m_strFreqStart);

	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetGamma(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nGammaCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nGammaCurIndex = nTemp;
	m_strGamma.Format(L"%.02f", m_fGammaIndex[m_nGammaCurIndex]);
	m_edGamma.SetWindowTextW(m_strGamma);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetGradient(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strGradient);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 8)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strGradient.GetBuffer(0), 10);
	m_edGradient.SetWindowTextW(m_strGradient);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetHeight(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strHeight);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 5000)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strHeight.GetBuffer(0), 10);
	m_edHeight.SetWindowTextW(m_strHeight);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetLatitude(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nLatitudeCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nLatitudeCurIndex = nTemp;
	m_strLatitude.Format(L"%d", m_nLatitudeIndex[m_nLatitudeCurIndex]);
	m_edLatitude.SetWindowTextW(m_strLatitude);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetMedian(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strMedian);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 2)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strMedian.GetBuffer(0), 10);
	m_edMedian.SetWindowTextW(m_strMedian);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetSharpening(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strSharpening);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 4)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strSharpening.GetBuffer(0), 10);
	m_edSharpening.SetWindowTextW(m_strSharpening);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetShiftLk(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nShiftLKCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nShiftLKCurIndex = nTemp;
	m_strShiftLK.Format(L"%d", m_nShiftLKIndex[m_nShiftLKCurIndex]);
	m_edShiftLK.SetWindowTextW(m_strShiftLK);

	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetStr(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strDRCStr);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 8)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strDRCStr.GetBuffer(0), 10);
	m_edDRCStr.SetWindowTextW(m_strDRCStr);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetWidth(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strWidth);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 5000)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strWidth.GetBuffer(0), 10);
	m_edWidth.SetWindowTextW(m_strWidth);
	*pResult = 0;
}


HBRUSH CAddEnhancementDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
	case CTLCOLOR_EDIT:
	case CTLCOLOR_BTN:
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


void CAddEnhancementDlg::OnChangeEdFreqStart()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strTemp;
	if (m_bInitialize == TRUE)
	{
		m_edFreqStart.GetWindowTextW(strTemp);
		int nTemp = _tstoi(strTemp);
		if (nTemp < 1)
			m_edFreqStart.SetWindowTextW(L"1");
		else if (nTemp > 190)
			m_edFreqStart.SetWindowTextW(L"190");
		m_strFreqStart.Format(L"%d", nTemp);
	}
}


void CAddEnhancementDlg::OnChangeEdFreqEnd()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strTemp;
	if (m_bInitialize == TRUE)
	{
		m_edFreqEnd.GetWindowTextW(strTemp);
		int nTemp = _tstoi(strTemp);
		if (nTemp < 1)
			m_edFreqEnd.SetWindowTextW(L"1");
		else if (nTemp > 200)
			m_edFreqEnd.SetWindowTextW(L"200");

		m_strFreqEnd.Format(L"%d", nTemp);
	}
}


void CAddEnhancementDlg::OnChangeEdWidth()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strTemp;
	if (m_bInitialize == TRUE)
	{
		m_edWidth.GetWindowTextW(strTemp);
		int nTemp = _tstoi(strTemp);
		if (nTemp < 0)
			m_edWidth.SetWindowTextW(L"0");
		else if (nTemp > 5000)
			m_edWidth.SetWindowTextW(L"5000");
	}
}


void CAddEnhancementDlg::OnChangeEdHeight()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strTemp;
	if (m_bInitialize == TRUE)
	{
		m_edHeight.GetWindowTextW(strTemp);
		int nTemp = _tstoi(strTemp);
		if (nTemp < 0)
			m_edHeight.SetWindowTextW(L"0");
		else if (nTemp > 5000)
			m_edHeight.SetWindowTextW(L"5000");
	}
}


void CAddEnhancementDlg::OnBtnAddProc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nIndex = m_cbProcedure.GetCurSel();
	CString strProcSel, strTemp;
	m_cbProcedure.GetLBText(nIndex, strTemp);
	strProcSel.Format(L"%s|", strTemp);
	m_strProc += strProcSel;;
	m_cbProcSel.AddString(strTemp);
	int nCount = m_cbProcSel.GetCount();
	if(nCount > 0)
		m_cbProcSel.SetCurSel(nCount -1);
	else
		m_cbProcSel.SetCurSel(0);
}


void CAddEnhancementDlg::OnBtnDelProc()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다
	int nIndex = m_cbProcSel.GetCurSel();
	
	CString strDel,strTemp;
	CStringArray arrTemp;

	// Delete from list
	m_cbProcSel.GetLBText(nIndex, strDel);
	m_cbProcSel.DeleteString(nIndex);

	// Delete from procedures
	SplitProcList(m_strProc, arrTemp);
	int nSize = arrTemp.GetSize();
	for (int i = 0; i < nSize; i++)
	{
		strTemp = arrTemp[i];
		if (strTemp == strDel)
		{
			arrTemp.RemoveAt(i);
			break;
		}
	}

	int nCount = m_cbProcSel.GetCount();
	if (nCount > 0)
	{
		m_cbProcSel.SetCurSel(nCount - 1);
	}
	else
		m_cbProcSel.SetCurSel(0);
}

void CAddEnhancementDlg::SplitProcList(CString strProcList, CStringArray& arrTemp)
{
	if (strProcList.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		strPos = strProcList;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
		if (arrTemp.GetSize() == 0 && strProcList.GetLength() > 0)
		{
			arrTemp.Add(strProcList);
		}
	}
}

void CAddEnhancementDlg::OnBnClickedCkUseLk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CAddEnhancementDlg::OnSpSetMse(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다
	int nTemp = m_nMSECurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 50)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nMSECurIndex = nTemp;
	m_strMSE.Format(L"%.02f", m_fMultiscaleIndex[m_nMSECurIndex]);
	m_edMSE.SetWindowTextW(m_strMSE);
	*pResult = 0;
}


void CAddEnhancementDlg::OnDeltaposSpMseSetDepth(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strMSEDepth);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 11)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	_itow(nTemp, m_strMSEDepth.GetBuffer(0), 10);
	m_edMSEDepth.SetWindowTextW(m_strMSEDepth);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetRescale(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nRescaleCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nRescaleCurIndex = nTemp;
	m_strRescale.Format(L"%.02f", m_fRescaleIndex[m_nRescaleCurIndex]);
	m_edRescale.SetWindowTextW(m_strRescale);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetBrightness(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nBrightnessCurIndex;
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 100)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 0)
		{
			nTemp--;
		}
	}
	m_nBrightnessCurIndex = nTemp;
	m_strBrightness.Format(L"%d", m_nBrightnessIndex[m_nBrightnessCurIndex]);
	m_edBrightness.SetWindowTextW(m_strBrightness);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetSharpenStrengthAdd(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strSharpenStrength);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 10)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	m_strSharpenStrength.Format(L"%d", nTemp);
	m_edSharpenStrengthAdd.SetWindowTextW(m_strSharpenStrength);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetClaheBox(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = _tstoi(m_strClaheBox);
	if (pNMUpDown->iDelta < 0)
	{
		if (nTemp < 10)
		{
			nTemp++;
		}
	}
	else
	{
		if (nTemp > 1)
		{
			nTemp--;
		}
	}
	m_strClaheBox.Format(L"%d", nTemp);
	m_edSharpenStrengthAdd.SetWindowTextW(m_strClaheBox);
	*pResult = 0;
}


void CAddEnhancementDlg::OnSpSetMask(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	int nMask = _tstoi(m_strMask);
	if (pNMUpDown->iDelta < 0)
	{
		if (nMask < 50)
		{
			nMask++;
		}
	}
	else
	{
		if (nMask > 20)
		{
			nMask--;
		}
	}
	_itow(nMask, m_strMask.GetBuffer(0), 10);
	m_edMask.SetWindowTextW(m_strMask);

	*pResult = 0;
}
void CAddEnhancementDlg::SplitCropSize(CStringArray& arrTemp)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pBox->m_pUserProfile->m_VD.m_strCropSize.GetLength() > 0)
	{
		CString strPos, strTemp1, strTemp2;
		strPos = pBox->m_pUserProfile->m_VD.m_strCropSize;

		int nOrder = 0, nCount = 0;
		do {
			nOrder = strPos.Find('|', 0);
			if (nOrder != -1)
			{
				strTemp1 = strPos.Left(nOrder);
				arrTemp.Add(strTemp1);

				strTemp2 = strPos.Right(strPos.GetLength() - nOrder - 1);
				strPos = strTemp2;
			}
		} while (nOrder != -1);
	}
}

void CAddEnhancementDlg::OnCbnSelchangeCbAutoCropSize()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CAddEnhancementDlg::OnSelchangeCbDetectorIp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strAlias;
	int nCurSel = m_cbDetectorIP.GetCurSel();
	m_cbDetectorIP.GetLBText(nCurSel, strAlias);

	int nSize = pBox->GetDetectorNum();
	for (int i = 0; i < nSize; i++)
	{
		auto pDec = pBox->GetDetectorInstance(i);
		if (pDec->m_strAlias == strAlias)
		{
			m_edWidth.SetWindowTextW(pDec->m_strCol);
			m_edHeight.SetWindowTextW(pDec->m_strRow);
			break;
		}
	}
}
