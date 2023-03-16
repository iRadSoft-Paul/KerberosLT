// CaptureImageProcessView.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureImageProcessView.h"
#include "CaptureProcessFrame.h"
#include "UniDataBox.h"
#include "UniFBManager.h"
#include "UserProfile.h"
#include "definition.h"
#include "study.h"
#include "series.h"
#include "StudyWnd.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "UniImage.h"
#include "CaptureBaseWnd.h"
#include "CaptureWnd.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "IHistogram.h"
#include "SelEnhanceDlg.h"
#include "IFFT.h"
#include "IGridFilter.h"
#include "ExamLoader.h"
#include "SeriesWnd.h"
#include "ImageWnd.h"
#include "RegisterIPDlg.h"
#include "ToolWnd.h"
#include "CaptureProcessView.h"

#define SC_MIN_BILATERAL	1
#define SC_MAX_BILATERAL	50
#define SC_MIN_MEDIAN		1
#define SC_MAX_MEDIAN		2
#define SC_MIN_AVERAGE		1
#define SC_MAX_AVERAGE		25
//#define SC_MIN_DEFAULT_EHNAMCE		60
//#define SC_MAX_DEFAULT_EHNAMCE		100
//#define SC_MIN_1ST_ENHANCE				0
//#define SC_MAX_1ST_ENHANCE				19
//#define SC_MIN_2ND_ENHANCE				20
//#define SC_MAX_2ND_ENHANCE				39
//#define SC_MIN_3RD_ENHANCE				40
//#define SC_MAX_3RD_ENHANCE				59

#define SC_MIN_DRC_BOX						2
#define SC_MAX_DRC_BOX						25
#define SC_MIN_FREQ_START					0
#define SC_MAX_FREQ_START				200

#define SC_MIN_FREQ_END					1
#define SC_MAX_FREQ_END					20

#define SC_MIN_GRADIENT					2
#define SC_MAX_GRADIENT					8
#define SC_MIN_STRENGTH					2
#define SC_MAX_STRENGTH					50

#define SC_MIN_CONTRAST					0
#define SC_MAX_CONTRAST					100
#define SC_MIN_LATITUDE						0
#define SC_MAX_LATITUDE					100
#define SC_MIN_CLAHE							1
#define SC_MAX_CLAHE							20
#define SC_MIN_SHARPENING				1	
#define SC_MAX_SHARPENING				50
#define SC_MIN_SHARPEN_STRENGTH	1	
#define SC_MAX_SHARPEN_STRENGTH	10
#define SC_MIN_GAMMA						0
#define SC_MAX_GAMMA						100
#define SC_MIN_HIST_THRESHOLD			0
#define SC_MAX_HIST_THRESHOLD			100
#define SC_MIN_SHIFT_LK						0
#define SC_MAX_SHIFT_LK						100
#define SC_MIN_RESCALE						0
#define SC_MAX_RESCALE						100
#define SC_MIN_MSE								0
#define SC_MAX_MSE								49
#define SC_MAX_BRIGHTNESS				100
#define SC_MIN_BRIGHTNESS				0

enum {
	DRAW_HISTO_X	 =	130,
	DRAW_HISTO_Y	 =	130
};

// CCaptureImageProcessView

IMPLEMENT_DYNCREATE(CCaptureImageProcessView, CFormView)

CCaptureImageProcessView::CCaptureImageProcessView()
	: CFormView(IDD_CAPTURE_IMAGE_PROCESS_VIEW)
{
	m_pProcessFrame = NULL;
	m_bInitialized = FALSE;
	m_bkCol = DEFAULT_BK_COL;
	m_outLineCol = DEFAULT_BK_COL;
	//m_outLineCol = DEFAULT_WHITE;
	m_nOutline = 1;
	m_pSeries = NULL;
	m_pProc = NULL; 
	m_pCurImage = NULL;
	//m_rtHist.SetRect(10, 50, 187, 180);
	m_rtHist.SetRect(10, 30, 10 + DRAW_HISTO_X, 30 + DRAW_HISTO_Y);
	m_nHistThreshold = 1;
	m_nSpinValueDRC = 3;
	m_nBandPassReject = 0;
	m_nSharpenStrength = 1;
	m_nClahe = 5;
	m_nClaheBox = 1;
	m_nUserUIMoveUp = 265;
	m_nMask = 40;
}

CCaptureImageProcessView::~CCaptureImageProcessView()
{
}

void CCaptureImageProcessView::DoDataExchange(CDataExchange* pDX)
{
	CFormView::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_BTN_APPLY, m_btnApply);
	DDX_Control(pDX, IDC_BTN_ENHANCE_CONFIG, m_btnEnhanceConfig);
	DDX_Control(pDX, IDC_BTN_LOOKUP_CONFIG, m_btnLookupConfig);
	//DDX_Control(pDX, IDC_BTN_PROC_SEL, m_btnProcedureSelect);
	DDX_Control(pDX, IDC_BTN_SAVE, m_btnSave);
	DDX_Control(pDX, IDC_CB_GRID_TYPE, m_cbGridType);
	DDX_Control(pDX, IDC_CB_LOOKUP_TABLE, m_cbLookupTable);
	DDX_Control(pDX, IDC_CK_USE_DRC, m_ckUseDRC);
	DDX_Control(pDX, IDC_CK_USE_FREQ_ENHANCE, m_ckUseFreqEn);
	//DDX_Control(pDX, IDC_CK_USE_GRADIENT, m_ckUseGradient);
	DDX_Control(pDX, IDC_CK_USE_AVERAGE, m_ckUseAverage);
	DDX_Control(pDX, IDC_CK_USE_BILATERAL, m_ckUseBilateral);
	DDX_Control(pDX, IDC_CK_USE_CLAHE, m_ckUseClahe);
	DDX_Control(pDX, IDC_CK_USE_CONTRAST, m_ckUseContrast);
	DDX_Control(pDX, IDC_CK_USE_GAMMA, m_ckUseGamma);
	DDX_Control(pDX, IDC_CK_USE_GRID, m_ckUseGrid);
	DDX_Control(pDX, IDC_CK_USE_LATITUDE, m_ckUseLatitude);
	DDX_Control(pDX, IDC_CK_USE_MEDIAN, m_ckUseMedian);
	DDX_Control(pDX, IDC_CK_USE_SHARPENING, m_ckUseSharpening);

	DDX_Control(pDX, IDC_SC_DRC, m_scDRC);
	DDX_Control(pDX, IDC_SC_FREQ_START, m_scFreqStart);
	DDX_Control(pDX, IDC_SC_FREQ_END, m_scFreqEnd);
	DDX_Control(pDX, IDC_SC_GRADIENT, m_scGradient);

	DDX_Control(pDX, IDC_SC_AVE, m_scAverage);
	DDX_Control(pDX, IDC_SC_BILATERAL, m_scBilateral);
	DDX_Control(pDX, IDC_SC_CLAHE, m_scClahe);
	DDX_Control(pDX, IDC_SC_CONTRAST, m_scContrast);

	DDX_Control(pDX, IDC_SC_GAMMA, m_scGamma);
	DDX_Control(pDX, IDC_SC_LATITUDE, m_scLatitude);
	DDX_Control(pDX, IDC_SC_MEDIAN, m_scMedian);
	DDX_Control(pDX, IDC_SC_SHARPENING, m_scSharpening);
	DDX_Control(pDX, IDC_ST_DRC, m_stDRC);
	DDX_Control(pDX, IDC_ST_FREQ_ENHANCE, m_stFreqEn);
	DDX_Control(pDX, IDC_ST_FREQ_START, m_stFreqStart);
	DDX_Control(pDX, IDC_ST_FREQ_END, m_stFreqEnd);
	DDX_Control(pDX, IDC_ST_GRADIENT, m_stGradient);
	DDX_Control(pDX, IDC_ST_AVE, m_stAverage);
	DDX_Control(pDX, IDC_ST_BILATERAL, m_stBilateral);
	DDX_Control(pDX, IDC_ST_CLAHE, m_stClahe);
	DDX_Control(pDX, IDC_ST_CONTRAST, m_stContrast);
	DDX_Control(pDX, IDC_ST_GAMMA, m_stGamma);
	DDX_Control(pDX, IDC_ST_ENHANCE, m_stEnhance);
	DDX_Control(pDX, IDC_ST_GENERAL_IP, m_stGeneralImageProcessing);
	DDX_Control(pDX, IDC_ST_GRID, m_stGrid);
	//DDX_Control(pDX, IDC_ST_IP_PROC, m_stIpProcedure);
	DDX_Control(pDX, IDC_ST_LATITUDE, m_stLatitude);
	DDX_Control(pDX, IDC_ST_LOOKUP, m_stLookupTable);
	DDX_Control(pDX, IDC_ST_MEDIAN, m_stMedian);

	DDX_Control(pDX, IDC_ST_SHARPENING, m_stSharpening);
	DDX_Control(pDX, IDC_SC_HIST_THRESHOLD, m_scHistThreshold);
	DDX_Control(pDX, IDC_CK_USE_HIST_THRESHOLD, m_ckUseHistThreshold);
	DDX_Control(pDX, IDC_CK_USE_SHIFT_LK, m_ckUseShiftLookup);
	DDX_Control(pDX, IDC_SC_SHIFT_LK, m_scShiftLookup);
	DDX_Control(pDX, IDC_ST_SHIFT_LK, m_stShiftLookup);
	DDX_Control(pDX, IDC_CB_FREQ_ENHANCE, m_cbFreqEnhance);
	DDX_Control(pDX, IDC_BTN_FREQ_EN_REFRESH, m_btnRefresh);
	DDX_Control(pDX, IDC_SPIN_DRC, m_spinDRC);
	DDX_Control(pDX, IDC_ED_DRC_STRENGTH, m_edDRCStrength);
	DDX_Control(pDX, IDC_CK_USE_BAND_PASS, m_ckUseBandPass);
	DDX_Control(pDX, IDC_CK_USE_BAND_REJECT, m_ckUseBandReject);
	DDX_Control(pDX, IDC_SC_RESCALE, m_scRescale);
	DDX_Control(pDX, IDC_CK_USE_RESCALE, m_ckUseRescale);
	DDX_Control(pDX, IDC_ST_PRE_PROCESSING, m_stPreProcessing);
	DDX_Control(pDX, IDC_ST_RESCALE, m_stRescale);
	DDX_Control(pDX, IDC_SC_MSE, m_scMSE);
	DDX_Control(pDX, IDC_SPIN_MSE_DEPTH, m_spinMSEDepth);
	DDX_Control(pDX, IDC_CK_USE_MSE, m_ckUseMSE);
	DDX_Control(pDX, IDC_ED_MSE_DEPTH, m_edMSEDepth);
	DDX_Control(pDX, IDC_ST_MSE, m_stMSE);
	DDX_Control(pDX, IDC_ST_BRIGHTNESS, m_stBrightness);
	DDX_Control(pDX, IDC_SC_BRIGHTNESS, m_scBrightness);
	DDX_Control(pDX, IDC_CK_USE_BRIGHTNESS, m_ckUseBrightness);
	DDX_Control(pDX, IDC_CK_USE_IP_MODE, m_ckIPMode);
	DDX_Control(pDX, IDC_ED_SHARPEN_STRENGTH, m_edSharpenStrength);
	DDX_Control(pDX, IDC_SPIN_SHARPEN_STRENGTH, m_spinSharpenStrength);
	DDX_Control(pDX, IDC_ED_CLAHE_BOX, m_edClaheBox);
	DDX_Control(pDX, IDC_SPIN_CLAHE_BOX, m_spinClaheBox);
	DDX_Control(pDX, IDC_ST_PRE_PROCESSING2, m_stImageProcessingParameters);
	DDX_Control(pDX, IDC_BTN_LOAD, m_btnLoad);
	DDX_Control(pDX, IDC_SC_MASK, m_scMask);
	DDX_Control(pDX, IDC_CK_USE_MASK, m_ckUseMask);
	DDX_Control(pDX, IDC_ST_MASK, m_stMask);
}

BEGIN_MESSAGE_MAP(CCaptureImageProcessView, CFormView)
	ON_WM_CLOSE()
	ON_WM_PAINT()
	ON_WM_LBUTTONDOWN()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_DESTROY()
	ON_WM_CTLCOLOR()
	ON_CBN_SELCHANGE(IDC_CB_LOOKUP_TABLE, &CCaptureImageProcessView::OnCbnSelchangeCbLookupTable)
	ON_BN_CLICKED(IDC_BTN_APPLY, &CCaptureImageProcessView::OnBtnApply)
	ON_BN_CLICKED(IDC_BTN_SAVE, &CCaptureImageProcessView::OnBtnSave)
	ON_WM_HSCROLL()
	ON_BN_CLICKED(IDC_BTN_ENHANCE_CONFIG, &CCaptureImageProcessView::OnBtnEnhanceConfig)
	ON_EN_CHANGE(IDC_EDIT3, &CCaptureImageProcessView::OnEnChangeEdit3)
	ON_BN_CLICKED(IDC_BTN_FREQ_EN_REFRESH, &CCaptureImageProcessView::OnBtnFreqEnRefresh)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_DRC, &CCaptureImageProcessView::OnSpinDRC)
	ON_BN_CLICKED(IDC_CK_USE_BAND_PASS, &CCaptureImageProcessView::OnCkUseBandPass)
	ON_BN_CLICKED(IDC_CK_USE_BAND_REJECT, &CCaptureImageProcessView::OnCkUseBandReject)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_MSE_DEPTH, &CCaptureImageProcessView::OnSpinMseDepth)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_SHARPEN_STRENGTH, &CCaptureImageProcessView::OnSpinSharpenStrength)
	ON_NOTIFY(UDN_DELTAPOS, IDC_SPIN_CLAHE_BOX, &CCaptureImageProcessView::OnSpinClaheBox)
	ON_BN_CLICKED(IDC_BTN_LOAD, &CCaptureImageProcessView::OnBtnLoad)
END_MESSAGE_MAP()


// CCaptureImageProcessView 진단입니다.

#ifdef _DEBUG
void CCaptureImageProcessView::AssertValid() const
{
	CFormView::AssertValid();
}

#ifndef _WIN32_WCE
void CCaptureImageProcessView::Dump(CDumpContext& dc) const
{
	CFormView::Dump(dc);
}
#endif
#endif //_DEBUG


// CCaptureImageProcessView 메시지 처리기입니다.


void CCaptureImageProcessView::OnInitialUpdate()
{
	CFormView::OnInitialUpdate();

	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	// Remove scroll bar.
	CSize scrollSize(0, 0);
	SetScrollSizes(MM_TEXT, scrollSize);
	

	m_Font.CreateFont(15, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_FontStatic.CreateFont(16, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_FontStaticTitle.CreateFont(20, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, L"Tahoma");
	m_toolTip.Create(GetActiveWindow(), TTS_ALWAYSTIP | TTS_BALLOON);
	m_toolTip.SetDelayTime(TTDT_INITIAL, 3000);
	m_toolTip.SetMaxTipWidth(400);

	m_btnLoad.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnApply.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnEnhanceConfig.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnLookupConfig.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnProcedureSelect.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnSave.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbGridType.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbLookupTable.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseDRC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseFreqEn.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_ckUse3rd.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseAverage.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseBilateral.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseClahe.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseContrast.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseGamma.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseGrid.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseLatitude.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseMedian.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseSharpening.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseHistThreshold.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseShiftLookup.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseRescale.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseMSE.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseBrightness.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckIPMode.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseMask.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_scDRC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scFreqStart.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scFreqEnd.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scGradient.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_scAverage.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scBilateral.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scClahe.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scContrast.SetTheme(xtpControlThemeVisualStudio2012Dark);
	
	m_scGamma.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scLatitude.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scMedian.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scSharpening.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scHistThreshold.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scShiftLookup.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scRescale.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scMSE.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scBrightness.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_scMask.SetTheme(xtpControlThemeVisualStudio2012Dark);

	// Btn/Combo SetFont
	m_btnApply.SetFont(&m_Font);
	m_btnEnhanceConfig.SetFont(&m_Font);
	m_btnLookupConfig.SetFont(&m_Font);
	//m_btnProcedureSelect.SetFont(&m_Font);
	m_btnSave.SetFont(&m_Font);
	m_cbGridType.SetFont(&m_Font);
	m_cbLookupTable.SetFont(&m_Font);
	m_ckUseDRC.SetFont(&m_Font);
	m_ckUseFreqEn.SetFont(&m_Font);
	//m_ckUse3rd.SetFont(&m_Font);
	m_ckUseAverage.SetFont(&m_Font);
	m_ckUseBilateral.SetFont(&m_Font);
	m_ckUseClahe.SetFont(&m_Font);
	m_ckUseContrast.SetFont(&m_Font);
	m_ckUseGamma.SetFont(&m_Font);
	m_ckUseGrid.SetFont(&m_Font);
	m_ckUseLatitude.SetFont(&m_Font);
	m_ckUseMedian.SetFont(&m_Font);
	m_ckUseSharpening.SetFont(&m_Font);
	m_ckUseMSE.SetFont(&m_Font);
	m_ckUseBrightness.SetFont(&m_Font);
	m_ckIPMode.SetFont(&m_Font);

	m_scDRC.SetFont(&m_Font);
	m_scFreqStart.SetFont(&m_Font);
	m_scFreqEnd.SetFont(&m_Font);
	m_scGradient.SetFont(&m_Font);

	m_scAverage.SetFont(&m_Font);
	m_scBilateral.SetFont(&m_Font);
	m_scClahe.SetFont(&m_Font);
	m_scContrast.SetFont(&m_Font);
	m_scGamma.SetFont(&m_Font);
	m_scLatitude.SetFont(&m_Font);
	m_scMedian.SetFont(&m_Font);
	m_scSharpening.SetFont(&m_Font);
	m_scShiftLookup.SetFont(&m_Font);

	// Static - SetFont
	m_stImageProcessingParameters.SetFont(&m_FontStatic);
	m_stDRC.SetFont(&m_FontStatic);
	m_stFreqEn.SetFont(&m_FontStatic);
	m_stFreqStart.SetFont(&m_FontStatic);
	m_stFreqEnd.SetFont(&m_FontStatic);
	m_stGradient.SetFont(&m_FontStatic);
	m_stAverage.SetFont(&m_FontStatic);
	m_stBilateral.SetFont(&m_FontStatic);
	m_stClahe.SetFont(&m_FontStatic);
	m_stContrast.SetFont(&m_FontStatic);
	
	m_stGamma.SetFont(&m_FontStatic);
	m_stEnhance.SetFont(&m_FontStatic);
	m_stGeneralImageProcessing.SetFont(&m_FontStatic);
	//m_stGeneralImageProcessing.SetWindowTextW(L"General Image Processing");
	m_stGrid.SetFont(&m_FontStatic);
	//m_stIpProcedure.SetFont(&m_FontStatic);
	//m_stIpProcedure.SetWindowTextW(L"Procedure name");
	m_stLatitude.SetFont(&m_FontStatic);
	m_stLookupTable.SetFont(&m_FontStatic);
	m_stMedian.SetFont(&m_FontStatic);

	m_stSharpening.SetFont(&m_FontStatic);
	m_stShiftLookup.SetFont(&m_FontStatic);
	m_stPreProcessing.SetFont(&m_FontStatic);
	m_stRescale.SetFont(&m_FontStatic);
	m_stMSE.SetFont(&m_FontStatic);
	m_stBrightness.SetFont(&m_FontStatic);
	m_stMask.SetFont(&m_FontStatic);
	//cv::bilateralFilter()

	m_scBilateral.SetScrollRange(SC_MIN_BILATERAL, SC_MAX_BILATERAL);
	m_scBilateral.SetScrollPos(1);
	m_nBilateral = 1;
	m_toolTip.AddTool(m_scBilateral.FromHandle(m_scBilateral.GetSafeHwnd()), _T(""));


	m_scMedian.SetScrollRange(SC_MIN_MEDIAN, SC_MAX_MEDIAN);
	m_scMedian.SetScrollPos(1);
	m_nMedian = 1;
	m_toolTip.AddTool(m_scMedian.FromHandle(m_scMedian.GetSafeHwnd()), _T("1"));

	m_scAverage.SetScrollRange(SC_MIN_AVERAGE, SC_MAX_AVERAGE);
	m_scAverage.SetScrollPos(1);
	m_nAverage = 1;
	m_toolTip.AddTool(m_scAverage.FromHandle(m_scAverage.GetSafeHwnd()), _T(""));

	m_cbLookupTable.AddString(L"Linear");
	m_cbLookupTable.AddString(L"Sigmoid");
	m_cbLookupTable.SetCurSel(0);

	int nGridSize = pBox->m_pGridFilter->GetSize();
	m_cbGridType.AddString(L"Nothing Selected");
	for (int i = 0; i < nGridSize; i++)
	{
		CIGridFilter gf;
		gf = pBox->m_pGridFilter->GetGridFilter(i);
		m_cbGridType.AddString(gf.strAlias);
	}	
	m_cbGridType.SetCurSel(0);

	m_scDRC.SetScrollRange(SC_MIN_DRC_BOX, SC_MAX_DRC_BOX);
	m_scDRC.SetScrollPos(2);
	m_nDRC = 2;
	m_toolTip.AddTool(m_scDRC.FromHandle(m_scDRC.GetSafeHwnd()), _T("2"));

	m_scFreqStart.SetScrollRange(SC_MIN_FREQ_START, SC_MAX_FREQ_START);
	m_scFreqStart.SetScrollPos(60);
	m_nFreqStart = 60;
	m_toolTip.AddTool(m_scFreqStart.FromHandle(m_scFreqStart.GetSafeHwnd()), _T("60"));

	m_scFreqEnd.SetScrollRange(SC_MIN_FREQ_END, SC_MAX_FREQ_END);
	m_scFreqEnd.SetScrollPos(1);
	m_nFreqEnd = 1;
	m_toolTip.AddTool(m_scFreqEnd.FromHandle(m_scFreqEnd.GetSafeHwnd()), _T("1"));

	m_scGradient.SetScrollRange(SC_MIN_GRADIENT, SC_MAX_GRADIENT);
	m_scGradient.SetScrollPos(2);
	m_nGradient = 2;
	m_toolTip.AddTool(m_scGradient.FromHandle(m_scGradient.GetSafeHwnd()), _T("2"));

	m_scContrast.SetScrollRange(SC_MIN_CONTRAST, SC_MAX_CONTRAST);
	m_scContrast.SetScrollPos(50);
	m_nContrast = 50;
	m_toolTip.AddTool(m_scContrast.FromHandle(m_scContrast.GetSafeHwnd()), _T("0"));

	m_scLatitude.SetScrollRange(SC_MIN_LATITUDE, SC_MAX_LATITUDE);
	m_scLatitude.SetScrollPos(50);
	m_nLatitude = 50;
	m_toolTip.AddTool(m_scLatitude.FromHandle(m_scLatitude.GetSafeHwnd()), _T("0"));

	m_scGamma.SetScrollRange(SC_MIN_GAMMA, SC_MAX_GAMMA);
	m_scGamma.SetScrollPos(50);
	m_nGamma = 50;
	m_toolTip.AddTool(m_scGamma.FromHandle(m_scGamma.GetSafeHwnd()), _T("0"));

	m_scSharpening.SetScrollRange(SC_MIN_SHARPENING, SC_MAX_SHARPENING);
	m_scSharpening.SetScrollPos(1);
	m_nSharpening = 1;
	m_toolTip.AddTool(m_scSharpening.FromHandle(m_scSharpening.GetSafeHwnd()), _T("1"));

	m_scClahe.SetScrollRange(SC_MIN_CLAHE, SC_MAX_CLAHE);
	m_scClahe.SetScrollPos(1);
	m_nClahe = 1;
	m_toolTip.AddTool(m_scClahe.FromHandle(m_scClahe.GetSafeHwnd()), _T("1"));

	m_scHistThreshold.SetScrollRange(SC_MIN_HIST_THRESHOLD, SC_MAX_HIST_THRESHOLD);
	m_scHistThreshold.SetScrollPos(1);
	m_nHistThreshold = 1;
	m_toolTip.AddTool(m_scHistThreshold.FromHandle(m_scHistThreshold.GetSafeHwnd()), _T("1"));

	m_scShiftLookup.SetScrollRange(SC_MIN_SHIFT_LK, SC_MAX_SHIFT_LK);
	m_scShiftLookup.SetScrollPos(50);
	m_nShiftLK = 50;
	m_toolTip.AddTool(m_scShiftLookup.FromHandle(m_scShiftLookup.GetSafeHwnd()), _T("0"));

	m_scRescale.SetScrollRange(SC_MIN_RESCALE, SC_MAX_RESCALE);
	m_scRescale.SetScrollPos(50);
	m_nRescale = 50;
	m_toolTip.AddTool(m_scRescale.FromHandle(m_scRescale.GetSafeHwnd()), _T("0"));

	m_scMask.SetScrollRange(20, 50);
	m_scMask.SetScrollPos(40);
	m_nMask = 40;
	m_toolTip.AddTool(m_scMask.FromHandle(m_scMask.GetSafeHwnd()), _T("40"));

	m_scMSE.SetScrollRange(SC_MIN_MSE, SC_MAX_MSE);
	m_scMSE.SetScrollPos(3);
	m_nMSE = 5;
	m_nSpinValueMSE = 3;
	m_toolTip.AddTool(m_scMSE.FromHandle(m_scMSE.GetSafeHwnd()), _T("3"));

	m_scBrightness.SetScrollRange(SC_MIN_BRIGHTNESS, SC_MAX_BRIGHTNESS);
	m_scBrightness.SetScrollPos(50);
	m_nBrightness = 50;
	m_toolTip.AddTool(m_scBrightness.FromHandle(m_scBrightness.GetSafeHwnd()), _T("0"));

	Invalidate(TRUE);
	SetTimer(100, 1000, NULL);

	m_stBilateral.ShowWindow(SW_HIDE);
	m_ckUseBilateral.ShowWindow(SW_HIDE);
	m_scBilateral.ShowWindow(SW_HIDE);
	m_ckUseShiftLookup.ShowWindow(SW_HIDE);

	m_spinDRC.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edDRCStrength.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edDRCStrength.SetFont(&m_Font);
	CString strStrength;
	strStrength.Format(L"%d", m_nSpinValueDRC);
	m_edDRCStrength.SetWindowTextW(strStrength);
	m_spinMSEDepth.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edMSEDepth.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edMSEDepth.SetFont(&m_Font);
	CString strDepth;
	strDepth.Format(L"%d", m_nSpinValueMSE);
	m_edMSEDepth.SetWindowTextW(strDepth);
	
	strStrength.Format(L"%d", m_nSharpenStrength);
	m_edSharpenStrength.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edSharpenStrength.SetWindowTextW(strStrength);
	m_edSharpenStrength.SetFont(&m_Font);
	m_spinSharpenStrength.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_spinClaheBox.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edClaheBox.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edClaheBox.SetFont(&m_Font);
	CString strBox;
	strBox.Format(L"%d", m_nClaheBox);
	m_edClaheBox.SetWindowTextW(strBox);


	m_btnRefresh.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbFreqEnhance.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_cbFreqEnhance.SetFont(&m_Font);
	m_ckUseBandPass.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseBandPass.SetFont(&m_Font);
	m_ckUseBandReject.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseBandReject.SetFont(&m_Font);

	//int nSize = pBox->m_pUserProfile->m_ID.GetSize();
	//for (int i = 0; i < nSize; i++)
	//{
	//	CEnhanceDataSet* pEn = pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(i);
	//	if (pEn != NULL)
	//	{
	//		m_cbFreqEnhance.AddString(pEn->strAlias);
	//	}
	//}
	//if (m_pSeries != NULL)
	//{
	//	CIFFT* pFFT = (CIFFT*)m_pSeries->m_pProc->GetIP(IP_FFT);
	//	if (pFFT != NULL)
	//	{
	//		if (pFFT->m_strAlias.GetLength() > 0)
	//		{
	//			int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(pFFT->m_strAlias);
	//			m_cbFreqEnhance.SetCurSel(nIndex);
	//		}
	//		else
	//		{
	//			int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(L"Default");
	//			if(nIndex  > 0)
	//				m_cbFreqEnhance.SetCurSel(nIndex);

	//		}
	//	}
	//}
	//else
	//{
	//	int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(L"Default");
	//	if (nIndex  > -1)
	//		m_cbFreqEnhance.SetCurSel(nIndex);
	//}
	CRect rtBtn;
	m_btnApply.GetClientRect(&rtBtn);
	m_btnLoad.GetClientRect(&rtBtn);
	m_btnSave.GetClientRect(&rtBtn);

	m_toolTip.Activate(TRUE);
	m_ckIPMode.ShowWindow(SW_HIDE);
	m_stMedian.ShowWindow(SW_HIDE);
	m_ckUseBandReject.ShowWindow(SW_HIDE);
	m_ckUseBandPass.ShowWindow(SW_HIDE);
	m_cbFreqEnhance.ShowWindow(SW_HIDE);
	m_btnRefresh.ShowWindow(SW_HIDE);
	m_btnEnhanceConfig.ShowWindow(SW_HIDE);
	m_btnLookupConfig.ShowWindow(SW_HIDE);
	m_scMedian.ShowWindow(SW_HIDE);
	m_ckUseMedian.ShowWindow(SW_HIDE);
	m_scHistThreshold.ShowWindow(SW_HIDE);
	m_ckUseHistThreshold.ShowWindow(SW_HIDE);

	if (pBox->m_strUserID != L"admin")
	{
		ShowUserUI();
		//ShowAdminUI();
	}
	else
	{

	}
}

void CCaptureImageProcessView::ShowAdminUI()
{

}
void CCaptureImageProcessView::ShowUserUI()
{
	
	//m_btnEnhanceConfig.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_btnLookupConfig.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnSave.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnApply.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_cbGridType.ShowWindow(SW_HIDE);
	m_cbLookupTable.ShowWindow(SW_HIDE);
	m_ckUseDRC.ShowWindow(SW_HIDE);
	m_ckUseFreqEn.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_ckUseAverage.ShowWindow(SW_HIDE);
	m_ckUseClahe.ShowWindow(SW_HIDE);
	m_ckUseContrast;
	m_ckUseGamma;
	m_ckUseGrid.ShowWindow(SW_HIDE);;
	m_ckUseLatitude.ShowWindow(SW_HIDE);;
	//m_ckUseMedian.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseSharpening;
	//m_ckUseHistThreshold.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_ckUseShiftLookup.ShowWindow(SW_HIDE);;
	m_ckUseRescale.ShowWindow(SW_HIDE);
	m_ckUseMask.ShowWindow(SW_HIDE);
	m_ckUseMSE.ShowWindow(SW_HIDE);
	m_ckUseBrightness.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_ckIPMode.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_scDRC.ShowWindow(SW_HIDE);
	m_scFreqStart.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scFreqEnd.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scGradient.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_scAverage.ShowWindow(SW_HIDE);
	//m_scBilateral.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scClahe.ShowWindow(SW_HIDE);
	m_scContrast;

	m_scGamma;
	m_scLatitude.ShowWindow(SW_HIDE);
	//m_scMedian.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scSharpening;
	//m_scHistThreshold.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_scShiftLookup.ShowWindow(SW_HIDE);
	m_scRescale.ShowWindow(SW_HIDE);
	m_scMSE.ShowWindow(SW_HIDE);
	m_scBrightness;
	m_scMask.ShowWindow(SW_HIDE);

	// Static - SetFont
	m_stDRC.ShowWindow(SW_HIDE);

	m_stAverage.ShowWindow(SW_HIDE);
	//m_stBilateral.SetFont(&m_FontStatic);
	m_stClahe.ShowWindow(SW_HIDE);


	m_stGrid.ShowWindow(SW_HIDE);
	//m_stIpProcedure.SetFont(&m_FontStatic);
	//m_stIpProcedure.SetWindowTextW(L"Procedure name");
	m_stLatitude.ShowWindow(SW_HIDE);
	m_stLookupTable.ShowWindow(SW_HIDE);
	//m_stMedian.SetFont(&m_FontStatic);


	m_stShiftLookup.ShowWindow(SW_HIDE);
	m_stPreProcessing.ShowWindow(SW_HIDE);
	m_stRescale.ShowWindow(SW_HIDE);
	m_stMask.ShowWindow(SW_HIDE);

	m_stMSE.ShowWindow(SW_HIDE);



	m_edDRCStrength.ShowWindow(SW_HIDE);
	m_edClaheBox.ShowWindow(SW_HIDE);
	m_edMSEDepth.ShowWindow(SW_HIDE);

	m_spinDRC.ShowWindow(SW_HIDE);
	m_spinClaheBox.ShowWindow(SW_HIDE);
	m_spinMSEDepth.ShowWindow(SW_HIDE);
	

	//m_stGeneralImageProcessing.SetFont(&m_FontStatic);
	//m_stGeneralImageProcessing.SetWindowTextW(L"General Image Processing");
	//CRect rt;
	//m_stEnhance.GetWindowRect(rt); 
	//ScreenToClient(rt);	
	//rt.top -= m_nUserUIMoveUp; rt.bottom -= m_nUserUIMoveUp;
	//m_stEnhance.MoveWindow(rt);

	UpdateSTLocUpDown(&m_stEnhance, m_nUserUIMoveUp - 25);
	UpdateSTLocUpDown(&m_stFreqEn, m_nUserUIMoveUp - 10);
	UpdateSTLocUpDown(&m_stFreqStart, m_nUserUIMoveUp - 15);
	UpdateSTLocUpDown(&m_stFreqEnd, m_nUserUIMoveUp - 20);
	UpdateSTLocUpDown(&m_stGradient, m_nUserUIMoveUp - 25);

	UpdateSTLocUpDown(&m_stGeneralImageProcessing, m_nUserUIMoveUp - 30);
	UpdateSTLocUpDown(&m_stBrightness, m_nUserUIMoveUp - 35);
	UpdateSTLocUpDown(&m_stContrast, m_nUserUIMoveUp - 40);
	UpdateSTLocUpDown(&m_stGamma, m_nUserUIMoveUp - 45);
	
	UpdateSTLocUpDown(&m_stSharpening, m_nUserUIMoveUp - 50);
	

	m_stEnhance;
	m_stFreqEn;
	m_stFreqStart;
	m_stFreqEnd;
	m_stGradient;
	m_stContrast;
	m_stGamma;
	m_stBrightness;
	m_stSharpening;

	UpdateSTLocUpDown(&m_scFreqStart, m_nUserUIMoveUp - 15);
	UpdateSTLocUpDown(&m_scFreqEnd, m_nUserUIMoveUp - 20);
	UpdateSTLocUpDown(&m_scGradient, m_nUserUIMoveUp - 25);

	UpdateSTLocUpDown(&m_scBrightness, m_nUserUIMoveUp - 35);
	UpdateSTLocUpDown(&m_scContrast, m_nUserUIMoveUp - 40);
	UpdateSTLocUpDown(&m_scGamma, m_nUserUIMoveUp - 45);
	UpdateSTLocUpDown(&m_scSharpening, m_nUserUIMoveUp - 50);
	UpdateSTLocUpDown(&m_spinSharpenStrength, m_nUserUIMoveUp - 50);
	m_scFreqStart;
	m_scFreqEnd;
	m_scGradient;
	m_scBrightness;
	m_scContrast;
	m_scGamma;
	m_scSharpening;
	m_spinSharpenStrength;

	UpdateSTLocUpDown(&m_ckUseFreqEn, m_nUserUIMoveUp - 10);
	UpdateSTLocUpDown(&m_ckUseBrightness, m_nUserUIMoveUp - 35);
	UpdateSTLocUpDown(&m_ckUseContrast, m_nUserUIMoveUp - 40);
	UpdateSTLocUpDown(&m_ckUseGamma, m_nUserUIMoveUp - 45);
	UpdateSTLocUpDown(&m_ckUseSharpening, m_nUserUIMoveUp - 50);
	UpdateSTLocUpDown(&m_edSharpenStrength, m_nUserUIMoveUp - 50);
	m_ckUseFreqEn;
	m_ckUseBrightness;
	m_ckUseContrast;
	m_ckUseGamma;
	m_ckUseSharpening;

	UpdateSTLocUpDown(&m_btnSave, m_nUserUIMoveUp - 90);
	UpdateSTLocUpDown(&m_btnApply, m_nUserUIMoveUp - 90);
	UpdateSTLocUpDown(&m_btnLoad, m_nUserUIMoveUp - 90);
}
//void CCaptureImageProcessView::UpdateSTLocUpDown(CStatic* pSt, int nMove)
void CCaptureImageProcessView::UpdateSTLocUpDown(CWnd* pWnd, int nMove)
{
	CRect rt;
	pWnd->GetWindowRect(rt);
	ScreenToClient(rt);
	rt.top -= nMove; rt.bottom -= nMove;
	pWnd->MoveWindow(rt);
}

void CCaptureImageProcessView::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CFormView::OnClose();
}


void CCaptureImageProcessView::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CFormView::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
	//DrawHist(&dc);
	DrawSpecific(&dc, m_rtHist);
}


void CCaptureImageProcessView::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//AfxMessageBox(L"Test");
	CFormView::OnLButtonDown(nFlags, point);
}


void CCaptureImageProcessView::OnSize(UINT nType, int cx, int cy)
{
	CFormView::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CCaptureImageProcessView::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100)
	{
		Invalidate(TRUE);
		KillTimer(100);
	}
	CFormView::OnTimer(nIDEvent);
}


void CCaptureImageProcessView::OnDestroy()
{
	CFormView::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}

void CCaptureImageProcessView::DrawBasicWnd(CPaintDC* pDC)
{
	CRect rt;
	GetClientRect(rt);

	CPen		pen, penHisto, *poldpen = NULL;
	CBrush brush, brushHisto, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	pDC->SetBkColor(m_bkCol);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);

	pDC->Rectangle(&rt);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

	penHisto.CreatePen(PS_SOLID, m_nOutline, DEFAULT_WHITE);
	brushHisto.CreateStockObject(NULL_BRUSH);
	poldpen = pDC->SelectObject(&penHisto);
	poldbrush = pDC->SelectObject(&brushHisto);
	CRect rtHist;
	rtHist = m_rtHist; rtHist.right += 45;
	pDC->Rectangle(&rtHist);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}

void CCaptureImageProcessView::DrawHist(CPaintDC* pDC)
{
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, DEFAULT_WHITE);
	//brush.CreateSolidBrush(m_bkCol);
	brush.CreateStockObject(NULL_BRUSH);
	//pDC->SetBkColor(m_bkCol);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	if (m_pCurImage != NULL && m_pCurImage->m_pImageDes != NULL)
	{
		if (m_pCurImage->m_pHist->IsUse() == TRUE)
		{
			int* pHist = m_pCurImage->m_pHist->GetHistogramSqueeze();
			if (pHist != NULL)
			{
				for (int i = 0; i < DRAW_HISTO_X; i++)
				{
					CPoint ptStart, ptEnd;
					ptStart = CPoint(m_rtHist.left + i, m_rtHist.bottom - 1);
					ptEnd = CPoint(m_rtHist.left + i, m_rtHist.bottom - pHist[i] - 1);
					pDC->MoveTo(ptStart);
					pDC->LineTo(ptEnd);
				}
			}
		}
	}
//	pDC->Rectangle(&rt);
	//m_rtHist.right += 50;
	pDC->Rectangle(&m_rtHist);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}

HBRUSH CCaptureImageProcessView::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CFormView::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
		case CTLCOLOR_BTN:
		{
			//pDC->SetTextColor(DEFAULT_WHITE);
			//pDC->SetBkColor(DEFAULT_BK_COL);
			pDC->SetBkColor(theApp.m_clrBack);
			pDC->SetTextColor(theApp.m_clrText);
			return theApp.m_brBack;
		}
		case CTLCOLOR_STATIC:
		{
			//pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL);
			
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
		case CTLCOLOR_SCROLLBAR:
		{
			//pDC->SetBkMode(TRANSPARENT);
			//pDC->SetTextColor(DEFAULT_WHITE);
			//pDC->SetBkColor(DEFAULT_BK_COL);
			//return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CCaptureImageProcessView::OnCbnSelchangeCbLookupTable()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
}

void CCaptureImageProcessView::SetSeries(CSeries* pSeries)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CProcedureManager* pProcM = pBox->GetProcM();
	
	m_pSeries = pSeries;  

	if (pSeries != NULL)
	{
		int nSize = pProcM->m_vProc.size();
		
		CString strName = pSeries->GetSeriesContent(SERIES_DESCRIPTION);

		//if (strName.GetLength() > 0)
		//{
		//	CProcedure* pProc = pProcM->GetProc(strName);
		//	if (pProc != NULL)
		//	{
		//		if (m_pProc == NULL)
		//		{
		//			m_pProc = pProc;
		//		}
		//	}
		//}
		if (pSeries->m_pProc != NULL)
		{
			if (pSeries->m_pProc->m_strProcName.IsEmpty())
			{
				pSeries->m_pProc->m_strProcName = strName;
			}
			if (pSeries->m_SeriesContent.m_bLoadedFromDCM == TRUE)
			{
				DisableBtn();
			}
			else
			{
				EnableBtn();
			}
			SetImageProcessingParameters((pSeries->m_pProc->m_strProcName));
			m_pProc = pSeries->m_pProc;

			m_pCurImage = pSeries->GetImageObject(0)->m_pUniImage;

			CImageProcessing* pIP = pSeries->m_pProc->GetIP(IP_HISTOGRAM);
			if (pIP != NULL)
			{
				if (m_pCurImage != NULL)
				{
					m_pCurImage->m_pHist = (CIHistogram*)pIP;
					if (m_pCurImage->m_pImageDes != NULL)
					{
						m_pCurImage->BuildHistogram(TRUE, DRAW_HISTO_X, DRAW_HISTO_Y);
						if (pSeries->m_bInitialImageProcessing == FALSE)
						{
							//OnBtnApply();
							pSeries->m_bInitialImageProcessing = TRUE;
						}
					}
				}
			}
			
		}
	}
	else
	{
		m_pCurImage = NULL;
		m_pProc = NULL;
		ClearImageProcessingBoard();
	}
	if (pSeries != NULL)
	{
		if (pSeries->m_pProc != NULL)
		{
//			CString strName = pSeries->m_pProc->GetName();
//			m_stIpProcedure.SetWindowTextW(strName);
//			m_stIpProcedure.Invalidate(TRUE);
		}
	}
	Invalidate(FALSE);
}
void CCaptureImageProcessView::UpdateHistogram()
{
	if (m_pSeries != NULL)
	{
		if (m_pSeries->m_pProc != NULL)
		{
			m_pCurImage = m_pSeries->GetImageObject(0)->m_pUniImage;
			CImageProcessing* pIP = m_pSeries->m_pProc->GetIP(IP_HISTOGRAM);
			m_pCurImage->m_pHist = (CIHistogram*)pIP;
			if (m_pCurImage->m_pImageDes != NULL)
			{
				m_pCurImage->BuildHistogram(TRUE, DRAW_HISTO_X, DRAW_HISTO_Y);
			}
		}
	}
}
void CCaptureImageProcessView::OnBtnApply()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CIPMsg msg;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = NULL;

	if (pCapWnd != NULL)
	{
		// Get current window pointer.
		pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
		if(pStudyWnd != NULL)
			pStudyWnd->DIsableImageWnd();
	}

	if (m_pSeries != NULL)
	{
		if (m_pSeries->m_SeriesContent.m_strSeriesDesc == L"STITCHING")
			return ;

		CImageObject* pIO = m_pSeries->GetImageObject(0);
		if (pIO->m_pUniImage->m_nOriHeight > 4500) // consider as stitching object.
		{
			return;
		}

		if (m_pSeries->m_SeriesContent.m_bLoadedFromDCM == TRUE)
		{
			CImageObject* pIO = m_pSeries->GetImageObject(0);
			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL && pIO->m_bDCMLoadFail == FALSE)
				//if (pIO->m_pUniImage != NULL && pIO->m_pUniImage->m_pImageDes != NULL)
				{
					//pIO->m_pUniImage->DeleteImage();
					//delete pIO->m_pUniImage;
					if (pIO->m_pUniImage->IsCrop() == TRUE)
					{
						AfxMessageBox(L"Cropped Image cannot be processed");
						return;
					}

					CUniImage* pImageTemp = pIO->m_pUniImage;
					pIO->m_pUniImage = NULL;

					pIO->m_pUniImage = new CUniImage;
					CExamLoader* pEL = CExamLoader::GetInstance();

					CString strFullPath, strFilename, strFilenameOnly;

					strFullPath = pIO->m_ObjectContent.m_strFullPath;

					strFilename = pIO->m_ObjectContent.m_strFilename;

					strFilenameOnly = strFilename.Left(strFilename.GetLength() - 4);

					strFilename = strFilenameOnly + L"_O.dcm";

					BOOL bLoaded = FALSE;

					if (pStudyWnd->m_pStudy != NULL)
						bLoaded = pEL->LoadImageObject(pStudyWnd->m_pStudy, pIO, strFullPath + strFilename, TRUE);
					else
						bLoaded = pEL->ReLoadImageObject(pIO, strFullPath + strFilename, TRUE);

					if (bLoaded == FALSE)
					{
						AfxMessageBox(L"There is no Original File to process");
						return;
					}
					//////////////////////////////////////////////////////////////////////
					// Keep Current Info in DCM.
					CString strValue;
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SeriesDescription, EVR_LO, m_pSeries->m_SeriesContent.m_strSeriesDesc);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_PatientPosition, EVR_PN, m_pSeries->m_SeriesContent.m_strSeriesDesc);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_BodyPartExamined, EVR_CS, m_pSeries->m_SeriesContent.m_strSeriesDesc);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SeriesInstanceUID, EVR_UI, m_pSeries->m_SeriesContent.m_strSeriesInstanceUID);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SOPInstanceUID, EVR_UI, pIO->m_ObjectContent.m_strSOPInstanceUID);
					strValue.Format(L"%d", m_pSeries->m_SeriesContent.m_nSeriesNo);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_SeriesNumber, EVR_IS, strValue);
					strValue.Format(L"%d", pIO->m_ObjectContent.m_nImageNo);
					pIO->m_pUniImage->ReplaceTagValueInDSet(DCM_InstanceNumber, EVR_IS, strValue);
					//////////////////////////////////////////////////////////////////////

					///////////////////////////////////////////////////////////////////
					int nSeriesCount = pStudyWnd->m_pStudy->GetSeriesNum();
					for (int i = 0; i < nSeriesCount; i++)
					{
						CSeriesWnd* pSeriesWnd = pStudyWnd->GetSeriesWnd(i);
						if (pSeriesWnd != NULL)
						{
							for(int j= 0; j < pImageTemp->m_vImgHist.size(); j++)
							{
								pIO->m_pUniImage->m_vImgHist.push_back(pImageTemp->m_vImgHist[j]);
								pIO->m_pUniImage->m_nOriWidth = pImageTemp->m_nOriWidth;
								pIO->m_pUniImage->m_nOriHeight = pImageTemp->m_nOriHeight;
							}
							pSeriesWnd->ReplaceUniImage(pImageTemp, pIO->m_pUniImage, TRUE);
							if (pSeriesWnd->m_pSeries == m_pSeries)
							{
								CImageWnd* pImageWnd = pSeriesWnd->GetImageWnd(0);
								pImageWnd->SetUniImagePointer(pIO->m_pUniImage);
							}
						}
					}
					///////////////////////////////////////////////////////////////////

					m_pSeries->RunFirstImageProcessing(pIO->m_pUniImage);

					pIO->m_pUniImage->CreateRawBackup();

				}
			}
			//return;
		}
		//msg = BuildMsg(IP_BILATERAL);
		//m_pSeries->SetIPMsg(IP_BILATERAL, msg);


		msg = BuildMsg(IP_RESCALE);
		m_pSeries->SetIPMsg(IP_RESCALE, msg);

		msg = BuildMsg(IP_GRID_REMOVE);
		m_pSeries->SetIPMsg(IP_GRID_REMOVE, msg);

		msg = BuildMsg(IP_MEDIAN_BLUR);
		m_pSeries->SetIPMsg(IP_MEDIAN_BLUR, msg);

		msg = BuildMsg(IP_AVERAGE);
		m_pSeries->SetIPMsg(IP_AVERAGE, msg);

		msg = BuildMsg(IP_LOOKUP_TABLE);
		m_pSeries->SetIPMsg(IP_LOOKUP_TABLE, msg);

		msg = BuildMsg(IP_MULTISCALE);
		m_pSeries->SetIPMsg(IP_MULTISCALE, msg);

		msg = BuildMsg(IP_ENHANCE_DRC);
		m_pSeries->SetIPMsg(IP_ENHANCE_DRC, msg);

		msg = BuildMsg(IP_ENHANCE_FREQ_START);
		m_pSeries->SetIPMsg(IP_FFT, msg);

		msg = BuildMsg(IP_ENHANCE_FREQ_END);
		m_pSeries->SetIPMsg(IP_FFT, msg);

		msg = BuildMsg(IP_ENHANCE_GRADIENT);
		m_pSeries->SetIPMsg(IP_FFT, msg);

		msg = BuildMsg(IP_LATITUDE);
		m_pSeries->SetIPMsg(IP_LATITUDE, msg);

		msg = BuildMsg(IP_CONTRAST);
		m_pSeries->SetIPMsg(IP_CONTRAST, msg);

		msg = BuildMsg(IP_CLAHE_DEFAULT);
		m_pSeries->SetIPMsg(IP_CLAHE_DEFAULT, msg);

		msg = BuildMsg(IP_SHARPEN);
		m_pSeries->SetIPMsg(IP_SHARPEN, msg);

		msg = BuildMsg(IP_GAMMA);
		m_pSeries->SetIPMsg(IP_GAMMA, msg);

		msg = BuildMsg(IP_BRIGHTNESS);
		m_pSeries->SetIPMsg(IP_BRIGHTNESS, msg);

		msg = BuildMsg(IP_HISTOGRAM);
		m_pSeries->SetIPMsg(IP_HISTOGRAM, msg);



		if (m_pSeries != NULL)
		{
			CImageObject* pIO = m_pSeries->GetImageObject(0);
			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage->IsCrop() == TRUE)
					{
						AfxMessageBox(L"Cropped Image cannot be processed");
						return;
					}
					CImageProcessing* pIP = m_pSeries->m_pProc->GetIP(IP_HISTOGRAM);
					pIO->m_pUniImage->m_pHist = (CIHistogram*)pIP;
					if (pIO->m_pUniImage->m_pHist != NULL)
					{
						if (pIO->m_pUniImage->m_pHist->m_bUse == TRUE)
						{
							if (m_ckIPMode.GetCheck() == BST_CHECKED)
							{
								pIO->m_pUniImage->DecreaseImageSize(4);
							}

							m_pSeries->RunImageProcessing(pIO->m_pUniImage);

							// KE-01
							//pIO->m_pUniImage->SetAutoWindowWidthLevel(); //KE-01
							pIO->m_pUniImage->RecreateDcmData();
							pIO->m_pUniImage->BuildHistogram(TRUE, DRAW_HISTO_X, DRAW_HISTO_Y);
						}
						else
						{
							if (m_ckIPMode.GetCheck() == BST_CHECKED)
							{
								pIO->m_pUniImage->DecreaseImageSize(4);
							}


							m_pSeries->RunImageProcessing(pIO->m_pUniImage);
							// KE-01
							//pIO->m_pUniImage->SetAutoWindowWidthLevel(); //KE-01
							pIO->m_pUniImage->RecreateDcmData();
						}
					}
				}
			}
		}

	}

	if (pStudyWnd != NULL)
	{
		if (m_pSeries != NULL)
		{
			CImageObject* pIO = m_pSeries->GetImageObject(0);
			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage->m_pImageDes != NULL)
					{
						pIO->m_pUniThumb->DeleteImage();
						pIO->m_pUniThumb->CreateThumbImage();
						ResizeImageByInterpToDest(pIO->m_pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
						if (pIO->m_pUniThumb->m_pImageDes != NULL && (pIO->m_pUniThumb->m_pImageDes->endx > 0 && pIO->m_pUniThumb->m_pImageDes->endy > 0))
						{
							pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
							pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;
							pStudyWnd->UpdateThumbnailImage(m_pSeries);
						}
					}
				}
			}
		}

		//pStudyWnd->UpdateThumbnailStatus(m_pSeries);
		pStudyWnd->RefreshImageWnd();
		pStudyWnd->EnableImageWnd();
	}

	Invalidate(TRUE);
	UpdateHistogram();
}
void CCaptureImageProcessView::ResizeImageByInterpToDest(imgdes *image, imgdes*timage)
{
	//imgdes timage;
	int dx, dy, rcode, pct = 10; // 50% reduction
	int mode = RESIZEBILINEAR; // Bilinear interpolation

	// Allocate space for the new DIB
	if (image != NULL && image->ibuff != NULL)
	{
		dx = (int)(((long)(image->endx - image->stx + 1)) * pct / 100);
		dy = (int)(((long)(image->endy - image->sty + 1)) * pct / 100);

		if ((rcode = allocimage(timage, dx, dy,
			image->bmh->biBitCount)) == NO_ERROR) {
			// Resize Image into timage
			if ((rcode = resizeex(image, timage, mode)) == NO_ERROR) {
				;
			}
			else // Error in resizing image, release timage memory
			{
				freeimage(timage);
				timage = NULL;
			}
		}
	}
}


void CCaptureImageProcessView::OnBtnSave()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_pSeries != NULL)
	{
		CString strProc = m_pSeries->m_pProc->m_strProcName;
		if (strProc.GetLength() > 0)
		{
			if (UpdateImageProcessingParameters(strProc) == FALSE)
			{
				// ask to create new IP List.
				if (AfxMessageBox(L"Would you like to register new Image processing alias?", MB_OKCANCEL) == IDOK)
				{
					CRegisterIPDlg dlg;
					if (dlg.DoModal() == IDOK)
					{
						RegisterImageProcessingParameters(dlg.m_strAlias, strProc);
					}
				}
			}
		}
	}
}

CIPMsg CCaptureImageProcessView::BuildMsg(int nType)
{
	CIPMsg msg;
	if(m_pProc!=NULL)
		msg.m_strProc = m_pProc->m_strProcName;
	CString strTrace;

	UpdateControlPos();
	switch (nType)
	{
	case IP_BRIGHTNESS:
		msg.m_nType = nType;
		if (m_ckUseBrightness.GetCheck() == BST_CHECKED) msg.m_bUse = TRUE;
		else msg.m_bUse = FALSE;
		msg.m_dBrightness = m_nBrightness;
		break;
	case IP_CONTRAST:
		msg.m_nType = nType;
		if (m_ckUseContrast.GetCheck() == BST_CHECKED) msg.m_bUse = TRUE;
		else msg.m_bUse = FALSE;
		if (m_nContrast > 50)
			msg.m_dContrast = 1.0 + (0.01*(m_nContrast - 50));
		else if (m_nContrast < 50)
			msg.m_dContrast = 1.0 - (0.01*(50 - m_nContrast));
		else
			msg.m_dContrast = 1.0;
		strTrace.Format(L"CCaptureImageProcessView::BuildMsg::IP_RESCALE::(RescalePoint) : (%f)\n", msg.m_dContrast);
		UniTrace(strTrace);
		//msg.m_dContrast = (double) (m_nContrast / 50.0);
		break;
	case IP_GAMMA:
		msg.m_nType = nType;
		if (m_ckUseGamma.GetCheck() == BST_CHECKED) msg.m_bUse = TRUE;
		else msg.m_bUse = FALSE;
		msg.m_nGammaPoint = m_nGamma;
		break;
	case IP_RESCALE:
		msg.m_nType = nType;
		//m_nRescale = m_scRescale.GetScrollPos();
		if (m_ckUseRescale.GetCheck() == BST_CHECKED) msg.m_bUse = TRUE;
		else msg.m_bUse = FALSE;
		msg.m_nRescalePoint = m_nRescale;
		strTrace.Format(L"CCaptureImageProcessView::BuildMsg::IP_RESCALE::(RescalePoint) : (%d)\n", m_nRescale);
		UniTrace(strTrace);

		if (m_ckUseMask.GetCheck() == BST_CHECKED) msg.m_nMask = m_nMask;
		else msg.m_nMask = 0;

		break;
	case IP_MULTISCALE:
		msg.m_nType = nType;
		if (m_ckUseMSE.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nMultiscalePoint = m_nMSE;
		strTrace.Format(L"CCaptureImageProcessView::BuildMsg::IP_MULTISCALE::(m_nMultiscalePoint) : (%d)\n", m_nMSE);
		UniTrace(strTrace);
		msg.m_nMultiscaleDepth = m_nSpinValueMSE;
		break;
	case IP_GRID_REMOVE:
		msg.m_nType = nType;
		(m_ckUseGrid.GetCheck() == BST_CHECKED) ? msg.m_bUse = TRUE : msg.m_bUse = FALSE;
		(m_ckUseGrid.GetCheck() == BST_CHECKED) ? msg.m_bUseGrid = TRUE : msg.m_bUseGrid = FALSE;
		msg.m_strProc = m_pProc->m_strProcName;
		m_cbGridType.GetLBText(m_cbGridType.GetCurSel(), msg.m_strGridAlias);
		break;
	case IP_ENHANCE_FREQ_START:
	case IP_ENHANCE_FREQ_END:
	case IP_ENHANCE_GRADIENT:
	case IP_FFT:
		msg.m_nType = IP_FFT;
		
		(m_ckUseFreqEn.GetCheck() == BST_CHECKED)? msg.m_bUse = TRUE : msg.m_bUse = FALSE;
		(m_ckUseGrid.GetCheck() == BST_CHECKED) ? msg.m_bUseGrid = TRUE : msg.m_bUseGrid = FALSE;
		
		msg.m_strProc = m_pProc->m_strProcName;
		m_cbGridType.GetLBText(m_cbGridType.GetCurSel(), msg.m_strGridAlias);
		msg.m_nFreqStart = m_nFreqStart;
		msg.m_nFreqEnd = m_nFreqEnd;
		msg.m_nGradientN = m_nGradient;
		msg.m_nBandPassReject = m_nBandPassReject;
		break;
	case IP_ENHANCE_DRC: // T Scale
		msg.m_nType = nType;
		if (m_ckUseDRC.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		//msg.m_nDRCBoxSize = m_nDRC;
		//msg.m_nDRCStrength = m_nSpinValueDRC;
		
		// 200806 Scale Adjustment
		msg.m_nDRCBoxSize = 1 + m_nDRC;
		msg.m_nDRCStrength = m_nSpinValueDRC; 
		break;
	//case IP_ENHANCE_FREQ_START:
	//	break;
	//case IP_ENHANCE_FREQ_END:
	//	break;
	//case IP_ENHANCE_GRADIENT:
	//	break;
	case IP_AVERAGE:
	case IP_GAUSSIAN_BLUR:
		msg.m_nType = nType;
		if (m_ckUseAverage.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nBoxSize = m_nAverage;
		break;
	case IP_LOOKUP_TABLE:
		msg.m_nType = nType;
		if (m_ckUseLatitude.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		if (m_cbLookupTable.GetCurSel() == 0)
		{
			msg.m_nLookupType = 11;
		}
		else if (m_cbLookupTable.GetCurSel() == 1)
		{
			msg.m_nLookupType = 22;
		}
		msg.m_dGradient = m_nLatitude;
		msg.m_nShiftLK = m_nShiftLK - 50; // Lookup Table Get this information
		break;
	case IP_MEDIAN_BLUR:
		msg.m_nType = nType;
		if (m_ckUseMedian.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		if (m_nMedian == 1)
		{
			msg.m_nKSize = 3;
		}
		else if (m_nMedian == 2)
		{
			msg.m_nKSize = 5;
		}
		
		break;
	case IP_SHARPEN:
		msg.m_nType = nType;
		if (m_ckUseSharpening.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nSharpening = m_nSharpening;
		msg.m_nSharpenStrength = m_nSharpenStrength;
		break;
	case IP_BILATERAL:
		msg.m_nType = nType;
		if (m_ckUseBilateral.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_dSigmaBilateral = m_nBilateral;
		break;
	case IP_PIXEL_TUNE:
		msg.m_nType = nType;
		break;
	case IP_EDGE_ENHANCE:
		msg.m_nType = nType;
		break;
	case IP_LATITUDE:
		msg.m_nType = nType;
		if (m_ckUseLatitude.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_dGradient = m_nLatitude - 50; // Lookup Table Get this information
		break;

	case IP_SHIFT_LOOKUP:
		msg.m_nType = nType;
		if (m_ckUseShiftLookup.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nShiftLK = m_nShiftLK-50; // Lookup Table Get this information
		break;
	case IP_CLAHE_DEFAULT:
		msg.m_nType = nType;
		if (m_ckUseClahe.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nClahe = m_nClahe;
		msg.m_nClaheBox = m_nClaheBox;
		break;
	case IP_HISTOGRAM:
		msg.m_nType = nType;
		if (m_ckUseHistThreshold.GetCheck() == BST_CHECKED)
		{
			msg.m_bUse = TRUE;
		}
		else
		{
			msg.m_bUse = FALSE;
		}
		msg.m_nThreshold = m_nHistThreshold;
		break;
	defaut:
		break;
	}

	return msg;
}

void CCaptureImageProcessView::OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	
	if (pScrollBar)
	{
		if (pScrollBar == &m_scBilateral)
		{
			SetBilateralScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scMedian)
		{
			SetMedianScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scAverage)
		{
			SetAverageScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scDRC)
		{
			SetDRCScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scFreqStart)
		{
			SetFreqStartScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scFreqEnd)
		{
			SetFreqEndScrollInfo(nSBCode, nPos, pScrollBar);

		}
		else if (pScrollBar == &m_scGradient)
		{
			SetGradientScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scContrast)
		{
			SetContrastScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scLatitude)
		{
			SetLatitudeScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scClahe)
		{
			SetCLAHEScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scSharpening)
		{
			SetSharpeningScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scGamma)
		{
			SetGammaScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scHistThreshold)
		{
			SetHistThresholdScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scShiftLookup)
		{
			SetShiftLookupScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scRescale)
		{
			SetRescaleScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scMSE)
		{
			SetMSEScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scBrightness)
		{
			SetBrightnessScrollInfo(nSBCode, nPos, pScrollBar);
		}
		else if (pScrollBar == &m_scMask)
		{
			SetMaskScrollInfo(nSBCode, nPos, pScrollBar);
		}
	}
	CFormView::OnHScroll(nSBCode, nPos, pScrollBar);
}

void CCaptureImageProcessView::SetBilateralScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_BILATERAL) scrinfo.nPos = SC_MAX_BILATERAL;
		else if (scrinfo.nPos < SC_MIN_BILATERAL) scrinfo.nPos = SC_MIN_BILATERAL;
		m_nBilateral = scrinfo.nPos;

		SetScrollTooltip(IP_BILATERAL, m_nBilateral, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);
	}
}
void CCaptureImageProcessView::SetMedianScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_MEDIAN) scrinfo.nPos = SC_MAX_MEDIAN;
		else if (scrinfo.nPos < SC_MIN_MEDIAN) scrinfo.nPos = SC_MIN_MEDIAN;
		m_nMedian = scrinfo.nPos;

		SetScrollTooltip(IP_MEDIAN_BLUR, m_nMedian, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);
	}
}
void CCaptureImageProcessView::SetAverageScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_AVERAGE) scrinfo.nPos = SC_MAX_AVERAGE;
		else if (scrinfo.nPos < SC_MIN_AVERAGE) scrinfo.nPos = SC_MIN_AVERAGE;
		m_nAverage = scrinfo.nPos;

		SetScrollTooltip(IP_AVERAGE, m_nAverage, 0);
		pScrollBar->SetScrollPos(scrinfo.nPos);
		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetMaskScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > 49) scrinfo.nPos = 50;
		else if (scrinfo.nPos < 20) scrinfo.nPos = 20;

		if (m_ckUseMask.GetCheck() == BST_CHECKED) m_nMask = scrinfo.nPos;
		else m_nMask = 0;

		SetScrollTooltip(IP_MASK, m_nMask, 0);
		pScrollBar->SetScrollPos(scrinfo.nPos);
		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetDRCScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_DRC_BOX) scrinfo.nPos = SC_MAX_DRC_BOX;
		else if (scrinfo.nPos < SC_MIN_DRC_BOX) scrinfo.nPos = SC_MIN_DRC_BOX;
		m_nDRC = scrinfo.nPos;

		SetScrollTooltip(IP_ENHANCE_DRC, m_nDRC, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetFreqStartScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 10;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 10;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_FREQ_START) scrinfo.nPos = SC_MAX_FREQ_START;
		else if (scrinfo.nPos < SC_MIN_FREQ_START+2) scrinfo.nPos = SC_MIN_FREQ_START+2;
		m_nFreqStart = scrinfo.nPos;

		//if (m_nFreqStart >= m_nFreqEnd)
		//	m_nFreqStart = m_nFreqEnd - 2;

		SetScrollTooltip(IP_ENHANCE_FREQ_START, m_nFreqStart, 0);
		pScrollBar->SetScrollPos(m_nFreqStart);
		//pScrollBar->SetScrollPos(scrinfo.nPos);
		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetFreqEndScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_FREQ_END) scrinfo.nPos = SC_MAX_FREQ_END;
		else if (scrinfo.nPos < SC_MIN_FREQ_END) scrinfo.nPos = SC_MIN_FREQ_END;
		m_nFreqEnd = scrinfo.nPos;

		//if (m_nFreqEnd <= m_nFreqStart)
		//	m_nFreqEnd = m_nFreqStart + 2;

		SetScrollTooltip(IP_ENHANCE_FREQ_END, m_nFreqEnd, 0);
		pScrollBar->SetScrollPos(m_nFreqEnd);
		//pScrollBar->SetScrollPos(scrinfo.nPos);
		ApplyIPMode();
	}
}

void CCaptureImageProcessView::SetGradientScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_GRADIENT) scrinfo.nPos = SC_MAX_GRADIENT;
		else if (scrinfo.nPos < SC_MIN_GRADIENT) scrinfo.nPos = SC_MIN_GRADIENT;
		m_nGradient = scrinfo.nPos;

		SetScrollTooltip(IP_ENHANCE_GRADIENT, m_nGradient, 0);
		
		pScrollBar->SetScrollPos(scrinfo.nPos);
		ApplyIPMode();
	}
}

void CCaptureImageProcessView::SetContrastScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
			{
			case SB_THUMBTRACK:
				scrinfo.nPos = scrinfo.nTrackPos;
				strPos.Format(L"THUMB TRACK : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				break;
			case SB_LINELEFT:
				scrinfo.nPos -= 1;
				strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				break;
			case SB_LINERIGHT:
				scrinfo.nPos += 1;
				strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				break;
			case SB_PAGELEFT:
				scrinfo.nPos -= 5;
				strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				break;
			case SB_PAGERIGHT:
				scrinfo.nPos += 5;
				strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				break;
			case SB_THUMBPOSITION:
				scrinfo.nPos = scrinfo.nTrackPos;
				strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
				UniTrace(strPos);
				bThumbPos = TRUE;
				break;
			default:
				break;
			}
		if (scrinfo.nPos > SC_MAX_CONTRAST) scrinfo.nPos = SC_MAX_CONTRAST;
		else if (scrinfo.nPos < SC_MIN_CONTRAST) scrinfo.nPos = SC_MIN_CONTRAST;

		m_nContrast = scrinfo.nPos;

		double dUpdate = 0.0;
		if (m_nContrast > 50)
			dUpdate = 1.0 + (0.01*(m_nContrast - 50));
		else if (m_nContrast < 50)
			dUpdate = 1.0 - (0.01*(50 - m_nContrast));
		else
			dUpdate = 1.0;

		SetScrollTooltip(IP_CONTRAST, dUpdate, 2);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
	//if (bThumbPos == TRUE)
	//{
	//	OnBtnApply();
	//}
}

void CCaptureImageProcessView::SetLatitudeScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_LATITUDE) scrinfo.nPos = SC_MAX_LATITUDE;
		else if (scrinfo.nPos < SC_MIN_LATITUDE) scrinfo.nPos = SC_MIN_LATITUDE;
		m_nLatitude = scrinfo.nPos;
		int nLatitude = m_nLatitude - 50;
		SetScrollTooltip(IP_LATITUDE, nLatitude, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}

void CCaptureImageProcessView::SetCLAHEScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_CLAHE) scrinfo.nPos = SC_MAX_CLAHE;
		else if (scrinfo.nPos < SC_MIN_CLAHE) scrinfo.nPos = SC_MIN_CLAHE;
		m_nClahe = scrinfo.nPos;

		SetScrollTooltip(IP_CLAHE_DEFAULT, m_nClahe, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetSharpeningScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_SHARPENING) scrinfo.nPos = SC_MAX_SHARPENING;
		else if (scrinfo.nPos < SC_MIN_SHARPENING) scrinfo.nPos = SC_MIN_SHARPENING;
		m_nSharpening = scrinfo.nPos;

		SetScrollTooltip(IP_SHARPEN, m_nSharpening, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}

void CCaptureImageProcessView::SetGammaScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_GAMMA) scrinfo.nPos = SC_MAX_GAMMA;
		else if (scrinfo.nPos < SC_MIN_GAMMA) scrinfo.nPos = SC_MIN_GAMMA;
		m_nGamma = scrinfo.nPos;

		double dGamma[101], dGammaValue = 0;	int j = 0;
		for (int i = 50; i < 101; i++)
		{
			dGamma[i] = 1.0 + (0.015* (i - 50));
			dGamma[50 - j++] = 1.0 / dGamma[i];
		}
		if (m_nGamma > 50)
			dGammaValue = dGamma[m_nGamma];
		else if (m_nGamma == 50)
			dGammaValue = 1.0;
		else
			dGammaValue = dGamma[m_nGamma];

		SetScrollTooltip(IP_GAMMA, dGammaValue, 2);

		pScrollBar->SetScrollPos(scrinfo.nPos);
	}
	ApplyIPMode();
}

void CCaptureImageProcessView::SetHistThresholdScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_HIST_THRESHOLD) scrinfo.nPos = SC_MAX_HIST_THRESHOLD;
		else if (scrinfo.nPos < SC_MIN_HIST_THRESHOLD) scrinfo.nPos = SC_MIN_HIST_THRESHOLD;
		m_nHistThreshold = scrinfo.nPos;

		SetScrollTooltip(IP_HIST_THRESHOLD, m_nHistThreshold, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);
	}
	CImageProcessing* pIP = m_pSeries->GetIP(IP_HISTOGRAM);
	if (pIP != NULL)
	{
		CIHistogram* pHisto = (CIHistogram*)pIP;
		pHisto->m_nThreshold = m_nHistThreshold;
		if (m_pCurImage != NULL)
		{
			pHisto->m_nMaxValue = m_pCurImage->m_nMaxValue;
			pHisto->m_nMinValue = m_pCurImage->m_nMinValue;
		}
	}
	CRect rtInvalidate = m_rtHist;
	rtInvalidate.DeflateRect(1, 1, 1, 1);
	InvalidateRect(rtInvalidate, FALSE);
	//if (bThumbPos == TRUE)
	//{
	//	OnBtnApply();
	//}
}

void CCaptureImageProcessView::SetShiftLookupScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_SHIFT_LK) scrinfo.nPos = SC_MAX_SHIFT_LK;
		else if (scrinfo.nPos < SC_MIN_SHIFT_LK) scrinfo.nPos = SC_MIN_SHIFT_LK;
		m_nShiftLK = scrinfo.nPos;

		SetScrollTooltip(IP_SHIFT_LOOKUP, m_nShiftLK - 50, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}

}
void CCaptureImageProcessView::SetRescaleScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_RESCALE) scrinfo.nPos = SC_MAX_RESCALE;
		else if (scrinfo.nPos < SC_MIN_RESCALE) scrinfo.nPos = SC_MIN_RESCALE;

		m_nRescale = scrinfo.nPos;
		
		double dRescale[101], dRescaleValue = 0;	int j = 0;
		for (int i = 50; i < 101; i++)
		{
			dRescale[i] = 1.0 + (0.5* (i - 50));
			dRescale[50 - j++] = 1.0 / dRescale[i];
		}
		if (m_nRescale > 50)
			dRescaleValue = dRescale[m_nRescale];
		else if (m_nRescale == 50)
			dRescaleValue = 1.0;
		else
			dRescaleValue = dRescale[m_nRescale];

		SetScrollTooltip(IP_RESCALE, dRescaleValue, 2);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetMSEScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_RESCALE) scrinfo.nPos = SC_MAX_RESCALE;
		else if (scrinfo.nPos < SC_MIN_RESCALE) scrinfo.nPos = SC_MIN_RESCALE;

		m_nMSE = scrinfo.nPos;

		double dMSE[50], dMSEValue = 0;	int j = 0;
		for (int i = 0; i < 50; i++)
		{
			dMSE[i] = 1.0 + (0.1* i);
		}
		dMSEValue = dMSE[m_nMSE];
		SetScrollTooltip(IP_MULTISCALE, dMSEValue, 2);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}
void CCaptureImageProcessView::SetBrightnessScrollInfo(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar)
{
	CString strPos;
	SCROLLINFO scrinfo;
	BOOL bThumbPos = FALSE;
	if (pScrollBar->GetScrollInfo(&scrinfo))
	{
		switch (nSBCode)
		{
		case SB_THUMBTRACK:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINELEFT:
			scrinfo.nPos -= 1;
			strPos.Format(L"LINE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_LINERIGHT:
			scrinfo.nPos += 1;
			strPos.Format(L"LINE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGELEFT:
			scrinfo.nPos -= 5;
			strPos.Format(L"PAGE LEFT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_PAGERIGHT:
			scrinfo.nPos += 5;
			strPos.Format(L"PAGE RIGHT : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			break;
		case SB_THUMBPOSITION:
			scrinfo.nPos = scrinfo.nTrackPos;
			strPos.Format(L"THUMB POSITION : %d\n", scrinfo.nPos);
			UniTrace(strPos);
			bThumbPos = TRUE;
			break;
		default:
			break;
		}
		if (scrinfo.nPos > SC_MAX_RESCALE) scrinfo.nPos = SC_MAX_RESCALE;
		else if (scrinfo.nPos < SC_MIN_RESCALE) scrinfo.nPos = SC_MIN_RESCALE;

		m_nBrightness = scrinfo.nPos;

	
		int nBrightness[101], nBrightValue = 0, j = 0;

		for (int i = 50; i < 101; i++)
		{
			nBrightness[i] = ((i-50)*100);
			nBrightness[50 - j++] = (nBrightness[i] * -1);
		}
		
		nBrightValue = nBrightness[m_nBrightness];

		SetScrollTooltip(IP_BRIGHTNESS, nBrightValue, 0);

		pScrollBar->SetScrollPos(scrinfo.nPos);

		ApplyIPMode();
	}
}

void CCaptureImageProcessView::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{
	if (m_pSeries != NULL)
	{
		if (m_pSeries->m_pProc != NULL)
		{
			CImageProcessingManager* pIM = m_pSeries->m_pProc->GetIPManager();
			int nSize = pIM->m_vIP.size();
			// Draw Hist first
			for (int i = 0; i < nSize; i++)
			{
				CImageProcessing* pIP = pIM->GetIPbyIndex(i);
				if (pIP->GetIPType() == IP_HISTOGRAM)
				{
					pIP->DrawSpecific(pDC, rtDraw);
					break;
				}
			}
			// Draw others
			for (int i = 0; i < nSize; i++)
			{
				CImageProcessing* pIP = pIM->GetIPbyIndex(i);
				if (pIP->GetIPType() != IP_HISTOGRAM && pIP->GetIPType() > 0)
				{
					pIP->DrawSpecific(pDC, rtDraw);
				}
			} 
		}
	}
}

void CCaptureImageProcessView::ClearImageProcessingBoard()
{
	m_pSeries = NULL;
	m_pCurImage = NULL;

	m_ckUseBilateral.SetCheck(BST_UNCHECKED);
	m_scBilateral.SetScrollPos(1);
	m_nBilateral = 1;

	m_ckUseMedian.SetCheck(BST_UNCHECKED);
	m_scMedian.SetScrollPos(1);
	m_nMedian = 1;

	m_ckUseAverage.SetCheck(BST_UNCHECKED);
	m_scAverage.SetScrollPos(1);
	m_nAverage = 1;

	m_cbLookupTable.SetCurSel(0);

	m_ckUseDRC.SetCheck(BST_UNCHECKED);;
	m_scDRC.SetScrollPos(3);
	m_nDRC = 3;

	
	m_ckUseFreqEn.SetCheck(BST_UNCHECKED);

	m_scFreqStart.SetScrollPos(60);
	m_nFreqStart = 60;

	m_scFreqEnd.SetScrollPos(200);
	m_nFreqEnd = 200;

	//m_ckUse3rd.SetCheck(BST_UNCHECKED);
	m_scGradient.SetScrollPos(2);
	m_nGradient = 2;

	m_ckUseContrast.SetCheck(BST_UNCHECKED);
	m_scContrast.SetScrollPos(50);
	m_nContrast = 50;

	m_ckUseLatitude.SetCheck(BST_UNCHECKED);
	m_scLatitude.SetScrollPos(50);
	m_nLatitude = 50;

	m_ckUseGamma.SetCheck(BST_UNCHECKED);
	m_scGamma.SetScrollPos(50);
	m_nGamma = 50;

	m_ckUseSharpening.SetCheck(BST_UNCHECKED);
	m_scSharpening.SetScrollPos(1);
	m_nSharpening = 1;

	m_ckUseClahe.SetCheck(BST_UNCHECKED);
	m_scClahe.SetScrollPos(1);
	m_nClahe = 1;

	m_ckUseHistThreshold.SetCheck(BST_UNCHECKED);
	m_scHistThreshold.SetScrollPos(1);
	m_nHistThreshold = 1;

	m_ckUseShiftLookup.SetCheck(BST_UNCHECKED);
	m_scShiftLookup.SetScrollPos(50);
	m_nShiftLK = 50;

	Invalidate(TRUE);
}

BOOL CCaptureImageProcessView::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	m_toolTip.RelayEvent(pMsg);
	return CFormView::PreTranslateMessage(pMsg);
}

void CCaptureImageProcessView::SetScrollTooltip(int nType, float fValue, int nDisplayFloatingPoint)
{
	CString strUpdate;
	if (nDisplayFloatingPoint == 0)
	{
		int nValue = fValue;
		strUpdate.Format(L"Value :%d", nValue);
	}
	else if (nDisplayFloatingPoint == 1)
		strUpdate.Format(L"Value :%.01f", fValue);
	else if (nDisplayFloatingPoint == 2)
		strUpdate.Format(L"Value :%.03f", fValue);

	switch (nType)
	{
	case IP_CONTRAST:
		m_toolTip.UpdateTipText(strUpdate, m_scContrast.FromHandle(m_scContrast.GetSafeHwnd()));
		break;
	case IP_MEDIAN_BLUR:
		m_toolTip.UpdateTipText(strUpdate, m_scMedian.FromHandle(m_scMedian.GetSafeHwnd()));
		break;
	case IP_AVERAGE:
		m_toolTip.UpdateTipText(strUpdate, m_scAverage.FromHandle(m_scAverage.GetSafeHwnd()));
		break;
	case IP_LOOKUP_TABLE:
		break;
	case IP_LATITUDE:
		m_toolTip.UpdateTipText(strUpdate, m_scLatitude.FromHandle(m_scLatitude.GetSafeHwnd()));
		break;
	case IP_SHIFT_LOOKUP:
		m_toolTip.UpdateTipText(strUpdate, m_scShiftLookup.FromHandle(m_scShiftLookup.GetSafeHwnd()));
		break;
	case IP_ENHANCE_DRC:
		m_toolTip.UpdateTipText(strUpdate, m_scDRC.FromHandle(m_scDRC.GetSafeHwnd()));
		break;
	case IP_ENHANCE_FREQ_START:
		m_toolTip.UpdateTipText(strUpdate, m_scFreqStart.FromHandle(m_scFreqStart.GetSafeHwnd()));
		break;
	case IP_ENHANCE_FREQ_END:
		m_toolTip.UpdateTipText(strUpdate, m_scFreqEnd.FromHandle(m_scFreqEnd.GetSafeHwnd()));
		break;
	case IP_ENHANCE_GRADIENT:
		m_toolTip.UpdateTipText(strUpdate, m_scGradient.FromHandle(m_scGradient.GetSafeHwnd()));
		break;
	case IP_CLAHE_DEFAULT:
		m_toolTip.UpdateTipText(strUpdate, m_scClahe.FromHandle(m_scClahe.GetSafeHwnd()));
		break;
	case IP_SHARPEN:
		m_toolTip.UpdateTipText(strUpdate, m_scSharpening.FromHandle(m_scSharpening.GetSafeHwnd()));
		break;
	case IP_GAMMA:
		m_toolTip.UpdateTipText(strUpdate, m_scGamma.FromHandle(m_scGamma.GetSafeHwnd()));
		break;
	case IP_RESCALE:
		m_toolTip.UpdateTipText(strUpdate, m_scRescale.FromHandle(m_scRescale.GetSafeHwnd()));
		break;
	case IP_MASK:
		m_toolTip.UpdateTipText(strUpdate, m_scMask.FromHandle(m_scMask.GetSafeHwnd()));
		break;
	case IP_HIST_THRESHOLD:
		m_toolTip.UpdateTipText(strUpdate, m_scHistThreshold.FromHandle(m_scHistThreshold.GetSafeHwnd()));
		break;
	case IP_MULTISCALE:
		m_toolTip.UpdateTipText(strUpdate, m_scMSE.FromHandle(m_scMSE.GetSafeHwnd()));
		break;
	case IP_BRIGHTNESS:
		m_toolTip.UpdateTipText(strUpdate, m_scBrightness.FromHandle(m_scBrightness.GetSafeHwnd()));
		break;

	}
	m_toolTip.Popup();
}

void CCaptureImageProcessView::OnBtnEnhanceConfig()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CSelEnhanceDlg dlg;
	dlg.DoModal();
}


void CCaptureImageProcessView::OnEnChangeEdit3()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CFormView::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
}


void CCaptureImageProcessView::OnBtnFreqEnRefresh()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	
	int nSize = pBox->m_pUserProfile->m_ID.GetSize();
	
	m_cbFreqEnhance.ResetContent();
	
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* pEn = pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(i);
		if (pEn != NULL)
		{
			m_cbFreqEnhance.AddString(pEn->strAlias);
		}
	}
	if (m_pSeries != NULL)
	{
		CIFFT* pFFT = (CIFFT*)m_pSeries->m_pProc->GetIP(IP_FFT);
		if (pFFT != NULL)
		{
			if (pFFT->m_strAlias.GetLength() > 0)
			{
				int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(pFFT->m_strAlias);
				m_cbFreqEnhance.SetCurSel(nIndex);
			}
			else
			{
				int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(L"Default");
				if (nIndex  > -1)
					m_cbFreqEnhance.SetCurSel(nIndex);

			}
		}
	}
	else
	{
		int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(L"Default");
		if (nIndex  > -1)
			m_cbFreqEnhance.SetCurSel(nIndex);
	}
}


void CCaptureImageProcessView::OnSpinDRC(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	
	if (pNMUpDown->iDelta < 0)
	{
		if (m_nSpinValueDRC < 8)
		{
			m_nSpinValueDRC++;
		}
	}
	else
	{
		if (m_nSpinValueDRC > 1)
		{
			m_nSpinValueDRC--;
		}
	}
	SetDlgItemInt(IDC_ED_DRC_STRENGTH, m_nSpinValueDRC);
	*pResult = 0;
}


void CCaptureImageProcessView::OnCkUseBandPass()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_ckUseBandPass.GetCheck() == BST_CHECKED)
	{
		m_nBandPassReject = 1;
	}
	else
	{
		m_nBandPassReject = 0;
	}
	m_ckUseBandReject.SetCheck(BST_UNCHECKED);
}


void CCaptureImageProcessView::OnCkUseBandReject()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (m_ckUseBandReject.GetCheck() == BST_CHECKED)
	{
		m_nBandPassReject = 2;
	}
	else
	{
		m_nBandPassReject = 0;
	}
	m_ckUseBandPass.SetCheck(BST_UNCHECKED);
}

void CCaptureImageProcessView::SetImageProcessingParameters(CString strProc)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp =0;

	CString strTrace;

	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en->IsProcExist(strProc))
		{
			en->strGridAlias.GetLength() > 0 ? m_ckUseGrid.SetCheck(BST_CHECKED) : m_ckUseGrid.SetCheck(BST_CHECKED);
			int nCount = m_cbGridType.GetCount();
			for (int i = 0; i < nCount; i++)
			{
				CString strTemp;
				m_cbGridType.GetLBText(i, strTemp);
				if (strTemp.MakeUpper() == en->strGridAlias.MakeUpper()) m_cbGridType.SetCurSel(i);
			}
			en->bUse[CEnhanceDataSet::USE::GRID] == TRUE ? m_ckUseGrid.SetCheck(BST_CHECKED) : m_ckUseGrid.SetCheck(BST_UNCHECKED);
			
			en->bUse[CEnhanceDataSet::USE::AVE] == TRUE ? m_ckUseAverage.SetCheck(BST_CHECKED) : m_ckUseAverage.SetCheck(BST_UNCHECKED);
			m_scAverage.SetScrollPos(_tstoi(en->strAverage));
			
			m_cbLookupTable.SetCurSel(en->nLKType);

			en->bUse[CEnhanceDataSet::USE::LK] == TRUE ? m_ckUseLatitude.SetCheck(BST_CHECKED) : m_ckUseLatitude.SetCheck(BST_UNCHECKED);
			m_scLatitude.SetScrollPos(_tstoi(en->strLatitude));
			m_scShiftLookup.SetScrollPos(_tstoi(en->strShiftLookup));

			en->bUse[CEnhanceDataSet::USE::DRC] == TRUE ? m_ckUseDRC.SetCheck(BST_CHECKED) : m_ckUseDRC.SetCheck(BST_UNCHECKED);
			m_scDRC.SetScrollPos(_tstoi(en->strDRC));
			m_edDRCStrength.SetWindowTextW((en->strDRCStrength));

			//m_cbFreqEnhance.SetCurSel(0)

			en->bUse[CEnhanceDataSet::USE::FFT] == TRUE ? m_ckUseFreqEn.SetCheck(BST_CHECKED) : m_ckUseFreqEn.SetCheck(BST_UNCHECKED);
			m_scFreqStart.SetScrollPos(_tstoi(en->strFreqStart));
			m_scFreqEnd.SetScrollPos(_tstoi(en->strFreqEnd));
			m_scGradient.SetScrollPos(_tstoi(en->strGradient));

			en->bUse[CEnhanceDataSet::USE::CONTRAST] == TRUE ? m_ckUseContrast.SetCheck(BST_CHECKED) : m_ckUseContrast.SetCheck(BST_UNCHECKED);
			m_scContrast.SetScrollPos(_tstoi(en->strContrast));
			//strTrace.Format(L"CCaptureImageProcessView::SetImageProcessingParameters::(Procedure:CONTRAST Value) : (%s:%s)\n", en->strProc, en->strContrast);
			//UniTrace(strTrace);
			en->bUse[CEnhanceDataSet::USE::GAMMA] == TRUE ? m_ckUseGamma.SetCheck(BST_CHECKED) : m_ckUseGamma.SetCheck(BST_UNCHECKED);
			m_scGamma.SetScrollPos(_tstoi(en->strGamma));
			//strTrace.Format(L"CCaptureImageProcessView::SetImageProcessingParameters::(Procedure:GAMMA Value) : (%s:%s)\n", en->strProc, en->strGamma);
			//UniTrace(strTrace);
			en->bUse[CEnhanceDataSet::USE::CLAHE] == TRUE ? m_ckUseClahe.SetCheck(BST_CHECKED) : m_ckUseClahe.SetCheck(BST_UNCHECKED);
			m_scClahe.SetScrollPos(_tstoi(en->strCLAHE));
			m_edClaheBox.SetWindowTextW(en->strCLAHEBox);

			en->bUse[CEnhanceDataSet::USE::SHARPENING] == TRUE ? m_ckUseSharpening.SetCheck(BST_CHECKED) : m_ckUseSharpening.SetCheck(BST_UNCHECKED);
			m_scSharpening.SetScrollPos(_tstoi(en->strSharpening));
			m_edSharpenStrength.SetWindowTextW((en->strSharpenStrength));
	
			en->bUse[CEnhanceDataSet::USE::RESCALE] == TRUE ? m_ckUseRescale.SetCheck(BST_CHECKED) : m_ckUseRescale.SetCheck(BST_UNCHECKED);
			m_scRescale.SetScrollPos(_tstoi(en->strRescale));

			en->bUse[CEnhanceDataSet::USE::MASK] == TRUE ? m_ckUseMask.SetCheck(BST_CHECKED) : m_ckUseMask.SetCheck(BST_UNCHECKED);
			m_scMask.SetScrollPos(_tstoi(en->strMask));
			//strTrace.Format(L"CCaptureImageProcessView::SetImageProcessingParameters::(Procedure:Rescale Value) : (%s:%s)\n", en->strProc, en->strRescale);
			//UniTrace(strTrace);
			en->bUse[CEnhanceDataSet::USE::MSE] == TRUE ? m_ckUseMSE.SetCheck(BST_CHECKED) : m_ckUseMSE.SetCheck(BST_UNCHECKED);
			m_scMSE.SetScrollPos(_tstoi(en->strMSE));
			m_edMSEDepth.SetWindowTextW(en->strMSEDepth);
			//strTrace.Format(L"CCaptureImageProcessView::SetImageProcessingParameters::(Procedure:MSE Value) : (%s:%s)\n", en->strProc, en->strMSE);
			//UniTrace(strTrace);
			en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] == TRUE ? m_ckUseBrightness.SetCheck(BST_CHECKED) : m_ckUseBrightness.SetCheck(BST_UNCHECKED);
			m_scBrightness.SetScrollPos(_tstoi(en->strBrightness));
			//strTrace.Format(L"CCaptureImageProcessView::SetImageProcessingParameters::(Procedure:BRIGHTNESS Value) : (%s:%s)\n", en->strProc, en->strBrightness);
			//UniTrace(strTrace);

			return;
		}
	}
	// There is no matched procedures, adjust "Default".
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en->IsAliasExist(L"DEFAULT"))
		{
			en->strGridAlias.GetLength() > 0 ? m_ckUseGrid.SetCheck(BST_CHECKED) : m_ckUseGrid.SetCheck(BST_CHECKED);
			int nCount = m_cbGridType.GetCount();
			for (int i = 0; i < nCount; i++)
			{
				CString strTemp;
				m_cbGridType.GetLBText(i, strTemp);
				if (strTemp.MakeUpper() == en->strGridAlias.MakeUpper()) m_cbGridType.SetCurSel(i);
			}
			en->bUse[CEnhanceDataSet::USE::GRID] == TRUE ? m_ckUseGrid.SetCheck(BST_CHECKED) : m_ckUseGrid.SetCheck(BST_UNCHECKED);

			en->bUse[CEnhanceDataSet::USE::AVE] == TRUE ? m_ckUseAverage.SetCheck(BST_CHECKED) : m_ckUseAverage.SetCheck(BST_UNCHECKED);
			m_scAverage.SetScrollPos(_tstoi(en->strAverage));

			m_cbLookupTable.SetCurSel(en->nLKType);

			en->bUse[CEnhanceDataSet::USE::LK] == TRUE ? m_ckUseLatitude.SetCheck(BST_CHECKED) : m_ckUseLatitude.SetCheck(BST_UNCHECKED);
			m_scLatitude.SetScrollPos(_tstoi(en->strLatitude));
			m_scShiftLookup.SetScrollPos(_tstoi(en->strShiftLookup));

			en->bUse[CEnhanceDataSet::USE::DRC] == TRUE ? m_ckUseDRC.SetCheck(BST_CHECKED) : m_ckUseDRC.SetCheck(BST_UNCHECKED);
			m_scDRC.SetScrollPos(_tstoi(en->strDRC));
			m_edDRCStrength.SetWindowTextW((en->strDRCStrength));

			//m_cbFreqEnhance.SetCurSel(0)

			en->bUse[CEnhanceDataSet::USE::FFT] == TRUE ? m_ckUseFreqEn.SetCheck(BST_CHECKED) : m_ckUseFreqEn.SetCheck(BST_UNCHECKED);
			m_scFreqStart.SetScrollPos(_tstoi(en->strFreqStart));
			m_scFreqEnd.SetScrollPos(_tstoi(en->strFreqEnd));
			m_scGradient.SetScrollPos(_tstoi(en->strGradient));

			en->bUse[CEnhanceDataSet::USE::CONTRAST] == TRUE ? m_ckUseContrast.SetCheck(BST_CHECKED) : m_ckUseContrast.SetCheck(BST_UNCHECKED);
			m_scContrast.SetScrollPos(_tstoi(en->strContrast));
			en->bUse[CEnhanceDataSet::USE::GAMMA] == TRUE ? m_ckUseGamma.SetCheck(BST_CHECKED) : m_ckUseGamma.SetCheck(BST_UNCHECKED);
			m_scGamma.SetScrollPos(_tstoi(en->strGamma));
			en->bUse[CEnhanceDataSet::USE::CLAHE] == TRUE ? m_ckUseClahe.SetCheck(BST_CHECKED) : m_ckUseClahe.SetCheck(BST_UNCHECKED);
			m_scClahe.SetScrollPos(_tstoi(en->strCLAHE));
			m_edClaheBox.SetWindowTextW(en->strCLAHEBox);

			en->bUse[CEnhanceDataSet::USE::SHARPENING] == TRUE ? m_ckUseSharpening.SetCheck(BST_CHECKED) : m_ckUseSharpening.SetCheck(BST_UNCHECKED);
			m_scSharpening.SetScrollPos(_tstoi(en->strSharpening));
			m_edSharpenStrength.SetWindowTextW((en->strSharpenStrength));
			en->bUse[CEnhanceDataSet::USE::RESCALE] == TRUE ? m_ckUseRescale.SetCheck(BST_CHECKED) : m_ckUseRescale.SetCheck(BST_UNCHECKED);
			m_scRescale.SetScrollPos(_tstoi(en->strRescale));
			
			en->bUse[CEnhanceDataSet::USE::MASK] == TRUE ? m_ckUseMask.SetCheck(BST_CHECKED) : m_ckUseMask.SetCheck(BST_UNCHECKED);
			m_scMask.SetScrollPos(_tstoi(en->strMask));

			en->bUse[CEnhanceDataSet::USE::MSE] == TRUE ? m_ckUseMSE.SetCheck(BST_CHECKED) : m_ckUseMSE.SetCheck(BST_UNCHECKED);
			m_scMSE.SetScrollPos(_tstoi(en->strMSE));
			m_edMSEDepth.SetWindowTextW(en->strMSEDepth);
			en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] == TRUE ? m_ckUseBrightness.SetCheck(BST_CHECKED) : m_ckUseBrightness.SetCheck(BST_UNCHECKED);
			m_scBrightness.SetScrollPos(_tstoi(en->strBrightness));
			return;
		}
	}
}

BOOL CCaptureImageProcessView::UpdateImageProcessingParameters(CString strProc)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;

	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en->IsProcExist(strProc))
		{
			CString strTemp;
			// GRID
			m_ckUseGrid.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::GRID] = TRUE : en->bUse[CEnhanceDataSet::USE::GRID] = FALSE;
			m_cbGridType.GetLBText(m_cbGridType.GetCurSel(), en->strGridAlias);
			// Rescale
			m_ckUseRescale.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::RESCALE] = TRUE : en->bUse[CEnhanceDataSet::USE::RESCALE] = FALSE;
			strTemp.Format(L"%d", m_nRescale);
			en->strRescale = strTemp;

			m_ckUseMask.GetCheck() == BST_CHECKED  ? en->bUse[CEnhanceDataSet::USE::MASK] = TRUE : en->bUse[CEnhanceDataSet::USE::MASK] = FALSE;
			if (m_nMask < 20) 
				strTemp = L"20";
			else
				strTemp.Format(L"%d", m_nMask);
			
			en->strMask = strTemp;


			// Average
			m_ckUseAverage.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::AVE] = TRUE : en->bUse[CEnhanceDataSet::USE::AVE] = FALSE;
			strTemp.Format(L"%d", m_nAverage);
			en->strAverage = strTemp;
			// CLAHE
			m_ckUseClahe.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::CLAHE] = TRUE : en->bUse[CEnhanceDataSet::USE::CLAHE] = FALSE;
			strTemp.Format(L"%d", m_nClahe);
			en->strCLAHE = strTemp;
			strTemp.Format(L"%d", m_nClaheBox);
			en->strCLAHEBox = strTemp;
			// LOOKUP
			m_ckUseLatitude.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::LK] = TRUE : en->bUse[CEnhanceDataSet::USE::LK] = FALSE;

			if (m_cbLookupTable.GetCurSel() == 0)			en->nLKType == 11;				
			else if (m_cbLookupTable.GetCurSel() == 1)	en->nLKType == 22;

			strTemp.Format(L"%d", m_nLatitude);
			en->strLatitude = strTemp;
			strTemp.Format(L"%d", m_nShiftLK);
			en->strShiftLookup = strTemp;
			// USM (DRC)
			m_ckUseDRC.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::DRC] = TRUE : en->bUse[CEnhanceDataSet::USE::DRC] = FALSE;
			strTemp.Format(L"%d", m_nDRC);
			en->strDRC = strTemp;
			strTemp.Format(L"%d", m_nSpinValueDRC);
			en->strDRCStrength = strTemp;
			// MSE
			m_ckUseMSE.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::MSE] = TRUE : en->bUse[CEnhanceDataSet::USE::MSE] = FALSE;
			strTemp.Format(L"%d", m_nMSE);
			en->strMSE = strTemp;
			strTemp.Format(L"%d", m_nSpinValueMSE);
			en->strMSEDepth = strTemp;
			// FFT
			m_ckUseFreqEn.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::FFT] = TRUE : en->bUse[CEnhanceDataSet::USE::FFT] = FALSE;
			//en->strProc = m_pProc->m_strProcName;
			strTemp.Format(L"%d", m_nFreqStart);
			en->strFreqStart = strTemp;
			strTemp.Format(L"%d", m_nFreqEnd);
			en->strFreqEnd = strTemp;
			strTemp.Format(L"%d", m_nGradient);
			en->strGradient = strTemp;
			// Brightness
			m_ckUseBrightness.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = TRUE : en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = FALSE;
			strTemp.Format(L"%d", m_nBrightness);
			en->strBrightness = strTemp;
			// Contrast
			double dContrast = 1.0;
			m_ckUseContrast.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::CONTRAST] = TRUE : en->bUse[CEnhanceDataSet::USE::CONTRAST] = FALSE;
			if (m_nContrast > 50)
				dContrast = 1.0 + (0.02*(m_nContrast - 50));
			else if (m_nContrast < 50)
				dContrast = 1.0 - (0.02*(50 - m_nContrast));
			else
				dContrast = 1.0;
			//strTemp.Format(L"%.02f", dContrast);
			strTemp.Format(L"%d", m_nContrast);
			en->strContrast = strTemp;
			// Gamma
			m_ckUseGamma.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::GAMMA] = TRUE : en->bUse[CEnhanceDataSet::USE::GAMMA] = FALSE;
			strTemp.Format(L"%d", m_nGamma);
			en->strGamma = strTemp;
			// Sharpening
			m_ckUseSharpening.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::SHARPENING] = TRUE : en->bUse[CEnhanceDataSet::USE::SHARPENING] = FALSE;
			strTemp.Format(L"%d", m_nSharpening);
			en->strSharpening = strTemp;
			strTemp.Format(L"%d", m_nSharpenStrength);
			en->strSharpenStrength = strTemp;
			return TRUE;
		}
	}
	return FALSE;
}

void CCaptureImageProcessView::RegisterImageProcessingParameters(CString strAlias, CString strProc)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size(), nTemp = 0;


	CEnhanceDataSet* en = new CEnhanceDataSet;

	CString strTemp;

	en->strAlias = strAlias;
	en->strProc = strProc;

	// GRID
	m_ckUseGrid.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::GRID] = TRUE : en->bUse[CEnhanceDataSet::USE::GRID] = FALSE;
	m_cbGridType.GetLBText(m_cbGridType.GetCurSel(), en->strGridAlias);
	// Rescale
	m_ckUseRescale.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::RESCALE] = TRUE : en->bUse[CEnhanceDataSet::USE::RESCALE] = FALSE;
	strTemp.Format(L"%d", m_nRescale);
	en->strRescale = strTemp;

	m_ckUseMask.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::MASK] = TRUE : en->bUse[CEnhanceDataSet::USE::MASK] = FALSE;
	if (m_nMask < 20)
		strTemp = L"20";
	else
		strTemp.Format(L"%d", m_nMask);

	en->strMask = strTemp;

	// Average
	m_ckUseAverage.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::AVE] = TRUE : en->bUse[CEnhanceDataSet::USE::AVE] = FALSE;
	strTemp.Format(L"%d", m_nAverage);
	en->strAverage = strTemp;
	// CLAHE
	m_ckUseClahe.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::CLAHE] = TRUE : en->bUse[CEnhanceDataSet::USE::CLAHE] = FALSE;
	strTemp.Format(L"%d", m_nClahe);
	en->strCLAHE = strTemp;
	strTemp.Format(L"%d", m_nClaheBox);
	en->strCLAHEBox = strTemp;
	// LOOKUP
	m_ckUseLatitude.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::LK] = TRUE : en->bUse[CEnhanceDataSet::USE::LK] = FALSE;

	if (m_cbLookupTable.GetCurSel() == 0)			en->nLKType == 11;
	else if (m_cbLookupTable.GetCurSel() == 1)	en->nLKType == 22;

	strTemp.Format(L"%d", m_nLatitude);
	en->strLatitude = strTemp;
	strTemp.Format(L"%d", m_nShiftLK);
	en->strShiftLookup = strTemp;
	// USM (DRC)
	m_ckUseDRC.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::DRC] = TRUE : en->bUse[CEnhanceDataSet::USE::DRC] = FALSE;
	strTemp.Format(L"%d", m_nDRC);
	en->strDRC = strTemp;
	strTemp.Format(L"%d", m_nSpinValueDRC);
	en->strDRCStrength = strTemp;
	// MSE
	m_ckUseMSE.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::MSE] = TRUE : en->bUse[CEnhanceDataSet::USE::MSE] = FALSE;
	strTemp.Format(L"%d", m_nMSE);
	en->strMSE = strTemp;
	strTemp.Format(L"%d", m_nSpinValueMSE);
	en->strMSEDepth = strTemp;
	// FFT
	m_ckUseFreqEn.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::FFT] = TRUE : en->bUse[CEnhanceDataSet::USE::FFT] = FALSE;
	//en->strProc = m_pProc->m_strProcName;
	strTemp.Format(L"%d", m_nFreqStart);
	en->strFreqStart = strTemp;
	strTemp.Format(L"%d", m_nFreqEnd);
	en->strFreqEnd = strTemp;
	strTemp.Format(L"%d", m_nGradient);
	en->strGradient = strTemp;

	en->strWidth = pBox->GetCurrentDetector()->m_strCol;
	en->strHeight = pBox->GetCurrentDetector()->m_strRow;

	// Brightness
	m_ckUseBrightness.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = TRUE : en->bUse[CEnhanceDataSet::USE::BRIGHTNESS] = FALSE;
	strTemp.Format(L"%d", m_nBrightness);
	en->strBrightness = strTemp;
	// Contrast
	double dContrast = 1.0;
	m_ckUseContrast.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::CONTRAST] = TRUE : en->bUse[CEnhanceDataSet::USE::CONTRAST] = FALSE;
	if (m_nContrast > 50)
		dContrast = 1.0 + (0.02*(m_nContrast - 50));
	else if (m_nContrast < 50)
		dContrast = 1.0 - (0.02*(50 - m_nContrast));
	else
		dContrast = 1.0;
	//strTemp.Format(L"%.02f", dContrast);
	strTemp.Format(L"%d", m_nContrast);
	en->strContrast = strTemp;
	// Gamma
	m_ckUseGamma.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::GAMMA] = TRUE : en->bUse[CEnhanceDataSet::USE::GAMMA] = FALSE;
	strTemp.Format(L"%d", m_nGamma);
	en->strGamma = strTemp;
	// Sharpening
	m_ckUseSharpening.GetCheck() == BST_CHECKED ? en->bUse[CEnhanceDataSet::USE::SHARPENING] = TRUE : en->bUse[CEnhanceDataSet::USE::SHARPENING] = FALSE;
	strTemp.Format(L"%d", m_nSharpening);
	en->strSharpening = strTemp;
	strTemp.Format(L"%d", m_nSharpenStrength);
	en->strSharpenStrength = strTemp;

	pBox->m_pUserProfile->m_ID.m_vIEnhance.push_back(en);

}

void CCaptureImageProcessView::OnSpinMseDepth(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (pNMUpDown->iDelta < 0)
	{
		if (m_nSpinValueMSE < 11)
		{
			m_nSpinValueMSE++;
		}
	}
	else
	{
		if (m_nSpinValueMSE > 2)
		{
			m_nSpinValueMSE--;
		}
	}
	SetDlgItemInt(IDC_ED_MSE_DEPTH, m_nSpinValueMSE);
	*pResult = 0;
}
void CCaptureImageProcessView::UpdateControlPos()
{
	CString strTemp;
	m_nDRC = m_scDRC.GetScrollPos();
	m_nFreqStart = m_scFreqStart.GetScrollPos();
	m_nFreqEnd = m_scFreqEnd.GetScrollPos();
	m_nGradient = m_scGradient.GetScrollPos();

	m_nAverage = m_scAverage.GetScrollPos();
	
	m_nClahe = m_scClahe.GetScrollPos();
	m_nContrast = m_scContrast.GetScrollPos();

	m_nGamma = m_scGamma.GetScrollPos();
	m_nLatitude = m_scLatitude.GetScrollPos();
	
	m_nSharpening = m_scSharpening.GetScrollPos();
	m_edSharpenStrength.GetWindowTextW(strTemp);
	m_nSharpenStrength = _tstoi(strTemp);

	m_nHistThreshold = m_scHistThreshold.GetScrollPos();
	m_nShiftLK = m_scShiftLookup.GetScrollPos();
	m_nRescale = m_scRescale.GetScrollPos();
	m_nMSE = m_scMSE.GetScrollPos();
	m_nBrightness = m_scBrightness.GetScrollPos();


	m_edMSEDepth.GetWindowTextW(strTemp);
	m_nSpinValueMSE = _tstoi(strTemp);
	m_edDRCStrength.GetWindowTextW(strTemp);
	m_nSpinValueDRC = _tstoi(strTemp);
}

void CCaptureImageProcessView::ApplyIPMode()
{
	if (m_ckIPMode.GetCheck() == BST_CHECKED)
	{
		OnBtnApply();
	}
}

void CCaptureImageProcessView::OnSpinSharpenStrength(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	if (pNMUpDown->iDelta < 0)
	{
		if (m_nSharpenStrength < 10)
		{
			m_nSharpenStrength++;
		}
	}
	else
	{
		if (m_nSharpenStrength > 1)
		{
			m_nSharpenStrength--;
		}
	}
	SetDlgItemInt(IDC_ED_SHARPEN_STRENGTH, m_nSharpenStrength);
	*pResult = 0;
}


void CCaptureImageProcessView::OnSpinClaheBox(NMHDR *pNMHDR, LRESULT *pResult)
{
	LPNMUPDOWN pNMUpDown = reinterpret_cast<LPNMUPDOWN>(pNMHDR);
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	int nTemp = m_nClaheBox;
	if (pNMUpDown->iDelta < 0)
	{
		if (m_nClaheBox < 10)
		{
			m_nClaheBox++;
		}
	}
	else
	{
		if (m_nClaheBox > 1)
		{
			m_nClaheBox--;
		}
	}
	SetDlgItemInt(IDC_ED_CLAHE_BOX, m_nClaheBox);

	*pResult = 0;
}


void CCaptureImageProcessView::OnBtnLoad()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance(); 
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	if (pCapWnd != NULL)
	{
		pCapWnd->m_pToolWnd->Reset();
		Sleep(200);
		OnBtnApply();

		m_btnApply.EnableWindow(TRUE);
		m_btnSave.EnableWindow(TRUE);
	}
}

void CCaptureImageProcessView::DisableBtn()
{
	m_btnApply.EnableWindow(FALSE);
	m_btnSave.EnableWindow(FALSE);
}
void CCaptureImageProcessView::EnableBtn()
{
	m_btnApply.EnableWindow(TRUE);
	m_btnSave.EnableWindow(TRUE);
}
