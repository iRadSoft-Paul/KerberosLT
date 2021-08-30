// ConfigAnnotDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ConfigAnnotDlg.h"
#include "afxdialogex.h"
#include "definition.h"
#include "UniDataBox.h"
#include "UserProfile.h"
// CConfigAnnotDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CConfigAnnotDlg, CDialogEx)

CConfigAnnotDlg::CConfigAnnotDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CONFIG_ANNOT, pParent)
{
	m_nFontHeight = 18;
	m_strFontName = L"Tahoma";
	//m_Font.CreateFont(m_nFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
}

CConfigAnnotDlg::~CConfigAnnotDlg()
{
}

void CConfigAnnotDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CFG_MEASURE_LINE, m_cfgMeasureLine);
	DDX_Control(pDX, IDC_CFG_MEASURE_FONT, m_cfgMeasureFont);
	DDX_Control(pDX, IDC_CFG_MEASURE_FONT_ED, m_cfgMeasureFontEdit);
	DDX_Control(pDX, IDC_CFG_MEASURE_LINE_ED, m_cfgMeasureLineEdit);
	DDX_Control(pDX, IDC_CFG_LINE_FONT, m_cfgLineFont);
	DDX_Control(pDX, IDC_CFG_LINE_FONT_ED, m_cfgLineFontEdit);
	DDX_Control(pDX, IDC_CFG_LINE_LINE, m_cfgLineLine);
	DDX_Control(pDX, IDC_CFG_LINE_LINE_ED, m_cfgLineLineEdit);
	DDX_Control(pDX, IDC_CFG_ANGLE_FONT, m_cfgAngleFont);
	DDX_Control(pDX, IDC_CFG_ANGLE_FONT_ED, m_cfgAngleFontEdit);
	DDX_Control(pDX, IDC_CFG_ANGLE_LINE, m_cfgAngleLine);
	DDX_Control(pDX, IDC_CFG_ANGLE_LINE_ED, m_cfgAngleLineEdit);
	DDX_Control(pDX, IDC_CFG_ARROW_FONT, m_cfgArrowFont);
	DDX_Control(pDX, IDC_CFG_ARROW_FONT_ED, m_cfgArrowFontEdit);
	DDX_Control(pDX, IDC_CFG_ARROW_LINE, m_cfgArrowLine);
	DDX_Control(pDX, IDC_CFG_ARROW_LINE_ED, m_cfgArrowLineEdit);
	DDX_Control(pDX, IDC_CFG_ELLIPSE_FONT, m_cfgEllipseFont);
	DDX_Control(pDX, IDC_CFG_ELLIPSE_FONT_ED, m_cfgEllipseFontEdit);
	DDX_Control(pDX, IDC_CFG_ELLIPSE_LINE, m_cfgEllipseLine);
	DDX_Control(pDX, IDC_CFG_ELLIPSE_LINE_ED, m_cfgEllipseLineEdit);
	DDX_Control(pDX, IDC_CFG_POLY_FONT, m_cfgPolyFont);
	DDX_Control(pDX, IDC_CFG_POLY_FONT_ED, m_cfgPolyFontEdit);
	DDX_Control(pDX, IDC_CFG_POLY_LINE, m_cfgPolyLine);
	DDX_Control(pDX, IDC_CFG_POLY_LINE_ED, m_cfgPolyLineEdit);
	DDX_Control(pDX, IDC_CFG_RECT_FONT, m_cfgRectFont);
	DDX_Control(pDX, IDC_CFG_RECT_FONT_ED, m_cfgRectFontEdit);
	DDX_Control(pDX, IDC_CFG_RECT_LINE, m_cfgRectLine);
	DDX_Control(pDX, IDC_CFG_RECT_LINE_ED, m_cfgRectLineEdit);
}


BEGIN_MESSAGE_MAP(CConfigAnnotDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CConfigAnnotDlg 메시지 처리기입니다.
void CConfigAnnotDlg::Set()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CConfigAnnotData* pAnnotD = NULL;
	pAnnotD = &pBox->m_pUserProfile->m_AD;
	if (pAnnotD != NULL)
	{
		pAnnotD->m_configAngle.m_crFont = m_cfgAngleFont.GetColor();
		pAnnotD->m_configAngle.m_crPen = m_cfgAngleLine.GetColor();
		pAnnotD->m_configArrow.m_crFont = m_cfgArrowFont.GetColor();
		pAnnotD->m_configArrow.m_crPen = m_cfgArrowLine.GetColor();
		pAnnotD->m_configEllipse.m_crFont = m_cfgEllipseFont.GetColor();
		pAnnotD->m_configEllipse.m_crPen = m_cfgEllipseLine.GetColor();
		pAnnotD->m_configLine.m_crFont = m_cfgLineFont.GetColor();
		pAnnotD->m_configLine.m_crPen = m_cfgLineLine.GetColor();
		pAnnotD->m_configMeasure.m_crFont = m_cfgMeasureFont.GetColor();
		pAnnotD->m_configMeasure.m_crPen = m_cfgMeasureLine.GetColor();
		pAnnotD->m_configPolygon.m_crFont = m_cfgPolyFont.GetColor();
		pAnnotD->m_configPolygon.m_crPen = m_cfgPolyLine.GetColor();
		pAnnotD->m_configRect.m_crFont = m_cfgRectFont.GetColor();
		pAnnotD->m_configRect.m_crPen = m_cfgRectLine.GetColor();

		//m_cfgMeasureFontEdit;
		//m_cfgMeasureLineEdit;
		//
		//m_cfgLineFontEdit;
		//m_cfgLineLineEdit;
		//
		//m_cfgAngleFontEdit;
		//m_cfgAngleLineEdit;
		//
		//m_cfgArrowFontEdit;
		//m_cfgArrowLineEdit;
		//
		//m_cfgEllipseFontEdit;
		//m_cfgEllipseLineEdit;
		//
		//m_cfgPolyFontEdit;
		//m_cfgPolyLineEdit;
		//
		//m_cfgRectFontEdit;
		//m_cfgRectLineEdit;
		CString strTemp;
		m_cfgAngleFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configAngle.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));

		m_cfgMeasureLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configAngle.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgArrowFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configArrow.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgArrowLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configArrow.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgEllipseFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configEllipse.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgEllipseLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configEllipse.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgLineFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configLine.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgLineLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configLine.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgMeasureFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configMeasure.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgMeasureLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configMeasure.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgPolyFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configPolygon.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgPolyLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configPolygon.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));

		m_cfgRectFontEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configRect.m_nFontSizeFactor = MinMaxFontSize(_tstoi(strTemp));
		m_cfgRectLineEdit.GetWindowTextW(strTemp);
		pAnnotD->m_configRect.m_nPenWidth = MinMaxPenWidth(_tstoi(strTemp));
	}
}

void CConfigAnnotDlg::OnPaint()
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


BOOL CConfigAnnotDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CConfigAnnotData* pAnnotD = NULL;
	pAnnotD = &pBox->m_pUserProfile->m_AD;

	m_cfgMeasureLine.SetColor(pAnnotD->m_configAngle.m_crPen);
	m_cfgMeasureFont.SetColor(pAnnotD->m_configMeasure.m_crFont);
	m_cfgLineFont.SetColor(pAnnotD->m_configLine.m_crFont);
	m_cfgLineLine.SetColor(pAnnotD->m_configLine.m_crPen);
	m_cfgAngleFont.SetColor(pAnnotD->m_configAngle.m_crFont );
	m_cfgAngleLine.SetColor(pAnnotD->m_configAngle.m_crPen);
	m_cfgArrowFont.SetColor(pAnnotD->m_configArrow.m_crFont);
	m_cfgArrowLine.SetColor(pAnnotD->m_configArrow.m_crPen);
	m_cfgEllipseFont.SetColor(pAnnotD->m_configEllipse.m_crFont);
	m_cfgEllipseLine.SetColor(pAnnotD->m_configEllipse.m_crPen);
	m_cfgPolyFont.SetColor(pAnnotD->m_configPolygon.m_crFont);
	m_cfgPolyLine.SetColor(pAnnotD->m_configPolygon.m_crPen);
	m_cfgRectFont.SetColor(pAnnotD->m_configRect.m_crFont);
	m_cfgRectLine.SetColor(pAnnotD->m_configRect.m_crPen);

	CString strTemp;
	strTemp.Format(L"%d", pAnnotD->m_configMeasure.m_nFontSizeFactor);
	m_cfgMeasureFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configMeasure.m_nPenWidth);
	m_cfgMeasureLineEdit.SetWindowTextW(strTemp);

	strTemp.Format(L"%d", pAnnotD->m_configLine.m_nFontSizeFactor);
	m_cfgLineFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configLine.m_nPenWidth);
	m_cfgLineLineEdit.SetWindowTextW(strTemp);
	
	strTemp.Format(L"%d", pAnnotD->m_configAngle.m_nFontSizeFactor);
	m_cfgAngleFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configAngle.m_nPenWidth);
	m_cfgAngleLineEdit.SetWindowTextW(strTemp);
	
	strTemp.Format(L"%d", pAnnotD->m_configArrow.m_nFontSizeFactor);
	m_cfgArrowFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configArrow.m_nPenWidth);
	m_cfgArrowLineEdit.SetWindowTextW(strTemp);
	
	strTemp.Format(L"%d", pAnnotD->m_configEllipse.m_nFontSizeFactor);
	m_cfgEllipseFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configEllipse.m_nPenWidth);
	m_cfgEllipseLineEdit.SetWindowTextW(strTemp);
	
	strTemp.Format(L"%d", pAnnotD->m_configPolygon.m_nFontSizeFactor);
	m_cfgPolyFontEdit.SetWindowTextW(strTemp);
	strTemp.Format(L"%d", pAnnotD->m_configPolygon.m_nPenWidth);
	m_cfgPolyLineEdit.SetWindowTextW(strTemp);
	
	strTemp.Format(L"%d", pAnnotD->m_configRect.m_nFontSizeFactor);
	m_cfgRectFontEdit.SetWindowTextW(strTemp);;
	strTemp.Format(L"%d", pAnnotD->m_configRect.m_nPenWidth);
	m_cfgRectLineEdit.SetWindowTextW(strTemp);;

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}
//m_cfgMeasureLine;
//m_cfgMeasureFont;
//m_cfgLineFont;
//m_cfgLineLine;
//m_cfgAngleFont;
//m_cfgAngleLine;
//m_cfgArrowFont;
//m_cfgArrowLine;
//m_cfgEllipseFont;
//m_cfgEllipseLine;
//
//m_cfgPolyFont;
//m_cfgPolyLine;
//m_cfgRectFont;
//m_cfgRectLine;
//
//
//
//m_cfgMeasureFontEdit;
//m_cfgMeasureLineEdit;
//
//m_cfgLineFontEdit;
//m_cfgLineLineEdit;
//
//m_cfgAngleFontEdit;
//m_cfgAngleLineEdit;
//
//m_cfgArrowFontEdit;
//m_cfgArrowLineEdit;
//
//m_cfgEllipseFontEdit;
//m_cfgEllipseLineEdit;
//
//m_cfgPolyFontEdit;
//m_cfgPolyLineEdit;
//
//m_cfgRectFontEdit;
//m_cfgRectLineEdit;


int CConfigAnnotDlg::MinMaxFontSize(int nSize)
{
	int nReturn = nSize;
	if (nReturn < 1) nReturn = 1;
	if (nReturn > 30) nReturn = 30;

	return nReturn;
}

int CConfigAnnotDlg::MinMaxPenWidth(int nSize)
{
	int nReturn = nSize;
	if (nReturn < 1) nReturn = 1;
	if (nReturn > 10) nReturn = 10;

	return nReturn;
}

HBRUSH CConfigAnnotDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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
