#include "stdafx.h"
#include "LangCode.h"


CLangCode::CLangCode()
{
	m_nEncodeLang = 0;
	m_nDecodeLang = 0;
	m_arrLang.Add(L"ISO IR 6");
	m_arrLang.Add(L"ISO IR 100 (Latin 1)");
	m_arrLang.Add(L"ISO IR 101 (Latin 2)");
	m_arrLang.Add(L"ISO IR 109 (Latin 3)");
	m_arrLang.Add(L"ISO IR 110 (Latin 4)");
	m_arrLang.Add(L"ISO IR 144 (Cyrillic)");
	m_arrLang.Add(L"ISO IR 127 (Arabic)");
	m_arrLang.Add(L"ISO IR 126 (Greek)");
	m_arrLang.Add(L"ISO IR 138 (Hebrew)");
	m_arrLang.Add(L"ISO IR 148 (Latin 5)");
	m_arrLang.Add(L"ISO IR 13  (Japanese)");
	m_arrLang.Add(L"ISO IR 166 (Thai)");
	m_arrLang.Add(L"ISO 2022 IR 87  (Japanese)");
	m_arrLang.Add(L"ISO 2022 IR 159 (Japanese)");
	m_arrLang.Add(L"ISO 2022 IR 149 (Korean)");
	m_arrLang.Add(L"ISO 2022 IR 58  (Simplified Chinese)");
	m_arrLang.Add(L"ISO IR 192 (UTF8)");
	m_arrLang.Add(L"No Conversion (Window Code Page)");

	m_arrDefinedTerm.Add(L"ISO_IR 6");
	m_arrDefinedTerm.Add(L"ISO_IR 100");
	m_arrDefinedTerm.Add(L"ISO_IR 101");
	m_arrDefinedTerm.Add(L"ISO_IR 109");
	m_arrDefinedTerm.Add(L"ISO_IR 110");
	m_arrDefinedTerm.Add(L"ISO_IR 144");
	m_arrDefinedTerm.Add(L"ISO_IR 127");
	m_arrDefinedTerm.Add(L"ISO_IR 126");
	m_arrDefinedTerm.Add(L"ISO_IR 138");
	m_arrDefinedTerm.Add(L"ISO_IR 148");
	m_arrDefinedTerm.Add(L"ISO_IR 13");
	m_arrDefinedTerm.Add(L"ISO_IR 166");
	m_arrDefinedTerm.Add(L"\\ISO 2022 IR 87");
	m_arrDefinedTerm.Add(L"\\ISO 2022 IR 159");
	m_arrDefinedTerm.Add(L"\\ISO 2022 IR 149");
	m_arrDefinedTerm.Add(L"\\ISO 2022 IR 58");
	m_arrDefinedTerm.Add(L"\\ISO_IR 192");
	m_arrDefinedTerm.Add(L"");
}


CLangCode::~CLangCode()
{
	m_arrLang.RemoveAll(); m_arrDefinedTerm.RemoveAll();
}


char* CLangCode::EncodeFromUTF16(int nEncodeIdx, CString strSrc) // UTF16 is used for UNICODE in Windows.
																 //char* CLangCode::EncodeFromUTF16(int nEncodeIdx, CStringA strSrc) // UTF16 is used for UNICODE in Windows.
{
	int nLen = 0, nLangCode = 0;

	m_nEncodeLang = nEncodeIdx;
	switch (m_nEncodeLang)
	{
	case ISO_IR_6:
		nLangCode = 28591;
		break;
	case ISO_IR_100_LATIN_1:
		nLangCode = 28591;
		break;
	case ISO_IR_101_LATIN_2:
		nLangCode = 28592;
		break;
	case ISO_IR_109_LATIN_3:
		nLangCode = 28593;
		break;
	case ISO_IR_110_LATIN_4:
		nLangCode = 28594;
		break;
	case ISO_IR_144_CYRILLIC:
		nLangCode = 28595;
		break;
	case ISO_IR_127_ARABIC:
		nLangCode = 28596;
		break;
	case ISO_IR_126_GREEK:
		nLangCode = 28597;
		break;
	case ISO_IR_138_HEBREW:
		nLangCode = 28598;
		break;
	case ISO_IR_148_LATIN_5:
		nLangCode = 28599;
		break;
	case ISO_IR_13_JP:
		nLangCode = 50222;
		break;
	case ISO_IR_166_THAI:
		nLangCode = 874;
		break;
	case ISO_IR_87_JP:
		nLangCode = 20932;
		break;
	case ISO_IR_159_JP:
		nLangCode = 51932;
		break;
	case ISO_IR_149_KR:
		nLangCode = 50225;
		//nLangCode = 51949;
		break;
	case ISO_IR_58_SIM_CN:
		nLangCode = 50227;
		break;
	case ISO_IR_192_UTF8:
		nLangCode = CP_UTF8;
		break;
	case WIN_CODE_PAGE:
		nLangCode = CP_ACP;
		break;
	}

	// Get the length of encoded language
	if ((nLangCode >= 50220 && nLangCode <= 50230) || (nLangCode >= 57002 && nLangCode <= 57011) || nLangCode == 65000)
	{
		nLen = WideCharToMultiByte(nLangCode, 0, strSrc, -1, NULL, 0, 0, 0);
	}
	else
	{
		nLen = WideCharToMultiByte(nLangCode, WC_NO_BEST_FIT_CHARS | WC_COMPOSITECHECK | WC_DEFAULTCHAR, strSrc, -1, NULL, 0, 0, 0);
	}


	LPSTR pEncLang = NULL;
	pEncLang = new char[nLen];
	ZeroMemory(pEncLang, sizeof(char)*nLen);
	if ((nLangCode >= 50220 && nLangCode <= 50230) || (nLangCode >= 57002 && nLangCode <= 57011) || nLangCode == 65000)
	{
		WideCharToMultiByte(nLangCode, 0, strSrc, -1, pEncLang, nLen, 0, 0);
	}
	else
	{
		WideCharToMultiByte(nLangCode, WC_NO_BEST_FIT_CHARS | WC_COMPOSITECHECK | WC_DEFAULTCHAR, strSrc, -1, pEncLang, nLen, 0, 0);
	}
	return pEncLang;
}

CString CLangCode::DecodeToUTF16(int nEncodedIdx, char* strSrc)
{
	CString strDecoded;
	int nLen = 0, nLangCode = 0;

	m_nDecodeLang = nEncodedIdx;
	switch (m_nDecodeLang)
	{
	case ISO_IR_6:
		nLangCode = 28591;
		break;
	case ISO_IR_100_LATIN_1:
		nLangCode = 28591;
		break;
	case ISO_IR_101_LATIN_2:
		nLangCode = 28592;
		break;
	case ISO_IR_109_LATIN_3:
		nLangCode = 28593;
		break;
	case ISO_IR_110_LATIN_4:
		nLangCode = 28594;
		break;
	case ISO_IR_144_CYRILLIC:
		nLangCode = 28595;
		break;
	case ISO_IR_127_ARABIC:
		nLangCode = 28596;
		break;
	case ISO_IR_126_GREEK:
		nLangCode = 28597;
		break;
	case ISO_IR_138_HEBREW:
		nLangCode = 28598;
		break;
	case ISO_IR_148_LATIN_5:
		nLangCode = 28599;
		break;
	case ISO_IR_13_JP:
		nLangCode = 50222;
		break;
	case ISO_IR_166_THAI:
		nLangCode = 874;
		break;
	case ISO_IR_87_JP:
		nLangCode = 20932;
		break;
	case ISO_IR_159_JP:
		nLangCode = 51932;
		break;
	case ISO_IR_149_KR:
		nLangCode = 50225;
		break;
	case ISO_IR_58_SIM_CN:
		nLangCode = 50227;
		break;
	case ISO_IR_192_UTF8:
		nLangCode = CP_UTF8;
		break;
	case WIN_CODE_PAGE:
		nLangCode = CP_ACP;
		break;
	}
	//nLen = WideCharToMultiByte(nLangCode, WC_NO_BEST_FIT_CHARS | WC_COMPOSITECHECK | WC_DEFAULTCHAR, strSrc, -1, NULL, 0, 0, 0);
	if ((nLangCode >= 50220 && nLangCode <= 50230) || (nLangCode >= 57002 && nLangCode <= 57011) || nLangCode == 65000)
	{
		nLen = MultiByteToWideChar(nLangCode, 0, strSrc, -1, NULL, 0);
	}
	else
	{
		nLen = MultiByteToWideChar(nLangCode, MB_PRECOMPOSED, strSrc, -1, NULL, 0);
	}
	LPWSTR pEncLang = NULL;
	pEncLang = new wchar_t[nLen];
	ZeroMemory(pEncLang, sizeof(wchar_t)*nLen);
	if ((nLangCode >= 50220 && nLangCode <= 50230) || (nLangCode >= 57002 && nLangCode <= 57011) || nLangCode == 65000)
	{
		int ret = MultiByteToWideChar(nLangCode, 0, strSrc, -1, pEncLang, nLen);
	}
	else
	{
		int ret = MultiByteToWideChar(nLangCode, MB_PRECOMPOSED, strSrc, -1, pEncLang, nLen);
	}

	strDecoded = pEncLang;
	delete[] pEncLang;
	return strDecoded;
}
