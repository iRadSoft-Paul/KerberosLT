#pragma once

using namespace std;

class CLayoutCombo
{
public:
	CLayoutCombo() { m_nRow = 0, m_nCol = 0; };
	~CLayoutCombo() {};
	// Attribute
	CString m_strLayout;
	int m_nRow;
	int m_nCol;
	int m_nLayoutNum;
	// Operation
	BOOL SetLayoutCombo(CString strLayout);
	int CalLayoutNum();
	int GetRow();
	int GetCol();
};

class CLayoutCBManager
{
public:
	CLayoutCBManager();
	~CLayoutCBManager();

	// Attribute
	vector<CLayoutCombo> m_vLayoutCombo;
	// Operation
	BOOL SortDesc();
	BOOL SortAsc();
	//	BOOL CompareDesc();
	//	BOOL CompareAsc();
	BOOL AddLayoutCB(CString strLayout);
	BOOL DeleteLayoutCB(CString strLayout);
	BOOL DeleteLayoutCB(int nIndex);
	CLayoutCombo GetLayoutCB(int nIndex);
	int GetLayoutComboNum();
	CString GetLayoutString(int nIndex);
	int GetLayoutIndex(int nRow, int nCol);
};

