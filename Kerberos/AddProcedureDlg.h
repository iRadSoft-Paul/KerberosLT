#pragma once
#include "afxwin.h"


// CAddProcedureDlg 대화 상자입니다.
#include <XTToolkitPro.h>
#include "StaticVisual2012Dark.h"
class CAddProcedureDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CAddProcedureDlg)

public:
	CAddProcedureDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CAddProcedureDlg();

	CFont m_FontInput;
	float m_fFontHeight;
	CString m_strFontInputName;

	CFont m_FontButton;
	CFont m_FontList;
	LOGFONT m_lFontList;

	CString m_strBodyPart;
	CString m_strProcedure;
	CString GetProcedure();
	CString GetBodyPart();

	CXTPReportControl m_lcBodyPart;
	CXTPReportControl m_lcSubBodyPart;
	CXTPReportControl m_lcProcedure;
	CXTPReportControl m_lcProcedureSteps;

	int m_nSelectedIndexPC;
	int m_nSelectedIndexBP;
	int m_nSelectedIndexPS;
	int m_nSelectedIndexSBP;

	BOOL m_bClickedPC;
	BOOL m_bClickedBP;
	BOOL m_bClickedPS;
	BOOL m_bClickedSBP;

	BOOL m_bChangeProc;
	BOOL m_bStitchingProc;
	CString m_strChangedProcedure;

	void UpdateBP();
	void UpdateSBP();
	void UpdatePC();
	void UpdatePS();

	void RefreshBP();
	void RetrievePS();
	
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ADD_PROC };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	virtual void OnOK();
	CXTPEdit m_edBodyPartAp;
	CXTPEdit m_edProcedureAp;
	CStaticVisual2012Dark m_stBodyPartAp;
	CStaticVisual2012Dark m_stProcedureAp;
	CXTPButton m_btnOK;
	CXTPButton m_btnCancel;

	afx_msg void OnReportItemClickBP(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickSBP(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickPROC(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickPS(NMHDR * pNotifyStruct, LRESULT * result);

	CStaticVisual2012Dark m_stApSelProc;
	CStaticVisual2012Dark m_stApSubBodyPart;
	CXTPButton m_btnAddSelProc;
	CXTPButton m_btnDelSelProc;
	afx_msg void OnBtnAddSelProc();
	afx_msg void OnBtnDelSelProc();
};
