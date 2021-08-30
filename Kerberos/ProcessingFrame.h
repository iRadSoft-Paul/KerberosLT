#pragma once


// CProcessingFrame 프레임입니다.

class CProcessingFrame : public CFrameWnd
{
	DECLARE_DYNCREATE(CProcessingFrame)
protected:
public:
	CProcessingFrame();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CProcessingFrame();

protected:
	DECLARE_MESSAGE_MAP()
};


