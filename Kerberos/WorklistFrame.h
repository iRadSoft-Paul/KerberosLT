#pragma once

const int maxTabWorklist = 4;

// CWorklistFrame 프레임입니다.
class CWorklistBaseWnd;
class CWorklistFrame : public CFrameWnd
//class CWorklistFrame : public CWnd
{
	DECLARE_DYNCREATE(CWorklistFrame)
protected:
public:
	CWorklistFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CWorklistFrame();
public:
	CWorklistFrame(CWnd* pParentWnd, CRect rtClient, int nType);
	enum wls {
		UNIWORKLIST = 1,
		MWL = 2,
		NEWPATIENT = 3,
		EDIT = 4
	};
	BOOL m_bInitialize;
	//CWorklistBaseWnd* m_pTab[4];
	CWorklistBaseWnd* m_pWorklistBase;
	void SetDetAlias();
//protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
};


