#pragma once



// CThumbView 폼 뷰입니다.
class CStudy;
class CSeries;
class CUniImage;
class CUniWorklistFrame;
class CThumbWnd;
class CUniImageManager;
class CUniImageManager;
class CThumbWnd;
class CEditFrame;
class CSearchView;
class CExamListView;
class CSearchViewEdit;
class CExamListViewEdit;
class CThumbView : public CFormView
{
	DECLARE_DYNCREATE(CThumbView)

protected:
	CThumbView();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CThumbView();

public:
	CStudy*		m_pStudy;
	CUniWorklistFrame* m_pWorklistFrame;
	CEditFrame*			m_pWorklistFrameEdit;
	CThumbWnd*			m_pThumbWnd;
	CUniImageManager*	m_pThumbImageManager; // pointer only refer for thumbnail
	
	BOOL m_bInitialized;
	int	m_nThumbHeight; // thumbnail height
	CRect m_rtThumbWnd;
	int m_nViewLoc;

	BOOL RecalThumbWndRect(CRect rtClient);

	BOOL SetThumbnail(CStudy* pStudy = NULL);
	BOOL AddThumbImage(CUniImage* pUniImage);
	BOOL SetThumbImage();
	BOOL Clean();
	CSearchView* GetSearchV();
	CExamListView* GetExamListV();
	CSearchViewEdit* GetSearchVEditL();
	CSearchViewEdit* GetSearchVEditR();
	CExamListViewEdit* GetExamListVEditL();
	CExamListViewEdit* GetExamListVEditR();

	CThumbWnd* GetThumbWnd() { return m_pThumbWnd; };

	BOOL ChangeSeriesOrder(CSeries* pSeries, int nUpDown);

	void ResetCurImgRecv();
	void SetCurImgRecv(CSeries* pSeries);

	void SetStudy(CStudy* pStudy);
	void ResetThumbImage();
	void UpdateWorklistThumbnailStatus();
	void SetViewLock(int nLoc) { m_nViewLoc = nLoc; };
	int  GetViewLock() { return m_nViewLoc; };
	void SetEditMode(BOOL bSet);
public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_THUMB_VIEW };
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
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


