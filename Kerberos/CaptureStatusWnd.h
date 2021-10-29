#pragma once
#include "CaptureParentWnd.h"
#include <vector>
#include <XTToolkitPro.h>
using namespace std;

const int nStatusLine = 3;
const int nDetector = 3;

// CCaptureStatusWnd
class CPatient;
class CStudy;
class CStudyWnd;
class CCaptureDetectorStatusWnd;
class CCaptureStatusWnd : public CCaptureParentWnd
{
	DECLARE_DYNAMIC(CCaptureStatusWnd)

public:
	CCaptureStatusWnd();
	virtual ~CCaptureStatusWnd();
	void CalStatusRect();

	CPatient* m_pPatient;

	CString m_strPatientID;
	CString m_strPatientName;
	CString m_strBirthdate;

	//CRect m_rtPatientInfo;
	vector<CRect> m_vRectPatientInfo;
	vector<CRect> m_vRectDetector;
	vector<CXTPButton*> m_vBtnDetector;
	vector<CCaptureDetectorStatusWnd*> m_vDetectorStatusWnd;
	BOOL m_bInitialized;

	CFont m_Font;
	COLORREF m_colFont;
	float m_fFontHeight;
	CString m_strFontInputName;
	CStudy* m_pStudy;
	CStudyWnd* m_pStudyWnd;

	CRect m_rtPatientInfo;

	void SetPatient(CPatient* pPatient);
	void SetStudy(CStudy* pStudy);
	CPatient* GetPatient();
	void Initialize();
	void SetStatus(CString strPatientID, CString strPatientName, CString strBirthdate, CString strSex, CString strAge);
	void DrawPatientInfo(CPaintDC* pDC);
	void SetActive(int nAct);
	void GetImageFromLocal();
	void ResetSelection(CString strAlias);
protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnBtnGetImageMobile1();
	afx_msg void OnDestroy();
	afx_msg void OnTimer(UINT_PTR nIDEvent);
};


