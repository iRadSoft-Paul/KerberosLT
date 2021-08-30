#pragma once

#include <XTToolkitPro.h>
// CLayoutComboBox

class CLayoutComboBox : public CXTPComboBox
{
	DECLARE_DYNAMIC(CLayoutComboBox)

public:
	CLayoutComboBox(int nType = 0);
	virtual ~CLayoutComboBox();
	int m_nParentType;

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchange();
};


