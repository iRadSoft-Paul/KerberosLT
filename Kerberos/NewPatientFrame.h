#pragma once


#include <XTToolkitPro.h>
#include "FixedSplitterWnd.h"

// CNewPatientFrame 프레임입니다.
class CNewPatientView;
class CNewPatientViewCmd;
class CNewPatientFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CNewPatientFrame)
protected:
public:
	CNewPatientFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CNewPatientFrame();

	CFixedSplitterWnd m_wndMainSplit;
	CNewPatientView* m_pNewPatientView;
	CNewPatientViewCmd* m_pNewPatientViewCmd;
	BOOL m_bViewCreated;


	//BOOL CreateWorklistSplitter(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	BOOL CallbackFunc(int nViewType, int nCommand);
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
public:
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};


