#pragma once

#include <XTToolkitPro.h>
#include "FixedSplitterWnd.h"

#include "SearchView.h"
#include "ExamListView.h"
#include "ThumbView.h"

const int SearchView_Height_MWL = 65;
// CModalityWorklistFrame 프레임입니다.
class CSearchViewMWL;
class CExamListViewMWL;
class CModalityWorklistFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CModalityWorklistFrame)
protected:
public:
	CModalityWorklistFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CModalityWorklistFrame();
	CFixedSplitterWnd m_wndMainSplit, m_wndSubSplit, m_wndSubSplit2;
	CSearchViewMWL* m_pSearchV;
	CExamListViewMWL* m_pExamListV;
	BOOL m_bViewCreated;

	BOOL ReCalSplitterWnd();
	BOOL CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	BOOL CallbackFunc(int nViewType, int nCommand);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
};


