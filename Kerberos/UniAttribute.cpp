// UniAttribute.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniAttribute.h"


// CUniAttribute



// CUniAttribute

CUniAttribute::CUniAttribute()
{
	m_bUse = FALSE;
	m_nID = 0;
	m_nHeaderColumnWidth = 0;
}

CUniAttribute::~CUniAttribute()
{
}


// CUniAttribute member functions
BOOL CUniAttribute::SetBasicAtt(int nID, CString strName, CString strDBColumn, int nHeaderColumnWidth, BOOL bUse)
{
	if (strName.IsEmpty()) return FALSE;
	else
	{
		m_nID = nID;
		m_strName = strName;
		m_bUse = bUse;
		m_strDBColumn = strDBColumn;
		m_nHeaderColumnWidth = nHeaderColumnWidth;
	}
	return TRUE;
}