// MarkingDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "MarkingDlg.h"
#include "afxdialogex.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "resource.h"
#include "definition.h"
// CMarkingDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CMarkingDlg, CDialogEx)

CMarkingDlg::CMarkingDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_MARKINGDLG, pParent)
{
	m_bClose = FALSE;
	m_Font.CreatePointFont(200, _T("verdana"));
	m_brCheck.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
}

CMarkingDlg::~CMarkingDlg()
{

}

void CMarkingDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_MARKING, m_listMarking);
	DDX_Control(pDX, IDC_MARKING_EDIT, m_editMarking);
	DDX_Control(pDX, IDC_CK_DIRECT_INSERT, m_ckDirectInsert);
	DDX_Control(pDX, IDC_BTN_INSERT, m_btnInsertMK);
	DDX_Control(pDX, IDC_BTN_DELETE, m_btnDeleteMK);
	DDX_Control(pDX, IDC_BTN_UP, m_btnUpMK);
	DDX_Control(pDX, IDC_BTN_DOWN, m_bkDownMK);
}


BEGIN_MESSAGE_MAP(CMarkingDlg, CDialogEx)
	ON_BN_CLICKED(IDC_BTN_INSERT, &CMarkingDlg::OnBtnInsert)
	ON_BN_CLICKED(IDC_BTN_DELETE, &CMarkingDlg::OnBtnDelete)
	ON_BN_CLICKED(IDC_BTN_UP, &CMarkingDlg::OnBtnUp)
	ON_BN_CLICKED(IDC_BTN_DOWN, &CMarkingDlg::OnBtnDown)
	ON_BN_CLICKED(IDC_CK_DIRECT_INSERT, &CMarkingDlg::OnCkDirectInsert)
	ON_WM_CLOSE()
	ON_WM_PAINT()
	ON_WM_CTLCOLOR()
END_MESSAGE_MAP()


// CMarkingDlg 메시지 처리기입니다.

void CMarkingDlg::OnBtnInsert()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_strSelectedMarking.GetLength() > 0)
	{
		m_strText = m_strSelectedMarking;
	}
	else
	{
		m_strCurMarking.Empty();
		m_editMarking.GetWindowTextW(m_strCurMarking);
		if (m_strCurMarking.GetLength() > 0)
		{
			pBox->m_pUserProfile->m_arrMarking.Add(m_strCurMarking);
			m_strText = m_strCurMarking;
		}
	}
	m_strSelectedMarking.Empty();

	m_listMarking.UpdateData();

	CDialog::OnOK();
}


void CMarkingDlg::OnBtnDelete()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	// TODO: Add your control notification handler code here
	if (m_listMarking.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strMarking;
		int nIndex = 0;
		pos = m_listMarking.GetFirstSelectedItemPosition();
		nIndex = m_listMarking.GetNextSelectedItem(pos);

		m_listMarking.DeleteItem(nIndex);

		// Replace marking context
		int nSize = m_listMarking.GetItemCount();
		pBox->m_pUserProfile->m_arrMarking.RemoveAll();
		for (int i = 0; i < nSize; i++)
		{
			strMarking = m_listMarking.GetItemText(i, 0);
			pBox->m_pUserProfile->m_arrMarking.Add(strMarking);
		}
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to delete."));
	}
}


void CMarkingDlg::OnBtnUp()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_listMarking.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strSelected1, strSelectedUpper1, strMarking;
		int nIndex = 0;
		pos = m_listMarking.GetFirstSelectedItemPosition();
		nIndex = m_listMarking.GetNextSelectedItem(pos);
		if (nIndex > 0)
		{
			strSelected1 = m_listMarking.GetItemText(nIndex, 0);
			strSelectedUpper1 = m_listMarking.GetItemText(nIndex - 1, 0);

			m_listMarking.SetItemText(nIndex - 1, 0, strSelected1);
			m_listMarking.SetItemText(nIndex, 0, strSelectedUpper1);
		}
		LVITEM tempItem;
		tempItem.mask = LVIF_STATE;
		tempItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
		tempItem.state = LVIS_SELECTED | LVIS_FOCUSED;
		m_listMarking.SetItemState(nIndex - 1, &tempItem);

		// Replace marking context
		int nSize = m_listMarking.GetItemCount();
		pBox->m_pUserProfile->m_arrMarking.RemoveAll();
		for (int i = 0; i < nSize; i++)
		{
			strMarking = m_listMarking.GetItemText(i, 0);
			pBox->m_pUserProfile->m_arrMarking.Add(strMarking);
		}
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to move."));
	}
}


void CMarkingDlg::OnBtnDown()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (m_listMarking.GetItemCount() > 0)
	{
		POSITION pos = NULL;
		CString strSelected1, strSelectedUpper1, strMarking;
		int nIndex = 0;
		pos = m_listMarking.GetFirstSelectedItemPosition();
		nIndex = m_listMarking.GetNextSelectedItem(pos);

		if (nIndex >= 0 && nIndex < m_listMarking.GetItemCount() - 1)
		{
			strSelected1 = m_listMarking.GetItemText(nIndex, 0);
			strSelectedUpper1 = m_listMarking.GetItemText(nIndex + 1, 0);

			m_listMarking.SetItemText(nIndex + 1, 0, strSelected1);
			m_listMarking.SetItemText(nIndex, 0, strSelectedUpper1);
		}
		LVITEM tempItem;
		tempItem.mask = LVIF_STATE;
		tempItem.stateMask = LVIS_SELECTED | LVIS_FOCUSED;
		tempItem.state = LVIS_SELECTED | LVIS_FOCUSED;
		m_listMarking.SetItemState(nIndex + 1, &tempItem);

		// Replace marking context
		int nSize = m_listMarking.GetItemCount();
		pBox->m_pUserProfile->m_arrMarking.RemoveAll();
		for (int i = 0; i < nSize; i++)
		{
			strMarking = m_listMarking.GetItemText(i, 0);
			pBox->m_pUserProfile->m_arrMarking.Add(strMarking);
		}
	}
	else
	{
		AfxMessageBox(_T("Sorry, nothing to move."));
	}
}

CString CMarkingDlg::GetTextToInsert()
{
	return m_strText;
}

BOOL CMarkingDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  Add extra initialization here
	CUniDataBox* pBox = NULL;

	pBox = CUniDataBox::GetInstance();
	
	//CStringArray arrMarking = pBox->m_pUserProfile->m_arrMarking;
	m_listMarking.SetFont(&m_Font);
	m_listMarking.SetExtendedStyle(LVS_EX_FULLROWSELECT);
	m_listMarking.InsertColumn(0, _T("Marking Content"), LVCFMT_LEFT, 200);

	int nSize = pBox->m_pUserProfile->m_arrMarking.GetSize();
	m_listMarking.DeleteAllItems();
	for (int i = 0; i < nSize; i++)
	{
		CString str = pBox->m_pUserProfile->m_arrMarking.GetAt(i);
		m_listMarking.InsertItem(i, str, 0);
	}
	m_ckDirectInsert.SetCheck(pBox->m_pUserProfile->m_bDirectInsert);

	m_btnInsertMK.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnDeleteMK.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_btnUpMK.SetTheme(xtpControlThemeVisualStudio2012Dark);;
	m_bkDownMK.SetTheme(xtpControlThemeVisualStudio2012Dark);;
//	m_ckDirectInsert.SetTheme(xtpControlThemeVisualStudio2012Dark);
	//m_ckDirectInsert.SetChecked(pBox->m_pUserProfile->m_bDirectInsert);
	m_ckDirectInsert.SetCheck(pBox->m_pUserProfile->m_bDirectInsert);

//	m_ckDirectInsert.SetBkColor(TRUE, DEFAULT_BK_COL_LIGHT);

	return TRUE;  // return TRUE unless you set the focus to a control

				  // EXCEPTION: OCX Property Pages should return FALSE
}

BOOL CMarkingDlg::OnNotify(WPARAM wParam, LPARAM lParam, LRESULT* pResult)
{
	// TODO: Add your specialized code here and/or call the base class
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	NMHDR* pNMHDR = (NMHDR*)lParam;
	if (wParam == IDC_MARKING)
	{
		if (pNMHDR->code == NM_CLICK)
		{
			NMITEMACTIVATE* pNMItemActivate = (NMITEMACTIVATE*)lParam;
			if (pNMItemActivate->iItem >= 0)
			{
				if (pBox->m_pUserProfile->m_bDirectInsert == TRUE)
				{
					m_strSelectedMarking = pBox->m_pUserProfile->m_arrMarking.GetAt(pNMItemActivate->iItem);

					m_strText = m_strSelectedMarking;

					CDialog::OnOK();
				}
				else
				{
					m_strSelectedMarking = pBox->m_pUserProfile->m_arrMarking.GetAt(pNMItemActivate->iItem);
				}
				//SetProcedureStep(pNMItemActivate->iItem); // set procedure step automatically.
			}
		}
	}
	return CDialog::OnNotify(wParam, lParam, pResult);
}

void CMarkingDlg::OnCkDirectInsert()
{
	// TODO: Add your control notification handler code here
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nCheck = m_ckDirectInsert.GetCheck();

	if (nCheck > 0)
		pBox->m_pUserProfile->m_bDirectInsert = TRUE;
	else
		pBox->m_pUserProfile->m_bDirectInsert = FALSE;

	//m_ckDirectInsert.SetChecked(pBox->m_pUserProfile->m_bDirectInsert);
	m_ckDirectInsert.SetCheck(pBox->m_pUserProfile->m_bDirectInsert);
}


void CMarkingDlg::OnClose()
{
	// TODO: Add your message handler code here and/or call default
	m_bClose = TRUE;
	CDialogEx::OnClose();
}

BOOL CMarkingDlg::GetCloseAction()
{
	return m_bClose;
}

void CMarkingDlg::OnPaint()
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


HBRUSH CMarkingDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	if (pWnd->GetDlgCtrlID() == m_ckDirectInsert.GetDlgCtrlID())
	{
		pDC->SetBkMode(TRANSPARENT);      // 배경투명
		pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
		pDC->SetTextColor(DEFAULT_WHITE);
		return  (HBRUSH)m_brCheck;
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}
