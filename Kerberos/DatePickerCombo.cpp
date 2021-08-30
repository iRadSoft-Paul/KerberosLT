// DatePickerCombo.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DatePickerCombo.h"
#include "SearchView.h"
#include "SearchViewMWL.h"
#include "SearchViewEdit.h"

// CDatePickerCombo

IMPLEMENT_DYNAMIC(CDatePickerCombo, CXTPComboBox)

CDatePickerCombo::CDatePickerCombo()
{
	m_pParentWnd = NULL;
	m_nDatePickerType = 0;
	m_nSearchViewParentType = 0;
}

CDatePickerCombo::~CDatePickerCombo()
{
	
}


BEGIN_MESSAGE_MAP(CDatePickerCombo, CXTPComboBox)
//	ON_CONTROL_REFLECT(CBN_DROPDOWN, &CDatePickerCombo::OnCbnDropdown)
ON_CONTROL_REFLECT(CBN_DROPDOWN, &CDatePickerCombo::OnCbnDropdown)
ON_MESSAGE(WM_CTLCOLORLISTBOX, OnCtlColorListBox)
END_MESSAGE_MAP()



// CDatePickerCombo 메시지 처리기입니다.




//void CDatePickerCombo::OnCbnDropdown()
//{
//	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.
//}


void CDatePickerCombo::OnCbnDropdown()
{

	// Identify size and coordinates of the popup DatePicker window
	CXTPWindowRect rcPopup(this);

	CXTPDatePickerControl wndDatePicker;

	// Ask DatePicker control about how much space we'd need 
	// to show one full month item.
	CRect rc;
	wndDatePicker.GetMinReqRect(&rc);

	// Make small size correction for pretty result
	rc.InflateRect(0, 0, 4, 4);
	// Shift the prepared rectangle near to the ComboBox
	rc.OffsetRect(rcPopup.right - rc.Width(), rcPopup.bottom);

	if (XTPSystemVersion()->IsWinXP())
	{
		CString strDayName;
		int i = 1;
		for (; i <= 7; ++i)
		{
			strDayName = wndDatePicker.GetDayOfWeekName(i);
			wndDatePicker.SetDayOfWeekName(i, strDayName.Left(2));
		}
	}

	// Enable some visual effects
	wndDatePicker.SetButtonsVisible(TRUE, FALSE);
	wndDatePicker.SetShowWeekNumbers(TRUE);
	wndDatePicker.SetBorderStyle(xtpDatePickerBorder3D);
	//wndDatePicker.SetBorderStyle(xtpDatePickerBorderOffice);

	CString strPopup;

	// Run DatePicker on the prepared rectangle in the Modal mode.
	if (wndDatePicker.GoModal(rc, this))
	{
		COleDateTime dtFrom;
		COleDateTime dtTo;

		// Retrieve the selection result from the DatePicker
		if (wndDatePicker.GetSelRange(dtFrom, dtTo))
		{
			if (dtFrom == dtTo)
			{
				// When only 1 day has been selected, format string to show
				// it in the following way
				//strPopup = CTime(dtFrom.GetYear(), dtFrom.GetMonth(),
				//	dtFrom.GetDay(), 0, 0, 0).Format(_T("%x"));

				strPopup.Format(_T("%d.%d.%d"),	
					dtFrom.GetYear(), dtFrom.GetMonth(), dtFrom.GetDay());
			}
			else
			{
				// When a days range has been selected, format string to show
				// it in the following way
				//strPopup.Format(_T("%s - %s"),
				//	CTime(dtFrom.GetYear(), dtFrom.GetMonth(), dtFrom.GetDay(), 0, 0, 0).Format(_T("%x")).operator LPCTSTR(),
				//	CTime(dtTo.GetYear(), dtTo.GetMonth(), dtTo.GetDay(), 0, 0, 0).Format(_T("%x")).operator LPCTSTR());

				strPopup.Format(_T("%d.%d.%d - %d.%d.%d"), 
					dtFrom.GetYear(), dtFrom.GetMonth(), dtFrom.GetDay(), 
					dtTo.GetYear(), dtTo.GetMonth(), dtTo.GetDay());
			}
		}
		else
		{
			// GetSelRange returned not TRUE, so there were no selection made
			strPopup.Format(_T(""));
		}
	}
	else
	{
		// Exception case -- GoModal returned FALSE
		strPopup.Format(_T(""));
	}

	// Show retrieved result inside the ComboBox
	SetWindowText(strPopup);
	SetEditSel(0, -1);

	// Hide the list box part of the ComboBox
	PostMessage(CB_SHOWDROPDOWN, FALSE);
	//ShowDropDown(FALSE);
	//if(m_pParentWnd != NULL)
	//	m_pParentWnd->SetFocus();
	//this->SetFocus();
	if (m_pParentWnd != NULL)
	{
		//::SendMessage(m_pParentWnd->GetSafeHwnd(), WM_KEYDOWN, VK_TAB, NULL);
		//((CSearchView*)m_pParentWnd)->PostMessage(WM_KEYDOWN, VK_TAB);
		//((CSearchView*)m_pParentWnd)->m_btnSearch.SetFocus();
		//((CSearchView*)m_pParentWnd)->SendTabMsg();
		if (m_nDatePickerType == DatePicker::SearchFrom)
		{
			//((CSearchView*)m_pParentWnd)->m_cbDateTo.SetFocus();
			//((CSearchView*)m_pParentWnd)->m_cbDateTo.PostMessageW(MAKEWPARAM(IDC_CB_SEARCH_DATE_TO, CBN_DROPDOWN));
			if (m_nSearchViewParentType == 1)
			{
				((CSearchView*)m_pParentWnd)->m_cbDateTo.PostMessageW(CB_SHOWDROPDOWN, TRUE);
				((CSearchView*)m_pParentWnd)->SetFocusTimer();
			}
			else if (m_nSearchViewParentType == 2)
			{
				((CSearchViewMWL*)m_pParentWnd)->m_cbSearchMWLDateTo.PostMessageW(CB_SHOWDROPDOWN, TRUE);
				((CSearchViewMWL*)m_pParentWnd)->SetFocusTimer();
			}
			else if (m_nSearchViewParentType == 3)
			{
				((CSearchViewEdit*)m_pParentWnd)->m_cbSearchDateTo.PostMessageW(CB_SHOWDROPDOWN, TRUE);
				((CSearchViewEdit*)m_pParentWnd)->SetFocusTimer();
			}
		}
		else if(m_nDatePickerType == DatePicker::SearchTo)
		{ 
			
			if (m_nSearchViewParentType == 1)
			{
				((CSearchView*)m_pParentWnd)->m_cbDateTo.SetFocus();
				((CSearchView*)m_pParentWnd)->SetFocusTimer();
			}
			else if (m_nSearchViewParentType == 2)
			{
				((CSearchViewMWL*)m_pParentWnd)->m_cbSearchMWLDateTo.SetFocus();
				((CSearchViewMWL*)m_pParentWnd)->SetFocusTimer();
			}
			else if (m_nSearchViewParentType == 3)
			{
				((CSearchViewEdit*)m_pParentWnd)->m_cbSearchDateTo.SetFocus();
				((CSearchViewEdit*)m_pParentWnd)->SetFocusTimer();
			}
		}
	}

}

void CDatePickerCombo::SetParentWnd(CWnd* pParent)
{
	if (pParent != NULL)
	{
		m_pParentWnd = pParent;
	}
}
void CDatePickerCombo::SetParentType(int nType)
{
	m_nSearchViewParentType = nType;
}
LRESULT CDatePickerCombo::OnCtlColorListBox(WPARAM wParam, LPARAM lParam)
{
	HWND hWnd = (HWND)lParam;

	if (hWnd != 0 && hWnd != m_hWnd)
	{
		::ShowWindow(hWnd, SW_HIDE);
	}


	return DefWindowProc(WM_CTLCOLORLISTBOX, wParam, lParam);
}

void CDatePickerCombo::SetDatePickerType(int nType)
{
	m_nDatePickerType = nType;
}