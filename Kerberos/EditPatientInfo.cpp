// EditPatientInfo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "EditPatientInfo.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"

// CEditPatientInfo 대화 상자입니다.

IMPLEMENT_DYNAMIC(CEditPatientInfo, CDialogEx)

CEditPatientInfo::CEditPatientInfo(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_EDIT_EXAM_INFO, pParent)
	, m_nRadioSex(0)
{
	m_nSex = 0;
}

CEditPatientInfo::~CEditPatientInfo()
{
}

void CEditPatientInfo::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_PID, m_edPID);
	DDX_Control(pDX, IDC_ED_PNAME, m_edPName);
	DDX_Control(pDX, IDC_ED_ACN, m_edACN);
	DDX_Control(pDX, IDC_ED_BDATE, m_edBDate);
	DDX_Control(pDX, IDC_ED_AGE, m_edAge);
	//  DDX_Control(pDX, IDC_RADIO_M, m_radioM);
	DDX_Control(pDX, IDC_ED_BODYPART, m_edBodyPart);
	DDX_Control(pDX, IDC_ED_STUDY_DESC, m_edStudyDesc);
	//DDX_Control(pDX, IDCANCEL, m_radioF);
	DDX_Radio(pDX, IDC_RADIO_M, m_nRadioSex);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
}


BEGIN_MESSAGE_MAP(CEditPatientInfo, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_CAL_AGE_EDIT, &CEditPatientInfo::OnBtnCalAgeEdit)
	ON_EN_CHANGE(IDC_ED_AGE, &CEditPatientInfo::OnChangeEdAge)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CEditPatientInfo 메시지 처리기입니다.


BOOL CEditPatientInfo::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	
	m_edPID.SetWindowTextW(m_strPID);
	m_edPName.SetWindowTextW(m_strPName);
	m_edACN.SetWindowTextW(m_strACN);
	m_edBDate.SetWindowTextW(m_strBDate);
	m_edAge.SetWindowTextW(m_strAge);
	m_edBodyPart.SetWindowTextW(m_strBodyPart);
	m_edStudyDesc.SetWindowTextW(m_strStudyDesc);
	//m_radioSex;
	m_nRadioSex = m_nSex;
	UpdateData(FALSE);// 

	m_btnOK.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCancel.SetTheme(xtpControlThemeVisualStudio2012Dark);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CEditPatientInfo::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	UpdateData(TRUE);
	
	CString strTemp;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	m_nSex = m_nRadioSex;
	m_edPID.GetWindowTextW(m_strPID);
	m_edPName.GetWindowTextW(m_strPName);
	m_edACN.GetWindowTextW(m_strACN);
	m_edBDate.GetWindowTextW(m_strBDate);
	if (!m_strBDate.IsEmpty())
	{
		if (pBox->CheckBDateStr(m_strBDate) == FALSE)
		{
			return;
		}
		if (m_strBDate.GetLength() == 8)
			m_strBDate.Format(L"%s-%s-%s", m_strBDate.Left(4), m_strBDate.Mid(4, 2), m_strBDate.Right(2));
	}
	m_edAge.GetWindowTextW(m_strAge);
	if(m_strAge.GetLength() > 0)
	{
		if (pBox->CheckAgeStr(m_strAge) == TRUE)
		{
			strTemp = m_strAge.Right(1);
			if (!(strTemp == L"Y") && !(strTemp == L"M"))
			{
				m_strAge += L"Y";
			}
		}
		else
			return;
	}
	
	m_edBodyPart.GetWindowTextW(m_strBodyPart);
	m_edStudyDesc.GetWindowTextW(m_strStudyDesc);

	if (m_strPID.IsEmpty() || m_strPName.IsEmpty() || m_strACN.IsEmpty() || m_strBodyPart.IsEmpty() || m_strStudyDesc.IsEmpty())
		return;

	CDialogEx::OnOK();
}


void CEditPatientInfo::OnBtnCalAgeEdit()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strBDate, strAge;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_edBDate.GetWindowTextW(strBDate);
	if (!strBDate.IsEmpty())
	{
		if (pBox->CheckBDateStr(strBDate) == TRUE)
		{
			strAge = pBox->CalAge(strBDate, 2);
			m_edAge.SetWindowTextW(strAge);
		}
		else
		{
			m_edAge.SetWindowTextW(L"");
		}
	}
}


void CEditPatientInfo::OnChangeEdAge()
{
	// TODO:  RICHEDIT 컨트롤인 경우, 이 컨트롤은
	// CDialogEx::OnInitDialog() 함수를 재지정 
	//하고 마스크에 OR 연산하여 설정된 ENM_CHANGE 플래그를 지정하여 CRichEditCtrl().SetEventMask()를 호출하지 않으면
	// 이 알림 메시지를 보내지 않습니다.

	// TODO:  여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strAge;
	m_edAge.GetWindowTextW(strAge);
	if (pBox->CheckAgeStr(strAge) == FALSE)
	{
		int nCount = strAge.GetLength() - 1;
		if (nCount >= 1) 
			strAge = strAge.Left(nCount);

		m_edAge.SetWindowTextW(strAge);
	}
}


HBRUSH CEditPatientInfo::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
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


void CEditPatientInfo::OnPaint()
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
