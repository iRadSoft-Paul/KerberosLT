#pragma once
#include "FixedSplitterWnd.h"



// CCaptureProcessFrame 프레임입니다.
class CCaptureProcessView;
class CCaptureImageProcessView;
class CCaptureProcessFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CCaptureProcessFrame)
public:
	CCaptureProcessFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CCaptureProcessFrame();


	CCaptureProcessView* m_pProcessView;
	CCaptureImageProcessView* m_pImageProcessView;
	BOOL					m_bViewCreated;

protected:
	

protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
public:
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


