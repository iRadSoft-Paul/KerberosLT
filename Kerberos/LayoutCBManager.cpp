#include "stdafx.h"
#include "LayoutCBManager.h"

BOOL CompareDesc(CLayoutCombo prev, CLayoutCombo next);
BOOL CompareAsc(CLayoutCombo prev, CLayoutCombo next);



int CLayoutCombo::CalLayoutNum()
{
	if (m_nRow > 0 && m_nCol > 0)
	{
		m_nLayoutNum = m_nRow * m_nCol;
	}
	return m_nLayoutNum;
}

int CLayoutCombo::GetRow()
{
	int nLength = 0, nPosX = 0;
	m_nRow = 0;

	if (m_strLayout.GetLength() > 0)
	{
		CString str, strRow, strCol;
		m_strLayout.Trim(_T(' '));
		m_strLayout.MakeUpper();

		nLength = m_strLayout.GetLength();
		nPosX = m_strLayout.Find(_T('X'));
		strRow = m_strLayout.Left(nPosX);
		strRow.Trim(_T(' '));
		m_nRow = _tstoi(strRow);
	}
	return m_nRow;
}

int CLayoutCombo::GetCol()
{
	int nLength = 0, nPosX = 0;
	m_nCol = 0;

	if (m_strLayout.GetLength() > 0)
	{
		CString str, strRow, strCol;
		m_strLayout.Trim(_T(' '));
		m_strLayout.MakeUpper();

		nLength = m_strLayout.GetLength();
		nPosX = m_strLayout.Find(_T('X'));
		strCol = m_strLayout.Right(nLength - (nPosX + 1));
		strCol.Trim(_T(' '));
		m_nCol = _tstoi(strCol);
	}
	return m_nCol;
}

BOOL CLayoutCombo::SetLayoutCombo(CString strLayout)
{
	if (strLayout.GetLength() > 0)
	{
		m_strLayout = strLayout;
		GetRow();
		GetCol();
		CalLayoutNum();
		return TRUE;
	}
	return FALSE;
}

CLayoutCBManager::CLayoutCBManager()
{

}


CLayoutCBManager::~CLayoutCBManager()
{
	m_vLayoutCombo.clear();
}


BOOL CLayoutCBManager::SortDesc()
{
	sort(m_vLayoutCombo.begin(), m_vLayoutCombo.end(), CompareDesc);
	return TRUE;
}

BOOL CLayoutCBManager::SortAsc()
{
	sort(m_vLayoutCombo.begin(), m_vLayoutCombo.end(), CompareAsc);
	return TRUE;
}

BOOL CompareDesc(CLayoutCombo prev, CLayoutCombo next)
{
	BOOL bResult = FALSE;
	prev.CalLayoutNum();
	next.CalLayoutNum();
	if (prev.m_nLayoutNum < next.m_nLayoutNum)
	{
		bResult = FALSE;
	}
	else if (prev.m_nLayoutNum > next.m_nLayoutNum)
	{
		bResult = TRUE;
	}
	else // same
	{
		int nPrev = prev.GetRow(), nNext = next.GetRow();
		if (nPrev < nNext)
		{
			bResult = FALSE;
		}
		else if (nPrev > nNext)
		{
			bResult = TRUE;
		}
		else // predict no case
		{
			bResult = FALSE;
		}
	}
	return bResult;

}

BOOL CompareAsc(CLayoutCombo prev, CLayoutCombo next)
{
	BOOL bResult = FALSE;
	prev.CalLayoutNum();
	next.CalLayoutNum();
	if (prev.m_nLayoutNum > next.m_nLayoutNum)
	{
		bResult = FALSE;
	}
	else if (prev.m_nLayoutNum < next.m_nLayoutNum)
	{
		bResult = TRUE;
	}
	else // same
	{
		int nPrev = prev.GetRow(), nNext = next.GetRow();
		if (nPrev > nNext)
		{
			bResult = FALSE;
		}
		else if (nPrev < nNext)
		{
			bResult = TRUE;
		}
		else // predict no case
		{
			bResult = FALSE;
		}
	}
	return bResult;
}

BOOL CLayoutCBManager::AddLayoutCB(CString strLayout)
{
	if (strLayout.GetLength() > 0)
	{
		CLayoutCombo layoutCombo;
		layoutCombo.SetLayoutCombo(strLayout);
		m_vLayoutCombo.push_back(layoutCombo);
		SortDesc();
	}
	return TRUE;
}

CLayoutCombo CLayoutCBManager::GetLayoutCB(int nIndex)
{
	CLayoutCombo layoutCombo;

	layoutCombo = m_vLayoutCombo.at(nIndex);

	return layoutCombo;
}

BOOL CLayoutCBManager::DeleteLayoutCB(CString strLayout)
{
	int nCount = m_vLayoutCombo.size();
	for (int i = 0; i < nCount; i++)
	{
		CLayoutCombo layoutCombo = m_vLayoutCombo.at(i);
		if (layoutCombo.m_strLayout == strLayout)
		{
			m_vLayoutCombo.erase(m_vLayoutCombo.begin() + i);
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CLayoutCBManager::DeleteLayoutCB(int nIndex)
{
	int nCount = m_vLayoutCombo.size();
	for (int i = 0; i < nCount; i++)
	{
		if (i == nIndex)
		{
			m_vLayoutCombo.erase(m_vLayoutCombo.begin() + i);
			return TRUE;
		}
	}
	return FALSE;
}

int CLayoutCBManager::GetLayoutComboNum()
{
	return m_vLayoutCombo.size();
}

CString CLayoutCBManager::GetLayoutString(int nIndex)
{
	CLayoutCombo layoutCombo = m_vLayoutCombo.at(nIndex);
	return layoutCombo.m_strLayout;
}

int CLayoutCBManager::GetLayoutIndex(int nRow, int nCol)
{
	CLayoutCombo layoutCombo;
	int nCount = m_vLayoutCombo.size();
	for (int i = 0; i < nCount; i++)
	{
		layoutCombo = m_vLayoutCombo.at(i);
		if (layoutCombo.GetRow() == nRow && layoutCombo.GetCol() == nCol)
		{
			return i;
		}
	}
	return -1;
}