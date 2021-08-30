// SelEnhanceDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "SelEnhanceDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "IEnhanceFilter.h"
// CSelEnhanceDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CSelEnhanceDlg, CDialogEx)

CSelEnhanceDlg::CSelEnhanceDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_SEL_ENHANCE, pParent)
{

}

CSelEnhanceDlg::~CSelEnhanceDlg()
{
}

void CSelEnhanceDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_CB_SEL_1ST, m_cbSel1St);
	DDX_Control(pDX, IDC_CB_SEL_2ND, m_cbSel2nd);
	DDX_Control(pDX, IDC_CB_SEL_3RD, m_cbSel3rd);
	DDX_Control(pDX, IDC_CB_SEL_DEFAULT, m_cbSelDefault);
	DDX_Control(pDX, IDC_ED_SEL_1ST, m_edSel1st);
	DDX_Control(pDX, IDC_ED_SEL_2ND, m_edSel2nd);
	DDX_Control(pDX, IDC_ED_SEL_3RD, m_edSel3rd);
	DDX_Control(pDX, IDC_ED_SEL_DEFAULT, m_edSelDefault);
}


BEGIN_MESSAGE_MAP(CSelEnhanceDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CSelEnhanceDlg::OnOk)
	ON_CBN_SELCHANGE(IDC_CB_SEL_DEFAULT, &CSelEnhanceDlg::OnSelchangeDefault)
	ON_CBN_SELCHANGE(IDC_CB_SEL_1ST, &CSelEnhanceDlg::OnSelchange1st)
	ON_CBN_SELCHANGE(IDC_CB_SEL_2ND, &CSelEnhanceDlg::OnSelchange2nd)
	ON_CBN_SELCHANGE(IDC_CB_SEL_3RD, &CSelEnhanceDlg::OnSelchange3rd)
END_MESSAGE_MAP()


// CSelEnhanceDlg 메시지 처리기입니다.


void CSelEnhanceDlg::OnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	//CUniDataBox* pBox = CUniDataBox::GetInstance();
	//CIEnhanceFilter* pCurEnFilter = pBox->GetEnFilter();

	//CEnhanceDataSet en;

	//if (m_strSelDefault.GetLength() > 0)
	//{
	//	en = *pBox->m_pUserProfile->GetEnhanceDataSet(m_strSelDefault);
	//	pCurEnFilter->SetEnhanceDefault(en);
	//	pBox->m_pUserProfile->m_ID.m_strSelAliasDefault = m_strSelDefault;
	//}

	//if (m_strSel1st.GetLength() > 0)
	//{
	//	en = *pBox->m_pUserProfile->GetEnhanceDataSet(m_strSel1st);
	//	pCurEnFilter->SetEnhance1st(en);
	//	pBox->m_pUserProfile->m_ID.m_strSelAlias1st = m_strSel1st;
	//}

	//if (m_strSel2nd.GetLength() > 0)
	//{
	//	en = *pBox->m_pUserProfile->GetEnhanceDataSet(m_strSel2nd);
	//	pCurEnFilter->SetEnhance2nd(en);
	//	pBox->m_pUserProfile->m_ID.m_strSelAlias2nd = m_strSel2nd;
	//}

	//if (m_strSel3rd.GetLength() > 0)
	//{
	//	en = *pBox->m_pUserProfile->GetEnhanceDataSet(m_strSel3rd);
	//	pCurEnFilter->SetEnhance3rd(en);
	//	pBox->m_pUserProfile->m_ID.m_strSelAlias3rd = m_strSel3rd;
	//}
	CDialogEx::OnOK();
}


BOOL CSelEnhanceDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	//CUniDataBox* pBox = CUniDataBox::GetInstance();
	//
	//int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();

	//for (int i = 0; i < nSize; i++)
	//{
	//	CEnhanceDataSet en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
	//	m_cbSelDefault.AddString(en.strEnhanceAlias);
	//	m_cbSel1St.AddString(en.strEnhanceAlias);
	//	m_cbSel2nd.AddString(en.strEnhanceAlias);
	//	m_cbSel3rd.AddString(en.strEnhanceAlias);
	//}

	//if (pBox->m_pUserProfile->m_ID.m_strSelAliasDefault.GetLength() > 0)
	//{
	//	CString strAlias = pBox->m_pUserProfile->m_ID.m_strSelAliasDefault;
	//	int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(strAlias);
	//	m_cbSelDefault.SetCurSel(nIndex);

	//	CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(strAlias);
	//	CString strData;
	//	strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//	m_edSelDefault.SetWindowTextW(strData);
	//}
	//else
	//{
	//	m_cbSelDefault.SetCurSel(0);
	//}

	//if (pBox->m_pUserProfile->m_ID.m_strSelAlias1st.GetLength() > 0)
	//{
	//	CString strAlias = pBox->m_pUserProfile->m_ID.m_strSelAlias1st;
	//	int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(strAlias);
	//	m_cbSel1St.SetCurSel(nIndex);

	//	CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(strAlias);
	//	CString strData;
	//	strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//	m_edSel1st.SetWindowTextW(strData);
	//}
	//else
	//{
	//	m_cbSel1St.SetCurSel(0);
	//}

	//if (pBox->m_pUserProfile->m_ID.m_strSelAlias2nd.GetLength() > 0)
	//{
	//	CString strAlias = pBox->m_pUserProfile->m_ID.m_strSelAlias2nd;
	//	int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(strAlias);
	//	m_cbSel2nd.SetCurSel(nIndex);

	//	CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(strAlias);
	//	CString strData;
	//	strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//	m_edSel2nd.SetWindowTextW(strData);
	//}
	//else
	//{
	//	m_cbSel2nd.SetCurSel(0);
	//}

	//if (pBox->m_pUserProfile->m_ID.m_strSelAlias3rd.GetLength() > 0)
	//{
	//	CString strAlias = pBox->m_pUserProfile->m_ID.m_strSelAlias3rd;
	//	int nIndex = pBox->m_pUserProfile->m_ID.GetEnhanceDataSetIndex(strAlias);
	//	m_cbSel3rd.SetCurSel(nIndex);

	//	CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(strAlias);
	//	CString strData;
	//	strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//	m_edSel3rd.SetWindowTextW(strData);
	//}
	//else
	//{
	//	m_cbSel3rd.SetCurSel(0);
	//}

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CSelEnhanceDlg::OnSelchangeDefault()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CUniDataBox* pBox = CUniDataBox::GetInstance();

	//int nIndex = m_cbSelDefault.GetCurSel();

	//m_cbSelDefault.GetLBText(nIndex, m_strSelDefault);

	//CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(m_strSelDefault);
	//CString strData;
	//strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//m_edSelDefault.SetWindowTextW(strData);
}


void CSelEnhanceDlg::OnSelchange1st()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CUniDataBox* pBox = CUniDataBox::GetInstance();

	//int nIndex = m_cbSel1St.GetCurSel();

	//m_cbSel1St.GetLBText(nIndex, m_strSel1st);

	//CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(m_strSel1st);
	//CString strData;
	//strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//m_edSel1st.SetWindowTextW(strData);
}


void CSelEnhanceDlg::OnSelchange2nd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CUniDataBox* pBox = CUniDataBox::GetInstance();

	//int nIndex = m_cbSel2nd.GetCurSel();

	//m_cbSel2nd.GetLBText(nIndex, m_strSel2nd);

	//CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(m_strSel2nd);
	//CString strData;
	//strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//m_edSel2nd.SetWindowTextW(strData);
}


void CSelEnhanceDlg::OnSelchange3rd()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	//CUniDataBox* pBox = CUniDataBox::GetInstance();

	//int nIndex = m_cbSel3rd.GetCurSel();

	//m_cbSel3rd.GetLBText(nIndex, m_strSel3rd);

	//CEnhanceDataSet en = *pBox->m_pUserProfile->m_ID.GetEnhanceDataSet(m_strSel3rd);
	//CString strData;
	//strData.Format(L"Width:%d, Height: %d, D:%d, G:%d, S:%.02f", _tstoi(en.strWidth), _tstoi(en.strHeight), _tstoi(en.strDiameter), _tstoi(en.strGradient), _tstof(en.strStrength));
	//m_edSel3rd.SetWindowTextW(strData);
}
