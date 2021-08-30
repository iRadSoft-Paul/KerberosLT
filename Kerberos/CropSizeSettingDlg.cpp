// CropSizeSettingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CropSizeSettingDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "definition.h"

// CCropSizeSettingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CCropSizeSettingDlg, CDialogEx)

CCropSizeSettingDlg::CCropSizeSettingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_CROP_SETTING, pParent)
{
	m_Font.CreatePointFont(130, _T("Tahoma"));
}

CCropSizeSettingDlg::~CCropSizeSettingDlg()
{
	m_Font.DeleteObject();
}

void CCropSizeSettingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_LIST_CROP_SIZE, m_listCropSize);
	DDX_Control(pDX, IDC_ED_CROP_WIDTH, m_edCropWidth);
	DDX_Control(pDX, IDC_ED_CROP_HEIGHT, m_edCropHeight);
	DDX_Control(pDX, IDC_BTN_ADD_CROP_SIZE, m_btnAddCropSize);
	DDX_Control(pDX, IDC_BTN_DEL_CROP_SIZE, m_btnDelCropSize);
	DDX_Control(pDX, IDC_BTN_CROP_SIZE_UP, m_btnCropSizeUp);
	DDX_Control(pDX, IDC_BTN_CROP_SIZE_DOWN, m_btnCropSizeDown);
	DDX_Control(pDX, IDOK, m_btnOK);
}


BEGIN_MESSAGE_MAP(CCropSizeSettingDlg, CDialogEx)
	ON_BN_CLICKED(IDOK, &CCropSizeSettingDlg::OnBtnOk)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
	ON_BN_CLICKED(IDC_BTN_ADD_CROP_SIZE, &CCropSizeSettingDlg::OnBtnAddCropSize)
	ON_BN_CLICKED(IDC_BTN_DEL_CROP_SIZE, &CCropSizeSettingDlg::OnBtnDelCropSize)
	ON_BN_CLICKED(IDC_BTN_CROP_SIZE_UP, &CCropSizeSettingDlg::OnBtnCropSizeUp)
	ON_BN_CLICKED(IDC_BTN_CROP_SIZE_DOWN, &CCropSizeSettingDlg::OnBtnCropSizeDown)
END_MESSAGE_MAP()


// CCropSizeSettingDlg 메시지 처리기입니다.


void CCropSizeSettingDlg::OnBtnOk()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CDialogEx::OnOK();
}


BOOL CCropSizeSettingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	m_listCropSize.SetTextBkColor(DEFAULT_BK_COL_LIGHT);
	m_listCropSize.SetTextColor(DEFAULT_WHITE);
	//m_listCropSize.SetListBackColor(DEFAULT_BK_COL_LIGHT);
	//m_listCropSize.SetListTextColor(DEFAULT_WHITE);
	m_listCropSize.SetFont(&m_Font);
	m_listCropSize.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	m_listCropSize.InsertColumn(0, _T("Crop Size"), LVCFMT_LEFT, 200);

	CStringArray arrCropSize;
	SplitCropSize(arrCropSize);

	for (int i = 0; i < arrCropSize.GetSize(); i++)
	{
		CString strTemp;
		strTemp = arrCropSize.GetAt(i);
		m_listCropSize.InsertItem(i, strTemp, 0);
	}
	m_edCropWidth.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_edCropHeight.SetTheme(xtpControlThemeVisualStudio2012Dark);

	m_btnAddCropSize.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnDelCropSize.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCropSizeUp.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCropSizeDown.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnOK.SetTheme(xtpControlThemeVisualStudio2012Dark);

	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


HBRUSH CCropSizeSettingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.

	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.

	switch (nCtlColor)
	{
	case CTLCOLOR_STATIC:
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
		return (HBRUSH)GetStockObject(NULL_BRUSH);
	}
	}
	if (pWnd->GetDlgCtrlID() == m_edCropWidth.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
	}
	if (pWnd->GetDlgCtrlID() == m_edCropHeight.GetDlgCtrlID())
	{
		pDC->SetTextColor(DEFAULT_WHITE);
		pDC->SetBkColor(DEFAULT_BK_COL_VS2012);
	}

	return hbr;
}


void CCropSizeSettingDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);

	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);

	//for (int i = 0; i < m_vBtnRect.size(); i++)
	//{
	//	dc.Rectangle(&m_vBtnRect[i]);
	//}
	dc.SelectObject(poldbrush);
}


void CCropSizeSettingDlg::SplitCropSize(CStringArray& arrTemp)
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

CString CCropSizeSettingDlg::PackCropSize()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	CString strCropSize, strTemp;
	int nCount = m_listCropSize.GetItemCount();
	for (int i = 0; i < nCount; i++)
	{
		strTemp = m_listCropSize.GetItemText(i, 0);
		strCropSize += (strTemp + L"|");
	}
	pBox->m_pUserProfile->m_VD.m_strCropSize = strCropSize;
	return strCropSize;
}

void CCropSizeSettingDlg::OnBtnAddCropSize()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CString strCropWidth, strCropHeight, strCropSize;

	m_edCropWidth.GetWindowTextW(strCropWidth);
	m_edCropHeight.GetWindowTextW(strCropHeight);

	int nWidth = 0, nHeight = 0;
	nWidth = _tstoi(strCropWidth);
	nHeight = _tstoi(strCropHeight);

	if ((nWidth > 0 && nHeight > 0) && (nWidth < 18 && nHeight < 18))
	{
		strCropSize.Format(L"%sX%s", strCropWidth, strCropHeight);
		int nCount = m_listCropSize.GetItemCount();
		m_listCropSize.InsertItem(nCount, strCropSize, 0);
		PackCropSize();
	}
}


void CCropSizeSettingDlg::OnBtnDelCropSize()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	// TODO: Add your control notification handler code here
	if (m_listCropSize.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strCropSize;
		int nIndex = 0;
		pos = m_listCropSize.GetFirstSelectedItemPosition();
		nIndex = m_listCropSize.GetNextSelectedItem(pos);

		m_listCropSize.DeleteItem(nIndex);

		// Replace marking context
		PackCropSize();
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to delete."));
	}
}


void CCropSizeSettingDlg::OnBtnCropSizeUp()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_listCropSize.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strSelected1, strSelectedUpper1, strMarking;
		int nIndex = 0;
		pos = m_listCropSize.GetFirstSelectedItemPosition();
		nIndex = m_listCropSize.GetNextSelectedItem(pos);
		if (nIndex > 0)
		{
			strSelected1 = m_listCropSize.GetItemText(nIndex, 0);
			strSelectedUpper1 = m_listCropSize.GetItemText(nIndex - 1, 0);

			m_listCropSize.SetItemText(nIndex - 1, 0, strSelected1);
			m_listCropSize.SetItemText(nIndex, 0, strSelectedUpper1);
		}
		LVITEM tempItem;
		tempItem.mask = LVIF_STATE;
		tempItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
		tempItem.state = LVIS_SELECTED | LVIS_FOCUSED;
		m_listCropSize.SetItemState(nIndex - 1, &tempItem);

		// Replace marking context
		PackCropSize();
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to move."));
	}
}


void CCropSizeSettingDlg::OnBtnCropSizeDown()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (m_listCropSize.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strSelected1, strSelectedUpper1, strMarking;
		int nIndex = 0;
		pos = m_listCropSize.GetFirstSelectedItemPosition();
		nIndex = m_listCropSize.GetNextSelectedItem(pos);

		if (nIndex >= 0 && nIndex < m_listCropSize.GetItemCount() - 1)
		{
			strSelected1 = m_listCropSize.GetItemText(nIndex, 0);
			strSelectedUpper1 = m_listCropSize.GetItemText(nIndex + 1, 0);

			m_listCropSize.SetItemText(nIndex + 1, 0, strSelected1);
			m_listCropSize.SetItemText(nIndex, 0, strSelectedUpper1);
		}
		LVITEM tempItem;
		tempItem.mask = LVIF_STATE;
		tempItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
		tempItem.state = LVIS_SELECTED | LVIS_FOCUSED;
		m_listCropSize.SetItemState(nIndex + 1, &tempItem);

		// Replace marking context
		PackCropSize();
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to move."));
	}
}
