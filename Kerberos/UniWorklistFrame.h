#pragma once
#include <XTToolkitPro.h>
#include "FixedSplitterWnd.h"

#include "SearchView.h"
#include "ExamListView.h"
#include "ThumbView.h"

const int SearchView_Height = 65;
const int ThumbnailView_Height = 130;

// CUniWorklistFrame 프레임입니다.
//class CUniWorklistFrame : public CXTPFrameWnd, CXTPOffice2007FrameHook
class CUniWorklistFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CUniWorklistFrame)
protected:
public:
	CUniWorklistFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CUniWorklistFrame();
	CFixedSplitterWnd m_wndMainSplit, m_wndSubSplit, m_wndSubSplit2, m_wndSubSplit3;
	CSearchView* m_pSearchV;
	CExamListView* m_pExamListV;
	CThumbView* m_pThumbV;

	BOOL m_bViewCreated;

	BOOL ReCalSplitterWnd();
	BOOL CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	BOOL CallbackFunc(int nViewType, int nCommand);
	CFormView* GetFormViewPointer(int nType);

	BOOL Capture();
	BOOL RefreshWorklist();
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


