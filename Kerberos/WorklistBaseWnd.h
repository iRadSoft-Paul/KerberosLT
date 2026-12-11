#pragma once
#include "UniTabFactory.h"
#include "UniButton.h"

#include <vector>
#include <utility>
#include <XTToolkitPro.h>

using namespace std;
// CUniTabBase

const int minTabWidth = 170;
const int minTabHeight = 45;
const int szMenuWnd = 150;
const int gapMenuWidth = 14;
const int gapMenuHeight = 10;

const int buttonMax = 12;
const int buttonNum =7;
const int buttonNumMWL = 4;
const int buttonNumNewPatient = 3;
const int buttonNumEdit = 11;
const int wndNum = 4;
const int TaskbarHeight = 40;

class CUniTabTitle;
class CUniTabWnd;

// CWorklistBaseWnd
class CExamListViewEdit;
class CSearchViewEdit;
class CExamListView;
class CSearchView;
class CThumbView;
class CWorklistFrame;
class CWorklistTaskbarWnd;
class CExamListViewMWL;
class CSearchViewMWL;
class CWorklistBaseWnd : public CWnd
{
	DECLARE_DYNAMIC(CWorklistBaseWnd)

public:
	CWorklistBaseWnd();
	virtual ~CWorklistBaseWnd();
// Variable

	CWorklistFrame* m_pWorklistFrame;
	int m_nTabNo;
	BOOL m_bInitialize;
	vector <CRect> m_vTabRect;
	vector <CUniTabTitle*> m_vTabTitle;
	vector <CUniTabWnd*> m_vTabWnd;
	vector <CRect> m_vBtnRect;
	vector <CUniButton*> m_vBtn;
	vector <CXTPButton*> m_vXTBtn;

	CRect m_rtTabWnd;
	CRect m_rtMenuWnd;
	CWorklistTabWndFac m_WorklistTabFac;
	
	CUniButtonFactory m_UniBtnFac;

	int m_nBtnUseUniWorklist[buttonNum];
	int m_nBtnUseMWL[buttonNumMWL];
	int m_nBtnUseNewPatient[buttonNumNewPatient];
	int m_nBtnUseEdit[buttonNumEdit];
	int m_nWndType;
	CRect m_rtTaskbar;
	CWorklistTaskbarWnd* m_pWorklistTaskbarWnd;
	CFont m_Font;
	float m_fFontHeight;
	CString m_strFontName;
	enum TabIndex {
		wndWorklist = 0,
		wndMWL,
		wndNewPatient,
		wndEdit
	};
	enum BtnSet {
		btnEditInfo = 0,
		btnDCMSend,
		btnImport,
		btnDelete,
		btnClose,
		btnExit,
		btnCreateNew,
		btnCopy,
		btnPaste,
		btnMatch,
		btnMinimize,
		btnConfig
	};

	// Method
	BOOL SetTabNo(int nTab);
	BOOL CalTabRect();
	BOOL CalRightBtnRect();
	BOOL CreateTabWnd();
	BOOL ClearTabWnd();
	BOOL CreateButton();
	BOOL ClearButton();
	static int CallbackNotify(int nBtnID, void* pBtnPack);
	BOOL ActiveTabWnd(int nIndex);
	BOOL SetActiveTitle(int nIndex);
	CUniTabWnd* GetTabWnd(int nIndex);
	CUniTabWnd* GetTabWnd(CString strTab);
	CExamListView* GetExamListView();
	CSearchView* GetSearchView();
	CThumbView* GetThumbView();
	int GetSelectedTabIndex();

	CExamListViewEdit* GetExamListViewEdit();
	CExamListViewEdit* GetExamListViewEditL();
	CExamListViewEdit* GetExamListViewEditR();

	CExamListViewMWL* GetExamListViewMWL();
	CSearchViewMWL* GetSearchViewMWL();
	CSearchViewEdit* GetSearchViewEdit();

	CThumbView* GetThumbViewEdit();
	BOOL DcmSend(int nExamList);
	void InitBtnSetting();
	void BtnPositioning();
	void GetImageFromDCM();
private:
	CToolTipCtrl m_toolTips;

protected:
	BOOL PreTranslateMessage(MSG* pMsg) override;
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnClose();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


