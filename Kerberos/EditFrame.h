#pragma once

#include <XTToolkitPro.h>
#include "FixedSplitterWnd.h"
// CEditFrame 프레임입니다.
class CSearchViewEdit;
class CExamListViewEdit;
class CThumbView;

const int SearchView_Height_Edit = 100;
const int ThumbnailView_Height_Edit = 150;

class CEditFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CEditFrame)
protected:
public:
	CEditFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CEditFrame();

	int m_nSelected; // 0 is left. 1 is right. view loc

	CFixedSplitterWnd m_wndMainSplit, m_wndSubSplit, m_wndSubSplit2;
	CSearchViewEdit* m_pSearchVL, *m_pSearchVR;
	CExamListViewEdit* m_pExamListVL, *m_pExamListVR;
	CThumbView* m_pThumbVL, *m_pThumbVR;

	BOOL m_bViewCreated;

	CString m_strSelectedStudyInstanceUID;
	int m_nSelectedLoc;

	BOOL CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	BOOL CallbackFunc(int nViewType, int nCommand);
	CFormView* GetFormViewPointer(int nType);
	void SetSelection(int nSelect) { m_nSelected = nSelect; };
	int GetSelection() { return m_nSelected; };
	void RefreshWorklistAndSelect(CString strStudyInstanceUID, int nLoc);
	void RunRefreshWorklist(CString strStudyInstanceUID, int nLoc, int nTime);
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


