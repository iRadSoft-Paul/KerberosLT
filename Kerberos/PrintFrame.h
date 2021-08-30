#pragma once
#include "PrintWnd.h"
#include "PrintBarDlg.h"
//#include "PrintDialogBarDlg.h"

// CPrintFrame frame
class CMasterWnd;
class CPrintWnd;
class CStudy;
class CPrintFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CPrintFrame)
protected:
public:
	CPrintFrame();           // protected constructor used by dynamic creation
	virtual ~CPrintFrame();
public:
	CPrintFrame(CWnd* pParentWnd, CRect rtClient, CStudy* pStudy = NULL);
	CDialogBar	m_wndDlgBar;
	CPrintBarDlg m_DlgBar;
	//CPrintDialogBarDlg	m_DlgBar;
	CMasterWnd* m_pMasterWnd;
	CString		m_strAppPath;
	CPrintWnd	m_wndView;
	CStudy*		m_pStudy;
	BOOL m_bMouseIn;
	// operation
	void Clean();
	void Close();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnClose();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	virtual void PostNcDestroy();
//	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
//	afx_msg void OnMouseLeave();
//	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


