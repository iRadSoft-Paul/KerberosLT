#pragma once


// CMsgBox

class CMsgBox : public CWnd
{
	DECLARE_DYNAMIC(CMsgBox)

public:
	CMsgBox();
	CMsgBox(CWnd* pParent);
	virtual ~CMsgBox();
	CString m_Caption;
	BOOL m_bChildCreated;

	void SetParent(CWnd* pParent);
	int MessageBox(CString sMsg, CString sCaption, UINT nSleep,
		UINT nFlags, bool bAutoClose = true /*Default*/);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	afx_msg void OnPaint();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


