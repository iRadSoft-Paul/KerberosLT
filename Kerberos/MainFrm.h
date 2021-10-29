
// MainFrm.h : CMainFrame 클래스의 인터페이스
//

#pragma once
#include <XTToolkitPro.h>
#include "MasterWnd.h"
#include "UserProfile.h"
#include "tinyxml2.h"
using namespace std;

class CMasterWnd;
class CWorklistFrame;
class CMainFrame : public CFrameWnd
{
public:
	CMainFrame();
protected: 
	DECLARE_DYNAMIC(CMainFrame)

// 특성입니다.
public:
	CWorklistFrame* m_pWorklistFrame;
	
	vector <CMonitorData> m_vMD;
	BOOL m_bInitialized;
	BOOL m_bForceDelete;
	BOOL m_bLoadDAV;
// 작업입니다.
public:
	BOOL WriteSettingXML();
	BOOL LoadSettingXML();

	BOOL InitializeMonitor();
	int GetMonitorNum();
	int m_nDetType;
	CMasterWnd* GetMasterWnd() {
		return &m_wndView;
	};
	BOOL WriteDemographicXML();
	BOOL LoadDemographicXML();

	void ShowWorklist(BOOL bShow);

	BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
	BOOL RemoveAllDirectory(CString strPath, CString strOriginPath, __int64* nSizeDelete, __int64* nSizeDeleted);
	HRESULT DeleteFileRecycleBin(CString strFilename, BOOL useRecycleBin);
	void DeleteTempImage();
	void SetAcqRawImage();

	void ChangeTheme();
	void CreateSendObjectWatcherThread();
	int DlibDllLoad(CString pBasePath);
	int VADAVDllLoad(CString pBasePath);
	BOOL DeleteRawFile();
	void SetAutoCrop();
// 재정의입니다.
public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual BOOL OnCmdMsg(UINT nID, int nCode, void* pExtra, AFX_CMDHANDLERINFO* pHandlerInfo);

// 구현입니다.
public:
	virtual ~CMainFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:  // 컨트롤 모음이 포함된 멤버입니다.
	CStatusBar        m_wndStatusBar;
	CMasterWnd    m_wndView;

	CWnd* LastCapture;
	CRect m_rcIcon;
	CRect m_rcClose;
	DWORD m_LastHit;
	DWORD m_ButtonDown;

// 생성된 메시지 맵 함수
protected:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSetFocus(CWnd *pOldWnd);
	afx_msg void OnApplicationLook(UINT id);
	afx_msg void OnUpdateApplicationLook(CCmdUI* pCmdUI);
	DECLARE_MESSAGE_MAP()

public:
	afx_msg void OnClose();
	afx_msg void OnNcPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
};


