#pragma once
#include "afxcmn.h"
#include "afxwin.h"
#include "UniDcmStorageSCU.h"

// CDcmSendDlg 대화 상자입니다.
class CStudy;
class CStudyManager;

class CSendArgPack
{
public:
	CSendArgPack() {
		pProg = NULL;
		pStatus = NULL;
		pStudy = NULL;
		pStop = NULL;
	};
	~CSendArgPack() {};
	CProgressCtrl* pProg;
	CStatic* pStatus;
	CStudy* pStudy;
	BOOL* pStop;
};
class CStudyManager;
class CStudy;
class CDcmSendDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CDcmSendDlg)

public:
	CDcmSendDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CDcmSendDlg();
	CStudyManager* m_pSendStudyM;

	CString m_strMyAETitle;
	CString m_strMyHostAddress;
	UINT	m_uMyPortNo;

	CString m_strPeerAETitle;
	CString m_strPeerHostAddress;
	UINT	m_uPeerPortNo;

	UINT m_uTimeout;
	UINT m_uDimseTimeout;
	UINT m_uAcseTimeout;
	UINT m_uMaxReceivePDULength;
	UINT m_uMaxSendPDULength;

	int m_nTotalCountToSendSelected;
	CUniDcmStorageSCU::E_DecompressionMode m_DecompressionMode;
	T_DIMSE_BlockingMode m_BlockMode;
	void SetStudyM(CStudyManager* pStudyM);
	BOOL Send(CStudy* pStudy);
	BOOL SendSelected(CStudy* pStudy);
	BOOL CheckSaved(CStudy* pStudy);
	void CheckSelected(CStudy* pStudy, CString strSeriesInstanceUID);
	
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DCM_SEND };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBtnDcmSend();
	afx_msg void OnBtnSendDestAdd();
	afx_msg void OnBtnSendDestDel();
	afx_msg void OnCancel();
	afx_msg void OnItemchangedDicomSendList(NMHDR *pNMHDR, LRESULT *pResult);
	CProgressCtrl m_progDcmSend;
	CStatic m_stDcmPrintStatus;
	CListCtrl m_lcDcmSendList;
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	CListCtrl m_lcDCMFile;
	afx_msg void OnBtnSelectedFileSend();
	CStatic m_stSelFile;
	CXTPButton m_btnDcmSend;
	CXTPButton m_btnSendDestAdd;
	CXTPButton m_btnSendDestDel;
	CXTPButton m_btnSelectedDCMSend;
	CXTPButton m_btnClose;
};
