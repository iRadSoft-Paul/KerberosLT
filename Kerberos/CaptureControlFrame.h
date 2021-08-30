#pragma once


// CCaptureControlFrame 프레임입니다.
class CCaptureControlView;
class CCaptureControlFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CCaptureControlFrame)
protected:
public:
	CCaptureControlFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CCaptureControlFrame();
	BOOL m_bViewCreated;
	CCaptureControlView* m_pProcessView;
protected:
	DECLARE_MESSAGE_MAP()
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
public:
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


