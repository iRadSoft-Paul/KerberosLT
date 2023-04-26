#pragma once
#include "Detector.h"
#include "UserProfile.h"

// CConfigDetectorDlg 대화 상자입니다.
class CPropertyGridEx : public CXTPPropertyGrid
{
public:
	HTREEITEM m_hItem;
};
class CDetectorManager;
class CConfigDetectorDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CConfigDetectorDlg)
	class CPropertyTree : public CTreeCtrl
	{
	public:

		CPropertyTree::CPropertyTree()
		{
			m_imgList.Create(IDB_OPTIONS, 16, 4, RGB(0, 0xFF, 0));
		}

		void PreSubclassWindow()
		{
			ModifyStyle(TVS_SHOWSELALWAYS, TVS_DISABLEDRAGDROP | TVS_NOTOOLTIPS | TVS_SINGLEEXPAND);
			SetImageList(&m_imgList, TVSIL_NORMAL);

			CTreeCtrl::PreSubclassWindow();
		}
		CImageList m_imgList;
	};
public:
	CConfigDetectorDlg(CWnd* pParent = NULL);   // 표준 생성자입니다.
	virtual ~CConfigDetectorDlg();

	void CreateGridLGDXD1(HTREEITEM hItemCategory);
	void CreateGridLGDXD2(HTREEITEM hItemCategory);
	void CreateGridLGDXD3(HTREEITEM hItemCategory);

	void CreateGridHAD1(HTREEITEM hItemCategory);
	void CreateGridHAD2(HTREEITEM hItemCategory);
	void CreateGridHAD3(HTREEITEM hItemCategory);

	void CreateGridRAY1(HTREEITEM hItemCategory);
	void CreateGridRAY2(HTREEITEM hItemCategory);
	void CreateGridRAY3(HTREEITEM hItemCategory);

	void CreateGridFutuRay1(HTREEITEM hItemCategory);
	void CreateGridFutuRay2(HTREEITEM hItemCategory);
	void CreateGridFutuRay3(HTREEITEM hItemCategory);

	BOOL LoadDetectorProfile();

	CPropertyTree m_wndProperties;
	CRect m_rcWorkspace;

	CPropertyGridEx* m_pSelected;

	CPropertyGridEx m_wndGridLGDXD1;
	CPropertyGridEx m_wndGridLGDXD2;
	CPropertyGridEx m_wndGridLGDXD3;

	CPropertyGridEx m_wndGridHAD1;
	CPropertyGridEx m_wndGridHAD2;
	CPropertyGridEx m_wndGridHAD3;

	CPropertyGridEx m_wndGridRAY1;
	CPropertyGridEx m_wndGridRAY2;
	CPropertyGridEx m_wndGridRAY3;
	
	CPropertyGridEx m_wndGridFutuRay1;
	CPropertyGridEx m_wndGridFutuRay2;
	CPropertyGridEx m_wndGridFutuRay3;

	CDetectorProfile m_DetectorProfile;
	CDetectorManager* m_pDetectorManager;
// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_CONFIG_DETECTOR };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	virtual void OnOK();
	afx_msg void OnGetdispinfoListOptions(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnSelchangedListOptions(NMHDR* pNMHDR, LRESULT* pResult);
};
