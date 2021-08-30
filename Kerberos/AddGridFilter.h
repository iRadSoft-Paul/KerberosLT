#pragma once
#include "afxwin.h"


// CAddGridFilter 대화 상자입니다.

class CAddGridFilter : public CDialogEx
{
	DECLARE_DYNAMIC(CAddGridFilter)

public:
	CAddGridFilter(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddGridFilter();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_GRID_FILTER };
#endif
	CString m_strAlias, m_strPosX, m_strPosY, m_strRadius;
protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	CEdit m_edGridAlias;
	CEdit m_edGridPosX;
	CEdit m_edGridPosY;
	CEdit m_edGridRadius;
	afx_msg void OnOk();
	virtual BOOL OnInitDialog();
};
