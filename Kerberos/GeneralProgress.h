#pragma once
#include "afxwin.h"
#include "afxcmn.h"


// CGeneralProgress 대화 상자입니다.

class CGeneralProgress : public CDialogEx
{
	DECLARE_DYNAMIC(CGeneralProgress)

public:
	CGeneralProgress(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CGeneralProgress();
public:
	void SetCaption(CString strCaption);
	void SetStatus(CString strStatus);
	void SetPos(int nPos);
	void SetRange(int nStart, int nEnd);
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GENERAL_PROG};
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CStatic m_stProgStatus;
	CProgressCtrl m_prog;
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnPaint();
	virtual BOOL OnInitDialog();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
};

class CProgressArgument
{
public:
	CProgressArgument() 
	{
		nStart = 0; nEnd = 0; nSetPos = nStart; pProg = NULL;
	};
	~CProgressArgument() {};
	
	CGeneralProgress* pProg;
	int nStart;
	int nEnd;
	int nSetPos;
};