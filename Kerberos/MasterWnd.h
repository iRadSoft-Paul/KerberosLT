
// MasterWnd.h : CMasterWnd 클래스의 인터페이스
//


#pragma once
#include "UniTabFactory.h"
#include "UniButton.h"

#include <vector>
#include <utility>
#include <XTToolkitPro.h>

using namespace std;
// CUniTabBase

const int minMainTabWidth = 50;
const int minMainTabHeight = 180;
const int szToolWndWidth = 200;
//const int gapMenuWidth = 20;
//const int gapMenuHeight = 10;
//const int buttonNum = 10;
const int mainTaskbarHeight = 40;

class CUniMasterTabTitle;
class CUniMasterTabWnd;

enum MASTER_WND {
	M_WLS = 0,
	M_CAP = 1,
	M_CONF = 2,
	M_STI = 3,
	M_PROCESS = 4
};

// CMasterWnd 창
class CPrintWnd;
class CPrintFrame;
class CWorklistTaskbarWnd;
class CMasterWnd : public CWnd
{
// 생성입니다.
public:
	CMasterWnd();

// 특성입니다.
public:
	int m_nTabNo;
	BOOL m_bInitialize;

	vector <CRect> m_vTabRect;
	vector <CUniMasterTabTitle*> m_vTabTitle;
	
	CRect m_rtTabWnd;
	vector <CUniMasterTabWnd*> m_vTabWnd;

	CUniMasterTabWndFac m_UniMasterTabFac;
	//CUniButtonFactory m_UniBtnFac;

	CRect m_rtTaskbar;
	CWorklistTaskbarWnd* m_pWorklistTaskbarWnd;

	CFont m_Font;
	float m_fFontHeight;
	CString m_strFontName;

	CPrintWnd*		m_pPrintWnd;
	CPrintFrame*	m_pPrintFrame;

	int m_nPatientWnd;
// 작업입니다.
public:
	BOOL SetTabNo(int nTab);
	BOOL CalTabRect();
	BOOL CreateTabWnd();
	BOOL ClearTabWnd();
	BOOL ActiveTabWnd(int nIndex);
	BOOL SetActiveTitle(int nIndex);

	CUniMasterTabWnd* GetMasterTabWnd(int nType);

	BOOL OnDeleteKeyIn();
	BOOL ChangeImageLayout(int nRow, int nCol, BOOL bReturn = FALSE);
	BOOL ChangeImageLayout(int nRow, int nCol, int nSelectedImageNo, BOOL bReturn);
	BOOL PageUpDown(BOOL bUP);

	BOOL CreatePrintFrame();
	BOOL SetPrintStudy();
	BOOL ExportImage();

	void SetDetAlias();
	int GetPatientWndNum() { return m_nPatientWnd; };
// 재정의입니다.
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);

// 구현입니다.
public:
	virtual ~CMasterWnd();

	// 생성된 메시지 맵 함수
protected:
	afx_msg void OnPaint();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};

