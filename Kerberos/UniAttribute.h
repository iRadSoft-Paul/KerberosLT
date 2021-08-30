#pragma once

// CUniAttribute 명령 대상입니다.

class CUniAttribute : public CObject
{
public:
	CUniAttribute();
	virtual ~CUniAttribute();
public:
	int		m_nID;
	CString m_strName;
	CString m_strDBColumn;
	BOOL	m_bUse;
	int		m_nHeaderColumnWidth;
	BOOL SetBasicAtt(int nID, CString strName, CString strDBColumn, int nHeaderColumnWidth = 20, BOOL bUse = FALSE);
};

