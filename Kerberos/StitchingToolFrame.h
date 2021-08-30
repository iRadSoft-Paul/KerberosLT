#pragma once


// CStitchingToolFrame 프레임입니다.
class CStitchingToolView;
class CStitchingToolWnd;
class CStitchingToolFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CStitchingToolFrame)
protected:
public:
	CStitchingToolFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CStitchingToolFrame();
	CStitchingToolView* m_pStToolView;
	CStitchingToolWnd* m_pStToolWnd;
	BOOL m_bViewCreated;
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
};


