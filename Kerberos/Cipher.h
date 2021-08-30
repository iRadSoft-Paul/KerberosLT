#pragma once
#include "KeyPair.h"
using namespace std;
#include <vector>
class AFX_EXT_CLASS CCipher
{
	CKeyPairManager m_keyPairM;
	CString m_strOrder;
	vector<int> m_order;
public:
	CCipher();
	~CCipher();

	void GenEncryptOrder();

	CString SubstitutionEncrypt(CString strInput, int nKey);
	CString SubstitutionDecrypt(CString strInput, int nKey);
	CString ComplexSubstitutionEncrypt(CString strInput);
	CString ComplexSubstitutionDecrypt(CString strInput);
};

