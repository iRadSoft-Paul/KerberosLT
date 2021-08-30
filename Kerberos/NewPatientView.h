#pragma once
#include "afxwin.h"
#include <vector>
#include "afxcmn.h"
#include "StaticVisual2012Dark.h"
#include "UniEdit.h"
#include "UniDataBox.h"
#include "UserProfile.h"
using namespace std;
#include <XTToolkitPro.h>   // Codejock Software Components
const int newpatient_view_num = 3;
const int newpatient_info_num = 8;
const int gap_group = 30;
const int gap_big_rect = 50;
const int deflact = 2;
const int newpatient_bottom_num = 5;
const int font_height_control = 20;
const int font_height_control_disp = 12;
const int gen_num = 6;
enum ps_type {
	BODYPART = 0,
	PROCEDURE = 1, 
	PROCEDURESTEP = 2,
	SCHEDULEDPROC = 3,
	SUB_BODYPART = 4
};
// CNewPatientView 폼 뷰입니다.
class CStudy;
class CPatient;
class CSeries;
class CImageObject;
class CNewPatientFrame;
class CNewPatientView : public CFormView
{
	DECLARE_DYNCREATE(CNewPatientView)

protected:
	CNewPatientView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CNewPatientView();

public:

	CNewPatientFrame* m_pNewPatientFrame;
	BOOL m_bInitialized;
	CRect m_rtInternalSplit[newpatient_view_num];
	CRect m_rtGroup[newpatient_view_num];
	// 0, 0
	vector<CRect> m_vRectPatInfoTitle;
	vector<CRect> m_vRectPatInfoInput; 
	vector<CRect> m_vRectGen;
	// 0, 1
	CRect m_rtSearchCondition;
	CRect m_rtSearchConditionInput;
	CRect m_rtSearchResult;
	vector<CRect> m_vRectBtn;
	// 1, 0 / 1, 1
	CRect m_rtBodyPart;
	CRect m_rtProcedure;
	//CRect m_rtProjection;
	CRect m_rtSubBodyPart;
	CRect m_rtProcSteps;
	vector<CRect> m_vRectBtnPC;

	int m_nSelectedIndexSPC;
	int m_nSelectedIndexPC;
	int m_nSelectedIndexBP;
	int m_nSelectedIndexPS;
	int m_nSelectedIndexSBP;

	BOOL m_bClickedSPC;
	BOOL m_bClickedPC;
	BOOL m_bClickedBP;
	BOOL m_bClickedPS;
	BOOL m_bClickedSBP;

	int m_nSelectedList; // 0 = bodypart, 1 procedures, 2 procedure steps
	CFont m_FontButton;
	CFont m_FontList;
	LOGFONT m_lFontList;

	CString m_strSelectedSBP;

	BOOL m_bUseStudyDescAsBodyPart;
	void CalControlRect();
	void MoveControl();
	void SetFocusWnd();
	void UpdateSPC();
	void UpdateBP();
	void UpdateSBP();
	void UpdatePC();
	void UpdatePS();

	void RetrieveSPC();
	void RetrieveBP();
	void RetrievePC();
	void RetrievePS();

	void RefreshBP();
	
	CString GetCurBodyPart();
	BOOL	 SetCurBodyPart(CString strBodyPart);
	
	int		   GetPSNum();
	CString GetPS(int nIndex);

	CString GetSPCName();

	BOOL IsThereSameString(vector<pair<__int64, CString>>* pData, CString strValue);
	BOOL IsThereSameString(vector<CSpc>*  pData, CString strValue);

	__int64 GetCurSelKey(int nType);
	BOOL ClearAllInput();
	BOOL PrepareCapture();
	BOOL Emergency();

	CStudy*				BuildStudy(CPatient*  pPatient);
	CSeries*				BuildSeries(CStudy* pStudy);
	CImageObject*		BuildImageObject(CSeries* pSeries, int nIndex = -1);
	CImageObject*		BuildImageAttribute(CImageObject* pIO, int nIndex = -1);

	BOOL ClearSPC();
	CString ValidateBirthdate(CString strBirthdate);
	CString CalPatientAge(CString strBirthdate);
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_NEWPATIENT_VIEW };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CStaticVisual2012Dark m_stPatientInformation;
	CStaticVisual2012Dark m_stScheduledProcedureCode;
	CStaticVisual2012Dark m_stProcedureStep;
	/*CStatic m_stPatientInformation;
	CStatic m_stScheduledProcedureCode;
	CStatic m_stProcedureStep;*/
	CStaticVisual2012Dark m_stPatientID;
	CStaticVisual2012Dark m_stPatientName;
	CStaticVisual2012Dark m_stBDate;
	CStaticVisual2012Dark m_stACN;
	CStaticVisual2012Dark m_stSex;
	CStaticVisual2012Dark m_stAge;
	CStaticVisual2012Dark m_stRefPhys;
	CStaticVisual2012Dark m_stSDesc;
	CUniEdit m_edACN;
	CUniEdit m_edAge;
	CUniEdit m_edBDate;
	//CXTPDatePickerCombo m_edBDate;
	CUniEdit m_edPID;
	CUniEdit m_edPName;
	CUniEdit m_edRPhy;
	CUniEdit m_edSDesc;
	CUniEdit m_edSearchSPC;
	CUniEdit m_edSex;

	CXTPReportControl m_lcBodyPart;
	CXTPReportControl m_lcProcedure;
	CXTPReportControl m_lcProcedureSteps;
	CXTPReportControl m_lcSubBodyPart;
	//CXTPReportControl m_lcScheduledProcCode;
	CXTPOfficeBorder<CXTPReportControl, false> m_lcScheduledProcCode;

	CXTPButton m_btnSearchSPC;
	CXTPButton m_btnAddProcSPC;
	CXTPButton m_btnDelSCP;
	CXTPButton m_btnAddProcDlg;

	CXTPComboBox m_cbSearchSPC;
	CXTPComboBox m_cbSelectList;

	CUniEdit m_edPC;
	CXTPButton m_btnUpdatePC;
	CXTPButton m_btnAddProcPS;
	CXTPButton m_btnDelPS;
	CXTPButton m_btnClearPC;
	CXTPButton m_btnAssignImageProcessiongPC;
	
	//CXTPButton m_btnDownPS;
	//CXTPButton m_btnUpPS;

	CXTPButton m_btnGenACN;
	CXTPButton m_btnGenAge;
	CXTPButton m_btnGenBDate;
	CXTPButton m_btnGenPID;
	CXTPButton m_btnGenPName;
	CXTPButton m_btnGenSex;
	CXTPButton m_btnClear;
	CXTPButton m_btnUpdateSpc;
	
	afx_msg void OnBtnSearch();
	afx_msg void OnClearSpc();
	afx_msg void OnBtnAddSpc();
	afx_msg void OnBtnDelSpc();
	afx_msg void OnReportItemClickSPC(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickBP(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickPROC(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickPS(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnReportItemClickSBP(NMHDR * pNotifyStruct, LRESULT * result);
	afx_msg void OnBtnUpdateSpc();

	
	afx_msg void OnBtnAddPC();
	afx_msg void OnBtnDelPC();
	afx_msg void OnBtnUpdatePC();
	afx_msg void OnBtnClearPC();
	
	afx_msg void OnBtnAssignImageProcessiongPC();

	afx_msg void OnReportDropSPC(NMHDR *pNotifyStruct, LRESULT *pResult);
	afx_msg void OnReportDropBP(NMHDR *pNotifyStruct, LRESULT *pResult);
	afx_msg void OnReportDropPC(NMHDR *pNotifyStruct, LRESULT *pResult);
	afx_msg void OnReportDropPS(NMHDR *pNotifyStruct, LRESULT *pResult);
	afx_msg void OnReportDropSBP(NMHDR *pNotifyStruct, LRESULT *pResult);

	void OnReportKeyDownSPC(NMHDR * pNotifyStruct, LRESULT * /*result*/);
	void OnReportKeyDownBP(NMHDR * pNotifyStruct, LRESULT * /*result*/);
	void OnReportKeyDownPC(NMHDR * pNotifyStruct, LRESULT * /*result*/);
	void OnReportKeyDownPS(NMHDR * pNotifyStruct, LRESULT * /*result*/);
	void OnReportKeyDownSBP(NMHDR * pNotifyStruct, LRESULT * /*result*/);
	

	afx_msg void OnCbnSelectList();
	afx_msg void OnBtnGenAcn();
	afx_msg void OnBtnGenPID();
	afx_msg void OnBtnAddProcDlgSpcNp();
};


