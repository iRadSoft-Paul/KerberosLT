#pragma once
#include <vector>

using namespace std;
class CUniStringPair
{
public:
	CUniStringPair();
	CUniStringPair(int nType, CString left, CString right);
	~CUniStringPair();

	int m_nType;
	CString m_strLeft;
	CString m_strRight;
	int GetType() { return m_nType; };
	CString GetLeft(){ return m_strLeft; };
	CStringA GetLeftA(){ CStringA str; str = m_strLeft; return str; };
	CString GetRight(){ return m_strRight; };
	CStringA GetRightA(){ CStringA str; str = m_strRight; return str; };
	void SetType(int nType){ m_nType = nType; };
	void SetLeft(CString strLeft){ m_strLeft = strLeft; };
	void SetRight(CString strRight){ m_strRight = strRight; };
	CUniStringPair& operator = (const CUniStringPair& pair);
};

class CUniCfgWrite
{
public:
	CUniCfgWrite();
	~CUniCfgWrite();
	vector<CUniStringPair> m_pairWrite;
	BOOL AddTitle(CString strTitle);
	BOOL AddOption(CString strLeft, CString strRight);
	int GetSize();
	BOOL Write(CString strFilePath);
};

