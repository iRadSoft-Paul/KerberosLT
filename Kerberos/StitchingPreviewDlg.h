#pragma once
#include "afxwin.h"
#include <vector>
using namespace std;

// CStitchingPreviewDlg 대화 상자입니다.
class CStitchingObject;
class CStitchingPreviewDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CStitchingPreviewDlg)

public:
	CStitchingPreviewDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CStitchingPreviewDlg();

	CStitchingObject* m_pStitchingTarget;
	vector<CStitchingObject*>* m_pvStitchingObs;
	CRect m_rtDisp;
	BOOL m_bInitialize;
	BOOL DrawImage(CPaintDC* pDC, CRect rtClient);
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_STITCHING_PREVIEW_DLG
	};
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnSave();
	afx_msg void OnCancel();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	virtual BOOL OnInitDialog();
	CStatic m_stStitchingPreviewDisp;
	CButton m_btnSave;
};
