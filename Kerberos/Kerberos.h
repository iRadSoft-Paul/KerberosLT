
// Kerberos.h : Kerberos 응용 프로그램에 대한 주 헤더 파일
//
#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"       // 주 기호입니다.


// CKerberosApp:
// 이 클래스의 구현에 대해서는 Kerberos.cpp을 참조하십시오.
//

//class CKerberosApp : public CWinApp
class CKerberosApp : public CWinApp
{
public:
	CKerberosApp();

	CString m_strINIPath;
	CString m_strCmdLine;
	HANDLE m_hMutex;
	ULONG_PTR m_gdiplusToken;

	CBrush m_brBack;
	COLORREF m_clrText;
	COLORREF m_clrBack;
	COLORREF m_clrEdge;
	XTPControlTheme m_nTheme;
	int m_nCurSel;
	BOOL m_bInitialLicenseCheck;
// 재정의입니다.
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	BOOL WriteSettingXML();
	BOOL LoadSettingXML();
	BOOL LoadDetectorXML();
	BOOL CheckDemoLicense();
	BOOL CheckRegularLicense();
// 구현입니다.
	CString GetCurrentDirectory();
public:
	UINT  m_nAppLook;
	afx_msg void OnAppAbout();
	DECLARE_MESSAGE_MAP()
};

extern CKerberosApp theApp;
