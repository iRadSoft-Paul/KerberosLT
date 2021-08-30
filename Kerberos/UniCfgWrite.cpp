#include "stdafx.h"
#include "UniCfgWrite.h"


CUniStringPair::CUniStringPair()
{
	m_nType = 0;
}
CUniStringPair::~CUniStringPair()
{

}
CUniStringPair::CUniStringPair(int nType, CString left, CString right)
{
	m_nType = nType;
	m_strLeft = left;
	m_strRight = right;
}

CUniStringPair& CUniStringPair::operator = (const CUniStringPair& pair)
{
	if (this == &pair) return *this;

	m_nType = pair.m_nType;
	m_strLeft = pair.m_strLeft;
	m_strRight = pair.m_strRight;

	return *this;
}

CUniCfgWrite::CUniCfgWrite()
{
}


CUniCfgWrite::~CUniCfgWrite()
{
	m_pairWrite.clear();
}

BOOL CUniCfgWrite::AddTitle(CString strTitle)
{
	CUniStringPair pair;
	if (strTitle.GetLength() > 0)
	{
		pair.SetType(0);
		pair.SetLeft(strTitle);
		m_pairWrite.push_back(pair);
		return TRUE;
	}
	return FALSE;
}

BOOL CUniCfgWrite::AddOption(CString strLeft, CString strRight)
{
	CUniStringPair pair;
	if (strLeft.GetLength() > 0 && strRight.GetLength() > 0)
	{
		pair.SetType(1);
		pair.SetLeft(strLeft);
		pair.SetRight(strRight);
		m_pairWrite.push_back(pair);
		return TRUE;
	}
	return FALSE;
}

int CUniCfgWrite::GetSize()
{
	return m_pairWrite.size();
}

BOOL CUniCfgWrite::Write(CString strFilePath)
{
	FILE* pFile = NULL;
	CStringA strFilePathA;
	strFilePathA = strFilePath;
	//pFile = fopen(strFilePathA.GetBuffer(0), "w+t");
	errno_t err = fopen_s(&pFile, strFilePathA.GetBuffer(0), "w+t");
	if (err > 0)
	{
		AfxMessageBox(L"Error to write cfg file : error no is (%d)", err);
		return FALSE;
	}
	CStringA strText;
	if (pFile != NULL)
	{
		int nCount = m_pairWrite.size();
		for (int i = 0; i < nCount; i++)
		{
			CUniStringPair pair = m_pairWrite[i];
			if (pair.GetType() == 0) // TITLE
			{
				strText.Format("%s\n", pair.GetLeftA());
			}
			else if (pair.GetType() == 1) // OPTION
			{
				strText.Format("%s=%s\n", pair.GetLeftA(), pair.GetRightA());
			}
			fputs(strText.GetBuffer(0), pFile);
		}
		fclose(pFile);
	}
	
	return TRUE;
}