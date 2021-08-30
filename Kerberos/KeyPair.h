#pragma once
using namespace std;
#include <vector>
#include <utility>

class AFX_EXT_CLASS CKeyPair
{
public:
	CKeyPair();
	~CKeyPair();
	CKeyPair& operator=(CKeyPair& pair);
	CString strLetter;
	CString strSubstitution;
};

class AFX_EXT_CLASS CKeyPairManager
{
	CString m_strOri;
	CStringArray m_strSubArray;
public:
	CKeyPairManager();
	~CKeyPairManager();
	vector<CKeyPair> m_pair[10];

	void KeyInitialize();
	vector<CKeyPair>& GetPair(int nPair);
	void Clear();
};
