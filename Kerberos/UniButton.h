#pragma once
#include "definition.h"
#include <utility>
#include <vector>
using namespace std;

// CUniButton
typedef int(*UniBtnNotify)(int nBtnID, void* pBtnPack);

class CUniButtonEvent
{
public:
	CUniButtonEvent() {
		m_nStep = 0; m_bReset = FALSE; m_pParentWnd = NULL;
	};
	virtual ~CUniButtonEvent() {};
	CString		m_strBtnName;
	int				m_nStep;
	BOOL		m_bReset;
	CWnd*		m_pParentWnd;
};
// CUniButton

class CUniButton : public CWnd
{
	DECLARE_DYNAMIC(CUniButton)

public:
	CUniButton();
	virtual ~CUniButton();
	int m_nBtnID;
	int m_nMode; // 0 - Normal, 1 - Change Status
	int m_nCurStep;

	BOOL m_bHover;
	COLORREF m_bkCol, m_actCol, m_oribkCol, m_oriactCol;
	UniBtnNotify m_pUniBtnNotify;

	CFont m_Font;
	float  m_fFontHeight;
	CString m_strFontName;
	COLORREF m_FontCol;
	COLORREF m_bkTextCol;
	COLORREF m_outLineCol;
	COLORREF m_FontColAct;
	CStringArray m_strText;
	int m_nOutline;
	
	// AddStep and SetText is same.
	void AddStep(CString strStepName);
	void ResetStep();
	//void SetText(CString strText)				{ m_strText.Add(strText); };
	void SetFontName(CString strFont) { m_strFontName = strFont; };
	void SetFontHeight(float fHeight) { m_fFontHeight = fHeight; };
	void SetCurStep(int nStep);
	void SetIcon(UINT resourceId);

private:
	static const int IconSize = 20;
	HICON m_icon = NULL;

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnMouseHover(UINT nFlags, CPoint point);
	afx_msg void OnMouseLeave();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};

class CUniButtonFactory
{
public:
	CUniButtonFactory();
	~CUniButtonFactory();

	int m_nBtnIndex;
	CWnd* m_pParentWnd;
	UniBtnNotify m_pUniBtnNotify;

	void SetParentWnd(CWnd* pParent);
	void RegisterEventHandler(int(*UniBtnNotify)(int nBtnID, void* pBtnPack));
	CWnd* CreateBtn(int nMode, CRect rtBtn, CString strText, CString strFontName, float fFontHeight = 20, COLORREF fontCol = DEFAULT_TAB_OUTLINE_COL, COLORREF fontColAct = DEFAULT_TAB_OUTLINE_COL, COLORREF bkCol = DEFAULT_BK_COL, COLORREF actCol = RGB(220, 220, 220), COLORREF outCol = DEFAULT_TAB_OUTLINE_COL, int nOutline = 1);

	void ClearBtnIndex();
};

