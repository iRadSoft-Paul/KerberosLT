#pragma once

// CDemographicManager 명령 대상입니다.
#include "tinyxml2.h"

class CDemographicElement : public CObject
{
public:
	CDemographicElement()
	{
		m_ptRowCol = CPoint(0, 0);
		m_nTag = 0;
	};
	virtual ~CDemographicElement();
	CDemographicElement& operator=(CDemographicElement& demoele);
public:
	CString m_strModality;
	CString m_strDesc;
	CString m_strValue;
	CString m_strTag;
	CString m_strPrefix;
	CString m_strPostfix;
	CString m_strDataType;
	CPoint m_ptRowCol;
	long m_nTag;

public:
	void	Clean();
	BOOL    SetRowCol(int nRow, int nCol); // max 20, 5
	CPoint  GetRowCol();
	BOOL    SetTag(long Tag, CString strTag);
	long     GetTag();
	CString GetTagString();

	void SetModality(CString strModality) { m_strModality = strModality; };
	void SetValue(CString strValue) { m_strValue = strValue; };
	void SetDesc(CString strDesc) { m_strDesc = strDesc; };
	void SetPrefix(CString strPrefix) { m_strPrefix = strPrefix; };
	void SetPostfix(CString strPostfix) { m_strPostfix = strPostfix; };
	void SetDataType(CString strDataType) { m_strDataType = strDataType; };
	CString GetModality() { return	m_strModality; };
	CString GetValue() { return	m_strValue; };
	CString GetDesc() { return	m_strDesc; };
	CString GetPrefix() { return	m_strPrefix; };
	CString GetPostfix() { return	m_strPostfix; };
	CString GetDataType() { return	m_strDataType; };
};
class CDemographicManager : public CObject
{
public:
	CDemographicManager();
	virtual ~CDemographicManager();
	CObList* m_pDemographicList;
	CStringArray m_strDefinedModality;
	void Initialize();
	void Clean();
	//BOOL LoadDemographic(CString strFilePath);
	void Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);
	void Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot);

	POSITION GetFirstPosition();
	CDemographicElement* GetNextDemographic(POSITION& pos);
	BOOL AddDemobraphicListTail(CString strModality, CString strTag, CString strDesc, CString strRow, CString strCol, CString strPrefix, CString strPostfix, CString strDataType);
	BOOL AddTail(CDemographicElement* pDemoEle);
	BOOL CheckDefinedModality(CString strModality);
};


