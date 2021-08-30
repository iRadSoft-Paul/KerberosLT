#pragma once


class AFX_EXT_CLASS CRockey
{
private:
	WORD m_hHandle[16], m_P1, m_P2, m_P3, m_P4;
	DWORD m_dwLP1, m_dwLP2;
	BYTE m_bBuffer[1024];
	WORD m_RC[4];
	int m_nHandleIndex;
	BOOL m_bPassed;
	CString m_strPassword;
public:
	CRockey();
	~CRockey();
	BOOL SetRockeyPassword(CString strPwd);
	BOOL SetRockeyPrivateKey(WORD P3, WORD P4);
	void DispErr(WORD retcode);
	DWORD FindKey(int nIndex = 0); // return HID if exist.
	BOOL OpenKey(int nIndex = 0);
	BOOL CloseKey(int nIndex = 0);
	DWORD FindNextKey();
	CString ReadUDZ(int nIndex = 0, int nStart = 0, int nLength = 1024);
	BOOL WriteUDZ(CString strWrite, int nIndex = 0, int nStart = 0, int nLength = 1024);
	CString ReadUserID(int nIndex = 0);
	BOOL WriteUserID(CString strWrite, int nIndex = 0);
	int ReadModuleCount(int nModule, int nIndex = 0);

	int GetHandleIndex() { return m_nHandleIndex; };
	BYTE* GetBuffer() { return m_bBuffer; };
	WORD GetHandle(int nIndex);
	DWORD GetLP(int nType = 0); // Start from 1
};

//class AFX_EXT_CLASS CRockey
//{
//private:
//	WORD m_hHandle[16], m_P1, m_P2, m_P3, m_P4;
//	DWORD m_dwLP1, m_dwLP2;
//	BYTE m_bBuffer[1024];
//	WORD m_RC[4];
//	int m_nHandleIndex;
//public:
//	CRockey();
//	~CRockey();
//	void DispErr(WORD retcode);
//	DWORD FindKey(int nIndex = 0); // return HID if exist.
//	BOOL OpenKey(int nIndex = 0);
//	BOOL CloseKey(int nIndex=0);
//	DWORD FindNextKey();
//	CString ReadUDZ(int nIndex = 0, int nStart = 0, int nLength = 1024);
//	BOOL WriteUDZ(CString strWrite, int nIndex = 0, int nStart = 0, int nLength = 1024);
//	CString ReadUserID(int nIndex = 0);
//	BOOL WriteUserID(CString strWrite, int nIndex = 0);
//	int ReadModuleCount(int nModule, int nIndex = 0);
//
//	int GetHandleIndex() {return m_nHandleIndex; };
//	BYTE* GetBuffer() { return m_bBuffer; };
//	WORD GetHandle(int nIndex);
//	DWORD GetLP(int nType = 0); // Start from 1
//};

