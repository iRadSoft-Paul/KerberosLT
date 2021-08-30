// DemographicManager.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DemographicManager.h"

CDemographicElement::~CDemographicElement()
{

};

void	CDemographicElement::Clean()
{
	m_strModality.Empty();
	m_strDesc.Empty();
	m_strValue.Empty();
	m_strTag.Empty();
	m_ptRowCol = CPoint(0, 0);
	m_nTag = 0;
}

CDemographicElement& CDemographicElement::operator = (CDemographicElement& demoele)
{
	if (this == &demoele) return *this;

	m_strModality = demoele.m_strModality;
	m_strDesc = demoele.m_strDesc;
	m_strValue = demoele.m_strValue;
	m_strTag = demoele.m_strTag;
	m_strDataType = demoele.m_strDataType;
	m_strPrefix = demoele.m_strPrefix;
	m_strPostfix = demoele.m_strPostfix;
	m_ptRowCol = demoele.m_ptRowCol;
	m_nTag = demoele.m_nTag;

	return *this;
}

// CDemographicElement
BOOL    CDemographicElement::SetRowCol(int nRow, int nCol)
{
	if ((nRow > -1 && nCol > -1) && (nRow < 20 && nCol < 5))
	{
		m_ptRowCol.x = nRow;
		m_ptRowCol.y = nCol;
		return TRUE;
	}
	return FALSE;
}
CPoint  CDemographicElement::GetRowCol()
{
	return m_ptRowCol;
}
BOOL    CDemographicElement::SetTag(long Tag, CString strTag)
{
	if (Tag > 0)
	{
		m_nTag = Tag;
		m_strTag = strTag;
		return TRUE;
	}
	return FALSE;
}
long     CDemographicElement::GetTag()
{
	return m_nTag;
}

CString CDemographicElement::GetTagString()
{
	return m_strTag;
}
// CDemographicManager

CDemographicManager::CDemographicManager()
{	
	m_pDemographicList = new CObList;
}

CDemographicManager::~CDemographicManager()
{
	if (m_pDemographicList != NULL)
	{
		POSITION pos = NULL;
		pos = m_pDemographicList->GetHeadPosition();
		while (pos)
		{
			CDemographicElement* pDemoEle = (CDemographicElement*)m_pDemographicList->GetNext(pos);
			delete pDemoEle;
		}
		m_pDemographicList->RemoveAll();
		delete m_pDemographicList;
	}
}


// CDemographicManager member functions
void CDemographicManager::Initialize()
{

}
void CDemographicManager::Clean()
{

}
POSITION CDemographicManager::GetFirstPosition()
{
	if (m_pDemographicList != NULL)
	{
		return m_pDemographicList->GetHeadPosition();
	}
	else
		return NULL;
}

CDemographicElement* CDemographicManager::GetNextDemographic(POSITION& pos)
{
	if (m_pDemographicList != NULL)
	{
		CDemographicElement* pDemoEle = (CDemographicElement*)m_pDemographicList->GetNext(pos);
		return pDemoEle;
	}
	else
	{
		UniTrace(L"DemographicList is NULL");
	}
	return NULL;
}

void CDemographicManager::Save(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	tinyxml2::XMLError eResult;
	CStringA strModalityA, strTagA, strDescA, strRowA, strColA, strPrefixA, strDataTypeA, strPostfixA;
	CString strModality, strTag, strDesc, strRow, strCol, strPrefix, strDataType, strPostfix;

	tinyxml2::XMLElement * pElement = NULL;

	POSITION pos = GetFirstPosition();
	while (pos)
	{
		CDemographicElement* pDemoEle = GetNextDemographic(pos);
		CPoint ptRowCol = pDemoEle->GetRowCol();
		strRow.Format(L"%d", ptRowCol.x);
		strCol.Format(L"%d", ptRowCol.y);

		strModalityA = strModality = pDemoEle->GetModality();
		strTagA = strTag = pDemoEle->GetTagString();
		strDescA = strDesc = pDemoEle->GetDesc();
		strPrefixA = strPrefix = pDemoEle->GetPrefix();
		strDataTypeA = strDataType = pDemoEle->GetDataType();
		strPostfixA = strPostfix = pDemoEle->GetPostfix();
		strRowA = strRow;
		strColA = strCol;

		pElement = pDoc->NewElement("DemographicElement");;

		pElement->SetAttribute("Modality", strModalityA);
		pElement->SetAttribute("Tag", strTagA);
		pElement->SetAttribute("Description", strDescA);
		pElement->SetAttribute("Row", strRowA);
		pElement->SetAttribute("Col", strColA);
		pElement->SetAttribute("Prefix", strPrefixA);
		pElement->SetAttribute("Postfix", strPostfixA);
		pElement->SetAttribute("DataType", strDataTypeA);
		pRoot->InsertEndChild(pElement);
	}
	//pRoot->InsertFirstChild(pElement);

}
void CDemographicManager::Load(tinyxml2::XMLDocument* pDoc, tinyxml2::XMLNode* pRoot)
{
	tinyxml2::XMLError eResult;
	tinyxml2::XMLElement * pElement = NULL;
	pElement = pRoot->FirstChildElement("DemographicElement");
	if (pElement == nullptr) return;//XML_ERROR_PARSING_ELEMENT;

	CStringA strModalityA, strTagA, strDescA, strRowA, strColA, strPrefixA, strDataTypeA, strPostfixA;
	CString strModality, strTag, strDesc, strRow, strCol, strPrefix, strDataType, strPostfix;
	/*
	strModality = strModalityA = pElement->Attribute("Modality");
	strTag		= strTagA = pElement->Attribute("Tag");
	strDesc		= strDescA = pElement->Attribute("Description");
	strRow		= strRowA = pElement->Attribute("Row");
	strCol		= strColA = pElement->Attribute("Col");

	AddDemobraphicListTail(strModality, strTag, strDesc, strRow, strCol);
	*/
	while (pElement)
	{
		strModality = strModalityA = pElement->Attribute("Modality");
		strTag = strTagA = pElement->Attribute("Tag");
		strDesc = strDescA = pElement->Attribute("Description");
		strRow = strRowA = pElement->Attribute("Row");
		strCol = strColA = pElement->Attribute("Col");
		strPrefix = strPrefixA = pElement->Attribute("Prefix");
		strPostfix = strPostfixA = pElement->Attribute("Postfix");
		strDataType = strDataTypeA = pElement->Attribute("DataType");

		AddDemobraphicListTail(strModality, strTag, strDesc, strRow, strCol, strPrefix, strPostfix, strDataType);
		pElement = pElement->NextSiblingElement();
	}
}

//strGTag.Format(_T("%04x"), uGTag);
//strETag.Format(_T("%04x"), uETag);
//UINT nGroup = wcstoul(strGen.GetBuffer(0), NULL, 16);   // _wtol(strGen.GetBuffer(0));
//UINT nElement = wcstoul(strTag.GetBuffer(0), NULL, 16); //_wtol(strTag.GetBuffer(0));
//nGroup = nGroup << 16;
//UINT nTag = nGroup | nElement;
BOOL CDemographicManager::AddDemobraphicListTail(CString strModality, CString strTag, CString strDesc, CString strRow, CString strCol, CString strPrefix, CString strPostfix, CString strDataType)
{
	long nTag = 0, nRow = 0, nCol = 0;

	CDemographicElement* pDemoEle = new CDemographicElement;

	// for checking defined modality type.
	int nCount = m_strDefinedModality.GetCount();
	BOOL bFind = FALSE;
	for (int i = 0; i < nCount; i++)
	{
		CString str = m_strDefinedModality.GetAt(i);
		if (str == strModality)
		{
			bFind = TRUE;
			break;
		}
	}
	if (bFind == FALSE)
		m_strDefinedModality.Add(strModality);


	pDemoEle->SetModality(strModality);
	nTag = wcstoul(strTag.GetBuffer(0), NULL, 16);
	pDemoEle->SetTag(nTag, strTag);
	pDemoEle->SetDesc(strDesc);
	pDemoEle->SetPrefix(strPrefix);
	pDemoEle->SetPostfix(strPostfix);
	pDemoEle->SetDataType(strDataType);

	nRow = _tstoi(strRow);
	nCol = _tstoi(strCol);
	pDemoEle->SetRowCol(nRow, nCol);
	if (m_pDemographicList != NULL)
	{
		m_pDemographicList->AddTail((CObject*)pDemoEle);
		return TRUE;
	}
	else
		return FALSE;
	
}

BOOL CDemographicManager::AddTail(CDemographicElement* pDemoEle)
{
	if (pDemoEle != NULL)
	{
		if (m_pDemographicList != NULL)
		{
			m_pDemographicList->AddTail((CObject*)pDemoEle);
			return TRUE;
		}
		else
			return FALSE;
	}
	return FALSE;
}

BOOL CDemographicManager::CheckDefinedModality(CString strModality)
{
	int nCount = m_strDefinedModality.GetCount();
	for (int i = 0; i < nCount; i++)
	{
		CString str = m_strDefinedModality.GetAt(i);
		if (str == strModality)
		{
			return TRUE;
		}
	}
	return FALSE;
}