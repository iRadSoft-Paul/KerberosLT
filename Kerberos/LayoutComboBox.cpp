// LayoutComboBox.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "LayoutComboBox.h"
#include "SeriesWnd.h"

// CLayoutComboBox

IMPLEMENT_DYNAMIC(CLayoutComboBox, CComboBox)

CLayoutComboBox::CLayoutComboBox(int nType)
{
	m_nParentType = nType;
}

CLayoutComboBox::~CLayoutComboBox()
{
}


BEGIN_MESSAGE_MAP(CLayoutComboBox, CComboBox)
	ON_CONTROL_REFLECT(CBN_SELCHANGE, &CLayoutComboBox::OnCbnSelchange)
END_MESSAGE_MAP()



// CLayoutComboBox 메시지 처리기입니다.

// CLayoutComboBox message handlers
void CLayoutComboBox::OnCbnSelchange()
{
	// TODO: Add your control notification handler code here
	int nIndex = 0;
	CString strLayout;
	nIndex = GetCurSel();
	GetLBText(nIndex, strLayout);
	if (m_nParentType == 0)
	{
		((CSeriesWnd*)GetParent())->OnSelChange(strLayout);
	}
	//else if (m_nParentType == 1)
	//{
	//	((CScoutWnd*)GetParent())->OnSelChange(strLayout);
	//}

}


