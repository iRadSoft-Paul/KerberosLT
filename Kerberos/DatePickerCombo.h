#pragma once
#include <XTToolkitPro.h>   // Codejock Software Components

enum DatePicker {
	SearchFrom	= 1,
	SearchTo		= 2
};
enum SearchViewParent {
	SearchView = 1,
	SearchMWL = 2,
	SearchEdit = 3
};

// CDatePickerCombo
class CDatePickerCombo : public CXTPComboBox
//class CDatePickerCombo : public CComboBox
{
	DECLARE_DYNAMIC(CDatePickerCombo)

public:
	CDatePickerCombo();
	virtual ~CDatePickerCombo();

	LRESULT OnCtlColorListBox(WPARAM wParam, LPARAM lParam);
	CWnd* m_pParentWnd;

	int	   m_nDatePickerType;
	int	   m_nSearchViewParentType;
	void SetParentWnd(CWnd* pParent);
	void SetParentType(int nType);
	void SetDatePickerType(int nType);
	
protected:
	DECLARE_MESSAGE_MAP()
public:
//	afx_msg void OnCbnDropdown();
	afx_msg void OnCbnDropdown();
}; 


