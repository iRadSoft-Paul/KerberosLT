// CaptureBaseWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureBaseWnd.h"
#include "definition.h"
#include "Patient.h"
#include "PatientWnd.h"
#include "Study.h"
#include "StudyWnd.h"
#include "StudyManager.h"
#include "UniDataBox.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "ProcessWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "MasterWnd.h"
#include "MainFrm.h"
#include "Series.h"
#include "SeriesContent.h"
// CCaptureBaseWnd

IMPLEMENT_DYNAMIC(CCaptureBaseWnd, CWnd)

CCaptureBaseWnd::CCaptureBaseWnd()
{
	m_bInitialized = FALSE;
	m_fFontHeight = 30.0;
	m_strFontName = L"Tahoma";
}

CCaptureBaseWnd::~CCaptureBaseWnd()
{
}


BEGIN_MESSAGE_MAP(CCaptureBaseWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CCaptureBaseWnd 메시지 처리기입니다.




int CCaptureBaseWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	///////////////////////////////////////////////////////////////////////////////////
	// TAB CONTROL SETTING
	m_wndTabCtrl.Create(WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, CRect(0, 0, 0, 0), this, 1);
	m_wndTabCtrl.SetColorSet(new CUniXTPTabPaintManagerColorSet());
	m_wndTabCtrl.GetPaintManager()->SetAppearanceSet(new CUniXTPTabPaintManagerTheme());
	//m_wndTabCtrl.GetPaintManager()->SetAppearance(xtpTabAppearanceFlat);


	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrControlFace.SetCustomValue(DEFAULT_BK_COL_VS2012);
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonSelected.SetCustomValue(DEFAULT_TAB_OUTLINE_COL);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonSelected.SetCustomValue(DEFAULT_BK_COL);
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextSelected.SetCustomValue(DEFAULT_BK_COL);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextSelected.SetCustomValue(DEFAULT_WHITE);

	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrPaneFace.SetCustomValue(DEFAULT_BK_COL_VS2012);
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTabClientBorder.SetCustomValue(DEFAULT_BK_COL_VS2012);

	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonSelected.SetCustomValue(DEFAULT_TAB_OUTLINE_COL);
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextSelected.SetCustomValue(DEFAULT_BK_COL);

	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonNormal.SetCustomValue(RGB(100,100,100));
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextNormal.SetCustomValue(DEFAULT_TAB_OUTLINE_COL);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTabClientBack.SetCustomValue(DEFAULT_BK_COL_VS2012);
	


	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTabClientBack.SetCustomValue(DEFAULT_BK_COL_VS2012);

	m_wndTabCtrl.GetPaintManager()->m_bHotTracking = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bShowIcons = TRUE;
	m_wndTabCtrl.GetPaintManager()->DisableLunaColors(FALSE);
	m_wndTabCtrl.GetPaintManager()->EnableToolTips(xtpTabToolTipAlways);
	m_wndTabCtrl.EnableToolTips(xtpTabToolTipAlways);
	m_wndTabCtrl.GetPaintManager()->m_bBoldSelected = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bFillBackground = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bDrawFocusRect = TRUE;

	// To change font color, need to define new class drived from CXTPTabPaintManagerColorSet and set up the color on there.
	//CXTPTabPaintManagerColorSet* pXTPTabColorSet = m_wndTabCtrl.GetPaintManager()->GetColorSet();
	////pXTPTabColorSet->m_clrTextNormal.SetDefaultValue();
	////pXTPTabColorSet->m_clrTextNormal.SetStandardValue(RGB(255, 100, 150));
	//pXTPTabColorSet->
	//m_wndTabCtrl.SetColorSet(pXTPTabColorSet);
	m_fFontHeight = 25.0;
	m_strFontName = L"Tahoma";

	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName); 

	m_wndTabCtrl.SetFont(&m_Font);
	m_Font.GetLogFont(&m_lFont);
	m_wndTabCtrl.GetPaintManager()->SetFontIndirect(&m_lFont, FALSE);

	// Setting of Tab ICON
	//m_wndTabControl.GetImageManager()->SetIcons(IDB_TAB_ICONS, NULL, 0, CSize(16, 16), xtpImageNormal);

	// To reflect Font Size
	//m_wndTabCtrl.SetAppearance(m_wndTabCtrl.GetAppearance());

	//m_wndTabCtrl.SetColor(m_wndTabCtrl.GetColor());
	m_wndTabCtrl.ShowCloseItemButton(xtpTabNavigateButtonAlways);
	m_wndTabCtrl.SetLayoutStyle(xtpTabLayoutAutoSize);

	// Setting of Tab ICON
	//m_wndTabControl.GetImageManager()->SetIcons(IDB_TAB_ICONS, NULL, 0, CSize(16, 16), xtpImageNormal);

	// To set height of Tab
	m_wndTabCtrl.SetItemMetrics(CSize(350, 50), CSize(150, 50), CSize(450, 100));
	m_wndTabCtrl.SetAllowReorder(FALSE);

	// Multi row tab setting
	//m_wndTabControl.SetLayoutStyle(xtpTabLayoutMultiRow);

	// Use multiline text on Tab
	m_wndTabCtrl.EnableMarkup();
	m_wndTabCtrl.Reposition();

	m_bInitialized = TRUE;
	m_wndTabCtrl.ShowWindow(SW_HIDE);

	return 0;
}


void CCaptureBaseWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureBaseWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(RGB(255,0,0));
	//dc.SetBkColor(m_bkCol);

	poldpen = dc.SelectObject(&pen);
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}


void CCaptureBaseWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		//CalPosition();
		CRect rtClient;
		GetClientRect(rtClient);
		if (m_wndTabCtrl.GetSafeHwnd())
		{
			m_wndTabCtrl.MoveWindow(rtClient);
		}
	}
}
UINT CCaptureBaseWnd::AddPatientWnd(CPatient* pPatient, BOOL bSetTab)
{
	int nIcon = 0;
	CString strTabTitle;
	CPatientWnd* pPatientWnd = new CPatientWnd;

	DWORD dwStyle = AFX_WS_DEFAULT_VIEW;
	dwStyle &= ~WS_BORDER;

	int nTab = m_wndTabCtrl.GetItemCount();

	// Create with the right size (wrong position)
	CRect rect(0, 0, 0, 0);

	pPatientWnd->m_pPatient = pPatient;
	if (!pPatientWnd->Create(NULL, NULL, dwStyle,
		rect, &m_wndTabCtrl, (AFX_IDW_PANE_FIRST + nTab)))
	{
		// pWnd will be cleaned up by PostNcDestroy
		return FALSE;
	}
	if (pPatient->IsDummy())
	{
		strTabTitle.Format(_T(""));
	}
	else
	{
		strTabTitle.Format(_T("%s / %s (%s)")
			, pPatient->m_strPatientID
			, pPatient->m_strPatientName
			, pPatient->m_strAge);
	}


	pPatientWnd->SetOwner(this);

	CXTPTabManagerItem* pItem = m_wndTabCtrl.InsertItem(nTab, strTabTitle, pPatientWnd->GetSafeHwnd(), nIcon);
	pItem->SetTooltip(strTabTitle);

	if (bSetTab == TRUE)
	{
		m_wndTabCtrl.SetCurSel(nTab);
		m_wndTabCtrl.ShowWindow(SW_SHOW);
	}

	return nTab;
}

UINT CCaptureBaseWnd::AddStudyWnd(CStudy* pStudy)
{
	CString strPID;
	int nCount = 0;
	if (pStudy != NULL)
	{
		CPatientWnd* pPatientWnd = NULL;
		strPID = pStudy->m_StudyContent.m_strPatientID;
		
		nCount = m_wndTabCtrl.GetItemCount();
		for (int i = 0; i < nCount; i++)
		{
			CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
			if (pItem != NULL)
			{
				pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
				if (pPatientWnd != NULL)
				{
					if (pPatientWnd->m_pPatient != NULL)
					{
						if (pPatientWnd->m_pPatient->m_strPatientID == strPID)
						{
							break;
						}
					}
				}
			}
		}
		// Add Study
		pPatientWnd->AddStudyWnd(pStudy);
	}
	return 0;
}

BOOL CCaptureBaseWnd::CloseAllStudy()
{
	if (m_wndTabCtrl.DeleteAllTabItem() == TRUE)
		return TRUE;
	else
		return FALSE;
}
BOOL CCaptureBaseWnd::CloseCurPatient()
{
	if (m_wndTabCtrl.CloseCurPatient() == TRUE)
		return TRUE;
	else
		return FALSE;
}

BOOL CCaptureBaseWnd::ClosePatient(int nIndex)
{
	if (m_wndTabCtrl.ClosePatient(nIndex) == TRUE)
		return TRUE;
	else
		return FALSE;
}
BOOL CCaptureBaseWnd::ClosePatient(CString strPID)
{
	if (m_wndTabCtrl.ClosePatient(strPID) == TRUE)
		return TRUE;
	else
		return FALSE;
}

void CCaptureBaseWnd::CalPosition()
{

}

BOOL CCaptureBaseWnd::ActivateTab(CString strPID)
{
	int nCount = 0;
	nCount = m_wndTabCtrl.GetItemCount();
	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				if (pPatientWnd->m_pPatient != NULL)
				{
					if (pPatientWnd->m_pPatient->m_strPatientID == strPID)
					{
						m_wndTabCtrl.SetSelectedItem(pItem);
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

void CCaptureBaseWnd::Clear()
{
	if (IsWindow(m_wndTabCtrl.GetSafeHwnd()))
	{
		m_wndTabCtrl.DestroyWindow();
		m_wndTabCtrl.DeleteAllItems();
	}
}	

BOOL CCaptureBaseWnd::ClosePatientTimer(CString strPID)
{
	m_strTimerPID = strPID;
	SetTimer(100, 300, 0);
	return TRUE;
}

BOOL CCaptureBaseWnd::OpenDummyTimer()
{
	SetTimer(101, 300, 0);
	return TRUE;
}

BOOL CCaptureBaseWnd::CreateDummy()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (pBox->m_pDummyPatient == NULL)
	{
		pBox->m_pDummyPatient = new CPatient;
		pBox->m_pDummyPatient->SetDummy(TRUE);
		pBox->m_pDummyPatient->m_strPatientID = L"DUMMY";
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pBox->m_pDummyPatient);
	}
	else
	{
		pBox->m_pDummyPatient->SetDummy(TRUE);
		pBox->m_pDummyPatient->m_strPatientID = L"DUMMY";
		CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
		pCapWnd->m_pCaptureBaseWnd->AddPatientWnd(pBox->m_pDummyPatient);
	}
	return TRUE;
}
void CCaptureBaseWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (nIDEvent == 100)
	{
		KillTimer(100);
		m_wndTabCtrl.ClosePatient(m_strTimerPID);
		m_strTimerPID.Empty();
	}
	if (nIDEvent == 101)
	{
		KillTimer(101);
		CreateDummy();		
	}

	CCaptureParentWnd::OnTimer(nIDEvent);
}

CStudyWnd* CCaptureBaseWnd::GetCurStudyWnd()
{
	int nPatientIndex = m_wndTabCtrl.GetCurSel();
	
	CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(nPatientIndex);
	if (pItem != NULL)
	{
		CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
		if (pPatientWnd != NULL)
		{
			int nStudyIndex = pPatientWnd->m_wndTabCtrl.GetCurSel();
			CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(nStudyIndex);
			if (pItemStudy != NULL)
			{
				CStudyWnd* pStudyWnd = (CStudyWnd*) pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
				if (pStudyWnd != NULL)
				{
					return pStudyWnd;
				}
				else
				{
					return NULL;
				}
			}
		}
	}
	return NULL;
}
CStudyWnd* CCaptureBaseWnd::GetStudyWnd(BOOL bFirst)
{
	int nPatientIndex = m_wndTabCtrl.GetCurSel();

	CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(nPatientIndex);
	if (pItem != NULL)
	{
		CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
		if (pPatientWnd != NULL)
		{
			//int nStudyIndex = pPatientWnd->m_wndTabCtrl.GetCurSel();
			int nStudyIndex = 0, nCount = 0;

			nCount = pPatientWnd->m_wndTabCtrl.GetItemCount();

			if (bFirst == TRUE)
			{
				nStudyIndex = 0;
			}
			else
				nStudyIndex = nCount - 1;

			//pPatientWnd->m_wndTabCtrl.SetActive(TRUE);
			
			CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(nStudyIndex);
			if (pItemStudy != NULL)
			{
				pPatientWnd->m_wndTabCtrl.SetSelectedItem(pItemStudy);
				
				CStudyWnd* pStudyWnd = (CStudyWnd*)pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
				if (pStudyWnd != NULL)
				{
					return pStudyWnd;
				}
				else
				{
					return NULL;
				}
			}
		}
	}
	return NULL;
}
BOOL CCaptureBaseWnd::CheckStudyOpened(__int64 nStudyKey)
{
	int nPatientIndex = m_wndTabCtrl.GetCurSel();
	int nCount = m_wndTabCtrl.GetItemCount();

	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				int nStudyCount = pPatientWnd->m_wndTabCtrl.GetItemCount();
				for (int j = 0; j < nStudyCount; j++)
				{
					CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(j);
					if (pItemStudy != NULL)
					{
						CStudyWnd* pStudyWnd = (CStudyWnd*)pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
						if (pStudyWnd != NULL)
						{
							if (pStudyWnd->m_pStudy != NULL)
							{
								if (pStudyWnd->m_pStudy->GetStudyKey() == nStudyKey)
								{
									return TRUE;
								}
							}
						}
					}
				}
			}
		}
	}
	return FALSE;
}

CStudy* CCaptureBaseWnd::GetStudyOpened(__int64 nStudyKey)
{
	int nPatientIndex = m_wndTabCtrl.GetCurSel();
	int nCount = m_wndTabCtrl.GetItemCount();

	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				int nStudyCount = pPatientWnd->m_wndTabCtrl.GetItemCount();
				for (int j = 0; j < nStudyCount; j++)
				{
					CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(j);
					if (pItemStudy != NULL)
					{
						CStudyWnd* pStudyWnd = (CStudyWnd*)pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
						if (pStudyWnd != NULL)
						{
							if (pStudyWnd->m_pStudy != NULL)
							{
								if (pStudyWnd->m_pStudy->GetStudyKey() == nStudyKey)
								{
									return pStudyWnd->m_pStudy;
								}
							}
						}
					}
				}
			}
		}
	}
	return NULL;
}

BOOL CCaptureBaseWnd::CheckSeries(CString strSeriesDesc)
{
	int nCount = m_wndTabCtrl.GetItemCount();

	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				int nStudyCount = pPatientWnd->m_wndTabCtrl.GetItemCount();
				for (int j = 0; j < nStudyCount; j++)
				{
					CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(j);
					if (pItemStudy != NULL)
					{
						CStudyWnd* pStudyWnd = (CStudyWnd*)pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
						if (pStudyWnd != NULL)
						{
							if (pStudyWnd->m_pStudy != NULL)
							{
								int nSeriesCount = pStudyWnd->m_pStudy->GetSeriesNum();
								for (int k = 0; k < nSeriesCount; k++)
								{
									CSeries* pSeries = pStudyWnd->m_pStudy->GetSeries(k);
									if (pSeries != NULL)
									{
										if (pSeries->m_SeriesContent.m_strSeriesDesc == strSeriesDesc)
										{
											return TRUE;
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
	return FALSE;
}

int CCaptureBaseWnd::GetPatientWndNum()
{

	int nCountWnd = 0;
	int nPatientIndex = m_wndTabCtrl.GetCurSel();
	int nCount = m_wndTabCtrl.GetItemCount();

	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CPatientWnd* pPatientWnd = (CPatientWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pPatientWnd != NULL)
			{
				if (pPatientWnd->m_pPatient != NULL)
				{
					if (pPatientWnd->m_pPatient->m_bDummy == FALSE)
						nCountWnd++;
					else
						continue;
				}
				//int nStudyCount = pPatientWnd->m_wndTabCtrl.GetItemCount();
				//for (int j = 0; j < nStudyCount; j++)
				//{
				//	CXTPTabManagerItem* pItemStudy = pPatientWnd->m_wndTabCtrl.GetItem(j);
				//	if (pItemStudy != NULL)
				//	{
				//		CStudyWnd* pStudyWnd = (CStudyWnd*)pPatientWnd->m_wndTabCtrl.FromHandle(pItemStudy->GetHandle());
				//		if (pStudyWnd != NULL)
				//		{
				//			if (pStudyWnd->m_pStudy != NULL)
				//			{

				//			}
				//		}
				//	}
				//}
			}
		}
	}

	return nCountWnd;
}