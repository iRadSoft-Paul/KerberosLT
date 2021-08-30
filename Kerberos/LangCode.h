#pragma once

#include <vector>
using namespace std;

#define ISO_IR_6			0
#define ISO_IR_100_LATIN_1	1
#define ISO_IR_101_LATIN_2	2
#define ISO_IR_109_LATIN_3	3
#define ISO_IR_110_LATIN_4	4
#define ISO_IR_144_CYRILLIC	5
#define ISO_IR_127_ARABIC	6
#define ISO_IR_126_GREEK	7
#define ISO_IR_138_HEBREW	8
#define ISO_IR_148_LATIN_5	9
#define ISO_IR_13_JP		10
#define ISO_IR_166_THAI		11
#define ISO_IR_87_JP		12
#define ISO_IR_159_JP		13
#define ISO_IR_149_KR		14
#define ISO_IR_58_SIM_CN	15
#define ISO_IR_192_UTF8		16
#define WIN_CODE_PAGE		17

class CLangCode
{
private:
	CStringArray m_arrLang;
	CStringArray m_arrDefinedTerm;
public:
	CLangCode();
	~CLangCode();

	int m_nEncodeLang;
	int m_nDecodeLang;

	CString GetLang(int nIndex) { return m_arrLang[nIndex]; };
	CString GetDefTerm(int nIndex) { return m_arrDefinedTerm[nIndex]; };
	char* EncodeFromUTF16(int nEncodeIdx, CString strSrc); // UTF16 is used for UNICODE in Windows.
														   //char* EncodeFromUTF16(int nEncodeIdx, CStringA strSrc); // UTF16 is used for UNICODE in Windows.
	CString DecodeToUTF16(int nEncodedIdx, char* strSrc);
	int GetSize() { return m_arrLang.GetCount(); };
};