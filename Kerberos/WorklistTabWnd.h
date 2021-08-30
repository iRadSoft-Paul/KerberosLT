#pragma once

#include "UniTabWnd.h"

// CWorklistTabWnd
class CUniTabTitle;
class CWorklistBaseWnd;
class CWorklistTabWnd : public CUniTabWnd
{
	DECLARE_DYNAMIC(CWorklistTabWnd)

public:
	CWorklistTabWnd();
	virtual ~CWorklistTabWnd();

//Attribute
	CWorklistBaseWnd* m_pWorklistBase;
	CUniTabTitle* m_pTabTitle;
	
//Method
	BOOL SetTabBase(CWorklistBaseWnd* pWorkBase) { if (pWorkBase != NULL) { m_pWorklistBase = pWorkBase; return TRUE; } else return FALSE; };
	BOOL SetTabTitle(CUniTabTitle* pTabTitle) { if (pTabTitle != NULL) { m_pTabTitle = pTabTitle; return TRUE; } else return FALSE; }

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnPaint();
};


