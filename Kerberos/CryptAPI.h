#pragma once

#include <wincrypt.h>
#define ENCRYPT 100
#define DECRYPT 200

class AFX_EXT_CLASS CCryptAPI
{
	CString m_strPassword;
	CStringArray m_arrKey;
public:
	CCryptAPI();
	~CCryptAPI();

	HCRYPTPROV m_hCryptProv;


	CString m_strInput;
	CString m_strOutput;

	CString Encrypt(CString strOrigin);
	CString Decrypt(CString strEncrypted);

	CString SimpleSubstitutionCipher(int nOperation, int nTypeOfSubstitution, CString strInput);

	void Initialize(BOOL bSet = FALSE);
};

