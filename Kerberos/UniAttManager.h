#pragma once
class CUniAttribute;
class CUniAttManager
{
	CObList* m_pAttList;
public:
	CUniAttManager();
	~CUniAttManager();
	BOOL Initialize();
	CUniAttribute* CreateAttribute(int nID, CString strName, CString strDBColumn, int nHeaderColumnWidth = 20, BOOL bUse = FALSE);
	BOOL SetAttributeUse(int nID, BOOL bUse);
	CUniAttribute* GetAttribute(int nID);
	CUniAttribute* GetAttribute(CString strName);
	int GetSize();
};

